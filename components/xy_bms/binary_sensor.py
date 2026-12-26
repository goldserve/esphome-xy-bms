import esphome.codegen as cg
from esphome.components import binary_sensor
import esphome.config_validation as cv
from esphome.const import (
    DEVICE_CLASS_CONNECTIVITY,
    DEVICE_CLASS_PROBLEM,
    ENTITY_CATEGORY_DIAGNOSTIC,
)

from . import CONF_XY_BMS_ID, XY_BMS_COMPONENT_SCHEMA

DEPENDENCIES = ["xy_bms"]

CODEOWNERS = ["@GoldServe"]

CONF_ONLINE_STATUS = "online_status"
CONF_CHARGING = "charging"
CONF_DISCHARGING = "discharging"
CONF_CHARGE_MOSFET = "charge_mosfet"
CONF_DISCHARGE_MOSFET = "discharge_mosfet"
CONF_PRE_MOSFET = "pre_mosfet"
CONF_USING_BATTERY_MODULE_POWER = "using_battery_module_power"
CONF_FULLY_CHARGED = "fully_charged"
CONF_BUZZER = "buzzer"
CONF_HEATER = "heater"
CONF_MODULE_UNDER_VOLTAGE = "module_under_voltage"
CONF_CHARGE_OVER_TEMPERATURE = "charge_over_temperature"
CONF_DISCHARGE_OVER_TEMPERATURE = "discharge_over_temperature"
CONF_DISCHARGE_OVERCURRENT = "discharge_overcurrent"
CONF_CHARGE_OVERCURRENT = "charge_overcurrent"
CONF_CELL_UNDER_VOLTAGE = "cell_under_voltage"
CONF_MODULE_OVER_VOLTAGE = "module_over_voltage"
CONF_CHARGE_ENABLE = "charge_enable"
CONF_DISCHARGE_ENABLE = "discharge_enable"
CONF_CHARGE_IMMEDIATELY_1 = "charge_immediately_1"
CONF_CHARGE_IMMEDIATELY_2 = "charge_immediately_2"
CONF_FULL_CHARGE_REQUEST = "full_charge_request"
CONF_CELL_FAILURE = "cell_failure"

CONF_SYSTEM_MODULE_HIGH_VOLTAGE_ALARM = "system_module_high_voltage_alarm"
CONF_SYSTEM_MODULE_LOW_VOLTAGE_ALARM = "system_module_low_voltage_alarm"
CONF_SYSTEM_CELL_HIGH_VOLTAGE_ALARM = "system_cell_high_voltage_alarm"
CONF_SYSTEM_CELL_LOW_VOLTAGE_ALARM = "system_cell_low_voltage_alarm"
CONF_SYSTEM_CELL_HIGH_TEMPERATURE_ALARM = "system_cell_high_temperature_alarm"
CONF_SYSTEM_CELL_LOW_TEMPERATURE_ALARM = "system_cell_low_temperature_alarm"
CONF_SYSTEM_MOSFET_HIGH_TEMPERATURE_ALARM = "system_mosfet_high_temperature_alarm"
CONF_SYSTEM_CELL_VOLTAGE_DIFFERENCE_ALARM = "system_cell_voltage_difference_alarm"
CONF_SYSTEM_CELL_TEMPERATURE_DIFFERENCE_ALARM = "system_cell_temperature_difference_alarm"
CONF_SYSTEM_CHARGE_HIGH_CURRENT_ALARM = "system_charge_high_current_alarm"
CONF_SYSTEM_DISCHARGE_HIGH_CURRENT_ALARM = "system_discharge_high_current_alarm"
CONF_SYSTEM_INTERNAL_COMMUNICATION_FAILURE = "system_internal_communication_failure"
CONF_SYSTEM_MODULE_OVER_VOLTAGE_PROTECTION = "system_module_over_voltage_protection"
CONF_SYSTEM_MODULE_UNDER_VOLTAGE_PROTECTION = "system_module_under_voltage_protection"
CONF_SYSTEM_CELL_OVER_VOLTAGE_PROTECTION = "system_cell_over_voltage_protection"
CONF_SYSTEM_CELL_UNDER_VOLTAGE_PROTECTION = "system_cell_under_voltage_protection"
CONF_SYSTEM_CELL_OVER_TEMPERATURE_PROTECTION = "system_cell_over_temperature_protection"
CONF_SYSTEM_CELL_UNDER_TEMPERATURE_PROTECTION = "system_cell_under_temperature_protection"
CONF_SYSTEM_MOSFET_OVER_TEMPERATURE_PROTECTION = "system_mosfet_over_temperature_protection"
CONF_SYSTEM_CHARGE_OVERCURRENT_PROTECTION = "system_charge_overcurrent_protection"
CONF_SYSTEM_DISCHARGE_OVERCURRENT_PROTECTION = "system_discharge_overcurrent_protection"
CONF_SYSTEM_BMS_ERROR_PROTECTION = "system_bms_error_protection"
CONF_SYSTEM_CHARGE_ENABLE = "system_charge_enable"
CONF_SYSTEM_DISCHARGE_ENABLE = "system_discharge_enable"
CONF_SYSTEM_CHARGE_IMMEDIATELY = "system_charge_immediately"
CONF_SYSTEM_FULL_CHARGE_REQUEST = "system_full_charge_request"

