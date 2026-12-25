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
void on_widget_7_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("agv_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_7)) { dev_set_state(ui_page_1_widget_7, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_7_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("agv_main", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("agv_main", _tgnxt); if(ui_obj_alive(ui_page_1_widget_7)) { dev_set_state(ui_page_1_widget_7, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_8_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("conveyor_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_8)) { dev_set_state(ui_page_1_widget_8, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_8_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("conveyor_main", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("conveyor_main", _tgnxt); if(ui_obj_alive(ui_page_1_widget_8)) { dev_set_state(ui_page_1_widget_8, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_9_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("robot_arm_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_9_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("robot_arm_main", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("robot_arm_main", _tgnxt); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_10_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("jam_detect_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_10)) { dev_set_state(ui_page_1_widget_10, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_13_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_14_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_32_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_40_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_50_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_64_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_19_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("agv_c2", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_18)) { dev_set_state(ui_page_2_widget_18, DEV_STATE_RUN); };
}

/* from custom/events.lua */
void on_widget_20_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("agv_c2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_18)) { dev_set_state(ui_page_2_widget_18, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_21_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("agv_c2", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_18)) { dev_set_state(ui_page_2_widget_18, DEV_STATE_RESET); };
}

/* from custom/events.lua */
void on_widget_23_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("conveyor_c", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, DEV_STATE_RUN); };
}

/* from custom/events.lua */
void on_widget_24_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("conveyor_c", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_25_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("conveyor_c", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, DEV_STATE_RESET); };
}

/* from custom/events.lua */
void on_widget_27_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("robot_arm_c", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_26)) { dev_set_state(ui_page_2_widget_26, DEV_STATE_RUN); };
}

/* from custom/events.lua */
void on_widget_28_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("robot_arm_c", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_26)) { dev_set_state(ui_page_2_widget_26, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_29_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("robot_arm_c", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_26)) { dev_set_state(ui_page_2_widget_26, DEV_STATE_RESET); };
}

/* from custom/events.lua */
void on_widget_31_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_2_widget_30", ui_page_2_widget_30, "%s %%", _lua_tostr((ui_obj_alive(ui_page_2_widget_31) ? ui_safe_get_value(ui_page_2_widget_31) : 0)));
}

/* from custom/events.lua */
void on_widget_38_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_35", ui_page_3_widget_35, "已扫 12 件 · 待扫 1 件");
}

/* from custom/events.lua */
void on_widget_39_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_37", ui_page_3_widget_37, "✓ 已提交至 WMS");
}

/* from custom/events.lua */
void on_widget_63_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_62", ui_page_5_widget_62, "✓ 参数已保存");
}

/* from custom/events.lua */
void on_widget_26_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("robot_arm_c", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_26)) { dev_set_state(ui_page_2_widget_26, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_22_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("conveyor_c", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_18_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("agv_c2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_18)) { dev_set_state(ui_page_2_widget_18, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_18_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("agv_c2", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("agv_c2", _tgnxt); if(ui_obj_alive(ui_page_2_widget_18)) { dev_set_state(ui_page_2_widget_18, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_22_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("conveyor_c", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("conveyor_c", _tgnxt); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_26_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("robot_arm_c", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("robot_arm_c", _tgnxt); if(ui_obj_alive(ui_page_2_widget_26)) { dev_set_state(ui_page_2_widget_26, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_48_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("✓ 确认处理 · 已执行");
}

/* from custom/events.lua */
void on_widget_49_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("○ 忽略 · 已执行");
}

