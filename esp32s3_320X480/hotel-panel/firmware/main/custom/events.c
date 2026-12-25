/* events.c - event handler implementations. Preserved across
 * regeneration; new handlers are appended, never removed. */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include "custom.h"
#include "ui/ui_ai.h"
#include "devcomp.h"

static char state_ac_state[96] = "";
static char state_scene[96] = "";
static char state_alarm_ack[96] = "";

static char _lua_ts[64];
static const char * _lua_tostr(double v) {
    snprintf(_lua_ts, sizeof(_lua_ts), "%g", v);
    return _lua_ts;
}

/* from custom/events.lua */
void on_widget_10_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_11_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_3_create());
}

/* from custom/events.lua */
void on_widget_12_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_13_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_5_create());
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_26_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_2_widget_26) ? ui_safe_get_value(ui_page_2_widget_26) : 0);
    ui_wreg_set_text_fmt("ui_page_1_widget_5", ui_page_1_widget_5, "设定 %s℃", _lua_tostr(v));
    if ((v > 26)) {
    ui_wreg_set_text("ui_page_2_widget_20", ui_page_2_widget_20, "● 偏暖");
    } else if ((v < 22)) {
    ui_wreg_set_text("ui_page_2_widget_20", ui_page_2_widget_20, "● 偏凉");
    } else {
    ui_wreg_set_text("ui_page_2_widget_20", ui_page_2_widget_20, "● 舒适");
    }
}

/* from custom/events.lua */
void on_widget_24_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_2_widget_24) ? ui_safe_get_value(ui_page_2_widget_24) : 0);
    ui_wreg_set_text_fmt("ui_page_2_widget_23", ui_page_2_widget_23, "风速 %s%%", _lua_tostr(v));
    ui_wreg_set_value("ui_page_2_widget_25", ui_page_2_widget_25, (int32_t)(v));
}

/* from custom/events.lua */
void on_widget_27_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double c = (ui_obj_alive(ui_page_2_widget_27) ? ui_safe_has_state(ui_page_2_widget_27, LV_STATE_CHECKED) : false);
    if (c) {
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "自动模式 · 按房态调节");
    } else {
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "手动模式 · 保持当前设定");
    }
}

/* from custom/events.lua */
void on_widget_29_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    snprintf(state_ac_state, sizeof(state_ac_state), "%s", "running");
    ui_wreg_set_text("ui_page_2_widget_18", ui_page_2_widget_18, "● 运行中");
    ui_devreg_set("ac_device", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, DEV_STATE_RUN); };
}

/* from custom/events.lua */
void on_widget_30_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    snprintf(state_ac_state, sizeof(state_ac_state), "%s", "stopped");
    ui_wreg_set_text("ui_page_2_widget_18", ui_page_2_widget_18, "● 已停止");
    ui_devreg_set("ac_device", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_31_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    snprintf(state_ac_state, sizeof(state_ac_state), "%s", "stopped");
    ui_wreg_set_text("ui_page_2_widget_18", ui_page_2_widget_18, "● 已复位");
    ui_devreg_set("ac_device", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, DEV_STATE_RESET); };
}

/* from custom/events.lua */
void on_widget_39_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    snprintf(state_scene, sizeof(state_scene), "%s", "明亮");
    ui_wreg_set_text("ui_page_3_widget_34", ui_page_3_widget_34, "当前 · 明亮");
    ui_wreg_set_text("ui_page_3_widget_37", ui_page_3_widget_37, "全灯亮起 · 窗帘半开 · 空调 24℃");
    ui_wreg_set_value("ui_page_3_widget_38", ui_page_3_widget_38, (int32_t)(85));
    ui_wreg_set_text("ui_page_3_widget_36", ui_page_3_widget_36, "85%");
}

/* from custom/events.lua */
void on_widget_40_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    snprintf(state_scene, sizeof(state_scene), "%s", "睡眠");
    ui_wreg_set_text("ui_page_3_widget_34", ui_page_3_widget_34, "当前 · 睡眠");
    ui_wreg_set_text("ui_page_3_widget_37", ui_page_3_widget_37, "夜灯 15% · 窗帘全闭 · 空调 26℃");
    ui_wreg_set_value("ui_page_3_widget_38", ui_page_3_widget_38, (int32_t)(15));
    ui_wreg_set_text("ui_page_3_widget_36", ui_page_3_widget_36, "15%");
}

