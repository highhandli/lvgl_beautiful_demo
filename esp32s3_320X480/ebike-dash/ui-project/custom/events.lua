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
function on_nav_battery_clicked(ctx)
ui.navigate("Battery", "move_left", 260)
end

function on_nav_trip_clicked(ctx)
ui.navigate("Trip", "move_left", 260)
end

function on_nav_health_clicked(ctx)
ui.navigate("Health", "move_left", 260)
end

function on_nav_settings_clicked(ctx)
ui.navigate("Settings", "move_left", 260)
end

function on_bat_back_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_trip_back_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_health_back_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_set_back_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_bat_nav_trip_clicked(ctx)
ui.navigate("Trip", "move_left", 260)
end

function on_bat_nav_home_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_trip_nav_health_clicked(ctx)
ui.navigate("Health", "move_left", 260)
end

function on_trip_nav_home_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_health_nav_settings_clicked(ctx)
ui.navigate("Settings", "move_left", 260)
end

function on_health_nav_home_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_trip_roller_value_changed(ctx)
if ctx.value == 0 then
ui.set_series("trip_chart", "56,58,42,47,39,33,25,25,25,27")
elseif ctx.value == 1 then
ui.set_series("trip_chart", "48,22,5,5,17,39,56,67,43,27")
elseif ctx.value == 2 then
ui.set_series("trip_chart", "66,48,20,5,9,51,70,48,7,5")
end
local v = ui.get_value("trip_roller")
if v == nil then
  v = 0
end
if v == 0 then
  ui.set_text("trip_odo", "里程 8 km")
  ui.set_text("trip_time", "时长 24 分钟")
elseif v == 1 then
  ui.set_text("trip_odo", "里程 15 km")
  ui.set_text("trip_time", "时长 45 分钟")
else
  ui.set_text("trip_odo", "里程 24 km")
  ui.set_text("trip_time", "时长 78 分钟")
end
end

function on_motor_main_long_pressed(ctx)
ui.device_state("motor_main","stop")
end

function on_motor_main_clicked(ctx)
ui.device_toggle("motor_main")
end

-- === AI-GENERATED END ===


function on_health_start_clicked(ctx)
ui.device_state("motor_main","run")
ui.toast("启动电机 · 已启动")
end

function on_health_stop_clicked(ctx)
ui.device_state("motor_main","stop")
ui.toast("停止 · 已停止")
end

function on_health_reset_clicked(ctx)
ui.device_state("motor_main","reset")
ui.toast("◇ 复位故障 · 已复位")
end

function on_gear_btn_clicked(ctx)
ui.toast("换挡 ▶ · 已执行")
end
