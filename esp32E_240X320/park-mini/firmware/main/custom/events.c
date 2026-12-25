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

static double state_ac = 0.0;
static double state_light = 0.0;
static char state_saved[96] = "";

static char _lua_ts[64];
static const char * _lua_tostr(double v) {
    snprintf(_lua_ts, sizeof(_lua_ts), "%g", v);
    return _lua_ts;
}

/* from custom/events.lua */
void on_widget_11_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_12_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_13_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_14_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "⚠ 2 号配电柜负载偏高");
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_32_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_41_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_18_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_value("ui_page_2_widget_19", ui_page_2_widget_19, (int32_t)((ui_obj_alive(ui_page_2_widget_18) ? ui_safe_get_value(ui_page_2_widget_18) : 0)));
    ui_wreg_set_text_fmt("ui_page_2_widget_17", ui_page_2_widget_17, "空调 %s%%", _lua_tostr((ui_obj_alive(ui_page_2_widget_18) ? ui_safe_get_value(ui_page_2_widget_18) : 0)));
    state_ac = (ui_obj_alive(ui_page_2_widget_18) ? ui_safe_get_value(ui_page_2_widget_18) : 0);
}

/* from custom/events.lua */
void on_widget_21_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_value("ui_page_2_widget_22", ui_page_2_widget_22, (int32_t)((ui_obj_alive(ui_page_2_widget_21) ? ui_safe_get_value(ui_page_2_widget_21) : 0)));
    ui_wreg_set_text_fmt("ui_page_2_widget_20", ui_page_2_widget_20, "照明 %s%%", _lua_tostr((ui_obj_alive(ui_page_2_widget_21) ? ui_safe_get_value(ui_page_2_widget_21) : 0)));
    state_light = (ui_obj_alive(ui_page_2_widget_21) ? ui_safe_get_value(ui_page_2_widget_21) : 0);
}

/* from custom/events.lua */
void on_widget_38_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if (((ui_obj_alive(ui_page_3_widget_38) ? ui_safe_has_state(ui_page_3_widget_38, LV_STATE_CHECKED) : false) == true)) {
    ui_wreg_set_text("ui_page_3_widget_37", ui_page_3_widget_37, "● 错峰已启用");
    } else {
    ui_wreg_set_text("ui_page_3_widget_37", ui_page_3_widget_37, "○ 错峰已关闭");
    }
}

/* from custom/events.lua */
void on_widget_43_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if (((ui_obj_alive(ui_page_4_widget_43) ? ui_safe_has_state(ui_page_4_widget_43, LV_STATE_CHECKED) : false) == true)) {
    ui_wreg_set_text("ui_page_4_widget_42", ui_page_4_widget_42, "● 智能调度开");
    } else {
    ui_wreg_set_text("ui_page_4_widget_42", ui_page_4_widget_42, "○ 智能调度关");
    }
}

/* from custom/events.lua */
void on_widget_49_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_48", ui_page_4_widget_48, "✓ 节能策略已保存");
    snprintf(state_saved, sizeof(state_saved), "%s", "1");
}

/* from custom/events.lua */
void on_widget_36_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_34", ui_page_3_widget_34, "本周 6,420 kWh ↓4.6%");
    ui_wreg_set_text("ui_page_3_widget_33", ui_page_3_widget_33, "本周负荷");
}

/* from custom/events.lua */
void on_widget_35_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_34", ui_page_3_widget_34, "今日 1,180 kWh ↑2.1%");
    ui_wreg_set_text("ui_page_3_widget_33", ui_page_3_widget_33, "今日负荷");
}

/* from custom/events.lua */
void on_widget_24_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_hvac", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_24)) { dev_set_state(ui_page_2_widget_24, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "暖通机组启动中");
}

/* from custom/events.lua */
void on_widget_46_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_value("ui_page_4_widget_47", ui_page_4_widget_47, (int32_t)((ui_obj_alive(ui_page_4_widget_46) ? ui_safe_get_value(ui_page_4_widget_46) : 0)));
    ui_wreg_set_text_fmt("ui_page_4_widget_45", ui_page_4_widget_45, "目标节电 %s%%", _lua_tostr((ui_obj_alive(ui_page_4_widget_46) ? ui_safe_get_value(ui_page_4_widget_46) : 0)));
}

/* from custom/events.lua */
void on_widget_44_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_48", ui_page_4_widget_48, "● 已选策略待保存");
}

/* from custom/events.lua */
void on_widget_30_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_39_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_50_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

