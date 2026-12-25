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
void on_widget_6_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_1_widget_5", ui_page_1_widget_5, "%s kW", _lua_tostr(((double)lv_slider_get_value(lv_event_get_target(e)) * 6)));
    ui_wreg_set_value("ui_page_1_widget_7", ui_page_1_widget_7, (int32_t)((double)lv_slider_get_value(lv_event_get_target(e))));
}

/* from custom/events.lua */
void on_widget_9_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_1_widget_10", ui_page_1_widget_10, "当前策略：%s", _lua_tostr((ui_obj_alive(ui_page_1_widget_9) ? ui_safe_get_selected(ui_page_1_widget_9) : 0)));
}

/* from custom/events.lua */
void on_widget_13_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if ((lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED) ? 1.0 : 0.0)) {
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "● 峰值削峰 · 已启用");
    if(ui_obj_alive(ui_page_1_widget_14)) { ui_widget_set_text_color(ui_page_1_widget_14, "#34d399"); };
    } else {
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "○ 峰值削峰 · 已关闭");
    if(ui_obj_alive(ui_page_1_widget_14)) { ui_widget_set_text_color(ui_page_1_widget_14, "#8b98a9"); };
    }
}

/* from custom/events.lua */
void on_widget_15_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if ((lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED) ? 1.0 : 0.0)) {
    ui_wreg_set_text("ui_page_1_widget_16", ui_page_1_widget_16, "● 储能补偿 · 放电中");
    if(ui_obj_alive(ui_page_1_widget_16)) { ui_widget_set_text_color(ui_page_1_widget_16, "#fbbf24"); };
    ui_wreg_set_value("ui_page_1_widget_19", ui_page_1_widget_19, (int32_t)(78));
    } else {
    ui_wreg_set_text("ui_page_1_widget_16", ui_page_1_widget_16, "○ 储能补偿 · 待机");
    if(ui_obj_alive(ui_page_1_widget_16)) { ui_widget_set_text_color(ui_page_1_widget_16, "#8b98a9"); };
    ui_wreg_set_value("ui_page_1_widget_19", ui_page_1_widget_19, (int32_t)(42));
    }
}

/* from custom/events.lua */
void on_widget_17_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if ((lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED) ? 1.0 : 0.0)) {
    ui_wreg_set_text("ui_page_1_widget_18", ui_page_1_widget_18, "● 谷段充电 · 自动");
    if(ui_obj_alive(ui_page_1_widget_18)) { ui_widget_set_text_color(ui_page_1_widget_18, "#22d3ee"); };
    } else {
    ui_wreg_set_text("ui_page_1_widget_18", ui_page_1_widget_18, "○ 谷段充电 · 手动");
    if(ui_obj_alive(ui_page_1_widget_18)) { ui_widget_set_text_color(ui_page_1_widget_18, "#8b98a9"); };
    }
}

/* from custom/events.lua */
void on_widget_23_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_1_widget_2", ui_page_1_widget_2, "● 策略已下发 · 生效中");
    if(ui_obj_alive(ui_page_1_widget_2)) { ui_widget_set_text_color(ui_page_1_widget_2, "#34d399"); };
    ui_devreg_set("dev_bat_1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_4_widget_91)) { dev_set_state(ui_page_4_widget_91, DEV_STATE_RUN); };
}

/* from custom/events.lua */
void on_widget_24_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_77_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_96_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if ((lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED) ? 1.0 : 0.0)) {
    ui_wreg_set_text("ui_page_4_widget_97", ui_page_4_widget_97, "● 峰值削峰 · 已启用");
    if(ui_obj_alive(ui_page_4_widget_97)) { ui_widget_set_text_color(ui_page_4_widget_97, "#34d399"); };
    } else {
    ui_wreg_set_text("ui_page_4_widget_97", ui_page_4_widget_97, "○ 峰值削峰 · 已关闭");
    if(ui_obj_alive(ui_page_4_widget_97)) { ui_widget_set_text_color(ui_page_4_widget_97, "#8b98a9"); };
    }
}

/* from custom/events.lua */
void on_widget_98_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if ((lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED) ? 1.0 : 0.0)) {
    ui_wreg_set_text("ui_page_4_widget_99", ui_page_4_widget_99, "● 储能补偿 · 放电中");
    if(ui_obj_alive(ui_page_4_widget_99)) { ui_widget_set_text_color(ui_page_4_widget_99, "#fbbf24"); };
    ui_wreg_set_value("ui_page_1_widget_19", ui_page_1_widget_19, (int32_t)(78));
    } else {
    ui_wreg_set_text("ui_page_4_widget_99", ui_page_4_widget_99, "○ 储能补偿 · 待机");
    if(ui_obj_alive(ui_page_4_widget_99)) { ui_widget_set_text_color(ui_page_4_widget_99, "#8b98a9"); };
    ui_wreg_set_value("ui_page_1_widget_19", ui_page_1_widget_19, (int32_t)(42));
    }
}

