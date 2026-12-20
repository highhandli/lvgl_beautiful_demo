# ESP32-P4 储充一体充电站演示（LVGL 9）

[English](README.md)

一套完整可交互的 LVGL 9 多页面 UI 演示，面向充电桩/储能电站控制器场景，
运行在 **微雪 ESP32-P4-WIFI6-Touch-LCD-7B** 开发板（1024×600 MIPI-DSI 电容触控）上。

演示内容是一座小型商用充电站：三个充电枪口、一台储能电池柜、能源调度与订单列表。
所有控件都是真实的——滑条、开关、下拉框、按钮均有实际行为；设备控件以动画呈现
运行/停止/故障状态；页面切换后状态不丢失（写入已销毁页面控件的值会进入注册表，
在页面重建时回放）。

| 运营总览 | 能源调度 | 充电终端 |
|---|---|---|
| ![总览](docs/images/page_main.png) | ![调度](docs/images/page_dispatch.png) | ![终端](docs/images/page_terminals.png) |

实机效果：

![实机拍摄](docs/images/device_capture.png)

## 仓库结构

```
firmware/          ESP-IDF 工程 —— 完整 UI，可直接编译烧录
  main/ui/         生成的 UI 页面（LVGL 9，纯 C）
  main/custom/     事件逻辑（events.c，由 events.lua 转译而来）
  main/fonts/      按本演示实际用字裁剪编译的子集字体
  components/devcomp/   动画设备控件（充电桩、储能电池）
  spiffs_assets/   文本资源，烧录到 storage 分区
ui-project/        本固件生成来源的 UI 工程
                   （页面模型 *.lvpage、events.lua、ui_texts.json）
simulator/         Windows 模拟器说明（见 Releases）
```

## 硬件

- **开发板**：微雪 ESP32-P4-WIFI6-Touch-LCD-7B
- **屏幕**：7 寸 1024×600 MIPI-DSI（EK79007），GT911 电容触摸
- BSP 由 IDF 组件管理器自动拉取
  （`waveshare/esp32_p4_wifi6_touch_lcd_7b == 3.0.1`）。

## 编译与烧录

要求：**ESP-IDF v5.5.x**（开发环境为 v5.5.4），Windows / Linux / macOS 均可。

```bash
cd firmware
idf.py build
idf.py -p COMx flash monitor        # Linux 上为 /dev/ttyUSBx
```

编译产物有两部分，都需要烧录：

1. 应用本体（bootloader + 分区表 + app）——`idf.py flash` 自动处理；
2. **SPIFFS 资源镜像**（`spiffs_assets/ui_texts.txt` → `storage` 分区）——
   通过 `main/CMakeLists.txt` 中的 `spiffs_create_partition_assets` 钩子
   随 `idf.py flash` 自动构建烧录。

演示完全自包含——不需要联网、账号或任何云服务。

## 预编译固件与 Windows 模拟器

见 **[Releases](../../releases)** 页面：

- `esp32p4_energy_demo_merged.bin`——单文件合并固件（bootloader + 分区表 +
  应用 + 资源），不想安装 ESP-IDF 时可直接烧录：
  `esptool.py -p COMx -b 460800 write_flash 0x0 esp32p4_energy_demo_merged.bin`；
- `lvgl_demo_sim_win64.zip`——同一套 UI 与事件逻辑的 Windows x64 模拟器，
  无需硬件即可体验。可执行文件未签名：Windows SmartScreen 会弹出蓝色
  "Windows 已保护你的电脑"提示——点击 **更多信息 → 仍要运行** 即可。

## 交互说明

- **运营总览（主页）**——能量流仪表、快捷策略开关、设备矩阵。
  点击设备卡片在运行/停止间切换；长按停止。
- **能源调度**——功率池滑条与分路调度条。试试拖动功率池滑条，
  返回总览再进来：滑条位置、条形填充与千瓦文本全部恢复
  （写入穿透控件状态注册表——见下）。
- **充电终端**——每个枪口一张控制卡，动画状态。
- **订单管理**——充电订单列表。

### 跨页面控件状态

LVGL 中页面切换即销毁。一个页面对*另一个*（已销毁）页面控件的写入
通常会凭空丢失。本演示实现了一个小型写入穿透注册表
（`ui_event_helpers.c` 中的 `ui_wreg_*`）：每次脚本写入先落静态存储，
控件重建时回放；用户交互（拖滑条、拨开关）则通过 `VALUE_CHANGED` 钩子
回捕进注册表。整套机制约百行 C，可直接阅读。

## 关于 `ui-project/` 目录

本 UI 以 JSON 页面模型（`pages/*.lvpage` + `events.lua` + `ui_texts.json`）
设计并生成纯 C 代码。附带该目录是为了展示生成管线的输入侧——页面结构、
事件绑定与 lua 脚本接口（`ui.device_state`、`ui.device_toggle`、
`ui.set_text`、`ui.navigate` 等），可与 `firmware/main/custom/events.c`
中逐行的转译输出对照阅读。

## 许可证

MIT —— 见 [LICENSE](../../LICENSE)。随附的设备插画仅限本演示用到的种类，
以相同条款发布。
