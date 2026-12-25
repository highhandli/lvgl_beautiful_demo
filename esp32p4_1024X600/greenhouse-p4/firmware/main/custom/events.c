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

static double state_auto_link = 0.0;
static double state_light_on = 0.0;
static double state_range = 0.0;
static double state_metric = 0.0;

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
static void ui_timer_t3(lv_timer_t * t);
static void ui_timer_t4(lv_timer_t * t);
static void ui_timer_t5(lv_timer_t * t);
static void ui_timer_t6(lv_timer_t * t);
static void ui_timer_t7(lv_timer_t * t);
static double t1(double ctx);
static double t2(double ctx);
static double t3(double ctx);
static double t4(double ctx);
static double t5(double ctx);
static double t6(double ctx);
static double t7(double ctx);

static double t1(double ctx)
{
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "◆ 卷膜复位完成");
    ui_devreg_set("winch_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_34)) { dev_set_state(ui_page_2_widget_34, DEV_STATE_STOP); };
    ui_devreg_set("dev_winch", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_STOP); };
    return 0;
}

static double t2(double ctx)
{
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "● 卷膜已开启 100%");
    ui_devreg_set("winch_dev", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_34)) { dev_set_state(ui_page_2_widget_34, DEV_STATE_RUN); };
    ui_devreg_set("dev_winch", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_RUN); };
    return 0;
}

