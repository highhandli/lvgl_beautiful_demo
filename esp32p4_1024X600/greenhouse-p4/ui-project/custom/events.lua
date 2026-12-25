-- events.lua - 事件驱动动作脚本（AI 生成区）
--
-- 命名规则：function on_<控件名>_<事件名>(ctx) ... end
-- 生成代码时服务端会把这些函数翻译成 C 并自动绑定事件。
--
-- 【可用 API】
--   ui.set_text(id, "文本") / ui.get_text(id)
--   ui.set_value(id, 值) / ui.get_value(id)
--   ui.show(id) / ui.hide(id) / ui.enable(id) / ui.disable(id)
--   ui.set_state(id, "checked", true/false)
--   ui.set_text_color(id, "#RRGGBB")
--   ui.navigate("页面名"[, "fade", 毫秒])
--   state.get("状态id") / state.set("状态id", 值)
--   device.<能力函数>(参数)
--   util.delay(毫秒) / log.info("...")
--
-- 【上下文】ctx.value = 事件参数（value_changed 时为当前值），ctx.target = 触发控件
-- 【限制】禁止 os/io/require/lv_* 直接调用；while 循环必须带 util.delay 或 break

-- === AI-GENERATED BEGIN ===
function on_nav_env_clicked(ctx)
ui.navigate("EnvControl", "move_left", 260)
end

function on_nav_trend_clicked(ctx)
ui.navigate("Trend", "move_left", 260)
end

function on_nav_alarm_clicked(ctx)
ui.navigate("Alarm", "move_left", 260)
end

function on_sw_auto_link_value_changed(ctx)
local v = ui.get_checked("sw_auto_link")
if v then
  ui.set_text("link_state", "● 联动自动 · 高温开湿帘")
  state.set("auto_link", 1)
else
  ui.set_text("link_state", "○ 联动手动 · 需人工确认")
  state.set("auto_link", 0)
end
end

function on_btn_winch_open_clicked(ctx)
ui.set_text("winch_state", "▲ 卷膜开启中 45%")
ui.every(1200, "winch_open_done")
end

function on_btn_winch_close_clicked(ctx)
ui.set_text("winch_state", "▼ 卷膜闭合中")
ui.every(1200, "winch_close_done")
end

function on_btn_winch_reset_clicked(ctx)
ui.set_text("winch_state", "◆ 卷膜复位中")
ui.every(900, "winch_reset_done")
end

function on_btn_fan_start_clicked(ctx)
ui.set_text("fan_state", "▲ 风机启动中")
ui.every(1000, "fan_start_done")
end

function on_btn_fan_stop_clicked(ctx)
ui.set_text("fan_state", "▼ 风机停止中")
ui.every(1000, "fan_stop_done")
end

function on_btn_fan_reset_clicked(ctx)
ui.set_text("fan_state", "◆ 风机复位中")
ui.every(900, "fan_reset_done")
end

function on_btn_valve_open_clicked(ctx)
ui.set_value("bar_valve", 80)
ui.set_text("valve_state", "● 滴灌阀开启 80%")
end

function on_btn_valve_close_clicked(ctx)
ui.set_value("bar_valve", 0)
ui.set_text("valve_state", "○ 滴灌阀关闭 0%")
end

function on_btn_valve_reset_clicked(ctx)
ui.set_text("valve_state", "◆ 滴灌阀复位中")
ui.every(800, "valve_reset_done")
end

function on_valve_level_value_changed(ctx)
local v = ui.get_value("valve_level")
ui.set_value("bar_valve", v)
ui.set_text("valve_state", "● 滴灌阀开度 " .. tostring(v) .. "%")
ui.device_state("valve_dev", "running")
ui.device_state("dev_valve", "running")
end

function on_btn_light_toggle_clicked(ctx)
local v = state.get("light_on")
if v == 1 then
  ui.set_state("sw_light", "checked", false)
  ui.set_text("light_state", "○ 补光灯关闭")
  state.set("light_on", 0)
else
  ui.set_state("sw_light", "checked", true)
  ui.set_text("light_state", "● 补光灯全开")
  state.set("light_on", 1)
end
end

function on_sw_light_value_changed(ctx)
local v = ui.get_checked("sw_light")
if v then
  ui.device_state("light_dev", "running")
ui.device_state("dev_light", "running")
  ui.set_text("light_state", "● 补光灯全开")
  state.set("light_on", 1)
else
  ui.device_state("light_dev", "stopped")
