# 温室大棚控制终端（LVGL 9）

[English](README.md)

> 本演示 UI 由 **[LVGL AI Creator](https://marketplace.visualstudio.com/items?itemName=highhandli.lvgl-ui-editor)** 插件生成——VS Code 里一键 AI 生成嵌入式界面。

一个完整可交互的 LVGL 9 多页面 UI 演示。面向温室大棚的环控终端，共5页：棚区总览、执行机构控制、昼夜曲线、告警中心、参数设置，采用车载座舱深色高对比风格，所有设备命令通过可见按钮触发。

目标开发板：ESP32-S3 方形屏开发板（480x480）。

**BSP 适配提醒：** `firmware/` 里的固件按上述参考开发板的引脚配置编译。
不同厂家、不同批次的开发板，LCD / 触摸 / 背光的 GPIO 分配都不一样。
如果你的板子不是完全相同的型号，烧录前请先修改 `firmware/sdkconfig`
（以及存在的板级支持文件）里的引脚映射，否则可能出现黑屏、
触摸无响应或触摸方向镜像等问题。

![page_alarm](docs/images/page_alarm.png)
![page_control](docs/images/page_control.png)
![page_main](docs/images/page_main.png)
![page_settings](docs/images/page_settings.png)

## 目录结构

```
ui-project/        工程级可编辑源 UI 模型
                   （页面模型 *.lvpage、events.lua、ui_texts.json）
simulator/         Windows 模拟器说明（二进制见 Releases）
```

## 交互

所有控件都是活的：按钮/开关/滑块有真实行为，页面导航完整，
设备控件反映运行/停止/故障状态，页面切换后状态不丢失
（写穿式控件值注册表，进页面控件重建时回放）。

## 生成说明

本 demo 的 UI 由 LVGL AI Creator 工具链生成，事件逻辑为 Lua 编写并转译为 C。
