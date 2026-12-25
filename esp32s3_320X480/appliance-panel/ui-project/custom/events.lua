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
function on_btn_brew_clicked(ctx)
ui.device_state("coffee_maker", "starting")
ui.set_text("brew_state", "● 冲煮中 · 98°C")
ui.every(1500, "brew_done")
end

function on_btn_stop_coffee_clicked(ctx)
ui.device_state("coffee_maker", "stopping")
ui.set_text("brew_state", "● 已停止")
ui.every(800, "brew_stop_done")
end

function on_btn_reset_coffee_clicked(ctx)
ui.device_state("coffee_maker", "resetting")
ui.set_text("brew_state", "○ 复位中")
ui.every(800, "brew_reset_done")
end

function on_brew_temp_value_changed(ctx)
ui.set_text("temp_read", "目标 " .. tostring(ui.get_value("brew_temp")) .. " ℃")

end

function on_brew_level_value_changed(ctx)
ui.device_level("coffee_maker", ui.get_value("brew_level"))
ui.set_text("level_read", "浓度档位 " .. tostring(ui.get_value("brew_level")))
end

function on_btn_washer_start_clicked(ctx)
ui.device_state("washing_machine", "starting")
ui.set_text("wash_state", "● 洗涤中")
ui.every(2000, "washer_running")
end

function on_btn_washer_stop_clicked(ctx)
ui.device_state("washing_machine", "stopping")
ui.set_text("wash_state", "○ 已暂停")
ui.every(800, "washer_stop_done")
end

function on_btn_washer_reset_clicked(ctx)
ui.device_state("washing_machine", "resetting")
ui.set_value("wash_bar", 0)
ui.set_text("wash_pct", "已完成 0%")
ui.set_text("wash_state", "○ 已复位")
ui.every(800, "washer_reset_done")
end

function on_program_roller_value_changed(ctx)
ui.set_text("program_read", "已选程序 " .. tostring(ui.get_value("program_roller")))
end

function on_btn_air_on_clicked(ctx)
ui.device_state("air_purifier", "starting")
ui.set_text("air_state", "● 净化中 · 22")
ui.every(1200, "air_running")
end

function on_btn_air_off_clicked(ctx)
ui.device_state("air_purifier", "stopping")
ui.set_text("air_state", "○ 已关闭")
ui.every(800, "air_stop_done")
end

function on_btn_air_reset_clicked(ctx)
ui.device_state("air_purifier", "resetting")
ui.set_value("pm_bar", 0)
ui.set_text("air_state", "○ 计数复位")
ui.every(800, "air_reset_done")
end

function on_air_fan_value_changed(ctx)
ui.device_level("air_purifier", ui.get_value("air_fan"))
ui.set_text("air_fan_read", "风速 " .. tostring(ui.get_value("air_fan")) .. " 档")
end

function on_auto_switch_value_changed(ctx)
if ui.get_value("auto_switch") then
    ui.set_text("auto_hint", "● 自动模式 · 按空气联动")
else
    ui.set_text("auto_hint", "○ 手动模式")
end
end

function on_screen_slider_value_changed(ctx)
ui.set_text("screen_read", "亮度 " .. tostring(ui.get_value("screen_slider")) .. " %")
end

function on_btn_reset_all_long_pressed(ctx)
ui.set_text("sys_hint", "⚠ 已恢复出厂 · 重启中")
ui.device_state("coffee_maker", "reset")
ui.device_state("washing_machine", "reset")
ui.device_state("air_purifier", "reset")
end

function on_nav_coffee_clicked(ctx)
ui.navigate("Coffee", "move_left", 240)
end

function on_nav_wash_clicked(ctx)
ui.navigate("Wash", "move_left", 240)
end

function on_nav_air_clicked(ctx)
ui.navigate("Air", "move_left", 240)
end

function on_nav_setting_clicked(ctx)
ui.navigate("Settings", "move_left", 240)
end

function on_btn_scene_morning_clicked(ctx)
ui.set_text("online_label", "● 晨间场景")
ui.navigate("Coffee", "move_left", 240)
end

function on_btn_scene_clean_clicked(ctx)
ui.set_text("online_label", "● 洁净场景")
ui.navigate("Wash", "move_left", 240)
end

function on_btn_to_setting_clicked(ctx)
ui.navigate("Settings", "move_left", 240)
end

function on_btn_to_air_clicked(ctx)
ui.navigate("Air", "move_left", 240)
end

function on_btn_back_coffee_clicked(ctx)
ui.navigate("Main")
end

function on_nav_c_main_clicked(ctx)
ui.navigate("Main")
end

function on_nav_c_wash_clicked(ctx)
ui.navigate("Wash")
end

function on_nav_c_air_clicked(ctx)
ui.navigate("Air")
end

function on_nav_c_set_clicked(ctx)
ui.navigate("Settings")
end

function on_btn_back_wash_clicked(ctx)
ui.navigate("Main")
end

function on_nav_w_main_clicked(ctx)
ui.navigate("Main")
end

function on_nav_w_coffee_clicked(ctx)
ui.navigate("Coffee")
end

function on_nav_w_air_clicked(ctx)
ui.navigate("Air")
end

function on_nav_w_set_clicked(ctx)
ui.navigate("Settings")
end

function on_btn_back_air_clicked(ctx)
ui.navigate("Main")
end

function on_nav_a_main_clicked(ctx)
ui.navigate("Main")
end

function on_nav_a_coffee_clicked(ctx)
ui.navigate("Coffee")
end

function on_nav_a_wash_clicked(ctx)
ui.navigate("Wash")
end

function on_nav_a_set_clicked(ctx)
ui.navigate("Settings")
end

function brew_done(ctx)
-- auto-stub: referenced by ui.every but never defined
end

function brew_reset_done(ctx)
-- auto-stub: referenced by ui.every but never defined
end

function brew_stop_done(ctx)
-- auto-stub: referenced by ui.every but never defined
end

function washer_reset_done(ctx)
-- auto-stub: referenced by ui.every but never defined
end

function washer_running(ctx)
-- auto-stub: referenced by ui.every but never defined
end

function washer_stop_done(ctx)
-- auto-stub: referenced by ui.every but never defined
end

function on_air_purifier_long_pressed(ctx)
ui.device_state("air_purifier","stop")
end

function on_washing_machine_long_pressed(ctx)
ui.device_state("washing_machine","stop")
end

function on_coffee_maker_long_pressed(ctx)
ui.device_state("coffee_maker","stop")
end

function on_coffee_maker_2_long_pressed(ctx)
ui.device_state("coffee_maker_2","stop")
end

function on_washing_machine_2_long_pressed(ctx)
ui.device_state("washing_machine_2","stop")
end

function on_air_purifier_2_long_pressed(ctx)
ui.device_state("air_purifier_2","stop")
end

-- === AI-GENERATED END ===
