# Elevator Health Monitor (LVGL 9)

[中文](README_CN.md)

> This demo UI was generated with the **[LVGL AI Creator](https://marketplace.visualstudio.com/items?itemName=highhandli.lvgl-ui-editor)** VS Code extension - one-click AI-generated embedded UIs.

A complete, fully interactive multi-page LVGL 9 UI demo.

Target board: ESP32-S3 square-panel board (480x480).

**BSP adaptation:** the firmware in `firmware/` is pin-configured for the
reference board above. LCD / touch / backlight GPIO assignments differ between
board vendors and even batches. If your board is not the exact reference model,
adapt the pin map in `firmware/sdkconfig` (and the board-support files where
present) before flashing, otherwise the screen may stay black or touch may be
unresponsive/mirrored.

![page_alarmcenter](docs/images/page_alarmcenter.png)
![page_carpanel](docs/images/page_carpanel.png)
![page_main](docs/images/page_main.png)
![page_maintmode](docs/images/page_maintmode.png)

## Layout

```
ui-project/        editable source UI project
                   (page models *.lvpage, events.lua, ui_texts.json)
simulator/         Windows simulator notes (binaries in Releases)
```

## Interaction

All controls are live: buttons, switches and sliders have real behavior,
page navigation is complete, and widget state survives page navigation
through a write-through state registry replayed when pages rebuild.

## Provenance

UI generated with the LVGL AI Creator toolchain; event logic written in Lua
and transpiled to C.
