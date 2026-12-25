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
ui.navigate("Control", "fade", 240)
end

function on_nav_energy_clicked(ctx)
ui.navigate("Energy", "fade", 240)
end

function on_nav_settings_clicked(ctx)
ui.navigate("Settings", "fade", 240)
end

function on_btn_back_control_clicked(ctx)
ui.navigate("Drive", "fade", 240)
end

function on_btn_back_energy_clicked(ctx)
ui.navigate("Drive", "fade", 240)
end

function on_btn_settings_back_clicked(ctx)
ui.navigate("Drive", "fade", 240)
end

function on_btn_ctl_drive_clicked(ctx)
ui.navigate("Drive")
end

function on_btn_ctl_energy_clicked(ctx)
ui.navigate("Energy")
end

function on_btn_ctl_settings_clicked(ctx)
ui.navigate("Settings")
end

function on_btn_ctl_home_clicked(ctx)
ui.navigate("Drive")
end

function on_btn_eng_drive_clicked(ctx)
ui.navigate("Drive")
end

function on_btn_eng_control_clicked(ctx)
ui.navigate("Control")
end

function on_btn_eng_settings_clicked(ctx)
ui.navigate("Settings")
end

function on_btn_eng_home_clicked(ctx)
ui.navigate("Drive")
end

function on_btn_set_drive_clicked(ctx)
ui.navigate("Drive")
end

function on_btn_set_control_clicked(ctx)
ui.navigate("Control")
end

function on_cabin_vent_long_pressed(ctx)
ui.device_state("cabin_vent","stop")
end

function on_cabin_fan_long_pressed(ctx)
ui.device_state("cabin_fan","stop")
ui.device_state("ctrl_fan","stop")
end

function on_cabin_ahu_long_pressed(ctx)
ui.device_state("cabin_ahu","stop")
ui.device_state("ctrl_ahu","stop")
end

function on_ctrl_fan_long_pressed(ctx)
ui.device_state("ctrl_fan","stop")
ui.device_state("cabin_fan","stop")
end

function on_ctrl_ahu_long_pressed(ctx)
ui.device_state("ctrl_ahu","stop")
ui.device_state("cabin_ahu","stop")
end

function on_cabin_ahu_clicked(ctx)
ui.device_toggle("cabin_ahu")
ui.device_toggle("ctrl_ahu")
end

function on_cabin_fan_clicked(ctx)
ui.device_toggle("cabin_fan")
ui.device_toggle("ctrl_fan")
end

function on_cabin_vent_clicked(ctx)
ui.device_toggle("cabin_vent")
end

function on_ctrl_ahu_clicked(ctx)
ui.device_toggle("ctrl_ahu")
ui.device_toggle("cabin_ahu")
end

function on_ctrl_fan_clicked(ctx)
ui.device_toggle("ctrl_fan")
ui.device_toggle("cabin_fan")
end

-- === AI-GENERATED END ===


function on_btn_cabin_start_clicked(ctx)
ui.device_state("ctrl_ahu","run")
ui.device_state("cabin_ahu","run")
end

function on_btn_cabin_stop_clicked(ctx)
ui.device_state("ctrl_ahu","stop")
ui.device_state("cabin_ahu","stop")
end

function on_btn_cabin_reset_clicked(ctx)
ui.device_state("ctrl_ahu","reset")
ui.device_state("cabin_ahu","reset")
end

function on_btn_fan_start_clicked(ctx)
ui.device_state("ctrl_fan","run")
ui.device_state("cabin_fan","run")
end

function on_btn_fan_stop_clicked(ctx)
ui.device_state("ctrl_fan","stop")
ui.device_state("cabin_fan","stop")
end

function on_btn_fan_reset_clicked(ctx)
ui.device_state("ctrl_fan","reset")
ui.device_state("cabin_fan","reset")
end

function on_btn_save_settings_clicked(ctx)
ui.toast("保存设置 · 已执行")
end

function on_btn_factory_clicked(ctx)
ui.toast("长按恢复出厂 · 已复位")
end
