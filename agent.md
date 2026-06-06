# DNESP32S3 开发板参考手册

> **版本**: V1.7  
> **适用**: 正点原子 DNESP32S3 开发板（ESP32-S3-WROOM-1-N16R8）  
> **框架**: ESP-IDF v5.1.2  

---

## 1. 硬件规格速查

### 1.1 核心芯片

| 参数 | 规格 |
|------|------|
| 芯片型号 | ESP32-S3-WROOM-1-N16R8 |
| 主频 | 最高 240MHz（默认 80/160/240MHz 可配置） |

### 1.2 开发板外设

| 外设 | 型号/规格 | 连接接口 | 用途 |
|------|-----------|----------|------|
| USB 转串口 | CH340C | UART0（GPIO43/44） | 程序下载、调试打印 |
| RGB LCD | 2.4寸/480×320 | RGB 接口 | 图形显示 |
| 摄像头 | OV5640 | DVP 8位 | 图像采集 |
| 音频编解码 | ES8388 | I2S | 音频播放/录音 |
| 扬声器 | 板载 1W | ES8388 输出 | 音频播放 |
| 麦克风 | 板载 MEMS | ES8388 输入 | 音频采集 |
| SD 卡槽 | Micro SD | SPI 接口 | 外部存储 |
| TF 卡 | 板载 | SPI 接口 | 文件存储 |
| 扩展 IO | XL9555 | I2C | 16路 IO 扩展 |
| EEPROM | AT24C02 | I2C | 参数存储 |
| 环境传感器 | AP3216C | I2C | 光照/接近检测 |
| 加速度传感器 | QMA6100P | I2C | 三轴加速度检测 |
| 温度传感器 | DS18B20 | 单总线（GPIO） | 温度采集 |
| 温湿度传感器 | DHT11 | 单总线（GPIO） | 温湿度采集 |
| LED | 1个可编程 + 1个电源 | GPIO | 状态指示 |
| 按键 | KEY0-KEY3 + BOOT + RESET | GPIO | 用户输入 |
| 红外接收 | 38KHz 一体化 | RMT（GPIO） | 遥控接收 |
| 红外发射 | 红外 LED | RMT（GPIO） | 遥控发射 |

### 1.3 关键引脚分配

| 功能 | GPIO 引脚 | 说明 |
|------|-----------|------|
| UART0（下载/调试） | GPIO43（TXD0）、GPIO44（RXD0） | 连接 CH340C |
| USB D+/D- | GPIO19（D-）、GPIO20（D+） | USB-JTAG 调试 |
| I2C（默认） | GPIO8（SCL）、GPIO9（SDA） | 可软件配置任意 GPIO |
| SPI2（默认） | GPIO10（CS）、GPIO11（MOSI）、GPIO12（CLK）、GPIO13（MISO） | 可软件配置 |
| RGB LCD | GPIO0-7, GPIO15-18, GPIO21, GPIO38-42 | 专用 RGB 接口 |
| 摄像头 DVP | GPIO6, GPIO11-13, GPIO15-18, GPIO38-42 | 专用摄像头接口 |
| I2S 音频 | GPIO4（BCLK）、GPIO5（WS）、GPIO6（DOUT）、GPIO7（DIN） | 连接 ES8388 |
| BOOT 按键 | GPIO0 | 按住进入下载模式 |
| RESET 按键 | EN 引脚 | 系统复位 |

### 1.4 启动模式（Strapping）

| GPIO0 | GPIO46 | 模式 |
|-------|--------|------|
| 高电平 | 任意 | SPI BOOT（正常启动） |
| 低电平 | 高电平 | Download Boot（下载模式） |

> **操作**: 按住 BOOT 键（拉低 GPIO0），按 RESET 键，松开 BOOT 键进入下载模式。

---

## 2. 开发环境配置

### 2.1 串口配置

| 参数 | 值 |
|------|-----|
| 波特率 | 115200（默认）/ 460800（下载） |
| 数据位 | 8 |
| 停止位 | 1 |
| 校验位 | 无 |
| 流控 | 无 |
| 下载串口 | COMx（CH340C 虚拟串口） |
| 调试串口 | 同下载串口（UART0） |

### 2.2 USB-JTAG 配置

