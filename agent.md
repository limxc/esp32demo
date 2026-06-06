# 项目概述

基于 ESP-IDF 的 ESP32-S3 (ATK-MWS3S) 固件项目, 使用正点原子 DNESP32S3开发版。

- 示例代码：`docs/examples/`
- 硬件参考：`docs/DNESP32S3硬件参考手册.md`

- 开发板：正点原子 DNESP32S3
- 摄像头：ATK-OV5640AF-V1.1. 代码示例'docs/examples/25_2_camera_photograph'
- LCD：ATK-MD0240, ALIENTEK 2.4 寸 TFTLCD(320x240), ST7789, SPI. 代码示例'docs/examples/12_spilcd'
- 温度传感器: 代码示例'docs/examples/18_internal_Temperature'

## 硬件规格

| 项目 | 说明 |
|------|------|
| 工具链 | ESP-IDF v5.1.2 (idf.py) |
| IDF_PATH | D:\ESP32\Espressif\frameworks\esp-idf-v5.1.2 |
| 串口 | COM3 (USB-UART via CH340C) |
| 烧录波特率 | 460800 |
| 目标芯片 | ESP32-S3 (ESP32S3R8N16) |