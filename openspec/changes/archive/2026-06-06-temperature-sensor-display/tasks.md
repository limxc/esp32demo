## 1. Scaffold Application

- [x] 1.1 Create main application directory with CMakeLists.txt referencing BSP components
- [x] 1.2 Copy required BSP components (lcd, led, i2c, xl9555, sensor) from example codebase

## 2. Implement Main Loop

- [x] 2.1 Add peripheral initialization sequence (nvs, led, i2c, spi2, xl9555, lcd, temperature sensor)
- [x] 2.2 Implement temperature read and LCD display loop with sign handling
- [x] 2.3 Add LED toggle and vTaskDelay(250) for periodic update

## 3. Verify Build

- [x] 3.1 Run `idf.py build` and confirm zero errors/warnings
- [x] 3.2 Flash to ESP32-S3 and verify temperature displays correctly on LCD
