## 1. 环境与依赖配置

- [x] 1.1 在 `main/idf_component.yml` 中添加 `esp32-camera` 组件依赖
- [x] 1.2 运行 `idf.py reconfigure` 下载 esp32-camera 组件

## 2. 摄像头驱动模块

- [x] 2.1 在 `components/BSP` 下创建 `Camera` 子模块，包含 `camera.c` 和 `camera.h`
- [x] 2.2 在 `components/BSP/CMakeLists.txt` 中添加 `Camera` 子目录注册
- [x] 2.3 实现 `camera_init()`：配置 I2C1、XL9555 控制摄像头上电复位、配置 OV2640 寄存器为 RGB565 320×240
- [x] 2.4 实现 `camera_start()`：启动 DVP 帧采集，通过 GDMA 写入 PSRAM 帧缓冲
- [x] 2.5 实现 `camera_stop()`：停止采集、关闭摄像头电源
- [x] 2.6 实现 `camera_get_frame()`：返回当前帧缓冲指针和大小

## 3. 显示刷新模块

- [x] 3.1 实现 `camera_display_task()`：FreeRTOS 任务，循环等待帧完成信号
- [x] 3.2 帧到达时调用 `lcd_set_window(0, 0, 319, 239)` + `lcd_write_data(frame, 153600)` 刷新全屏

## 4. 主程序集成

- [x] 4.1 修改 `main/main.c`：初始化摄像头，创建显示任务
- [x] 4.2 实现模式切换逻辑：温度显示模式 ↔ 摄像头预览模式（通过按键或自动切换）
- [ ] 4.3 验证帧率 ≥ 10 FPS，检查 LCD 显示无偏移或花屏

## 5. 验证与调试

- [x] 5.1 编译项目并修复编译错误（解决 sensor.h 命名冲突）
- [x] 5.2 启用 PSRAM（sdkconfig + idf.py reconfigure）以支持摄像头帧缓冲
- [ ] 5.3 烧录到开发板，验证摄像头画面正确显示
- [ ] 5.4 测试停止/启动预览功能正常工作
