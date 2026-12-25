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
function on_btn_to_alarm_clicked(ctx)
ui.navigate("Alarm")
end

function on_nav_control_clicked(ctx)
ui.navigate("LineControl")
end

function on_nav_trend_clicked(ctx)
ui.navigate("Trend")
end

function on_nav_alarm_clicked(ctx)
ui.navigate("Alarm")
end

function on_nav_settings_clicked(ctx)
ui.navigate("Settings")
end

function on_btn_back_overview_clicked(ctx)
ui.navigate("Overview")
end

function on_btn_back_overview_trend_clicked(ctx)
ui.navigate("Overview")
end

function on_btn_back_overview_alarm_clicked(ctx)
ui.navigate("Overview")
end

function on_alarm_filter_detail_clicked(ctx)
ui.navigate("LineControl")
end

function on_btn_back_overview_settings_clicked(ctx)
ui.navigate("Overview")
end

function on_temp_spinbox_clicked(ctx)
-- dead binding stub
end

function on_dev_motor2_long_pressed(ctx)
ui.device_state("dev_motor2","stop")
end

function on_dev_pump2_long_pressed(ctx)
ui.device_state("dev_pump2","stop")
end

function on_dev_fan_long_pressed(ctx)
ui.device_state("dev_fan","stop")
end

function on_dev_valve_long_pressed(ctx)
state.set("valvest", 0)
ui.device_state("dev_valve","stop")
ui.device_state("dev_c_valve","stop")
ui.set_text("valve_state_txt","○ 关阀")
end

function on_dev_motor_long_pressed(ctx)
state.set("motorst", 0)
ui.device_state("dev_motor","stop")
ui.device_state("dev_c_motor","stop")
ui.set_text("motor_state_txt","○ 已停止")
end

function on_dev_pump_long_pressed(ctx)
state.set("pumpst", 0)
ui.device_state("dev_pump","stop")
ui.device_state("dev_c_pump","stop")
ui.set_text("pump_state_txt","○ 已停止")
end

function on_dev_c_valve_long_pressed(ctx)
state.set("valvest", 0)
ui.device_state("dev_c_valve","stop")
ui.device_state("dev_valve","stop")
ui.set_text("valve_state_txt","○ 关阀")
end

function on_dev_c_motor_long_pressed(ctx)
state.set("motorst", 0)
ui.device_state("dev_c_motor","stop")
ui.device_state("dev_motor","stop")
ui.set_text("motor_state_txt","○ 已停止")
end

function on_dev_c_pump_long_pressed(ctx)
state.set("pumpst", 0)
ui.device_state("dev_c_pump","stop")
ui.device_state("dev_pump","stop")
ui.set_text("pump_state_txt","○ 已停止")
end

function on_dev_pump_clicked(ctx)
local s = state.get("pumpst")
if s == 0 then
state.set("pumpst", 1)
ui.device_state("dev_pump","run")
ui.device_state("dev_c_pump","run")
ui.set_text("pump_state_txt","● 运行中")
else
state.set("pumpst", 0)
ui.device_state("dev_pump","stop")
ui.device_state("dev_c_pump","stop")
ui.set_text("pump_state_txt","○ 已停止")
end
end

function on_dev_motor_clicked(ctx)
local s = state.get("motorst")
if s == 0 then
state.set("motorst", 1)
ui.device_state("dev_motor","run")
ui.device_state("dev_c_motor","run")
ui.set_text("motor_state_txt","● 运行中")
else
state.set("motorst", 0)
ui.device_state("dev_motor","stop")
ui.device_state("dev_c_motor","stop")
ui.set_text("motor_state_txt","○ 已停止")
end
end

function on_dev_valve_clicked(ctx)
local s = state.get("valvest")
if s == 0 then
state.set("valvest", 1)
ui.device_state("dev_valve","run")
ui.device_state("dev_c_valve","run")
ui.set_text("valve_state_txt","● 开阀")
else
state.set("valvest", 0)
ui.device_state("dev_valve","stop")
ui.device_state("dev_c_valve","stop")
ui.set_text("valve_state_txt","○ 关阀")
end
end

function on_dev_fan_clicked(ctx)
ui.device_toggle("dev_fan")
end

function on_dev_pump2_clicked(ctx)
ui.device_toggle("dev_pump2")
end

function on_dev_motor2_clicked(ctx)
ui.device_toggle("dev_motor2")
end

