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

static char _lua_ts[64];
static const char * _lua_tostr(double v) {
    snprintf(_lua_ts, sizeof(_lua_ts), "%g", v);
    return _lua_ts;
}

/* from custom/events.lua */
void on_widget_8_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("valve_a", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_15)) { dev_set_state(ui_page_2_widget_15, DEV_STATE_RUN); };
    ui_devreg_set("valve_b", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_16)) { dev_set_state(ui_page_2_widget_16, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_7", ui_page_1_widget_7, "● 全部阀区灌溉中");
    ui_wreg_set_text("ui_page_1_widget_2", ui_page_1_widget_2, "运行中 2 区");
}

/* from custom/events.lua */
void on_widget_9_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("valve_a", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_15)) { dev_set_state(ui_page_2_widget_15, DEV_STATE_STOP); };
    ui_devreg_set("valve_b", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_16)) { dev_set_state(ui_page_2_widget_16, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_1_widget_7", ui_page_1_widget_7, "○ 全部阀区已关闭");
    ui_wreg_set_text("ui_page_1_widget_2", ui_page_1_widget_2, "待机 0 区");
}

/* from custom/events.lua */
void on_widget_10_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(220), 0);
}

/* from custom/events.lua */
void on_widget_11_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(220), 0);
}

/* from custom/events.lua */
void on_widget_12_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(220), 0);
}

/* from custom/events.lua */
void on_widget_14_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(220), 0);
}

/* from custom/events.lua */
void on_widget_29_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(220), 0);
}

/* from custom/events.lua */
void on_widget_22_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("valve_a", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_15)) { dev_set_state(ui_page_2_widget_15, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_17", ui_page_2_widget_17, "● 运行中");
}

/* from custom/events.lua */
void on_widget_23_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("valve_a", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_15)) { dev_set_state(ui_page_2_widget_15, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_17", ui_page_2_widget_17, "○ 已关闭");
}

/* from custom/events.lua */
void on_widget_24_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("valve_a", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_15)) { dev_set_state(ui_page_2_widget_15, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_2_widget_17", ui_page_2_widget_17, "◆ 已复位");
}

/* from custom/events.lua */
void on_widget_25_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("valve_b", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_16)) { dev_set_state(ui_page_2_widget_16, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_18", ui_page_2_widget_18, "● 运行中");
}

/* from custom/events.lua */
void on_widget_26_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("valve_b", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_16)) { dev_set_state(ui_page_2_widget_16, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_18", ui_page_2_widget_18, "○ 已关闭");
}

/* from custom/events.lua */
void on_widget_27_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("valve_b", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_16)) { dev_set_state(ui_page_2_widget_16, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_2_widget_18", ui_page_2_widget_18, "◆ 已复位");
}

/* from custom/events.lua */
void on_widget_21_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_2_widget_21) ? ui_safe_get_value(ui_page_2_widget_21) : 0);
    ui_wreg_set_text_fmt("ui_page_2_widget_19", ui_page_2_widget_19, "%s %%", _lua_tostr(v));
    ui_wreg_set_value("ui_page_2_widget_20", ui_page_2_widget_20, (int32_t)(v));
    if(ui_obj_alive(ui_page_2_widget_15)) { dev_set_level(ui_page_2_widget_15, (int32_t)(v)); };
}

/* from custom/events.lua */
void on_widget_39_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_36", ui_page_3_widget_36, "✓ 计划已保存");
    ui_wreg_set_text("ui_page_3_widget_35", ui_page_3_widget_35, "每日 2 次 · 共 36 分钟");
}

/* from custom/events.lua */
void on_widget_37_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_checked("ui_page_3_widget_31", ui_page_3_widget_31, (true) != 0);
    ui_wreg_set_text("ui_page_3_widget_30", ui_page_3_widget_30, "自动灌溉 · 开");
}

/* from custom/events.lua */
void on_widget_38_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_checked("ui_page_3_widget_31", ui_page_3_widget_31, (false) != 0);
    ui_wreg_set_text("ui_page_3_widget_30", ui_page_3_widget_30, "自动灌溉 · 关");
}

/* from custom/events.lua */
void on_widget_31_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if ((ui_obj_alive(ui_page_3_widget_31) ? ui_safe_has_state(ui_page_3_widget_31, LV_STATE_CHECKED) : false)) {
    ui_wreg_set_text("ui_page_3_widget_30", ui_page_3_widget_30, "自动灌溉 · 开");
    } else {
    ui_wreg_set_text("ui_page_3_widget_30", ui_page_3_widget_30, "自动灌溉 · 关");
    }
}

/* from custom/events.lua */
void on_widget_47_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_43", ui_page_4_widget_43, "✓ 缺水告警已确认");
    ui_wreg_set_text("ui_page_4_widget_42", ui_page_4_widget_42, "未处理 1 项");
}

/* from custom/events.lua */
void on_widget_48_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_43", ui_page_4_widget_43, "○ 告警列表已清空");
    ui_wreg_set_text("ui_page_4_widget_42", ui_page_4_widget_42, "未处理 0 项");
}

/* from custom/events.lua */
void on_widget_41_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(220), 0);
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("valve_a", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("valve_a", _tgnxt); if(ui_obj_alive(ui_page_2_widget_15)) { dev_set_state(ui_page_2_widget_15, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("valve_b", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("valve_b", _tgnxt); if(ui_obj_alive(ui_page_2_widget_16)) { dev_set_state(ui_page_2_widget_16, _tgnxt); }; };
}