ICON_CHARGING = "mdi:battery-charging"
ICON_DISCHARGING = "mdi:power-plug"
ICON_MOSFET = "mdi:electric-switch"
ICON_BUZZER = "mdi:volume-high"
ICON_HEATER = "mdi:radiator"

# key: binary_sensor_schema kwargs
BINARY_SENSOR_DEFS = {
    CONF_ONLINE_STATUS: {
        "device_class": DEVICE_CLASS_CONNECTIVITY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGING: {
        "icon": ICON_CHARGING,
    },
    CONF_DISCHARGING: {
        "icon": ICON_DISCHARGING,
    },
    CONF_CHARGE_MOSFET: {
        "icon": ICON_MOSFET,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_DISCHARGE_MOSFET: {
        "icon": ICON_MOSFET,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_PRE_MOSFET: {
        "icon": ICON_MOSFET,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_USING_BATTERY_MODULE_POWER: {
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_FULLY_CHARGED: {
        "icon": ICON_CHARGING,
    },
    CONF_BUZZER: {
        "icon": ICON_BUZZER,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_HEATER: {
        "icon": ICON_HEATER,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_MODULE_UNDER_VOLTAGE: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGE_OVER_TEMPERATURE: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_DISCHARGE_OVER_TEMPERATURE: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_DISCHARGE_OVERCURRENT: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGE_OVERCURRENT: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CELL_UNDER_VOLTAGE: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_MODULE_OVER_VOLTAGE: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGE_ENABLE: {},
    CONF_DISCHARGE_ENABLE: {},
    CONF_CHARGE_IMMEDIATELY_1: {
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CHARGE_IMMEDIATELY_2: {
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_FULL_CHARGE_REQUEST: {
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CELL_FAILURE: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_MODULE_HIGH_VOLTAGE_ALARM: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_MODULE_LOW_VOLTAGE_ALARM: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CELL_HIGH_VOLTAGE_ALARM: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CELL_LOW_VOLTAGE_ALARM: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CELL_HIGH_TEMPERATURE_ALARM: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CELL_LOW_TEMPERATURE_ALARM: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_MOSFET_HIGH_TEMPERATURE_ALARM: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CELL_VOLTAGE_DIFFERENCE_ALARM: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CELL_TEMPERATURE_DIFFERENCE_ALARM: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CHARGE_HIGH_CURRENT_ALARM: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_DISCHARGE_HIGH_CURRENT_ALARM: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_INTERNAL_COMMUNICATION_FAILURE: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_MODULE_OVER_VOLTAGE_PROTECTION: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_MODULE_UNDER_VOLTAGE_PROTECTION: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CELL_OVER_VOLTAGE_PROTECTION: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CELL_UNDER_VOLTAGE_PROTECTION: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CELL_OVER_TEMPERATURE_PROTECTION: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CELL_UNDER_TEMPERATURE_PROTECTION: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_MOSFET_OVER_TEMPERATURE_PROTECTION: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CHARGE_OVERCURRENT_PROTECTION: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_DISCHARGE_OVERCURRENT_PROTECTION: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_BMS_ERROR_PROTECTION: {
        "device_class": DEVICE_CLASS_PROBLEM,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CHARGE_ENABLE: {
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_DISCHARGE_ENABLE: {
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CHARGE_IMMEDIATELY: {
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_FULL_CHARGE_REQUEST: {
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
}

CONFIG_SCHEMA = XY_BMS_COMPONENT_SCHEMA.extend(
    {
        cv.Optional(key): binary_sensor.binary_sensor_schema(**kwargs)
        for key, kwargs in BINARY_SENSOR_DEFS.items()
    }
)


async def to_code(config):
    hub = await cg.get_variable(config[CONF_XY_BMS_ID])
    for key in BINARY_SENSOR_DEFS:
        if key in config:
            conf = config[key]
            sens = await binary_sensor.new_binary_sensor(conf)
            cg.add(getattr(hub, f"set_{key}_binary_sensor")(sens))
