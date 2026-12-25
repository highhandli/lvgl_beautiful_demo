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
ui.navigate("Detail","slide_left",260)
end

function on_nav_trend_clicked(ctx)
ui.navigate("Trend","slide_left",260)
end

function on_nav_settings_clicked(ctx)
ui.navigate("Settings","slide_left",260)
end

function on_btn_detail_back_clicked(ctx)
ui.navigate("Main","slide_right",260)
end

function on_btn_trend_back_clicked(ctx)
ui.navigate("Main","slide_right",260)
end

function on_btn_settings_back_clicked(ctx)
ui.navigate("Main","slide_right",260)
end

function on_ac_slider_value_changed(ctx)
ui.set_value("ac_bar",ui.get_value("ac_slider"))
ui.set_text("ac_label","空调 " .. tostring(ui.get_value("ac_slider")) .. "%")
state.set("ac",ui.get_value("ac_slider"))
end

function on_light_slider_value_changed(ctx)
ui.set_value("light_bar",ui.get_value("light_slider"))
ui.set_text("light_label","照明 " .. tostring(ui.get_value("light_slider")) .. "%")
state.set("light",ui.get_value("light_slider"))
end

function on_peak_switch_value_changed(ctx)
if ui.get_checked("peak_switch") == true then
    ui.set_text("peak_label","● 错峰已启用")
else
    ui.set_text("peak_label","○ 错峰已关闭")
end
end

function on_auto_switch_value_changed(ctx)
if ui.get_checked("auto_switch") == true then
    ui.set_text("auto_label","● 智能调度开")
else
    ui.set_text("auto_label","○ 智能调度关")
end
end

function on_save_btn_clicked(ctx)
ui.set_text("save_hint","✓ 节能策略已保存")
state.set("saved","1")
end

function on_btn_week_clicked(ctx)
ui.set_text("trend_note","本周 6,420 kWh ↓4.6%")
ui.set_text("trend_chart","本周负荷")
end

function on_btn_day_clicked(ctx)
ui.set_text("trend_note","今日 1,180 kWh ↑2.1%")
ui.set_text("trend_chart","今日负荷")
end

function on_alarm_btn_clicked(ctx)
ui.set_text("trip_note","⚠ 2 号配电柜负载偏高")
end

function on_dev_hvac_clicked(ctx)
ui.device_state("dev_hvac","run")
ui.set_text("trip_note","暖通机组启动中")
end

function on_set_slider_value_changed(ctx)
ui.set_value("set_bar",ui.get_value("set_slider"))
ui.set_text("set_slider_label","目标节电 " .. tostring(ui.get_value("set_slider")) .. "%")
end

function on_set_dropdown_value_changed(ctx)
ui.set_text("save_hint","● 已选策略待保存")
end

function on_nav_main_from_detail_clicked(ctx)
ui.navigate("Main")
end

function on_nav_main_from_trend_clicked(ctx)
ui.navigate("Main")
end

function on_nav_main_from_settings_clicked(ctx)
ui.navigate("Main")
end

-- === AI-GENERATED END ===