static double t3(double ctx)
{
    ui_wreg_set_text("ui_page_2_widget_29", ui_page_2_widget_29, "○ 风机已停止");
    ui_devreg_set("fan_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_41)) { dev_set_state(ui_page_2_widget_41, DEV_STATE_STOP); };
    ui_devreg_set("dev_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
    return 0;
}

static double t4(double ctx)
{
    ui_wreg_set_text("ui_page_2_widget_29", ui_page_2_widget_29, "◆ 风机复位完成");
    ui_devreg_set("fan_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_41)) { dev_set_state(ui_page_2_widget_41, DEV_STATE_STOP); };
    ui_devreg_set("dev_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
    return 0;
}

static double t5(double ctx)
{
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "○ 卷膜已闭合 0%");
    ui_devreg_set("winch_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_34)) { dev_set_state(ui_page_2_widget_34, DEV_STATE_STOP); };
    ui_devreg_set("dev_winch", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_STOP); };
    return 0;
}

static double t6(double ctx)
{
    ui_wreg_set_text("ui_page_2_widget_30", ui_page_2_widget_30, "◆ 滴灌阀复位完成");
    ui_devreg_set("valve_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, DEV_STATE_STOP); };
    ui_devreg_set("dev_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
    return 0;
}

static double t7(double ctx)
{
    ui_wreg_set_text("ui_page_2_widget_29", ui_page_2_widget_29, "● 风机运行 980 RPM");
    ui_devreg_set("fan_dev", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_41)) { dev_set_state(ui_page_2_widget_41, DEV_STATE_RUN); };
    ui_devreg_set("dev_fan", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_RUN); };
    return 0;
}

/* from custom/events.lua */
void on_widget_14_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("winch_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_34)) { dev_set_state(ui_page_2_widget_34, DEV_STATE_STOP); };
    ui_devreg_set("dev_winch", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_14_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_winch", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_winch", _tgnxt); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, _tgnxt); }; };
    { int _tgst = ui_devreg_get("winch_dev", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("winch_dev", _tgnxt); if(ui_obj_alive(ui_page_2_widget_34)) { dev_set_state(ui_page_2_widget_34, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_15_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("fan_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_41)) { dev_set_state(ui_page_2_widget_41, DEV_STATE_STOP); };
    ui_devreg_set("dev_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_fan", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_fan", _tgnxt); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, _tgnxt); }; };
    { int _tgst = ui_devreg_get("fan_dev", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("fan_dev", _tgnxt); if(ui_obj_alive(ui_page_2_widget_41)) { dev_set_state(ui_page_2_widget_41, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_16_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("valve_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, DEV_STATE_STOP); };
    ui_devreg_set("dev_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_valve", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_valve", _tgnxt); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, _tgnxt); }; };
    { int _tgst = ui_devreg_get("valve_dev", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("valve_dev", _tgnxt); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_17_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("light_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_56)) { dev_set_state(ui_page_2_widget_56, DEV_STATE_STOP); };
    ui_devreg_set("dev_light", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_17)) { dev_set_state(ui_page_1_widget_17, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_17_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_light", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_light", _tgnxt); if(ui_obj_alive(ui_page_1_widget_17)) { dev_set_state(ui_page_1_widget_17, _tgnxt); }; };
    { int _tgst = ui_devreg_get("light_dev", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("light_dev", _tgnxt); if(ui_obj_alive(ui_page_2_widget_56)) { dev_set_state(ui_page_2_widget_56, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_20_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_1_widget_20) ? ui_safe_has_state(ui_page_1_widget_20, LV_STATE_CHECKED) : false);
    if (v) {
    ui_wreg_set_text("ui_page_1_widget_19", ui_page_1_widget_19, "● 联动自动 · 高温开湿帘");
    state_auto_link = 1;
    } else {
    ui_wreg_set_text("ui_page_1_widget_19", ui_page_1_widget_19, "○ 联动手动 · 需人工确认");
    state_auto_link = 0;
    }
}

/* from custom/events.lua */
void on_widget_21_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("fan_dev", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_2_widget_41)) { dev_set_state(ui_page_2_widget_41, DEV_STATE_FAULT); };
    ui_devreg_set("dev_fan", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_FAULT); };
    ui_devreg_set("winch_dev", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_2_widget_34)) { dev_set_state(ui_page_2_widget_34, DEV_STATE_FAULT); };
    ui_devreg_set("dev_winch", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_FAULT); };
    ui_devreg_set("valve_dev", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, DEV_STATE_FAULT); };
    ui_devreg_set("dev_valve", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_FAULT); };
    ui_wreg_set_text("ui_page_1_widget_19", ui_page_1_widget_19, "⚠ 已急停 · 全部设备断电");
    ui_devreg_set("light_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_56)) { dev_set_state(ui_page_2_widget_56, DEV_STATE_STOP); };
    ui_devreg_set("dev_light", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_17)) { dev_set_state(ui_page_1_widget_17, DEV_STATE_STOP); };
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
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_36_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "▲ 卷膜开启中 45%");
    ui_every((uint32_t)(1200), ui_timer_t2);
}

/* from custom/events.lua */
void on_widget_37_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "▼ 卷膜闭合中");
    ui_every((uint32_t)(1200), ui_timer_t5);
}

/* from custom/events.lua */
void on_widget_38_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "◆ 卷膜复位中");
    ui_every((uint32_t)(900), ui_timer_t1);
}

/* from custom/events.lua */
void on_widget_43_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_29", ui_page_2_widget_29, "▲ 风机启动中");
    ui_every((uint32_t)(1000), ui_timer_t7);
}

/* from custom/events.lua */
void on_widget_44_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_29", ui_page_2_widget_29, "▼ 风机停止中");
    ui_every((uint32_t)(1000), ui_timer_t3);
}

/* from custom/events.lua */
void on_widget_45_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_29", ui_page_2_widget_29, "◆ 风机复位中");
    ui_every((uint32_t)(900), ui_timer_t4);
}

/* from custom/events.lua */
void on_widget_51_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_value("ui_page_2_widget_49", ui_page_2_widget_49, (int32_t)(80));
    ui_wreg_set_text("ui_page_2_widget_30", ui_page_2_widget_30, "● 滴灌阀开启 80%");
}

/* from custom/events.lua */
void on_widget_52_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_value("ui_page_2_widget_49", ui_page_2_widget_49, (int32_t)(0));
    ui_wreg_set_text("ui_page_2_widget_30", ui_page_2_widget_30, "○ 滴灌阀关闭 0%");
}

/* from custom/events.lua */
void on_widget_53_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_30", ui_page_2_widget_30, "◆ 滴灌阀复位中");
    ui_every((uint32_t)(800), ui_timer_t6);
}

