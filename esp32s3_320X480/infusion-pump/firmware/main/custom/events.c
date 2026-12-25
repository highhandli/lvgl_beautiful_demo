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

static double state_mute = 0.0;
static double state_occl_guard = 0.0;
static double state_air_guard = 0.0;

static char _lua_ts[64];
static const char * _lua_tostr(double v) {
    snprintf(_lua_ts, sizeof(_lua_ts), "%g", v);
    return _lua_ts;
}

static void ui_timer_t1(lv_timer_t * t);
static void ui_timer_t2(lv_timer_t * t);
static void ui_timer_t3(lv_timer_t * t);
static void ui_timer_t4(lv_timer_t * t);
static void ui_timer_t5(lv_timer_t * t);
static double t1(double ctx);
static double t2(double ctx);
static double t3(double ctx);
static double t4(double ctx);
static double t5(double ctx);

static double t1(double ctx)
{
    return 0;
}

static double t2(double ctx)
{
    return 0;
}

static double t3(double ctx)
{
    return 0;
}

static double t4(double ctx)
{
    return 0;
}

static double t5(double ctx)
{
    return 0;
}

/* from custom/events.lua */
void on_widget_3_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("pump_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_3)) { dev_set_state(ui_page_1_widget_3, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_3_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("pump_1", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("pump_1", _tgnxt); if(ui_obj_alive(ui_page_1_widget_3)) { dev_set_state(ui_page_1_widget_3, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_11_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_mute = 1;
    ui_wreg_set_text("ui_page_1_widget_10", ui_page_1_widget_10, "● 已静音 · 02:00 内不再鸣响");
    ui_wreg_set_checked("ui_page_1_widget_9", ui_page_1_widget_9, (false) != 0);
}

/* from custom/events.lua */
void on_widget_12_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_13_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_14_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("pump_1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_3)) { dev_set_state(ui_page_1_widget_3, DEV_STATE_RUN); };
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_3_create());
}

/* from custom/events.lua */
void on_widget_28_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("pump_run", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_20)) { dev_set_state(ui_page_2_widget_20, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_17", ui_page_2_widget_17, "● 启动中");
    ui_wreg_set_text("ui_page_2_widget_21", ui_page_2_widget_21, "自检中");
    ui_every((uint32_t)(800), ui_timer_t1);
}

/* from custom/events.lua */
void on_widget_29_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("pump_run", DEV_STATE_PAUSE); if(ui_obj_alive(ui_page_2_widget_20)) { dev_set_state(ui_page_2_widget_20, DEV_STATE_PAUSE); };
    ui_wreg_set_text("ui_page_2_widget_17", ui_page_2_widget_17, "▲ 暂停中");
    ui_every((uint32_t)(700), ui_timer_t3);
}

/* from custom/events.lua */
void on_widget_30_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("pump_run", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_20)) { dev_set_state(ui_page_2_widget_20, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_17", ui_page_2_widget_17, "■ 停止中");
    ui_every((uint32_t)(700), ui_timer_t2);
}

/* from custom/events.lua */
void on_widget_31_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("pump_run", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_20)) { dev_set_state(ui_page_2_widget_20, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_2_widget_17", ui_page_2_widget_17, "◆ 复位中");
    ui_every((uint32_t)(600), ui_timer_t5);
}

/* from custom/events.lua */
void on_widget_32_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_53_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_25_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_1_widget_5", ui_page_1_widget_5, "%s mL/h", _lua_tostr((ui_obj_alive(ui_page_2_widget_25) ? ui_safe_get_value(ui_page_2_widget_25) : 0)));
}

/* from custom/events.lua */
void on_widget_41_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_3_widget_35", ui_page_3_widget_35, "上限 %s mL/h", _lua_tostr((ui_obj_alive(ui_page_3_widget_41) ? ui_safe_get_value(ui_page_3_widget_41) : 0)));
}

/* from custom/events.lua */
void on_widget_48_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_3_widget_47", ui_page_3_widget_47, "✓ 参数已写入 · 上限 %s mL/h", _lua_tostr((ui_obj_alive(ui_page_3_widget_41) ? ui_safe_get_value(ui_page_3_widget_41) : 0)));
    ui_devreg_set("pump_param", DEV_STATE_RUN); if(ui_obj_alive(ui_page_3_widget_36)) { dev_set_state(ui_page_3_widget_36, DEV_STATE_RUN); };
}

/* from custom/events.lua */
void on_widget_43_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_occl_guard = (ui_obj_alive(ui_page_3_widget_43) ? ui_safe_has_state(ui_page_3_widget_43, LV_STATE_CHECKED) : false);
}

/* from custom/events.lua */
void on_widget_45_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_air_guard = (ui_obj_alive(ui_page_3_widget_45) ? ui_safe_has_state(ui_page_3_widget_45, LV_STATE_CHECKED) : false);
}

/* from custom/events.lua */
void on_widget_49_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_value("ui_page_3_widget_41", ui_page_3_widget_41, (int32_t)(120));
    ui_wreg_set_text("ui_page_3_widget_35", ui_page_3_widget_35, "上限 120 mL/h");
    ui_wreg_set_text("ui_page_3_widget_47", ui_page_3_widget_47, "◇ 已恢复默认阈值");
}

/* from custom/events.lua */
void on_widget_50_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("pump_param", DEV_STATE_RUN); if(ui_obj_alive(ui_page_3_widget_36)) { dev_set_state(ui_page_3_widget_36, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_3_widget_47", ui_page_3_widget_47, "● 启动中 · 请确认管路");
    ui_every((uint32_t)(800), ui_timer_t4);
}

/* from custom/events.lua */
void on_widget_51_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("pump_param", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_36)) { dev_set_state(ui_page_3_widget_36, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_3_widget_47", ui_page_3_widget_47, "○ 已停止输注");
}

/* from custom/events.lua */
void on_widget_52_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("pump_param", DEV_STATE_RESET); if(ui_obj_alive(ui_page_3_widget_36)) { dev_set_state(ui_page_3_widget_36, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_3_widget_47", ui_page_3_widget_47, "◇ 已复位 · 等待启动");
}

/* from custom/events.lua */
void on_widget_33_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_3_create());
}

/* from custom/events.lua */
void on_widget_54_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_20_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("pump_run", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_20)) { dev_set_state(ui_page_2_widget_20, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_36_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("pump_param", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_36)) { dev_set_state(ui_page_3_widget_36, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_20_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("pump_run", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("pump_run", _tgnxt); if(ui_obj_alive(ui_page_2_widget_20)) { dev_set_state(ui_page_2_widget_20, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_36_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("pump_param", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("pump_param", _tgnxt); if(ui_obj_alive(ui_page_3_widget_36)) { dev_set_state(ui_page_3_widget_36, _tgnxt); }; };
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

static void ui_timer_t3(lv_timer_t * t)
{
    (void)t;
    (void)t3(0);
}

static void ui_timer_t4(lv_timer_t * t)
{
    (void)t;
    (void)t4(0);
}

static void ui_timer_t5(lv_timer_t * t)
{
    (void)t;
    (void)t5(0);
}
