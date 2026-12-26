import esphome.codegen as cg
from esphome.components import sensor
import esphome.config_validation as cv
from esphome.const import (
    CONF_CURRENT,
    CONF_POWER,
    DEVICE_CLASS_BATTERY,
    DEVICE_CLASS_CURRENT,
    DEVICE_CLASS_EMPTY,
    DEVICE_CLASS_POWER,
    DEVICE_CLASS_TEMPERATURE,
    DEVICE_CLASS_VOLTAGE,
    ENTITY_CATEGORY_DIAGNOSTIC,
    ICON_EMPTY,
    STATE_CLASS_MEASUREMENT,
    STATE_CLASS_TOTAL_INCREASING,
    UNIT_AMPERE,
    UNIT_CELSIUS,
    UNIT_EMPTY,
    UNIT_PERCENT,
    UNIT_VOLT,
    UNIT_WATT,
)

from . import CONF_XY_BMS_ID, XY_BMS_COMPONENT_SCHEMA

DEPENDENCIES = ["xy_bms"]

CODEOWNERS = ["@GoldServe"]

CONF_STATE_OF_CHARGE = "state_of_charge"
CONF_TOTAL_VOLTAGE = "total_voltage"
CONF_CHARGING_POWER = "charging_power"
CONF_DISCHARGING_POWER = "discharging_power"
CONF_NOMINAL_CAPACITY = "nominal_capacity"
CONF_CAPACITY_REMAINING = "capacity_remaining"
CONF_CHARGING_CYCLES = "charging_cycles"
CONF_MIN_CELL_VOLTAGE = "min_cell_voltage"
CONF_MAX_CELL_VOLTAGE = "max_cell_voltage"
CONF_MIN_VOLTAGE_CELL = "min_voltage_cell"
CONF_MAX_VOLTAGE_CELL = "max_voltage_cell"
CONF_DELTA_CELL_VOLTAGE = "delta_cell_voltage"
CONF_AVERAGE_CELL_VOLTAGE = "average_cell_voltage"
CONF_BATTERY_STRINGS = "battery_strings"
CONF_TEMPERATURE_SENSORS = "temperature_sensors"
CONF_CHARGE_VOLTAGE_LIMIT = "charge_voltage_limit"
CONF_DISCHARGE_VOLTAGE_LIMIT = "discharge_voltage_limit"
CONF_MAX_CHARGE_CURRENT = "max_charge_current"
CONF_MAX_DISCHARGE_CURRENT = "max_discharge_current"
CONF_CHARGE_DISCHARGE_STATUS_BITMASK = "charge_discharge_status_bitmask"
CONF_STATUS_1_BITMASK = "status_1_bitmask"
CONF_STATUS_2_BITMASK = "status_2_bitmask"
CONF_STATUS_3_BITMASK = "status_3_bitmask"
CONF_STATUS_4_BITMASK = "status_4_bitmask"
CONF_STATUS_5_BITMASK = "status_5_bitmask"

CONF_CELL_HIGH_VOLTAGE_LIMIT = "cell_high_voltage_limit"
CONF_CELL_LOW_VOLTAGE_LIMIT = "cell_low_voltage_limit"
CONF_CELL_UNDER_VOLTAGE_LIMIT = "cell_under_voltage_limit"
CONF_CHARGE_HIGH_TEMPERATURE_LIMIT = "charge_high_temperature_limit"
CONF_CHARGE_LOW_TEMPERATURE_LIMIT = "charge_low_temperature_limit"
CONF_CHARGE_CURRENT_LIMIT = "charge_current_limit"
CONF_MODULE_HIGH_VOLTAGE_LIMIT = "module_high_voltage_limit"
CONF_MODULE_LOW_VOLTAGE_LIMIT = "module_low_voltage_limit"
CONF_MODULE_UNDER_VOLTAGE_LIMIT = "module_under_voltage_limit"
CONF_DISCHARGE_HIGH_TEMPERATURE_LIMIT = "discharge_high_temperature_limit"
CONF_DISCHARGE_LOW_TEMPERATURE_LIMIT = "discharge_low_temperature_limit"
CONF_DISCHARGE_CURRENT_LIMIT = "discharge_current_limit"

