-- events.lua - 事件驱动动作脚本（AI 生成区）
--
-- 【怎么用】在本文件编写 Lua 函数即可绑定控件事件，命名规则：
--   function on_<控件名>_<事件名>(ctx) ... end
-- 例：控件 button1 的点击事件 → function on_button1_clicked(ctx)
-- 生成代码时服务端会把这些函数翻译成 C 并自动绑定事件。
-- 重新生成不会覆盖本文件；新事件会追加到下面的索引区。
--
-- 【可用 API】
--   ui.set_text(id, "文本")         -- label / text / textarea / checkbox / button
--   ui.get_text(id) -> string
--   ui.set_value(id, 值)            -- slider/bar/arc 数值，switch/checkbox 布尔
--   ui.get_value(id)
--   ui.show(id) / ui.hide(id)
--   ui.enable(id) / ui.disable(id)
--   ui.set_state(id, "checked", true/false)
--   ui.navigate("页面名"[, "fade", 毫秒])
--   state.get("状态id") / state.set("状态id", 值)
--   device.<能力函数>(参数)          -- 外部设备接口，原样转 C 调用
--   util.delay(毫秒) / log.info("...")
--
-- 【上下文】ctx.value = 事件参数（value_changed 时为当前值），ctx.target = 触发控件
-- 【限制】禁止 os/io/require/lv_* 直接调用；while 循环必须带 util.delay 或 break
--
-- 【示例（注释掉的案例，供 AI 参考）】
-- function on_button1_clicked(ctx)
--     ui.set_text("label1", "已点击")
--     local temp = device.device_get_temp()
--     if temp > 60 then
--         ui.set_text("label1", "温度过高")
--         device.mqtt_publish("alarm/temp", tostring(temp))
--         ui.navigate("AlarmPage", "fade", 200)
--     end
-- end
--
-- 【事件索引（生成器维护，列出已启用事件的函数名，取消注释即可实现）】

-- === AI-GENERATED BEGIN ===
function on_btn_back_term_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_btn_back_disp_clicked(ctx)
ui.navigate("Main", "move_right", 260)
end

function on_sw_peak_cut_value_changed(ctx)
if ctx.value then
        ui.set_text("peak_cut_text", "● 峰值削峰 · 已启用")
        ui.set_text_color("peak_cut_text", "#34d399")
    else
        ui.set_text("peak_cut_text", "○ 峰值削峰 · 已关闭")
        ui.set_text_color("peak_cut_text", "#8b98a9")
    end
end

function on_sw_storage_comp_value_changed(ctx)
if ctx.value then
        ui.set_text("storage_comp_text", "● 储能补偿 · 放电中")
        ui.set_text_color("storage_comp_text", "#fbbf24")
        ui.set_value("dispatch_bar", 78)
    else
        ui.set_text("storage_comp_text", "○ 储能补偿 · 待机")
        ui.set_text_color("storage_comp_text", "#8b98a9")
        ui.set_value("dispatch_bar", 42)
    end
end


function on_sw_peak_cut_d_value_changed(ctx)
if ctx.value then
        ui.set_text("peak_cut_text_d", "● 峰值削峰 · 已启用")
        ui.set_text_color("peak_cut_text_d", "#34d399")
    else
        ui.set_text("peak_cut_text_d", "○ 峰值削峰 · 已关闭")
        ui.set_text_color("peak_cut_text_d", "#8b98a9")
    end
end

function on_sw_storage_comp_d_value_changed(ctx)
if ctx.value then
        ui.set_text("storage_comp_text_d", "● 储能补偿 · 放电中")
        ui.set_text_color("storage_comp_text_d", "#fbbf24")
        ui.set_value("dispatch_bar", 78)
    else
        ui.set_text("storage_comp_text_d", "○ 储能补偿 · 待机")
        ui.set_text_color("storage_comp_text_d", "#8b98a9")
        ui.set_value("dispatch_bar", 42)
    end
end

function on_sw_night_valley_value_changed(ctx)
if ctx.value then
        ui.set_text("night_valley_text", "● 谷段充电 · 自动")
        ui.set_text_color("night_valley_text", "#22d3ee")
    else
        ui.set_text("night_valley_text", "○ 谷段充电 · 手动")
        ui.set_text_color("night_valley_text", "#8b98a9")
    end
end

function on_slider_peak_limit_value_changed(ctx)
ui.set_text("peak_limit_val", tostring(ctx.value * 6) .. " kW")
    ui.set_value("peak_limit_bar", ctx.value)
end

function on_dd_strategy_value_changed(ctx)
ui.set_text("strategy_hint", "当前策略：" .. tostring(ui.get_value("dd_strategy")))
end

function on_btn_apply_dispatch_clicked(ctx)
ui.set_text("dispatch_status", "● 策略已下发 · 生效中")
    ui.set_text_color("dispatch_status", "#34d399")
    ui.device_state("dev_bat_1", "run")
end

function on_sw_gun_a1_value_changed(ctx)
if ctx.value then
        ui.device_state("dev_chg_a1", "run")
        ui.set_text("gun_a1_text", "● A1枪 · 充电中 62%")
        ui.set_text_color("gun_a1_text", "#34d399")
        ui.set_value("gun_a1_arc", 62)
    else
        ui.device_state("dev_chg_a1", "stop")
        ui.set_text("gun_a1_text", "○ A1枪 · 已停止")
        ui.set_text_color("gun_a1_text", "#8b98a9")
        ui.set_value("gun_a1_arc", 0)
    end
