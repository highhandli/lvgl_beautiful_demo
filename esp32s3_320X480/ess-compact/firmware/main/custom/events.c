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

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("⚠ 告警处理 · 已执行");
}

/* from custom/events.lua */
void on_widget_20_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_21_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_22_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_23_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_25_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_45_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_66_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_83_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_30_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "● 空闲");
    ui_wreg_set_text("ui_page_2_widget_42", ui_page_2_widget_42, "1 号枪口已结束会话");
}

/* from custom/events.lua */
void on_widget_35_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_33", ui_page_2_widget_33, "● 空闲");
    ui_wreg_set_text("ui_page_2_widget_42", ui_page_2_widget_42, "2 号枪口已结束会话");
}

/* from custom/events.lua */
void on_widget_36_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_33", ui_page_2_widget_33, "● 充电中");
    ui_wreg_set_text("ui_page_2_widget_42", ui_page_2_widget_42, "2 号枪口已复位");
}

/* from custom/events.lua */
void on_widget_94_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_96", ui_page_5_widget_96, "✓ 对账单已生成");
}

/* from custom/events.lua */
void on_widget_43_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_64_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_81_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_97_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_75_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("bat_thermal_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_75)) { dev_set_state(ui_page_4_widget_75, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_51_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("下发调度策略 · 已执行");
}

/* from custom/events.lua */
void on_widget_78_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("bat_thermal_1", DEV_STATE_RESET); if(ui_obj_alive(ui_page_4_widget_75)) { dev_set_state(ui_page_4_widget_75, DEV_STATE_RESET); };
    ui_toast("复位热控 · 已复位");
}

/* from custom/events.lua */
void on_widget_76_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("bat_thermal_1", DEV_STATE_RUN); if(ui_obj_alive(ui_page_4_widget_75)) { dev_set_state(ui_page_4_widget_75, DEV_STATE_RUN); };
    ui_toast("启动 · 已启动");
}

/* from custom/events.lua */
void on_widget_77_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("bat_thermal_1", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_75)) { dev_set_state(ui_page_4_widget_75, DEV_STATE_STOP); };
    ui_toast("停止 · 已停止");
}

