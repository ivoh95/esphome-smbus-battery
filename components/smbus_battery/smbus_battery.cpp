#include "smbus_battery.h"
#include "esphome/core/log.h"

namespace esphome {
namespace smbus_battery {

static const char *const TAG = "smbus_battery";

void SMBusBatteryComponent::setup() {
  ESP_LOGCONFIG(TAG, "Setting up SMBus Battery...");
#ifdef USE_ESP8266
  // Reduce clock stretching timeout and set Wire timeout for faster I2C
  Wire.setClockStretchLimit(1500);  // Reduce from default 230us to 1500us (sufficient for SMBus)
  Wire.setTimeout(10);  // Set 10ms timeout instead of default 50ms
#endif
}

void SMBusBatteryComponent::dump_config() {
  ESP_LOGCONFIG(TAG, "SMBus Battery:");
  LOG_I2C_DEVICE(this);
  LOG_UPDATE_INTERVAL(this);
  LOG_SENSOR("  ", "Voltage", this->voltage_sensor_);
  LOG_SENSOR("  ", "Current", this->current_sensor_);
  LOG_SENSOR("  ", "Temperature", this->temperature_sensor_);
  LOG_SENSOR("  ", "State of Charge", this->soc_sensor_);
  LOG_SENSOR("  ", "Remaining Capacity", this->remaining_capacity_sensor_);
  LOG_SENSOR("  ", "Full Charge Capacity", this->full_charge_capacity_sensor_);
  LOG_SENSOR("  ", "Cycle Count", this->cycle_count_sensor_);
  LOG_TEXT_SENSOR("  ", "Mode", this->mode_sensor_);
  LOG_TEXT_SENSOR("  ", "Status", this->status_sensor_);
  LOG_SENSOR("  ", "Average Current", this->average_current_sensor_);
  LOG_SENSOR("  ", "Max Error", this->max_error_sensor_);
  LOG_SENSOR("  ", "Absolute SOC", this->absolute_soc_sensor_);
  LOG_SENSOR("  ", "Run Time to Empty", this->run_time_to_empty_sensor_);
  LOG_SENSOR("  ", "Average Time to Empty", this->average_time_to_empty_sensor_);
  LOG_SENSOR("  ", "Average Time to Full", this->average_time_to_full_sensor_);
  LOG_SENSOR("  ", "Charging Current", this->charging_current_sensor_);
  LOG_SENSOR("  ", "Charging Voltage", this->charging_voltage_sensor_);
  LOG_SENSOR("  ", "Design Capacity", this->design_capacity_sensor_);
  LOG_SENSOR("  ", "Design Voltage", this->design_voltage_sensor_);
  LOG_SENSOR("  ", "Manufacture Date", this->manufacture_date_sensor_);
  LOG_SENSOR("  ", "Serial Number", this->serial_number_sensor_);
  LOG_SENSOR("  ", "Cell Voltage 1", this->cell_voltage_1_sensor_);
  LOG_SENSOR("  ", "Cell Voltage 2", this->cell_voltage_2_sensor_);
  LOG_SENSOR("  ", "Cell Voltage 3", this->cell_voltage_3_sensor_);
  LOG_SENSOR("  ", "Cell Voltage 4", this->cell_voltage_4_sensor_);
}

std::string SMBusBatteryComponent::decode_mode(uint16_t mode) {
  // SBS Battery Mode register (0x03) bit definitions
  std::string result;
  result.reserve(128);  // Pre-allocate space
  
  if (mode & 0x8000) result += "INTERNAL_CHARGE_CTRL ";
  if (mode & 0x4000) result += "PRIMARY_BATTERY ";
  if (mode & 0x2000) result += "CONDITION_FLAG ";
  if (mode & 0x0100) result += "CHARGE_CONTROLLER ";
  if (mode & 0x0020) result += "ALARM_MODE ";
  if (mode & 0x0004) result += "CHARGER_MODE ";
  if (mode & 0x0002) result += "CAPACITY_MODE ";
  
  if (result.empty()) {
    return "NORMAL";
  }
  // Remove trailing space
  result.pop_back();
  return result;
}

std::string SMBusBatteryComponent::decode_status(uint16_t status) {
  // SBS Battery Status register (0x16) bit definitions
  std::string result;
  result.reserve(128);  // Pre-allocate space
  
  if (status & 0x8000) result += "OVER_CHARGED_ALARM ";
  if (status & 0x4000) result += "TERMINATE_CHARGE_ALARM ";
  if (status & 0x1000) result += "OVER_TEMP_ALARM ";
  if (status & 0x0800) result += "TERMINATE_DISCHARGE_ALARM ";
  if (status & 0x0200) result += "REMAINING_CAPACITY_ALARM ";
  if (status & 0x0100) result += "REMAINING_TIME_ALARM ";
  if (status & 0x0080) result += "INITIALIZED ";
  if (status & 0x0040) result += "DISCHARGING ";
  if (status & 0x0020) result += "FULLY_CHARGED ";
  if (status & 0x0010) result += "FULLY_DISCHARGED ";
  
  if (result.empty()) {
    return "OK";
  }
  // Remove trailing space
  result.pop_back();
  return result;
}

void SMBusBatteryComponent::update() {
  // Only read registers for configured sensors to reduce I2C operations
  uint16_t mode = this->mode_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_BATTERY_MODE) : 0xFFFF;
  uint16_t temperature = this->temperature_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_TEMPERATURE) : 0xFFFF;
  uint16_t voltage = this->voltage_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_VOLTAGE) : 0xFFFF;
  uint16_t current = this->current_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_CURRENT) : 0xFFFF;
  uint16_t average_current = this->average_current_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_AVERAGE_CURRENT) : 0xFFFF;
  uint16_t max_error = this->max_error_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_MAX_ERROR) : 0xFFFF;
  uint16_t soc = this->soc_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_RELATIVE_SOC) : 0xFFFF;
  uint16_t absolute_soc = this->absolute_soc_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_ABSOLUTE_SOC) : 0xFFFF;
  uint16_t remaining_capacity = this->remaining_capacity_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_REMAINING_CAPACITY) : 0xFFFF;
  uint16_t full_charge_capacity = this->full_charge_capacity_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_FULL_CHARGE_CAPACITY) : 0xFFFF;
  uint16_t run_time_to_empty = this->run_time_to_empty_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_RUN_TIME_TO_EMPTY) : 0xFFFF;
  uint16_t average_time_to_empty = this->average_time_to_empty_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_AVERAGE_TIME_TO_EMPTY) : 0xFFFF;
  uint16_t average_time_to_full = this->average_time_to_full_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_AVERAGE_TIME_TO_FULL) : 0xFFFF;
  uint16_t charging_current = this->charging_current_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_CHARGING_CURRENT) : 0xFFFF;
  uint16_t charging_voltage = this->charging_voltage_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_CHARGING_VOLTAGE) : 0xFFFF;
  uint16_t status = this->status_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_BATTERY_STATUS) : 0xFFFF;
  uint16_t cycle_count = this->cycle_count_sensor_ != nullptr ? this->read_smbus_word_(SMBUS_REG_CYCLE_COUNT) : 0xFFFF;
  
  // Read static values only once and cache them
  uint16_t design_capacity = 0xFFFF;
  uint16_t design_voltage = 0xFFFF;
  uint16_t manufacture_date = 0xFFFF;
  uint16_t serial_number = 0xFFFF;
  
  if (!this->static_values_read_) {
    if (this->design_capacity_sensor_ != nullptr) {
      this->cached_design_capacity_ = this->read_smbus_word_(SMBUS_REG_DESIGN_CAPACITY);
    }
    if (this->design_voltage_sensor_ != nullptr) {
      this->cached_design_voltage_ = this->read_smbus_word_(SMBUS_REG_DESIGN_VOLTAGE);
    }
    if (this->manufacture_date_sensor_ != nullptr) {
      this->cached_manufacture_date_ = this->read_smbus_word_(SMBUS_REG_MANUFACTURE_DATE);
    }
    if (this->serial_number_sensor_ != nullptr) {
      this->cached_serial_number_ = this->read_smbus_word_(SMBUS_REG_SERIAL_NUMBER);
    }
    this->static_values_read_ = true;
  }
  
  design_capacity = this->cached_design_capacity_;
  design_voltage = this->cached_design_voltage_;
  manufacture_date = this->cached_manufacture_date_;
  serial_number = this->cached_serial_number_;
  
  // Read cell voltages - Only if sensors are configured
  uint16_t cell_voltage_1 = 0xFFFF;
  uint16_t cell_voltage_2 = 0xFFFF;
  uint16_t cell_voltage_3 = 0xFFFF;
  uint16_t cell_voltage_4 = 0xFFFF;
  
  // Only attempt to read cell voltages if at least one sensor is configured
  if (this->cell_voltage_1_sensor_ != nullptr || this->cell_voltage_2_sensor_ != nullptr ||
      this->cell_voltage_3_sensor_ != nullptr || this->cell_voltage_4_sensor_ != nullptr) {
    // Method 1: Standard registers 0x3C-0x3F (generic)
    cell_voltage_1 = this->read_smbus_word_(SMBUS_REG_CELL_VOLTAGE_1);
    cell_voltage_2 = this->read_smbus_word_(SMBUS_REG_CELL_VOLTAGE_2);
    cell_voltage_3 = this->read_smbus_word_(SMBUS_REG_CELL_VOLTAGE_3);
    cell_voltage_4 = this->read_smbus_word_(SMBUS_REG_CELL_VOLTAGE_4);
    
    // Method 2: If method 1 gives unreasonable values, try alternative registers 0x28-0x2B
    // Check if values are unreasonable (> 5V per cell or total > pack voltage)
    if (cell_voltage_1 > 5000 || cell_voltage_1 == 0xFFFF) {
      cell_voltage_1 = this->read_smbus_word_(SMBUS_REG_ALT_CELL_VOLTAGE_1);
      cell_voltage_2 = this->read_smbus_word_(SMBUS_REG_ALT_CELL_VOLTAGE_2);
      cell_voltage_3 = this->read_smbus_word_(SMBUS_REG_ALT_CELL_VOLTAGE_3);
      cell_voltage_4 = this->read_smbus_word_(SMBUS_REG_ALT_CELL_VOLTAGE_4);
      
      // Method 3: If still bad, try Manufacturer Access commands
      if (cell_voltage_1 > 5000 || cell_voltage_1 == 0xFFFF) {
        cell_voltage_1 = this->read_manufacturer_access_(MFG_ACCESS_CELL_VOLTAGE_1);
        cell_voltage_2 = this->read_manufacturer_access_(MFG_ACCESS_CELL_VOLTAGE_2);
        cell_voltage_3 = this->read_manufacturer_access_(MFG_ACCESS_CELL_VOLTAGE_3);
        cell_voltage_4 = this->read_manufacturer_access_(MFG_ACCESS_CELL_VOLTAGE_4);
      }
    }
  }

  // Publish sensors
  if (this->voltage_sensor_ != nullptr && voltage != 0xFFFF) {
    this->voltage_sensor_->publish_state(voltage / 1000.0f);  // mV to V
  }
  
  if (this->current_sensor_ != nullptr && current != 0xFFFF) {
    int16_t signed_current = (int16_t)current;
    this->current_sensor_->publish_state(signed_current / 1000.0f);  // mA to A
  }
  
  if (this->temperature_sensor_ != nullptr && temperature != 0xFFFF) {
    float temp_celsius = (temperature / 10.0f) - 273.15f;  // 0.1K to °C
    this->temperature_sensor_->publish_state(temp_celsius);
  }
  
  if (this->soc_sensor_ != nullptr && soc != 0xFFFF) {
    this->soc_sensor_->publish_state(soc);
  }
  
  if (this->remaining_capacity_sensor_ != nullptr && remaining_capacity != 0xFFFF) {
    this->remaining_capacity_sensor_->publish_state(remaining_capacity);
  }
  
  if (this->full_charge_capacity_sensor_ != nullptr && full_charge_capacity != 0xFFFF) {
    this->full_charge_capacity_sensor_->publish_state(full_charge_capacity);
  }
  
  if (this->cycle_count_sensor_ != nullptr && cycle_count != 0xFFFF) {
    this->cycle_count_sensor_->publish_state(cycle_count);
  }
  
  if (this->mode_sensor_ != nullptr && mode != 0xFFFF) {
    this->mode_sensor_->publish_state(this->decode_mode(mode));
  }
  
  if (this->status_sensor_ != nullptr && status != 0xFFFF) {
    this->status_sensor_->publish_state(this->decode_status(status));
  }
  
  if (this->average_current_sensor_ != nullptr && average_current != 0xFFFF) {
    int16_t signed_avg_current = (int16_t)average_current;
    this->average_current_sensor_->publish_state(signed_avg_current / 1000.0f);  // mA to A
  }
  
  if (this->max_error_sensor_ != nullptr && max_error != 0xFFFF) {
    this->max_error_sensor_->publish_state(max_error);
  }
  
  if (this->absolute_soc_sensor_ != nullptr && absolute_soc != 0xFFFF) {
    this->absolute_soc_sensor_->publish_state(absolute_soc);
  }
  
  if (this->run_time_to_empty_sensor_ != nullptr && run_time_to_empty != 0xFFFF) {
    this->run_time_to_empty_sensor_->publish_state(run_time_to_empty);  // minutes
  }
  
  if (this->average_time_to_empty_sensor_ != nullptr && average_time_to_empty != 0xFFFF) {
    this->average_time_to_empty_sensor_->publish_state(average_time_to_empty);  // minutes
  }
  
  if (this->average_time_to_full_sensor_ != nullptr && average_time_to_full != 0xFFFF) {
    this->average_time_to_full_sensor_->publish_state(average_time_to_full);  // minutes
  }
  
  if (this->charging_current_sensor_ != nullptr && charging_current != 0xFFFF) {
    this->charging_current_sensor_->publish_state(charging_current / 1000.0f);  // mA to A
  }
  
  if (this->charging_voltage_sensor_ != nullptr && charging_voltage != 0xFFFF) {
    this->charging_voltage_sensor_->publish_state(charging_voltage / 1000.0f);  // mV to V
  }
  
  if (this->design_capacity_sensor_ != nullptr && design_capacity != 0xFFFF) {
    this->design_capacity_sensor_->publish_state(design_capacity);
  }
  
  if (this->design_voltage_sensor_ != nullptr && design_voltage != 0xFFFF) {
    this->design_voltage_sensor_->publish_state(design_voltage / 1000.0f);  // mV to V
  }
  
  if (this->manufacture_date_sensor_ != nullptr && manufacture_date != 0xFFFF) {
    this->manufacture_date_sensor_->publish_state(manufacture_date);
  }
  
  if (this->serial_number_sensor_ != nullptr && serial_number != 0xFFFF) {
    this->serial_number_sensor_->publish_state(serial_number);
  }
  
  if (this->cell_voltage_1_sensor_ != nullptr && cell_voltage_1 != 0xFFFF) {
    this->cell_voltage_1_sensor_->publish_state(cell_voltage_1 / 1000.0f);  // mV to V
  }
  
  if (this->cell_voltage_2_sensor_ != nullptr && cell_voltage_2 != 0xFFFF) {
    this->cell_voltage_2_sensor_->publish_state(cell_voltage_2 / 1000.0f);  // mV to V
  }
  
  if (this->cell_voltage_3_sensor_ != nullptr && cell_voltage_3 != 0xFFFF) {
    this->cell_voltage_3_sensor_->publish_state(cell_voltage_3 / 1000.0f);  // mV to V
  }
  
  if (this->cell_voltage_4_sensor_ != nullptr && cell_voltage_4 != 0xFFFF) {
    this->cell_voltage_4_sensor_->publish_state(cell_voltage_4 / 1000.0f);  // mV to V
  }

  ESP_LOGD(TAG, "V=%umV I=%dmA T=%.1fC SOC=%u%% Rem=%umAh Full=%umAh Cycles=%u", 
           voltage, (int16_t)current, (temperature / 10.0f) - 273.15f, soc, 
           remaining_capacity, full_charge_capacity, cycle_count);
}

