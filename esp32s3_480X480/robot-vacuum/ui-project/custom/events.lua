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
function on_btn_nav_log_clicked(ctx)
function on_btn_nav_log_clicked(ctx)
    ui.navigate("CleanLog", "move_left", 260)
end
end

function on_btn_nav_settings_clicked(ctx)
function on_btn_nav_settings_clicked(ctx)
    ui.navigate("Settings", "move_left", 260)
end
end

function on_btn_home_map_clicked(ctx)
function on_btn_home_map_clicked(ctx)
    ui.navigate("CleanMap", "move_left", 260)
end
end

function on_btn_home_device_clicked(ctx)
function on_btn_home_device_clicked(ctx)
    ui.navigate("Device", "move_left", 260)
end
end

function on_btn_home_dock_clicked(ctx)
function on_btn_home_dock_clicked(ctx)
    ui.set_text("home_state", "● 回充中")
    ui.set_text("home_hint", "正在返回充电座 · 剩余约 40 秒")
    ui.device_state("vac_robot", "stop")
    state.set("vac", "stop")
end
end

function on_btn_home_start_clicked(ctx)
function on_btn_home_start_clicked(ctx)
    ui.set_text("home_state", "● 清扫中")
    ui.set_text("home_hint", "正在清扫 · 主刷转速 1200 rpm")
    ui.device_state("vac_robot", "run")
    state.set("vac", "run")
end
end

function on_btn_map_back_clicked(ctx)
function on_btn_map_back_clicked(ctx)
    ui.navigate("Main", "move_right", 260)
end
end

function on_btn_device_back_clicked(ctx)
function on_btn_device_back_clicked(ctx)
    ui.navigate("Main", "move_right", 260)
end
end

function on_btn_log_back_clicked(ctx)
function on_btn_log_back_clicked(ctx)
    ui.navigate("Main", "move_right", 260)
end
end

function on_btn_set_back_clicked(ctx)
function on_btn_set_back_clicked(ctx)
    ui.navigate("Main", "move_right", 260)
end
end

function on_mode_roller_value_changed(ctx)
if ctx.value == 0 then
ui.set_series("map_chart", "56,45,25,16,8,5,5,6,28,39")
elseif ctx.value == 1 then
ui.set_series("map_chart", "76,46,22,5,5,19,52,67,72,58")
elseif ctx.value == 2 then
ui.set_series("map_chart", "53,31,25,38,68,67,45,19,20,41")
end
function on_mode_roller_value_changed(ctx)
    ui.set_text("mode_label", "当前模式已切换")
end
end

function on_suck_slider_value_changed(ctx)
function on_suck_slider_value_changed(ctx)
    ui.set_text("suck_label", "吸力档位 " .. tostring(ui.get_value("suck_slider")) .. " / 100")
    ui.set_value("suck_bar", ui.get_value("suck_slider"))
end
end

function on_btn_map_start_clicked(ctx)
    ui.set_text("map_state", "● 执行中")
    ui.set_text("map_hint", "正在清扫 · 已完成 2 / 3 房间")
    state.set("vac", "run")
end
end

function on_btn_map_pause_clicked(ctx)
function on_btn_map_pause_clicked(ctx)
    ui.set_text("map_state", "● 已暂停")
    ui.set_text("map_hint", "任务已暂停 · 点击继续清扫")
    state.set("vac", "pause")
end
end

function on_btn_map_nav_dev_clicked(ctx)
function on_btn_map_nav_dev_clicked(ctx)
    ui.navigate("Device", "move_left", 260)
end
end

function on_btn_dev_start_clicked(ctx)
function on_btn_dev_start_clicked(ctx)
    ui.set_text("dev_state", "● 启动中")
    ui.device_state("vac_robot2", "starting")
    state.set("vac2", "run")
    ui.every(900, "dev_run_confirm")
end
end

function on_btn_dev_stop_clicked(ctx)
function on_btn_dev_stop_clicked(ctx)
    ui.set_text("dev_state", "● 停止中")
    ui.set_text("dev_hint", "正在停机 · 主刷降速中")
    ui.device_state("vac_robot2", "stopping")
    state.set("vac2", "stop")
    ui.every(900, "dev_stop_confirm")
end
end

