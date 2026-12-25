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

static double state_valvest = 0.0;
static double state_motorst = 0.0;
static double state_pumpst = 0.0;

/* from custom/events.lua */
void on_widget_13_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    ui_devreg_set("dev_pump", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
    ui_devreg_set("dev_c_pump", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_42)) { dev_set_state(ui_page_2_widget_42, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "○ 已停止");
}

/* from custom/events.lua */
void on_widget_13_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_pumpst;
    if ((s == 0)) {
    state_pumpst = 1;
    ui_devreg_set("dev_pump", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_RUN); };
    ui_devreg_set("dev_c_pump", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_42)) { dev_set_state(ui_page_2_widget_42, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "● 运行中");
    } else {
    state_pumpst = 0;
    ui_devreg_set("dev_pump", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
    ui_devreg_set("dev_c_pump", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_42)) { dev_set_state(ui_page_2_widget_42, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "○ 已停止");
    }
}

/* from custom/events.lua */
void on_widget_14_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_motorst = 0;
    ui_devreg_set("dev_motor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_STOP); };
    ui_devreg_set("dev_c_motor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_53)) { dev_set_state(ui_page_2_widget_53, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_52", ui_page_2_widget_52, "○ 已停止");
}

/* from custom/events.lua */
void on_widget_14_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_motorst;
    if ((s == 0)) {
    state_motorst = 1;
    ui_devreg_set("dev_motor", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_RUN); };
    ui_devreg_set("dev_c_motor", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_53)) { dev_set_state(ui_page_2_widget_53, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_52", ui_page_2_widget_52, "● 运行中");
    } else {
    state_motorst = 0;
    ui_devreg_set("dev_motor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_STOP); };
    ui_devreg_set("dev_c_motor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_53)) { dev_set_state(ui_page_2_widget_53, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_52", ui_page_2_widget_52, "○ 已停止");
    }
}

/* from custom/events.lua */
void on_widget_15_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_valvest = 0;
    ui_devreg_set("dev_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
    ui_devreg_set("dev_c_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_64)) { dev_set_state(ui_page_2_widget_64, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_63", ui_page_2_widget_63, "○ 关阀");
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_valvest;
    if ((s == 0)) {
    state_valvest = 1;
    ui_devreg_set("dev_valve", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_RUN); };
    ui_devreg_set("dev_c_valve", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_64)) { dev_set_state(ui_page_2_widget_64, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_63", ui_page_2_widget_63, "● 开阀");
    } else {
    state_valvest = 0;
    ui_devreg_set("dev_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
    ui_devreg_set("dev_c_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_64)) { dev_set_state(ui_page_2_widget_64, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_63", ui_page_2_widget_63, "○ 关阀");
    }
}

/* from custom/events.lua */
void on_widget_16_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_fan", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_fan", _tgnxt); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_17_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_pump2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_17)) { dev_set_state(ui_page_1_widget_17, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_17_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_pump2", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_pump2", _tgnxt); if(ui_obj_alive(ui_page_1_widget_17)) { dev_set_state(ui_page_1_widget_17, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_18_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_motor2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_18)) { dev_set_state(ui_page_1_widget_18, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_18_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_motor2", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_motor2", _tgnxt); if(ui_obj_alive(ui_page_1_widget_18)) { dev_set_state(ui_page_1_widget_18, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_27_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_29_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_30_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_3_create());
}

/* from custom/events.lua */
void on_widget_31_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_32_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_5_create());
}

/* from custom/events.lua */
void on_widget_38_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_76_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_91_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_95_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_109_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_113_clicked(lv_event_t * e)
{
    LV_UNUSED(e);

}

/* from custom/events.lua */
void on_widget_64_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_valvest = 0;
    ui_devreg_set("dev_c_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_64)) { dev_set_state(ui_page_2_widget_64, DEV_STATE_STOP); };
    ui_devreg_set("dev_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_63", ui_page_2_widget_63, "○ 关阀");
}

/* from custom/events.lua */
void on_widget_53_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_motorst = 0;
    ui_devreg_set("dev_c_motor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_53)) { dev_set_state(ui_page_2_widget_53, DEV_STATE_STOP); };
    ui_devreg_set("dev_motor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_52", ui_page_2_widget_52, "○ 已停止");
}

/* from custom/events.lua */
void on_widget_42_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    ui_devreg_set("dev_c_pump", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_42)) { dev_set_state(ui_page_2_widget_42, DEV_STATE_STOP); };
    ui_devreg_set("dev_pump", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "○ 已停止");
}

/* from custom/events.lua */
void on_widget_42_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_pumpst;
    if ((s == 0)) {
    state_pumpst = 1;
    ui_devreg_set("dev_c_pump", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_42)) { dev_set_state(ui_page_2_widget_42, DEV_STATE_RUN); };
    ui_devreg_set("dev_pump", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "● 运行中");
    } else {
    state_pumpst = 0;
    ui_devreg_set("dev_c_pump", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_42)) { dev_set_state(ui_page_2_widget_42, DEV_STATE_STOP); };
    ui_devreg_set("dev_pump", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "○ 已停止");
    }
}

/* from custom/events.lua */
void on_widget_53_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_motorst;
    if ((s == 0)) {
    state_motorst = 1;
    ui_devreg_set("dev_c_motor", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_53)) { dev_set_state(ui_page_2_widget_53, DEV_STATE_RUN); };
    ui_devreg_set("dev_motor", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_52", ui_page_2_widget_52, "● 运行中");
    } else {
    state_motorst = 0;
    ui_devreg_set("dev_c_motor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_53)) { dev_set_state(ui_page_2_widget_53, DEV_STATE_STOP); };
    ui_devreg_set("dev_motor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_52", ui_page_2_widget_52, "○ 已停止");
    }
}

