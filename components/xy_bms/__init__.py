from esphome import pins
import esphome.codegen as cg
from esphome.components import uart
import esphome.config_validation as cv
from esphome.const import CONF_FLOW_CONTROL_PIN, CONF_ID
from esphome.cpp_helpers import gpio_pin_expression

CODEOWNERS = ["@GoldServe"]

DEPENDENCIES = ["uart"]
AUTO_LOAD = ["binary_sensor", "button", "sensor", "text_sensor"]
MULTI_CONF = True

CONF_XY_BMS_ID = "xy_bms_id"
CONF_RX_TIMEOUT = "rx_timeout"
CONF_ADDRESS = "address"
CONF_QUERY_SYSTEM_INFO = "query_system_info"

xy_bms_ns = cg.esphome_ns.namespace("xy_bms")
XyBms = xy_bms_ns.class_("XyBms", cg.PollingComponent, uart.UARTDevice)

XY_BMS_COMPONENT_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_XY_BMS_ID): cv.use_id(XyBms),
    }
)

CONFIG_SCHEMA = cv.All(
    cv.require_esphome_version(2024, 6, 0),
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(XyBms),
            cv.Optional(CONF_ADDRESS, default=0x02): cv.int_range(min=0x02, max=0xFF),
            cv.Optional(CONF_QUERY_SYSTEM_INFO, default=False): cv.boolean,
            cv.Optional(
                CONF_RX_TIMEOUT, default="150ms"
            ): cv.positive_time_period_milliseconds,
            cv.Optional(CONF_FLOW_CONTROL_PIN): pins.gpio_output_pin_schema,
        }
    )
    .extend(cv.polling_component_schema("5s"))
    .extend(uart.UART_DEVICE_SCHEMA),
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await uart.register_uart_device(var, config)

    cg.add(var.set_address(config[CONF_ADDRESS]))
    cg.add(var.set_query_system_info(config[CONF_QUERY_SYSTEM_INFO]))
    cg.add(var.set_rx_timeout(config[CONF_RX_TIMEOUT]))
    if CONF_FLOW_CONTROL_PIN in config:
        pin = await gpio_pin_expression(config[CONF_FLOW_CONTROL_PIN])
        cg.add(var.set_flow_control_pin(pin))