end

function on_sw_gun_a2_value_changed(ctx)
if ctx.value then
        ui.device_state("dev_chg_a2", "run")
        ui.set_text("gun_a2_text", "● A2枪 · 充电中 38%")
        ui.set_text_color("gun_a2_text", "#34d399")
        ui.set_value("gun_a2_arc", 38)
    else
        ui.device_state("dev_chg_a2", "stop")
        ui.set_text("gun_a2_text", "○ A2枪 · 空闲")
        ui.set_text_color("gun_a2_text", "#8b98a9")
        ui.set_value("gun_a2_arc", 18)
    end
end

function on_sw_gun_b1_value_changed(ctx)
if ctx.value then
        ui.device_state("dev_chg_b1", "run")
        ui.set_text("gun_b1_text", "● B1枪 · 充电中 85%")
        ui.set_text_color("gun_b1_text", "#34d399")
        ui.set_value("gun_b1_arc", 85)
    else
        ui.device_state("dev_chg_b1", "stop")
        ui.set_text("gun_b1_text", "○ B1枪 · 已停止")
        ui.set_text_color("gun_b1_text", "#8b98a9")
        ui.set_value("gun_b1_arc", 0)
    end
end

function on_btn_start_all_clicked(ctx)
ui.device_state("dev_chg_a1", "run")
    ui.device_state("dev_chg_a2", "run")
    ui.device_state("dev_chg_b1", "run")
    ui.set_state("sw_gun_a1", "checked", true)
    ui.set_state("sw_gun_a2", "checked", true)
    ui.set_state("sw_gun_b1", "checked", true)
    ui.set_text("gun_a1_text", "● A1枪 · 充电中 62%")
    ui.set_text_color("gun_a1_text", "#34d399")
    ui.set_value("gun_a1_arc", 62)
    ui.set_text("gun_a2_text", "● A2枪 · 充电中 38%")
    ui.set_text_color("gun_a2_text", "#34d399")
    ui.set_value("gun_a2_arc", 38)
    ui.set_text("gun_b1_text", "● B1枪 · 充电中 85%")
    ui.set_text_color("gun_b1_text", "#34d399")
    ui.set_value("gun_b1_arc", 85)
    ui.set_text("terminal_status", "● 三枪并充 · 功率池 480kW")
    ui.set_text_color("terminal_status", "#34d399")
end

function on_btn_stop_all_clicked(ctx)
ui.device_state("dev_chg_a1", "stop")
    ui.device_state("dev_chg_a2", "stop")
    ui.device_state("dev_chg_b1", "stop")
    ui.set_state("sw_gun_a1", "checked", false)
    ui.set_state("sw_gun_a2", "checked", false)
    ui.set_state("sw_gun_b1", "checked", false)
    ui.set_text("gun_a1_text", "○ A1枪 · 已停止")
    ui.set_text_color("gun_a1_text", "#8b98a9")
    ui.set_text("gun_a2_text", "○ A2枪 · 空闲")
    ui.set_text_color("gun_a2_text", "#8b98a9")
    ui.set_text("gun_b1_text", "○ B1枪 · 已停止")
    ui.set_text_color("gun_b1_text", "#8b98a9")
    ui.set_text("terminal_status", "○ 全部枪口已停止")
    ui.set_text_color("terminal_status", "#8b98a9")
end

function on_btn_a1_reset_clicked(ctx)
ui.device_state("dev_chg_a1", "reset")
    ui.set_text("gun_a1_text", "○ A1枪 · 已复位待机")
    ui.set_text_color("gun_a1_text", "#8b98a9")
    ui.set_state("sw_gun_a1", "checked", false)
    ui.set_value("gun_a1_arc", 0)
end

function on_btn_b1_start_clicked(ctx)
ui.device_state("dev_chg_b1", "run")
    ui.set_state("sw_gun_b1", "checked", true)
    ui.set_text("gun_b1_text", "● B1枪 · 充电中 85%")
    ui.set_text_color("gun_b1_text", "#34d399")
    ui.set_value("gun_b1_arc", 85)
end

function on_btn_settle_clicked(ctx)
ui.set_text("ord_status", "● 结算完成 · 待结算 ¥0")
ui.set_text("settle_pending", "待结算  ¥0.00")
ui.set_text("ord_row3", "EV-02 枪 · 充电 51.0 kWh · ¥71.40 · 已结算")
ui.set_text("ord_row5", "EV-04 枪 · 充电 44.6 kWh · ¥62.40 · 已结算")
end

function on_dev_chg_a1_clicked(ctx)
ui.device_toggle("dev_chg_a1")
end

function on_dev_chg_a2_clicked(ctx)
ui.device_toggle("dev_chg_a2")
end

function on_dev_chg_b1_clicked(ctx)
ui.device_toggle("dev_chg_b1")
end

function on_dev_bat_1_clicked(ctx)
ui.device_toggle("dev_bat_1")
end
-- === AI-GENERATED END ===
