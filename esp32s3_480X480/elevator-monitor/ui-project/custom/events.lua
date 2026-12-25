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
function on_btn_call_up_clicked(ctx)
ui.set_text("call_state","↑ 上行召梯已登记")
ui.set_state("led_call","checked",true)
ui.device_state("car_dev","starting")
ui.every(1800,"car_run_finish")
end

function on_btn_call_down_clicked(ctx)
ui.set_text("call_state","↓ 下行召梯已登记")
ui.set_state("led_call","checked",true)
ui.device_state("car_dev","starting")
ui.every(1800,"car_run_finish")
end

function car_run_finish(ctx)
ui.device_state("car_dev","running")
ui.set_text("car_dev_state","● 运行中")
ui.cancel("car_run_finish")
end

function on_btn_trap_alarm_long_pressed(ctx)
ui.set_text("car_dev_state","⚠ 困人报警已上报")
ui.device_state("car_dev","fault")
ui.set_text("safe_hint","已通知值班人员 · 请保持冷静")
end

function on_btn_trap_alarm_clicked(ctx)
ui.set_text("safe_hint","⚠ 长按 1 秒确认困人报警")
end

function on_btn_go_floor_clicked(ctx)
ui.navigate("CarPanel","slide_left",260)
end

function on_nav_alarm_clicked(ctx)
ui.navigate("AlarmCenter","slide_left",260)
end

function on_nav_maint_clicked(ctx)
ui.navigate("MaintMode","slide_left",260)
end

function on_nav_log_clicked(ctx)
ui.navigate("RunLog","slide_left",260)
end

function on_nav_floor_clicked(ctx)
ui.navigate("CarPanel","slide_left",260)
end

function on_btn_car_up_clicked(ctx)
ui.set_text("car_floor","07")
ui.set_text("car_dir","▲ 上行")
ui.device_state("car_dev_2","run")
end

function on_btn_car_down_clicked(ctx)
ui.set_text("car_floor","03")
ui.set_text("car_dir","▼ 下行")
ui.device_state("car_dev_2","run")
end

function on_btn_car_stop_clicked(ctx)
ui.set_text("car_dir","■ 暂停 · 开门待客")
ui.device_state("car_dev_2","pause")
end

function on_btn_car_reset_clicked(ctx)
ui.device_state("car_dev_2","reset")
ui.set_text("car_dir","◇ 已复位待命")
ui.set_text("car_floor","01")
end

function on_btn_car_back_clicked(ctx)
ui.navigate("Main","slide_right",260)
end

function on_btn_car_alarm_clicked(ctx)
ui.navigate("AlarmCenter","slide_left",260)
end

function on_btn_car_maint_clicked(ctx)
ui.navigate("MaintMode","slide_left",260)
end

function on_btn_maint_start_clicked(ctx)
ui.set_text("maint_state","◆ 维保模式 · 检修运行中")
ui.device_state("maint_dev","pause")
ui.set_text("maint_hint","厅外召已屏蔽，仅轿厢可操作")
end

function on_btn_maint_stop_clicked(ctx)
ui.set_text("maint_state","◇ 维保模式已退出")
ui.device_state("maint_dev","reset")
ui.set_text("maint_hint","召梯恢复正常")
end

function on_maint_switch_value_changed(ctx)
if ui.get_checked("maint_switch") == true then
    ui.set_text("maint_state","◆ 维保模式已启用")
    ui.set_text("maint_hint","厅外召已屏蔽，仅轿厢可操作")
else
    ui.set_text("maint_state","◇ 维保模式已关闭")
    ui.set_text("maint_hint","召梯恢复正常")
end
end

function on_btn_maint_back_clicked(ctx)
ui.navigate("Main","slide_right",260)
end

function on_btn_maint_car_clicked(ctx)
ui.navigate("CarPanel","slide_left",260)
end

function on_btn_maint_log_clicked(ctx)
ui.navigate("RunLog","slide_left",260)
end

function on_btn_alarm_confirm_clicked(ctx)
ui.set_text("alarm_kpi","未处理 0 条")
ui.set_text("alarm_row_top","✓ 困人报警 · 已确认 · 值班人员 A")
ui.set_text("alarm_state","● 全部告警已确认")
end

function on_btn_alarm_ignore_clicked(ctx)
ui.set_text("alarm_row_top","○ 困人报警 · 已挂起待复查")
end

function on_btn_alarm_back_clicked(ctx)
ui.navigate("Main","slide_right",260)
end

function on_btn_alarm_car_clicked(ctx)
ui.navigate("CarPanel","slide_left",260)
end

function on_btn_alarm_maint_clicked(ctx)
ui.navigate("MaintMode","slide_left",260)
end

function on_filter_dropdown_value_changed(ctx)
if ctx.value == 0 then
ui.set_series("log_chart", "70,49,31,18,13,5,5,11,27,45")
elseif ctx.value == 1 then
ui.set_series("log_chart", "57,70,57,48,20,6,11,30,50,67")
elseif ctx.value == 2 then
ui.set_series("log_chart", "54,58,26,8,5,31,57,55,22,5")
end
ui.set_text("log_filter_hint","筛选 " .. tostring(ui.get_text("filter_dropdown")) .. " · 共 12 条")
end

function on_btn_log_export_clicked(ctx)
ui.set_text("log_filter_hint","✓ 运行记录已导出 12 条")
end

function on_btn_log_alarm_clicked(ctx)
ui.navigate("AlarmCenter","slide_left",260)
end

function on_btn_log_back_clicked(ctx)
ui.navigate("Main","slide_right",260)
end

function on_btn_log_car_clicked(ctx)
ui.navigate("CarPanel","slide_left",260)
end

function on_btn_log_maint_clicked(ctx)
ui.navigate("MaintMode","slide_left",260)
end

function on_car_dev_long_pressed(ctx)
ui.device_state("car_dev","stop")
end

function on_car_dev_2_long_pressed(ctx)
ui.device_state("car_dev_2","stop")
end

function on_maint_dev_long_pressed(ctx)
ui.device_state("maint_dev","stop")
end

function on_car_dev_clicked(ctx)
ui.device_toggle("car_dev")
end

function on_car_dev_2_clicked(ctx)
ui.device_toggle("car_dev_2")
end

function on_maint_dev_clicked(ctx)
ui.device_toggle("maint_dev")
end

-- === AI-GENERATED END ===


function on_btn_door_keep_clicked(ctx)
ui.device_state("car_dev_2","run")
ui.toast("保持开门 · 已启动")
end

function on_btn_door_close_clicked(ctx)
ui.device_state("car_dev_2","stop")
ui.toast("关门运行 · 已停止")
end
