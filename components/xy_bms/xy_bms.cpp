#include "xy_bms.h"
#include "esphome/core/log.h"
#include "esphome/core/helpers.h"

namespace esphome::xy_bms {

static const char *const TAG = "xy_bms";

static const uint8_t MAX_NO_RESPONSE_COUNT = 5;

// Pylon low voltage RS485 protocol (XY BMS) frame markers. Everything between
// SOI and EOI is transmitted as uppercase hexadecimal ASCII, two characters
// per data byte.
static const uint8_t XY_SOI = 0x7E;  // '~'
static const uint8_t XY_EOI = 0x0D;  // '\r'
static const uint8_t XY_CID1 = 0x46;
static const uint8_t XY_VER_REQUEST = 0x20;

// Command identifiers (CID2)
static const uint8_t XY_CMD_ANALOG = 0x42;
static const uint8_t XY_CMD_ALARM = 0x44;
static const uint8_t XY_CMD_SYSTEM_PARAMS = 0x47;
static const uint8_t XY_CMD_MANUFACTORY = 0x51;
static const uint8_t XY_CMD_CHARGE_DISCHARGE_MGMT = 0x92;
static const uint8_t XY_CMD_SERIAL_NUMBER = 0x93;
static const uint8_t XY_CMD_TURN_OFF = 0x95;
static const uint8_t XY_CMD_SOFTWARE_VERSION = 0x96;
static const uint8_t XY_CMD_SYSTEM_ANALOG = 0x61;
static const uint8_t XY_CMD_SYSTEM_ALARM = 0x62;
static const uint8_t XY_CMD_SYSTEM_CHARGE_DISCHARGE = 0x63;

static const size_t XY_MAX_FRAME_SIZE = 512;

static int8_t hex_char_to_nibble_(uint8_t c) {
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'A' && c <= 'F')
    return c - 'A' + 10;
  if (c >= 'a' && c <= 'f')
    return c - 'a' + 10;
  return -1;
}

static bool decode_ascii_hex_(const uint8_t *ascii, size_t ascii_len, std::vector<uint8_t> &out) {
  if ((ascii_len % 2) != 0)
    return false;
  out.clear();
  out.reserve(ascii_len / 2);
  for (size_t i = 0; i < ascii_len; i += 2) {
    int8_t high = hex_char_to_nibble_(ascii[i]);
    int8_t low = hex_char_to_nibble_(ascii[i + 1]);
    if (high < 0 || low < 0)
      return false;
    out.push_back((high << 4) | low);
  }
  return true;
}

static void append_ascii_hex_(std::vector<uint8_t> &frame, uint8_t value) {
  static const char HEX_DIGITS[] = "0123456789ABCDEF";
  frame.push_back(HEX_DIGITS[(value >> 4) & 0x0F]);
  frame.push_back(HEX_DIGITS[value & 0x0F]);
}

// Local hex formatter: ESPHome core removed format_hex_pretty_local_() in newer
// releases, so keep log output independent of that helper.
static std::string format_hex_pretty_local_(const uint8_t *data, size_t length) {
  static const char HEX_DIGITS[] = "0123456789ABCDEF";
  std::string out;
  out.reserve(length * 3);
  for (size_t i = 0; i < length; i++) {
    if (i != 0)
      out += ' ';
    out += HEX_DIGITS[(data[i] >> 4) & 0x0F];
    out += HEX_DIGITS[data[i] & 0x0F];
  }
  return out;
}

static uint8_t length_checksum_(uint16_t lenid) {
  uint8_t sum = ((lenid >> 8) & 0x0F) + ((lenid >> 4) & 0x0F) + (lenid & 0x0F);
  return ((~sum) + 1) & 0x0F;
}

static const char *rtn_to_string_(uint8_t rtn) {
  switch (rtn) {
    case 0x00:
      return "Normal";
    case 0x01:
      return "VER error";
    case 0x02:
      return "CHKSUM error";
    case 0x03:
      return "LCHKSUM error";
    case 0x04:
      return "CID2 invalid";
    case 0x05:
      return "Command format error";
    case 0x06:
      return "Invalid data";
    case 0x90:
      return "ADR error";
    case 0x91:
      return "Communication error";
    default:
      return "Unknown error";
  }
}

static std::string trim_ascii_(const uint8_t *data, size_t len) {
  while (len > 0 && (data[len - 1] == '\0' || data[len - 1] == ' '))
    len--;
  size_t start = 0;
  while (start < len && (data[start] == '\0' || data[start] == ' '))
    start++;
  std::string result;
  result.reserve(len - start);
  for (size_t i = start; i < len; i++) {
    char c = (char) data[i];
    result.push_back((c >= 0x20 && c < 0x7F) ? c : '?');
  }
  return result;
}

static std::string bytes_to_hex_(const uint8_t *data, size_t len) {
  static const char HEX_DIGITS[] = "0123456789ABCDEF";
  std::string result;
  result.reserve(len * 2);
  for (size_t i = 0; i < len; i++) {
    result.push_back(HEX_DIGITS[(data[i] >> 4) & 0x0F]);
    result.push_back(HEX_DIGITS[data[i] & 0x0F]);
  }
  return result;
}

void XyBms::setup() {
  if (this->flow_control_pin_ != nullptr) {
    this->flow_control_pin_->setup();
  }
  this->send_command(XY_CMD_ANALOG);
}

void XyBms::loop() {
  const uint32_t now = millis();

  if (!this->rx_buffer_.empty() && now - this->last_byte_ > this->rx_timeout_) {
    ESP_LOGVV(TAG, "Buffer cleared due to timeout: %s",
              format_hex_pretty_local_(&this->rx_buffer_.front(), this->rx_buffer_.size()).c_str());  // NOLINT
    this->rx_buffer_.clear();
  }

  while (this->available()) {
    uint8_t byte;
    this->read_byte(&byte);
    this->last_byte_ = now;
    if (!this->parse_xy_bms_byte_(byte)) {
      this->rx_buffer_.clear();
    }
  }
}

void XyBms::update() {
  this->track_online_status_();
  this->send_command(XY_CMD_ANALOG);
}

void XyBms::request_static_info() {
  this->serial_number_received_ = false;
  this->manufactory_received_ = false;
  this->software_version_received_ = false;
  this->system_parameters_received_ = false;
  this->send_command(XY_CMD_SERIAL_NUMBER);
}

std::vector<uint8_t> XyBms::build_frame_(uint8_t ver, uint8_t adr, uint8_t cid1, uint8_t cid2,
                                          const std::vector<uint8_t> &info) const {
  uint16_t lenid = info.size() * 2;
  uint8_t length_high = (length_checksum_(lenid) << 4) | ((lenid >> 8) & 0x0F);
  uint8_t length_low = lenid & 0xFF;

  std::vector<uint8_t> frame;
  frame.reserve(1 + 2 + 2 + 2 + 2 + 4 + lenid + 4 + 1);
  frame.push_back(XY_SOI);
  append_ascii_hex_(frame, ver);
  append_ascii_hex_(frame, adr);
  append_ascii_hex_(frame, cid1);
  append_ascii_hex_(frame, cid2);
  append_ascii_hex_(frame, length_high);
  append_ascii_hex_(frame, length_low);
  for (uint8_t byte : info)
    append_ascii_hex_(frame, byte);

  uint32_t sum = 0;
  for (size_t i = 1; i < frame.size(); i++)
    sum += frame[i];
  uint16_t checksum = (0x10000 - (sum & 0xFFFF)) & 0xFFFF;
  append_ascii_hex_(frame, (checksum >> 8) & 0xFF);
  append_ascii_hex_(frame, checksum & 0xFF);
  frame.push_back(XY_EOI);
  return frame;
}