/* from custom/events.lua */
void on_widget_41_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    snprintf(state_scene, sizeof(state_scene), "%s", "阅读");
    ui_wreg_set_text("ui_page_3_widget_34", ui_page_3_widget_34, "当前 · 阅读");
    ui_wreg_set_text("ui_page_3_widget_37", ui_page_3_widget_37, "床头灯 70% · 窗帘半开 · 空调 25℃");
    ui_wreg_set_value("ui_page_3_widget_38", ui_page_3_widget_38, (int32_t)(70));
    ui_wreg_set_text("ui_page_3_widget_36", ui_page_3_widget_36, "70%");
}

/* from custom/events.lua */
void on_widget_42_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    snprintf(state_scene, sizeof(state_scene), "%s", "离开");
    ui_wreg_set_text("ui_page_3_widget_34", ui_page_3_widget_34, "当前 · 离开");
    ui_wreg_set_text("ui_page_3_widget_37", ui_page_3_widget_37, "全灯熄灭 · 窗帘全闭 · 空调待机");
    ui_wreg_set_value("ui_page_3_widget_38", ui_page_3_widget_38, (int32_t)(0));
    ui_wreg_set_text("ui_page_3_widget_36", ui_page_3_widget_36, "0%");
}

/* from custom/events.lua */
void on_widget_38_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_3_widget_38) ? ui_safe_get_value(ui_page_3_widget_38) : 0);
    ui_wreg_set_text_fmt("ui_page_3_widget_36", ui_page_3_widget_36, "%s%%", _lua_tostr(v));
}

/* from custom/events.lua */
void on_widget_48_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double c = (ui_obj_alive(ui_page_4_widget_48) ? ui_safe_has_state(ui_page_4_widget_48, LV_STATE_CHECKED) : false);
    if (c) {
    ui_wreg_set_text("ui_page_4_widget_47", ui_page_4_widget_47, "免打扰 · 已开启");
    } else {
    ui_wreg_set_text("ui_page_4_widget_47", ui_page_4_widget_47, "免打扰 · 已关闭");
    }
}

/* from custom/events.lua */
void on_widget_50_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double c = (ui_obj_alive(ui_page_4_widget_50) ? ui_safe_has_state(ui_page_4_widget_50, LV_STATE_CHECKED) : false);
    if (c) {
    ui_wreg_set_text("ui_page_4_widget_49", ui_page_4_widget_49, "请即扫 · 已预约");
    } else {
    ui_wreg_set_text("ui_page_4_widget_49", ui_page_4_widget_49, "请即扫 · 未预约");
    }
}

/* from custom/events.lua */
void on_widget_52_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double c = (ui_obj_alive(ui_page_4_widget_52) ? ui_safe_has_state(ui_page_4_widget_52, LV_STATE_CHECKED) : false);
    if (c) {
    ui_wreg_set_text("ui_page_4_widget_51", ui_page_4_widget_51, "节能 · 已启用");
    } else {
    ui_wreg_set_text("ui_page_4_widget_51", ui_page_4_widget_51, "节能 · 已关闭");
    }
}

/* from custom/events.lua */
void on_widget_55_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_53", ui_page_4_widget_53, "门铃已响 · 等待回应");
    ui_devreg_set("door_device", DEV_STATE_RUN); if(ui_obj_alive(ui_page_4_widget_54)) { dev_set_state(ui_page_4_widget_54, DEV_STATE_RUN); };
}

/* from custom/events.lua */
void on_widget_56_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_57", ui_page_4_widget_57, "⚠ 已呼叫前台 · 请稍候");
    ui_wreg_set_text("ui_page_4_widget_56", ui_page_4_widget_56, "已呼叫");
}

/* from custom/events.lua */
void on_widget_65_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_61", ui_page_5_widget_61, "✓ 已确认 · 前台已收到");
    snprintf(state_alarm_ack, sizeof(state_alarm_ack), "%s", "yes");
}

/* from custom/events.lua */
void on_widget_66_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_61", ui_page_5_widget_61, "● 已静音 · 稍后提醒");
    snprintf(state_alarm_ack, sizeof(state_alarm_ack), "%s", "mute");
}

/* from custom/events.lua */
void on_widget_32_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_44_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_58_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_68_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_22_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ac_device", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_54_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("door_device", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_54)) { dev_set_state(ui_page_4_widget_54, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_22_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("ac_device", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("ac_device", _tgnxt); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_54_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("door_device", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("door_device", _tgnxt); if(ui_obj_alive(ui_page_4_widget_54)) { dev_set_state(ui_page_4_widget_54, _tgnxt); }; };
}

