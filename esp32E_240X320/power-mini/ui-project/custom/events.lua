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
function on_nav_trend_clicked(ctx)
ui.navigate("Trend","slide_left",240)
end

function on_nav_detail_clicked(ctx)
ui.navigate("Detail","slide_left",240)
end

function on_nav_settings_clicked(ctx)
ui.navigate("Settings","slide_left",240)
end

function on_btn_trend_back_clicked(ctx)
ui.navigate("Main","slide_right",240)
end

function on_btn_detail_back_clicked(ctx)
ui.navigate("Main","slide_right",240)
end

function on_nav_settings_d_clicked(ctx)
ui.navigate("Settings","slide_left",240)
end

function on_nav_back_s_clicked(ctx)
ui.navigate("Main","slide_right",240)
end

function on_nav_main_s_clicked(ctx)
ui.navigate("Main","slide_right",240)
end

function on_period_roller_value_changed(ctx)
if ctx.value == 0 then
ui.set_series("trend_chart", "76,77,59,52,32,27,16,14,29,38")
elseif ctx.value == 1 then
ui.set_series("trend_chart", "35,60,63,51,34,19,16,19,35,57")
elseif ctx.value == 2 then
ui.set_series("trend_chart", "69,70,30,14,24,53,81,57,25,7")
end
local p = ui.get_value("period_roller")
if p == 0 then
  ui.set_text("peak_label", "今日峰值 42.6 kW")
elseif p == 1 then
  ui.set_text("peak_label", "本周峰值 48.1 kW")
else
  ui.set_text("peak_label", "本月峰值 51.9 kW")
end
end

function on_hvac_power_value_value_changed(ctx)
local v = ui.get_value("hvac_power_value")
ui.set_text("hvac_power_label", "空调回路 " .. tostring(v) .. " %")
ui.set_value("hvac_power_bar", v)
ui.device_level("ahu_dev", v)
end

function on_lamp_power_value_value_changed(ctx)
local v = ui.get_value("lamp_power_value")
ui.set_text("lamp_state", "照明 " .. tostring(v) .. " %")
ui.device_level("ahu_dev", v)
end

function on_btn_ahu_start_clicked(ctx)
ui.device_state("ahu_dev", "running")
ui.set_state("ahu_led", "checked", true)
ui.set_text("ahu_state", "● 运行中")
end

function on_btn_ahu_stop_clicked(ctx)
ui.device_state("ahu_dev", "stopped")
ui.set_state("ahu_led", "checked", false)
ui.set_text("ahu_state", "○ 已停止")
end

function on_btn_ahu_reset_clicked(ctx)
ui.device_state("ahu_dev", "reset")
ui.set_state("ahu_led", "checked", false)
ui.set_text("ahu_state", "○ 已复位")
end

function on_btn_lamp_start_clicked(ctx)
ui.device_state("ahu_dev", "running")
ui.set_text("lamp_state", "照明运行中")
end

function on_btn_lamp_stop_clicked(ctx)
ui.device_state("ahu_dev", "stopped")
ui.set_text("lamp_state", "照明已停止")
end

function on_btn_lamp_reset_clicked(ctx)
ui.device_state("ahu_dev", "reset")
ui.set_text("lamp_state", "照明已复位")
end

function on_econ_switch_value_changed(ctx)
if ui.get_checked("econ_switch") then
  ui.set_text("econ_hint", "节电策略已开启，峰值自动削峰")
else
  ui.set_text("econ_hint", "节电策略已关闭，按原计划运行")
end
end

function on_alert_switch_value_changed(ctx)
if ui.get_checked("alert_switch") then
  ui.set_text("alert_hint", "超限提醒已开启")
else
  ui.set_text("alert_hint", "超限提醒已静默")
end
end

function on_threshold_value_value_changed(ctx)
local v = ui.get_value("threshold_value")
ui.set_text("threshold_label", "告警阈值 " .. tostring(v) .. " kW")
end

function on_btn_reset_default_clicked(ctx)
ui.set_value("threshold_value", 40)
ui.set_value("hvac_power_value", 60)
ui.set_value("lamp_power_value", 45)
ui.set_text("threshold_label", "告警阈值 40 kW")
ui.set_text("econ_hint", "已恢复默认能耗策略")
end

-- === AI-GENERATED END ===

function on_ahu_dev_clicked(ctx)
ui.device_toggle("ahu_dev")
end
