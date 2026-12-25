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
function on_nav_control_clicked(ctx)
ui.navigate("Control", "move_left", 260)
end

function on_nav_alarm_clicked(ctx)
ui.navigate("Alarm", "move_left", 260)
end

function on_btn_back_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_btn_back2_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_btn_to_control_clicked(ctx)
ui.navigate("Control", "move_left", 260)
end

function on_btn_to_alarm_clicked(ctx)
ui.navigate("Alarm", "move_left", 260)
end

function on_confirm_open_clicked(ctx)
local v = ui.get_value("open_slider")
ui.set_value("valve_open_bar", v)
state.set("valvest", 1)
ui.device_state("valve_ctrl","run")
ui.device_state("valve_1","run")
ui.set_text("valve1_state","进水阀 · 开 78%")
ui.set_text("valve1_state_2","● 开度调节中")
ui.set_text("open_hint", "已下发开度 " .. tostring(v) .. "%")
ui.set_text("sys_tip", "● 指令已下发 · 闸门执行中")
end

function on_auto_switch_value_changed(ctx)
if ui.get_checked("auto_switch") then
ui.set_text("mode_text", "调度模式 · 自动")
ui.set_text("sys_tip", "● 自动调度已开启 · 按水位联锁")
else
ui.set_text("mode_text", "调度模式 · 手动")
ui.set_text("sys_tip", "● 手动模式 · 请人工确认启停")
end
end

function on_filter_all_clicked(ctx)
ui.set_text("alarm_stat", "未处理 3 · 今日新增 5 · 已恢复 12")
ui.set_text("alarm_filter", "筛选 · 全部级别")
end

function on_filter_crit_clicked(ctx)
ui.set_text("alarm_stat", "未处理 1 · 今日新增 2 · 已恢复 12")
ui.set_text("alarm_filter", "筛选 · 仅红色汛情")
end

function on_alarm_ack_clicked(ctx)
ui.set_text("alarm_stat", "未处理 2 · 今日新增 5 · 已恢复 13")
ui.set_text("alarm_row1", "● 橙色 · 南渠水位超限 · 已确认")
ui.set_state("alarm_led1", "checked", false)
end

function on_estop_btn_clicked(ctx)
state.set("pumpst", 0)
state.set("valvest", 0)
state.set("fanst", 0)
state.set("pump2st", 0)
ui.device_state("pump_1","stop")
ui.device_state("pump_ctrl","stop")
ui.device_state("valve_1","stop")
ui.device_state("valve_ctrl","stop")
ui.device_state("fan_1","stop")
ui.device_state("fan_ctrl","stop")
ui.device_state("pump_2","stop")
ui.set_text("pump1_state","1 号泵 · 待机")
ui.set_text("pump1_state_2","○ 待机 · 0 rpm")
ui.set_text("valve1_state","进水阀 · 关闭")
ui.set_text("valve1_state_2","○ 阀门关闭")
ui.set_text("fan1_state","通风机 · 待机")
ui.set_text("fan1_state_2","○ 待机 · 0 rpm")
ui.set_text("pump2_state","2 号泵 · 待机")
ui.set_text("sys_tip", "⚠ 急停已触发 · 全站机组停机")
end

function on_reset_all_btn_clicked(ctx)
state.set("pumpst", 0)
state.set("valvest", 0)
state.set("fanst", 0)
state.set("pump2st", 0)
ui.device_state("pump_1","reset")
ui.device_state("pump_ctrl","reset")
ui.device_state("valve_1","reset")
ui.device_state("valve_ctrl","reset")
ui.device_state("fan_1","reset")
ui.device_state("fan_ctrl","reset")
ui.device_state("pump_2","reset")
ui.set_text("pump1_state","1 号泵 · 待机")
ui.set_text("pump1_state_2","● 已复位待命")
ui.set_text("valve1_state","进水阀 · 关闭")
ui.set_text("valve1_state_2","● 已复位待命")
ui.set_text("fan1_state","通风机 · 待机")
ui.set_text("fan1_state_2","● 已复位待命")
ui.set_text("pump2_state","2 号泵 · 待机")
ui.set_text("sys_tip", "● 全站已复位 · 等待启机")
end

function on_pump_2_long_pressed(ctx)
state.set("pump2st", 0)
ui.device_state("pump_2","stop")
ui.set_text("pump2_state","2 号泵 · 待机")
end