uint16_t SMBusBatteryComponent::read_smbus_word_(uint8_t reg) {
#ifdef USE_ESP8266
  return this->read_word_esp8266_(reg);
#else
  // Use ESPHome's I2CDevice methods for ESP32
  if (!this->write(&reg, 1, false)) {
    ESP_LOGW(TAG, "Failed to write register 0x%02X", reg);
    return 0xFFFF;
  }
  
  uint8_t data[2];
  if (!this->read(data, 2)) {
    ESP_LOGW(TAG, "Failed to read from register 0x%02X", reg);
    return 0xFFFF;
  }
  
  return (uint16_t) data[0] | ((uint16_t) data[1] << 8);
#endif
}

uint16_t SMBusBatteryComponent::read_manufacturer_access_(uint16_t command) {
  // Write command to Manufacturer Access register (0x00)
  // Then read back the result from register 0x00
#ifdef USE_ESP8266
  Wire.beginTransmission(this->address_);
  Wire.write(SMBUS_REG_MANUFACTURER_ACCESS);
  Wire.write(command & 0xFF);        // LSB
  Wire.write((command >> 8) & 0xFF); // MSB
  uint8_t error = Wire.endTransmission(true);
  
  if (error != 0) {
    ESP_LOGW(TAG, "Failed to write MfgAccess command 0x%04X: %d", command, error);
    return 0xFFFF;
  }
  
  // Give battery time to process command
  delayMicroseconds(2000);  // 2ms is sufficient for most SMBus devices
  
  // Read result from register 0x00
  Wire.beginTransmission(this->address_);
  Wire.write(SMBUS_REG_MANUFACTURER_ACCESS);
  error = Wire.endTransmission(false);
  
  if (error != 0) {
    ESP_LOGW(TAG, "Failed to read MfgAccess result: %d", error);
    return 0xFFFF;
  }
  
  uint8_t received = Wire.requestFrom(this->address_, (uint8_t) 2, (uint8_t) true);
  if (received != 2) {
    ESP_LOGW(TAG, "Failed to read MfgAccess result: received %d bytes", received);
    return 0xFFFF;
  }
  
  uint8_t lsb = Wire.read();
  uint8_t msb = Wire.read();
  return (uint16_t) lsb | ((uint16_t) msb << 8);
#else
  // ESP32 implementation
  uint8_t cmd_data[3] = {SMBUS_REG_MANUFACTURER_ACCESS, (uint8_t)(command & 0xFF), (uint8_t)((command >> 8) & 0xFF)};
  if (!this->write(cmd_data, 3)) {
    ESP_LOGW(TAG, "Failed to write MfgAccess command 0x%04X", command);
    return 0xFFFF;
  }
  
  delayMicroseconds(2000);  // 2ms is sufficient for most SMBus devices
  
  uint8_t reg = SMBUS_REG_MANUFACTURER_ACCESS;
  if (!this->write(&reg, 1, false)) {
    ESP_LOGW(TAG, "Failed to read MfgAccess result");
    return 0xFFFF;
  }
  
  uint8_t data[2];
  if (!this->read(data, 2)) {
    ESP_LOGW(TAG, "Failed to read MfgAccess result");
    return 0xFFFF;
  }
  
  return (uint16_t) data[0] | ((uint16_t) data[1] << 8);
#endif
}