CONF_SYSTEM_AVERAGE_MODULE_VOLTAGE = "system_average_module_voltage"
CONF_SYSTEM_TOTAL_CURRENT = "system_total_current"
CONF_SYSTEM_AVERAGE_STATE_OF_CHARGE = "system_average_state_of_charge"
CONF_SYSTEM_AVERAGE_CYCLE_NUMBER = "system_average_cycle_number"
CONF_SYSTEM_MAX_CYCLE_NUMBER = "system_max_cycle_number"
CONF_SYSTEM_AVERAGE_STATE_OF_HEALTH = "system_average_state_of_health"
CONF_SYSTEM_MIN_STATE_OF_HEALTH = "system_min_state_of_health"
CONF_SYSTEM_MAX_CELL_VOLTAGE = "system_max_cell_voltage"
CONF_SYSTEM_MAX_CELL_VOLTAGE_MODULE = "system_max_cell_voltage_module"
CONF_SYSTEM_MIN_CELL_VOLTAGE = "system_min_cell_voltage"
CONF_SYSTEM_MIN_CELL_VOLTAGE_MODULE = "system_min_cell_voltage_module"
CONF_SYSTEM_AVERAGE_CELL_TEMPERATURE = "system_average_cell_temperature"
CONF_SYSTEM_MAX_CELL_TEMPERATURE = "system_max_cell_temperature"
CONF_SYSTEM_MAX_CELL_TEMPERATURE_MODULE = "system_max_cell_temperature_module"
CONF_SYSTEM_MIN_CELL_TEMPERATURE = "system_min_cell_temperature"
CONF_SYSTEM_MIN_CELL_TEMPERATURE_MODULE = "system_min_cell_temperature_module"
CONF_SYSTEM_AVERAGE_MOSFET_TEMPERATURE = "system_average_mosfet_temperature"
CONF_SYSTEM_MAX_MOSFET_TEMPERATURE = "system_max_mosfet_temperature"
CONF_SYSTEM_MAX_MOSFET_TEMPERATURE_MODULE = "system_max_mosfet_temperature_module"
CONF_SYSTEM_MIN_MOSFET_TEMPERATURE = "system_min_mosfet_temperature"
CONF_SYSTEM_MIN_MOSFET_TEMPERATURE_MODULE = "system_min_mosfet_temperature_module"
CONF_SYSTEM_AVERAGE_BMS_TEMPERATURE = "system_average_bms_temperature"
CONF_SYSTEM_MAX_BMS_TEMPERATURE = "system_max_bms_temperature"
CONF_SYSTEM_MAX_BMS_TEMPERATURE_MODULE = "system_max_bms_temperature_module"
CONF_SYSTEM_MIN_BMS_TEMPERATURE = "system_min_bms_temperature"
CONF_SYSTEM_MIN_BMS_TEMPERATURE_MODULE = "system_min_bms_temperature_module"
CONF_SYSTEM_ALARM_1_BITMASK = "system_alarm_1_bitmask"
CONF_SYSTEM_ALARM_2_BITMASK = "system_alarm_2_bitmask"
CONF_SYSTEM_PROTECT_1_BITMASK = "system_protect_1_bitmask"
CONF_SYSTEM_PROTECT_2_BITMASK = "system_protect_2_bitmask"
CONF_SYSTEM_CHARGE_VOLTAGE_LIMIT = "system_charge_voltage_limit"
CONF_SYSTEM_DISCHARGE_VOLTAGE_LIMIT = "system_discharge_voltage_limit"
CONF_SYSTEM_MAX_CHARGE_CURRENT = "system_max_charge_current"
CONF_SYSTEM_MAX_DISCHARGE_CURRENT = "system_max_discharge_current"
CONF_SYSTEM_CHARGE_DISCHARGE_STATUS_BITMASK = "system_charge_discharge_status_bitmask"

ICON_CURRENT_DC = "mdi:current-dc"
ICON_BATTERY_STRINGS = "mdi:car-battery"
ICON_CAPACITY_REMAINING = "mdi:battery-50"
ICON_NOMINAL_CAPACITY = "mdi:battery-50"
ICON_CHARGING_CYCLES = "mdi:battery-sync"
ICON_MIN_CELL_VOLTAGE = "mdi:battery-minus-outline"
ICON_MAX_CELL_VOLTAGE = "mdi:battery-plus-outline"
ICON_MIN_VOLTAGE_CELL = "mdi:battery-minus-outline"
ICON_MAX_VOLTAGE_CELL = "mdi:battery-plus-outline"
ICON_STATUS_BITMASK = "mdi:heart-pulse"
ICON_LIMIT = "mdi:gauge"

UNIT_AMPERE_HOURS = "Ah"

CELLS = [f"cell_voltage_{i}" for i in range(1, 17)]

TEMPERATURES = [f"temperature_{i}" for i in range(1, 7)]

