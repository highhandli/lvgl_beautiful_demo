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
| ESP32-P4 | [energy-charging](esp32p4_1024X600/energy-charging/) | 微雪 ESP32-P4-WIFI6-Touch-LCD-7B（1024×600 MIPI-DSI） | 储充一体充电站：三个充电枪口、储能电池柜、能源调度、订单管理 |
| ESP32-P4 | [pressline-hmi](esp32p4_1024X600/pressline-hmi/) | 微雪 ESP32-P4-WIFI6-Touch-LCD-7B（1024×600 MIPI-DSI） | 冲压产线 HMI：OEE、产线控制、工艺参数、告警 |
| ESP32-P4 | [icu-terminal](esp32p4_1024X600/icu-terminal/) | 微雪 ESP32-P4-WIFI6-Touch-LCD-7B（1024×600 MIPI-DSI） | ICU 床旁终端：呼吸机、输液、生命体征、告警 |
| ESP32-P4 | [greenhouse-p4](esp32p4_1024X600/greenhouse-p4/) | 微雪 ESP32-P4-WIFI6-Touch-LCD-7B（1024×600 MIPI-DSI） | 连栋温室环控台：执行机构、曲线、告警 |
| ESP32-P4 | [cockpit-vehicle](esp32p4_1024X600/cockpit-vehicle/) | 微雪 ESP32-P4-WIFI6-Touch-LCD-7B（1024×600 MIPI-DSI） | 智能座舱车控台：驾驶总览、空调、媒体、设置 |
| ESP32-S3 | [waterpump](esp32s3_800X480/waterpump/) | ESP32-S3 4.3 寸 RGB 屏开发板（800×480） | 水泵站监控 HMI：取水泵、电动阀、通风机、汛情告警 |
| ESP32-S3 | [climate-panel](esp32s3_480X480/climate-panel/) | ESP32-S3 方形屏开发板（480×480） | 全屋温控面板：多区温控、新风、日程 |
| ESP32-S3 | [infusion-pump](esp32s3_320X480/infusion-pump/) | ESP32-S3 竖屏开发板（320×480） | 输液泵监护：实时流速、阻塞告警、安全联锁 |
| ESP32 | [smart-meter](esp32E_240X320/smart-meter/) | ESP32-32E 2.8 寸模块（240×320） | 智能能耗表：用电监控、负荷调控、告警 |
| ESP32-S3 | [ess-station](esp32s3_800X480/ess-station/) | ESP32-S3 4.3 寸 RGB 屏开发板（800x480） | 储能充电站运营台：枪口矩阵、功率调度、订单结算 |
| ESP32-S3 | [home-dashboard](esp32s3_800X480/home-dashboard/) | ESP32-S3 4.3 寸 RGB 屏开发板（800x480） | 全屋智能控制台：房间控制、情景编排、安防告警 |
| ESP32-S3 | [hotel-rooms](esp32s3_800X480/hotel-rooms/) | ESP32-S3 4.3 寸 RGB 屏开发板（800x480） | 酒店客房控制：房态总览、温控、服务呼叫 |
| ESP32-S3 | [ward-monitor](esp32s3_800X480/ward-monitor/) | ESP32-S3 4.3 寸 RGB 屏开发板（800x480） | ICU 病区协同工作台：患者监护、医嘱任务、告警中心 |
| ESP32-S3 | [elevator-monitor](esp32s3_480X480/elevator-monitor/) | ESP32-S3 方形屏开发板（480x480） | 电梯健康监测：轿厢操控、维保模式、困人告警 |
| ESP32-S3 | [greenhouse-ctrl](esp32s3_480X480/greenhouse-ctrl/) | ESP32-S3 方形屏开发板（480x480） | 温室大棚控制：卷帘/通风/滴灌执行机构、昼夜曲线 |
| ESP32-S3 | [logistics-terminal](esp32s3_480X480/logistics-terminal/) | ESP32-S3 方形屏开发板（480x480） | 仓储分拣终端：AGV/输送线/机械臂设备控制 |
| ESP32-S3 | [robot-vacuum](esp32s3_480X480/robot-vacuum/) | ESP32-S3 方形屏开发板（480x480） | 扫地机器人面板：清扫控制、地图、耗材管理 |
| ESP32-S3 | [appliance-panel](esp32s3_320X480/appliance-panel/) | ESP32-S3 竖屏开发板（320x480） | 智能家电面板：咖啡机/洗衣机/空气设备控制 |
| ESP32-S3 | [ebike-dash](esp32s3_320X480/ebike-dash/) | ESP32-S3 竖屏开发板（320x480） | 电动车骑行仪表：速度、续航、车辆状态 |
| ESP32-S3 | [ess-compact](esp32s3_320X480/ess-compact/) | ESP32-S3 竖屏开发板（320x480） | 储能运营竖屏版：电芯健康、功率调度、对账 |
| ESP32-S3 | [hotel-panel](esp32s3_320X480/hotel-panel/) | ESP32-S3 竖屏开发板（320x480） | 酒店客房竖屏面板：温控、场景、客房服务 |
| ESP32 | [energy-compact](esp32E_240X320/energy-compact/) | ESP32-32E 2.8 寸模块（240×320） | 紧凑能耗看板：配额管理、节能策略 |
| ESP32 | [irrigation-mini](esp32E_240X320/irrigation-mini/) | ESP32-32E 2.8 寸模块（240×320） | 智慧灌溉面板：阀区控制、灌溉计划、用水统计 |
| ESP32 | [park-mini](esp32E_240X320/park-mini/) | ESP32-32E 2.8 寸模块（240×320） | 园区能耗中枢：负荷趋势、节能调度 |
| ESP32 | [power-mini](esp32E_240X320/power-mini/) | ESP32-32E 2.8 寸模块（240×320） | 能耗监控小面板：分项能耗、节电策略 |

> 除 energy-charging 外，其余演示目前提供 UI 工程 + 模拟器 + 截图，
> ESP-IDF 固件移植按开发板陆续补充。

每个演示目录自包含：固件源码、生成来源的 UI 工程模型、截图、编译烧录说明。

## 预编译固件与模拟器

见 **[Releases](../../releases)** 页面，按演示提供：

- `*_merged.bin`——单文件合并固件，无需安装 ESP-IDF 即可烧录
- `*_sim_win64.zip`——Windows x64 模拟器，未签名（SmartScreen：
  **更多信息 → 仍要运行**）

> **BSP 适配提醒：** 预编译固件按各 demo README 里标注的参考开发板引脚配置。
> 不同厂家的板子 LCD / 触摸 / 背光 GPIO 分配不同——板子型号不一致时，
> 请改 `firmware/sdkconfig` 里的引脚映射后自行编译，不要直接刷预编译镜像
> （典型症状：黑屏、触摸无响应或方向镜像）。

## 目录结构

```
esp32p4_1024X600/
  energy-charging/     ESP-IDF 工程 + UI 工程模型 + 文档
    firmware/          可编译的 ESP-IDF 工程
    ui-project/        页面模型（*.lvpage）、events.lua、ui_texts.json
    simulator/         模拟器说明
    docs/images/       截图与实机照片
```

## 许可证

MIT —— 见 [LICENSE](LICENSE)。随附设备插画仅限各演示用到的种类，
以相同条款发布。
