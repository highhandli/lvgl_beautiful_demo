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
function on_nav_infusion_clicked(ctx)
ui.navigate("Infusion","move_left",260)
end

function on_nav_vent_clicked(ctx)
ui.navigate("Ventilator","move_left",260)
end

function on_nav_alarm_clicked(ctx)
ui.navigate("Alarm","move_left",260)
end

function on_nav_settings_clicked(ctx)
ui.navigate("Settings","move_left",260)
end

function on_back_infusion_clicked(ctx)
ui.navigate("Main","move_right",260)
end

function on_back_vent_clicked(ctx)
ui.navigate("Main","move_right",260)
end

function on_back_alarm_clicked(ctx)
ui.navigate("Main","move_right",260)
end

function on_back_settings_clicked(ctx)
ui.navigate("Main","move_right",260)
end

function on_limit_spin_clicked(ctx)
-- dead binding stub
end

function on_vent_icon_long_pressed(ctx)
ui.device_state("vent_icon","stop")
end

function on_pump_icon_long_pressed(ctx)
ui.device_state("pump_icon","stop")
end

function on_pump_main_long_pressed(ctx)
ui.device_state("pump_main","stop")
end

function on_vent_main_long_pressed(ctx)
ui.device_state("vent_main","stop")
end

function on_pump_icon_clicked(ctx)
ui.device_toggle("pump_icon")
end

function on_vent_icon_clicked(ctx)
ui.device_toggle("vent_icon")
end

function on_pump_main_clicked(ctx)
ui.device_toggle("pump_main")
end

function on_vent_main_clicked(ctx)
ui.device_toggle("vent_main")
end


function on_pump_reset_clicked(ctx)
ui.device_state("pump_main","reset")
end

function on_vent_reset_clicked(ctx)
ui.device_state("vent_main","reset")
end

-- === AI-GENERATED END ===