| 参数 | 值 |
|------|-----|
| 接口 | USB（内置 JTAG，无需外接调试器） |
| OpenOCD 配置 | `board/esp32s3-builtin.cfg` |
| 调试端口 | 3333（GDB） |
| 连接方式 | USB 线直接连接开发板 USB 口 |

---

## 3. 实验例程总览

### 3.1 例程命名规则

所有例程工程文件夹采用统一命名格式, 位于'docs/examples/'目录：
- **基础实验**: `XX_<功能名>` 或 `XX-YY_<功能名>`（如 `01_led`, `08-1_sw_pwm`）
- **FreeRTOS 实验**: `XX_<描述>`（如 `01_Trends_task_creation_and_delete`）
- **WiFi 实验**: `XX_WiFi_<功能>`（如 `01_WiFi_SCAN`）
- **AI 实验**: `XX_<功能>_project`（如 `01_Face_detection_project`）

### 3.2 基础入门实验（37个）

| 编号 | 代码示例名称 | 实验名称 | 功能简介 | 涉及外设/接口 |
|:----:|:-----------|:---------|:---------|:-------------|
| 00 | `00_basic` | 基础工程模板 | 最小可运行工程，包含 main 组件和 CMakeLists.txt | 无 |
| 01 | `01_led` | LED 实验 | GPIO 输出控制，LED 亮灭/闪烁 | GPIO |
| 02 | `02_key` | KEY 实验 | GPIO 输入检测，独立按键扫描 | GPIO |
| 03 | `03_exit` | EXIT 实验 | GPIO 外部中断，按键触发中断回调 | GPIO/中断 |
| 04 | `04_uart` | UART 实验 | 串口初始化、数据收发、printf 重定向 | UART |
| 05 | `05_esp_timer` | ESP Timer 实验 | ESP-IDF 软件定时器，单次/周期定时 | 软件定时器 |
| 06 | `06_gp_timer` | GP Timer 实验 | 通用硬件定时器，向上/向下计数，闹钟中断 | 硬件定时器 |
| 07 | `07_wdt` | Watchdog 实验 | 看门狗配置与喂狗，防止死机复位 | WDT |
| 08-1 | `08-1_sw_pwm` | SW PWM 实验 | 软件定时器模拟 PWM，LED 调光 | GPIO/软件定时器 |
| 08-2 | `08-2_hw_pwm` | HW PWM 实验 | LEDC 硬件 PWM，多通道高精度输出 | LEDC |
| 09 | `09_iic_exio` | IIC EXIO 实验 | I2C 驱动 XL9555，16 路 IO 扩展 | I2C/XL9555 |
| 10 | `10_iic_eeprom` | IIC EEPROM 实验 | I2C 驱动 AT24C02，读写 EEPROM 数据 | I2C/AT24C02 |
| 11 | `11_oled` | OLED 实验 | I2C 驱动 OLED 显示屏，显示字符/图形 | I2C/OLED |
| 12 | `12_spilcd` | SPI LCD 实验 | SPI 驱动 LCD 屏，画点/线/矩形/显示图片 | SPI/LCD |
| 13 | `13_rtc` | RTC 实验 | RTC 时钟读写，日期时间设置与获取 | RTC |
| 14 | `14_adc` | ADC 实验 | 模数转换，读取电压值，多通道扫描 | ADC |
| 15 | `15_ap3216c` | AP3216C 实验 | I2C 驱动 AP3216C，读取环境光/接近距离 | I2C/AP3216C |
| 16 | `16_infrared_reception` | 红外接收实验 | RMT 接收红外信号，NEC 协议解码 | RMT |
| 17 | `17_infrared_transmission` | 红外发射实验 | RMT 发射红外信号，NEC 协议编码发送 | RMT |
| 18 | `18_internal_temperature` | 内部温度传感器实验 | 读取芯片内部温度传感器，温度监测 | 内部温度传感器 |
| 19 | `19_ds18b20` | DS18B20 实验 | 单总线驱动 DS18B20，高精度温度采集 | 单总线/DS18B20 |
| 20 | `20_dht11` | DHT11 实验 | 单总线驱动 DHT11，温湿度采集 | 单总线/DHT11 |
| 21 | `21_rng` | RNG 实验 | 硬件随机数发生器，生成真随机数 | RNG |
| 22 | `22_qma6100p` | QMA6100P 实验 | I2C 驱动 QMA6100P，三轴加速度读取 | I2C/QMA6100P |
| 23 | `23_rgb` | RGB 显示屏实验 | RGB 接口驱动 2.4 寸 LCD，高分辨率显示 | RGB LCD |
| 24 | `24_touch` | RGB 触摸实验 | RGB 屏 + 电容触摸屏，触摸坐标检测 | RGB LCD/触摸 |
| 25-1 | `25_1_camera` | 摄像头实验 | DVP 驱动 OV5640，实时图像采集与显示 | 摄像头/LCD |
| 25-2 | `25_2_camera_photograph` | 照相机实验 | 摄像头拍照，保存 JPEG 到 SD 卡/Flash | 摄像头/文件系统 |
| 26 | `26_sd` | SD 卡实验 | SPI 驱动 SD 卡，FATFS 文件读写 | SPI/SD 卡/FATFS |
| 27 | `27_spiffs` | SPIFFS 实验 | Flash 文件系统，创建/读写/删除文件 | SPIFFS |
| 28 | `28_chinese_display` | 汉字显示实验 | 汉字字库（GBK/UTF-8），中文字符渲染显示 | LCD/字库 |
| 29 | `29_pictures` | 图片显示实验 | BMP/JPEG/PNG/GIF 解码，图片显示 | LCD/图片解码 |
| 30 | `30_music` | 音乐播放器实验 | WAV 音频文件解码，I2S + ES8388 播放 | I2S/ES8388/WAV |
| 31 | `31_recording` | 录音机实验 | 麦克风音频采集，I2S + ES8388 录音保存 | I2S/ES8388 |
| 32 | `32_videoplayer` | 视频播放器实验 | AVI 视频解码，libjpeg 解码，音视频同步播放 | LCD/AVI/libjpeg |
| 33 | `33_usb_uart` | USB 虚拟串口实验 | USB Device CDC，模拟串口与 PC 通信 | USB CDC |
| 34 | `34_usb_flash_u` | Flash 模拟 U 盘实验 | USB MSC，将 Flash 虚拟为 U 盘 | USB MSC |
| 35 | `35_usb_sd_u` | SD 卡模拟 U 盘实验 | USB MSC，将 SD 卡虚拟为 U 盘 | USB MSC/SD 卡 |
| 36 | `36_bootloader` | Bootloader 实验 | 自定义二级引导程序，启动流程控制 | Bootloader |

