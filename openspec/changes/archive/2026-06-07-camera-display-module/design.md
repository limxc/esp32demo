## Context

该项目运行在正点原子 ESP32-S3 开发板上，已有 BSP 组件包括 LCD(ILI9341, SPI)、I2C、SPI、LED、XL9555 GPIO 扩展器。XL9555 已定义 `OV_PWDN_IO`(P0.4) 和 `OV_RESET_IO`(P0.5) 引脚，表明硬件预留了 OV2640 摄像头接口。

LCD 分辨率为 320×240，使用 SPI 总线（SPI2_HOST，60MHz），支持通过 `lcd_set_window` + `lcd_write_data` 进行块写入。当前 `lcd_buf` 定义为 320×240×2 = 153600 字节的全局缓冲区。

I2C0（SDA=GPIO41, SCL=GPIO42）用于 XL9555；I2C1（SDA=GPIO5, SCL=GPIO4）空闲可用。

OV2640 需要通过 DVP（Digital Video Port）并行接口采集数据，通过 I2C 配置寄存器。

## Goals / Non-Goals

**Goals:**
- 实现 OV2640 摄像头初始化与 RGB565 帧采集（320×240）
- 将采集画面实时显示到 ILI9341 LCD（全屏 320×240）
- 帧率 ≥ 10 FPS
- 摄像头电源/复位通过 XL9555 控制（使用现有 `OV_PWDN_IO` / `OV_RESET_IO`）
- 使用 ESP32-S3 的 PSRAM 作为帧缓冲

**Non-Goals:**
- 图像处理（缩放、旋转、滤镜等）
- 视频录制或编码
- 双摄像头支持
- 与现有温度显示功能的深度融合（仅提供独立预览模式）

## Decisions

### 1. 使用 esp32-camera 组件
- **选择**: 使用 ESP Registry 的 `esp32-camera` 组件（IDF 组件注册表），而非手动编写寄存器级驱动
- **理由**: esp32-camera 是乐鑫官方维护的 OV2640/OV5640 驱动，封装了 DVP 接口配置、DMA 传输和帧缓存管理，成熟度高
- **替代方案**: 自行实现 DVP 驱动 + OV2640 寄存器配置 → 开发量大，稳定性难以保证

### 2. 摄像头数据格式 RGB565
- **选择**: OV2640 输出 RGB565 格式，分辨率 320×240
- **理由**: ILI9341 原生支持 RGB565（16位色），可直接通过 SPI 写入显存，无需像素格式转换
- **替代方案**: JPEG 输出 → 需解码，CPU 开销大；YUV → 需色彩空间转换

### 3. 帧缓冲方案: 单缓冲 + DMA
- **选择**: 使用 esp32-camera 框架，在 PSRAM 中分配单帧缓冲（约 150KB），新帧到达时通过 DMA 自动更新
- **理由**: esp32-camera 的 DVP 驱动使用 GDMA（General DMA）直接将像素数据写入 PSRAM 帧缓冲，CPU 仅在帧完成中断时获取通知
- **替代方案**: 双缓冲 → 减少撕裂但占用 300KB PSRAM，对 10FPS 场景无必要

### 4. 显示刷新: 全帧 SPI DMA 写入
- **选择**: 每采集一帧，通过 SPI 以 `lcd_set_window(0,0,319,239)` + `lcd_write_data(frame, 320*240*2)` 方式刷新全屏
- **理由**: SPI 时钟 60MHz 下，153600 字节约需 20ms（含开销），可达到约 15-20 FPS
- **替代方案**: 逐行刷新 → 帧率更低且实现复杂

### 5. 摄像头 I2C 控制总线
- **选择**: 使用 I2C1（GPIO4/GPIO5）作为 OV2640 的控制总线
- **理由**: I2C0 已被 XL9555 独占；分离总线可避免 camera 配置干扰 XL9555 操作
- **替代方案**: 复用 I2C0 → 两个 I2C 从设备地址不同，技术上可行，但存在时序干扰风险

### 6. DVP 引脚分配
ESP32-S3 DVP 引脚推荐分配（参考 esp32-camera 文档与 `sdkconfig` 配置）：

| 信号    | GPIO  | 备注                        |
| ------- | ----- | --------------------------- |
| DVP_VSYNC | GPIO6  | 帧同步信号                   |
| DVP_HREF  | GPIO7  | 行参考信号                   |
| DVP_PCLK  | GPIO8  | 像素时钟                     |
| DVP_XCLK  | GPIO9  | 主时钟（输入到摄像头）        |
| DVP_D0    | GPIO10 | 数据位 0                     |
| DVP_D1    | GPIO14 | 数据位 1                     |
| DVP_D2    | GPIO15 | 数据位 2                     |
| DVP_D3    | GPIO16 | 数据位 3                     |
| DVP_D4    | GPIO17 | 数据位 4                     |
| DVP_D5    | GPIO18 | 数据位 5                     |
| DVP_D6    | GPIO19 | 数据位 6                     |
| DVP_D7    | GPIO20 | 数据位 7                     |

这些引脚均未与现有外设（SPI、I2C、LCD、LED、XL9555 I2C）冲突。

## Risks / Trade-offs

- **[性能]** 全屏刷新 153600 字节通过 SPI 60MHz 传输，限制最高帧率约 15-20 FPS → 可接受（目标 10 FPS）
- **[内存]** PSRAM 帧缓冲 150KB + lcd_buf 150KB = 300KB → ESP32-S3 的 8MB PSRAM 充足
- **[撕裂]** 单缓冲可能导致画面撕裂 → 10FPS 下人眼不易察觉；可后期升级为双缓冲
- **[兼容性]** esp32-camera 组件需与 IDF v5.1.2 版本匹配 → 需要检查组件版本兼容性
- **[引脚冲突]** DVP_D0=GPIO10 靠近 SPI，但功能不冲突 → 验证 PCB 走线无串扰
