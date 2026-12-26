#include "xy_button.h"
#include "esphome/core/log.h"

namespace esphome::xy_bms {

static const char *const TAG = "xy_bms.button";

void XyButton::dump_config() { LOG_BUTTON("", "Xy Button", this); }

void XyButton::press_action() {
  if (this->refresh_static_info_) {
    ESP_LOGI(TAG, "Refreshing static device info");
    this->parent_->request_static_info();
    return;
  }
  ESP_LOGI(TAG, "Sending command CID2=0x%02X", this->cid2_);
  this->parent_->send_command(this->cid2_);
}

}  // namespace esphome::xy_bms