### 3.3 FreeRTOS 实验（18个）

| 编号 | 代码示例名称 | 实验名称 | 功能简介 | 核心概念 |
|:----:|:-----------|:---------|:---------|:---------|
| 01 | `01_Trends_task_creation_and_delete` | 动态任务创建与删除 | 使用 `xTaskCreate` 动态创建/删除任务，演示任务生命周期 | 动态内存/任务管理 |
| 02 | `02_Static_task_creation_and_deletion` | 静态任务创建与删除 | 使用 `xTaskCreateStatic` 静态分配创建任务 | 静态内存/任务管理 |
| 03 | `03_Task_suspension_and_recovery` | 任务挂起与恢复 | `vTaskSuspend`/`vTaskResume` 控制任务状态 | 任务状态控制 |
| 04 | `04_Insertion_and_deletion_list_item` | 列表项插入与删除 | FreeRTOS 列表(List)数据结构操作演示 | 内核数据结构 |
| 05 | `05_Time_slice_scheduling` | 时间片调度 | 同优先级任务时间片轮转，演示调度机制 | 时间片调度 |
| 06 | `06_Queue_operation` | 队列操作 | `xQueueCreate`/`xQueueSend`/`xQueueReceive` 基本队列通信 | 队列 |
| 07 | `07_Queue_Set` | 队列集 | 多个队列组合为 Queue Set，统一监听 | 队列集 |
| 08 | `08_Queue_Set_Simulation_Event_Flags` | 队列集模拟事件标志 | 使用 Queue Set 实现事件标志组功能 | 队列集/事件同步 |
| 09 | `09_Binary_semaphore_operation` | 二值信号量操作 | `xSemaphoreCreateBinary`，任务同步 | 二值信号量 |
| 10 | `10_Counting_type_semaphore_operation` | 计数型信号量操作 | `xSemaphoreCreateCounting`，资源计数 | 计数信号量 |
| 11 | `11_Priority_inversion` | 优先级翻转 | 演示优先级翻转现象及互斥锁解决方案 | 优先级翻转/Mutex |
| 12 | `12_Mutex_semaphore` | 互斥信号量 | `xSemaphoreCreateMutex`，互斥资源保护 | 互斥锁 |
| 13 | `13_Software_Timers` | 软件定时器 | `xTimerCreate`，单次/周期软件定时器 | 软件定时器 |
| 14 | `14_Event_flag` | 事件标志组 | `xEventGroupCreate`，多事件同步 | 事件标志组 |
| 15 | `15_Task_notification_simulation_binary_semaphore` | 任务通知模拟二值信号量 | `xTaskNotify` 替代二值信号量，更高效 | 任务通知 |
| 16 | `16_Task_notification_analog_count_semaphore` | 任务通知模拟计数信号量 | `xTaskNotify` 替代计数信号量 | 任务通知 |
| 17 | `17_Task_notification_simulation_message_email` | 任务通知模拟消息邮箱 | `xTaskNotify` 传递数据值，模拟消息邮箱 | 任务通知/数据传递 |
| 18 | `18_Task_notification_simulation_event_flag_group` | 任务通知模拟事件标志组 | `xTaskNotify` 模拟事件标志组功能 | 任务通知/事件同步 |

