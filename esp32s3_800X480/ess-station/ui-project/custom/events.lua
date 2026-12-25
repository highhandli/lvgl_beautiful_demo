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
function on_nav_guns_clicked(ctx)
ui.navigate("Guns","slide_left",220)
end

function on_nav_power_clicked(ctx)
ui.navigate("Power","slide_left",220)
end

function on_nav_orders_clicked(ctx)
ui.navigate("Orders","slide_left",220)
end

function on_nav_alarm_clicked(ctx)
ui.navigate("Alarm","slide_left",220)
end

function on_guns_back_clicked(ctx)
ui.navigate("Overview","slide_right",220)
end

function on_alarm_back_clicked(ctx)
ui.navigate("Overview","slide_right",220)
end

function on_gun_action_a_clicked(ctx)
ui.device_state("gun_a1","starting")
ui.set_text("gun_a1_state","● 启动中")
state.set("gun_a1","starting")
ui.every(900,"after_gun_a1_run")
end

function on_gun_action_a_stop_clicked(ctx)
ui.device_state("gun_a1","stop")
ui.set_text("gun_a1_state","○ 空闲")
state.set("gun_a1","stop")
end

function on_gun_action_b_fault_clicked(ctx)
ui.device_state("gun_b1","resetting")
ui.set_text("gun_b1_state","● 复位中")
ui.every(1000,"after_gun_b1_reset")
end

function on_peak_slider_value_changed(ctx)
ui.set_text("peak_val",tostring(ctx.value).." kW")
end

function on_offset_slider_value_changed(ctx)
ui.set_text("offset_val",tostring(ctx.value).." kW")
end

function on_apply_btn_clicked(ctx)
ui.set_text("sched_state","● 调度已下发")
ui.set_text("pool_val","余量 186 kW")
end

function on_site_dropdown_value_changed(ctx)
if ctx.value == 0 then
ui.set_series("ord_chart", "49,52,49,40,25,20,18,20,23,27")
elseif ctx.value == 1 then
ui.set_series("ord_chart", "60,54,43,30,20,7,26,41,56,56")
elseif ctx.value == 2 then
ui.set_series("ord_chart", "34,5,5,5,46,63,26,5,5,9")
elseif ctx.value == 3 then
ui.set_series("ord_chart", "34,51,34,13,13,43,41,15,13,29")
end
ui.set_text("site_label","站点 "..ui.get_text("site_dropdown"))
end

function on_export_btn_clicked(ctx)
ui.set_text("export_hint","✓ 对账单已生成")
end

function on_filter_week_clicked(ctx)
ui.set_text("filter_hint","统计周期 近 7 天")
end

function on_filter_month_clicked(ctx)
ui.set_text("filter_hint","统计周期 近 30 天")
end

function on_ack_all_clicked(ctx)
ui.set_text("alarm_kpi","未处理 0")
ui.set_text("alarm_kpi2","今日新增 3")
ui.set_text("alarm_tip","✓ 全部告警已确认")
end

function on_alarm_a1_clicked(ctx)
ui.set_text("alarm_a1_state","✓ 已确认")
end

function on_alarm_a2_clicked(ctx)
ui.set_text("alarm_a2_state","✓ 已确认")
end

function on_alarm_a3_clicked(ctx)
ui.set_text("alarm_a3_state","✓ 已确认")
end

function on_pow_back_clicked(ctx)
ui.navigate("Overview")
end

function on_ord_back_clicked(ctx)
ui.navigate("Overview")
end

function after_gun_a1_run(ctx)
ui.device_state("gun_a1", "run")
ui.cancel("after_gun_a1_run")
end

function after_gun_b1_reset(ctx)
ui.device_state("gun_b1", "reset")
ui.cancel("after_gun_b1_reset")
end

function on_gun_c1_long_pressed(ctx)
ui.device_state("gun_c1","stop")
end

function on_gun_b3_long_pressed(ctx)
ui.device_state("gun_b3","stop")
end

function on_gun_b2_long_pressed(ctx)
ui.device_state("gun_b2","stop")
end

function on_gun_b1_long_pressed(ctx)
ui.device_state("gun_b1","stop")
end

function on_gun_a3_long_pressed(ctx)
ui.device_state("gun_a3","stop")
end

function on_gun_a2_long_pressed(ctx)
ui.device_state("gun_a2","stop")
end

function on_gun_a1_long_pressed(ctx)
ui.device_state("gun_a1","stop")
end

function on_gun_a1_clicked(ctx)
ui.device_toggle("gun_a1")
end

function on_gun_a2_clicked(ctx)
ui.device_toggle("gun_a2")
end

function on_gun_a3_clicked(ctx)
ui.device_toggle("gun_a3")
end

function on_gun_b1_clicked(ctx)
ui.device_toggle("gun_b1")
end

function on_gun_b2_clicked(ctx)
ui.device_toggle("gun_b2")
end

function on_gun_b3_clicked(ctx)
ui.device_toggle("gun_b3")
end

function on_gun_c1_clicked(ctx)
ui.device_toggle("gun_c1")
end

-- === AI-GENERATED END ===
