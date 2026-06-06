## Why

The project needs to read ESP32-S3 internal temperature sensor data and display real-time temperature values on the ATK-MD0240 TFT-LCD screen. This combines two existing example components (internal temperature sensor and SPI LCD) into a single application for environmental monitoring use cases.

## What Changes

- Create a new application that reads ESP32-S3 internal temperature sensor
- Display temperature values (integer + decimal) on the ST7789 SPI LCD screen
- LED indicator to show system running status
- Refresh temperature reading every 250ms

## Capabilities

### New Capabilities
- `temperature-monitor`: Real-time temperature reading from ESP32-S3 internal sensor, displayed on LCD with degree Celsius format

### Modified Capabilities
<!-- No existing specs to modify -->

## Impact

- New application code under a new project directory or main application
- Reuses existing BSP components (lcd, led, i2c, xl9555, sensor) from example code
- No external dependencies beyond existing ESP-IDF framework and board support packages
