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
function on_tc_minus_clicked(ctx)
local t = ui.get_value("tc_set") - 1
if t < 16 then t = 16 end
ui.set_value("tc_set", t)
ui.set_text("tc_set_val", tostring(t) .. " ℃")
state.set("setp", t)
end

function on_tc_plus_clicked(ctx)
local t = ui.get_value("tc_set") + 1
if t > 30 then t = 30 end
ui.set_value("tc_set", t)
ui.set_text("tc_set_val", tostring(t) .. " ℃")
state.set("setp", t)
end

function on_tc_set_value_changed(ctx)
local t = ui.get_value("tc_set")
ui.set_text("tc_set_val", tostring(t) .. " ℃")
state.set("setp", t)
end

function on_tc_sw_power_clicked(ctx)
local on = ui.get_checked("tc_sw_power")
if on == true then
  ui.set_text("tc_state", "● 运行中 · 制冷")
  ui.set_state("tc_led", "checked", true)
else
  ui.set_text("tc_state", "○ 已关闭")
  ui.set_state("tc_led", "checked", false)
end
end

function on_tc_mode_clicked(ctx)
local m = ui.get_value("tc_mode")
state.set("mode", m)
if m == 0 then ui.set_text("tc_state", "● 运行中 · 制冷") end
if m == 1 then ui.set_text("tc_state", "● 运行中 · 制热") end
if m == 2 then ui.set_text("tc_state", "● 送风模式") end
if m == 3 then ui.set_text("tc_state", "● 自动调节") end
end

function on_tc_fan_value_changed(ctx)
local v = ui.get_value("tc_fan")
ui.set_value("tc_fan_bar", v)
ui.set_text("tc_fan_txt", "风速 " .. tostring(v) .. "%")
state.set("fan", v)
end

function on_tc_boost_clicked(ctx)
ui.set_text("tc_state", "⚠ 强力模式 · 20 分钟后恢复")
ui.set_value("tc_fan", 100)
ui.set_value("tc_fan_bar", 100)
ui.set_text("tc_fan_txt", "风速 100%")
state.set("fan", 100)
end

function on_ov_btn_tc_clicked(ctx)
ui.navigate("Thermostat", "slide_left", 260)
end

function on_ov_btn_air_clicked(ctx)
ui.navigate("Air", "slide_left", 260)
end

function on_ov_btn_sched_clicked(ctx)
ui.navigate("Schedule", "slide_left", 260)
end

function on_ov_btn_set_clicked(ctx)
ui.navigate("Settings", "slide_left", 260)
end

function on_tc_back_clicked(ctx)
ui.navigate("Overview", "slide_right", 260)
end

function on_air_back_clicked(ctx)
ui.navigate("Overview", "slide_right", 260)
end

function on_sched_back_clicked(ctx)
ui.navigate("Overview", "slide_right", 260)
end

function on_set_back_clicked(ctx)
ui.navigate("Overview", "slide_right", 260)
end

function on_air_sw_purifier_clicked(ctx)
local on = ui.get_checked("air_sw_purifier")
if on == true then
  ui.set_text("air_state", "● 净化中 · 自动")
  ui.set_state("air_led", "checked", true)
else
  ui.set_text("air_state", "○ 已停机")
  ui.set_state("air_led", "checked", false)
end
end

function on_air_fan_value_changed(ctx)
local v = ui.get_value("air_fan")
ui.set_value("air_fan_bar", v)
ui.set_text("air_fan_txt", "风量 " .. tostring(v) .. "%")
state.set("airfan", v)
end

function on_air_vent_value_changed(ctx)
local v = ui.get_value("air_vent")
ui.set_text("air_vent_txt", "开度 " .. tostring(v) .. "%")
ui.set_value("air_vent_bar", v)

end

function on_air_auto_clicked(ctx)
local on = ui.get_checked("air_auto")
if on == true then
  ui.set_text("air_tip", "✓ 自动联动已开 · PM2.5 超标自动升档")
