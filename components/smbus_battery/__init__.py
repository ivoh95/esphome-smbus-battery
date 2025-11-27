import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import i2c, sensor, text_sensor
from esphome.const import (
    CONF_ID,
    CONF_VOLTAGE,
    CONF_CURRENT,
    CONF_TEMPERATURE,
    STATE_CLASS_MEASUREMENT,
    DEVICE_CLASS_VOLTAGE,
    DEVICE_CLASS_BATTERY,
    DEVICE_CLASS_CURRENT,
    DEVICE_CLASS_TEMPERATURE,
    UNIT_VOLT,
    UNIT_PERCENT,
    UNIT_AMPERE,
    UNIT_CELSIUS,
)

DEPENDENCIES = ["i2c"]
AUTO_LOAD = ["sensor", "text_sensor"]

CONF_MODE = "mode"
CONF_STATUS = "status"
CONF_STATE_OF_CHARGE = "state_of_charge"
CONF_REMAINING_CAPACITY = "remaining_capacity"
CONF_FULL_CHARGE_CAPACITY = "full_charge_capacity"
CONF_CYCLE_COUNT = "cycle_count"
CONF_AVERAGE_CURRENT = "average_current"
CONF_MAX_ERROR = "max_error"
CONF_ABSOLUTE_SOC = "absolute_soc"
CONF_RUN_TIME_TO_EMPTY = "run_time_to_empty"
CONF_AVERAGE_TIME_TO_EMPTY = "average_time_to_empty"
CONF_AVERAGE_TIME_TO_FULL = "average_time_to_full"
CONF_CHARGING_CURRENT = "charging_current"
CONF_CHARGING_VOLTAGE = "charging_voltage"
CONF_DESIGN_CAPACITY = "design_capacity"
CONF_DESIGN_VOLTAGE = "design_voltage"
CONF_MANUFACTURE_DATE = "manufacture_date"
CONF_SERIAL_NUMBER = "serial_number"
CONF_CELL_VOLTAGE_1 = "cell_voltage_1"
CONF_CELL_VOLTAGE_2 = "cell_voltage_2"
CONF_CELL_VOLTAGE_3 = "cell_voltage_3"
CONF_CELL_VOLTAGE_4 = "cell_voltage_4"

smbus_battery_ns = cg.esphome_ns.namespace("smbus_battery")
SMBusBatteryComponent = smbus_battery_ns.class_(
    "SMBusBatteryComponent", cg.PollingComponent, i2c.I2CDevice
)

