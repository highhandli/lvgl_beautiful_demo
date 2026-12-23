# lvgl_beautiful_demo

[English](README.md)

一组精致、完全可交互的 **LVGL 9** 演示应用合集，面向真实单片机硬件。
每个演示都附带完整 ESP-IDF 工程，以及同一套 UI 与事件逻辑的 Windows 模拟器——
没有硬件也能体验。

所有控件都是真实的：滑条、开关、下拉框、按钮均有实际行为；设备控件以动画呈现
运行/停止/故障状态；跨页面控件状态通过小型写入穿透注册表保留
（可阅读各演示 `ui_event_helpers.c` 中的实现）。

## 演示列表

| 芯片 | 演示 | 开发板 | 简介 |
|---|---|---|---|
| ESP32-P4 | [energy-charging](esp32p4/energy-charging/) | 微雪 ESP32-P4-WIFI6-Touch-LCD-7B（1024×600 MIPI-DSI） | 储充一体充电站：三个充电枪口、储能电池柜、能源调度、订单管理 |
| ESP32-S3 | [waterpump](esp32s3/waterpump/) | ESP32-S3 4.3 寸 RGB 屏开发板（800×480） | 水泵站监控 HMI：取水泵、电动阀、通风机、汛情告警 |
| ESP32-S3 | [climate-panel](esp32s3/climate-panel/) | ESP32-S3 方形屏开发板（480×480） | 全屋温控面板：多区温控、新风、日程 |
| ESP32-S3 | [infusion-pump](esp32s3/infusion-pump/) | ESP32-S3 竖屏开发板（320×480） | 输液泵监护：实时流速、阻塞告警、安全联锁 |
| ESP32-C3 | [smart-meter](esp32c3/smart-meter/) | ESP32-C3 小屏开发板（240×320） | 智能能耗表：用电监控、负荷调控、告警 |

> 除 energy-charging 外，其余演示目前提供 UI 工程 + 模拟器 + 截图，
> ESP-IDF 固件移植按开发板陆续补充。

每个演示目录自包含：固件源码、生成来源的 UI 工程模型、截图、编译烧录说明。

## 预编译固件与模拟器

见 **[Releases](../../releases)** 页面，按演示提供：

- `*_merged.bin`——单文件合并固件，无需安装 ESP-IDF 即可烧录
- `*_sim_win64.zip`——Windows x64 模拟器，未签名（SmartScreen：
  **更多信息 → 仍要运行**）

## 目录结构

```
esp32p4/
  energy-charging/     ESP-IDF 工程 + UI 工程模型 + 文档
    firmware/          可编译的 ESP-IDF 工程
    ui-project/        页面模型（*.lvpage）、events.lua、ui_texts.json
    simulator/         模拟器说明
    docs/images/       截图与实机照片
```

## 许可证

MIT —— 见 [LICENSE](LICENSE)。随附设备插画仅限各演示用到的种类，
以相同条款发布。
