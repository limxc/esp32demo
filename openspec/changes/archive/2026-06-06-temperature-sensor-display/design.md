## Context

This change combines two existing example components from the reference board support package:
- ESP32-S3 internal temperature sensor (example `18_internal_Temperature`)
- ATK-MD0240 SPI TFT-LCD via ST7789 (example `12_spilcd`)

Both share the same BSP components (lcd, led, i2c, xl9555). The change creates a standalone application initializing all required peripherals and running a periodic read-and-display loop.

## Goals / Non-Goals

**Goals:**
- Initialize ESP32-S3 internal temperature sensor (`temperature_sensor_init`)
- Initialize SPI LCD (`lcd_init`, `xl9555_init`, `spi2_init`)
- Read temperature value as `int16_t` via `sensor_get_temperature()`
- Display temperature in `XX.XXC` format on LCD, updating every 250ms
- Toggle LED (IO1) to indicate system running

**Non-Goals:**
- No external temperature sensor (DS18B20, DHT11) support
- No data logging or storage
- No WiFi/Bluetooth connectivity
- No fan/heater control

## Decisions

1. **Internal sensor over external sensor**: The ESP32-S3 internal temperature sensor is sufficient for monitoring chip temperature. No external wiring needed.
2. **250ms update interval**: Matches the reference example, provides smooth real-time display without excessive CPU usage.
3. **Reuse existing BSP components**: All board-level drivers (lcd, led, i2c, xl9555, sensor) are already implemented in the reference examples under `components/BSP/`. No new drivers needed.
4. **Temperature format**: Use `sensor_get_temperature()` which returns temperature * 100 (e.g., 2550 = 25.50°C). Display as integer and decimal parts separately.

## Risks / Trade-offs

- Internal sensor accuracy is ±0.5°C typical; not suitable for precision measurements → Acceptable for chip temperature monitoring
- Self-heating from CPU load affects readings → Use moderate polling interval
- LCD SPI bus shared with other peripherals → Ensure SPI2 is initialized before lcd_init()
