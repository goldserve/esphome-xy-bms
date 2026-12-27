#pragma once

#include <vector>
#include "esphome/core/component.h"
#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/uart/uart.h"

namespace esphome::xy_bms {

class XyBms : public uart::UARTDevice, public PollingComponent {
 public:
  void loop() override;
  void dump_config() override;
  void update() override;
  void setup() override;
  float get_setup_priority() const override;

  void set_address(uint8_t address) { address_ = address; }
  void set_query_system_info(bool query_system_info) { query_system_info_ = query_system_info; }
  void set_rx_timeout(uint16_t rx_timeout) { rx_timeout_ = rx_timeout; }
  void set_flow_control_pin(GPIOPin *flow_control_pin) { this->flow_control_pin_ = flow_control_pin; }

  void send_command(uint8_t cid2);
  void request_static_info();
  void on_xy_bms_data(const uint8_t &cid2, const std::vector<uint8_t> &data);

  // Binary sensors
  void set_online_status_binary_sensor(binary_sensor::BinarySensor *s) { online_status_binary_sensor_ = s; }
  void set_charging_binary_sensor(binary_sensor::BinarySensor *s) { charging_binary_sensor_ = s; }
  void set_discharging_binary_sensor(binary_sensor::BinarySensor *s) { discharging_binary_sensor_ = s; }
  void set_charge_mosfet_binary_sensor(binary_sensor::BinarySensor *s) { charge_mosfet_binary_sensor_ = s; }
  void set_discharge_mosfet_binary_sensor(binary_sensor::BinarySensor *s) { discharge_mosfet_binary_sensor_ = s; }
  void set_pre_mosfet_binary_sensor(binary_sensor::BinarySensor *s) { pre_mosfet_binary_sensor_ = s; }
  void set_using_battery_module_power_binary_sensor(binary_sensor::BinarySensor *s) {
    using_battery_module_power_binary_sensor_ = s;
  }
  void set_fully_charged_binary_sensor(binary_sensor::BinarySensor *s) { fully_charged_binary_sensor_ = s; }
  void set_buzzer_binary_sensor(binary_sensor::BinarySensor *s) { buzzer_binary_sensor_ = s; }
  void set_heater_binary_sensor(binary_sensor::BinarySensor *s) { heater_binary_sensor_ = s; }
  void set_module_under_voltage_binary_sensor(binary_sensor::BinarySensor *s) {
    module_under_voltage_binary_sensor_ = s;
  }
  void set_charge_over_temperature_binary_sensor(binary_sensor::BinarySensor *s) {
    charge_over_temperature_binary_sensor_ = s;
  }
  void set_discharge_over_temperature_binary_sensor(binary_sensor::BinarySensor *s) {
    discharge_over_temperature_binary_sensor_ = s;
  }
  void set_discharge_overcurrent_binary_sensor(binary_sensor::BinarySensor *s) {
    discharge_overcurrent_binary_sensor_ = s;
  }
  void set_charge_overcurrent_binary_sensor(binary_sensor::BinarySensor *s) {
    charge_overcurrent_binary_sensor_ = s;
  }
  void set_cell_under_voltage_binary_sensor(binary_sensor::BinarySensor *s) {
    cell_under_voltage_binary_sensor_ = s;
  }
  void set_module_over_voltage_binary_sensor(binary_sensor::BinarySensor *s) {
    module_over_voltage_binary_sensor_ = s;
  }
  void set_charge_enable_binary_sensor(binary_sensor::BinarySensor *s) { charge_enable_binary_sensor_ = s; }
  void set_discharge_enable_binary_sensor(binary_sensor::BinarySensor *s) { discharge_enable_binary_sensor_ = s; }
  void set_charge_immediately_1_binary_sensor(binary_sensor::BinarySensor *s) {
    charge_immediately_1_binary_sensor_ = s;
  }
  void set_charge_immediately_2_binary_sensor(binary_sensor::BinarySensor *s) {
    charge_immediately_2_binary_sensor_ = s;
  }
  void set_full_charge_request_binary_sensor(binary_sensor::BinarySensor *s) {
    full_charge_request_binary_sensor_ = s;
  }
  void set_cell_failure_binary_sensor(binary_sensor::BinarySensor *s) { cell_failure_binary_sensor_ = s; }
  void set_system_module_high_voltage_alarm_binary_sensor(binary_sensor::BinarySensor *s) {
    system_module_high_voltage_alarm_binary_sensor_ = s;
  }
  void set_system_module_low_voltage_alarm_binary_sensor(binary_sensor::BinarySensor *s) {
    system_module_low_voltage_alarm_binary_sensor_ = s;
  }
  void set_system_cell_high_voltage_alarm_binary_sensor(binary_sensor::BinarySensor *s) {
    system_cell_high_voltage_alarm_binary_sensor_ = s;
  }
  void set_system_cell_low_voltage_alarm_binary_sensor(binary_sensor::BinarySensor *s) {
    system_cell_low_voltage_alarm_binary_sensor_ = s;
  }
  void set_system_cell_high_temperature_alarm_binary_sensor(binary_sensor::BinarySensor *s) {
    system_cell_high_temperature_alarm_binary_sensor_ = s;
  }
  void set_system_cell_low_temperature_alarm_binary_sensor(binary_sensor::BinarySensor *s) {
    system_cell_low_temperature_alarm_binary_sensor_ = s;
  }
  void set_system_mosfet_high_temperature_alarm_binary_sensor(binary_sensor::BinarySensor *s) {
    system_mosfet_high_temperature_alarm_binary_sensor_ = s;
  }
  void set_system_cell_voltage_difference_alarm_binary_sensor(binary_sensor::BinarySensor *s) {
    system_cell_voltage_difference_alarm_binary_sensor_ = s;
  }
  void set_system_cell_temperature_difference_alarm_binary_sensor(binary_sensor::BinarySensor *s) {
    system_cell_temperature_difference_alarm_binary_sensor_ = s;
  }
  void set_system_charge_high_current_alarm_binary_sensor(binary_sensor::BinarySensor *s) {
    system_charge_high_current_alarm_binary_sensor_ = s;
  }
  void set_system_discharge_high_current_alarm_binary_sensor(binary_sensor::BinarySensor *s) {
    system_discharge_high_current_alarm_binary_sensor_ = s;
  }
  void set_system_internal_communication_failure_binary_sensor(binary_sensor::BinarySensor *s) {
    system_internal_communication_failure_binary_sensor_ = s;
  }
  void set_system_module_over_voltage_protection_binary_sensor(binary_sensor::BinarySensor *s) {
    system_module_over_voltage_protection_binary_sensor_ = s;
  }
  void set_system_module_under_voltage_protection_binary_sensor(binary_sensor::BinarySensor *s) {
    system_module_under_voltage_protection_binary_sensor_ = s;
  }
  void set_system_cell_over_voltage_protection_binary_sensor(binary_sensor::BinarySensor *s) {
    system_cell_over_voltage_protection_binary_sensor_ = s;
  }
  void set_system_cell_under_voltage_protection_binary_sensor(binary_sensor::BinarySensor *s) {
    system_cell_under_voltage_protection_binary_sensor_ = s;
  }
  void set_system_cell_over_temperature_protection_binary_sensor(binary_sensor::BinarySensor *s) {
    system_cell_over_temperature_protection_binary_sensor_ = s;
  }
  void set_system_cell_under_temperature_protection_binary_sensor(binary_sensor::BinarySensor *s) {
    system_cell_under_temperature_protection_binary_sensor_ = s;
  }
  void set_system_mosfet_over_temperature_protection_binary_sensor(binary_sensor::BinarySensor *s) {
    system_mosfet_over_temperature_protection_binary_sensor_ = s;
  }
  void set_system_charge_overcurrent_protection_binary_sensor(binary_sensor::BinarySensor *s) {
    system_charge_overcurrent_protection_binary_sensor_ = s;
  }
  void set_system_discharge_overcurrent_protection_binary_sensor(binary_sensor::BinarySensor *s) {
    system_discharge_overcurrent_protection_binary_sensor_ = s;
  }
  void set_system_bms_error_protection_binary_sensor(binary_sensor::BinarySensor *s) {
    system_bms_error_protection_binary_sensor_ = s;
  }
  void set_system_charge_enable_binary_sensor(binary_sensor::BinarySensor *s) {
    system_charge_enable_binary_sensor_ = s;
  }
  void set_system_discharge_enable_binary_sensor(binary_sensor::BinarySensor *s) {
    system_discharge_enable_binary_sensor_ = s;
  }
  void set_system_charge_immediately_binary_sensor(binary_sensor::BinarySensor *s) {
    system_charge_immediately_binary_sensor_ = s;
  }
  void set_system_full_charge_request_binary_sensor(binary_sensor::BinarySensor *s) {
    system_full_charge_request_binary_sensor_ = s;
  }

