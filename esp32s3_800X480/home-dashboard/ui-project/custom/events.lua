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
function on_nav_rooms_clicked(ctx)
ui.navigate("Rooms","slide_left",240)
end

function on_nav_scene_clicked(ctx)
ui.navigate("Scene","slide_left",240)
end

function on_nav_alarm_clicked(ctx)
ui.navigate("Alarm","slide_left",240)
end

function on_nav_settings_clicked(ctx)
ui.navigate("Settings","slide_left",240)
end

function on_btn_mode_home_clicked(ctx)
ui.set_text("scene_now", "当前情景 · 回家模式")
ui.set_text("scene_desc", "玄关灯亮起 · 客厅空调 24℃ · 窗帘半开")

end

function on_btn_mode_sleep_clicked(ctx)
ui.set_text("scene_now", "当前情景 · 睡眠模式")
ui.set_text("scene_desc", "全屋主灯关闭 · 灯带 8% · 安防布防")

end

function on_btn_mode_away_clicked(ctx)
ui.set_text("scene_now", "当前情景 · 离家模式")
ui.set_text("scene_desc", "非必要插座断电 · 窗帘闭合 · 布防开启")

end

function on_slider_scene_bright_value_changed(ctx)
local v = ui.get_value("slider_scene_bright")
ui.set_text("scene_bright_label", "情景亮度 " .. tostring(v) .. " %")
ui.set_value("bar_scene_bright", v)
end

function on_switch_scene_music_value_changed(ctx)
local v = ui.get_checked("switch_scene_music")
if v then
  ui.set_text("scene_extra", "背景音乐 · 播放中")
else
  ui.set_text("scene_extra", "背景音乐 · 已静音")
end
end

function on_btn_alarm_ack_clicked(ctx)
ui.set_text("alarm_a_state", "✓ 已确认")
ui.set_state("led_alarm_a","checked",false)
end

function on_btn_alarm_b_ack_clicked(ctx)
ui.set_text("alarm_b_state", "✓ 已确认")
ui.set_state("led_alarm_b","checked",false)
end

function on_btn_alarm_mute_clicked(ctx)
ui.set_text("alarm_summary", "告警已静音 · 2 条待处理")
ui.set_value("bar_alarm_rate", 35)
end

function on_btn_alarm_clear_long_pressed(ctx)
ui.set_text("alarm_summary", "✓ 今日告警已全部清除")
ui.set_value("bar_alarm_rate", 0)
end

function on_switch_alert_push_value_changed(ctx)
local v = ui.get_checked("switch_alert_push")
if v then
  ui.set_text("push_label", "告警推送 · 已开启")
else
  ui.set_text("push_label", "告警推送 · 已关闭")
end
end

function on_rooms_back_clicked(ctx)
ui.navigate("Main")
end

function on_rooms_home_clicked(ctx)
ui.navigate("Main")
end

function on_rooms_scene_clicked(ctx)
ui.navigate("Scene")
end

function on_rooms_alarm_clicked(ctx)
ui.navigate("Alarm")
end

function on_rooms_settings_clicked(ctx)
ui.navigate("Settings")
end

function on_scene_back_clicked(ctx)
ui.navigate("Main")
end

function on_scene_rooms_clicked(ctx)
ui.navigate("Rooms")
end

function on_scene_home_clicked(ctx)
ui.navigate("Main")
end

function on_scene_alarm_clicked(ctx)
ui.navigate("Alarm")
end

function on_scene_settings_clicked(ctx)
ui.navigate("Settings")
end

function on_alarm_home_clicked(ctx)
ui.navigate("Main")
end

function on_alarm_rooms_clicked(ctx)
ui.navigate("Rooms")
end

function on_alarm_scene_clicked(ctx)
ui.navigate("Scene")
end

function on_alarm_settings_clicked(ctx)
ui.navigate("Settings")
end

function on_ac_dev_long_pressed(ctx)
ui.device_state("ac_dev","stop")
end

function on_curtain_dev_long_pressed(ctx)
ui.device_state("curtain_dev","stop")
end

function on_curtain_dev_clicked(ctx)
ui.device_toggle("curtain_dev")
end

function on_ac_dev_clicked(ctx)
ui.device_toggle("ac_dev")
end

-- === AI-GENERATED END ===


function on_btn_living_light_clicked(ctx)
local st = state.get("tgl_btn_living_light")
if st == 1 then
  ui.set_text("living_light_label","○ 客厅主灯 · 关")
  state.set("tgl_btn_living_light",0)
else
  ui.set_text("living_light_label","● 客厅主灯 · 开")
  state.set("tgl_btn_living_light",1)
end
end

function on_btn_bed_light_clicked(ctx)
local st = state.get("tgl_btn_bed_light")
if st == 1 then
  ui.set_text("bed_light_label","○ 卧室灯带 · 关")
  state.set("tgl_btn_bed_light",0)
else
  ui.set_text("bed_light_label","● 卧室灯带 · 开")
  state.set("tgl_btn_bed_light",1)
end
end

function on_btn_curtain_open_clicked(ctx)
ui.device_state("curtain_dev","run")
ui.toast("开启 · 已启动")
end

function on_btn_curtain_close_clicked(ctx)
ui.device_state("curtain_dev","stop")
ui.toast("闭合 · 已停止")
end

function on_btn_curtain_reset_clicked(ctx)
ui.device_state("curtain_dev","reset")
ui.toast("复位 · 已复位")
end

function on_btn_ac_start_clicked(ctx)
ui.device_state("ac_dev","run")
ui.toast("启动 · 已启动")
end

function on_btn_ac_stop_clicked(ctx)
ui.device_state("ac_dev","stop")
ui.toast("停止 · 已停止")
end

function on_btn_ac_reset_clicked(ctx)
ui.device_state("ac_dev","reset")
ui.toast("复位 · 已复位")
end