void XyBms::send_command(uint8_t cid2) {
  // Single-group commands carry the target battery address as INFO. System
  // parameter, manufactory and system commands have an empty INFO field.
  std::vector<uint8_t> info;
  if (cid2 == XY_CMD_ANALOG || cid2 == XY_CMD_ALARM || cid2 == XY_CMD_CHARGE_DISCHARGE_MGMT ||
      cid2 == XY_CMD_SERIAL_NUMBER || cid2 == XY_CMD_TURN_OFF || cid2 == XY_CMD_SOFTWARE_VERSION) {
    info.push_back(this->address_);
  }

  this->pending_cid2_ = cid2;

  if (this->flow_control_pin_ != nullptr)
    this->flow_control_pin_->digital_write(true);

  auto frame = this->build_frame_(XY_VER_REQUEST, this->address_, XY_CID1, cid2, info);
  ESP_LOGD(TAG, "Send command CID2=0x%02X: %s", cid2,
           format_hex_pretty_local_(frame.data(), frame.size()).c_str());  // NOLINT
  this->write_array(frame.data(), frame.size());
  this->flush();

  if (this->flow_control_pin_ != nullptr)
    this->flow_control_pin_->digital_write(false);
}

bool XyBms::parse_xy_bms_byte_(uint8_t byte) {
  if (byte == XY_SOI) {
    this->rx_buffer_.clear();
    this->rx_buffer_.push_back(byte);
    return true;
  }

  if (this->rx_buffer_.empty()) {
    // Ignore noise before the start of frame.
    return true;
  }

  this->rx_buffer_.push_back(byte);

  if (byte != XY_EOI) {
    if (this->rx_buffer_.size() > XY_MAX_FRAME_SIZE) {
      ESP_LOGW(TAG, "Frame too long, discarding %zu bytes", this->rx_buffer_.size());
      return false;
    }
    return true;
  }

  this->on_frame_(this->rx_buffer_);

  // return false to reset buffer
  return false;
}

void XyBms::on_frame_(const std::vector<uint8_t> &frame) {
  // Minimum frame: SOI + VER + ADR + CID1 + CID2 + LENGTH + CHKSUM + EOI
  if (frame.size() < 18) {
    ESP_LOGW(TAG, "Frame too short (%zu bytes), discarded", frame.size());
    return;
  }

  std::vector<uint8_t> header;
  if (!decode_ascii_hex_(&frame[1], 12, header)) {
    ESP_LOGW(TAG, "Frame header is not valid ASCII hex, discarded");
    return;
  }

  uint8_t ver = header[0];
  uint8_t adr = header[1];
  uint8_t cid1 = header[2];
  uint8_t rtn = header[3];
  uint8_t length_high = header[4];
  uint8_t length_low = header[5];

  if (cid1 != XY_CID1) {
    ESP_LOGW(TAG, "Unexpected CID1 0x%02X, discarded", cid1);
    return;
  }

  uint16_t lenid = (((uint16_t)(length_high & 0x0F)) << 8) | length_low;
  if (((length_high >> 4) & 0x0F) != length_checksum_(lenid)) {
    ESP_LOGW(TAG, "LCHKSUM check failed, discarded");
    return;
  }

  if (frame.size() != (size_t)(18 + lenid)) {
    ESP_LOGW(TAG, "Frame length mismatch: got %zu bytes, expected %u (LENID=%u)", frame.size(), 18 + lenid,
             lenid);
    return;
  }

  uint32_t sum = 0;
  for (size_t i = 1; i < frame.size() - 5; i++)
    sum += frame[i];
  uint16_t computed = (0x10000 - (sum & 0xFFFF)) & 0xFFFF;

  std::vector<uint8_t> checksum_bytes;
  if (!decode_ascii_hex_(&frame[frame.size() - 5], 4, checksum_bytes)) {
    ESP_LOGW(TAG, "Frame checksum is not valid ASCII hex, discarded");
    return;
  }
  uint16_t remote = (((uint16_t) checksum_bytes[0]) << 8) | checksum_bytes[1];
  if (computed != remote) {
    ESP_LOGW(TAG, "CHKSUM check failed! 0x%04X != 0x%04X", computed, remote);
    return;
  }

  ESP_LOGD(TAG, "RX (ADR=0x%02X RTN=0x%02X) <- %s", adr, rtn,
           format_hex_pretty_local_(&frame.front(), frame.size()).c_str());  // NOLINT

  // Any well-formed response proves the device is online.
  this->reset_online_status_tracker_();

  char protocol_version[8];
  snprintf(protocol_version, sizeof(protocol_version), "%u.%u", (ver >> 4) & 0x0F, ver & 0x0F);
  this->publish_state_(this->protocol_version_text_sensor_, protocol_version);

  if (rtn != 0x00) {
    ESP_LOGW(TAG, "Command 0x%02X failed: %s (0x%02X)", this->pending_cid2_, rtn_to_string_(rtn), rtn);
    this->request_next_in_chain_(this->pending_cid2_);
    return;
  }

  std::vector<uint8_t> info;
  if (lenid > 0 && !decode_ascii_hex_(&frame[13], lenid, info)) {
    ESP_LOGW(TAG, "Frame INFO is not valid ASCII hex, discarded");
    return;
  }

  this->on_xy_bms_data(this->pending_cid2_, info);
}

void XyBms::on_xy_bms_data(const uint8_t &cid2, const std::vector<uint8_t> &data) {
  this->reset_online_status_tracker_();

  switch (cid2) {
    case XY_CMD_ANALOG:
      this->on_analog_data_(data);
      break;
    case XY_CMD_ALARM:
      this->on_alarm_data_(data);
      break;
    case XY_CMD_SYSTEM_PARAMS:
      this->on_system_parameters_data_(data);
      break;
    case XY_CMD_MANUFACTORY:
      this->on_manufactory_data_(data);
      break;
    case XY_CMD_CHARGE_DISCHARGE_MGMT:
      this->on_charge_discharge_mgmt_data_(data);
      break;
    case XY_CMD_SERIAL_NUMBER:
      this->on_serial_number_data_(data);
      break;
    case XY_CMD_SOFTWARE_VERSION:
      this->on_software_version_data_(data);
      break;
    case XY_CMD_SYSTEM_ANALOG:
      this->on_system_analog_data_(data);
      break;
    case XY_CMD_SYSTEM_ALARM:
      this->on_system_alarm_data_(data);
      break;
    case XY_CMD_SYSTEM_CHARGE_DISCHARGE:
      this->on_system_charge_discharge_data_(data);
      break;
    case XY_CMD_TURN_OFF:
      ESP_LOGI(TAG, "Turn off command acknowledged");
      break;
    default:
      ESP_LOGW(TAG, "Unhandled response (CID2 0x%02X) received", cid2);
      break;
  }

  this->request_next_in_chain_(cid2);
}