  // Sensors
  void set_state_of_charge_sensor(sensor::Sensor *s) { state_of_charge_sensor_ = s; }
  void set_total_voltage_sensor(sensor::Sensor *s) { total_voltage_sensor_ = s; }
  void set_current_sensor(sensor::Sensor *s) { current_sensor_ = s; }
  void set_power_sensor(sensor::Sensor *s) { power_sensor_ = s; }
  void set_charging_power_sensor(sensor::Sensor *s) { charging_power_sensor_ = s; }
  void set_discharging_power_sensor(sensor::Sensor *s) { discharging_power_sensor_ = s; }
  void set_nominal_capacity_sensor(sensor::Sensor *s) { nominal_capacity_sensor_ = s; }
  void set_capacity_remaining_sensor(sensor::Sensor *s) { capacity_remaining_sensor_ = s; }
  void set_charging_cycles_sensor(sensor::Sensor *s) { charging_cycles_sensor_ = s; }
  void set_min_cell_voltage_sensor(sensor::Sensor *s) { min_cell_voltage_sensor_ = s; }
  void set_max_cell_voltage_sensor(sensor::Sensor *s) { max_cell_voltage_sensor_ = s; }
  void set_min_voltage_cell_sensor(sensor::Sensor *s) { min_voltage_cell_sensor_ = s; }
  void set_max_voltage_cell_sensor(sensor::Sensor *s) { max_voltage_cell_sensor_ = s; }
  void set_delta_cell_voltage_sensor(sensor::Sensor *s) { delta_cell_voltage_sensor_ = s; }
  void set_average_cell_voltage_sensor(sensor::Sensor *s) { average_cell_voltage_sensor_ = s; }
  void set_battery_strings_sensor(sensor::Sensor *s) { battery_strings_sensor_ = s; }
  void set_temperature_sensors_sensor(sensor::Sensor *s) { temperature_sensors_sensor_ = s; }
  void set_charge_voltage_limit_sensor(sensor::Sensor *s) { charge_voltage_limit_sensor_ = s; }
  void set_discharge_voltage_limit_sensor(sensor::Sensor *s) { discharge_voltage_limit_sensor_ = s; }
  void set_max_charge_current_sensor(sensor::Sensor *s) { max_charge_current_sensor_ = s; }
  void set_max_discharge_current_sensor(sensor::Sensor *s) { max_discharge_current_sensor_ = s; }
  void set_charge_discharge_status_bitmask_sensor(sensor::Sensor *s) { charge_discharge_status_bitmask_sensor_ = s; }
  void set_status_1_bitmask_sensor(sensor::Sensor *s) { status_1_bitmask_sensor_ = s; }
  void set_status_2_bitmask_sensor(sensor::Sensor *s) { status_2_bitmask_sensor_ = s; }
  void set_status_3_bitmask_sensor(sensor::Sensor *s) { status_3_bitmask_sensor_ = s; }
  void set_status_4_bitmask_sensor(sensor::Sensor *s) { status_4_bitmask_sensor_ = s; }
  void set_status_5_bitmask_sensor(sensor::Sensor *s) { status_5_bitmask_sensor_ = s; }
  void set_cell_high_voltage_limit_sensor(sensor::Sensor *s) { cell_high_voltage_limit_sensor_ = s; }
  void set_cell_low_voltage_limit_sensor(sensor::Sensor *s) { cell_low_voltage_limit_sensor_ = s; }
  void set_cell_under_voltage_limit_sensor(sensor::Sensor *s) { cell_under_voltage_limit_sensor_ = s; }
  void set_charge_high_temperature_limit_sensor(sensor::Sensor *s) { charge_high_temperature_limit_sensor_ = s; }
  void set_charge_low_temperature_limit_sensor(sensor::Sensor *s) { charge_low_temperature_limit_sensor_ = s; }
  void set_charge_current_limit_sensor(sensor::Sensor *s) { charge_current_limit_sensor_ = s; }
  void set_module_high_voltage_limit_sensor(sensor::Sensor *s) { module_high_voltage_limit_sensor_ = s; }
  void set_module_low_voltage_limit_sensor(sensor::Sensor *s) { module_low_voltage_limit_sensor_ = s; }
  void set_module_under_voltage_limit_sensor(sensor::Sensor *s) { module_under_voltage_limit_sensor_ = s; }
  void set_discharge_high_temperature_limit_sensor(sensor::Sensor *s) {
    discharge_high_temperature_limit_sensor_ = s;
  }
  void set_discharge_low_temperature_limit_sensor(sensor::Sensor *s) { discharge_low_temperature_limit_sensor_ = s; }
  void set_discharge_current_limit_sensor(sensor::Sensor *s) { discharge_current_limit_sensor_ = s; }
  void set_system_average_module_voltage_sensor(sensor::Sensor *s) { system_average_module_voltage_sensor_ = s; }
  void set_system_total_current_sensor(sensor::Sensor *s) { system_total_current_sensor_ = s; }
  void set_system_average_state_of_charge_sensor(sensor::Sensor *s) { system_average_state_of_charge_sensor_ = s; }
  void set_system_average_cycle_number_sensor(sensor::Sensor *s) { system_average_cycle_number_sensor_ = s; }
  void set_system_max_cycle_number_sensor(sensor::Sensor *s) { system_max_cycle_number_sensor_ = s; }
  void set_system_average_state_of_health_sensor(sensor::Sensor *s) { system_average_state_of_health_sensor_ = s; }
  void set_system_min_state_of_health_sensor(sensor::Sensor *s) { system_min_state_of_health_sensor_ = s; }
  void set_system_max_cell_voltage_sensor(sensor::Sensor *s) { system_max_cell_voltage_sensor_ = s; }
  void set_system_max_cell_voltage_module_sensor(sensor::Sensor *s) { system_max_cell_voltage_module_sensor_ = s; }
  void set_system_min_cell_voltage_sensor(sensor::Sensor *s) { system_min_cell_voltage_sensor_ = s; }
  void set_system_min_cell_voltage_module_sensor(sensor::Sensor *s) { system_min_cell_voltage_module_sensor_ = s; }
  void set_system_average_cell_temperature_sensor(sensor::Sensor *s) { system_average_cell_temperature_sensor_ = s; }
  void set_system_max_cell_temperature_sensor(sensor::Sensor *s) { system_max_cell_temperature_sensor_ = s; }
  void set_system_max_cell_temperature_module_sensor(sensor::Sensor *s) {
    system_max_cell_temperature_module_sensor_ = s;
  }
  void set_system_min_cell_temperature_sensor(sensor::Sensor *s) { system_min_cell_temperature_sensor_ = s; }
  void set_system_min_cell_temperature_module_sensor(sensor::Sensor *s) {
    system_min_cell_temperature_module_sensor_ = s;
  }
  void set_system_average_mosfet_temperature_sensor(sensor::Sensor *s) {
    system_average_mosfet_temperature_sensor_ = s;
  }
  void set_system_max_mosfet_temperature_sensor(sensor::Sensor *s) { system_max_mosfet_temperature_sensor_ = s; }
  void set_system_max_mosfet_temperature_module_sensor(sensor::Sensor *s) {
    system_max_mosfet_temperature_module_sensor_ = s;
  }
  void set_system_min_mosfet_temperature_sensor(sensor::Sensor *s) { system_min_mosfet_temperature_sensor_ = s; }
  void set_system_min_mosfet_temperature_module_sensor(sensor::Sensor *s) {
    system_min_mosfet_temperature_module_sensor_ = s;
  }
  void set_system_average_bms_temperature_sensor(sensor::Sensor *s) { system_average_bms_temperature_sensor_ = s; }
  void set_system_max_bms_temperature_sensor(sensor::Sensor *s) { system_max_bms_temperature_sensor_ = s; }
  void set_system_max_bms_temperature_module_sensor(sensor::Sensor *s) {
    system_max_bms_temperature_module_sensor_ = s;
  }
  void set_system_min_bms_temperature_sensor(sensor::Sensor *s) { system_min_bms_temperature_sensor_ = s; }
  void set_system_min_bms_temperature_module_sensor(sensor::Sensor *s) {
    system_min_bms_temperature_module_sensor_ = s;
  }
  void set_system_alarm_1_bitmask_sensor(sensor::Sensor *s) { system_alarm_1_bitmask_sensor_ = s; }
  void set_system_alarm_2_bitmask_sensor(sensor::Sensor *s) { system_alarm_2_bitmask_sensor_ = s; }
  void set_system_protect_1_bitmask_sensor(sensor::Sensor *s) { system_protect_1_bitmask_sensor_ = s; }
  void set_system_protect_2_bitmask_sensor(sensor::Sensor *s) { system_protect_2_bitmask_sensor_ = s; }
  void set_system_charge_voltage_limit_sensor(sensor::Sensor *s) { system_charge_voltage_limit_sensor_ = s; }
  void set_system_discharge_voltage_limit_sensor(sensor::Sensor *s) { system_discharge_voltage_limit_sensor_ = s; }
  void set_system_max_charge_current_sensor(sensor::Sensor *s) { system_max_charge_current_sensor_ = s; }
  void set_system_max_discharge_current_sensor(sensor::Sensor *s) { system_max_discharge_current_sensor_ = s; }
  void set_system_charge_discharge_status_bitmask_sensor(sensor::Sensor *s) {
    system_charge_discharge_status_bitmask_sensor_ = s;
  }
  void set_cell_voltage_sensor(uint8_t cell, sensor::Sensor *cell_voltage_sensor) {
    this->cells_[cell].cell_voltage_sensor_ = cell_voltage_sensor;
  }
  void set_temperature_sensor(uint8_t temperature, sensor::Sensor *temperature_sensor) {
    this->temperatures_[temperature].temperature_sensor_ = temperature_sensor;
  }