ui.device_state("dev_light", "stopped")
  ui.set_text("light_state", "○ 补光灯关闭")
  state.set("light_on", 0)
end
end

function on_btn_estop_clicked(ctx)
ui.device_state("fan_dev", "fault")
ui.device_state("dev_fan", "fault")
ui.device_state("winch_dev", "fault")
ui.device_state("dev_winch", "fault")
ui.device_state("valve_dev", "fault")
ui.device_state("dev_valve", "fault")
ui.set_text("link_state", "⚠ 已急停 · 全部设备断电")
ui.device_state("light_dev", "stop")
ui.device_state("dev_light", "stop")
end

function on_btn_estop2_clicked(ctx)
ui.device_state("winch_dev", "fault")
ui.device_state("dev_winch", "fault")
ui.device_state("fan_dev", "fault")
ui.device_state("dev_fan", "fault")
ui.device_state("valve_dev", "fault")
ui.device_state("dev_valve", "fault")
ui.device_state("light_dev", "stop")
ui.device_state("dev_light", "stop")
ui.set_text("fan_state", "⚠ 风机故障停机")
ui.set_text("winch_state", "⚠ 卷膜故障停机")
ui.set_text("valve_state", "⚠ 滴灌阀故障停机")
end

function on_btn_back_main_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_btn_back_main2_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_btn_go_alarm_clicked(ctx)
ui.navigate("Alarm", "move_left", 260)
end

function on_btn_go_env_clicked(ctx)
ui.navigate("EnvControl", "move_left", 260)
end

function on_range_dropdown_value_changed(ctx)
state.set("range", ctx.value)
local m = state.get("metric") or 0
local r = state.get("range") or 0
if m == 0 and r == 0 then
ui.set_series("chart_main", "18,20,24,29,32,30,26,22,19,21")
elseif m == 0 and r == 1 then
ui.set_series("chart_main", "22,28,25,31,27,33,24,29,26,30")
elseif m == 0 and r == 2 then
ui.set_series("chart_main", "15,18,24,30,38,45,52,48,40,34")
elseif m == 1 and r == 0 then
ui.set_series("chart_main", "74,72,66,58,52,55,62,68,73,70")
elseif m == 1 and r == 1 then
ui.set_series("chart_main", "68,60,66,55,62,50,65,58,63,57")
elseif m == 1 and r == 2 then
ui.set_series("chart_main", "80,74,66,58,50,44,40,46,54,62")
elseif m == 2 and r == 0 then
ui.set_series("chart_main", "5,8,15,38,62,78,70,45,20,6")
elseif m == 2 and r == 1 then
ui.set_series("chart_main", "10,42,68,55,72,38,60,74,48,25")
elseif m == 2 and r == 2 then
ui.set_series("chart_main", "20,35,55,70,82,75,60,68,78,65")
elseif m == 3 and r == 0 then
ui.set_series("chart_main", "30,28,26,35,52,64,58,44,32,29")
elseif m == 3 and r == 1 then
ui.set_series("chart_main", "34,48,30,55,38,62,28,50,42,58")
elseif m == 3 and r == 2 then
ui.set_series("chart_main", "25,32,45,58,50,38,55,68,60,48")
end
ui.set_text("chart_hint", "◆ 时段已切换")
end

function on_metric_roller_value_changed(ctx)
state.set("metric", ctx.value)
local m = state.get("metric") or 0
local r = state.get("range") or 0
if m == 0 and r == 0 then
ui.set_series("chart_main", "18,20,24,29,32,30,26,22,19,21")
elseif m == 0 and r == 1 then
ui.set_series("chart_main", "22,28,25,31,27,33,24,29,26,30")
elseif m == 0 and r == 2 then
ui.set_series("chart_main", "15,18,24,30,38,45,52,48,40,34")
elseif m == 1 and r == 0 then
ui.set_series("chart_main", "74,72,66,58,52,55,62,68,73,70")
elseif m == 1 and r == 1 then
ui.set_series("chart_main", "68,60,66,55,62,50,65,58,63,57")
elseif m == 1 and r == 2 then
ui.set_series("chart_main", "80,74,66,58,50,44,40,46,54,62")
elseif m == 2 and r == 0 then
ui.set_series("chart_main", "5,8,15,38,62,78,70,45,20,6")
elseif m == 2 and r == 1 then
ui.set_series("chart_main", "10,42,68,55,72,38,60,74,48,25")
elseif m == 2 and r == 2 then
ui.set_series("chart_main", "20,35,55,70,82,75,60,68,78,65")
elseif m == 3 and r == 0 then
ui.set_series("chart_main", "30,28,26,35,52,64,58,44,32,29")
elseif m == 3 and r == 1 then
ui.set_series("chart_main", "34,48,30,55,38,62,28,50,42,58")
elseif m == 3 and r == 2 then
ui.set_series("chart_main", "25,32,45,58,50,38,55,68,60,48")
end
ui.set_text("chart_hint", "◆ 曲线已切换")
end