else
  ui.set_text("air_tip", "○ 已切换手动 · 需手动调风量")
end
end

function on_air_boost_clicked(ctx)
ui.set_value("air_fan", 100)
ui.set_value("air_fan_bar", 100)
ui.set_text("air_fan_txt", "风量 100%")
ui.set_text("air_tip", "⚠ 强力净化 15 分钟")
ui.set_state("air_led", "checked", true)
end

function on_sched_period_value_changed(ctx)
if ctx.value == 0 then
ui.set_series("sched_chart", "64,51,42,22,15,5,7,6,31,43")
elseif ctx.value == 1 then
ui.set_series("sched_chart", "51,48,34,17,9,17,28,54,50,43")
elseif ctx.value == 2 then
ui.set_series("sched_chart", "45,54,25,5,5,26,42,46,17,5")
end
local p = ui.get_value("sched_period")
state.set("period", p)
if p == 0 then ui.set_text("sched_state", "● 已启用 · 早 06:30 升温至 24℃") end
if p == 1 then ui.set_text("sched_state", "● 已启用 · 午 12:00 节能 26℃") end
if p == 2 then ui.set_text("sched_state", "● 已启用 · 晚 22:30 睡眠 23℃") end
end

function on_sched_sw_enable_clicked(ctx)
local on = ui.get_checked("sched_sw_enable")
if on == true then
  ui.set_text("sched_state", "● 已启用 · 早 06:30 升温至 24℃")
  ui.set_state("sched_led", "checked", true)
else
  ui.set_text("sched_state", "○ 已暂停全部计划")
  ui.set_state("sched_led", "checked", false)
end
end

function on_sched_away_clicked(ctx)
local on = ui.get_checked("sched_away")
if on == true then
  ui.set_text("sched_away_txt", "外出 · 已开")
  ui.set_text("sched_state", "● 外出节能 · 保持 28℃")
else
  ui.set_text("sched_away_txt", "外出模式")
  ui.set_text("sched_state", "● 已启用 · 早 06:30 升温至 24℃")
end
end

function on_sched_save_clicked(ctx)
ui.set_text("sched_tip", "✓ 计划已保存 · 3 条生效")
log.info("schedule saved")
end

function on_sched_btn_tc_clicked(ctx)
ui.navigate("Thermostat", "slide_left", 260)
end

function on_sched_btn_air_clicked(ctx)
ui.navigate("Air", "slide_left", 260)
end

function on_sched_btn_set_clicked(ctx)
ui.navigate("Settings", "slide_left", 260)
end

function on_set_bright_value_changed(ctx)
local v = ui.get_value("set_bright")
ui.set_value("set_bright_bar", v)
ui.set_text("set_bright_txt", "亮度 " .. tostring(v) .. "%")

end

function on_set_sw_sound_clicked(ctx)
local on = ui.get_checked("set_sw_sound")
if on == true then
  ui.set_text("set_sound_txt", "按键音 · 已开启")
else
  ui.set_text("set_sound_txt", "按键音 · 已静音")
end
end

function on_set_sw_away_clicked(ctx)
local on = ui.get_checked("set_sw_away")
if on == true then
  ui.set_text("set_safe_txt", "离家保护 · 已开启")
else
  ui.set_text("set_safe_txt", "离家保护 · 已关闭")
end
end

function on_set_btn_reset_long_pressed(ctx)
ui.set_text("set_tip", "⚠ 已恢复出厂设置 · 正在重启")

end

function on_set_btn_reset_clicked(ctx)
ui.set_text("set_tip", "长按 3 秒确认恢复出厂设置")
end

function on_set_btn_tc_clicked(ctx)
ui.navigate("Thermostat", "slide_left", 260)
end

function on_set_btn_air_clicked(ctx)
ui.navigate("Air", "slide_left", 260)
end

function on_set_btn_sched_clicked(ctx)
ui.navigate("Schedule", "slide_left", 260)
end

-- === AI-GENERATED END ===