void XyBms::request_next_in_chain_(uint8_t just_completed_cid2) {
  switch (just_completed_cid2) {
    case XY_CMD_ANALOG:
      this->send_command(XY_CMD_ALARM);
      break;
    case XY_CMD_ALARM:
      this->send_command(XY_CMD_CHARGE_DISCHARGE_MGMT);
      break;
    case XY_CMD_CHARGE_DISCHARGE_MGMT:
      if (!this->serial_number_received_) {
        this->send_command(XY_CMD_SERIAL_NUMBER);
      } else if (!this->manufactory_received_) {
        this->send_command(XY_CMD_MANUFACTORY);
      } else if (!this->software_version_received_) {
        this->send_command(XY_CMD_SOFTWARE_VERSION);
      } else if (!this->system_parameters_received_) {
        this->send_command(XY_CMD_SYSTEM_PARAMS);
      } else if (this->query_system_info_) {
        this->send_command(XY_CMD_SYSTEM_ANALOG);
      }
      break;
    case XY_CMD_SERIAL_NUMBER:
      if (!this->manufactory_received_) {
        this->send_command(XY_CMD_MANUFACTORY);
      } else if (!this->software_version_received_) {
        this->send_command(XY_CMD_SOFTWARE_VERSION);
      } else if (!this->system_parameters_received_) {
        this->send_command(XY_CMD_SYSTEM_PARAMS);
      } else if (this->query_system_info_) {
        this->send_command(XY_CMD_SYSTEM_ANALOG);
      }
      break;
    case XY_CMD_MANUFACTORY:
      if (!this->software_version_received_) {
        this->send_command(XY_CMD_SOFTWARE_VERSION);
      } else if (!this->system_parameters_received_) {
        this->send_command(XY_CMD_SYSTEM_PARAMS);
      } else if (this->query_system_info_) {
        this->send_command(XY_CMD_SYSTEM_ANALOG);
      }
      break;
    case XY_CMD_SOFTWARE_VERSION:
      if (!this->system_parameters_received_) {
        this->send_command(XY_CMD_SYSTEM_PARAMS);
      } else if (this->query_system_info_) {
        this->send_command(XY_CMD_SYSTEM_ANALOG);
      }
      break;
    case XY_CMD_SYSTEM_PARAMS:
      if (this->query_system_info_) {
        this->send_command(XY_CMD_SYSTEM_ANALOG);
      }
      break;
    case XY_CMD_SYSTEM_ANALOG:
      this->send_command(XY_CMD_SYSTEM_ALARM);
      break;
    case XY_CMD_SYSTEM_ALARM:
      this->send_command(XY_CMD_SYSTEM_CHARGE_DISCHARGE);
      break;
    case XY_CMD_SYSTEM_CHARGE_DISCHARGE:
    case XY_CMD_TURN_OFF:
    default:
      break;
  }
}

static uint16_t xy_get_16bit(const std::vector<uint8_t> &data, size_t i) {
  return (((uint16_t) data[i]) << 8) | data[i + 1];
}

static uint32_t xy_get_24bit(const std::vector<uint8_t> &data, size_t i) {
  return (((uint32_t) data[i]) << 16) | (((uint32_t) data[i + 1]) << 8) | data[i + 2];
}

static float xy_to_temperature(uint16_t raw) { return ((float) ((int16_t) raw) - 2731.0f) * 0.1f; }

void XyBms::on_analog_data_(const std::vector<uint8_t> &data) {
  ESP_LOGI(TAG, "Analog frame (%zu bytes) received", data.size());
  ESP_LOGVV(TAG, "  %s", format_hex_pretty_local_(&data.front(), data.size()).c_str());  // NOLINT

  // INFO = INFOFLAG + command value + payload
  if (data.size() < 2) {
    ESP_LOGW(TAG, "Skipping analog frame because of invalid length: %zu", data.size());
    return;
  }
  size_t at = 2;

  if (data.size() < at + 1) {
    ESP_LOGW(TAG, "Skipping analog frame because of invalid length: %zu", data.size());
    return;
  }
  uint8_t cells = data[at++];
  if (cells == 0 || cells > 16 || data.size() < at + (size_t) cells * 2 + 1) {
    ESP_LOGW(TAG, "Skipping analog frame because of invalid cell count: %u", cells);
    return;
  }

  float min_cell_voltage = 100.0f;
  float max_cell_voltage = -100.0f;
  float average_cell_voltage = 0.0f;
  uint8_t min_voltage_cell = 0;
  uint8_t max_voltage_cell = 0;
  for (uint8_t i = 0; i < cells; i++) {
    float cell_voltage = (float) xy_get_16bit(data, at + (i * 2)) * 0.001f;
    average_cell_voltage += cell_voltage;
    if (cell_voltage < min_cell_voltage) {
      min_cell_voltage = cell_voltage;
      min_voltage_cell = i + 1;
    }
    if (cell_voltage > max_cell_voltage) {
      max_cell_voltage = cell_voltage;
      max_voltage_cell = i + 1;
    }
    this->publish_state_(this->cells_[i].cell_voltage_sensor_, cell_voltage);
  }
  average_cell_voltage = average_cell_voltage / cells;
  at += (size_t) cells * 2;

  this->publish_state_(this->min_cell_voltage_sensor_, min_cell_voltage);
  this->publish_state_(this->max_cell_voltage_sensor_, max_cell_voltage);
  this->publish_state_(this->max_voltage_cell_sensor_, (float) max_voltage_cell);
  this->publish_state_(this->min_voltage_cell_sensor_, (float) min_voltage_cell);
  this->publish_state_(this->delta_cell_voltage_sensor_, max_cell_voltage - min_cell_voltage);
  this->publish_state_(this->average_cell_voltage_sensor_, average_cell_voltage);
  this->publish_state_(this->battery_strings_sensor_, (float) cells);

  uint8_t temperatures = data[at++];
  if (temperatures > 6 || data.size() < at + (size_t) temperatures * 2 + 11) {
    ESP_LOGW(TAG, "Skipping analog frame because of invalid temperature count: %u", temperatures);
    return;
  }
  this->publish_state_(this->temperature_sensors_sensor_, (float) temperatures);
  for (uint8_t i = 0; i < temperatures; i++) {
    this->publish_state_(this->temperatures_[i].temperature_sensor_,
                         xy_to_temperature(xy_get_16bit(data, at + (i * 2))));
  }
  at += (size_t) temperatures * 2;

  // Current: signed, XY firmware transmits milliamps (amps = raw * 0.001).
  // Some firmware flips the sign bit of this field at random while the
  // charge/discharge status bits stay correct, so when the direction from
  // the last alarm frame is known, force the sign to match it and keep
  // only the magnitude from this frame.
  float raw_current = (float) ((int16_t) xy_get_16bit(data, at)) * 0.001f;
  float current = raw_current;
  if (this->current_direction_ != 0) {
    current = (float) this->current_direction_ * std::abs(raw_current);
    if ((raw_current > 0.5f && this->current_direction_ < 0) ||
        (raw_current < -0.5f && this->current_direction_ > 0)) {
      ESP_LOGW(TAG, "Correcting flipped analog current sign: raw %.2f A, direction %d, reporting %.2f A",
               raw_current, (int) this->current_direction_, current);
    }
  }
  float total_voltage = (float) xy_get_16bit(data, at + 2) * 0.001f;
  float power = total_voltage * current;
  this->publish_state_(this->current_sensor_, current);
  this->publish_state_(this->total_voltage_sensor_, total_voltage);
  this->publish_state_(this->power_sensor_, power);
  this->publish_state_(this->charging_power_sensor_, std::max(0.0f, power));
  this->publish_state_(this->discharging_power_sensor_, std::abs(std::min(0.0f, power)));

  float remain1 = (float) xy_get_16bit(data, at + 4) * 0.001f;
  uint8_t user_items = data[at + 6];
  float total1 = (float) xy_get_16bit(data, at + 7) * 0.001f;
  this->publish_state_(this->charging_cycles_sensor_, (float) xy_get_16bit(data, at + 9));

  float capacity_remaining = remain1;
  float nominal_capacity = total1;
  if (user_items > 2) {
    // Batteries bigger than 65 Ah report 0xFFFF in the 2-byte fields and use
    // 3-byte mAh fields instead.
    if (data.size() < at + 17) {
      ESP_LOGW(TAG, "Skipping extended capacity fields because of invalid length: %zu", data.size());
      return;
    }
    capacity_remaining = (float) xy_get_24bit(data, at + 11) * 0.001f;
    nominal_capacity = (float) xy_get_24bit(data, at + 14) * 0.001f;
  }
  this->publish_state_(this->capacity_remaining_sensor_, capacity_remaining);
  this->publish_state_(this->nominal_capacity_sensor_, nominal_capacity);
  if (nominal_capacity > 0.0f) {
    float soc = capacity_remaining / nominal_capacity * 100.0f;
    this->publish_state_(this->state_of_charge_sensor_, std::min(100.0f, std::max(0.0f, soc)));
  }
}