/* from custom/events.lua */
void on_widget_50_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_2_widget_50) ? ui_safe_get_value(ui_page_2_widget_50) : 0);
    ui_wreg_set_value("ui_page_2_widget_49", ui_page_2_widget_49, (int32_t)(v));
    ui_wreg_set_text_fmt("ui_page_2_widget_30", ui_page_2_widget_30, "● 滴灌阀开度 %s%%", _lua_tostr(v));
    ui_devreg_set("valve_dev", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, DEV_STATE_RUN); };
    ui_devreg_set("dev_valve", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_RUN); };
}

/* from custom/events.lua */
void on_widget_58_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = state_light_on;
    if ((v == 1)) {
    ui_wreg_set_checked("ui_page_2_widget_57", ui_page_2_widget_57, (false) != 0);
    ui_wreg_set_text("ui_page_2_widget_31", ui_page_2_widget_31, "○ 补光灯关闭");
    state_light_on = 0;
    } else {
    ui_wreg_set_checked("ui_page_2_widget_57", ui_page_2_widget_57, (true) != 0);
    ui_wreg_set_text("ui_page_2_widget_31", ui_page_2_widget_31, "● 补光灯全开");
    state_light_on = 1;
    }
}

/* from custom/events.lua */
void on_widget_57_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_2_widget_57) ? ui_safe_has_state(ui_page_2_widget_57, LV_STATE_CHECKED) : false);
    if (v) {
    ui_devreg_set("light_dev", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_56)) { dev_set_state(ui_page_2_widget_56, DEV_STATE_RUN); };
    ui_devreg_set("dev_light", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_17)) { dev_set_state(ui_page_1_widget_17, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_31", ui_page_2_widget_31, "● 补光灯全开");
    state_light_on = 1;
    } else {
    ui_devreg_set("light_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_56)) { dev_set_state(ui_page_2_widget_56, DEV_STATE_STOP); };
    ui_devreg_set("dev_light", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_17)) { dev_set_state(ui_page_1_widget_17, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_31", ui_page_2_widget_31, "○ 补光灯关闭");
    state_light_on = 0;
    }
}

/* from custom/events.lua */
void on_widget_62_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("winch_dev", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_2_widget_34)) { dev_set_state(ui_page_2_widget_34, DEV_STATE_FAULT); };
    ui_devreg_set("dev_winch", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_FAULT); };
    ui_devreg_set("fan_dev", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_2_widget_41)) { dev_set_state(ui_page_2_widget_41, DEV_STATE_FAULT); };
    ui_devreg_set("dev_fan", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_FAULT); };
    ui_devreg_set("valve_dev", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, DEV_STATE_FAULT); };
    ui_devreg_set("dev_valve", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_FAULT); };
    ui_devreg_set("light_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_56)) { dev_set_state(ui_page_2_widget_56, DEV_STATE_STOP); };
    ui_devreg_set("dev_light", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_17)) { dev_set_state(ui_page_1_widget_17, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_29", ui_page_2_widget_29, "⚠ 风机故障停机");
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "⚠ 卷膜故障停机");
    ui_wreg_set_text("ui_page_2_widget_30", ui_page_2_widget_30, "⚠ 滴灌阀故障停机");
}

/* from custom/events.lua */
void on_widget_27_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_68_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_63_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_71_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_range = (double)lv_dropdown_get_selected(lv_event_get_target(e));
    double m = ((state_metric) != 0 ? (state_metric) : (0));
    double r = ((state_range) != 0 ? (state_range) : (0));
    if ((((m == 0)) != 0 ? ((r == 0)) : ((m == 0)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {18,20,24,29,32,30,26,22,19,21}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 0)) != 0 ? ((r == 1)) : ((m == 0)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {22,28,25,31,27,33,24,29,26,30}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 0)) != 0 ? ((r == 2)) : ((m == 0)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {15,18,24,30,38,45,52,48,40,34}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 1)) != 0 ? ((r == 0)) : ((m == 1)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {74,72,66,58,52,55,62,68,73,70}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 1)) != 0 ? ((r == 1)) : ((m == 1)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {68,60,66,55,62,50,65,58,63,57}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 1)) != 0 ? ((r == 2)) : ((m == 1)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {80,74,66,58,50,44,40,46,54,62}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 2)) != 0 ? ((r == 0)) : ((m == 2)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {5,8,15,38,62,78,70,45,20,6}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 2)) != 0 ? ((r == 1)) : ((m == 2)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {10,42,68,55,72,38,60,74,48,25}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 2)) != 0 ? ((r == 2)) : ((m == 2)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {20,35,55,70,82,75,60,68,78,65}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 3)) != 0 ? ((r == 0)) : ((m == 3)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {30,28,26,35,52,64,58,44,32,29}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 3)) != 0 ? ((r == 1)) : ((m == 3)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {34,48,30,55,38,62,28,50,42,58}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 3)) != 0 ? ((r == 2)) : ((m == 3)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {25,32,45,58,50,38,55,68,60,48}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    }
    ui_wreg_set_text("ui_page_3_widget_73", ui_page_3_widget_73, "◆ 时段已切换");
}

