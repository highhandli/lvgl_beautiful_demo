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
| ESP32-P4 | [energy-charging](esp32p4_1024X600/energy-charging/) | Waveshare ESP32-P4-WIFI6-Touch-LCD-7B (1024×600 MIPI-DSI) | Energy-storage charging station: three charge guns, battery bank, power dispatch, orders |
| ESP32-P4 | [pressline-hmi](esp32p4_1024X600/pressline-hmi/) | Waveshare ESP32-P4-WIFI6-Touch-LCD-7B (1024×600 MIPI-DSI) | Stamping production line HMI: OEE, line control, process parameters, alarms |
| ESP32-P4 | [icu-terminal](esp32p4_1024X600/icu-terminal/) | Waveshare ESP32-P4-WIFI6-Touch-LCD-7B (1024×600 MIPI-DSI) | ICU bedside terminal: ventilator, infusion, vital signs, alarms |
| ESP32-P4 | [greenhouse-p4](esp32p4_1024X600/greenhouse-p4/) | Waveshare ESP32-P4-WIFI6-Touch-LCD-7B (1024×600 MIPI-DSI) | Multi-span greenhouse climate console: actuators, curves, alarms |
| ESP32-P4 | [cockpit-vehicle](esp32p4_1024X600/cockpit-vehicle/) | Waveshare ESP32-P4-WIFI6-Touch-LCD-7B (1024×600 MIPI-DSI) | Smart cockpit vehicle console: drive overview, climate, media, settings |
| ESP32-S3 | [waterpump](esp32s3_800X480/waterpump/) | ESP32-S3 4.3" RGB board (800×480) | Water pump station HMI: intake pumps, electric valves, ventilation, flood alarms |
| ESP32-S3 | [climate-panel](esp32s3_480X480/climate-panel/) | ESP32-S3 square-panel board (480×480) | Whole-home climate control: multi-zone thermostat, ventilation, scheduling |
| ESP32-S3 | [infusion-pump](esp32s3_320X480/infusion-pump/) | ESP32-S3 portrait board (320×480) | Infusion pump monitor: real-time rates, occlusion alarms, safety interlocks |
| ESP32 | [smart-meter](esp32E_240X320/smart-meter/) | ESP32-32E 2.8" module (240×320) | Smart energy meter: consumption monitoring, load control, alerts |
| ESP32-S3 | [ess-station](esp32s3_800X480/ess-station/) | ESP32-S3 4.3" RGB board (800x480) | ESS station operations: gun matrix, power dispatch, billing |
| ESP32-S3 | [home-dashboard](esp32s3_800X480/home-dashboard/) | ESP32-S3 4.3" RGB board (800x480) | whole-home smart dashboard: rooms, scenes, security |
| ESP32-S3 | [hotel-rooms](esp32s3_800X480/hotel-rooms/) | ESP32-S3 4.3" RGB board (800x480) | hotel room control console: climate, service, status |
| ESP32-S3 | [ward-monitor](esp32s3_800X480/ward-monitor/) | ESP32-S3 4.3" RGB board (800x480) | ICU ward console: patient monitoring, orders, alarm center |
| ESP32-S3 | [elevator-monitor](esp32s3_480X480/elevator-monitor/) | ESP32-S3 square-panel board (480x480) | elevator health monitor: car control, maintenance mode |
| ESP32-S3 | [greenhouse-ctrl](esp32s3_480X480/greenhouse-ctrl/) | ESP32-S3 square-panel board (480x480) | greenhouse control: actuators, day/night curves |
| ESP32-S3 | [logistics-terminal](esp32s3_480X480/logistics-terminal/) | ESP32-S3 square-panel board (480x480) | warehouse sorting terminal: AGV/conveyor/robot arm control |
| ESP32-S3 | [robot-vacuum](esp32s3_480X480/robot-vacuum/) | ESP32-S3 square-panel board (480x480) | robot vacuum panel: cleaning control, map, consumables |
| ESP32-S3 | [appliance-panel](esp32s3_320X480/appliance-panel/) | ESP32-S3 portrait board (320x480) | smart appliance panel: coffee/washer/air devices |
| ESP32-S3 | [ebike-dash](esp32s3_320X480/ebike-dash/) | ESP32-S3 portrait board (320x480) | e-bike dashboard: speed, range, vehicle status |
| ESP32-S3 | [ess-compact](esp32s3_320X480/ess-compact/) | ESP32-S3 portrait board (320x480) | compact ESS console: cell health, dispatch, billing |
| ESP32-S3 | [hotel-panel](esp32s3_320X480/hotel-panel/) | ESP32-S3 portrait board (320x480) | hotel room portrait panel: climate, scenes, service |
| ESP32 | [energy-compact](esp32E_240X320/energy-compact/) | ESP32-32E 2.8" module (240x320) | compact energy dashboard: quota, saving strategies |
| ESP32 | [irrigation-mini](esp32E_240X320/irrigation-mini/) | ESP32-32E 2.8" module (240x320) | smart irrigation panel: valves, schedules, usage |
| ESP32 | [park-mini](esp32E_240X320/park-mini/) | ESP32-32E 2.8" module (240x320) | park energy hub: load trends, dispatch |
| ESP32 | [power-mini](esp32E_240X320/power-mini/) | ESP32-32E 2.8" module (240x320) | power monitor mini panel: per-circuit energy, saving |

> Demos other than energy-charging currently ship UI project + simulator +
> screenshots; ESP-IDF firmware ports are being added board by board.

Each demo folder is self-contained: firmware sources, the UI project model it was
generated from, screenshots, build & flash instructions, and release notes.

## Prebuilt binaries & simulators

See the **[Releases](../../releases)** page for per-demo artifacts:

- `*_merged.bin` — single-image firmware, flashable without installing ESP-IDF
- `*_sim_win64.zip` — Windows x64 simulator, unsigned (SmartScreen:
  **More info → Run anyway**)

> **BSP adaptation:** prebuilt firmware images are pin-configured for the
> reference boards named in each demo README. GPIO assignments (LCD, touch,
> backlight) differ between board vendors — if your board differs, adapt the
> pin map in `firmware/sdkconfig` and rebuild instead of flashing the prebuilt
> image blindly (black screen / dead or mirrored touch are the usual symptoms).

## Layout

```
esp32p4_1024X600/      organized as <chip>_<resolution>, one dir per physical board
  energy-charging/     ESP-IDF project + UI project model + docs
    firmware/          buildable ESP-IDF project
    ui-project/        page models (*.lvpage), events.lua, ui_texts.json
    simulator/         simulator notes
    docs/images/       screenshots & device captures
```

## License

MIT — see [LICENSE](LICENSE). Device artwork included here is limited to the kinds
each demo uses and is released under the same terms.
