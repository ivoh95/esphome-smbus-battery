# SMBus Battery Component

ESPHome component for reading Smart Battery System (SBS) v1.1 compliant battery packs via SMBus/I2C. Supports 21+ sensors including voltage, current, temperature, state of charge, cycle count, and human-readable mode/status indicators.

## Features

- ✅ **21 Standard Sensors**: Complete SBS register support (0x03-0x1C)
- ✅ **Human-Readable Status**: Mode and status decoded to text
- ✅ **Platform Support**: ESP8266 (Arduino) and ESP32 (ESP-IDF)


## Supported Platforms

- **ESP8266**: Arduino framework with Wire library
- **ESP32**: Arduino framework or ESP-IDF native I2C driver

## Quick Start

```yaml

external_components:
  - source:
      type: git
      url: https://github.com/ivoh95/esphome-smbus-battery
    components: [smbus_battery]

smbus_battery:
  address: 0x0B
  update_interval: 2s
  voltage:
    name: "Battery Voltage"
  current:
    name: "Battery Current"
  temperature:
    name: "Battery Temperature"
  state_of_charge:
    name: "Battery State of Charge"
  remaining_capacity:
    name: "Battery Remaining Capacity"
  full_charge_capacity:
    name: "Battery Full Charge Capacity"
  cycle_count:
    name: "Battery Cycle Count"
  mode:
    name: "Battery Mode"
  status:
    name: "Battery Status"
  average_current:
    name: "Battery Average Current"
  max_error:
    name: "Battery Max Error"
  absolute_soc:
    name: "Battery Absolute SOC"
  run_time_to_empty:
    name: "Battery Run Time to Empty"
  average_time_to_empty:
    name: "Battery Average Time to Empty"
  average_time_to_full:
    name: "Battery Average Time to Full"
  charging_current:
    name: "Battery Charging Current"
  charging_voltage:
    name: "Battery Charging Voltage"
  design_capacity:
    name: "Battery Design Capacity"
  design_voltage:
    name: "Battery Design Voltage"
  manufacture_date:
    name: "Battery Manufacture Date"
  serial_number:
    name: "Battery Serial Number"
```

## Configuration Variables

### Component Options
- **address** (*Optional*, int): I2C address. Default: `0x0B`
- **update_interval** (*Optional*, Time): Polling interval. Default: `2s`.
- **i2c_id** (*Optional*, ID): I2C bus ID if using multiple buses



**Performance Notes:**
- Each I2C read takes ~9-10ms on ESP8266
- Component only reads configured sensors (conditional reading)
- Static values (design capacity, serial, etc.) are cached after first read
- With all 21 sensors: ~190ms first read, ~150ms subsequent reads
- With 5-7 common sensors: ~50-80ms per update

### Wiring
- Use 4.7kΩ or 10kΩ pull-up resistors on SDA and SCL to 3.3V
- Keep I2C wires short (<30cm) for reliability

### Tested Batteries
- ✅ Lenovo laptop batteries (3S, TI/BQ fuel gauge)

### Battery Mode Register (0x03)
Bit flags decoded to human-readable text:
- `INTERNAL_CHARGE_CTRL` - Has internal charge controller
- `PRIMARY_BATTERY` - Primary battery support
- `CONDITION_FLAG` - Conditioning cycle requested
- `CHARGE_CONTROLLER` - Charge controller enabled
- `ALARM_MODE` - Alarm broadcasts enabled
- `CHARGER_MODE` - Charging broadcasts enabled
- `CAPACITY_MODE` - Capacity units (mAh or 10mWh)

### Battery Status Register (0x16)
Bit flags decoded to human-readable text:
- `OVER_CHARGED_ALARM` - Overcharge condition
- `TERMINATE_CHARGE_ALARM` - Terminate charge alarm
- `OVER_TEMP_ALARM` - Over temperature alarm
- `TERMINATE_DISCHARGE_ALARM` - Terminate discharge alarm
- `REMAINING_CAPACITY_ALARM` - Low capacity alarm
- `REMAINING_TIME_ALARM` - Low runtime alarm
- `INITIALIZED` - Battery fully initialized
- `DISCHARGING` - Currently discharging
- `FULLY_CHARGED` - Fully charged state
- `FULLY_DISCHARGED` - Fully discharged state

## Troubleshooting

### "Failed to write/read register" errors
- Check pull-up resistors (4.7kΩ or 10kΩ)
- Verify wiring: SDA, SCL, GND
- Some batteries need external power on VCC pin
- Try lower I2C frequency: `frequency: 10khz`

### Constant 0xFFFF or invalid values
- Battery may be in deep sleep/protection mode
- Try connecting battery load or charger to wake it
- Some registers may not be supported by all batteries

### "Component took a long time" warnings
- Normal with many sensors (~150-200ms with all 21 sensors)
- Increase `update_interval` to 5-10s
- Disable unused sensors

### Cell voltages not working
- Many branded batteries (Lenovo, Dell, HP) lock cell voltages behind authentication

## References
- [Smart Battery Data Specification v1.1](hhttps://sbs-forum.org/specs/sbdat110.pdf)
## License
This component is provided as-is for ESPHome projects.