/* from custom/events.lua */
void on_widget_64_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_valvest;
    if ((s == 0)) {
    state_valvest = 1;
    ui_devreg_set("dev_c_valve", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_64)) { dev_set_state(ui_page_2_widget_64, DEV_STATE_RUN); };
    ui_devreg_set("dev_valve", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_63", ui_page_2_widget_63, "● 开阀");
    } else {
    state_valvest = 0;
    ui_devreg_set("dev_c_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_64)) { dev_set_state(ui_page_2_widget_64, DEV_STATE_STOP); };
    ui_devreg_set("dev_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_63", ui_page_2_widget_63, "○ 关阀");
    }
}

/* from custom/events.lua */
void on_widget_99_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("确认 · 已执行");
}

/* from custom/events.lua */
void on_widget_101_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("确认 · 已执行");
}

/* from custom/events.lua */
void on_widget_103_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("长按清除 · 已执行");
}

/* from custom/events.lua */
void on_widget_71_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    state_motorst = 0;
    state_valvest = 0;
    ui_devreg_set("dev_pump", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
    ui_devreg_set("dev_c_pump", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_42)) { dev_set_state(ui_page_2_widget_42, DEV_STATE_STOP); };
    ui_devreg_set("dev_motor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_STOP); };
    ui_devreg_set("dev_c_motor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_53)) { dev_set_state(ui_page_2_widget_53, DEV_STATE_STOP); };
    ui_devreg_set("dev_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
    ui_devreg_set("dev_c_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_64)) { dev_set_state(ui_page_2_widget_64, DEV_STATE_STOP); };
    ui_devreg_set("dev_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
    ui_devreg_set("dev_pump2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_17)) { dev_set_state(ui_page_1_widget_17, DEV_STATE_STOP); };
    ui_devreg_set("dev_motor2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_18)) { dev_set_state(ui_page_1_widget_18, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "■ 急停");
    ui_wreg_set_text("ui_page_2_widget_52", ui_page_2_widget_52, "■ 急停");
    ui_wreg_set_text("ui_page_2_widget_63", ui_page_2_widget_63, "■ 急停");
    ui_toast("⚠ 全线急停 · 已停止");
}

/* from custom/events.lua */
void on_widget_60_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_motorst = 0;
    ui_devreg_set("dev_c_motor", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_53)) { dev_set_state(ui_page_2_widget_53, DEV_STATE_RESET); };
    ui_devreg_set("dev_motor", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_2_widget_52", ui_page_2_widget_52, "● 已复位");
}

/* from custom/events.lua */
void on_widget_58_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_motorst = 1;
    ui_devreg_set("dev_c_motor", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_53)) { dev_set_state(ui_page_2_widget_53, DEV_STATE_RUN); };
    ui_devreg_set("dev_motor", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_52", ui_page_2_widget_52, "● 运行中");
}

/* from custom/events.lua */
void on_widget_59_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_motorst = 0;
    ui_devreg_set("dev_c_motor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_53)) { dev_set_state(ui_page_2_widget_53, DEV_STATE_STOP); };
    ui_devreg_set("dev_motor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_52", ui_page_2_widget_52, "○ 已停止");
}

/* from custom/events.lua */
void on_widget_49_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    ui_devreg_set("dev_c_pump", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_42)) { dev_set_state(ui_page_2_widget_42, DEV_STATE_RESET); };
    ui_devreg_set("dev_pump", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "● 已复位");
}

/* from custom/events.lua */
void on_widget_47_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 1;
    ui_devreg_set("dev_c_pump", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_42)) { dev_set_state(ui_page_2_widget_42, DEV_STATE_RUN); };
    ui_devreg_set("dev_pump", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "● 运行中");
}

/* from custom/events.lua */
void on_widget_48_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    ui_devreg_set("dev_c_pump", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_42)) { dev_set_state(ui_page_2_widget_42, DEV_STATE_STOP); };
    ui_devreg_set("dev_pump", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_41", ui_page_2_widget_41, "○ 已停止");
}

/* from custom/events.lua */
void on_widget_81_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("⇩ 导出报表 · 已执行");
}

/* from custom/events.lua */
void on_widget_68_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_valvest = 0;
    ui_devreg_set("dev_c_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_64)) { dev_set_state(ui_page_2_widget_64, DEV_STATE_STOP); };
    ui_devreg_set("dev_valve", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_63", ui_page_2_widget_63, "○ 关阀");
}

/* from custom/events.lua */
void on_widget_67_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_valvest = 1;
    ui_devreg_set("dev_c_valve", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_64)) { dev_set_state(ui_page_2_widget_64, DEV_STATE_RUN); };
    ui_devreg_set("dev_valve", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_63", ui_page_2_widget_63, "● 开阀");
}

/* from custom/events.lua */
void on_widget_69_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_valvest = 0;
    ui_devreg_set("dev_c_valve", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_64)) { dev_set_state(ui_page_2_widget_64, DEV_STATE_RESET); };
    ui_devreg_set("dev_valve", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_2_widget_63", ui_page_2_widget_63, "● 已复位");
}

/* from custom/events.lua */
void on_widget_121_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("✓ 保存并下发 · 已执行");
}

