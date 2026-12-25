/* events.c - event handler implementations. Preserved across
 * regeneration; new handlers are appended, never removed. */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include "custom.h"
#include "ui/ui_ai.h"
#if defined(__has_include) && __has_include("devcomp.h")
#include "devcomp.h"
#endif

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
void on_widget_8_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_9_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_10_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_19_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_32_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_44_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_13_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if (((double)lv_roller_get_selected(lv_event_get_target(e)) == 0)) {
    if(ui_obj_alive(ui_page_2_widget_16)) { { static lv_coord_t _sd[] = {31,24,11,15,14,7,15,25,33,37}; ui_set_series(ui_page_2_widget_16, _sd, 10); }; };
    } else if (((double)lv_roller_get_selected(lv_event_get_target(e)) == 1)) {
    if(ui_obj_alive(ui_page_2_widget_16)) { { static lv_coord_t _sd[] = {45,72,82,71,46,23,16,17,37,67}; ui_set_series(ui_page_2_widget_16, _sd, 10); }; };
    } else if (((double)lv_roller_get_selected(lv_event_get_target(e)) == 2)) {
    if(ui_obj_alive(ui_page_2_widget_16)) { { static lv_coord_t _sd[] = {82,61,16,6,33,71,73,46,16,12}; ui_set_series(ui_page_2_widget_16, _sd, 10); }; };
    }
    double v = (ui_obj_alive(ui_page_2_widget_13) ? ui_safe_get_selected(ui_page_2_widget_13) : 0);
    if ((v == 0)) {
    ui_wreg_set_text("ui_page_2_widget_14", ui_page_2_widget_14, "42.6 kWh");
    ui_wreg_set_text("ui_page_2_widget_15", ui_page_2_widget_15, "峰值 0.31 kW");
    } else if ((v == 1)) {
    ui_wreg_set_text("ui_page_2_widget_14", ui_page_2_widget_14, "28.4 kWh");
    ui_wreg_set_text("ui_page_2_widget_15", ui_page_2_widget_15, "峰值 0.22 kW");
    } else {
    ui_wreg_set_text("ui_page_2_widget_14", ui_page_2_widget_14, "15.2 kWh");
    ui_wreg_set_text("ui_page_2_widget_15", ui_page_2_widget_15, "峰值 0.11 kW");
    }
}

/* from custom/events.lua */
void on_widget_22_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_3_widget_23", ui_page_3_widget_23, "%g kW", (ui_obj_alive(ui_page_3_widget_22) ? ui_safe_get_value(ui_page_3_widget_22) : 0));
    ui_wreg_set_value("ui_page_3_widget_28", ui_page_3_widget_28, (int32_t)((ui_obj_alive(ui_page_3_widget_22) ? ui_safe_get_value(ui_page_3_widget_22) : 0)));
}

/* from custom/events.lua */
void on_widget_25_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_3_widget_26", ui_page_3_widget_26, "%g %%", (ui_obj_alive(ui_page_3_widget_25) ? ui_safe_get_value(ui_page_3_widget_25) : 0));
    ui_wreg_set_value("ui_page_3_widget_29", ui_page_3_widget_29, (int32_t)((ui_obj_alive(ui_page_3_widget_25) ? ui_safe_get_value(ui_page_3_widget_25) : 0)));
}

/* from custom/events.lua */
void on_widget_21_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double on = (ui_obj_alive(ui_page_3_widget_21) ? ui_safe_has_state(ui_page_3_widget_21, LV_STATE_CHECKED) : false);
    if (on) {
    ui_wreg_set_text("ui_page_3_widget_30", ui_page_3_widget_30, "策略已启用 · 夜间降耗");
    } else {
    ui_wreg_set_text("ui_page_3_widget_30", ui_page_3_widget_30, "策略已停用");
    }
}

/* from custom/events.lua */
void on_widget_31_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_30", ui_page_3_widget_30, "已应用 · 预计日省 6.3%");
    LV_LOG_USER("strategy applied");
}

/* from custom/events.lua */
void on_widget_38_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_36", ui_page_4_widget_36, "✓ 已确认 · 待复查");
    ui_wreg_set_text("ui_page_4_widget_37", ui_page_4_widget_37, "超标告警 · 15:20 · 已确认");
}

/* from custom/events.lua */
void on_widget_39_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_36", ui_page_4_widget_36, "已忽略 · 记录保留");
    ui_wreg_set_text("ui_page_4_widget_37", ui_page_4_widget_37, "超标告警 · 15:20 · 已忽略");
}

/* from custom/events.lua */
void on_widget_43_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_37", ui_page_4_widget_37, "数据已刷新 · 16:09");
    LV_LOG_USER("refresh");
}

/* from custom/events.lua */
void on_widget_40_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double on = (ui_obj_alive(ui_page_4_widget_40) ? ui_safe_has_state(ui_page_4_widget_40, LV_STATE_CHECKED) : false);
    if (on) {
    ui_wreg_set_text("ui_page_4_widget_42", ui_page_4_widget_42, "同步开启 · 每 30 分");
    } else {
    ui_wreg_set_text("ui_page_4_widget_42", ui_page_4_widget_42, "同步关闭");
    }
}