function on_btn_dev_reset_clicked(ctx)
function on_btn_dev_reset_clicked(ctx)
    ui.set_text("dev_state", "● 复位中")
    ui.set_text("dev_hint", "设备复位 · 清除卡困标记")
    ui.device_state("vac_robot2", "resetting")
    ui.every(900, "dev_reset_confirm")
end
end

function on_btn_dev_estop_clicked(ctx)
function on_btn_dev_estop_clicked(ctx)
    ui.set_text("dev_state", "● 急停")
    ui.set_text("dev_hint", "⚠ 已急停 · 长按复位解除")
    ui.device_state("vac_robot2", "fault")
    state.set("vac2", "fault")
end
end

function on_dev_fan_slider_value_changed(ctx)
function on_dev_fan_slider_value_changed(ctx)
    ui.set_text("dev_fan_label", "风机档位 " .. tostring(ui.get_value("dev_fan_slider")) .. " %")
    ui.set_value("dev_fan_bar", ui.get_value("dev_fan_slider"))
end
end

function on_log_filter_dropdown_value_changed(ctx)
function on_log_filter_dropdown_value_changed(ctx)
    ui.set_text("log_hint", "已切换视图 · 共 7 条记录")
end
end

function on_log_switch_value_changed(ctx)
function on_log_switch_value_changed(ctx)
    ui.set_text("log_hint", "仅看异常记录已切换")
end
end

function on_btn_log_export_clicked(ctx)
function on_btn_log_export_clicked(ctx)
    ui.set_text("log_hint", "✓ 清扫记录已生成 · 待同步至手机")
end
end

function on_set_wifi_switch_value_changed(ctx)
function on_set_wifi_switch_value_changed(ctx)
    ui.set_text("set_wifi_label", "家庭 Wi-Fi · 已切换")
end
end

function on_set_child_switch_value_changed(ctx)
function on_set_child_switch_value_changed(ctx)
    ui.set_text("set_child_label", "童锁 · 已切换")
end
end

function on_set_volume_slider_value_changed(ctx)
function on_set_volume_slider_value_changed(ctx)
    ui.set_text("set_volume_label", "提示音音量 " .. tostring(ui.get_value("set_volume_slider")) .. " %")
    ui.set_value("set_volume_bar", ui.get_value("set_volume_slider"))
end
end

function on_set_plan_dropdown_value_changed(ctx)
function on_set_plan_dropdown_value_changed(ctx)
    ui.set_text("set_plan_label", "时段 · 已选择")
end
end

function on_btn_set_restore_clicked(ctx)
function on_btn_set_restore_clicked(ctx)
    ui.set_text("set_tip", "长按下方红色按钮方可恢复出厂")
end
end

function on_btn_set_restore_long_pressed(ctx)
function on_btn_set_restore_long_pressed(ctx)
    ui.set_text("set_tip", "✓ 已恢复出厂配置 · 请重新配网")
end
end

function dev_run_confirm(ctx)
function dev_run_confirm(ctx)
    ui.cancel("dev_run_confirm")
    ui.set_text("dev_state", "● 运行中")
    ui.set_text("dev_hint", "主刷 1200 rpm · 尘盒 68%")
    ui.device_state("vac_robot2", "run")
end
end

function dev_stop_confirm(ctx)
function dev_stop_confirm(ctx)
    ui.cancel("dev_stop_confirm")
    ui.set_text("dev_state", "● 已停止")
    ui.set_text("dev_hint", "已停机 · 停靠充电座")
    ui.device_state("vac_robot2", "stop")
end
end

function dev_reset_confirm(ctx)
function dev_reset_confirm(ctx)
    ui.cancel("dev_reset_confirm")
    ui.set_text("dev_state", "● 待机")
    ui.set_text("dev_hint", "复位完成 · 等待任务下发")
    ui.device_state("vac_robot2", "stopped")
end
end

function on_vac_robot_long_pressed(ctx)
ui.device_state("vac_robot","stop")
end

function on_vac_robot2_long_pressed(ctx)
ui.device_state("vac_robot2","stop")
end

function on_vac_robot_clicked(ctx)
ui.device_toggle("vac_robot")
end

function on_vac_robot2_clicked(ctx)
ui.device_toggle("vac_robot2")
end

-- === AI-GENERATED END ===