CONFIG_SCHEMA = (
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(SMBusBatteryComponent),
            cv.Optional(CONF_VOLTAGE): sensor.sensor_schema(
                unit_of_measurement=UNIT_VOLT,
                accuracy_decimals=3,
                device_class=DEVICE_CLASS_VOLTAGE,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_MODE): text_sensor.text_sensor_schema(),
            cv.Optional(CONF_STATUS): text_sensor.text_sensor_schema(),
            cv.Optional(CONF_STATE_OF_CHARGE): sensor.sensor_schema(
                unit_of_measurement=UNIT_PERCENT,
                accuracy_decimals=0,
                device_class=DEVICE_CLASS_BATTERY,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_CURRENT): sensor.sensor_schema(
                unit_of_measurement=UNIT_AMPERE,
                accuracy_decimals=3,
                device_class=DEVICE_CLASS_CURRENT,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_TEMPERATURE): sensor.sensor_schema(
                unit_of_measurement=UNIT_CELSIUS,
                accuracy_decimals=1,
                device_class=DEVICE_CLASS_TEMPERATURE,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_REMAINING_CAPACITY): sensor.sensor_schema(
                unit_of_measurement="mAh",
                accuracy_decimals=0,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_FULL_CHARGE_CAPACITY): sensor.sensor_schema(
                unit_of_measurement="mAh",
                accuracy_decimals=0,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_CYCLE_COUNT): sensor.sensor_schema(
                accuracy_decimals=0,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_AVERAGE_CURRENT): sensor.sensor_schema(
                unit_of_measurement=UNIT_AMPERE,
                accuracy_decimals=3,
                device_class=DEVICE_CLASS_CURRENT,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_MAX_ERROR): sensor.sensor_schema(
                unit_of_measurement=UNIT_PERCENT,
                accuracy_decimals=0,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_ABSOLUTE_SOC): sensor.sensor_schema(
                unit_of_measurement=UNIT_PERCENT,
                accuracy_decimals=0,
                device_class=DEVICE_CLASS_BATTERY,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_RUN_TIME_TO_EMPTY): sensor.sensor_schema(
                unit_of_measurement="min",
                accuracy_decimals=0,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_AVERAGE_TIME_TO_EMPTY): sensor.sensor_schema(
                unit_of_measurement="min",
                accuracy_decimals=0,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_AVERAGE_TIME_TO_FULL): sensor.sensor_schema(
                unit_of_measurement="min",
                accuracy_decimals=0,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_CHARGING_CURRENT): sensor.sensor_schema(
                unit_of_measurement=UNIT_AMPERE,
                accuracy_decimals=3,
                device_class=DEVICE_CLASS_CURRENT,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_CHARGING_VOLTAGE): sensor.sensor_schema(
                unit_of_measurement=UNIT_VOLT,
                accuracy_decimals=3,
                device_class=DEVICE_CLASS_VOLTAGE,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_DESIGN_CAPACITY): sensor.sensor_schema(
                unit_of_measurement="mAh",
                accuracy_decimals=0,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_DESIGN_VOLTAGE): sensor.sensor_schema(
                unit_of_measurement=UNIT_VOLT,
                accuracy_decimals=3,
                device_class=DEVICE_CLASS_VOLTAGE,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_MANUFACTURE_DATE): sensor.sensor_schema(
                accuracy_decimals=0,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_SERIAL_NUMBER): sensor.sensor_schema(
                accuracy_decimals=0,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_CELL_VOLTAGE_1): sensor.sensor_schema(
                unit_of_measurement=UNIT_VOLT,
                accuracy_decimals=3,
                device_class=DEVICE_CLASS_VOLTAGE,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_CELL_VOLTAGE_2): sensor.sensor_schema(
                unit_of_measurement=UNIT_VOLT,
                accuracy_decimals=3,
                device_class=DEVICE_CLASS_VOLTAGE,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_CELL_VOLTAGE_3): sensor.sensor_schema(
                unit_of_measurement=UNIT_VOLT,
                accuracy_decimals=3,
                device_class=DEVICE_CLASS_VOLTAGE,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_CELL_VOLTAGE_4): sensor.sensor_schema(
                unit_of_measurement=UNIT_VOLT,
                accuracy_decimals=3,
                device_class=DEVICE_CLASS_VOLTAGE,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
        }
    )
    .extend(cv.polling_component_schema("2s"))
    .extend(i2c.i2c_device_schema(0x0B))
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await i2c.register_i2c_device(var, config)

    if voltage_config := config.get(CONF_VOLTAGE):
        sens = await sensor.new_sensor(voltage_config)
        cg.add(var.set_voltage_sensor(sens))

    if mode_config := config.get(CONF_MODE):
        sens = await text_sensor.new_text_sensor(mode_config)
        cg.add(var.set_mode_sensor(sens))

    if status_config := config.get(CONF_STATUS):
        sens = await text_sensor.new_text_sensor(status_config)
        cg.add(var.set_status_sensor(sens))

    if soc_config := config.get(CONF_STATE_OF_CHARGE):
        sens = await sensor.new_sensor(soc_config)
        cg.add(var.set_state_of_charge_sensor(sens))

    if current_config := config.get(CONF_CURRENT):
        sens = await sensor.new_sensor(current_config)
        cg.add(var.set_current_sensor(sens))

    if temperature_config := config.get(CONF_TEMPERATURE):
        sens = await sensor.new_sensor(temperature_config)
        cg.add(var.set_temperature_sensor(sens))

    if remaining_config := config.get(CONF_REMAINING_CAPACITY):
        sens = await sensor.new_sensor(remaining_config)
        cg.add(var.set_remaining_capacity_sensor(sens))

    if full_config := config.get(CONF_FULL_CHARGE_CAPACITY):
        sens = await sensor.new_sensor(full_config)
        cg.add(var.set_full_charge_capacity_sensor(sens))

    if cycle_config := config.get(CONF_CYCLE_COUNT):
        sens = await sensor.new_sensor(cycle_config)
        cg.add(var.set_cycle_count_sensor(sens))

    if average_current_config := config.get(CONF_AVERAGE_CURRENT):
        sens = await sensor.new_sensor(average_current_config)
        cg.add(var.set_average_current_sensor(sens))

    if max_error_config := config.get(CONF_MAX_ERROR):
        sens = await sensor.new_sensor(max_error_config)
        cg.add(var.set_max_error_sensor(sens))

    if absolute_soc_config := config.get(CONF_ABSOLUTE_SOC):
        sens = await sensor.new_sensor(absolute_soc_config)
        cg.add(var.set_absolute_soc_sensor(sens))

    if run_time_config := config.get(CONF_RUN_TIME_TO_EMPTY):
        sens = await sensor.new_sensor(run_time_config)
        cg.add(var.set_run_time_to_empty_sensor(sens))

    if avg_time_empty_config := config.get(CONF_AVERAGE_TIME_TO_EMPTY):
        sens = await sensor.new_sensor(avg_time_empty_config)
        cg.add(var.set_average_time_to_empty_sensor(sens))

    if avg_time_full_config := config.get(CONF_AVERAGE_TIME_TO_FULL):
        sens = await sensor.new_sensor(avg_time_full_config)
        cg.add(var.set_average_time_to_full_sensor(sens))

    if charging_current_config := config.get(CONF_CHARGING_CURRENT):
        sens = await sensor.new_sensor(charging_current_config)
        cg.add(var.set_charging_current_sensor(sens))

    if charging_voltage_config := config.get(CONF_CHARGING_VOLTAGE):
        sens = await sensor.new_sensor(charging_voltage_config)
        cg.add(var.set_charging_voltage_sensor(sens))

    if design_capacity_config := config.get(CONF_DESIGN_CAPACITY):
        sens = await sensor.new_sensor(design_capacity_config)
        cg.add(var.set_design_capacity_sensor(sens))

    if design_voltage_config := config.get(CONF_DESIGN_VOLTAGE):
        sens = await sensor.new_sensor(design_voltage_config)
        cg.add(var.set_design_voltage_sensor(sens))

    if manufacture_date_config := config.get(CONF_MANUFACTURE_DATE):
        sens = await sensor.new_sensor(manufacture_date_config)
        cg.add(var.set_manufacture_date_sensor(sens))

    if serial_number_config := config.get(CONF_SERIAL_NUMBER):
        sens = await sensor.new_sensor(serial_number_config)
        cg.add(var.set_serial_number_sensor(sens))

    if cell_voltage_1_config := config.get(CONF_CELL_VOLTAGE_1):
        sens = await sensor.new_sensor(cell_voltage_1_config)
        cg.add(var.set_cell_voltage_1_sensor(sens))

    if cell_voltage_2_config := config.get(CONF_CELL_VOLTAGE_2):
        sens = await sensor.new_sensor(cell_voltage_2_config)
        cg.add(var.set_cell_voltage_2_sensor(sens))

    if cell_voltage_3_config := config.get(CONF_CELL_VOLTAGE_3):
        sens = await sensor.new_sensor(cell_voltage_3_config)
        cg.add(var.set_cell_voltage_3_sensor(sens))

    if cell_voltage_4_config := config.get(CONF_CELL_VOLTAGE_4):
        sens = await sensor.new_sensor(cell_voltage_4_config)
        cg.add(var.set_cell_voltage_4_sensor(sens))