void XyBms::on_alarm_data_(const std::vector<uint8_t> &data) {
  ESP_LOGI(TAG, "Alarm frame (%zu bytes) received", data.size());
  ESP_LOGVV(TAG, "  %s", format_hex_pretty_local_(&data.front(), data.size()).c_str());  // NOLINT

  // INFO = DATAFLAG + command value + payload
  if (data.size() < 2) {
    ESP_LOGW(TAG, "Skipping alarm frame because of invalid length: %zu", data.size());
    return;
  }
  size_t at = 2;

  if (data.size() < at + 1) {
    ESP_LOGW(TAG, "Skipping alarm frame because of invalid length: %zu", data.size());
    return;
  }
  uint8_t cells = data[at++];
  if (cells == 0 || cells > 16 || data.size() < at + (size_t) cells + 1) {
    ESP_LOGW(TAG, "Skipping alarm frame because of invalid cell count: %u", cells);
    return;
  }

  std::string errors;
  auto append_error = [&](const std::string &message) {
    if (!errors.empty())
      errors += ";";
    errors += message;
  };
  auto flag_to_string = [&](uint8_t flag) -> const char * {
    switch (flag) {
      case 0x01:
        return "low";
      case 0x02:
        return "high";
      case 0xF0:
        return "error";
      default:
        return "unknown";
    }
  };

  char buf[64];
  for (uint8_t i = 0; i < cells; i++) {
    uint8_t flag = data[at + i];
    if (flag != 0x00) {
      snprintf(buf, sizeof(buf), "Cell %u voltage %s", i + 1, flag_to_string(flag));
      append_error(buf);
    }
  }
  at += cells;

  uint8_t temperatures = data[at++];
  if (temperatures > 6 || data.size() < at + (size_t) temperatures + 8) {
    ESP_LOGW(TAG, "Skipping alarm frame because of invalid temperature count: %u", temperatures);
    return;
  }
  for (uint8_t i = 0; i < temperatures; i++) {
    uint8_t flag = data[at + i];
    if (flag != 0x00) {
      snprintf(buf, sizeof(buf), "Temperature %u %s", i + 1, flag_to_string(flag));
      append_error(buf);
    }
  }
  at += temperatures;

  uint8_t charge_current_flag = data[at++];
  uint8_t module_voltage_flag = data[at++];
  uint8_t discharge_current_flag = data[at++];
  if (charge_current_flag != 0x00) {
    snprintf(buf, sizeof(buf), "Charge current %s", flag_to_string(charge_current_flag));
    append_error(buf);
  }
  if (module_voltage_flag != 0x00) {
    snprintf(buf, sizeof(buf), "Module voltage %s", flag_to_string(module_voltage_flag));
    append_error(buf);
  }
  if (discharge_current_flag != 0x00) {
    snprintf(buf, sizeof(buf), "Discharge current %s", flag_to_string(discharge_current_flag));
    append_error(buf);
  }

  uint8_t status1 = data[at++];
  uint8_t status2 = data[at++];
  uint8_t status3 = data[at++];
  uint8_t status4 = data[at++];
  uint8_t status5 = data[at++];

  this->publish_state_(this->status_1_bitmask_sensor_, (float) status1);
  this->publish_state_(this->status_2_bitmask_sensor_, (float) status2);
  this->publish_state_(this->status_3_bitmask_sensor_, (float) status3);
  this->publish_state_(this->status_4_bitmask_sensor_, (float) status4);
  this->publish_state_(this->status_5_bitmask_sensor_, (float) status5);

  // Status 1: protection flags
  this->publish_state_(this->module_under_voltage_binary_sensor_, status1 & (1 << 7));
  this->publish_state_(this->charge_over_temperature_binary_sensor_, status1 & (1 << 6));
  this->publish_state_(this->discharge_over_temperature_binary_sensor_, status1 & (1 << 5));
  this->publish_state_(this->discharge_overcurrent_binary_sensor_, status1 & (1 << 4));
  this->publish_state_(this->charge_overcurrent_binary_sensor_, status1 & (1 << 2));
  this->publish_state_(this->cell_under_voltage_binary_sensor_, status1 & (1 << 1));
  this->publish_state_(this->module_over_voltage_binary_sensor_, status1 & (1 << 0));
  if (status1 & (1 << 7))
    append_error("Module under-voltage (UV)");
  if (status1 & (1 << 6))
    append_error("Charge over-temperature");
  if (status1 & (1 << 5))
    append_error("Discharge over-temperature");
  if (status1 & (1 << 4))
    append_error("Discharge overcurrent (DOC)");
  if (status1 & (1 << 2))
    append_error("Charge overcurrent (COC)");
  if (status1 & (1 << 1))
    append_error("Cell under-voltage");
  if (status1 & (1 << 0))
    append_error("Module over-voltage (OV)");

  // Status 2: MOSFET states
  this->publish_state_(this->using_battery_module_power_binary_sensor_, status2 & (1 << 3));
  this->publish_state_(this->discharge_mosfet_binary_sensor_, status2 & (1 << 2));
  this->publish_state_(this->charge_mosfet_binary_sensor_, status2 & (1 << 1));
  this->publish_state_(this->pre_mosfet_binary_sensor_, status2 & (1 << 0));

  // Status 3: running states
  bool charging = (status3 & (1 << 7)) != 0;
  bool discharging = (status3 & (1 << 6)) != 0;
  this->publish_state_(this->charging_binary_sensor_, charging);
  this->publish_state_(this->discharging_binary_sensor_, discharging);
  // Remember the direction so the next analog frame can correct a flipped
  // current sign. Both bits set is ambiguous, so fall back to the raw sign.
  if (charging && !discharging) {
    this->current_direction_ = 1;
  } else if (discharging && !charging) {
    this->current_direction_ = -1;
  } else {
    this->current_direction_ = 0;
  }
  this->publish_state_(this->heater_binary_sensor_, status3 & (1 << 5));
  this->publish_state_(this->fully_charged_binary_sensor_, status3 & (1 << 3));
  this->publish_state_(this->buzzer_binary_sensor_, status3 & (1 << 0));

  // Status 4/5: per-cell failure flags (cells 1-8 / 9-16)
  bool cell_failure = false;
  for (uint8_t i = 0; i < 8; i++) {
    if (status4 & (1 << i)) {
      cell_failure = true;
      snprintf(buf, sizeof(buf), "Cell %u failure", i + 1);
      append_error(buf);
    }
    if (status5 & (1 << i)) {
      cell_failure = true;
      snprintf(buf, sizeof(buf), "Cell %u failure", i + 9);
      append_error(buf);
    }
  }
  this->publish_state_(this->cell_failure_binary_sensor_, cell_failure);

  this->publish_state_(this->errors_text_sensor_, errors);
}

