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
function on_nav_zone_clicked(ctx)
ui.navigate("Zone","slide_left",220)
end

function on_nav_plan_clicked(ctx)
ui.navigate("Plan","slide_left",220)
end

function on_nav_alarm_clicked(ctx)
ui.navigate("Alarm","slide_left",220)
end

function on_btn_start_all_clicked(ctx)
ui.device_state("valve_a","run")
ui.device_state("valve_b","run")
ui.set_text("home_tip","● 全部阀区灌溉中")
ui.set_text("run_state","运行中 2 区")
end

function on_btn_stop_all_clicked(ctx)
ui.device_state("valve_a","stop")
ui.device_state("valve_b","stop")
ui.set_text("home_tip","○ 全部阀区已关闭")
ui.set_text("run_state","待机 0 区")
end

function on_btn_back_zone_clicked(ctx)
ui.navigate("Main","slide_right",220)
end

function on_btn_back_plan_clicked(ctx)
ui.navigate("Main","slide_right",220)
end

function on_btn_zone_a_start_clicked(ctx)
ui.device_state("valve_a","run")
ui.set_text("valve_a_state","● 运行中")
end

function on_btn_zone_a_stop_clicked(ctx)
ui.device_state("valve_a","stop")
ui.set_text("valve_a_state","○ 已关闭")
end

function on_btn_zone_a_reset_clicked(ctx)
ui.device_state("valve_a","reset")
ui.set_text("valve_a_state","◆ 已复位")
end

function on_btn_zone_b_start_clicked(ctx)
ui.device_state("valve_b","run")
ui.set_text("valve_b_state","● 运行中")
end

function on_btn_zone_b_stop_clicked(ctx)
ui.device_state("valve_b","stop")
ui.set_text("valve_b_state","○ 已关闭")
end

function on_btn_zone_b_reset_clicked(ctx)
ui.device_state("valve_b","reset")
ui.set_text("valve_b_state","◆ 已复位")
end

function on_flow_slider_value_changed(ctx)
local v = ui.get_value("flow_slider")
ui.set_text("flow_value", tostring(v) .. " %")
ui.set_value("flow_bar", v)
ui.device_level("valve_a", v)
end

function on_btn_save_plan_clicked(ctx)
ui.set_text("plan_tip","✓ 计划已保存")
ui.set_text("plan_summary","每日 2 次 · 共 36 分钟")
end

function on_btn_auto_on_clicked(ctx)
ui.set_state("auto_switch","checked",true)
ui.set_text("auto_state","自动灌溉 · 开")
end

function on_btn_auto_off_clicked(ctx)
ui.set_state("auto_switch","checked",false)
ui.set_text("auto_state","自动灌溉 · 关")
end

function on_auto_switch_value_changed(ctx)
if ui.get_value("auto_switch") then
ui.set_text("auto_state","自动灌溉 · 开")
else
ui.set_text("auto_state","自动灌溉 · 关")
end
end

function on_btn_ack_alarm_clicked(ctx)
ui.set_text("alarm_main","✓ 缺水告警已确认")
ui.set_text("alarm_count","未处理 1 项")
end

function on_btn_clear_alarm_long_pressed(ctx)
ui.set_text("alarm_main","○ 告警列表已清空")
ui.set_text("alarm_count","未处理 0 项")
end

function on_btn_alarm_back_clicked(ctx)
ui.navigate("Main","slide_right",220)
end

-- === AI-GENERATED END ===

function on_valve_a_clicked(ctx)
ui.device_toggle("valve_a")
end

function on_valve_b_clicked(ctx)
ui.device_toggle("valve_b")
end
