# 输液泵监护（LVGL 9）

[English](README.md)

> 本演示 UI 由 **[LVGL AI Creator](https://marketplace.visualstudio.com/items?itemName=highhandli.lvgl-ui-editor)** 插件生成——VS Code 里一键 AI 生成嵌入式界面。

一个完整可交互的 LVGL 9 多页面 UI 演示。输液泵单机监护屏：总览实时参数与告警、运行页四命令阶段指示、参数页安全上下限与保护开关，三页深色高对比配色。

目标开发板：ESP32-S3 竖屏开发板（320x480）。

![page_main](docs/images/page_main.png)
![page_param](docs/images/page_param.png)
![page_run](docs/images/page_run.png)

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
