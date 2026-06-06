## Why

当前项目为温度监控仪，配备了 320×240 SPI LCD 显示屏，但缺少摄像头画面采集与实时显示功能。增加摄像头预览功能可以扩展设备用途（如图像采集、监控终端或视觉识别前端），充分发挥 ESP32-S3 的硬件能力。

## What Changes

- 新增摄像头驱动模块 `Camera`，支持 OV2640 摄像头传感器通过 DVP 接口采集画面
- 在 LCD 上实现摄像头画面的实时预览显示，分辨率 320×240（满屏）
- 主循环中增加摄像头帧采集与 LCD 刷新逻辑，可选择是否替换或融合现有温度显示界面
- 如果使用 XL9555 控制摄像头电源，需在 XL9555 驱动中新增对应 IO 控制

## Capabilities

### New Capabilities

- `camera-capture`: OV2640 摄像头初始化配置、帧采集与 DMA 传输，输出 RGB565 格式数据
- `camera-display`: 将摄像头采集的 RGB565 帧数据写入 LCD 显存，实现 320×240 实时预览

### Modified Capabilities

- *(无现有 spec 需要修改)*

## Impact

- **新增依赖**: esp32-camera 库（ESP Registry 组件或托管组件），需在 `main/CMakeLists.txt` 或 `idf_component.yml` 中引入
- **BSP 组件**: 可能需要在 `components/BSP` 下新增 `Camera` 子模块
- **引脚分配**: 需为 OV2640 DVP 接口分配 GPIO（与 LCD SPI、I2C、LED 等现有外设无冲突）
- **XL9555**: 如果摄像头供电需控制，需在 xl9555 驱动中预留 IO
- **main.c**: 主程序逻辑需要扩展，支持摄像头初始化、帧采集与显示刷新