function on_btn_export_clicked(ctx)
ui.set_text("chart_hint", "✓ 曲线数据已导出至本地缓存")
end

function winch_open_done(ctx)
ui.set_text("winch_state", "● 卷膜已开启 100%")
ui.device_state("winch_dev", "running")
ui.device_state("dev_winch", "running")
end

function winch_close_done(ctx)
ui.set_text("winch_state", "○ 卷膜已闭合 0%")
ui.device_state("winch_dev", "stopped")
ui.device_state("dev_winch", "stopped")
end

function winch_reset_done(ctx)
ui.set_text("winch_state", "◆ 卷膜复位完成")
ui.device_state("winch_dev", "stopped")
ui.device_state("dev_winch", "stopped")
end

function fan_start_done(ctx)
ui.set_text("fan_state", "● 风机运行 980 RPM")
ui.device_state("fan_dev", "running")
ui.device_state("dev_fan", "running")
end

function fan_stop_done(ctx)
ui.set_text("fan_state", "○ 风机已停止")
ui.device_state("fan_dev", "stopped")
ui.device_state("dev_fan", "stopped")
end

function fan_reset_done(ctx)
ui.set_text("fan_state", "◆ 风机复位完成")
ui.device_state("fan_dev", "stopped")
ui.device_state("dev_fan", "stopped")
end

function valve_reset_done(ctx)
ui.set_text("valve_state", "◆ 滴灌阀复位完成")
ui.device_state("valve_dev", "stopped")
ui.device_state("dev_valve", "stopped")
end

function on_env_nav_trend_clicked(ctx)
ui.navigate("Trend")
end

function on_env_nav_alarm_clicked(ctx)
ui.navigate("Alarm")
end

function on_env_nav_main_clicked(ctx)
ui.navigate("Main")
end

function on_trend_nav_env_clicked(ctx)
ui.navigate("EnvControl")
end

function on_trend_nav_alarm_clicked(ctx)
ui.navigate("Alarm")
end

function on_trend_nav_main_clicked(ctx)
ui.navigate("Main")
end

function on_dev_light_long_pressed(ctx)
ui.device_state("light_dev","stop")
ui.device_state("dev_light", "stop")
end

function on_dev_valve_long_pressed(ctx)
ui.device_state("valve_dev","stop")
ui.device_state("dev_valve", "stop")
end

function on_dev_fan_long_pressed(ctx)
ui.device_state("fan_dev","stop")
ui.device_state("dev_fan", "stop")
end

function on_dev_winch_long_pressed(ctx)
ui.device_state("winch_dev","stop")
ui.device_state("dev_winch", "stop")
end

function on_dev_winch_clicked(ctx)
ui.device_toggle("dev_winch")
ui.device_toggle("winch_dev")
end

function on_dev_fan_clicked(ctx)
ui.device_toggle("dev_fan")
ui.device_toggle("fan_dev")
end

function on_dev_valve_clicked(ctx)
ui.device_toggle("dev_valve")
ui.device_toggle("valve_dev")
end

function on_dev_light_clicked(ctx)
ui.device_toggle("dev_light")
ui.device_toggle("light_dev")
end

function on_light_dev_long_pressed(ctx)
ui.device_state("light_dev","stop")
ui.device_state("dev_light", "stop")
end

function on_valve_dev_long_pressed(ctx)
ui.device_state("valve_dev","stop")
ui.device_state("dev_valve", "stop")
end

function on_fan_dev_long_pressed(ctx)
ui.device_state("fan_dev","stop")
ui.device_state("dev_fan", "stop")
end

function on_winch_dev_long_pressed(ctx)
ui.device_state("winch_dev","stop")
ui.device_state("dev_winch", "stop")
end

-- === AI-GENERATED END ===

function on_btn_ack_all_clicked(ctx)
ui.set_text("alarm_st_0", "已确认")
ui.set_text("alarm_st_1", "已确认")
ui.toast("2 条未确认告警已确认")
end
