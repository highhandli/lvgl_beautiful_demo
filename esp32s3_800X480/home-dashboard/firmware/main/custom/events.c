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

static double state_tgl_btn_bed_light = 0.0;
static double state_tgl_btn_living_light = 0.0;

static char _lua_ts[64];
static const char * _lua_tostr(double v) {
    snprintf(_lua_ts, sizeof(_lua_ts), "%g", v);
    return _lua_ts;
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_17_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_18_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_54_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_57", ui_page_3_widget_57, "当前情景 · 回家模式");
    ui_wreg_set_text("ui_page_3_widget_59", ui_page_3_widget_59, "玄关灯亮起 · 客厅空调 24℃ · 窗帘半开");
}

/* from custom/events.lua */
void on_widget_55_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_57", ui_page_3_widget_57, "当前情景 · 睡眠模式");
    ui_wreg_set_text("ui_page_3_widget_59", ui_page_3_widget_59, "全屋主灯关闭 · 灯带 8% · 安防布防");
}

/* from custom/events.lua */
void on_widget_56_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_57", ui_page_3_widget_57, "当前情景 · 离家模式");
    ui_wreg_set_text("ui_page_3_widget_59", ui_page_3_widget_59, "非必要插座断电 · 窗帘闭合 · 布防开启");
}

/* from custom/events.lua */
void on_widget_60_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_3_widget_60) ? ui_safe_get_value(ui_page_3_widget_60) : 0);
    ui_wreg_set_text_fmt("ui_page_3_widget_61", ui_page_3_widget_61, "情景亮度 %s %%", _lua_tostr(v));
    ui_wreg_set_value("ui_page_3_widget_62", ui_page_3_widget_62, (int32_t)(v));
}

/* from custom/events.lua */
void on_widget_63_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_3_widget_63) ? ui_safe_has_state(ui_page_3_widget_63, LV_STATE_CHECKED) : false);
    if (v) {
    ui_wreg_set_text("ui_page_3_widget_64", ui_page_3_widget_64, "背景音乐 · 播放中");
    } else {
    ui_wreg_set_text("ui_page_3_widget_64", ui_page_3_widget_64, "背景音乐 · 已静音");
    }
}

/* from custom/events.lua */
void on_widget_75_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_74", ui_page_4_widget_74, "✓ 已确认");
    ui_wreg_set_checked("ui_page_4_widget_72", ui_page_4_widget_72, (false) != 0);
}

/* from custom/events.lua */
void on_widget_79_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_78", ui_page_4_widget_78, "✓ 已确认");
    ui_wreg_set_checked("ui_page_4_widget_76", ui_page_4_widget_76, (false) != 0);
}

/* from custom/events.lua */
void on_widget_84_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_71", ui_page_4_widget_71, "告警已静音 · 2 条待处理");
    ui_wreg_set_value("ui_page_4_widget_80", ui_page_4_widget_80, (int32_t)(35));
}

/* from custom/events.lua */
void on_widget_85_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_71", ui_page_4_widget_71, "✓ 今日告警已全部清除");
    ui_wreg_set_value("ui_page_4_widget_80", ui_page_4_widget_80, (int32_t)(0));
}

/* from custom/events.lua */
void on_widget_82_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_4_widget_82) ? ui_safe_has_state(ui_page_4_widget_82, LV_STATE_CHECKED) : false);
    if (v) {
    ui_wreg_set_text("ui_page_4_widget_83", ui_page_4_widget_83, "告警推送 · 已开启");
    } else {
    ui_wreg_set_text("ui_page_4_widget_83", ui_page_4_widget_83, "告警推送 · 已关闭");
    }
}

/* from custom/events.lua */
void on_widget_47_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_48_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_49_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_3_create());
}

/* from custom/events.lua */
void on_widget_50_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_51_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_5_create());
}

/* from custom/events.lua */
void on_widget_65_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_66_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_67_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_68_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_69_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_5_create());
}

/* from custom/events.lua */
void on_widget_87_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_88_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_89_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_3_create());
}

/* from custom/events.lua */
void on_widget_90_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_5_create());
}

/* from custom/events.lua */
void on_widget_39_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ac_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_39)) { dev_set_state(ui_page_2_widget_39, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_33_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("curtain_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_33_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("curtain_dev", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("curtain_dev", _tgnxt); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_39_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("ac_dev", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("ac_dev", _tgnxt); if(ui_obj_alive(ui_page_2_widget_39)) { dev_set_state(ui_page_2_widget_39, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_45_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ac_dev", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_39)) { dev_set_state(ui_page_2_widget_39, DEV_STATE_RESET); };
    ui_toast("复位 · 已复位");
}

/* from custom/events.lua */
void on_widget_43_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ac_dev", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_39)) { dev_set_state(ui_page_2_widget_39, DEV_STATE_RUN); };
    ui_toast("启动 · 已启动");
}

/* from custom/events.lua */
void on_widget_44_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ac_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_39)) { dev_set_state(ui_page_2_widget_39, DEV_STATE_STOP); };
    ui_toast("停止 · 已停止");
}

/* from custom/events.lua */
void on_widget_31_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double st = state_tgl_btn_bed_light;
    if ((st == 1)) {
    ui_wreg_set_text("ui_page_2_widget_30", ui_page_2_widget_30, "○ 卧室灯带 · 关");
    state_tgl_btn_bed_light = 0;
    } else {
    ui_wreg_set_text("ui_page_2_widget_30", ui_page_2_widget_30, "● 卧室灯带 · 开");
    state_tgl_btn_bed_light = 1;
    }
}

/* from custom/events.lua */
void on_widget_36_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("curtain_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
    ui_toast("闭合 · 已停止");
}

/* from custom/events.lua */
void on_widget_35_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("curtain_dev", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_RUN); };
    ui_toast("开启 · 已启动");
}

/* from custom/events.lua */
void on_widget_37_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("curtain_dev", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_RESET); };
    ui_toast("复位 · 已复位");
}

/* from custom/events.lua */
void on_widget_24_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double st = state_tgl_btn_living_light;
    if ((st == 1)) {
    ui_wreg_set_text("ui_page_2_widget_23", ui_page_2_widget_23, "○ 客厅主灯 · 关");
    state_tgl_btn_living_light = 0;
    } else {
    ui_wreg_set_text("ui_page_2_widget_23", ui_page_2_widget_23, "● 客厅主灯 · 开");
    state_tgl_btn_living_light = 1;
    }
}

void on_widget_99_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    /* TODO: on_widget_99_clicked */
}