function on_fan_1_long_pressed(ctx)
state.set("fanst", 0)
ui.device_state("fan_1","stop")
ui.device_state("fan_ctrl","stop")
ui.set_text("fan1_state","通风机 · 待机")
ui.set_text("fan1_state_2","○ 待机 · 0 rpm")
end

function on_valve_1_long_pressed(ctx)
state.set("valvest", 0)
ui.device_state("valve_1","stop")
ui.device_state("valve_ctrl","stop")
ui.set_text("valve1_state","进水阀 · 关闭")
ui.set_text("valve1_state_2","○ 阀门关闭")
end

function on_pump_1_long_pressed(ctx)
state.set("pumpst", 0)
ui.device_state("pump_1","stop")
ui.device_state("pump_ctrl","stop")
ui.set_text("pump1_state","1 号泵 · 待机")
ui.set_text("pump1_state_2","○ 待机 · 0 rpm")
end

function on_fan_ctrl_long_pressed(ctx)
state.set("fanst", 0)
ui.device_state("fan_ctrl","stop")
ui.device_state("fan_1","stop")
ui.set_text("fan1_state","通风机 · 待机")
ui.set_text("fan1_state_2","○ 待机 · 0 rpm")
end

function on_valve_ctrl_long_pressed(ctx)
state.set("valvest", 0)
ui.device_state("valve_ctrl","stop")
ui.device_state("valve_1","stop")
ui.set_text("valve1_state","进水阀 · 关闭")
ui.set_text("valve1_state_2","○ 阀门关闭")
end

function on_pump_ctrl_long_pressed(ctx)
state.set("pumpst", 0)
ui.device_state("pump_ctrl","stop")
ui.device_state("pump_1","stop")
ui.set_text("pump1_state","1 号泵 · 待机")
ui.set_text("pump1_state_2","○ 待机 · 0 rpm")
end

function on_pump_1_clicked(ctx)
local s = state.get("pumpst")
if s == 0 then
state.set("pumpst", 1)
ui.device_state("pump_1","run")
ui.device_state("pump_ctrl","run")
ui.set_text("pump1_state","1 号泵 · 运行中")
ui.set_text("pump1_state_2","● 运行中 · 1450 rpm")
else
state.set("pumpst", 0)
ui.device_state("pump_1","stop")
ui.device_state("pump_ctrl","stop")
ui.set_text("pump1_state","1 号泵 · 待机")
ui.set_text("pump1_state_2","○ 待机 · 0 rpm")
end
end

function on_valve_1_clicked(ctx)
local s = state.get("valvest")
if s == 0 then
state.set("valvest", 1)
ui.device_state("valve_1","run")
ui.device_state("valve_ctrl","run")
ui.set_text("valve1_state","进水阀 · 开 78%")
ui.set_text("valve1_state_2","● 开度调节中")
else
state.set("valvest", 0)
ui.device_state("valve_1","stop")
ui.device_state("valve_ctrl","stop")
ui.set_text("valve1_state","进水阀 · 关闭")
ui.set_text("valve1_state_2","○ 阀门关闭")
end
end

function on_fan_1_clicked(ctx)
local s = state.get("fanst")
if s == 1 then
state.set("fanst", 0)
ui.device_state("fan_1","stop")
ui.device_state("fan_ctrl","stop")
ui.set_text("fan1_state","通风机 · 待机")
ui.set_text("fan1_state_2","○ 待机 · 0 rpm")
else
state.set("fanst", 1)
ui.device_state("fan_1","run")
ui.device_state("fan_ctrl","run")
ui.set_text("fan1_state","通风机 · 运行")
ui.set_text("fan1_state_2","● 运行中 · 960 rpm")
end
end

function on_pump_2_clicked(ctx)
local s = state.get("pump2st")
if s == 0 then
state.set("pump2st", 1)
ui.device_state("pump_2","run")
ui.set_text("pump2_state","2 号泵 · 运行中")
else
state.set("pump2st", 0)
ui.device_state("pump_2","stop")
ui.set_text("pump2_state","2 号泵 · 待机")
end
end

