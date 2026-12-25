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
function on_nav_detail_clicked(ctx)
ui.navigate("Detail", "move_left", 240)
end

function on_nav_strategy_clicked(ctx)
ui.navigate("Strategy", "move_left", 240)
end

function on_nav_settings_clicked(ctx)
ui.navigate("Settings", "move_left", 240)
end

function on_back_detail_clicked(ctx)
ui.navigate("Main", "move_right", 240)
end

function on_back_strategy_clicked(ctx)
ui.navigate("Main", "move_right", 240)
end

function on_back_settings_clicked(ctx)
ui.navigate("Main", "move_right", 240)
end

function on_period_roller_value_changed(ctx)
if ctx.value == 0 then
ui.set_series("detail_chart", "31,24,11,15,14,7,15,25,33,37")
elseif ctx.value == 1 then
ui.set_series("detail_chart", "45,72,82,71,46,23,16,17,37,67")
elseif ctx.value == 2 then
ui.set_series("detail_chart", "82,61,16,6,33,71,73,46,16,12")
end
local v = ui.get_value("period_roller")
if v == 0 then
 ui.set_text("period_kwh", "42.6 kWh")
 ui.set_text("period_peak", "峰值 0.31 kW")
elseif v == 1 then
 ui.set_text("period_kwh", "28.4 kWh")
 ui.set_text("period_peak", "峰值 0.22 kW")
else
 ui.set_text("period_kwh", "15.2 kWh")
 ui.set_text("period_peak", "峰值 0.11 kW")
end
end

function on_ac_slider_value_changed(ctx)
ui.set_text("ac_value", ui.get_value("ac_slider") .. " kW")
ui.set_value("ac_bar", ui.get_value("ac_slider"))
end

function on_light_slider_value_changed(ctx)
ui.set_text("light_value", ui.get_value("light_slider") .. " %")
ui.set_value("light_bar", ui.get_value("light_slider"))
end

function on_strategy_switch_clicked(ctx)
local on = ui.get_checked("strategy_switch")
if on then
 ui.set_text("strategy_tip", "策略已启用 · 夜间降耗")
else
 ui.set_text("strategy_tip", "策略已停用")
end
end

function on_apply_strategy_clicked(ctx)
ui.set_text("strategy_tip", "已应用 · 预计日省 6.3%")
log.info("strategy applied")
end

function on_alarm_ack_clicked(ctx)
ui.set_text("alarm_text", "✓ 已确认 · 待复查")
ui.set_text("alarm_row", "超标告警 · 15:20 · 已确认")
end

function on_alarm_ignore_clicked(ctx)
ui.set_text("alarm_text", "已忽略 · 记录保留")
ui.set_text("alarm_row", "超标告警 · 15:20 · 已忽略")
end

function on_refresh_btn_clicked(ctx)
ui.set_text("alarm_row", "数据已刷新 · 16:09")
log.info("refresh")
end

function on_sync_switch_clicked(ctx)
local on = ui.get_checked("sync_switch")
if on then
 ui.set_text("sync_state", "同步开启 · 每30分")
else
 ui.set_text("sync_state", "同步关闭")
end
end

-- === AI-GENERATED END ===
