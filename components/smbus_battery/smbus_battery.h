#pragma once

#include "esphome/core/component.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/i2c/i2c.h"

#ifdef USE_ESP8266
#include <Wire.h>
#endif

namespace esphome {
namespace smbus_battery {

// SMBus register addresses (SBS 1.1 specification)
static const uint8_t SMBUS_REG_MANUFACTURER_ACCESS = 0x00;
static const uint8_t SMBUS_REG_REMAINING_CAPACITY_ALARM = 0x01;
static const uint8_t SMBUS_REG_REMAINING_TIME_ALARM = 0x02;
static const uint8_t SMBUS_REG_BATTERY_MODE = 0x03;
static const uint8_t SMBUS_REG_AT_RATE = 0x04;
static const uint8_t SMBUS_REG_AT_RATE_TIME_TO_FULL = 0x05;
static const uint8_t SMBUS_REG_AT_RATE_TIME_TO_EMPTY = 0x06;
static const uint8_t SMBUS_REG_AT_RATE_OK = 0x07;
static const uint8_t SMBUS_REG_TEMPERATURE = 0x08;
static const uint8_t SMBUS_REG_VOLTAGE = 0x09;
static const uint8_t SMBUS_REG_CURRENT = 0x0A;
static const uint8_t SMBUS_REG_AVERAGE_CURRENT = 0x0B;
static const uint8_t SMBUS_REG_MAX_ERROR = 0x0C;
static const uint8_t SMBUS_REG_RELATIVE_SOC = 0x0D;
static const uint8_t SMBUS_REG_ABSOLUTE_SOC = 0x0E;
static const uint8_t SMBUS_REG_REMAINING_CAPACITY = 0x0F;
static const uint8_t SMBUS_REG_FULL_CHARGE_CAPACITY = 0x10;
static const uint8_t SMBUS_REG_RUN_TIME_TO_EMPTY = 0x11;
static const uint8_t SMBUS_REG_AVERAGE_TIME_TO_EMPTY = 0x12;
static const uint8_t SMBUS_REG_AVERAGE_TIME_TO_FULL = 0x13;
static const uint8_t SMBUS_REG_CHARGING_CURRENT = 0x14;
static const uint8_t SMBUS_REG_CHARGING_VOLTAGE = 0x15;
static const uint8_t SMBUS_REG_BATTERY_STATUS = 0x16;
static const uint8_t SMBUS_REG_CYCLE_COUNT = 0x17;
static const uint8_t SMBUS_REG_DESIGN_CAPACITY = 0x18;
static const uint8_t SMBUS_REG_DESIGN_VOLTAGE = 0x19;
static const uint8_t SMBUS_REG_SPEC_INFO = 0x1A;
static const uint8_t SMBUS_REG_MANUFACTURE_DATE = 0x1B;
static const uint8_t SMBUS_REG_SERIAL_NUMBER = 0x1C;
// 0x1D-0x1F are reserved
static const uint8_t SMBUS_REG_MANUFACTURER_NAME = 0x20;  // String
static const uint8_t SMBUS_REG_DEVICE_NAME = 0x21;        // String
static const uint8_t SMBUS_REG_DEVICE_CHEMISTRY = 0x22;   // String
static const uint8_t SMBUS_REG_MANUFACTURER_DATA = 0x23;  // Block
// Cell voltage registers - Multiple options for different manufacturers
// Option 1: Common generic registers (tested above - didn't work for Lenovo)
static const uint8_t SMBUS_REG_CELL_VOLTAGE_1 = 0x3C;
static const uint8_t SMBUS_REG_CELL_VOLTAGE_2 = 0x3D;
static const uint8_t SMBUS_REG_CELL_VOLTAGE_3 = 0x3E;
static const uint8_t SMBUS_REG_CELL_VOLTAGE_4 = 0x3F;
// Option 2: Alternative registers used by some TI/BQ chips in Lenovo packs
static const uint8_t SMBUS_REG_ALT_CELL_VOLTAGE_1 = 0x28;
static const uint8_t SMBUS_REG_ALT_CELL_VOLTAGE_2 = 0x29;
static const uint8_t SMBUS_REG_ALT_CELL_VOLTAGE_3 = 0x2A;
static const uint8_t SMBUS_REG_ALT_CELL_VOLTAGE_4 = 0x2B;
// Manufacturer Access sub-commands for cell voltages
static const uint16_t MFG_ACCESS_CELL_VOLTAGE_1 = 0x3C;
static const uint16_t MFG_ACCESS_CELL_VOLTAGE_2 = 0x3D;
static const uint16_t MFG_ACCESS_CELL_VOLTAGE_3 = 0x3E;
static const uint16_t MFG_ACCESS_CELL_VOLTAGE_4 = 0x3F;

class SMBusBatteryComponent : public PollingComponent, public i2c::I2CDevice {
 public:
  void setup() override;
  void dump_config() override;
  void update() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