/* from custom/events.lua */
void on_widget_56_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if ((lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED) ? 1.0 : 0.0)) {
    ui_devreg_set("dev_chg_a1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_4_widget_88)) { dev_set_state(ui_page_4_widget_88, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_3_widget_53", ui_page_3_widget_53, "● A1枪 · 充电中 62%");
    if(ui_obj_alive(ui_page_3_widget_53)) { ui_widget_set_text_color(ui_page_3_widget_53, "#34d399"); };
    ui_wreg_set_value("ui_page_3_widget_54", ui_page_3_widget_54, (int32_t)(62));
    } else {
    ui_devreg_set("dev_chg_a1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_88)) { dev_set_state(ui_page_4_widget_88, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_3_widget_53", ui_page_3_widget_53, "○ A1枪 · 已停止");
    if(ui_obj_alive(ui_page_3_widget_53)) { ui_widget_set_text_color(ui_page_3_widget_53, "#8b98a9"); };
    ui_wreg_set_value("ui_page_3_widget_54", ui_page_3_widget_54, (int32_t)(0));
    }
}

/* from custom/events.lua */
void on_widget_63_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if ((lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED) ? 1.0 : 0.0)) {
    ui_devreg_set("dev_chg_a2", DEV_STATE_RUN); if(ui_obj_alive(ui_page_4_widget_89)) { dev_set_state(ui_page_4_widget_89, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "● A2枪 · 充电中 38%");
    if(ui_obj_alive(ui_page_3_widget_60)) { ui_widget_set_text_color(ui_page_3_widget_60, "#34d399"); };
    ui_wreg_set_value("ui_page_3_widget_61", ui_page_3_widget_61, (int32_t)(38));
    } else {
    ui_devreg_set("dev_chg_a2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_89)) { dev_set_state(ui_page_4_widget_89, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "○ A2枪 · 空闲");
    if(ui_obj_alive(ui_page_3_widget_60)) { ui_widget_set_text_color(ui_page_3_widget_60, "#8b98a9"); };
    ui_wreg_set_value("ui_page_3_widget_61", ui_page_3_widget_61, (int32_t)(18));
    }
}

/* from custom/events.lua */
void on_widget_70_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if ((lv_obj_has_state(lv_event_get_target(e), LV_STATE_CHECKED) ? 1.0 : 0.0)) {
    ui_devreg_set("dev_chg_b1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_4_widget_90)) { dev_set_state(ui_page_4_widget_90, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_3_widget_67", ui_page_3_widget_67, "● B1枪 · 充电中 85%");
    if(ui_obj_alive(ui_page_3_widget_67)) { ui_widget_set_text_color(ui_page_3_widget_67, "#34d399"); };
    ui_wreg_set_value("ui_page_3_widget_68", ui_page_3_widget_68, (int32_t)(85));
    } else {
    ui_devreg_set("dev_chg_b1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_90)) { dev_set_state(ui_page_4_widget_90, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_3_widget_67", ui_page_3_widget_67, "○ B1枪 · 已停止");
    if(ui_obj_alive(ui_page_3_widget_67)) { ui_widget_set_text_color(ui_page_3_widget_67, "#8b98a9"); };
    ui_wreg_set_value("ui_page_3_widget_68", ui_page_3_widget_68, (int32_t)(0));
    }
}

/* from custom/events.lua */
void on_widget_75_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_chg_a1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_4_widget_88)) { dev_set_state(ui_page_4_widget_88, DEV_STATE_RUN); };
    ui_devreg_set("dev_chg_a2", DEV_STATE_RUN); if(ui_obj_alive(ui_page_4_widget_89)) { dev_set_state(ui_page_4_widget_89, DEV_STATE_RUN); };
    ui_devreg_set("dev_chg_b1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_4_widget_90)) { dev_set_state(ui_page_4_widget_90, DEV_STATE_RUN); };
    ui_wreg_set_checked("ui_page_3_widget_56", ui_page_3_widget_56, (true) != 0);
    ui_wreg_set_checked("ui_page_3_widget_63", ui_page_3_widget_63, (true) != 0);
    ui_wreg_set_checked("ui_page_3_widget_70", ui_page_3_widget_70, (true) != 0);
    ui_wreg_set_text("ui_page_3_widget_53", ui_page_3_widget_53, "● A1枪 · 充电中 62%");
    if(ui_obj_alive(ui_page_3_widget_53)) { ui_widget_set_text_color(ui_page_3_widget_53, "#34d399"); };
    ui_wreg_set_value("ui_page_3_widget_54", ui_page_3_widget_54, (int32_t)(62));
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "● A2枪 · 充电中 38%");
    if(ui_obj_alive(ui_page_3_widget_60)) { ui_widget_set_text_color(ui_page_3_widget_60, "#34d399"); };
    ui_wreg_set_value("ui_page_3_widget_61", ui_page_3_widget_61, (int32_t)(38));
    ui_wreg_set_text("ui_page_3_widget_67", ui_page_3_widget_67, "● B1枪 · 充电中 85%");
    if(ui_obj_alive(ui_page_3_widget_67)) { ui_widget_set_text_color(ui_page_3_widget_67, "#34d399"); };
    ui_wreg_set_value("ui_page_3_widget_68", ui_page_3_widget_68, (int32_t)(85));
    ui_wreg_set_text("ui_page_3_widget_50", ui_page_3_widget_50, "● 三枪并充 · 功率池 480kW");
    if(ui_obj_alive(ui_page_3_widget_50)) { ui_widget_set_text_color(ui_page_3_widget_50, "#34d399"); };
}

