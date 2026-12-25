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
function on_nav_terminals_clicked(ctx)
ui.navigate("Terminals", "move_left", 240)
end

function on_nav_dispatch_clicked(ctx)
ui.navigate("Dispatch", "move_left", 240)
end

function on_nav_storage_clicked(ctx)
ui.navigate("Storage", "move_left", 240)
end

function on_nav_billing_clicked(ctx)
ui.navigate("Billing", "move_left", 240)
end

function on_btn_quick_dispatch_clicked(ctx)
ui.navigate("Dispatch", "move_left", 240)
end

function on_btn_back_home1_clicked(ctx)
ui.navigate("Main", "move_right", 240)
end

function on_btn_back_home2_clicked(ctx)
ui.navigate("Main", "move_right", 240)
end

function on_btn_back_home3_clicked(ctx)
ui.navigate("Main", "move_right", 240)
end

function on_btn_back_home4_clicked(ctx)
ui.navigate("Main", "move_right", 240)
end

function on_btn_stop_gun1_clicked(ctx)
ui.set_text("gun1_state", "● 空闲")
ui.set_text("hint_bar", "1 号枪口已结束会话")
end

function on_btn_stop_gun2_clicked(ctx)
ui.set_text("gun2_state", "● 空闲")
ui.set_text("hint_bar", "2 号枪口已结束会话")
end

function on_btn_reset_gun2_clicked(ctx)
ui.set_text("gun2_state", "● 充电中")
ui.set_text("hint_bar", "2 号枪口已复位")
end

function on_btn_export_clicked(ctx)
ui.set_text("export_state", "✓ 对账单已生成")

end

function on_btn_back_term_clicked(ctx)
ui.navigate("Main")
end

function on_btn_back_disp_clicked(ctx)
ui.navigate("Main")
end

function on_btn_back_sto_clicked(ctx)
ui.navigate("Main")
end

function on_btn_back_bill_clicked(ctx)
ui.navigate("Main")
end

function on_bat_thermal_1_long_pressed(ctx)
ui.device_state("bat_thermal_1","stop")
end

-- === AI-GENERATED END ===


function on_btn_apply_dispatch_clicked(ctx)
ui.toast("下发调度策略 · 已执行")
end

function on_btn_quick_alarm_clicked(ctx)
ui.toast("⚠ 告警处理 · 已执行")
end

function on_btn_thermal_start_clicked(ctx)
ui.device_state("bat_thermal_1","run")
ui.toast("启动 · 已启动")
end

function on_btn_thermal_stop_clicked(ctx)
ui.device_state("bat_thermal_1","stop")
ui.toast("停止 · 已停止")
end

function on_btn_thermal_reset_clicked(ctx)
ui.device_state("bat_thermal_1","reset")
ui.toast("复位热控 · 已复位")
end
