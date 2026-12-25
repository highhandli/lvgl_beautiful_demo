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

static double state_valvest = 0.0;
static double state_pumpst = 0.0;
static double state_fanst = 0.0;
static double state_pump2st = 0.0;

static char _lua_ts[64];
static const char * _lua_tostr(double v) {
    snprintf(_lua_ts, sizeof(_lua_ts), "%g", v);
    return _lua_ts;
}

/* from custom/events.lua */
void on_widget_9_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    ui_devreg_set("pump_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_STOP); };
    ui_devreg_set("pump_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "1 号泵 · 待机");
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "○ 待机 · 0 rpm");
}

/* from custom/events.lua */
void on_widget_9_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_pumpst;
    if ((s == 0)) {
    state_pumpst = 1;
    ui_devreg_set("pump_1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_RUN); };
    ui_devreg_set("pump_ctrl", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "1 号泵 · 运行中");
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "● 运行中 · 1450 rpm");
    } else {
    state_pumpst = 0;
    ui_devreg_set("pump_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_STOP); };
    ui_devreg_set("pump_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "1 号泵 · 待机");
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "○ 待机 · 0 rpm");
    }
}

/* from custom/events.lua */
void on_widget_11_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_valvest = 0;
    ui_devreg_set("valve_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_STOP); };
    ui_devreg_set("valve_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_40)) { dev_set_state(ui_page_2_widget_40, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_12", ui_page_1_widget_12, "进水阀 · 关闭");
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "○ 阀门关闭");
}

/* from custom/events.lua */
void on_widget_11_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_valvest;
    if ((s == 0)) {
    state_valvest = 1;
    ui_devreg_set("valve_1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_RUN); };
    ui_devreg_set("valve_ctrl", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_40)) { dev_set_state(ui_page_2_widget_40, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_12", ui_page_1_widget_12, "进水阀 · 开 78%");
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "● 开度调节中");
    } else {
    state_valvest = 0;
    ui_devreg_set("valve_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_STOP); };
    ui_devreg_set("valve_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_40)) { dev_set_state(ui_page_2_widget_40, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_12", ui_page_1_widget_12, "进水阀 · 关闭");
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "○ 阀门关闭");
    }
}

/* from custom/events.lua */
void on_widget_13_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_fanst = 0;
    ui_devreg_set("fan_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
    ui_devreg_set("fan_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_49)) { dev_set_state(ui_page_2_widget_49, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "通风机 · 待机");
    ui_wreg_set_text("ui_page_2_widget_50", ui_page_2_widget_50, "○ 待机 · 0 rpm");
}

/* from custom/events.lua */
void on_widget_13_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_fanst;
    if ((s == 1)) {
    state_fanst = 0;
    ui_devreg_set("fan_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
    ui_devreg_set("fan_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_49)) { dev_set_state(ui_page_2_widget_49, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "通风机 · 待机");
    ui_wreg_set_text("ui_page_2_widget_50", ui_page_2_widget_50, "○ 待机 · 0 rpm");
    } else {
    state_fanst = 1;
    ui_devreg_set("fan_1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_RUN); };
    ui_devreg_set("fan_ctrl", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_49)) { dev_set_state(ui_page_2_widget_49, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "通风机 · 运行");
    ui_wreg_set_text("ui_page_2_widget_50", ui_page_2_widget_50, "● 运行中 · 960 rpm");
    }
}

/* from custom/events.lua */
void on_widget_15_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pump2st = 0;
    ui_devreg_set("pump_2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_16", ui_page_1_widget_16, "2 号泵 · 待机");
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_pump2st;
    if ((s == 0)) {
    state_pump2st = 1;
    ui_devreg_set("pump_2", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_16", ui_page_1_widget_16, "2 号泵 · 运行中");
    } else {
    state_pump2st = 0;
    ui_devreg_set("pump_2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_16", ui_page_1_widget_16, "2 号泵 · 待机");
    }
}

/* from custom/events.lua */
void on_widget_20_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_21_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_22_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_23_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_29_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_62_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_53_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_2_widget_51) ? ui_safe_get_value(ui_page_2_widget_51) : 0);
    ui_wreg_set_value("ui_page_2_widget_42", ui_page_2_widget_42, (int32_t)(v));
    state_valvest = 1;
    ui_devreg_set("valve_ctrl", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_40)) { dev_set_state(ui_page_2_widget_40, DEV_STATE_RUN); };
    ui_devreg_set("valve_1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_12", ui_page_1_widget_12, "进水阀 · 开 78%");
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "● 开度调节中");
    ui_wreg_set_text_fmt("ui_page_2_widget_52", ui_page_2_widget_52, "已下发开度 %s%%", _lua_tostr(v));
    ui_wreg_set_text("ui_page_2_widget_30", ui_page_2_widget_30, "● 指令已下发 · 闸门执行中");
}

