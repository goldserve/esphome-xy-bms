#pragma once

#include "../xy_bms.h"
#include "esphome/components/button/button.h"
#include "esphome/core/component.h"

namespace esphome::xy_bms {

class XyBms;
class XyButton : public button::Button, public Component {
 public:
  void set_parent(XyBms *parent) { this->parent_ = parent; };
  void set_cid2(uint8_t cid2) { this->cid2_ = cid2; };
  void set_refresh_static_info(bool refresh_static_info) { this->refresh_static_info_ = refresh_static_info; };
  void dump_config() override;
  void loop() override {}
  float get_setup_priority() const override { return setup_priority::DATA; }

 protected:
  void press_action() override;
  XyBms *parent_;
  uint8_t cid2_{0};
  bool refresh_static_info_{false};
};

}  // namespace esphome::xy_bms
