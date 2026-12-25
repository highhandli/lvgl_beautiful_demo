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
function on_nav_main_clicked(ctx)
ui.navigate("Main","fade",200)
end

function on_nav_climate_clicked(ctx)
ui.navigate("Climate","fade",200)
end

function on_nav_scene_clicked(ctx)
ui.navigate("Scene","fade",200)
end

function on_nav_service_clicked(ctx)
ui.navigate("Service","fade",200)
end

function on_nav_settings_clicked(ctx)
ui.navigate("Settings","fade",200)
end

function on_cl_nav_main_clicked(ctx)
ui.navigate("Main","fade",200)
end

function on_cl_nav_scene_clicked(ctx)
ui.navigate("Scene","fade",200)
end

function on_cl_nav_service_clicked(ctx)
ui.navigate("Service","fade",200)
end

function on_cl_nav_settings_clicked(ctx)
ui.navigate("Settings","fade",200)
end

function on_sc_nav_main_clicked(ctx)
ui.navigate("Main","fade",200)
end

function on_sc_nav_climate_clicked(ctx)
ui.navigate("Climate","fade",200)
end

function on_sc_nav_service_clicked(ctx)
ui.navigate("Service","fade",200)
end

function on_sc_nav_settings_clicked(ctx)
ui.navigate("Settings","fade",200)
end

function on_sv_nav_main_clicked(ctx)
ui.navigate("Main","fade",200)
end

function on_sv_nav_climate_clicked(ctx)
ui.navigate("Climate","fade",200)
end

function on_sv_nav_scene_clicked(ctx)
ui.navigate("Scene","fade",200)
end

function on_sv_nav_settings_clicked(ctx)
ui.navigate("Settings","fade",200)
end

function on_btn_detail_room_clicked(ctx)
ui.navigate("Climate","slide_left",240)
end

function on_climate_auto_switch_value_changed(ctx)
local c = ui.get_value("climate_auto_switch")
if c == 1 then
  ui.set_text("climate_mode_text","运行模式 · 自动")
else
  ui.set_text("climate_mode_text","运行模式 · 手动")
end
end

function on_btn_climate_run_clicked(ctx)
ui.device_state("climate_hvac","running")
ui.set_text("climate_mode_text","运行模式 · 制冷送风中")
ui.set_state("climate_run_led","checked",true)
ui.set_text("climate_device_state","运行中 · 送风 3 档")
end

function on_btn_climate_stop_clicked(ctx)
ui.device_state("climate_hvac","stopped")
ui.set_text("climate_mode_text","运行模式 · 已停机")
ui.set_state("climate_run_led","checked",false)
ui.set_text("climate_device_state","已停机 · 待启动")
end

function on_btn_climate_reset_clicked(ctx)
ui.device_state("climate_hvac","reset")
ui.set_text("climate_mode_text","运行模式 · 已复位待机")
ui.set_state("climate_run_led","checked",false)
ui.set_text("climate_device_state","复位完成 · 待机")
end

function on_btn_scene_bright_clicked(ctx)
ui.set_text("scene_current","当前场景 · 明亮")
ui.device_state("scene_light","on")
ui.set_value("scene_light_bar", 90)
ui.set_text("scene_light_value","亮度 90 %")
end

function on_btn_scene_sleep_clicked(ctx)
ui.set_text("scene_current","当前场景 · 睡眠")
ui.device_state("scene_light","on")
ui.set_value("scene_light_bar", 20)
ui.set_text("scene_light_value","亮度 20 %")
end

function on_btn_scene_reading_clicked(ctx)
ui.set_text("scene_current","当前场景 · 阅读")
ui.device_state("scene_light","on")
ui.set_value("scene_light_bar", 65)
ui.set_text("scene_light_value","亮度 65 %")
end

function on_btn_scene_away_clicked(ctx)
ui.set_text("scene_current","当前场景 · 离开")
ui.device_state("scene_light","off")
ui.set_value("scene_light_bar", 0)
ui.set_text("scene_light_value","亮度 0 %")
end

function on_room_curtain_long_pressed(ctx)
ui.device_state("room_curtain","stop")
end

function on_room_light_long_pressed(ctx)
ui.device_state("room_light","stop")
end

function on_room_hvac_long_pressed(ctx)
ui.device_state("room_hvac","stop")
end

function on_climate_hvac_long_pressed(ctx)
ui.device_state("climate_hvac","stop")
end

function on_scene_curtain_long_pressed(ctx)
ui.device_state("scene_curtain","stop")
end

function on_scene_light_long_pressed(ctx)
ui.device_state("scene_light","stop")
end

function on_room_hvac_clicked(ctx)
ui.device_toggle("room_hvac")
end

function on_room_light_clicked(ctx)
ui.device_toggle("room_light")
end

function on_room_curtain_clicked(ctx)
ui.device_toggle("room_curtain")
end

function on_climate_hvac_clicked(ctx)
ui.device_toggle("climate_hvac")
end

function on_scene_light_clicked(ctx)
ui.device_toggle("scene_light")
end

function on_scene_curtain_clicked(ctx)
ui.device_toggle("scene_curtain")
end

-- === AI-GENERATED END ===


function on_btn_scene_curtain_clicked(ctx)
ui.device_state("scene_curtain","run")
ui.toast("打开 · 已启动")
end

function on_btn_scene_curtain_close_clicked(ctx)
ui.device_state("scene_curtain","stop")
ui.toast("关闭 · 已停止")
end

function on_btn_service_call_clicked(ctx)
ui.toast("呼叫前台 · 已启动")
end

function on_btn_service_cleared_clicked(ctx)
ui.toast("解除呼叫 · 已启动")
end