void XyBms::on_system_parameters_data_(const std::vector<uint8_t> &data) {
  ESP_LOGI(TAG, "System parameter frame (%zu bytes) received", data.size());
  ESP_LOGVV(TAG, "  %s", format_hex_pretty_local_(&data.front(), data.size()).c_str());  // NOLINT

  // INFO = INFOFLAG + 12 x 2-byte parameters
  if (data.size() < 25) {
    ESP_LOGW(TAG, "Skipping system parameter frame because of invalid length: %zu", data.size());
    return;
  }
  size_t at = 1;

  this->publish_state_(this->cell_high_voltage_limit_sensor_, (float) xy_get_16bit(data, at + 0) * 0.001f);
  this->publish_state_(this->cell_low_voltage_limit_sensor_, (float) xy_get_16bit(data, at + 2) * 0.001f);
  this->publish_state_(this->cell_under_voltage_limit_sensor_, (float) xy_get_16bit(data, at + 4) * 0.001f);
  this->publish_state_(this->charge_high_temperature_limit_sensor_, xy_to_temperature(xy_get_16bit(data, at + 6)));
  this->publish_state_(this->charge_low_temperature_limit_sensor_, xy_to_temperature(xy_get_16bit(data, at + 8)));
  this->publish_state_(this->charge_current_limit_sensor_, (float) ((int16_t) xy_get_16bit(data, at + 10)) * 0.01f);
  this->publish_state_(this->module_high_voltage_limit_sensor_, (float) xy_get_16bit(data, at + 12) * 0.001f);
  this->publish_state_(this->module_low_voltage_limit_sensor_, (float) xy_get_16bit(data, at + 14) * 0.001f);
  this->publish_state_(this->module_under_voltage_limit_sensor_, (float) xy_get_16bit(data, at + 16) * 0.001f);
  this->publish_state_(this->discharge_high_temperature_limit_sensor_,
                       xy_to_temperature(xy_get_16bit(data, at + 18)));
  this->publish_state_(this->discharge_low_temperature_limit_sensor_,
                       xy_to_temperature(xy_get_16bit(data, at + 20)));
  this->publish_state_(this->discharge_current_limit_sensor_,
                       (float) ((int16_t) xy_get_16bit(data, at + 22)) * 0.01f);

  this->system_parameters_received_ = true;
}

void XyBms::on_manufactory_data_(const std::vector<uint8_t> &data) {
  ESP_LOGI(TAG, "Manufactory frame (%zu bytes) received", data.size());
  ESP_LOGVV(TAG, "  %s", format_hex_pretty_local_(&data.front(), data.size()).c_str());  // NOLINT

  // INFO = battery name (10) + software version (2) + manufacturer name (20)
  if (data.size() < 32) {
    ESP_LOGW(TAG, "Skipping manufactory frame because of invalid length: %zu", data.size());
    return;
  }

  this->publish_state_(this->device_model_text_sensor_, trim_ascii_(&data[0], 10));
  ESP_LOGD(TAG, "  Embedded software version bytes: %s", bytes_to_hex_(&data[10], 2).c_str());
  this->publish_state_(this->manufacturer_name_text_sensor_, trim_ascii_(&data[12], 20));

  this->manufactory_received_ = true;
}

void XyBms::on_charge_discharge_mgmt_data_(const std::vector<uint8_t> &data) {
  ESP_LOGI(TAG, "Charge/discharge management frame (%zu bytes) received", data.size());
  ESP_LOGVV(TAG, "  %s", format_hex_pretty_local_(&data.front(), data.size()).c_str());  // NOLINT

  // INFO = command value + charge voltage (2) + discharge voltage (2) +
  //        max charge current (2) + max discharge current (2) + status (1)
  if (data.size() < 10) {
    ESP_LOGW(TAG, "Skipping charge/discharge management frame because of invalid length: %zu", data.size());
    return;
  }

  this->publish_state_(this->charge_voltage_limit_sensor_, (float) xy_get_16bit(data, 1) * 0.001f);
  this->publish_state_(this->discharge_voltage_limit_sensor_, (float) xy_get_16bit(data, 3) * 0.001f);
  this->publish_state_(this->max_charge_current_sensor_, (float) ((int16_t) xy_get_16bit(data, 5)) * 0.1f);
  this->publish_state_(this->max_discharge_current_sensor_, (float) ((int16_t) xy_get_16bit(data, 7)) * 0.1f);

  uint8_t status = data[9];
  this->publish_state_(this->charge_discharge_status_bitmask_sensor_, (float) status);
  this->publish_state_(this->charge_enable_binary_sensor_, status & (1 << 7));
  this->publish_state_(this->discharge_enable_binary_sensor_, status & (1 << 6));
  this->publish_state_(this->charge_immediately_1_binary_sensor_, status & (1 << 5));
  this->publish_state_(this->charge_immediately_2_binary_sensor_, status & (1 << 4));
  this->publish_state_(this->full_charge_request_binary_sensor_, status & (1 << 3));
}

