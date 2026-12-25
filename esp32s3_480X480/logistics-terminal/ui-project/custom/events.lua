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

function on_nav_scan_clicked(ctx)
ui.navigate("Scan", "move_left", 260)
end

function on_nav_alarm_clicked(ctx)
ui.navigate("Alarm", "move_left", 260)
end

function on_nav_settings_clicked(ctx)
ui.navigate("Settings", "move_left", 260)
end

function on_btn_control_back_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_btn_scan_back_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_btn_alarm_back_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_btn_settings_back_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_btn_agv_start_clicked(ctx)
ui.device_state("agv_c2", "running")
end

function on_btn_agv_stop_clicked(ctx)
ui.device_state("agv_c2", "stopped")
end

function on_btn_agv_reset_clicked(ctx)
ui.device_state("agv_c2", "reset")
end

function on_btn_conveyor_start_clicked(ctx)
ui.device_state("conveyor_c", "running")
end

function on_btn_conveyor_stop_clicked(ctx)
ui.device_state("conveyor_c", "stopped")
end

function on_btn_conveyor_reset_clicked(ctx)
ui.device_state("conveyor_c", "reset")
end

function on_btn_arm_start_clicked(ctx)
ui.device_state("robot_arm_c", "running")
end

function on_btn_arm_stop_clicked(ctx)
ui.device_state("robot_arm_c", "stopped")
end

function on_btn_arm_reset_clicked(ctx)
ui.device_state("robot_arm_c", "reset")
end

function on_speed_slider_value_changed(ctx)
ui.set_text("speed_value", tostring(ui.get_value("speed_slider")) .. " %")
end

function on_btn_scan_next_clicked(ctx)
ui.set_text("scan_count", "已扫 12 件 · 待扫 1 件")
end

function on_btn_scan_submit_clicked(ctx)
ui.set_text("scan_hint", "✓ 已提交至 WMS")
end

function on_btn_save_clicked(ctx)
ui.set_text("save_hint", "✓ 参数已保存")
end

function on_robot_arm_c_long_pressed(ctx)
ui.device_state("robot_arm_c","stop")
end

function on_conveyor_c_long_pressed(ctx)
ui.device_state("conveyor_c","stop")
end

function on_agv_c2_long_pressed(ctx)
ui.device_state("agv_c2","stop")
end

function on_jam_detect_main_long_pressed(ctx)
ui.device_state("jam_detect_main","stop")
end

function on_robot_arm_main_long_pressed(ctx)
ui.device_state("robot_arm_main","stop")
end

function on_conveyor_main_long_pressed(ctx)
ui.device_state("conveyor_main","stop")
end

function on_agv_main_long_pressed(ctx)
ui.device_state("agv_main","stop")
end

function on_agv_main_clicked(ctx)
ui.device_toggle("agv_main")
end

function on_conveyor_main_clicked(ctx)
ui.device_toggle("conveyor_main")
end

function on_robot_arm_main_clicked(ctx)
ui.device_toggle("robot_arm_main")
end

function on_agv_c2_clicked(ctx)
ui.device_toggle("agv_c2")
end

function on_conveyor_c_clicked(ctx)
ui.device_toggle("conveyor_c")
end

function on_robot_arm_c_clicked(ctx)
ui.device_toggle("robot_arm_c")
end

-- === AI-GENERATED END ===


function on_btn_alarm_confirm_clicked(ctx)
ui.toast("✓ 确认处理 · 已执行")
end

function on_btn_alarm_ignore_clicked(ctx)
ui.toast("○ 忽略 · 已执行")
end