  void set_voltage_sensor(sensor::Sensor *s) { voltage_sensor_ = s; }
  void set_current_sensor(sensor::Sensor *s) { current_sensor_ = s; }
  void set_temperature_sensor(sensor::Sensor *s) { temperature_sensor_ = s; }
  void set_state_of_charge_sensor(sensor::Sensor *s) { soc_sensor_ = s; }
  void set_remaining_capacity_sensor(sensor::Sensor *s) { remaining_capacity_sensor_ = s; }
  void set_full_charge_capacity_sensor(sensor::Sensor *s) { full_charge_capacity_sensor_ = s; }
  void set_cycle_count_sensor(sensor::Sensor *s) { cycle_count_sensor_ = s; }
  void set_mode_sensor(text_sensor::TextSensor *s) { mode_sensor_ = s; }
  void set_status_sensor(text_sensor::TextSensor *s) { status_sensor_ = s; }
  void set_average_current_sensor(sensor::Sensor *s) { average_current_sensor_ = s; }
  void set_max_error_sensor(sensor::Sensor *s) { max_error_sensor_ = s; }
  void set_absolute_soc_sensor(sensor::Sensor *s) { absolute_soc_sensor_ = s; }
  void set_run_time_to_empty_sensor(sensor::Sensor *s) { run_time_to_empty_sensor_ = s; }
  void set_average_time_to_empty_sensor(sensor::Sensor *s) { average_time_to_empty_sensor_ = s; }
  void set_average_time_to_full_sensor(sensor::Sensor *s) { average_time_to_full_sensor_ = s; }
  void set_charging_current_sensor(sensor::Sensor *s) { charging_current_sensor_ = s; }
  void set_charging_voltage_sensor(sensor::Sensor *s) { charging_voltage_sensor_ = s; }
  void set_design_capacity_sensor(sensor::Sensor *s) { design_capacity_sensor_ = s; }
  void set_design_voltage_sensor(sensor::Sensor *s) { design_voltage_sensor_ = s; }
  void set_manufacture_date_sensor(sensor::Sensor *s) { manufacture_date_sensor_ = s; }
  void set_serial_number_sensor(sensor::Sensor *s) { serial_number_sensor_ = s; }
  void set_cell_voltage_1_sensor(sensor::Sensor *s) { cell_voltage_1_sensor_ = s; }
  void set_cell_voltage_2_sensor(sensor::Sensor *s) { cell_voltage_2_sensor_ = s; }
  void set_cell_voltage_3_sensor(sensor::Sensor *s) { cell_voltage_3_sensor_ = s; }
  void set_cell_voltage_4_sensor(sensor::Sensor *s) { cell_voltage_4_sensor_ = s; }

 protected:
  uint16_t read_smbus_word_(uint8_t reg);
  uint16_t read_manufacturer_access_(uint16_t command);
  bool read_block_(uint8_t start_reg, uint8_t count, uint16_t *buffer);
  std::string decode_mode(uint16_t mode);
  std::string decode_status(uint16_t status);

#ifdef USE_ESP8266
  uint16_t read_word_esp8266_(uint8_t reg);
  bool read_block_esp8266_(uint8_t start_reg, uint8_t count, uint16_t *buffer);
#endif

  // Core sensors
  sensor::Sensor *voltage_sensor_{nullptr};
  sensor::Sensor *current_sensor_{nullptr};
  sensor::Sensor *temperature_sensor_{nullptr};
  sensor::Sensor *soc_sensor_{nullptr};
  sensor::Sensor *remaining_capacity_sensor_{nullptr};
  sensor::Sensor *full_charge_capacity_sensor_{nullptr};
  sensor::Sensor *cycle_count_sensor_{nullptr};
  text_sensor::TextSensor *mode_sensor_{nullptr};
  text_sensor::TextSensor *status_sensor_{nullptr};
  
  // Extended sensors
  sensor::Sensor *average_current_sensor_{nullptr};
  sensor::Sensor *max_error_sensor_{nullptr};
  sensor::Sensor *absolute_soc_sensor_{nullptr};
  sensor::Sensor *run_time_to_empty_sensor_{nullptr};
  sensor::Sensor *average_time_to_empty_sensor_{nullptr};
  sensor::Sensor *average_time_to_full_sensor_{nullptr};
  sensor::Sensor *charging_current_sensor_{nullptr};
  sensor::Sensor *charging_voltage_sensor_{nullptr};
  sensor::Sensor *design_capacity_sensor_{nullptr};
  sensor::Sensor *design_voltage_sensor_{nullptr};
  sensor::Sensor *manufacture_date_sensor_{nullptr};
  sensor::Sensor *serial_number_sensor_{nullptr};
  sensor::Sensor *cell_voltage_1_sensor_{nullptr};
  sensor::Sensor *cell_voltage_2_sensor_{nullptr};
  sensor::Sensor *cell_voltage_3_sensor_{nullptr};
  sensor::Sensor *cell_voltage_4_sensor_{nullptr};
  
  // Cache for static values that don't change
  bool static_values_read_{false};
  uint16_t cached_design_capacity_{0xFFFF};
  uint16_t cached_design_voltage_{0xFFFF};
  uint16_t cached_manufacture_date_{0xFFFF};
  uint16_t cached_serial_number_{0xFFFF};
};

}  // namespace smbus_battery
}  // namespace esphome