  // Text sensors
  void set_errors_text_sensor(text_sensor::TextSensor *s) { errors_text_sensor_ = s; }
  void set_device_model_text_sensor(text_sensor::TextSensor *s) { device_model_text_sensor_ = s; }
  void set_manufacturer_name_text_sensor(text_sensor::TextSensor *s) { manufacturer_name_text_sensor_ = s; }
  void set_serial_number_text_sensor(text_sensor::TextSensor *s) { serial_number_text_sensor_ = s; }
  void set_software_version_text_sensor(text_sensor::TextSensor *s) { software_version_text_sensor_ = s; }
  void set_protocol_version_text_sensor(text_sensor::TextSensor *s) { protocol_version_text_sensor_ = s; }

 protected:
  binary_sensor::BinarySensor *online_status_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *charging_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *discharging_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *charge_mosfet_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *discharge_mosfet_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *pre_mosfet_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *using_battery_module_power_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *fully_charged_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *buzzer_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *heater_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *module_under_voltage_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *charge_over_temperature_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *discharge_over_temperature_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *discharge_overcurrent_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *charge_overcurrent_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *cell_under_voltage_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *module_over_voltage_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *charge_enable_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *discharge_enable_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *charge_immediately_1_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *charge_immediately_2_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *full_charge_request_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *cell_failure_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_module_high_voltage_alarm_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_module_low_voltage_alarm_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_cell_high_voltage_alarm_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_cell_low_voltage_alarm_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_cell_high_temperature_alarm_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_cell_low_temperature_alarm_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_mosfet_high_temperature_alarm_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_cell_voltage_difference_alarm_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_cell_temperature_difference_alarm_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_charge_high_current_alarm_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_discharge_high_current_alarm_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_internal_communication_failure_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_module_over_voltage_protection_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_module_under_voltage_protection_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_cell_over_voltage_protection_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_cell_under_voltage_protection_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_cell_over_temperature_protection_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_cell_under_temperature_protection_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_mosfet_over_temperature_protection_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_charge_overcurrent_protection_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_discharge_overcurrent_protection_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_bms_error_protection_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_charge_enable_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_discharge_enable_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_charge_immediately_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *system_full_charge_request_binary_sensor_{nullptr};

