# ESP32-P4 Energy & Charging Station Demo (LVGL 9)

[中文说明](README_CN.md)

A complete, interactive multi-page LVGL 9 user interface for EV charging / energy-storage
station controllers, running on the **Waveshare ESP32-P4-WIFI6-Touch-LCD-7B**
(1024×600 MIPI-DSI capacitive touch).

The demo models a small commercial charging site: three charging guns, one battery energy
storage bank, power dispatching, and an order list. Every control is live — sliders, switches,
drop-downs and buttons all have real behavior, animated device widgets reflect run/stop/fault
states, and state survives page navigation (writes to controls on a destroyed page are kept in
a registry and replayed when the page is rebuilt).

| Overview | Dispatch | Terminals |
|---|---|---|
| ![Overview](docs/images/page_main.png) | ![Dispatch](docs/images/page_dispatch.png) | ![Terminals](docs/images/page_terminals.png) |

Real device capture:

![On-device](docs/images/device_capture.png)

## Repository layout

```
firmware/          ESP-IDF project — the full UI, ready to build & flash
  main/ui/         generated UI pages (LVGL 9, plain C)
  main/custom/     event logic (events.c, transpiled from events.lua)
  main/fonts/      subset-compiled fonts covering exactly the glyphs this demo uses
  components/devcomp/   animated device widgets (charger, battery bank)
  spiffs_assets/   text resources, flashed to the storage partition
ui-project/        the source UI project this firmware was generated from
                   (page models *.lvpage, events.lua, ui_texts.json)
simulator/         notes on the Windows simulator build (see Releases)
```

## Hardware

- **Board**: Waveshare ESP32-P4-WIFI6-Touch-LCD-7B
- **Display**: 7" 1024×600 MIPI-DSI (EK79007), capacitive touch GT911
- The BSP is pulled in automatically via the IDF component manager
  (`waveshare/esp32_p4_wifi6_touch_lcd_7b == 3.0.1`).

## Build & flash

Requirements: **ESP-IDF v5.5.x** (developed on v5.5.4), Windows / Linux / macOS.

```bash
cd firmware
idf.py build
idf.py -p COMx flash monitor        # or /dev/ttyUSBx on Linux
```

The build produces two things that must both be flashed:

1. The application binary (bootloader + partition table + app) — `idf.py flash` handles these.
2. The **SPIFFS assets image** (`spiffs_assets/ui_texts.txt` → `storage` partition).
   It is built and flashed automatically by `idf.py flash` through the
   `spiffs_create_partition_assets` hook in `main/CMakeLists.txt`.

No network, account, or cloud service is required — the demo is fully self-contained.

## Prebuilt binaries & Windows simulator

See the **[Releases](../../releases)** page:

- `esp32p4_energy_demo_merged.bin` — single-image binary (bootloader + partition
  table + app + assets). Flash with:
  `esptool.py -p COMx -b 460800 write_flash 0x0 esp32p4_energy_demo_merged.bin`
- `lvgl_demo_sim_win64.zip` — a Windows x64 simulator build of the exact same UI and
  event logic, no hardware needed. The executable is unsigned: Windows SmartScreen will
  show a blue "Windows protected your PC" prompt — click **More info → Run anyway**.

## Interacting with the demo

- **Overview (home)** — energy flow gauges, quick-strategy switches, device matrix.
  Tap a device card to toggle it run/stop; a long-press stops it.
- **Dispatch** — power-pool slider and per-source dispatch bars. Try dragging the pool
  slider, navigating back to Overview and returning: the slider, bar fill and kW text
  are all restored (the write-through widget-state registry — see below).
- **Terminals** — per-gun control cards with animated state.
- **Orders** — charging order list.

### Cross-page widget state

Pages in LVGL are destroyed when you navigate away. Writes a page makes to a widget on
*another* (already destroyed) page would normally vanish. This demo ships a small
write-through registry (`ui_wreg_*` in `ui_event_helpers.c`): every scripted write lands
in static storage first and is replayed when the target widget is recreated; user
interactions (slider drags, switch toggles) are captured back into the registry via a
`VALUE_CHANGED` hook. You can read the whole mechanism in about a hundred lines of C.

## The `ui-project/` folder

The UI was designed as a JSON page model (`pages/*.lvpage` + `events.lua` + `ui_texts.json`)
and generated to plain C. The folder is included so you can study the input side of the
pipeline — page structure, event bindings, and the lua scripting surface
(`ui.device_state`, `ui.device_toggle`, `ui.set_text`, `ui.navigate`, …) whose transpiled
output you can compare line-by-line in `firmware/main/custom/events.c`.

## License

MIT — see [LICENSE](../../LICENSE). Device artwork included here is limited to the kinds this
demo uses and is released under the same terms.