void XyBms::on_serial_number_data_(const std::vector<uint8_t> &data) {
  ESP_LOGI(TAG, "Serial number frame (%zu bytes) received", data.size());
  ESP_LOGVV(TAG, "  %s", format_hex_pretty_local_(&data.front(), data.size()).c_str());  // NOLINT

  // INFO = command value + serial number (16 ASCII)
  if (data.size() < 17) {
    ESP_LOGW(TAG, "Skipping serial number frame because of invalid length: %zu", data.size());
    return;
  }

  this->publish_state_(this->serial_number_text_sensor_, trim_ascii_(&data[1], 16));

  this->serial_number_received_ = true;
}

void XyBms::on_software_version_data_(const std::vector<uint8_t> &data) {
  ESP_LOGI(TAG, "Software version frame (%zu bytes) received", data.size());
  ESP_LOGVV(TAG, "  %s", format_hex_pretty_local_(&data.front(), data.size()).c_str());  // NOLINT

  // INFO = command value + manufacture version (2) + main line version (3)
  if (data.size() < 6) {
    ESP_LOGW(TAG, "Skipping software version frame because of invalid length: %zu", data.size());
    return;
  }

  this->publish_state_(this->software_version_text_sensor_, bytes_to_hex_(&data[1], 5));

  this->software_version_received_ = true;
}

void XyBms::on_system_analog_data_(const std::vector<uint8_t> &data) {
  ESP_LOGI(TAG, "System analog frame (%zu bytes) received", data.size());
  ESP_LOGVV(TAG, "  %s", format_hex_pretty_local_(&data.front(), data.size()).c_str());  // NOLINT

  if (data.size() < 49) {
    ESP_LOGW(TAG, "Skipping system analog frame because of invalid length: %zu", data.size());
    return;
  }

  auto publish_voltage = [&](sensor::Sensor *sensor, size_t i) {
    uint16_t raw = xy_get_16bit(data, i);
    this->publish_state_(sensor, (raw == 0xFFFF) ? NAN : (float) raw * 0.001f);
  };
  auto publish_temperature = [&](sensor::Sensor *sensor, size_t i) {
    uint16_t raw = xy_get_16bit(data, i);
    this->publish_state_(sensor, (raw == 0xFFFF) ? NAN : xy_to_temperature(raw));
  };

  publish_voltage(this->system_average_module_voltage_sensor_, 0);
  uint16_t current_raw = xy_get_16bit(data, 2);
  this->publish_state_(this->system_total_current_sensor_,
                       (current_raw == 0xFFFF) ? NAN : (float) ((int16_t) current_raw) * 0.01f);
  this->publish_state_(this->system_average_state_of_charge_sensor_,
                       (data[4] == 0xFF) ? NAN : (float) data[4]);
  uint16_t avg_cycles = xy_get_16bit(data, 5);
  this->publish_state_(this->system_average_cycle_number_sensor_,
                       (avg_cycles == 0xFFFF) ? NAN : (float) avg_cycles);
  uint16_t max_cycles = xy_get_16bit(data, 7);
  this->publish_state_(this->system_max_cycle_number_sensor_, (max_cycles == 0xFFFF) ? NAN : (float) max_cycles);
  this->publish_state_(this->system_average_state_of_health_sensor_, (data[9] == 0xFF) ? NAN : (float) data[9]);
  this->publish_state_(this->system_min_state_of_health_sensor_, (data[10] == 0xFF) ? NAN : (float) data[10]);

  publish_voltage(this->system_max_cell_voltage_sensor_, 11);
  this->publish_state_(this->system_max_cell_voltage_module_sensor_, (float) xy_get_16bit(data, 13));
  publish_voltage(this->system_min_cell_voltage_sensor_, 15);
  this->publish_state_(this->system_min_cell_voltage_module_sensor_, (float) xy_get_16bit(data, 17));

  publish_temperature(this->system_average_cell_temperature_sensor_, 19);
  publish_temperature(this->system_max_cell_temperature_sensor_, 21);
  this->publish_state_(this->system_max_cell_temperature_module_sensor_, (float) xy_get_16bit(data, 23));
  publish_temperature(this->system_min_cell_temperature_sensor_, 25);
  this->publish_state_(this->system_min_cell_temperature_module_sensor_, (float) xy_get_16bit(data, 27));

  publish_temperature(this->system_average_mosfet_temperature_sensor_, 29);
  publish_temperature(this->system_max_mosfet_temperature_sensor_, 31);
  this->publish_state_(this->system_max_mosfet_temperature_module_sensor_, (float) xy_get_16bit(data, 33));
  publish_temperature(this->system_min_mosfet_temperature_sensor_, 35);
  this->publish_state_(this->system_min_mosfet_temperature_module_sensor_, (float) xy_get_16bit(data, 37));

  publish_temperature(this->system_average_bms_temperature_sensor_, 39);
  publish_temperature(this->system_max_bms_temperature_sensor_, 41);
  this->publish_state_(this->system_max_bms_temperature_module_sensor_, (float) xy_get_16bit(data, 43));
  publish_temperature(this->system_min_bms_temperature_sensor_, 45);
  this->publish_state_(this->system_min_bms_temperature_module_sensor_, (float) xy_get_16bit(data, 47));
}

void XyBms::on_system_alarm_data_(const std::vector<uint8_t> &data) {
  ESP_LOGI(TAG, "System alarm frame (%zu bytes) received", data.size());
  ESP_LOGVV(TAG, "  %s", format_hex_pretty_local_(&data.front(), data.size()).c_str());  // NOLINT

  if (data.size() < 4) {
    ESP_LOGW(TAG, "Skipping system alarm frame because of invalid length: %zu", data.size());
    return;
  }

  uint8_t alarm1 = data[0];
  uint8_t alarm2 = data[1];
  uint8_t protect1 = data[2];
  uint8_t protect2 = data[3];

  this->publish_state_(this->system_alarm_1_bitmask_sensor_, (float) alarm1);
  this->publish_state_(this->system_alarm_2_bitmask_sensor_, (float) alarm2);
  this->publish_state_(this->system_protect_1_bitmask_sensor_, (float) protect1);
  this->publish_state_(this->system_protect_2_bitmask_sensor_, (float) protect2);

  this->publish_state_(this->system_module_high_voltage_alarm_binary_sensor_, alarm1 & (1 << 7));
  this->publish_state_(this->system_module_low_voltage_alarm_binary_sensor_, alarm1 & (1 << 6));
  this->publish_state_(this->system_cell_high_voltage_alarm_binary_sensor_, alarm1 & (1 << 5));
  this->publish_state_(this->system_cell_low_voltage_alarm_binary_sensor_, alarm1 & (1 << 4));
  this->publish_state_(this->system_cell_high_temperature_alarm_binary_sensor_, alarm1 & (1 << 3));
  this->publish_state_(this->system_cell_low_temperature_alarm_binary_sensor_, alarm1 & (1 << 2));
  this->publish_state_(this->system_mosfet_high_temperature_alarm_binary_sensor_, alarm1 & (1 << 1));
  this->publish_state_(this->system_cell_voltage_difference_alarm_binary_sensor_, alarm1 & (1 << 0));

  this->publish_state_(this->system_cell_temperature_difference_alarm_binary_sensor_, alarm2 & (1 << 7));
  this->publish_state_(this->system_charge_high_current_alarm_binary_sensor_, alarm2 & (1 << 6));
  this->publish_state_(this->system_discharge_high_current_alarm_binary_sensor_, alarm2 & (1 << 5));
  this->publish_state_(this->system_internal_communication_failure_binary_sensor_, alarm2 & (1 << 4));

  this->publish_state_(this->system_module_over_voltage_protection_binary_sensor_, protect1 & (1 << 7));
  this->publish_state_(this->system_module_under_voltage_protection_binary_sensor_, protect1 & (1 << 6));
  this->publish_state_(this->system_cell_over_voltage_protection_binary_sensor_, protect1 & (1 << 5));
  this->publish_state_(this->system_cell_under_voltage_protection_binary_sensor_, protect1 & (1 << 4));
  this->publish_state_(this->system_cell_over_temperature_protection_binary_sensor_, protect1 & (1 << 3));
  this->publish_state_(this->system_cell_under_temperature_protection_binary_sensor_, protect1 & (1 << 2));
  this->publish_state_(this->system_mosfet_over_temperature_protection_binary_sensor_, protect1 & (1 << 1));

  this->publish_state_(this->system_charge_overcurrent_protection_binary_sensor_, protect2 & (1 << 6));
  this->publish_state_(this->system_discharge_overcurrent_protection_binary_sensor_, protect2 & (1 << 5));
  this->publish_state_(this->system_bms_error_protection_binary_sensor_, protect2 & (1 << 3));
}