/* from custom/events.lua */
void on_widget_27_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if ((ui_obj_alive(ui_page_2_widget_27) ? ui_safe_has_state(ui_page_2_widget_27, LV_STATE_CHECKED) : false)) {
    ui_wreg_set_text("ui_page_2_widget_26", ui_page_2_widget_26, "调度模式 · 自动");
    ui_wreg_set_text("ui_page_2_widget_30", ui_page_2_widget_30, "● 自动调度已开启 · 按水位联锁");
    } else {
    ui_wreg_set_text("ui_page_2_widget_26", ui_page_2_widget_26, "调度模式 · 手动");
    ui_wreg_set_text("ui_page_2_widget_30", ui_page_2_widget_30, "● 手动模式 · 请人工确认启停");
    }
}

/* from custom/events.lua */
void on_widget_64_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_61", ui_page_3_widget_61, "未处理 3 · 今日新增 5 · 已恢复 12");
    ui_wreg_set_text("ui_page_3_widget_63", ui_page_3_widget_63, "筛选 · 全部级别");
}

/* from custom/events.lua */
void on_widget_65_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_61", ui_page_3_widget_61, "未处理 1 · 今日新增 2 · 已恢复 12");
    ui_wreg_set_text("ui_page_3_widget_63", ui_page_3_widget_63, "筛选 · 仅红色汛情");
}

/* from custom/events.lua */
void on_widget_74_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_61", ui_page_3_widget_61, "未处理 2 · 今日新增 5 · 已恢复 13");
    ui_wreg_set_text("ui_page_3_widget_67", ui_page_3_widget_67, "● 橙色 · 南渠水位超限 · 已确认");
    ui_wreg_set_checked("ui_page_3_widget_68", ui_page_3_widget_68, (false) != 0);
}

/* from custom/events.lua */
void on_widget_57_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    state_valvest = 0;
    state_fanst = 0;
    state_pump2st = 0;
    ui_devreg_set("pump_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_STOP); };
    ui_devreg_set("pump_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
    ui_devreg_set("valve_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_STOP); };
    ui_devreg_set("valve_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_40)) { dev_set_state(ui_page_2_widget_40, DEV_STATE_STOP); };
    ui_devreg_set("fan_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
    ui_devreg_set("fan_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_49)) { dev_set_state(ui_page_2_widget_49, DEV_STATE_STOP); };
    ui_devreg_set("pump_2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "1 号泵 · 待机");
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "○ 待机 · 0 rpm");
    ui_wreg_set_text("ui_page_1_widget_12", ui_page_1_widget_12, "进水阀 · 关闭");
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "○ 阀门关闭");
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "通风机 · 待机");
    ui_wreg_set_text("ui_page_2_widget_50", ui_page_2_widget_50, "○ 待机 · 0 rpm");
    ui_wreg_set_text("ui_page_1_widget_16", ui_page_1_widget_16, "2 号泵 · 待机");
    ui_wreg_set_text("ui_page_2_widget_30", ui_page_2_widget_30, "⚠ 急停已触发 · 全站机组停机");
}

/* from custom/events.lua */
void on_widget_58_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    state_valvest = 0;
    state_fanst = 0;
    state_pump2st = 0;
    ui_devreg_set("pump_1", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_RESET); };
    ui_devreg_set("pump_ctrl", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_RESET); };
    ui_devreg_set("valve_1", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_RESET); };
    ui_devreg_set("valve_ctrl", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_40)) { dev_set_state(ui_page_2_widget_40, DEV_STATE_RESET); };
    ui_devreg_set("fan_1", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_RESET); };
    ui_devreg_set("fan_ctrl", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_49)) { dev_set_state(ui_page_2_widget_49, DEV_STATE_RESET); };
    ui_devreg_set("pump_2", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "1 号泵 · 待机");
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "● 已复位待命");
    ui_wreg_set_text("ui_page_1_widget_12", ui_page_1_widget_12, "进水阀 · 关闭");
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "● 已复位待命");
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "通风机 · 待机");
    ui_wreg_set_text("ui_page_2_widget_50", ui_page_2_widget_50, "● 已复位待命");
    ui_wreg_set_text("ui_page_1_widget_16", ui_page_1_widget_16, "2 号泵 · 待机");
    ui_wreg_set_text("ui_page_2_widget_30", ui_page_2_widget_30, "● 全站已复位 · 等待启机");
}

/* from custom/events.lua */
void on_widget_49_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_fanst = 0;
    ui_devreg_set("fan_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_49)) { dev_set_state(ui_page_2_widget_49, DEV_STATE_STOP); };
    ui_devreg_set("fan_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "通风机 · 待机");
    ui_wreg_set_text("ui_page_2_widget_50", ui_page_2_widget_50, "○ 待机 · 0 rpm");
}

/* from custom/events.lua */
void on_widget_40_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_valvest = 0;
    ui_devreg_set("valve_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_40)) { dev_set_state(ui_page_2_widget_40, DEV_STATE_STOP); };
    ui_devreg_set("valve_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_12", ui_page_1_widget_12, "进水阀 · 关闭");
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "○ 阀门关闭");
}

/* from custom/events.lua */
void on_widget_33_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    ui_devreg_set("pump_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
    ui_devreg_set("pump_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "1 号泵 · 待机");
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "○ 待机 · 0 rpm");
}