### 3.4 WiFi 网络实验（9个）

| 编号 | 代码示例名称 | 实验名称 | 功能简介 | 核心协议/功能 |
|:----:|:-----------|:---------|:---------|:-------------|
| 01 | `01_WiFi_SCAN` | WiFi 扫描实验 | 扫描周围 AP，输出 SSID/RSSI/信道/加密方式 | WiFi 扫描 |
| 02 | `02_WiFi_STA` | WiFi STA 实验 | Station 模式连接路由器，获取 IP 上网 | WiFi STA/DHCP |
| 03 | `03_WiFi_AP` | WiFi AP 实验 | Access Point 模式创建热点，分配 IP 给客户端 | WiFi AP/DHCP 服务器 |
| 04 | `04_WiFi_SmartConfig` | WiFi 一键配网 | SmartConfig/ESPTouch 配网，手机 APP 发送密码 | SmartConfig |
| 05 | `05_WiFi_UDP` | WiFi UDP 实验 | UDP Socket 编程，无连接数据收发 | UDP/Socket |
| 06 | `06_WiFi_TCPClient` | WiFi TCP Client 实验 | TCP 客户端连接服务器，可靠数据传输 | TCP Client/Socket |
| 07 | `07_WiFi_TCPServer` | WiFi TCP Server 实验 | TCP 服务器监听端口，多客户端连接管理 | TCP Server/Socket |
| 08 | `08_WiFi_MQTT_ALIYUN` | MQTT 连接阿里云 | 基于 MQTT 协议连接阿里云 IoT 平台，设备上云 | MQTT/阿里云 IoT |
| 09 | `09_WiFi_CAMERA` | 网络摄像头实验 | WiFi 传输摄像头图像，HTTP/WebSocket 实时视频流 | WiFi/摄像头/HTTP |

### 3.5 AI 人工智能实验（6个）

| 编号 | 代码示例名称 | 实验名称 | 功能简介 | 核心模型/库 |
|:----:|:-----------|:---------|:---------|:------------|
| 01 | `01_Face_detection_project` | 人脸检测实验 | 使用 ESP-WHO 库，检测画面中是否存在人脸 | ESP-WHO/人脸检测 |
| 02 | `02_Face_recognition_project` | 人脸识别实验 | 人脸检测 + 特征提取 + 身份匹配识别 | ESP-WHO/人脸识别 |
| 03 | `03_catface_detection_project` | 猫脸检测实验 | 检测画面中猫脸位置（类似人脸检测模型） | ESP-WHO/猫脸检测 |
| 04 | `04_qr_detection_project` | 二维码识别实验 | 摄像头采集图像，识别二维码内容 | 二维码解码 |
| 05 | `05_color_detection_project` | 颜色识别实验 | 识别并框选画面中指定颜色区域 | 颜色识别算法 |
| 06 | `06_motion_detection_project` | 运动侦测实验 | 帧间差分检测运动物体，实现移动侦测 | 运动检测算法 |

