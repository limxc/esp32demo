## ADDED Requirements

### Requirement: System initializes all required peripherals
The system SHALL initialize NVS flash, LED, I2C, SPI2, XL9555 IO expander, SPI LCD, and internal temperature sensor at startup before entering the main loop.

#### Scenario: Successful peripheral initialization
- **WHEN** the system boots
- **THEN** all peripherals (LED, I2C, SPI, LCD, temperature sensor) are initialized without error

### Requirement: Temperature reading and display
The system SHALL read the ESP32-S3 internal temperature sensor every 250ms and display the value on the LCD in `XX.XXC` format with sign indicator.

#### Scenario: Positive temperature displayed
- **WHEN** `sensor_get_temperature()` returns a positive value (e.g., 2550)
- **THEN** the LCD shows `25.50C` with a blank sign position

#### Scenario: Negative temperature displayed
- **WHEN** `sensor_get_temperature()` returns a negative value (e.g., -500)
- **THEN** the LCD shows `-05.00C`

### Requirement: LED indicates running status
The system SHALL toggle the LED (IO1) every 250ms to indicate the program is running.

#### Scenario: LED toggling
- **WHEN** the main loop executes one iteration
- **THEN** the LED state is toggled
