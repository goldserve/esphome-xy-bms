import esphome.codegen as cg
from esphome.components import text_sensor
import esphome.config_validation as cv
from esphome.const import ENTITY_CATEGORY_DIAGNOSTIC

from . import CONF_XY_BMS_ID, XY_BMS_COMPONENT_SCHEMA

DEPENDENCIES = ["xy_bms"]

CODEOWNERS = ["@GoldServe"]

CONF_ERRORS = "errors"
CONF_DEVICE_MODEL = "device_model"
CONF_MANUFACTURER_NAME = "manufacturer_name"
CONF_SERIAL_NUMBER = "serial_number"
CONF_SOFTWARE_VERSION = "software_version"
CONF_PROTOCOL_VERSION = "protocol_version"

ICON_ERRORS = "mdi:alert-circle-outline"
ICON_DEVICE_MODEL = "mdi:chip"
ICON_MANUFACTURER_NAME = "mdi:factory"
ICON_SERIAL_NUMBER = "mdi:identifier"
ICON_SOFTWARE_VERSION = "mdi:numeric"
ICON_PROTOCOL_VERSION = "mdi:numeric"

TEXT_SENSORS = [
    CONF_ERRORS,
    CONF_DEVICE_MODEL,
    CONF_MANUFACTURER_NAME,
    CONF_SERIAL_NUMBER,
    CONF_SOFTWARE_VERSION,
    CONF_PROTOCOL_VERSION,
]

CONFIG_SCHEMA = XY_BMS_COMPONENT_SCHEMA.extend(
    {
        cv.Optional(CONF_ERRORS): text_sensor.text_sensor_schema(
            icon=ICON_ERRORS,
            entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
        ),
        cv.Optional(CONF_DEVICE_MODEL): text_sensor.text_sensor_schema(
            icon=ICON_DEVICE_MODEL,
            entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
        ),
        cv.Optional(CONF_MANUFACTURER_NAME): text_sensor.text_sensor_schema(
            icon=ICON_MANUFACTURER_NAME,
            entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
        ),
        cv.Optional(CONF_SERIAL_NUMBER): text_sensor.text_sensor_schema(
            icon=ICON_SERIAL_NUMBER,
            entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
        ),
        cv.Optional(CONF_SOFTWARE_VERSION): text_sensor.text_sensor_schema(
            icon=ICON_SOFTWARE_VERSION,
            entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
        ),
        cv.Optional(CONF_PROTOCOL_VERSION): text_sensor.text_sensor_schema(
            icon=ICON_PROTOCOL_VERSION,
            entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
        ),
    }
)


async def to_code(config):
    hub = await cg.get_variable(config[CONF_XY_BMS_ID])
    for key in TEXT_SENSORS:
        if key in config:
            conf = config[key]
            sens = await text_sensor.new_text_sensor(conf)
            cg.add(getattr(hub, f"set_{key}_text_sensor")(sens))
