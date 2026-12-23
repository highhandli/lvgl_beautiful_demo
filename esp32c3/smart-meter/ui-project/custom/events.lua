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
function on_nav_detail_clicked(ctx)
function on_nav_detail_clicked(ctx)
    ui.navigate("Detail", "move_left", 260)
end
end

function on_nav_alarm_clicked(ctx)
function on_nav_alarm_clicked(ctx)
    ui.navigate("Alarm", "move_left", 260)
end
end

function on_nav_more_clicked(ctx)
function on_nav_more_clicked(ctx)
    ui.navigate("Alarm", "move_left", 260)
end
end

function on_btn_back_main_clicked(ctx)
function on_btn_back_main_clicked(ctx)
    ui.navigate("Main", "move_right", 260)
end
end

function on_btn_back_main2_clicked(ctx)
function on_btn_back_main2_clicked(ctx)
    ui.navigate("Main", "move_right", 260)
end
end

function on_slider_target_value_changed(ctx)
function on_slider_target_value_changed(ctx)
    local v = ui.get_value("slider_target")
    ui.set_text("lbl_target", "目标负荷 " .. tostring(v) .. " kW")
    ui.set_value("bar_target", v)
end
end

function on_nav_alarm2_clicked(ctx)
function on_nav_alarm2_clicked(ctx)
    ui.navigate("Alarm", "move_left", 260)
end
end

function on_nav_main2_clicked(ctx)
function on_nav_main2_clicked(ctx)
    ui.navigate("Main", "move_right", 260)
end
end

function on_nav_detail2b_clicked(ctx)
function on_nav_detail2b_clicked(ctx)
    ui.navigate("Detail", "fade", 200)
end
end

function on_nav_main3_clicked(ctx)
function on_nav_main3_clicked(ctx)
    ui.navigate("Main", "move_right", 260)
end
end

function on_nav_detail3_clicked(ctx)
function on_nav_detail3_clicked(ctx)
    ui.navigate("Detail", "move_right", 260)
end
end

function on_nav_alarm3_clicked(ctx)
function on_nav_alarm3_clicked(ctx)
    ui.navigate("Alarm", "fade", 200)
end
end

function on_btn_ack_clicked(ctx)
function on_btn_ack_clicked(ctx)
    ui.set_text("alarm_banner", "✓ 告警已确认")
    ui.set_text("alarm_kpi", "未处理 0 条 · 今日新增 3 条")
end
end

function on_btn_mute_clicked(ctx)
function on_btn_mute_clicked(ctx)
    ui.set_text("alarm_kpi", "未处理 1 条 · 静音 8 分钟")
end
end

function on_btn_eco_clicked(ctx)
function on_btn_eco_clicked(ctx)
    ui.set_text("alarm_banner", "✓ 节能策略已执行")
    ui.set_text("strategy_lbl", "策略 02 · 已启用")
end
end

-- === AI-GENERATED END ===