### 3.6 综合例程

| 编号 | 代码示例名称 | 实验名称 | 功能简介 | 核心库 |
|:----:|:-----------|:---------|:---------|:-------|
| 64 | `64_lvgl` | LVGL 综合例程 | 基于 LVGL 图形库的完整 GUI 应用，包含多种控件演示 | LVGL |

---

## 4. 工程结构与开发规范

### 4.1 标准工程目录结构

```
<工程代码示例名称>/              # 如: 01_led/
├── CMakeLists.txt              # 顶层 CMake 配置
├── sdkconfig                   # 项目配置（menuconfig 生成）
├── README.md                   # 工程说明
├── main/                       # 主应用程序组件（必须）
│   ├── CMakeLists.txt          # main 组件 CMake 配置
│   └── main.c                  # 主程序入口（含 app_main()）
├── components/                 # 自定义组件目录（可选）
│   └── BSP/                    # 正点原子板级支持包
│       ├── CMakeLists.txt      # 统一注册所有驱动组件
│       ├── LED/                # LED 驱动
│       │   ├── led.c
│       │   └── led.h
│       ├── KEY/                # 按键驱动
│       ├── IIC/                # I2C 驱动
│       ├── LCD/                # LCD 驱动
│       └── ...                 # 其他驱动模块
└── build/                      # 编译输出目录（自动生成）
```

### 4.2 正点原子工程特点

- **BSP 统一管理**: 所有驱动集中在 `components/BSP/` 目录，一个 `CMakeLists.txt` 统一注册
- **代码规范**: 
  - 函数/变量：小写字母 + 下划线（如 `led_init()`）
  - 全局变量：`g_` 前缀（如 `g_led_state`）
  - 全局指针：`p_` 前缀（如 `p_led_handle`）
  - 注释：Doxygen 风格 `/** */`
  - 缩进：4 个空格（非 Tab）

### 4.3 关键配置文件

| 文件 | 路径 | 用途 |
|------|------|------|
| `CMakeLists.txt` | 工程根目录 | 定义项目名、导入 ESP-IDF 构建系统 |
| `main/CMakeLists.txt` | main 目录 | 注册主组件源文件和头文件路径 |
| `components/BSP/CMakeLists.txt` | BSP 目录 | 批量注册所有驱动组件 |
| `sdkconfig` | 工程根目录 | 保存 menuconfig 配置选项 |
| `.vscode/settings.json` | .vscode 目录 | VS Code 工作区设置 |
| `.vscode/launch.json` | .vscode 目录 | 调试配置（GDB + OpenOCD） |

---

## 5. 常见问题与解决（Agent 自检参考）

| 问题现象 | 可能原因 | 解决方案 |
|:---------|:---------|:---------|
| 编译失败，找不到头文件 | 组件未正确注册 | 检查 `CMakeLists.txt` 中 `REQUIRES` 或 `INCLUDE_DIRS` |
| 下载失败，无法连接芯片 | 未进入下载模式 | 按住 BOOT 键，按 RESET，松开 BOOT |
| 串口无输出 | 波特率不匹配 | 确认波特率 115200，检查接线 |
| 程序崩溃重启 | 看门狗未喂狗/栈溢出 | 检查 WDT 配置，增大任务栈大小 |
| 摄像头初始化失败 | 排线松动/IO 冲突 | 检查 FPC 排线，确认 RGB 和摄像头 IO 未同时使用 |
| 音频有噪音 | 电源干扰/地线不稳 | 检查电源滤波，确保 ES8388 供电稳定 |
| WiFi 连接失败 | 密码错误/信号弱 | 确认 SSID/密码，检查天线连接 |
| 触摸无响应 | 触摸屏未校准/驱动不匹配 | 执行触摸屏校准，确认 GT911/FT5x16 驱动 |

---

## 6. 参考资料

| 文档 | 路径/链接 | 说明 |
|------|----------|------|
| ESP-IDF 编程指南 | https://docs.espressif.com/projects/esp-idf/zh_CN/v5.1.2/esp32s3/index.html | 官方开发文档 |

