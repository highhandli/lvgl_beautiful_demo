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
function on_btn_go_run_clicked(ctx)
ui.navigate("Run", "move_left", 260)
end

function on_btn_go_param_clicked(ctx)
ui.navigate("Param", "move_left", 260)
end

function on_mute_main_clicked(ctx)
state.set("mute", 1)
ui.set_text("alarm_hint", "● 已静音 · 02:00 内不再鸣响")
ui.set_state("alarm_blk", "checked", false)
end

function on_btn_start_clicked(ctx)
ui.device_state("pump_run", "starting")
ui.set_text("run_state", "● 启动中")
ui.set_text("occl_val", "自检中")
ui.every(800, "pump_confirm")
end

function on_btn_pause_clicked(ctx)
ui.device_state("pump_run", "pausing")
ui.set_text("run_state", "▲ 暂停中")
ui.every(700, "pause_confirm")
end

function on_btn_stop_clicked(ctx)
ui.device_state("pump_run", "stopping")
ui.set_text("run_state", "■ 停止中")
ui.every(700, "stop_confirm")
end

function on_btn_reset_clicked(ctx)
ui.device_state("pump_run", "resetting")
ui.set_text("run_state", "◆ 复位中")
ui.every(600, "reset_confirm")
end

function on_btn_back_main_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_btn_back_run_clicked(ctx)
ui.navigate("Run", "move_right", 260)
end

function on_rate_slider_value_changed(ctx)
ui.set_text("rate_val", tostring(ui.get_value("rate_slider")) .. " mL/h")

end

function on_up_limit_spinbox_value_changed(ctx)
ui.set_text("limit_hint", "上限 " .. tostring(ui.get_value("up_limit_spinbox")) .. " mL/h")
end

function on_btn_save_clicked(ctx)
ui.set_text("save_hint", "✓ 参数已写入 · 上限 " .. tostring(ui.get_value("up_limit_spinbox")) .. " mL/h")
ui.device_state("pump_param", "run")
end

function on_occl_switch_value_changed(ctx)
state.set("occl_guard", ui.get_value("occl_switch"))
end

function on_air_switch_value_changed(ctx)
state.set("air_guard", ui.get_value("air_switch"))
end

function on_btn_default_clicked(ctx)
ui.set_value("up_limit_spinbox", 120)
ui.set_text("limit_hint", "上限 120 mL/h")
ui.set_text("save_hint", "◇ 已恢复默认阈值")
end

function on_btn_start_param_clicked(ctx)
ui.device_state("pump_param", "starting")
ui.set_text("save_hint", "● 启动中 · 请确认管路")
ui.every(800, "param_confirm")
end

function on_btn_stop_param_clicked(ctx)
ui.device_state("pump_param", "stop")
ui.set_text("save_hint", "○ 已停止输注")
end

function on_btn_reset_param_clicked(ctx)
ui.device_state("pump_param", "reset")
ui.set_text("save_hint", "◇ 已复位 · 等待启动")
end

function on_nav_run2_clicked(ctx)
ui.device_state("pump_1", "run")
end

function on_nav_param_clicked(ctx)
ui.navigate("Param")
end

function on_btn_go_param2_clicked(ctx)
ui.navigate("Param")
end

function on_btn_back_main2_clicked(ctx)
ui.navigate("Main")
end

function param_confirm(ctx)
-- auto-stub: referenced by ui.every but never defined
end

function pause_confirm(ctx)
-- auto-stub: referenced by ui.every but never defined
end

function pump_confirm(ctx)
-- auto-stub: referenced by ui.every but never defined
end

function reset_confirm(ctx)
-- auto-stub: referenced by ui.every but never defined
end

function stop_confirm(ctx)
-- auto-stub: referenced by ui.every but never defined
end

function on_pump_1_long_pressed(ctx)
ui.device_state("pump_1","stop")
end

function on_pump_run_long_pressed(ctx)
ui.device_state("pump_run","stop")
end

function on_pump_param_long_pressed(ctx)
ui.device_state("pump_param","stop")
end

function on_pump_1_clicked(ctx)
ui.device_state("pump_1","run")
end

function on_pump_run_clicked(ctx)
ui.device_state("pump_run","run")
end

function on_pump_param_clicked(ctx)
ui.device_state("pump_param","run")
end

-- === AI-GENERATED END ===