  sensor::Sensor *state_of_charge_sensor_{nullptr};
  sensor::Sensor *total_voltage_sensor_{nullptr};
  sensor::Sensor *current_sensor_{nullptr};
  sensor::Sensor *power_sensor_{nullptr};
  sensor::Sensor *charging_power_sensor_{nullptr};
  sensor::Sensor *discharging_power_sensor_{nullptr};
  sensor::Sensor *nominal_capacity_sensor_{nullptr};
  sensor::Sensor *capacity_remaining_sensor_{nullptr};
  sensor::Sensor *charging_cycles_sensor_{nullptr};
  sensor::Sensor *min_cell_voltage_sensor_{nullptr};
  sensor::Sensor *max_cell_voltage_sensor_{nullptr};
  sensor::Sensor *min_voltage_cell_sensor_{nullptr};
  sensor::Sensor *max_voltage_cell_sensor_{nullptr};
  sensor::Sensor *delta_cell_voltage_sensor_{nullptr};
  sensor::Sensor *average_cell_voltage_sensor_{nullptr};
  sensor::Sensor *battery_strings_sensor_{nullptr};
  sensor::Sensor *temperature_sensors_sensor_{nullptr};
  sensor::Sensor *charge_voltage_limit_sensor_{nullptr};
  sensor::Sensor *discharge_voltage_limit_sensor_{nullptr};
  sensor::Sensor *max_charge_current_sensor_{nullptr};
  sensor::Sensor *max_discharge_current_sensor_{nullptr};
  sensor::Sensor *charge_discharge_status_bitmask_sensor_{nullptr};
  sensor::Sensor *status_1_bitmask_sensor_{nullptr};
  sensor::Sensor *status_2_bitmask_sensor_{nullptr};
  sensor::Sensor *status_3_bitmask_sensor_{nullptr};
  sensor::Sensor *status_4_bitmask_sensor_{nullptr};
  sensor::Sensor *status_5_bitmask_sensor_{nullptr};
  sensor::Sensor *cell_high_voltage_limit_sensor_{nullptr};
  sensor::Sensor *cell_low_voltage_limit_sensor_{nullptr};
  sensor::Sensor *cell_under_voltage_limit_sensor_{nullptr};
  sensor::Sensor *charge_high_temperature_limit_sensor_{nullptr};
  sensor::Sensor *charge_low_temperature_limit_sensor_{nullptr};
  sensor::Sensor *charge_current_limit_sensor_{nullptr};
  sensor::Sensor *module_high_voltage_limit_sensor_{nullptr};
  sensor::Sensor *module_low_voltage_limit_sensor_{nullptr};
  sensor::Sensor *module_under_voltage_limit_sensor_{nullptr};
  sensor::Sensor *discharge_high_temperature_limit_sensor_{nullptr};
  sensor::Sensor *discharge_low_temperature_limit_sensor_{nullptr};
  sensor::Sensor *discharge_current_limit_sensor_{nullptr};
  sensor::Sensor *system_average_module_voltage_sensor_{nullptr};
  sensor::Sensor *system_total_current_sensor_{nullptr};
  sensor::Sensor *system_average_state_of_charge_sensor_{nullptr};
  sensor::Sensor *system_average_cycle_number_sensor_{nullptr};
  sensor::Sensor *system_max_cycle_number_sensor_{nullptr};
  sensor::Sensor *system_average_state_of_health_sensor_{nullptr};
  sensor::Sensor *system_min_state_of_health_sensor_{nullptr};
  sensor::Sensor *system_max_cell_voltage_sensor_{nullptr};
  sensor::Sensor *system_max_cell_voltage_module_sensor_{nullptr};
  sensor::Sensor *system_min_cell_voltage_sensor_{nullptr};
  sensor::Sensor *system_min_cell_voltage_module_sensor_{nullptr};
  sensor::Sensor *system_average_cell_temperature_sensor_{nullptr};
  sensor::Sensor *system_max_cell_temperature_sensor_{nullptr};
  sensor::Sensor *system_max_cell_temperature_module_sensor_{nullptr};
  sensor::Sensor *system_min_cell_temperature_sensor_{nullptr};
  sensor::Sensor *system_min_cell_temperature_module_sensor_{nullptr};
  sensor::Sensor *system_average_mosfet_temperature_sensor_{nullptr};
  sensor::Sensor *system_max_mosfet_temperature_sensor_{nullptr};
  sensor::Sensor *system_max_mosfet_temperature_module_sensor_{nullptr};
  sensor::Sensor *system_min_mosfet_temperature_sensor_{nullptr};
  sensor::Sensor *system_min_mosfet_temperature_module_sensor_{nullptr};
  sensor::Sensor *system_average_bms_temperature_sensor_{nullptr};
  sensor::Sensor *system_max_bms_temperature_sensor_{nullptr};
  sensor::Sensor *system_max_bms_temperature_module_sensor_{nullptr};
  sensor::Sensor *system_min_bms_temperature_sensor_{nullptr};
  sensor::Sensor *system_min_bms_temperature_module_sensor_{nullptr};
  sensor::Sensor *system_alarm_1_bitmask_sensor_{nullptr};
  sensor::Sensor *system_alarm_2_bitmask_sensor_{nullptr};
  sensor::Sensor *system_protect_1_bitmask_sensor_{nullptr};
  sensor::Sensor *system_protect_2_bitmask_sensor_{nullptr};
  sensor::Sensor *system_charge_voltage_limit_sensor_{nullptr};
  sensor::Sensor *system_discharge_voltage_limit_sensor_{nullptr};
  sensor::Sensor *system_max_charge_current_sensor_{nullptr};
  sensor::Sensor *system_max_discharge_current_sensor_{nullptr};
  sensor::Sensor *system_charge_discharge_status_bitmask_sensor_{nullptr};

