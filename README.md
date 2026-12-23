# lvgl_beautiful_demo

[中文说明](README_CN.md)

A collection of polished, fully interactive **LVGL 9** demo applications for real
microcontroller hardware. Every demo ships as a complete ESP-IDF project plus a
Windows simulator build of the exact same UI and event logic — no hardware needed
to try them.

All controls are live: sliders, switches, drop-downs and buttons have real behavior,
animated device widgets reflect run/stop/fault states, and widget state survives page
navigation through a small write-through state registry you can read in each demo's
`ui_event_helpers.c`.

## Demos

| Chip | Demo | Board | Description |
|---|---|---|---|
| ESP32-P4 | [energy-charging](esp32p4/energy-charging/) | Waveshare ESP32-P4-WIFI6-Touch-LCD-7B (1024×600 MIPI-DSI) | Energy-storage charging station: three charge guns, battery bank, power dispatch, orders |
| ESP32-S3 | [waterpump](esp32s3/waterpump/) | ESP32-S3 4.3" RGB board (800×480) | Water pump station HMI: intake pumps, electric valves, ventilation, flood alarms |
| ESP32-S3 | [climate-panel](esp32s3/climate-panel/) | ESP32-S3 square-panel board (480×480) | Whole-home climate control: multi-zone thermostat, ventilation, scheduling |
| ESP32-S3 | [infusion-pump](esp32s3/infusion-pump/) | ESP32-S3 portrait board (320×480) | Infusion pump monitor: real-time rates, occlusion alarms, safety interlocks |
| ESP32-C3 | [smart-meter](esp32c3/smart-meter/) | ESP32-C3 small-screen board (240×320) | Smart energy meter: consumption monitoring, load control, alerts |

> Demos other than energy-charging currently ship UI project + simulator +
> screenshots; ESP-IDF firmware ports are being added board by board.

Each demo folder is self-contained: firmware sources, the UI project model it was
generated from, screenshots, build & flash instructions, and release notes.

## Prebuilt binaries & simulators

See the **[Releases](../../releases)** page for per-demo artifacts:

- `*_merged.bin` — single-image firmware, flashable without installing ESP-IDF
- `*_sim_win64.zip` — Windows x64 simulator, unsigned (SmartScreen:
  **More info → Run anyway**)

## Layout

```
esp32p4/
  energy-charging/     ESP-IDF project + UI project model + docs
    firmware/          buildable ESP-IDF project
    ui-project/        page models (*.lvpage), events.lua, ui_texts.json
    simulator/         simulator notes
    docs/images/       screenshots & device captures
```

## License

MIT — see [LICENSE](LICENSE). Device artwork included here is limited to the kinds
each demo uses and is released under the same terms.