/* from custom/events.lua */
void on_widget_72_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_metric = (double)lv_roller_get_selected(lv_event_get_target(e));
    double m = ((state_metric) != 0 ? (state_metric) : (0));
    double r = ((state_range) != 0 ? (state_range) : (0));
    if ((((m == 0)) != 0 ? ((r == 0)) : ((m == 0)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {18,20,24,29,32,30,26,22,19,21}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 0)) != 0 ? ((r == 1)) : ((m == 0)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {22,28,25,31,27,33,24,29,26,30}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 0)) != 0 ? ((r == 2)) : ((m == 0)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {15,18,24,30,38,45,52,48,40,34}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 1)) != 0 ? ((r == 0)) : ((m == 1)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {74,72,66,58,52,55,62,68,73,70}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 1)) != 0 ? ((r == 1)) : ((m == 1)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {68,60,66,55,62,50,65,58,63,57}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 1)) != 0 ? ((r == 2)) : ((m == 1)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {80,74,66,58,50,44,40,46,54,62}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 2)) != 0 ? ((r == 0)) : ((m == 2)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {5,8,15,38,62,78,70,45,20,6}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 2)) != 0 ? ((r == 1)) : ((m == 2)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {10,42,68,55,72,38,60,74,48,25}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 2)) != 0 ? ((r == 2)) : ((m == 2)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {20,35,55,70,82,75,60,68,78,65}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 3)) != 0 ? ((r == 0)) : ((m == 3)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {30,28,26,35,52,64,58,44,32,29}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 3)) != 0 ? ((r == 1)) : ((m == 3)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {34,48,30,55,38,62,28,50,42,58}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    } else if ((((m == 3)) != 0 ? ((r == 2)) : ((m == 3)))) {
    if(ui_obj_alive(ui_page_3_widget_69)) { { static lv_coord_t _sd[] = {25,32,45,58,50,38,55,68,60,48}; ui_set_series(ui_page_3_widget_69, _sd, 10); }; };
    }
    ui_wreg_set_text("ui_page_3_widget_73", ui_page_3_widget_73, "◆ 曲线已切换");
}

/* from custom/events.lua */
void on_widget_74_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_73", ui_page_3_widget_73, "✓ 曲线数据已导出至本地缓存");
}

/* from custom/events.lua */
void on_widget_64_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_3_create());
}

/* from custom/events.lua */
void on_widget_65_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_66_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_84_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_85_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_86_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_56_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("light_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_56)) { dev_set_state(ui_page_2_widget_56, DEV_STATE_STOP); };
    ui_devreg_set("dev_light", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_17)) { dev_set_state(ui_page_1_widget_17, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_48_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("valve_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, DEV_STATE_STOP); };
    ui_devreg_set("dev_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_41_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("fan_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_41)) { dev_set_state(ui_page_2_widget_41, DEV_STATE_STOP); };
    ui_devreg_set("dev_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_34_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("winch_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_34)) { dev_set_state(ui_page_2_widget_34, DEV_STATE_STOP); };
    ui_devreg_set("dev_winch", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_127_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_96", ui_page_4_widget_96, "已确认");
    ui_wreg_set_text("ui_page_4_widget_102", ui_page_4_widget_102, "已确认");
    ui_toast("2 条未确认告警已确认");
}

void on_widget_129_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    /* TODO: on_widget_129_clicked */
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

static void ui_timer_t6(lv_timer_t * t)
{
    (void)t;
    (void)t6(0);
}

static void ui_timer_t7(lv_timer_t * t)
{
    (void)t;
    (void)t7(0);
}