#ifdef USE_ESP8266
uint16_t SMBusBatteryComponent::read_word_esp8266_(uint8_t reg) {
  Wire.beginTransmission(this->address_);
  Wire.write(reg);
  uint8_t error = Wire.endTransmission(false);  // Repeated start, no stop

  if (error != 0) {
    ESP_LOGW(TAG, "Failed to write register 0x%02X: %d", reg, error);
    return 0xFFFF;
  }

  // Request 2 bytes with immediate stop after read
  uint8_t received = Wire.requestFrom(this->address_, (uint8_t) 2, (uint8_t) true);
  if (received != 2) {
    ESP_LOGW(TAG, "Failed to read from register 0x%02X: received %d bytes", reg, received);
    return 0xFFFF;
  }

  // Read bytes immediately while they're in the buffer
  uint8_t lsb = Wire.read();
  uint8_t msb = Wire.read();
  return (uint16_t) lsb | ((uint16_t) msb << 8);
}

bool SMBusBatteryComponent::read_block_esp8266_(uint8_t start_reg, uint8_t count, uint16_t *buffer) {
  // Read multiple consecutive 16-bit registers
  // This is much faster than reading them individually
  for (uint8_t i = 0; i < count; i++) {
    uint16_t value = this->read_word_esp8266_(start_reg + i);
    if (value == 0xFFFF) {
      // On failure, mark remaining as invalid and return false
      for (uint8_t j = i; j < count; j++) {
        buffer[j] = 0xFFFF;
      }
      return false;
    }
    buffer[i] = value;
  }
  return true;
}
#endif

bool SMBusBatteryComponent::read_block_(uint8_t start_reg, uint8_t count, uint16_t *buffer) {
#ifdef USE_ESP8266
  return this->read_block_esp8266_(start_reg, count, buffer);
#else
  // ESP32 implementation using ESPHome's I2CDevice methods
  for (uint8_t i = 0; i < count; i++) {
    uint8_t reg = start_reg + i;
    if (!this->write(&reg, 1, false)) {
      ESP_LOGW(TAG, "Failed to write register 0x%02X", reg);
      for (uint8_t j = i; j < count; j++) {
        buffer[j] = 0xFFFF;
      }
      return false;
    }
    
    uint8_t data[2];
    if (!this->read(data, 2)) {
      ESP_LOGW(TAG, "Failed to read from register 0x%02X", reg);
      for (uint8_t j = i; j < count; j++) {
        buffer[j] = 0xFFFF;
      }
      return false;
    }
    
    buffer[i] = (uint16_t) data[0] | ((uint16_t) data[1] << 8);
  }
  return true;
#endif
}

}  // namespace smbus_battery
}  // namespace esphome