  text_sensor::TextSensor *errors_text_sensor_{nullptr};
  text_sensor::TextSensor *device_model_text_sensor_{nullptr};
  text_sensor::TextSensor *manufacturer_name_text_sensor_{nullptr};
  text_sensor::TextSensor *serial_number_text_sensor_{nullptr};
  text_sensor::TextSensor *software_version_text_sensor_{nullptr};
  text_sensor::TextSensor *protocol_version_text_sensor_{nullptr};

  struct Cell {
    sensor::Sensor *cell_voltage_sensor_{nullptr};
  } cells_[16];

  struct Temperature {
    sensor::Sensor *temperature_sensor_{nullptr};
  } temperatures_[6];

  std::vector<uint8_t> rx_buffer_;
  uint32_t last_byte_{0};
  uint16_t rx_timeout_{150};
  GPIOPin *flow_control_pin_{nullptr};
  uint8_t no_response_count_{0};
  uint8_t address_{0x02};
  uint8_t pending_cid2_{0x00};
  bool query_system_info_{false};
  bool serial_number_received_{false};
  bool manufactory_received_{false};
  bool software_version_received_{false};
  bool system_parameters_received_{false};
  // Direction from the alarm frame status bits: +1 charging, -1 discharging,
  // 0 unknown or idle. Some firmware reports a flipping sign in the analog
  // frame current, so the analog handler forces its sign to this direction.
  int8_t current_direction_{0};