void XyBms::on_system_charge_discharge_data_(const std::vector<uint8_t> &data) {
  ESP_LOGI(TAG, "System charge/discharge frame (%zu bytes) received", data.size());
  ESP_LOGVV(TAG, "  %s", format_hex_pretty_local_(&data.front(), data.size()).c_str());  // NOLINT

  if (data.size() < 9) {
    ESP_LOGW(TAG, "Skipping system charge/discharge frame because of invalid length: %zu", data.size());
    return;
  }

  this->publish_state_(this->system_charge_voltage_limit_sensor_, (float) xy_get_16bit(data, 0) * 0.001f);
  this->publish_state_(this->system_discharge_voltage_limit_sensor_, (float) xy_get_16bit(data, 2) * 0.001f);
  this->publish_state_(this->system_max_charge_current_sensor_,
                       (float) ((int16_t) xy_get_16bit(data, 4)) * 0.1f);
  this->publish_state_(this->system_max_discharge_current_sensor_,
                       (float) ((int16_t) xy_get_16bit(data, 6)) * 0.1f);

  uint8_t status = data[8];
  this->publish_state_(this->system_charge_discharge_status_bitmask_sensor_, (float) status);
  this->publish_state_(this->system_charge_enable_binary_sensor_, status & (1 << 7));
  this->publish_state_(this->system_discharge_enable_binary_sensor_, status & (1 << 6));
  this->publish_state_(this->system_charge_immediately_binary_sensor_, status & (1 << 5));
  this->publish_state_(this->system_full_charge_request_binary_sensor_, status & (1 << 4));
}

void XyBms::track_online_status_() {
  if (this->no_response_count_ < MAX_NO_RESPONSE_COUNT) {
    this->no_response_count_++;
  }
  if (this->no_response_count_ == MAX_NO_RESPONSE_COUNT) {
    this->publish_device_unavailable_();
    this->no_response_count_++;
  }
}

void XyBms::reset_online_status_tracker_() {
  this->no_response_count_ = 0;
  this->publish_state_(this->online_status_binary_sensor_, true);
}

void XyBms::publish_device_unavailable_() {
  this->publish_state_(this->online_status_binary_sensor_, false);
  this->publish_state_(this->errors_text_sensor_, "Offline");

  this->publish_state_(state_of_charge_sensor_, NAN);
  this->publish_state_(total_voltage_sensor_, NAN);
  this->publish_state_(current_sensor_, NAN);
  this->publish_state_(power_sensor_, NAN);
  this->publish_state_(charging_power_sensor_, NAN);
  this->publish_state_(discharging_power_sensor_, NAN);
  this->publish_state_(nominal_capacity_sensor_, NAN);
  this->publish_state_(capacity_remaining_sensor_, NAN);
  this->publish_state_(charging_cycles_sensor_, NAN);
  this->publish_state_(min_cell_voltage_sensor_, NAN);
  this->publish_state_(max_cell_voltage_sensor_, NAN);
  this->publish_state_(min_voltage_cell_sensor_, NAN);
  this->publish_state_(max_voltage_cell_sensor_, NAN);
  this->publish_state_(delta_cell_voltage_sensor_, NAN);
  this->publish_state_(average_cell_voltage_sensor_, NAN);
  this->publish_state_(battery_strings_sensor_, NAN);
  this->publish_state_(temperature_sensors_sensor_, NAN);
  this->publish_state_(charge_voltage_limit_sensor_, NAN);
  this->publish_state_(discharge_voltage_limit_sensor_, NAN);
  this->publish_state_(max_charge_current_sensor_, NAN);
  this->publish_state_(max_discharge_current_sensor_, NAN);
  this->publish_state_(charge_discharge_status_bitmask_sensor_, NAN);
  this->publish_state_(status_1_bitmask_sensor_, NAN);
  this->publish_state_(status_2_bitmask_sensor_, NAN);
  this->publish_state_(status_3_bitmask_sensor_, NAN);
  this->publish_state_(status_4_bitmask_sensor_, NAN);
  this->publish_state_(status_5_bitmask_sensor_, NAN);

  for (auto &temperature : this->temperatures_) {
    this->publish_state_(temperature.temperature_sensor_, NAN);
  }

  for (auto &cell : this->cells_) {
    this->publish_state_(cell.cell_voltage_sensor_, NAN);
  }
}

