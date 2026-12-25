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
function on_light_switch_value_changed(ctx)
ui.set_text("light_state", "补光灯 — " .. tostring(ui.get_value("light_switch")) .. "%")
ui.set_value("light_bar", ui.get_value("light_switch"))
end

function on_mist_switch_value_changed(ctx)
ui.set_text("mist_state", "湿帘 — " .. tostring(ui.get_value("mist_switch")) .. "%")
ui.set_value("mist_bar", ui.get_value("mist_switch"))
end

function on_auto_switch_value_changed(ctx)
if ui.get_value("auto_switch") > 50 then
  ui.set_text("auto_state", "自动联动 — 已开启")
else
  ui.set_text("auto_state", "自动联动 — 已关闭")
end
end

function on_temp_target_value_changed(ctx)
ui.set_text("temp_target_label", "目标温度 " .. tostring(ui.get_value("temp_target")) .. " ℃")

end

function on_btn_export_clicked(ctx)
log.info("导出昼夜曲线数据")
ui.set_text("trend_hint", "数据已导出 ✓")
end

function on_btn_alarm_confirm_clicked(ctx)
ui.set_text("alarm_kpi_handle", "未处理 1 项")
ui.set_text("alarm_row_1", "✓ 高温告警 已确认处理")
ui.set_state("alarm_led_1", "checked", false)
end

function on_btn_alarm_mute_clicked(ctx)
ui.set_text("alarm_mute_label", "警报静音 15 分钟")
end

function on_btn_clear_alarm_long_pressed(ctx)
ui.set_text("alarm_kpi_handle", "未处理 0 项")
ui.set_state("alarm_led_1", "checked", false)
ui.set_state("alarm_led_2", "checked", false)
end

function on_btn_save_settings_clicked(ctx)
log.info("参数已保存")
ui.set_text("settings_hint", "参数已保存 ✓")
end

function on_vent_dropdown_value_changed(ctx)
ui.set_text("vent_label", "通风档位 " .. ui.get_text("vent_dropdown"))
end

function on_roller_theme_value_changed(ctx)
ui.set_text("theme_label", "界面亮度调节")
end

function on_btn_to_ctrl_clicked(ctx)
ui.navigate("Control")
end

function on_btn_to_trend_clicked(ctx)
ui.navigate("Trend")
end

function on_btn_to_alarm_clicked(ctx)
ui.navigate("Alarm")
end

function on_btn_to_settings_clicked(ctx)
ui.navigate("Settings")
end

function on_ctrl_back_clicked(ctx)
ui.navigate("Main")
end

function on_trend_back_clicked(ctx)
ui.navigate("Main")
end

function on_alarm_back_clicked(ctx)
ui.navigate("Main")
end

function on_set_back_clicked(ctx)
ui.navigate("Main")
end

function on_dev_fan_long_pressed(ctx)
ui.device_state("dev_fan","stop")
end

function on_dev_winch_long_pressed(ctx)
ui.device_state("dev_winch","stop")
end

function on_dev_winch_clicked(ctx)
ui.device_toggle("dev_winch")
end

function on_dev_fan_clicked(ctx)
ui.device_toggle("dev_fan")
end


function on_winch_open_clicked(ctx)
ui.device_state("dev_winch","run")
ui.set_text("winch_state","● 卷帘展开中")
end

function on_winch_close_clicked(ctx)
ui.device_state("dev_winch","run")
ui.set_text("winch_state","● 卷帘收拢中")
end

function on_fan_start_clicked(ctx)
ui.device_state("dev_fan","run")
ui.set_text("fan_state","● 运行中 · 620 m³/h")
end

function on_fan_stop_clicked(ctx)
ui.device_state("dev_fan","stop")
ui.set_text("fan_state","● 已停止")
end

function on_fan_reset_clicked(ctx)
ui.device_state("dev_fan","reset")
ui.set_text("fan_state","● 已复位待命")
end

function on_valve_open_clicked(ctx)
ui.set_text("valve_state","● 开启 · 压力 0.2 bar")
end

function on_valve_close_clicked(ctx)
ui.set_text("valve_state","● 关闭 · 压力 0.2 bar")
end

-- === AI-GENERATED END ===