  void on_analog_data_(const std::vector<uint8_t> &data);
  void on_alarm_data_(const std::vector<uint8_t> &data);
  void on_system_parameters_data_(const std::vector<uint8_t> &data);
  void on_manufactory_data_(const std::vector<uint8_t> &data);
  void on_charge_discharge_mgmt_data_(const std::vector<uint8_t> &data);
  void on_serial_number_data_(const std::vector<uint8_t> &data);
  void on_software_version_data_(const std::vector<uint8_t> &data);
  void on_system_analog_data_(const std::vector<uint8_t> &data);
  void on_system_alarm_data_(const std::vector<uint8_t> &data);
  void on_system_charge_discharge_data_(const std::vector<uint8_t> &data);
  void on_frame_(const std::vector<uint8_t> &frame);
  void request_next_in_chain_(uint8_t just_completed_cid2);
  bool parse_xy_bms_byte_(uint8_t byte);
  void publish_state_(binary_sensor::BinarySensor *binary_sensor, const bool &state);
  void publish_state_(sensor::Sensor *sensor, float value);
  void publish_state_(text_sensor::TextSensor *text_sensor, const std::string &state);
  void publish_device_unavailable_();
  void reset_online_status_tracker_();
  void track_online_status_();

  std::vector<uint8_t> build_frame_(uint8_t ver, uint8_t adr, uint8_t cid1, uint8_t cid2,
                                    const std::vector<uint8_t> &info) const;
};

}  // namespace esphome::xy_bms
