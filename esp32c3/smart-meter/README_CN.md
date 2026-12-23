# 智能能耗表（LVGL 9）

[English](README.md)

> 本演示 UI 由 **[LVGL AI Creator](https://marketplace.visualstudio.com/items?itemName=highhandli.lvgl-ui-editor)** 插件生成——VS Code 里一键 AI 生成嵌入式界面。

一个完整可交互的 LVGL 9 多页面 UI 演示。工厂能耗看板三页竖屏：总览环形电表与今日用电、分项占比与目标负荷调节、告警与节能策略；浅灰底白卡片蓝绿橙语义色。

目标开发板：ESP32-C3 小屏开发板（240x320）。

![page_alarm](docs/images/page_alarm.png)
![page_detail](docs/images/page_detail.png)
![page_main](docs/images/page_main.png)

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
