## ADDED Requirements

### Requirement: 摄像头初始化
系统 SHALL 通过 I2C 总线（I2C1, SDA=GPIO5, SCL=GPIO4）配置 OV2640 传感器。

#### Scenario: 正常初始化
- **WHEN** 系统调用摄像头初始化函数
- **THEN** OV2640 通过 I2C 正确配置为 RGB565 格式，输出分辨率 320×240

#### Scenario: 初始化失败
- **WHEN** OV2640 初始化时 I2C 通信失败
- **THEN** 系统返回错误码，不进行帧采集

### Requirement: 摄像头电源控制
系统 SHALL 通过 XL9555 GPIO 扩展器控制 OV2640 的电源（OV_PWDN_IO）和复位（OV_RESET_IO）。

#### Scenario: 上电时序
- **WHEN** 摄像头初始化开始
- **THEN** 系统依次执行：OV_RESET=0 → OV_PWDN=0 → 延时 ≥ 20ms → OV_RESET=1 → 延时 ≥ 5ms

#### Scenario: 掉电
- **WHEN** 摄像头停止使用
- **THEN** 系统设置 OV_PWDN=1 以关闭摄像头电源

### Requirement: 帧采集
系统 SHALL 通过 DVP 接口采集 OV2640 输出的 RGB565 帧数据，使用 GDMA 自动传输到 PSRAM 帧缓冲。

#### Scenario: 单帧采集
- **WHEN** VSYNC 中断触发表示新帧开始
- **THEN** GDMA 自动将 DVP 数据写入 PSRAM 帧缓冲，帧完成时触发回调通知

#### Scenario: 帧缓冲读取
- **WHEN** 帧采集完成
- **THEN** 帧缓冲中包含 320×240×2 = 153600 字节的 RGB565 像素数据，可直接用于 LCD 显示