function on_pump_ctrl_clicked(ctx)
local s = state.get("pumpst")
if s == 0 then
state.set("pumpst", 1)
ui.device_state("pump_ctrl","run")
ui.device_state("pump_1","run")
ui.set_text("pump1_state","1 号泵 · 运行中")
ui.set_text("pump1_state_2","● 运行中 · 1450 rpm")
else
state.set("pumpst", 0)
ui.device_state("pump_ctrl","stop")
ui.device_state("pump_1","stop")
ui.set_text("pump1_state","1 号泵 · 待机")
ui.set_text("pump1_state_2","○ 待机 · 0 rpm")
end
end

function on_valve_ctrl_clicked(ctx)
local s = state.get("valvest")
if s == 0 then
state.set("valvest", 1)
ui.device_state("valve_ctrl","run")
ui.device_state("valve_1","run")
ui.set_text("valve1_state","进水阀 · 开 78%")
ui.set_text("valve1_state_2","● 开度调节中")
else
state.set("valvest", 0)
ui.device_state("valve_ctrl","stop")
ui.device_state("valve_1","stop")
ui.set_text("valve1_state","进水阀 · 关闭")
ui.set_text("valve1_state_2","○ 阀门关闭")
end
end

function on_fan_ctrl_clicked(ctx)
local s = state.get("fanst")
if s == 1 then
state.set("fanst", 0)
ui.device_state("fan_ctrl","stop")
ui.device_state("fan_1","stop")
ui.set_text("fan1_state","通风机 · 待机")
ui.set_text("fan1_state_2","○ 待机 · 0 rpm")
else
state.set("fanst", 1)
ui.device_state("fan_ctrl","run")
ui.device_state("fan_1","run")
ui.set_text("fan1_state","通风机 · 运行")
ui.set_text("fan1_state_2","● 运行中 · 960 rpm")
end
end

-- === AI-GENERATED END ===


function on_pump_ctrl_start_clicked(ctx)
state.set("pumpst", 1)
ui.device_state("pump_ctrl","run")
ui.device_state("pump_1","run")
ui.set_text("pump1_state","1 号泵 · 运行中")
ui.set_text("pump1_state_2","● 运行中 · 1450 rpm")
end

function on_pump_ctrl_stop_clicked(ctx)
state.set("pumpst", 0)
ui.device_state("pump_ctrl","stop")
ui.device_state("pump_1","stop")
ui.set_text("pump1_state","1 号泵 · 待机")
ui.set_text("pump1_state_2","○ 待机 · 0 rpm")
end

function on_pump_ctrl_reset_clicked(ctx)
state.set("pumpst", 0)
ui.device_state("pump_ctrl","reset")
ui.device_state("pump_1","reset")
ui.set_text("pump1_state","1 号泵 · 待机")
ui.set_text("pump1_state_2","● 已复位待命")
end

function on_valve_ctrl_open_clicked(ctx)
state.set("valvest", 1)
ui.device_state("valve_ctrl","run")
ui.device_state("valve_1","run")
ui.set_text("valve1_state","进水阀 · 开 78%")
ui.set_text("valve1_state_2","● 开度调节中")
end

function on_valve_ctrl_close_clicked(ctx)
state.set("valvest", 0)
ui.device_state("valve_ctrl","stop")
ui.device_state("valve_1","stop")
ui.set_text("valve1_state","进水阀 · 关闭")
ui.set_text("valve1_state_2","○ 阀门关闭")
end

function on_valve_ctrl_reset_clicked(ctx)
state.set("valvest", 0)
ui.device_state("valve_ctrl","reset")
ui.device_state("valve_1","reset")
ui.set_text("valve1_state","进水阀 · 关闭")
ui.set_text("valve1_state_2","● 已复位待命")
end

function on_fan_ctrl_start_clicked(ctx)
state.set("fanst", 1)
ui.device_state("fan_ctrl","run")
ui.device_state("fan_1","run")
ui.set_text("fan1_state","通风机 · 运行")
ui.set_text("fan1_state_2","● 运行中 · 960 rpm")
end

function on_fan_ctrl_stop_clicked(ctx)
state.set("fanst", 0)
ui.device_state("fan_ctrl","stop")
ui.device_state("fan_1","stop")
ui.set_text("fan1_state","通风机 · 待机")
ui.set_text("fan1_state_2","○ 待机 · 0 rpm")
end

function on_fan_ctrl_reset_clicked(ctx)
state.set("fanst", 0)
ui.device_state("fan_ctrl","reset")
ui.device_state("fan_1","reset")
ui.set_text("fan1_state","通风机 · 待机")
ui.set_text("fan1_state_2","● 已复位待命")
end
