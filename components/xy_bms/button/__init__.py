import esphome.codegen as cg
from esphome.components import button
import esphome.config_validation as cv

from .. import CONF_XY_BMS_ID, XY_BMS_COMPONENT_SCHEMA, xy_bms_ns

DEPENDENCIES = ["xy_bms"]

CODEOWNERS = ["@GoldServe"]

CONF_TURN_OFF = "turn_off"
CONF_RETRIEVE_STATIC_INFO = "retrieve_static_info"

XY_CMD_TURN_OFF = 0x95
XY_CMD_SERIAL_NUMBER = 0x93

# key: (cid2, refresh_static_info)
BUTTONS = {
    CONF_TURN_OFF: (XY_CMD_TURN_OFF, False),
    CONF_RETRIEVE_STATIC_INFO: (XY_CMD_SERIAL_NUMBER, True),
}

XyButton = xy_bms_ns.class_("XyButton", button.Button, cg.Component)

CONFIG_SCHEMA = XY_BMS_COMPONENT_SCHEMA.extend(
    {
        cv.Optional(CONF_TURN_OFF): button.button_schema(
            XyButton,
            icon="mdi:power",
        ),
        cv.Optional(CONF_RETRIEVE_STATIC_INFO): button.button_schema(
            XyButton,
            icon="mdi:refresh",
        ),
    }
)


async def to_code(config):
    hub = await cg.get_variable(config[CONF_XY_BMS_ID])
    for key, (cid2, refresh_static_info) in BUTTONS.items():
        if key in config:
            conf = config[key]
            var = await button.new_button(conf)
            await cg.register_component(var, conf)
            cg.add(var.set_parent(hub))
            cg.add(var.set_cid2(cid2))
            cg.add(var.set_refresh_static_info(refresh_static_info))