/* from custom/events.lua */
void on_widget_33_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_pumpst;
    if ((s == 0)) {
    state_pumpst = 1;
    ui_devreg_set("pump_ctrl", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_RUN); };
    ui_devreg_set("pump_1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "1 号泵 · 运行中");
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "● 运行中 · 1450 rpm");
    } else {
    state_pumpst = 0;
    ui_devreg_set("pump_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
    ui_devreg_set("pump_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "1 号泵 · 待机");
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "○ 待机 · 0 rpm");
    }
}

/* from custom/events.lua */
void on_widget_40_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_valvest;
    if ((s == 0)) {
    state_valvest = 1;
    ui_devreg_set("valve_ctrl", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_40)) { dev_set_state(ui_page_2_widget_40, DEV_STATE_RUN); };
    ui_devreg_set("valve_1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_12", ui_page_1_widget_12, "进水阀 · 开 78%");
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "● 开度调节中");
    } else {
    state_valvest = 0;
    ui_devreg_set("valve_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_40)) { dev_set_state(ui_page_2_widget_40, DEV_STATE_STOP); };
    ui_devreg_set("valve_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_12", ui_page_1_widget_12, "进水阀 · 关闭");
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "○ 阀门关闭");
    }
}

/* from custom/events.lua */
void on_widget_49_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_fanst;
    if ((s == 1)) {
    state_fanst = 0;
    ui_devreg_set("fan_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_49)) { dev_set_state(ui_page_2_widget_49, DEV_STATE_STOP); };
    ui_devreg_set("fan_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "通风机 · 待机");
    ui_wreg_set_text("ui_page_2_widget_50", ui_page_2_widget_50, "○ 待机 · 0 rpm");
    } else {
    state_fanst = 1;
    ui_devreg_set("fan_ctrl", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_49)) { dev_set_state(ui_page_2_widget_49, DEV_STATE_RUN); };
    ui_devreg_set("fan_1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "通风机 · 运行");
    ui_wreg_set_text("ui_page_2_widget_50", ui_page_2_widget_50, "● 运行中 · 960 rpm");
    }
}

/* from custom/events.lua */
void on_widget_56_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_fanst = 0;
    ui_devreg_set("fan_ctrl", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_49)) { dev_set_state(ui_page_2_widget_49, DEV_STATE_RESET); };
    ui_devreg_set("fan_1", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "通风机 · 待机");
    ui_wreg_set_text("ui_page_2_widget_50", ui_page_2_widget_50, "● 已复位待命");
}

/* from custom/events.lua */
void on_widget_54_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_fanst = 1;
    ui_devreg_set("fan_ctrl", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_49)) { dev_set_state(ui_page_2_widget_49, DEV_STATE_RUN); };
    ui_devreg_set("fan_1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "通风机 · 运行");
    ui_wreg_set_text("ui_page_2_widget_50", ui_page_2_widget_50, "● 运行中 · 960 rpm");
}

/* from custom/events.lua */
void on_widget_55_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_fanst = 0;
    ui_devreg_set("fan_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_49)) { dev_set_state(ui_page_2_widget_49, DEV_STATE_STOP); };
    ui_devreg_set("fan_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "通风机 · 待机");
    ui_wreg_set_text("ui_page_2_widget_50", ui_page_2_widget_50, "○ 待机 · 0 rpm");
}

/* from custom/events.lua */
void on_widget_37_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    ui_devreg_set("pump_ctrl", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_RESET); };
    ui_devreg_set("pump_1", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "1 号泵 · 待机");
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "● 已复位待命");
}

/* from custom/events.lua */
void on_widget_35_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 1;
    ui_devreg_set("pump_ctrl", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_RUN); };
    ui_devreg_set("pump_1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "1 号泵 · 运行中");
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "● 运行中 · 1450 rpm");
}

/* from custom/events.lua */
void on_widget_36_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    ui_devreg_set("pump_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
    ui_devreg_set("pump_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "1 号泵 · 待机");
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "○ 待机 · 0 rpm");
}

/* from custom/events.lua */
void on_widget_45_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_valvest = 0;
    ui_devreg_set("valve_ctrl", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_40)) { dev_set_state(ui_page_2_widget_40, DEV_STATE_STOP); };
    ui_devreg_set("valve_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_12", ui_page_1_widget_12, "进水阀 · 关闭");
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "○ 阀门关闭");
}

/* from custom/events.lua */
void on_widget_44_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_valvest = 1;
    ui_devreg_set("valve_ctrl", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_40)) { dev_set_state(ui_page_2_widget_40, DEV_STATE_RUN); };
    ui_devreg_set("valve_1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_12", ui_page_1_widget_12, "进水阀 · 开 78%");
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "● 开度调节中");
}

/* from custom/events.lua */
void on_widget_46_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_valvest = 0;
    ui_devreg_set("valve_ctrl", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_40)) { dev_set_state(ui_page_2_widget_40, DEV_STATE_RESET); };
    ui_devreg_set("valve_1", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_1_widget_12", ui_page_1_widget_12, "进水阀 · 关闭");
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "● 已复位待命");
}

