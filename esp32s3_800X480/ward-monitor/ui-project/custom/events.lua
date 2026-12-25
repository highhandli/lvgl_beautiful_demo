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
function on_nav_patients_clicked(ctx)
ui.navigate("Patients", "move_left", 260)
end

function on_nav_orders_clicked(ctx)
ui.navigate("Orders", "move_left", 260)
end

function on_nav_devices_clicked(ctx)
ui.navigate("Devices", "move_left", 260)
end

function on_nav_alarm_clicked(ctx)
ui.navigate("Alarm", "move_left", 260)
end

function on_home_btn_bed12_clicked(ctx)
state.set("sel_patient", "BED-12")
ui.navigate("Patients", "move_left", 260)
end

function on_home_btn_bed07_clicked(ctx)
state.set("sel_patient", "BED-07")
ui.navigate("Patients", "move_left", 260)
end

function on_home_btn_quick_alarm_clicked(ctx)
ui.navigate("Alarm", "fade", 220)
end

function on_home_switch_night_clicked(ctx)
local v = ui.get_value("home_switch_night")
if v == 1 then
  ui.set_text("home_mode_label", "病区模式 · 夜间静音")
  ui.set_text("home_hint", "夜间模式：告警音降至 2 级，灯光调暗")
else
  ui.set_text("home_mode_label", "病区模式 · 日间常规")
  ui.set_text("home_hint", "日间模式：告警音全级，交接班提醒开启")
end
end

function on_pat_btn_back_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_pat_btn_view_bed12_clicked(ctx)
ui.set_text("pat_detail", "BED-12 患者甲 · HR 118 · SpO₂ 91%")
ui.set_state("pat_led_bed12", "checked", true)
ui.navigate("Devices")
end

function on_pat_filter_value_changed(ctx)
ui.set_text("pat_detail", "筛选：" .. tostring(ui.get_text("pat_filter")))
end

function on_pat_btn_ack_clicked(ctx)
ui.set_text("pat_detail", "已确认 BED-12 关注标记")
ui.set_text("pat_kpi", "重点关注 1 床 · 已确认")
end

function on_pat_btn_goto_orders_clicked(ctx)
ui.navigate("Orders", "move_left", 260)
end

function on_ord_btn_back_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_ord_btn_start_clicked(ctx)
ui.device_state("dev_infusion", "run")
ui.set_text("ord_state_label", "● 输注泵运行中 · 42 mL/h")
ui.set_text("ord_task_state", "进行中 · 输液泵已启动")
end

function on_ord_btn_pause_clicked(ctx)
ui.device_state("dev_infusion", "pause")
ui.set_text("ord_state_label", "○ 输注泵已暂停 · 待核对")
ui.set_text("ord_task_state", "暂停 · 待双人核对")
end

function on_ord_btn_stop_clicked(ctx)
ui.device_state("dev_infusion", "stop")
ui.set_text("ord_state_label", "■ 输注泵已停止 · 待复位")
ui.set_text("ord_task_state", "已停止 · 请复位后重开")
end

function on_ord_btn_reset_clicked(ctx)
ui.device_state("dev_infusion", "reset")
ui.set_text("ord_state_label", "◇ 输注泵已复位 · 待命")
ui.set_text("ord_task_state", "待执行 · 复位完成")
end

function on_ord_rate_slider_value_changed(ctx)
ui.set_text("ord_rate_label", "输注速率 " .. tostring(ctx.value) .. " mL/h")
ui.device_level("dev_infusion", ctx.value)
end

function on_ord_btn_goto_devices_clicked(ctx)
ui.navigate("Devices", "move_left", 260)
end

function on_dev_btn_back_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_dev_btn_mon_start_clicked(ctx)
ui.device_state("dev_monitor", "run")
ui.set_text("dev_detail", "监护仪 BED-12 · 运行中 · 25 fps")
end

function on_dev_btn_mon_stop_clicked(ctx)
ui.device_state("dev_monitor", "stop")
ui.set_text("dev_detail", "监护仪 BED-12 · 已停止采集")
end

function on_dev_btn_mon_reset_clicked(ctx)
ui.device_state("dev_monitor", "reset")
ui.set_text("dev_detail", "监护仪 BED-12 · 已复位待命")
end

function on_dev_btn_oxy_start_clicked(ctx)
ui.device_state("dev_oxygen", "run")
ui.set_text("dev_detail", "氧压监测 BED-07 · 运行中 · 3.2 bar")
end

function on_dev_btn_oxy_stop_clicked(ctx)
ui.device_state("dev_oxygen", "stop")
ui.set_text("dev_detail", "氧压监测 BED-07 · 已停止供氧")
end

function on_dev_btn_oxy_reset_clicked(ctx)
ui.device_state("dev_oxygen", "reset")
ui.set_text("dev_detail", "氧压监测 BED-07 · 已复位")
end

function on_dev_btn_goto_alarm_clicked(ctx)
ui.navigate("Alarm", "move_left", 260)
end

function on_dev_nav_main_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_alm_btn_back_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_alm_level_value_changed(ctx)
state.set("alm_level", ui.get_text("alm_level"))
ui.set_text("alm_summary", "筛选级别：" .. tostring(ui.get_text("alm_level")))
end

function on_alm_btn_handle_clicked(ctx)
ui.set_text("alm_summary", "危急已处理 · SpO₂ 回升 94%")
ui.set_text("alm_kpi", "未处理 1 条 · 今日新增 6")
end

function on_alm_btn_ack_clicked(ctx)
ui.set_text("alm_summary", "警告已确认 · 阻塞已解除")
ui.set_text("alm_kpi", "未处理 0 条 · 今日新增 6")
end

function on_alm_btn_goto_patients_clicked(ctx)
ui.navigate("Patients", "move_right", 260)
end

function on_alm_btn_goto_devices_clicked(ctx)
ui.navigate("Devices", "move_left", 260)
end

function on_pat_nav_main_clicked(ctx)
ui.navigate("Main")
end

function on_pat_nav_devices_clicked(ctx)
ui.navigate("Devices")
end

function on_pat_nav_alarm_clicked(ctx)
ui.navigate("Alarm")
end

function on_pat_nav_orders_clicked(ctx)
ui.navigate("Orders")
end

function on_ord_nav_main_clicked(ctx)
ui.navigate("Main")
end

function on_alm_nav_main_clicked(ctx)
ui.navigate("Main")
end

function on_dev_infusion_long_pressed(ctx)
ui.device_state("dev_infusion","stop")
end

function on_dev_oxygen_long_pressed(ctx)
ui.device_state("dev_oxygen","stop")
end

function on_dev_monitor_long_pressed(ctx)
ui.device_state("dev_monitor","stop")
end

function on_dev_infusion_clicked(ctx)
ui.device_toggle("dev_infusion")
end

function on_dev_monitor_clicked(ctx)
ui.device_toggle("dev_monitor")
end

-- === AI-GENERATED END ===