function on_dev_c_pump_clicked(ctx)
local s = state.get("pumpst")
if s == 0 then
state.set("pumpst", 1)
ui.device_state("dev_c_pump","run")
ui.device_state("dev_pump","run")
ui.set_text("pump_state_txt","● 运行中")
else
state.set("pumpst", 0)
ui.device_state("dev_c_pump","stop")
ui.device_state("dev_pump","stop")
ui.set_text("pump_state_txt","○ 已停止")
end
end

function on_dev_c_motor_clicked(ctx)
local s = state.get("motorst")
if s == 0 then
state.set("motorst", 1)
ui.device_state("dev_c_motor","run")
ui.device_state("dev_motor","run")
ui.set_text("motor_state_txt","● 运行中")
else
state.set("motorst", 0)
ui.device_state("dev_c_motor","stop")
ui.device_state("dev_motor","stop")
ui.set_text("motor_state_txt","○ 已停止")
end
end

function on_dev_c_valve_clicked(ctx)
local s = state.get("valvest")
if s == 0 then
state.set("valvest", 1)
ui.device_state("dev_c_valve","run")
ui.device_state("dev_valve","run")
ui.set_text("valve_state_txt","● 开阀")
else
state.set("valvest", 0)
ui.device_state("dev_c_valve","stop")
ui.device_state("dev_valve","stop")
ui.set_text("valve_state_txt","○ 关阀")
end
end

-- === AI-GENERATED END ===


function on_btn_alarm_ack1_clicked(ctx)
ui.toast("确认 · 已执行")
end

function on_btn_alarm_ack2_clicked(ctx)
ui.toast("确认 · 已执行")
end

function on_btn_alarm_clear_clicked(ctx)
ui.toast("长按清除 · 已执行")
end

function on_btn_pump_start_clicked(ctx)
state.set("pumpst", 1)
ui.device_state("dev_c_pump","run")
ui.device_state("dev_pump","run")
ui.set_text("pump_state_txt","● 运行中")
end

function on_btn_pump_stop_clicked(ctx)
state.set("pumpst", 0)
ui.device_state("dev_c_pump","stop")
ui.device_state("dev_pump","stop")
ui.set_text("pump_state_txt","○ 已停止")
end

function on_btn_pump_reset_clicked(ctx)
state.set("pumpst", 0)
ui.device_state("dev_c_pump","reset")
ui.device_state("dev_pump","reset")
ui.set_text("pump_state_txt","● 已复位")
end

function on_btn_motor_start_clicked(ctx)
state.set("motorst", 1)
ui.device_state("dev_c_motor","run")
ui.device_state("dev_motor","run")
ui.set_text("motor_state_txt","● 运行中")
end

function on_btn_motor_stop_clicked(ctx)
state.set("motorst", 0)
ui.device_state("dev_c_motor","stop")
ui.device_state("dev_motor","stop")
ui.set_text("motor_state_txt","○ 已停止")
end

function on_btn_motor_reset_clicked(ctx)
state.set("motorst", 0)
ui.device_state("dev_c_motor","reset")
ui.device_state("dev_motor","reset")
ui.set_text("motor_state_txt","● 已复位")
end

function on_btn_valve_open_clicked(ctx)
state.set("valvest", 1)
ui.device_state("dev_c_valve","run")
ui.device_state("dev_valve","run")
ui.set_text("valve_state_txt","● 开阀")
end

function on_btn_valve_close_clicked(ctx)
state.set("valvest", 0)
ui.device_state("dev_c_valve","stop")
ui.device_state("dev_valve","stop")
ui.set_text("valve_state_txt","○ 关阀")
end

function on_btn_valve_reset_clicked(ctx)
state.set("valvest", 0)
ui.device_state("dev_c_valve","reset")
ui.device_state("dev_valve","reset")
ui.set_text("valve_state_txt","● 已复位")
end

function on_btn_estop_clicked(ctx)
state.set("pumpst", 0)
state.set("motorst", 0)
state.set("valvest", 0)
ui.device_state("dev_pump","stop")
ui.device_state("dev_c_pump","stop")
ui.device_state("dev_motor","stop")
ui.device_state("dev_c_motor","stop")
ui.device_state("dev_valve","stop")
ui.device_state("dev_c_valve","stop")
ui.device_state("dev_fan","stop")
ui.device_state("dev_pump2","stop")
ui.device_state("dev_motor2","stop")
ui.set_text("pump_state_txt","■ 急停")
ui.set_text("motor_state_txt","■ 急停")
ui.set_text("valve_state_txt","■ 急停")
ui.toast("⚠ 全线急停 · 已停止")
end

function on_save_btn_clicked(ctx)
ui.toast("✓ 保存并下发 · 已执行")
end

function on_btn_trend_export_clicked(ctx)
ui.toast("⇩ 导出报表 · 已执行")
end
