# Temperature Monitor

ESP32-S3 based temperature monitoring and camera display project.

## Directory Structure

```
/
├── CMakeLists.txt              # Build entry (ESP-IDF project root)
├── CMakePresets.json           # CMake preset (build output -> src/build/)
├── main/
│   └── CMakeLists.txt          # Forwarding to src/main/ (ESP-IDF requirement)
├── .gitignore
├── agent.md
├── skills-lock.json
├── readme.md
└── src/
    ├── main/                   # Application source
    │   ├── main.c
    │   └── CMakeLists.txt
    ├── components/             # All components
    │   ├── BSP/                # Board support package
    │   │   ├── Camera/         # Camera driver wrapper
    │   │   ├── IIC/            # I2C bus driver
    │   │   ├── LCD/            # LCD display driver
    │   │   ├── LED/            # LED control
    │   │   ├── SENSOR/         # Temperature sensor driver
    │   │   ├── SPI/            # SPI bus driver
    │   │   ├── XL9555/         # GPIO expander driver
    │   │   └── CMakeLists.txt
    │   └── esp32-camera/       # Third-party camera driver
    ├── build/                   # Build output (git-ignored)
    ├── sdkconfig                # ESP-IDF configuration
    ├── sdkconfig.defaults       # Default config overrides
    ├── partitions-16MiB.csv     # Partition table
    └── dependencies.lock        # ESP-IDF dependency lock
```

## Build

```bash
idf.py -B src/build build
```