# key: sensor_schema kwargs
SENSOR_DEFS = {
    CONF_STATE_OF_CHARGE: {
        "unit_of_measurement": UNIT_PERCENT,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_BATTERY,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_TOTAL_VOLTAGE: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_CURRENT: {
        "unit_of_measurement": UNIT_AMPERE,
        "icon": ICON_CURRENT_DC,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_CURRENT,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_POWER: {
        "unit_of_measurement": UNIT_WATT,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_POWER,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_CHARGING_POWER: {
        "unit_of_measurement": UNIT_WATT,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_POWER,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_DISCHARGING_POWER: {
        "unit_of_measurement": UNIT_WATT,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_POWER,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_NOMINAL_CAPACITY: {
        "unit_of_measurement": UNIT_AMPERE_HOURS,
        "icon": ICON_NOMINAL_CAPACITY,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_EMPTY,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_CAPACITY_REMAINING: {
        "unit_of_measurement": UNIT_AMPERE_HOURS,
        "icon": ICON_CAPACITY_REMAINING,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_EMPTY,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_CHARGING_CYCLES: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_CHARGING_CYCLES,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "state_class": STATE_CLASS_TOTAL_INCREASING,
    },
    CONF_MIN_CELL_VOLTAGE: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_MIN_CELL_VOLTAGE,
        "accuracy_decimals": 3,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_MAX_CELL_VOLTAGE: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_MAX_CELL_VOLTAGE,
        "accuracy_decimals": 3,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_MIN_VOLTAGE_CELL: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_MIN_VOLTAGE_CELL,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_MAX_VOLTAGE_CELL: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_MAX_VOLTAGE_CELL,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_DELTA_CELL_VOLTAGE: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 4,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_AVERAGE_CELL_VOLTAGE: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 4,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_BATTERY_STRINGS: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_BATTERY_STRINGS,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_TEMPERATURE_SENSORS: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_CHARGE_VOLTAGE_LIMIT: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_DISCHARGE_VOLTAGE_LIMIT: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_MAX_CHARGE_CURRENT: {
        "unit_of_measurement": UNIT_AMPERE,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_CURRENT,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_MAX_DISCHARGE_CURRENT: {
        "unit_of_measurement": UNIT_AMPERE,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_CURRENT,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_CHARGE_DISCHARGE_STATUS_BITMASK: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_STATUS_BITMASK,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_STATUS_1_BITMASK: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_STATUS_BITMASK,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_STATUS_2_BITMASK: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_STATUS_BITMASK,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_STATUS_3_BITMASK: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_STATUS_BITMASK,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_STATUS_4_BITMASK: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_STATUS_BITMASK,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_STATUS_5_BITMASK: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_STATUS_BITMASK,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_CELL_HIGH_VOLTAGE_LIMIT: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 3,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_CELL_LOW_VOLTAGE_LIMIT: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 3,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_CELL_UNDER_VOLTAGE_LIMIT: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 3,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_CHARGE_HIGH_TEMPERATURE_LIMIT: {
        "unit_of_measurement": UNIT_CELSIUS,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_TEMPERATURE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_CHARGE_LOW_TEMPERATURE_LIMIT: {
        "unit_of_measurement": UNIT_CELSIUS,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_TEMPERATURE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_CHARGE_CURRENT_LIMIT: {
        "unit_of_measurement": UNIT_AMPERE,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_CURRENT,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_MODULE_HIGH_VOLTAGE_LIMIT: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_MODULE_LOW_VOLTAGE_LIMIT: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_MODULE_UNDER_VOLTAGE_LIMIT: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_DISCHARGE_HIGH_TEMPERATURE_LIMIT: {
        "unit_of_measurement": UNIT_CELSIUS,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_TEMPERATURE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_DISCHARGE_LOW_TEMPERATURE_LIMIT: {
        "unit_of_measurement": UNIT_CELSIUS,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_TEMPERATURE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_DISCHARGE_CURRENT_LIMIT: {
        "unit_of_measurement": UNIT_AMPERE,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_CURRENT,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_AVERAGE_MODULE_VOLTAGE: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_TOTAL_CURRENT: {
        "unit_of_measurement": UNIT_AMPERE,
        "icon": ICON_CURRENT_DC,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_CURRENT,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_AVERAGE_STATE_OF_CHARGE: {
        "unit_of_measurement": UNIT_PERCENT,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_BATTERY,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_AVERAGE_CYCLE_NUMBER: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_CHARGING_CYCLES,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MAX_CYCLE_NUMBER: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_CHARGING_CYCLES,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_AVERAGE_STATE_OF_HEALTH: {
        "unit_of_measurement": UNIT_PERCENT,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MIN_STATE_OF_HEALTH: {
        "unit_of_measurement": UNIT_PERCENT,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MAX_CELL_VOLTAGE: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_MAX_CELL_VOLTAGE,
        "accuracy_decimals": 3,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MAX_CELL_VOLTAGE_MODULE: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_MIN_CELL_VOLTAGE: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_MIN_CELL_VOLTAGE,
        "accuracy_decimals": 3,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MIN_CELL_VOLTAGE_MODULE: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_AVERAGE_CELL_TEMPERATURE: {
        "unit_of_measurement": UNIT_CELSIUS,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_TEMPERATURE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MAX_CELL_TEMPERATURE: {
        "unit_of_measurement": UNIT_CELSIUS,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_TEMPERATURE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MAX_CELL_TEMPERATURE_MODULE: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_MIN_CELL_TEMPERATURE: {
        "unit_of_measurement": UNIT_CELSIUS,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_TEMPERATURE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MIN_CELL_TEMPERATURE_MODULE: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_AVERAGE_MOSFET_TEMPERATURE: {
        "unit_of_measurement": UNIT_CELSIUS,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_TEMPERATURE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MAX_MOSFET_TEMPERATURE: {
        "unit_of_measurement": UNIT_CELSIUS,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_TEMPERATURE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MAX_MOSFET_TEMPERATURE_MODULE: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_MIN_MOSFET_TEMPERATURE: {
        "unit_of_measurement": UNIT_CELSIUS,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_TEMPERATURE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MIN_MOSFET_TEMPERATURE_MODULE: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_AVERAGE_BMS_TEMPERATURE: {
        "unit_of_measurement": UNIT_CELSIUS,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_TEMPERATURE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MAX_BMS_TEMPERATURE: {
        "unit_of_measurement": UNIT_CELSIUS,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_TEMPERATURE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MAX_BMS_TEMPERATURE_MODULE: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_MIN_BMS_TEMPERATURE: {
        "unit_of_measurement": UNIT_CELSIUS,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_TEMPERATURE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MIN_BMS_TEMPERATURE_MODULE: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_EMPTY,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_ALARM_1_BITMASK: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_STATUS_BITMASK,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_ALARM_2_BITMASK: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_STATUS_BITMASK,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_PROTECT_1_BITMASK: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_STATUS_BITMASK,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_PROTECT_2_BITMASK: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_STATUS_BITMASK,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
    CONF_SYSTEM_CHARGE_VOLTAGE_LIMIT: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_DISCHARGE_VOLTAGE_LIMIT: {
        "unit_of_measurement": UNIT_VOLT,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 2,
        "device_class": DEVICE_CLASS_VOLTAGE,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MAX_CHARGE_CURRENT: {
        "unit_of_measurement": UNIT_AMPERE,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_CURRENT,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_MAX_DISCHARGE_CURRENT: {
        "unit_of_measurement": UNIT_AMPERE,
        "icon": ICON_LIMIT,
        "accuracy_decimals": 1,
        "device_class": DEVICE_CLASS_CURRENT,
        "state_class": STATE_CLASS_MEASUREMENT,
    },
    CONF_SYSTEM_CHARGE_DISCHARGE_STATUS_BITMASK: {
        "unit_of_measurement": UNIT_EMPTY,
        "icon": ICON_STATUS_BITMASK,
        "accuracy_decimals": 0,
        "device_class": DEVICE_CLASS_EMPTY,
        "entity_category": ENTITY_CATEGORY_DIAGNOSTIC,
    },
}

_CELL_VOLTAGE_SCHEMA = sensor.sensor_schema(
    unit_of_measurement=UNIT_VOLT,
    icon=ICON_EMPTY,
    accuracy_decimals=3,
    device_class=DEVICE_CLASS_VOLTAGE,
    state_class=STATE_CLASS_MEASUREMENT,
)

_TEMPERATURE_SCHEMA = sensor.sensor_schema(
    unit_of_measurement=UNIT_CELSIUS,
    icon=ICON_EMPTY,
    accuracy_decimals=1,
    device_class=DEVICE_CLASS_TEMPERATURE,
    state_class=STATE_CLASS_MEASUREMENT,
)

CONFIG_SCHEMA = (
    XY_BMS_COMPONENT_SCHEMA.extend(
        {
            cv.Optional(key): sensor.sensor_schema(**kwargs)
            for key, kwargs in SENSOR_DEFS.items()
        }
    )
    .extend({cv.Optional(key): _CELL_VOLTAGE_SCHEMA for key in CELLS})
    .extend({cv.Optional(key): _TEMPERATURE_SCHEMA for key in TEMPERATURES})
)


async def to_code(config):
    hub = await cg.get_variable(config[CONF_XY_BMS_ID])
    for i, key in enumerate(TEMPERATURES):
        if key in config:
            conf = config[key]
            sens = await sensor.new_sensor(conf)
            cg.add(hub.set_temperature_sensor(i, sens))
    for i, key in enumerate(CELLS):
        if key in config:
            conf = config[key]
            sens = await sensor.new_sensor(conf)
            cg.add(hub.set_cell_voltage_sensor(i, sens))
    for key in SENSOR_DEFS:
        if key in config:
            conf = config[key]
            sens = await sensor.new_sensor(conf)
            cg.add(getattr(hub, f"set_{key}_sensor")(sens))
