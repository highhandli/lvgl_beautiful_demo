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

static void ui_set_series(lv_obj_t * ch, lv_coord_t * arr, int32_t n) {
    lv_chart_series_t * ser;
    if(!ch || !arr || n <= 0) return;
    ser = lv_chart_get_series_next(ch, NULL);
    if(!ser) return;
    lv_chart_set_point_count(ch, n);
#if defined(LVGL_VERSION_MAJOR) && (LVGL_VERSION_MAJOR > 9 || (LVGL_VERSION_MAJOR == 9 && LVGL_VERSION_MINOR >= 3))
    lv_chart_set_series_ext_y_array(ch, ser, arr);
#else
    lv_chart_set_ext_y_array(ch, ser, arr);
#endif
    lv_chart_refresh(ch);
}

/* from custom/events.lua */
void on_widget_10_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("换挡 ▶ · 已执行");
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
void on_widget_24_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_25_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_27_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_43_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_56_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_75_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_40_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_41_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_53_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_54_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_72_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_73_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_44_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if (((double)lv_roller_get_selected(lv_event_get_target(e)) == 0)) {
    if(ui_obj_alive(ui_page_3_widget_50)) { { static lv_coord_t _sd[] = {56,58,42,47,39,33,25,25,25,27}; ui_set_series(ui_page_3_widget_50, _sd, 10); }; };
    } else if (((double)lv_roller_get_selected(lv_event_get_target(e)) == 1)) {
    if(ui_obj_alive(ui_page_3_widget_50)) { { static lv_coord_t _sd[] = {48,22,5,5,17,39,56,67,43,27}; ui_set_series(ui_page_3_widget_50, _sd, 10); }; };
    } else if (((double)lv_roller_get_selected(lv_event_get_target(e)) == 2)) {
    if(ui_obj_alive(ui_page_3_widget_50)) { { static lv_coord_t _sd[] = {66,48,20,5,9,51,70,48,7,5}; ui_set_series(ui_page_3_widget_50, _sd, 10); }; };
    }
    double v = (ui_obj_alive(ui_page_3_widget_44) ? ui_safe_get_selected(ui_page_3_widget_44) : 0);
    if ((v == 0)) {
    v = 0;
    }
    if ((v == 0)) {
    ui_wreg_set_text("ui_page_3_widget_46", ui_page_3_widget_46, "里程 8 km");
    ui_wreg_set_text("ui_page_3_widget_47", ui_page_3_widget_47, "时长 24 分钟");
    } else if ((v == 1)) {
    ui_wreg_set_text("ui_page_3_widget_46", ui_page_3_widget_46, "里程 15 km");
    ui_wreg_set_text("ui_page_3_widget_47", ui_page_3_widget_47, "时长 45 分钟");
    } else {
    ui_wreg_set_text("ui_page_3_widget_46", ui_page_3_widget_46, "里程 24 km");
    ui_wreg_set_text("ui_page_3_widget_47", ui_page_3_widget_47, "时长 78 分钟");
    }
}

/* from custom/events.lua */
void on_widget_58_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("motor_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_58)) { dev_set_state(ui_page_4_widget_58, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_58_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("motor_main", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("motor_main", _tgnxt); if(ui_obj_alive(ui_page_4_widget_58)) { dev_set_state(ui_page_4_widget_58, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_67_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("motor_main", DEV_STATE_RESET); if(ui_obj_alive(ui_page_4_widget_58)) { dev_set_state(ui_page_4_widget_58, DEV_STATE_RESET); };
    ui_toast("◇ 复位故障 · 已复位");
}

/* from custom/events.lua */
void on_widget_65_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("motor_main", DEV_STATE_RUN); if(ui_obj_alive(ui_page_4_widget_58)) { dev_set_state(ui_page_4_widget_58, DEV_STATE_RUN); };
    ui_toast("启动电机 · 已启动");
}

/* from custom/events.lua */
void on_widget_66_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("motor_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_58)) { dev_set_state(ui_page_4_widget_58, DEV_STATE_STOP); };
    ui_toast("停止 · 已停止");
}

