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
function on_temp_slider_value_changed(ctx)
local v = ui.get_value("temp_slider")
ui.set_text("temp_set_label", "设定 " .. tostring(v) .. "℃")
if v > 26 then
    ui.set_text("temp_status", "● 偏暖")
elseif v < 22 then
    ui.set_text("temp_status", "● 偏凉")
else
    ui.set_text("temp_status", "● 舒适")
end
end

function on_fan_slider_value_changed(ctx)
local v = ui.get_value("fan_slider")
ui.set_text("fan_label", "风速 " .. tostring(v) .. "%")
ui.set_value("fan_bar", v)
end

function on_climate_auto_switch_value_changed(ctx)
local c = ui.get_checked("climate_auto_switch")
if c then
    ui.set_text("climate_auto_hint", "自动模式 · 按房态调节")
else
    ui.set_text("climate_auto_hint", "手动模式 · 保持当前设定")
end
end

function on_ac_start_btn_clicked(ctx)
state.set("ac_state", "running")
ui.set_text("ac_status", "● 运行中")
ui.device_state("ac_device", "running")
end

function on_ac_stop_btn_clicked(ctx)
state.set("ac_state", "stopped")
ui.set_text("ac_status", "● 已停止")
ui.device_state("ac_device", "stopped")
end

function on_ac_reset_btn_clicked(ctx)
state.set("ac_state", "stopped")
ui.set_text("ac_status", "● 已复位")
ui.device_state("ac_device", "reset")
end

function on_scene_bright_clicked(ctx)
state.set("scene", "明亮")
ui.set_text("scene_now2", "当前 · 明亮")
ui.set_text("scene_desc", "全灯亮起 · 窗帘半开 · 空调 24℃")
ui.set_value("light_slider", 85)
ui.set_text("light_label", "85%")
end

function on_scene_sleep_clicked(ctx)
state.set("scene", "睡眠")
ui.set_text("scene_now2", "当前 · 睡眠")
ui.set_text("scene_desc", "夜灯 15% · 窗帘全闭 · 空调 26℃")
ui.set_value("light_slider", 15)
ui.set_text("light_label", "15%")
end

function on_scene_read_clicked(ctx)
state.set("scene", "阅读")
ui.set_text("scene_now2", "当前 · 阅读")
ui.set_text("scene_desc", "床头灯 70% · 窗帘半开 · 空调 25℃")
ui.set_value("light_slider", 70)
ui.set_text("light_label", "70%")
end

function on_scene_leave_clicked(ctx)
state.set("scene", "离开")
ui.set_text("scene_now2", "当前 · 离开")
ui.set_text("scene_desc", "全灯熄灭 · 窗帘全闭 · 空调待机")
ui.set_value("light_slider", 0)
ui.set_text("light_label", "0%")
end

function on_light_slider_value_changed(ctx)
local v = ui.get_value("light_slider")
ui.set_text("light_label", tostring(v) .. "%")

end

function on_dnd_switch_value_changed(ctx)
local c = ui.get_checked("dnd_switch")
if c then
    ui.set_text("dnd_hint", "免打扰 · 已开启")
else
    ui.set_text("dnd_hint", "免打扰 · 已关闭")
end
end

function on_clean_switch_value_changed(ctx)
local c = ui.get_checked("clean_switch")
if c then
    ui.set_text("clean_hint", "请即扫 · 已预约")
else
    ui.set_text("clean_hint", "请即扫 · 未预约")
end
end

function on_eco_switch_value_changed(ctx)
local c = ui.get_checked("eco_switch")
if c then
    ui.set_text("eco_hint", "节能 · 已启用")
else
    ui.set_text("eco_hint", "节能 · 已关闭")
end
end

function on_doorbell_btn_clicked(ctx)
ui.set_text("door_hint", "门铃已响 · 等待回应")
ui.device_state("door_device", "running")
end

function on_sos_btn_long_pressed(ctx)
ui.set_text("sos_hint", "⚠ 已呼叫前台 · 请稍候")
ui.set_text("sos_btn", "已呼叫")
end

function on_alarm_ack_btn_clicked(ctx)
ui.set_text("alarm_banner", "✓ 已确认 · 前台已收到")
state.set("alarm_ack", "yes")
end

function on_alarm_mute_btn_clicked(ctx)
ui.set_text("alarm_banner", "● 已静音 · 稍后提醒")
state.set("alarm_ack", "mute")
end

function on_nav_climate_clicked(ctx)
ui.navigate("Climate")
end

function on_nav_scene_clicked(ctx)
ui.navigate("Scene")
end

function on_nav_service_clicked(ctx)
ui.navigate("Service")
end

function on_nav_alarm_clicked(ctx)
ui.navigate("Alarm")
end

function on_nav_climate_tab_clicked(ctx)
ui.navigate("Climate")
end

function on_nav_service_tab_clicked(ctx)
ui.navigate("Service")
end

function on_nav_back_climate_clicked(ctx)
ui.navigate("Main")
end

function on_nav_back_scene_clicked(ctx)
ui.navigate("Main")
end

function on_nav_back_service_clicked(ctx)
ui.navigate("Main")
end

function on_nav_back_alarm_clicked(ctx)
ui.navigate("Main")
end

function on_ac_device_long_pressed(ctx)
ui.device_state("ac_device","stop")
end

function on_door_device_long_pressed(ctx)
ui.device_state("door_device","stop")
end

function on_ac_device_clicked(ctx)
ui.device_toggle("ac_device")
end

function on_door_device_clicked(ctx)
ui.device_toggle("door_device")
end

-- === AI-GENERATED END ===
