## ADDED Requirements

### Requirement: 全屏预览显示
系统 SHALL 将摄像头采集的 RGB565 帧数据实时显示到 ILI9341 LCD，分辨率 320×240 满屏。

#### Scenario: 正常预览
- **WHEN** 系统采集到一帧完整的摄像头画面
- **THEN** 系统通过 SPI 将帧缓冲中的 153600 字节 RGB565 数据写入 LCD 显存，实现画面刷新

#### Scenario: 预览启动
- **WHEN** 用户启用摄像头预览模式
- **THEN** LCD 显示实时摄像头画面，帧率 ≥ 10 FPS

### Requirement: 显示帧率
系统 SHALL 保证摄像头画面刷新帧率不低于 10 FPS。

#### Scenario: 帧率测量
- **WHEN** 摄像头预览模式运行中
- **THEN** 每秒钟刷新的完整帧数 ≥ 10

### Requirement: 预览停止
系统 SHALL 支持停止摄像头预览并释放相关资源。

#### Scenario: 停止预览
- **WHEN** 用户请求停止摄像头预览
- **THEN** 系统停止帧采集，关闭摄像头电源，LCD 恢复到非预览状态

### Requirement: LCD 窗口设置
系统 SHALL 使用 `lcd_set_window(0, 0, 319, 239)` 设置写入窗口，确保画面铺满整个屏幕。

#### Scenario: 全屏写入
- **WHEN** 显示新帧
- **THEN** SPI 写入范围覆盖整个 320×240 像素区域，无黑边或偏移
