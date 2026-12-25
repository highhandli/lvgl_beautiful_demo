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

static char state_gun_a1[96] = "";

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

static void ui_timer_t1(lv_timer_t * t);
static void ui_timer_t2(lv_timer_t * t);
static double t1(double ctx);
static double t2(double ctx);

static double t1(double ctx)
{
    ui_devreg_set("gun_a1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_19)) { dev_set_state(ui_page_2_widget_19, DEV_STATE_RUN); };
    ui_cancel(ui_timer_t1);
    return 0;
}

static double t2(double ctx)
{
    ui_devreg_set("gun_b1", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, DEV_STATE_RESET); };
    ui_cancel(ui_timer_t2);
    return 0;
}

/* from custom/events.lua */
void on_widget_13_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(220), 0);
}

/* from custom/events.lua */
void on_widget_14_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(220), 0);
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(220), 0);
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(220), 0);
}

/* from custom/events.lua */
void on_widget_18_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(220), 0);
}

/* from custom/events.lua */
void on_widget_69_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(220), 0);
}

/* from custom/events.lua */
void on_widget_29_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("gun_a1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_19)) { dev_set_state(ui_page_2_widget_19, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_26", ui_page_2_widget_26, "● 启动中");
    snprintf(state_gun_a1, sizeof(state_gun_a1), "%s", "starting");
    ui_every((uint32_t)(900), ui_timer_t1);
}

/* from custom/events.lua */
void on_widget_30_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("gun_a1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_19)) { dev_set_state(ui_page_2_widget_19, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_26", ui_page_2_widget_26, "○ 空闲");
    snprintf(state_gun_a1, sizeof(state_gun_a1), "%s", "stop");
}

/* from custom/events.lua */
void on_widget_31_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("gun_b1", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "● 复位中");
    ui_every((uint32_t)(1000), ui_timer_t2);
}

/* from custom/events.lua */
void on_widget_43_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_3_widget_44", ui_page_3_widget_44, "%s kW", _lua_tostr((double)lv_slider_get_value(lv_event_get_target(e))));
}

/* from custom/events.lua */
void on_widget_46_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_3_widget_47", ui_page_3_widget_47, "%s kW", _lua_tostr((double)lv_slider_get_value(lv_event_get_target(e))));
}

/* from custom/events.lua */
void on_widget_51_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_49", ui_page_3_widget_49, "● 调度已下发");
    ui_wreg_set_text("ui_page_3_widget_50", ui_page_3_widget_50, "余量 186 kW");
}

/* from custom/events.lua */
void on_widget_56_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if (((double)lv_dropdown_get_selected(lv_event_get_target(e)) == 0)) {
    if(ui_obj_alive(ui_page_4_widget_63)) { { static lv_coord_t _sd[] = {49,52,49,40,25,20,18,20,23,27}; ui_set_series(ui_page_4_widget_63, _sd, 10); }; };
    } else if (((double)lv_dropdown_get_selected(lv_event_get_target(e)) == 1)) {
    if(ui_obj_alive(ui_page_4_widget_63)) { { static lv_coord_t _sd[] = {60,54,43,30,20,7,26,41,56,56}; ui_set_series(ui_page_4_widget_63, _sd, 10); }; };
    } else if (((double)lv_dropdown_get_selected(lv_event_get_target(e)) == 2)) {
    if(ui_obj_alive(ui_page_4_widget_63)) { { static lv_coord_t _sd[] = {34,5,5,5,46,63,26,5,5,9}; ui_set_series(ui_page_4_widget_63, _sd, 10); }; };
    } else if (((double)lv_dropdown_get_selected(lv_event_get_target(e)) == 3)) {
    if(ui_obj_alive(ui_page_4_widget_63)) { { static lv_coord_t _sd[] = {34,51,34,13,13,43,41,15,13,29}; ui_set_series(ui_page_4_widget_63, _sd, 10); }; };
    }
    ui_wreg_set_text_fmt("ui_page_4_widget_55", ui_page_4_widget_55, "站点 %s", (ui_obj_alive(ui_page_4_widget_56) ? ui_widget_get_text(ui_page_4_widget_56) : ""));
}

/* from custom/events.lua */
void on_widget_66_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_67", ui_page_4_widget_67, "✓ 对账单已生成");
}

/* from custom/events.lua */
void on_widget_57_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_59", ui_page_4_widget_59, "统计周期 近 7 天");
}

/* from custom/events.lua */
void on_widget_58_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_59", ui_page_4_widget_59, "统计周期 近 30 天");
}

/* from custom/events.lua */
void on_widget_80_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_70", ui_page_5_widget_70, "未处理 0");
    ui_wreg_set_text("ui_page_5_widget_71", ui_page_5_widget_71, "今日新增 3");
    ui_wreg_set_text("ui_page_5_widget_73", ui_page_5_widget_73, "✓ 全部告警已确认");
}

/* from custom/events.lua */
void on_widget_74_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_75", ui_page_5_widget_75, "✓ 已确认");
}

/* from custom/events.lua */
void on_widget_76_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_77", ui_page_5_widget_77, "✓ 已确认");
}

/* from custom/events.lua */
void on_widget_78_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_79", ui_page_5_widget_79, "✓ 已确认");
}

/* from custom/events.lua */
void on_widget_37_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_54_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_25_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("gun_c1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_25)) { dev_set_state(ui_page_2_widget_25, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_24_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("gun_b3", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_24)) { dev_set_state(ui_page_2_widget_24, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_23_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("gun_b2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_23)) { dev_set_state(ui_page_2_widget_23, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_22_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("gun_b1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_21_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("gun_a3", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_21)) { dev_set_state(ui_page_2_widget_21, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_20_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("gun_a2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_20)) { dev_set_state(ui_page_2_widget_20, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_19_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("gun_a1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_19)) { dev_set_state(ui_page_2_widget_19, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_19_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("gun_a1", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("gun_a1", _tgnxt); if(ui_obj_alive(ui_page_2_widget_19)) { dev_set_state(ui_page_2_widget_19, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_20_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("gun_a2", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("gun_a2", _tgnxt); if(ui_obj_alive(ui_page_2_widget_20)) { dev_set_state(ui_page_2_widget_20, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_21_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("gun_a3", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("gun_a3", _tgnxt); if(ui_obj_alive(ui_page_2_widget_21)) { dev_set_state(ui_page_2_widget_21, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_22_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("gun_b1", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("gun_b1", _tgnxt); if(ui_obj_alive(ui_page_2_widget_22)) { dev_set_state(ui_page_2_widget_22, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_23_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("gun_b2", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("gun_b2", _tgnxt); if(ui_obj_alive(ui_page_2_widget_23)) { dev_set_state(ui_page_2_widget_23, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_24_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("gun_b3", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("gun_b3", _tgnxt); if(ui_obj_alive(ui_page_2_widget_24)) { dev_set_state(ui_page_2_widget_24, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_25_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("gun_c1", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("gun_c1", _tgnxt); if(ui_obj_alive(ui_page_2_widget_25)) { dev_set_state(ui_page_2_widget_25, _tgnxt); }; };
}

static void ui_timer_t1(lv_timer_t * t)
{
    (void)t;
    (void)t1(0);
}

static void ui_timer_t2(lv_timer_t * t)
{
    (void)t;
    (void)t2(0);
}
