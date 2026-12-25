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

static double state_ventst = 0.0;
static double state_pumpst = 0.0;

/* from custom/events.lua */
void on_widget_12_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    ui_devreg_set("pump_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_STOP); };
    ui_devreg_set("pump_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "○ 已停止");
    ui_wreg_set_text("ui_page_1_widget_13", ui_page_1_widget_13, "○ 已停止");
}

/* from custom/events.lua */
void on_widget_12_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_pumpst;
    if ((s == 0)) {
    state_pumpst = 1;
    ui_devreg_set("pump_icon", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_RUN); };
    ui_devreg_set("pump_main", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "● 运行中");
    ui_wreg_set_text("ui_page_1_widget_13", ui_page_1_widget_13, "● 运行中");
    } else {
    state_pumpst = 0;
    ui_devreg_set("pump_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_STOP); };
    ui_devreg_set("pump_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "○ 已停止");
    ui_wreg_set_text("ui_page_1_widget_13", ui_page_1_widget_13, "○ 已停止");
    }
}

/* from custom/events.lua */
void on_widget_16_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_ventst = 0;
    ui_devreg_set("vent_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
    ui_devreg_set("vent_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_59)) { dev_set_state(ui_page_3_widget_59, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "○ 已停止");
    ui_wreg_set_text("ui_page_1_widget_17", ui_page_1_widget_17, "○ 已停止");
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_ventst;
    if ((s == 0)) {
    state_ventst = 1;
    ui_devreg_set("vent_icon", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_RUN); };
    ui_devreg_set("vent_main", DEV_STATE_RUN); if(ui_obj_alive(ui_page_3_widget_59)) { dev_set_state(ui_page_3_widget_59, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "● 运行中");
    ui_wreg_set_text("ui_page_1_widget_17", ui_page_1_widget_17, "● 运行中");
    } else {
    state_ventst = 0;
    ui_devreg_set("vent_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
    ui_devreg_set("vent_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_59)) { dev_set_state(ui_page_3_widget_59, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "○ 已停止");
    ui_wreg_set_text("ui_page_1_widget_17", ui_page_1_widget_17, "○ 已停止");
    }
}

/* from custom/events.lua */
void on_widget_24_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_25_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_26_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_27_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_31_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_57_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_77_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_98_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_102_clicked(lv_event_t * e)
{
    LV_UNUSED(e);

}

/* from custom/events.lua */
void on_widget_33_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    ui_devreg_set("pump_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
    ui_devreg_set("pump_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "○ 已停止");
    ui_wreg_set_text("ui_page_1_widget_13", ui_page_1_widget_13, "○ 已停止");
}

/* from custom/events.lua */
void on_widget_59_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_ventst = 0;
    ui_devreg_set("vent_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_59)) { dev_set_state(ui_page_3_widget_59, DEV_STATE_STOP); };
    ui_devreg_set("vent_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "○ 已停止");
    ui_wreg_set_text("ui_page_1_widget_17", ui_page_1_widget_17, "○ 已停止");
}

/* from custom/events.lua */
void on_widget_33_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_pumpst;
    if ((s == 0)) {
    state_pumpst = 1;
    ui_devreg_set("pump_main", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_RUN); };
    ui_devreg_set("pump_icon", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "● 运行中");
    ui_wreg_set_text("ui_page_1_widget_13", ui_page_1_widget_13, "● 运行中");
    } else {
    state_pumpst = 0;
    ui_devreg_set("pump_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
    ui_devreg_set("pump_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "○ 已停止");
    ui_wreg_set_text("ui_page_1_widget_13", ui_page_1_widget_13, "○ 已停止");
    }
}

/* from custom/events.lua */
void on_widget_59_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double s = state_ventst;
    if ((s == 0)) {
    state_ventst = 1;
    ui_devreg_set("vent_main", DEV_STATE_RUN); if(ui_obj_alive(ui_page_3_widget_59)) { dev_set_state(ui_page_3_widget_59, DEV_STATE_RUN); };
    ui_devreg_set("vent_icon", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "● 运行中");
    ui_wreg_set_text("ui_page_1_widget_17", ui_page_1_widget_17, "● 运行中");
    } else {
    state_ventst = 0;
    ui_devreg_set("vent_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_59)) { dev_set_state(ui_page_3_widget_59, DEV_STATE_STOP); };
    ui_devreg_set("vent_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "○ 已停止");
    ui_wreg_set_text("ui_page_1_widget_17", ui_page_1_widget_17, "○ 已停止");
    }
}

/* from custom/events.lua */
void on_widget_48_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    ui_devreg_set("pump_main", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_RESET); };
    ui_devreg_set("pump_icon", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "● 已复位");
    ui_wreg_set_text("ui_page_1_widget_13", ui_page_1_widget_13, "● 已复位");
}

/* from custom/events.lua */
void on_widget_75_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_ventst = 0;
    ui_devreg_set("vent_main", DEV_STATE_RESET); if(ui_obj_alive(ui_page_3_widget_59)) { dev_set_state(ui_page_3_widget_59, DEV_STATE_RESET); };
    ui_devreg_set("vent_icon", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "● 已复位");
    ui_wreg_set_text("ui_page_1_widget_17", ui_page_1_widget_17, "● 已复位");
}

/* from custom/events.lua */
void on_widget_46_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 1;
    ui_devreg_set("pump_main", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_RUN); };
    ui_devreg_set("pump_icon", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "● 运行中");
    ui_wreg_set_text("ui_page_1_widget_13", ui_page_1_widget_13, "● 运行中");
}

/* from custom/events.lua */
void on_widget_47_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    ui_devreg_set("pump_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
    ui_devreg_set("pump_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "○ 已停止");
    ui_wreg_set_text("ui_page_1_widget_13", ui_page_1_widget_13, "○ 已停止");
}

/* from custom/events.lua */
void on_widget_49_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_pumpst = 0;
    ui_devreg_set("pump_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
    ui_devreg_set("pump_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_34", ui_page_2_widget_34, "■ 急停锁定");
    ui_wreg_set_text("ui_page_1_widget_13", ui_page_1_widget_13, "■ 急停锁定");
}

/* from custom/events.lua */
void on_widget_73_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_ventst = 1;
    ui_devreg_set("vent_main", DEV_STATE_RUN); if(ui_obj_alive(ui_page_3_widget_59)) { dev_set_state(ui_page_3_widget_59, DEV_STATE_RUN); };
    ui_devreg_set("vent_icon", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "● 运行中");
    ui_wreg_set_text("ui_page_1_widget_17", ui_page_1_widget_17, "● 运行中");
}

/* from custom/events.lua */
void on_widget_74_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    state_ventst = 0;
    ui_devreg_set("vent_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_59)) { dev_set_state(ui_page_3_widget_59, DEV_STATE_STOP); };
    ui_devreg_set("vent_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "○ 已停止");
    ui_wreg_set_text("ui_page_1_widget_17", ui_page_1_widget_17, "○ 已停止");
}

/* from custom/events.lua */
void on_vent_estop_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("vent_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_59)) { dev_set_state(ui_page_3_widget_59, DEV_STATE_STOP); };
    ui_devreg_set("vent_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "■ 急停锁定");
    ui_wreg_set_text("ui_page_1_widget_17", ui_page_1_widget_17, "■ 急停锁定");
}

