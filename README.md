# esphome-xy-bms-goldserve

ESPHome component and device config for an XY BMS that speaks the Pylon
low voltage RS485 protocol, running on a LilyGO T-Connect board.

Device info in Home Assistant shows manufacturer **GoldServe** and model
**esphome-xy-bms** because the config sets a project name of
`GoldServe.esphome-xy-bms`.

## Contents

- `lilygo-t-connect-xy-bms.yaml` — device config for RS485 port 1
- `components/xy_bms/` — the ESPHome component (sensors, binary sensors,
  text sensors, buttons)
- `LICENSE`

## Wiring

The config uses RS485 port No. 1 on the T-Connect board. TX is GPIO4 and
RX is GPIO5. The transceivers steer themselves, so no DE or RE pin is
driven. Port No. 2 is TX GPIO6 and RX GPIO7. Port No. 3 is TX GPIO17 and
RX GPIO18, if you add more batteries later.

## Notes

- The config loads the component from this GitHub repo. For a fully
  local build, point `external_components` at the local `components/`
  folder beside the YAML instead.
- The config needs `wifi_ssid` and `wifi_password` secrets.
- Temperatures are reported in Celsius. If Home Assistant shows
  Fahrenheit, set the display unit to Celsius on each temperature entity.
- `query_system_info: true` enables the system level entities such as
  system total current and system average BMS temperature.
- Status LED 1 is an APA102 light on GPIO8 data and GPIO3 clock. It is
  manual only and does not blink on traffic.
