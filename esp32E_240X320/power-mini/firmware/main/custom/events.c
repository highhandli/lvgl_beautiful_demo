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

static char _lua_ts[64];
static const char * _lua_tostr(double v) {
    snprintf(_lua_ts, sizeof(_lua_ts), "%g", v);
    return _lua_ts;
}

/* from custom/events.lua */
void on_widget_17_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_18_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_19_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_26_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_43_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_44_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_57_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_58_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_21_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if (((double)lv_roller_get_selected(lv_event_get_target(e)) == 0)) {
    if(ui_obj_alive(ui_page_2_widget_22)) { { static lv_coord_t _sd[] = {76,77,59,52,32,27,16,14,29,38}; ui_set_series(ui_page_2_widget_22, _sd, 10); }; };
    } else if (((double)lv_roller_get_selected(lv_event_get_target(e)) == 1)) {
    if(ui_obj_alive(ui_page_2_widget_22)) { { static lv_coord_t _sd[] = {35,60,63,51,34,19,16,19,35,57}; ui_set_series(ui_page_2_widget_22, _sd, 10); }; };
    } else if (((double)lv_roller_get_selected(lv_event_get_target(e)) == 2)) {
    if(ui_obj_alive(ui_page_2_widget_22)) { { static lv_coord_t _sd[] = {69,70,30,14,24,53,81,57,25,7}; ui_set_series(ui_page_2_widget_22, _sd, 10); }; };
    }
    double p = (ui_obj_alive(ui_page_2_widget_21) ? ui_safe_get_selected(ui_page_2_widget_21) : 0);
    if ((p == 0)) {
    ui_wreg_set_text("ui_page_2_widget_25", ui_page_2_widget_25, "今日峰值 42.6 kW");
    } else if ((p == 1)) {
    ui_wreg_set_text("ui_page_2_widget_25", ui_page_2_widget_25, "本周峰值 48.1 kW");
    } else {
    ui_wreg_set_text("ui_page_2_widget_25", ui_page_2_widget_25, "本月峰值 51.9 kW");
    }
}

/* from custom/events.lua */
void on_widget_35_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_3_widget_35) ? ui_safe_get_value(ui_page_3_widget_35) : 0);
    ui_wreg_set_text_fmt("ui_page_3_widget_34", ui_page_3_widget_34, "空调回路 %s %%", _lua_tostr(v));
    ui_wreg_set_value("ui_page_3_widget_36", ui_page_3_widget_36, (int32_t)(v));
    if(ui_obj_alive(ui_page_3_widget_28)) { dev_set_level(ui_page_3_widget_28, (int32_t)(v)); };
}

/* from custom/events.lua */
void on_widget_38_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_3_widget_38) ? ui_safe_get_value(ui_page_3_widget_38) : 0);
    ui_wreg_set_text_fmt("ui_page_3_widget_37", ui_page_3_widget_37, "照明 %s %%", _lua_tostr(v));
    if(ui_obj_alive(ui_page_3_widget_28)) { dev_set_level(ui_page_3_widget_28, (int32_t)(v)); };
}

/* from custom/events.lua */
void on_widget_31_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ahu_dev", DEV_STATE_RUN); if(ui_obj_alive(ui_page_3_widget_28)) { dev_set_state(ui_page_3_widget_28, DEV_STATE_RUN); };
    ui_wreg_set_checked("ui_page_3_widget_30", ui_page_3_widget_30, (true) != 0);
    ui_wreg_set_text("ui_page_3_widget_29", ui_page_3_widget_29, "● 运行中");
}

/* from custom/events.lua */
void on_widget_32_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ahu_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_28)) { dev_set_state(ui_page_3_widget_28, DEV_STATE_STOP); };
    ui_wreg_set_checked("ui_page_3_widget_30", ui_page_3_widget_30, (false) != 0);
    ui_wreg_set_text("ui_page_3_widget_29", ui_page_3_widget_29, "○ 已停止");
}

/* from custom/events.lua */
void on_widget_33_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ahu_dev", DEV_STATE_RESET); if(ui_obj_alive(ui_page_3_widget_28)) { dev_set_state(ui_page_3_widget_28, DEV_STATE_RESET); };
    ui_wreg_set_checked("ui_page_3_widget_30", ui_page_3_widget_30, (false) != 0);
    ui_wreg_set_text("ui_page_3_widget_29", ui_page_3_widget_29, "○ 已复位");
}

/* from custom/events.lua */
void on_widget_40_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ahu_dev", DEV_STATE_RUN); if(ui_obj_alive(ui_page_3_widget_28)) { dev_set_state(ui_page_3_widget_28, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_3_widget_37", ui_page_3_widget_37, "照明运行中");
}

/* from custom/events.lua */
void on_widget_41_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ahu_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_28)) { dev_set_state(ui_page_3_widget_28, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_3_widget_37", ui_page_3_widget_37, "照明已停止");
}

/* from custom/events.lua */
void on_widget_42_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ahu_dev", DEV_STATE_RESET); if(ui_obj_alive(ui_page_3_widget_28)) { dev_set_state(ui_page_3_widget_28, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_3_widget_37", ui_page_3_widget_37, "照明已复位");
}

/* from custom/events.lua */
void on_widget_50_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if ((ui_obj_alive(ui_page_4_widget_50) ? ui_safe_has_state(ui_page_4_widget_50, LV_STATE_CHECKED) : false)) {
    ui_wreg_set_text("ui_page_4_widget_51", ui_page_4_widget_51, "节电策略已开启，峰值自动削峰");
    } else {
    ui_wreg_set_text("ui_page_4_widget_51", ui_page_4_widget_51, "节电策略已关闭，按原计划运行");
    }
}

/* from custom/events.lua */
void on_widget_54_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if ((ui_obj_alive(ui_page_4_widget_54) ? ui_safe_has_state(ui_page_4_widget_54, LV_STATE_CHECKED) : false)) {
    ui_wreg_set_text("ui_page_4_widget_55", ui_page_4_widget_55, "超限提醒已开启");
    } else {
    ui_wreg_set_text("ui_page_4_widget_55", ui_page_4_widget_55, "超限提醒已静默");
    }
}

/* from custom/events.lua */
void on_widget_47_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_4_widget_47) ? ui_safe_get_value(ui_page_4_widget_47) : 0);
    ui_wreg_set_text_fmt("ui_page_4_widget_46", ui_page_4_widget_46, "告警阈值 %s kW", _lua_tostr(v));
}

/* from custom/events.lua */
void on_widget_56_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_value("ui_page_4_widget_47", ui_page_4_widget_47, (int32_t)(40));
    ui_wreg_set_value("ui_page_3_widget_35", ui_page_3_widget_35, (int32_t)(60));
    ui_wreg_set_value("ui_page_3_widget_38", ui_page_3_widget_38, (int32_t)(45));
    ui_wreg_set_text("ui_page_4_widget_46", ui_page_4_widget_46, "告警阈值 40 kW");
    ui_wreg_set_text("ui_page_4_widget_51", ui_page_4_widget_51, "已恢复默认能耗策略");
}

/* from custom/events.lua */
void on_widget_28_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("ahu_dev", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("ahu_dev", _tgnxt); if(ui_obj_alive(ui_page_3_widget_28)) { dev_set_state(ui_page_3_widget_28, _tgnxt); }; };
}

