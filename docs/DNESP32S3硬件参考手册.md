# DNESP32S3 硬件参考手册 V1.0

> 正点原子 DNESP32S3 开发板教程
> 广州市星翼电子科技有限公司

---

## 修订历史

| 版本 | 日期 | 修改内容 |
|------|------|----------|
| V1.0 | 2024/2/28 | 第一次发布 |

## 联系信息

- 原子哥在线教学平台：[www.yuanzige.com](http://www.yuanzige.com)
- 开源电子网/论坛：[www.openedv.com](http://www.openedv.com)
- 正点原子官方网站：[www.alientek.com](http://www.alientek.com)
- 正点原子淘宝店铺：[https://openedv.taobao.com](https://openedv.taobao.com)
- B站视频：[https://space.bilibili.com/394620890](https://space.bilibili.com/394620890)
- 电话：020-38271790 | 传真：020-36773971

---

# 第一章 实验平台简介

## 1.1 DNESP32S3 开发板资源初探

### 1.1.1 DNESP32S3 硬件设计特点

1. **接口丰富**：提供十几种标准接口，方便外设实验和开发。
2. **设计灵活**：板上资源可灵活配置，引出数十个 IO 口方便扩展。
3. **资源充足**：主控模组 ATK-MWS3S（对应乐鑫 ESP32S3-WOOD-N16R8），自带 384K ROM、512K SRAM、16MB FLASH 和 8MB PSRAM。
4. **人性化设计**：接口有丝印标注，方便使用。
5. **国产化程度高**：国产化率达到 98%（数量）。

### 1.1.2 DNESP32S3 硬件基本参数

| 项目 | 说明 |
|------|------|
| 产品型号 | ATK-DNESP32S3 V1 |
| 模组 | ATK-MWS3S，WROOM |
| 引出 IO | 28 个 |
| 外形尺寸 | 120mm × 62mm |
| 工作电压 | 5V（USB） |
| 工作电流 | 42mA ~ 180mA（@5V） |
| 工作温度 | 0℃ ~ +70℃ |

### 1.1.3 DNESP32S3 硬件资源列表

| 资源 | 数量 | 说明 |
|------|------|------|
| 模组 | 1 个 | ATK-MWS3S; ROM:384KB; SRAM:512KB; FLASH:16MB; PSRAM:8MB |
| EEPROM | 1 个 | 2Kb（256B） |
| 电源指示灯 | 1 个 | 蓝色 |
| 状态指示灯 | 2 个 | 红色（LED） |
| 复位按键 | 1 个 | 用于 Module & LCD 的复位 |
| 功能按键 | 5 个 | KEY0、KEY1、KEY2、KEY3、BOOT |
| 电源开关 | 1 个 | 控制整个板子供电 |
| 蜂鸣器 | 1 个 | 有源蜂鸣器 |
| 红外接收头 | 1 个 | 配备红外遥控器 |
| 红外发送头 | 1 个 | 用于红外发送 |
| 光环境传感器 | 1 个 | 测量光照强度、接近距离、红外光强等 |
| 音频编解码芯片 | 1 个 | ES8388 |
| 录音咪头（MIC） | 1 个 | 用于录音 |
| 板载扬声器 | 1 个 | 播放音乐或视频声音 |
| 立体声音频输出接口 | 1 个 | 外接耳机、功放等 |
| SPI LCD 接口 | 1 个 | 接 NRF24L01 无线模块、SPI LCD 模块 |
| 温湿度传感器接口 | 1 个 | 支持 DS18B20、DHT11 等 |
| ATK 模块接口 | 1 个 | 支持蓝牙/GPS/MPU6050 等 |
| 摄像头接口 | 1 个 | 支持正点原子摄像头模块 |
| USB 转串口 | 1 个 | USB 转 TTL 串口通信、下载代码 |
| USB 从机接口（JTAG） | 1 个 | USB SLAVE 通信 |
| TF 卡接口 | 1 个 | 接 TF 卡 |
| 多功能接口 | 1 组 | ADC/RMT/RV1 等互联 |
| 5V 电源输入/输出口 | 1 组 | 5V 电源接入/对外供电 |
| 3.3V 电源输入/输出口 | 1 组 | 3.3V 电源接入/对外供电 |
| 三轴加速度计 | 1 个 | 测量 X,Y,Z 坐标 |
| IO 扩展 | 1 个 | 用于扩展 IO |
| 引出 IO | 28 个 | 用于扩展使用 |
| RGB LCD | 1 个 | RGB 接口 LCD（RGB565 格式） |

## 1.2 DNESP32S3 开发板资源说明

### 1.2.1 硬件资源说明

（按逆时针顺序）

1. **USB 转串口** — Type C USB 头（USB_UART），连接 CH340C 芯片，实现 USB 转 TTL 串口，也是开发板电源主要提供口。

2. **红外接收头** — 红外接收头（IR），可接收常见遥控器红外信号。

3. **SPI LCD 模块/WIRELESS 接口** — 可接 NRF24L01、RFID、SPI LCD 等模块。

4. **红外发送头** — 红外发送头（IR1），实现红外遥控功能。

5. **USB SLAVE** — Type C USB 头（JTAG/USB_SLAVE），用于 USB 从机通信和 JTAG 下载调试。

6. **摄像头模块接口** — OLED/摄像头模块接口（P2）。

7. **光环境传感器** — AP3216C 三合一传感器（环境光、接近、红外）。

8. **有源蜂鸣器** — BEEP 信号连接 XL9555（IIC IO 扩展芯片）的 P0_3 引脚。

9. **加速度传感器** — QMA6100P 三轴加速度传感器。

10. **DS18B20/DHT11 接口** — 数字温湿度传感器接口。

11. **LED** — 板载红色 LED，连接在 **IO1** 上（灌电流接法：低电平亮，高电平灭）。

12. **复位按钮** — 复位 ATK-MWS3S 模组和 LCD。

13. **5 个按键** — KEY0~KEY3 通过 IO 扩展 IC 读取，BOOT 按键接 IO0，均为低电平有效。

14. **电源指示灯** — 蓝色 LED（PWR），指示电源状态。

15. **多功能接口** — 4 个排针接口（P3），支持 ADC 采集、RMT 等。

16. **MIC（咪头）** — 板载录音输入口。

17. **耳机输出接口** — 3.5mm 音频输出接口。

18. **3.3V 电源输入/输出** — 一组 2×3 排针（VOUT1）。

19. **5V 电源输入/输出** — 一组 2×3 排针（VOUT2）。

20. **电源开关** — 控制整个开发板供电。

21. **ATK-MWS3S 模组** — 核心模组（U1）。

22. **扬声器** — 8Ω 1W 小喇叭。

23. **引出 IO 口** — 四组主 IO 引出口：P1（2×12）、P3（1×4）、P4（2×3）、P5（2×3），共 28 个可用 IO。

24. **RGB LCD 接口** — 连接正点原子 RGB LCD 屏（RGB565 格式）。

25. **24C02 EEPROM** — 2Kb（256 字节），IIC 地址 A0~A2 均接地。

26. **TF 卡接口** — SDIO 方式驱动。

27. **USB 串口/串口 0** — 通过跳线帽连接。

28. **ATK 模块接口** — 支持 GPS、蓝牙、LORA、MPU6050 等模块。

29. **CH340C 芯片** — USB 转串口芯片。

### 1.2.2 DNESP32S3 IO 引脚分配

| 引脚 | GPIO | 连接资源 | 完全独立 | 连接关系 |
|------|------|----------|----------|----------|
| 4 | IO4 | LCD_DE / OV_D0 | N | RGBLCD 的 DE 信号; 摄像头的 D0 信号 |
| 5 | IO5 | LCD_CLK / OV_D1 | N | RGBLCD 的 CLK 信号; 摄像头的 D1 信号 |
| 6 | IO6 | LCD_B7 / OV_D2 | N | RGBLCD 的 B7 信号; 摄像头的 D2 信号 |
| 7 | IO7 | LCD_B6 / OV_D3 | N | RGBLCD 的 B6 信号; 摄像头的 D3 信号 |
| 8 | IO15 | LCD_B5 / OV_D4 | N | RGBLCD 的 B5 信号; 摄像头的 D4 信号 |
| 9 | IO16 | LCD_B4 / OV_D5 | N | RGBLCD 的 B4 信号; 摄像头的 D5 信号 |
| 10 | IO17 | LCD_B3 / OV_D6 | N | RGBLCD 的 B3 信号; 摄像头的 D6 信号 |
| 11 | IO18 | LCD_G7 / OV_D7 | N | RGBLCD 的 G7 信号; 摄像头的 D7 信号 |
| 12 | IO8 | LCD_G6 / REMOTE_OUT / ADC_IN | N | RGBLCD 的 G6 信号; 红外发送信号; ADC 输入 |
| 13 | IO19 | USB_D- | N | USB D- 信号 |
| 14 | IO20 | USB_D+ | N | USB D+ 信号 |
| 15 | IO3 | LCD_G5 / I2S_MCLK | N | RGBLCD 的 G5 信号; 音频的 MCLK 信号 |
| 16 | IO46 | LCD_G4 / I2S_SCK | N | RGBLCD 的 G4 信号; 音频的 SCK 信号 |
| 17 | IO9 | LCD_G3 / I2S_LRCK | N | RGBLCD 的 G3 信号; 音频的 LRCK 信号 |
| 18 | IO10 | LCD_G2 / I2S_SDIN | N | RGBLCD 的 G2 信号; 音频的 SDIN 信号 |
| 19 | IO11 | SPI_MOSI | N | SPI2 口的 MOSI 信号 |
| 20 | IO12 | SPI_SCK | N | SPI2 口的 SCK 信号 |
| 21 | IO13 | SPI_MISO | N | SPI2 口的 MISO 信号 |
| 22 | IO14 | LCD_R7 / I2S_SDOUT | N | RGBLCD 的 R7 信号; 音频的 SDOUT 信号 |
| 23 | IO21 | LCD_R6 / LCD_CS | N | RGBLCD 的 R6 信号; SPI LCD 的 CS 信号 |
| 24 | IO47 | LCD_R5 / OV_VSYNC | N | RGBLCD 的 R5 信号; 摄像头的 VSYNC 信号 |
| 25 | IO48 | LCD_R4 / OV_HREF | N | RGBLCD 的 R4 信号; 摄像头的 HREF 信号 |
| 26 | IO45 | LCD_R3 / OV_PCLK | N | RGBLCD 的 R3 信号; 摄像头的 PCLK 信号 |
| 27 | IO0 | IIC_INT / 1WIRE_DQ / BOOT | N | XL9555 的 INT 信号; BOOT 按键; DHT11/DS18B20 信号 |
| 28 | IO35 | — | Y | **勿用**（Flash/PSRAM 占用） |
| 29 | IO36 | — | Y | **勿用**（Flash/PSRAM 占用） |
| 30 | IO37 | — | Y | **勿用**（Flash/PSRAM 占用） |
| 31 | IO38 | CT_SCL / OV_SCL | N | 触摸 IC 的 SCL 信号; 摄像头的 SCL 信号 |
| 32 | IO39 | CT_SDA / OV_SDA | N | 触摸 IC 的 SDA 信号; 摄像头的 SDA 信号 |
| 33 | IO40 | CT_INT / LCD_DC | N | 触摸 IC 的 INT 信号; SPI LCD 的 DC 信号 |
| 34 | IO41 | IIC_SDA | N | IIC0 的 SDA 信号 |
| 35 | IO42 | IIC_SCL | N | IIC0 的 SCL 信号 |
| 36 | RXD0 | U0RXD | N | 串口 RX 信号 |
| 37 | TXD0 | U0TXD | N | 串口 TX 信号 |
| 38 | IO2 | TF_CS / REMOTE_IN | N | TF 卡 CS 信号; 红外接收信号 |
| **39** | **IO1** | **LED** | **N** | **板载红色 LED 信号** |

> **注意**：
> - IO35、IO36、IO37 被 Flash/PSRAM 占用，不可使用。
> - IO1 为板载 LED 控制引脚，灌电流接法（低电平亮）。
> - IO0 为 BOOT 按键引脚，同时也是 DHT11/DS18B20 数据线和 XL9555 中断信号。
> - IO8 连接红外发送传感器，不适合用作输入检测。

# 第二章 实验平台硬件资源详解

## 2.1 开发板原理图详解

### 2.1.1 模组

主控模组 **ATK-MWS3S**：
- ROM: 384KB
- SRAM: 512KB
- FLASH: 16MB
- PSRAM: 8MB
- 主频: 240MHz
- 内核: Xtensa 双核

| ATK-MWS3S 内部资源 | 规格 |
|---------------------|------|
| 内核 | Xtensa 双核 |
| 主频 | 240MHz |
| ROM | 384KB |
| SRAM | 512KB |
| FLASH | 16MB |
| PSRAM | 8MB |
| 封装 | WROOM |
| IO 数量 | 36 |
| 工作电压 | 3.0 ~ 3.6V |
| USB OTG | 1 |
| TIMG | 2 组 |
| 12 位 ADC | 2 (20 通道) |
| SPI | 4 |
| I2S | 2 |
| IIC | 2 |
| LED PWM | 1 |
| RMT | 1 |
| UART | 3 |
| SD/MMC | 2 |
| RTC | 1 |
| TWAI | 1 |

### 2.1.2 引出 IO 口

四组主 IO 引出口：P1（2×12）、P3（1×4）、P4（2×3）、P5（2×3），可用普通 IO 共 28 个。

### 2.1.3 USB 串口/串口 1 选择接口

通过跳线帽连接 P4 的 1-3 和 2-4 脚实现 USB 串口与模组串口通信。

### 2.1.4 LCD 模块 & WIRELESS 接口

支持 NRF24L01/RFID 无线模块和 SPI LCD 模块（1.3 寸、2.4 寸）。

### 2.1.5 复位电路

低电平复位，可复位 ATK-MWS3S 模组和 SPI LCD。

### 2.1.6 EEPROM

24C02，2Kb（256 字节），IIC 地址 A0~A2 接地（地址 0）。兼容 24C02~24C512 全系列。

### 2.1.7 温湿度传感器接口

支持 DS18B20/DS1820/DHT11 等单总线数字传感器，数据线 1WIRE_DQ 连接 IO0。

### 2.1.8 光环境传感器

AP3216C，集成光照强度、近距离、红外三合一传感器。IIC 接口（SCL: IO42, SDA: IO41）。

### 2.1.9 红外接收头

LF0038，输出信号 REMOTE_IN 连接 IO2。

### 2.1.10 红外发送头

SI2302，输出信号 REMOTE_OUT 连接 IO8。

### 2.1.11 LED

- **电源指示灯（PWR）**：蓝色，指示电源状态
- **状态指示灯（LED）**：红色，连接 **IO1**，**灌电流接法（低电平亮，高电平灭）**

### 2.1.12 按键

- KEY0~KEY3：通过 IO 扩展 IC（XL9555）读取，低电平有效
- BOOT 按键：连接 IO0，低电平有效

### 2.1.13 摄像头模块接口

支持正点原子摄像头模块。

### 2.1.14 有源蜂鸣器

BEEP 信号连接 XL9555 扩展 IC 的 P0_3 引脚，通过 IIC 控制。

### 2.1.15 TF 卡接口

SPI 方式驱动，理论最大速度 24MB/S。**注意：TF 卡接口和 SPI LCD 接口共用 SPI 接口。**

### 2.1.16 ATK 模块接口

支持蓝牙串口模块、GPS 模块、MPU6050 模块等。

### 2.1.17 多功能端口

P3（4PIN）：
- 1-2 连接：ADC 输入（电位器 RV1）
- 2-3 连接：红外发送

### 2.1.18 电源

- RT9013-33GB（LDO）：5V → 3.3V
- K1：总电源开关
- F1：1000mA 自恢复保险丝

### 2.1.19 电源输入输出接口

- VOUT1：3.3V 电源输入/输出
- VOUT2：5V 电源输入/输出
- 含 TVS 管保护

### 2.1.20 USB 通信接口

USB_Slave/JTAG（Type C），支持 USB CDC、MSC、HID 等，可用作 JTAG 下载调试。

### 2.1.21 USB 串口

CH340C 芯片（无需外部晶振），Type C USB 座，开发板主要供电口。

### 2.1.22 音频编解码器

**ES8388**：
- 24 位高性能 DAC & ADC
- 最高 192K@24bit
- I2S 接口连接：MCLK(IO3), SCK(IO46), LRCK(IO9), SDIN(IO10), SDOUT(IO14)
- 功放：MD8002A（最大 3W）
- 喇叭：8Ω / 1W

### 2.1.23 RGB LCD 接口

RGB565 数据格式，支持触摸屏，仅支持正点原子 4.3 寸 RGB 屏。

## 2.2 开发板使用注意事项

1. **USB 供电限制**：1 个 USB 最多 500mA，大负载时建议同时插 2 个 USB 口。
2. **IO 口使用**：使用前检查原理图，确认该 IO 是否连接了外设，避免干扰。例如 IO8 接红外发送传感器，不适合做输入检测。
3. **跳线帽**：使用功能前确认跳线帽设置是否正确。