/* from custom/events.lua */
void on_widget_76_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_chg_a1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_88)) { dev_set_state(ui_page_4_widget_88, DEV_STATE_STOP); };
    ui_devreg_set("dev_chg_a2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_89)) { dev_set_state(ui_page_4_widget_89, DEV_STATE_STOP); };
    ui_devreg_set("dev_chg_b1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_90)) { dev_set_state(ui_page_4_widget_90, DEV_STATE_STOP); };
    ui_wreg_set_checked("ui_page_3_widget_56", ui_page_3_widget_56, (false) != 0);
    ui_wreg_set_checked("ui_page_3_widget_63", ui_page_3_widget_63, (false) != 0);
    ui_wreg_set_checked("ui_page_3_widget_70", ui_page_3_widget_70, (false) != 0);
    ui_wreg_set_text("ui_page_3_widget_53", ui_page_3_widget_53, "○ A1枪 · 已停止");
    if(ui_obj_alive(ui_page_3_widget_53)) { ui_widget_set_text_color(ui_page_3_widget_53, "#8b98a9"); };
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "○ A2枪 · 空闲");
    if(ui_obj_alive(ui_page_3_widget_60)) { ui_widget_set_text_color(ui_page_3_widget_60, "#8b98a9"); };
    ui_wreg_set_text("ui_page_3_widget_67", ui_page_3_widget_67, "○ B1枪 · 已停止");
    if(ui_obj_alive(ui_page_3_widget_67)) { ui_widget_set_text_color(ui_page_3_widget_67, "#8b98a9"); };
    ui_wreg_set_text("ui_page_3_widget_50", ui_page_3_widget_50, "○ 全部枪口已停止");
    if(ui_obj_alive(ui_page_3_widget_50)) { ui_widget_set_text_color(ui_page_3_widget_50, "#8b98a9"); };
}

/* from custom/events.lua */
void on_widget_57_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_chg_a1", DEV_STATE_RESET); if(ui_obj_alive(ui_page_4_widget_88)) { dev_set_state(ui_page_4_widget_88, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_3_widget_53", ui_page_3_widget_53, "○ A1枪 · 已复位待机");
    if(ui_obj_alive(ui_page_3_widget_53)) { ui_widget_set_text_color(ui_page_3_widget_53, "#8b98a9"); };
    ui_wreg_set_checked("ui_page_3_widget_56", ui_page_3_widget_56, (false) != 0);
    ui_wreg_set_value("ui_page_3_widget_54", ui_page_3_widget_54, (int32_t)(0));
}

/* from custom/events.lua */
void on_widget_71_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_chg_b1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_4_widget_90)) { dev_set_state(ui_page_4_widget_90, DEV_STATE_RUN); };
    ui_wreg_set_checked("ui_page_3_widget_70", ui_page_3_widget_70, (true) != 0);
    ui_wreg_set_text("ui_page_3_widget_67", ui_page_3_widget_67, "● B1枪 · 充电中 85%");
    if(ui_obj_alive(ui_page_3_widget_67)) { ui_widget_set_text_color(ui_page_3_widget_67, "#34d399"); };
    ui_wreg_set_value("ui_page_3_widget_68", ui_page_3_widget_68, (int32_t)(85));
}

/* from custom/events.lua */
void on_widget_45_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "● 结算完成 · 待结算 ¥0");
    ui_wreg_set_text("ui_page_2_widget_44", ui_page_2_widget_44, "待结算  ¥0.00");
    ui_wreg_set_text("ui_page_2_widget_37", ui_page_2_widget_37, "EV-02 枪 · 充电 51.0 kWh · ¥71.40 · 已结算");
    ui_wreg_set_text("ui_page_2_widget_39", ui_page_2_widget_39, "EV-04 枪 · 充电 44.6 kWh · ¥62.40 · 已结算");
}

/* from custom/events.lua */
void on_widget_88_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_chg_a1", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_chg_a1", _tgnxt); if(ui_obj_alive(ui_page_4_widget_88)) { dev_set_state(ui_page_4_widget_88, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_89_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_chg_a2", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_chg_a2", _tgnxt); if(ui_obj_alive(ui_page_4_widget_89)) { dev_set_state(ui_page_4_widget_89, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_90_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_chg_b1", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_chg_b1", _tgnxt); if(ui_obj_alive(ui_page_4_widget_90)) { dev_set_state(ui_page_4_widget_90, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_91_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_bat_1", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_bat_1", _tgnxt); if(ui_obj_alive(ui_page_4_widget_91)) { dev_set_state(ui_page_4_widget_91, _tgnxt); }; };
}