void XyBms::dump_config() {  // NOLINT(google-readability-function-size,readability-function-size)
  ESP_LOGCONFIG(TAG, "XyBms:");
  ESP_LOGCONFIG(TAG, "  Address: 0x%02X", this->address_);
  ESP_LOGCONFIG(TAG, "  Query system info: %s", YESNO(this->query_system_info_));
  LOG_PIN("  Flow Control Pin: ", this->flow_control_pin_);
  ESP_LOGCONFIG(TAG, "  RX timeout: %d ms", this->rx_timeout_);

  LOG_BINARY_SENSOR("", "Online status", this->online_status_binary_sensor_);
  LOG_BINARY_SENSOR("", "Charging", this->charging_binary_sensor_);
  LOG_BINARY_SENSOR("", "Discharging", this->discharging_binary_sensor_);
  LOG_BINARY_SENSOR("", "Charge MOSFET", this->charge_mosfet_binary_sensor_);
  LOG_BINARY_SENSOR("", "Discharge MOSFET", this->discharge_mosfet_binary_sensor_);
  LOG_BINARY_SENSOR("", "Pre MOSFET", this->pre_mosfet_binary_sensor_);
  LOG_BINARY_SENSOR("", "Using battery module power", this->using_battery_module_power_binary_sensor_);
  LOG_BINARY_SENSOR("", "Fully charged", this->fully_charged_binary_sensor_);
  LOG_BINARY_SENSOR("", "Buzzer", this->buzzer_binary_sensor_);
  LOG_BINARY_SENSOR("", "Heater", this->heater_binary_sensor_);
  LOG_BINARY_SENSOR("", "Module under-voltage", this->module_under_voltage_binary_sensor_);
  LOG_BINARY_SENSOR("", "Charge over-temperature", this->charge_over_temperature_binary_sensor_);
  LOG_BINARY_SENSOR("", "Discharge over-temperature", this->discharge_over_temperature_binary_sensor_);
  LOG_BINARY_SENSOR("", "Discharge overcurrent", this->discharge_overcurrent_binary_sensor_);
  LOG_BINARY_SENSOR("", "Charge overcurrent", this->charge_overcurrent_binary_sensor_);
  LOG_BINARY_SENSOR("", "Cell under-voltage", this->cell_under_voltage_binary_sensor_);
  LOG_BINARY_SENSOR("", "Module over-voltage", this->module_over_voltage_binary_sensor_);
  LOG_BINARY_SENSOR("", "Charge enable", this->charge_enable_binary_sensor_);
  LOG_BINARY_SENSOR("", "Discharge enable", this->discharge_enable_binary_sensor_);
  LOG_BINARY_SENSOR("", "Charge immediately 1", this->charge_immediately_1_binary_sensor_);
  LOG_BINARY_SENSOR("", "Charge immediately 2", this->charge_immediately_2_binary_sensor_);
  LOG_BINARY_SENSOR("", "Full charge request", this->full_charge_request_binary_sensor_);
  LOG_BINARY_SENSOR("", "Cell failure", this->cell_failure_binary_sensor_);

  LOG_SENSOR("", "State of charge", this->state_of_charge_sensor_);
  LOG_SENSOR("", "Total voltage", this->total_voltage_sensor_);
  LOG_SENSOR("", "Current", this->current_sensor_);
  LOG_SENSOR("", "Power", this->power_sensor_);
  LOG_SENSOR("", "Charging power", this->charging_power_sensor_);
  LOG_SENSOR("", "Discharging power", this->discharging_power_sensor_);
  LOG_SENSOR("", "Nominal capacity", this->nominal_capacity_sensor_);
  LOG_SENSOR("", "Capacity remaining", this->capacity_remaining_sensor_);
  LOG_SENSOR("", "Charging cycles", this->charging_cycles_sensor_);
  LOG_SENSOR("", "Min cell voltage", this->min_cell_voltage_sensor_);
  LOG_SENSOR("", "Max cell voltage", this->max_cell_voltage_sensor_);
  LOG_SENSOR("", "Min voltage cell", this->min_voltage_cell_sensor_);
  LOG_SENSOR("", "Max voltage cell", this->max_voltage_cell_sensor_);
  LOG_SENSOR("", "Delta cell voltage", this->delta_cell_voltage_sensor_);
  LOG_SENSOR("", "Average cell voltage", this->average_cell_voltage_sensor_);
  LOG_SENSOR("", "Battery strings", this->battery_strings_sensor_);
  LOG_SENSOR("", "Temperature sensors", this->temperature_sensors_sensor_);
  LOG_SENSOR("", "Charge voltage limit", this->charge_voltage_limit_sensor_);
  LOG_SENSOR("", "Discharge voltage limit", this->discharge_voltage_limit_sensor_);
  LOG_SENSOR("", "Max charge current", this->max_charge_current_sensor_);
  LOG_SENSOR("", "Max discharge current", this->max_discharge_current_sensor_);
  LOG_SENSOR("", "Charge/discharge status bitmask", this->charge_discharge_status_bitmask_sensor_);
  LOG_SENSOR("", "Status 1 bitmask", this->status_1_bitmask_sensor_);
  LOG_SENSOR("", "Status 2 bitmask", this->status_2_bitmask_sensor_);
  LOG_SENSOR("", "Status 3 bitmask", this->status_3_bitmask_sensor_);
  LOG_SENSOR("", "Status 4 bitmask", this->status_4_bitmask_sensor_);
  LOG_SENSOR("", "Status 5 bitmask", this->status_5_bitmask_sensor_);
  LOG_SENSOR("", "Cell 1 voltage", this->cells_[0].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 2 voltage", this->cells_[1].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 3 voltage", this->cells_[2].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 4 voltage", this->cells_[3].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 5 voltage", this->cells_[4].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 6 voltage", this->cells_[5].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 7 voltage", this->cells_[6].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 8 voltage", this->cells_[7].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 9 voltage", this->cells_[8].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 10 voltage", this->cells_[9].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 11 voltage", this->cells_[10].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 12 voltage", this->cells_[11].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 13 voltage", this->cells_[12].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 14 voltage", this->cells_[13].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 15 voltage", this->cells_[14].cell_voltage_sensor_);
  LOG_SENSOR("", "Cell 16 voltage", this->cells_[15].cell_voltage_sensor_);
  LOG_SENSOR("", "Temperature 1", this->temperatures_[0].temperature_sensor_);
  LOG_SENSOR("", "Temperature 2", this->temperatures_[1].temperature_sensor_);
  LOG_SENSOR("", "Temperature 3", this->temperatures_[2].temperature_sensor_);
  LOG_SENSOR("", "Temperature 4", this->temperatures_[3].temperature_sensor_);
  LOG_SENSOR("", "Temperature 5", this->temperatures_[4].temperature_sensor_);
  LOG_SENSOR("", "Temperature 6", this->temperatures_[5].temperature_sensor_);

  LOG_TEXT_SENSOR("", "Errors", this->errors_text_sensor_);
  LOG_TEXT_SENSOR("", "Device model", this->device_model_text_sensor_);
  LOG_TEXT_SENSOR("", "Manufacturer name", this->manufacturer_name_text_sensor_);
  LOG_TEXT_SENSOR("", "Serial number", this->serial_number_text_sensor_);
  LOG_TEXT_SENSOR("", "Software version", this->software_version_text_sensor_);
  LOG_TEXT_SENSOR("", "Protocol version", this->protocol_version_text_sensor_);
}

float XyBms::get_setup_priority() const {
  // After UART bus
  return setup_priority::BUS - 1.0f;
}

void XyBms::publish_state_(binary_sensor::BinarySensor *binary_sensor, const bool &state) {
  if (binary_sensor == nullptr)
    return;

  binary_sensor->publish_state(state);
}

void XyBms::publish_state_(sensor::Sensor *sensor, float value) {
  if (sensor == nullptr)
    return;

  sensor->publish_state(value);
}

void XyBms::publish_state_(text_sensor::TextSensor *text_sensor, const std::string &state) {
  if (text_sensor == nullptr)
    return;

  text_sensor->publish_state(state);
}

}  // namespace esphome::xy_bms

