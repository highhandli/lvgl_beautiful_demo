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
void on_widget_16_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("cabin_ahu", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
    ui_devreg_set("ctrl_ahu", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_47)) { dev_set_state(ui_page_2_widget_47, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("cabin_ahu", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("cabin_ahu", _tgnxt); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, _tgnxt); }; };
    { int _tgst = ui_devreg_get("ctrl_ahu", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("ctrl_ahu", _tgnxt); if(ui_obj_alive(ui_page_2_widget_47)) { dev_set_state(ui_page_2_widget_47, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_18_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("cabin_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_18)) { dev_set_state(ui_page_1_widget_18, DEV_STATE_STOP); };
    ui_devreg_set("ctrl_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_18_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("cabin_fan", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("cabin_fan", _tgnxt); if(ui_obj_alive(ui_page_1_widget_18)) { dev_set_state(ui_page_1_widget_18, _tgnxt); }; };
    { int _tgst = ui_devreg_get("ctrl_fan", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("ctrl_fan", _tgnxt); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_20_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("cabin_vent", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_20)) { dev_set_state(ui_page_1_widget_20, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_20_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("cabin_vent", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("cabin_vent", _tgnxt); if(ui_obj_alive(ui_page_1_widget_20)) { dev_set_state(ui_page_1_widget_20, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_27_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_28_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_29_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_32_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_71_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_95_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(240), 0);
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
    ui_nav_load(ui_page_3_create());
}

/* from custom/events.lua */
void on_widget_67_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_68_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_89_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_90_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_91_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_92_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_120_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_121_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_48_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ctrl_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, DEV_STATE_STOP); };
    ui_devreg_set("cabin_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_18)) { dev_set_state(ui_page_1_widget_18, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_47_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ctrl_ahu", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_47)) { dev_set_state(ui_page_2_widget_47, DEV_STATE_STOP); };
    ui_devreg_set("cabin_ahu", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_47_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("ctrl_ahu", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("ctrl_ahu", _tgnxt); if(ui_obj_alive(ui_page_2_widget_47)) { dev_set_state(ui_page_2_widget_47, _tgnxt); }; };
    { int _tgst = ui_devreg_get("cabin_ahu", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("cabin_ahu", _tgnxt); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_48_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("ctrl_fan", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("ctrl_fan", _tgnxt); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, _tgnxt); }; };
    { int _tgst = ui_devreg_get("cabin_fan", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("cabin_fan", _tgnxt); if(ui_obj_alive(ui_page_1_widget_18)) { dev_set_state(ui_page_1_widget_18, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_51_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ctrl_ahu", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_47)) { dev_set_state(ui_page_2_widget_47, DEV_STATE_RESET); };
    ui_devreg_set("cabin_ahu", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_RESET); };
}

/* from custom/events.lua */
void on_widget_49_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ctrl_ahu", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_47)) { dev_set_state(ui_page_2_widget_47, DEV_STATE_RUN); };
    ui_devreg_set("cabin_ahu", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_RUN); };
}

/* from custom/events.lua */
void on_widget_50_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ctrl_ahu", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_47)) { dev_set_state(ui_page_2_widget_47, DEV_STATE_STOP); };
    ui_devreg_set("cabin_ahu", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_115_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("长按恢复出厂 · 已复位");
}

/* from custom/events.lua */
void on_widget_54_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ctrl_fan", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, DEV_STATE_RESET); };
    ui_devreg_set("cabin_fan", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_18)) { dev_set_state(ui_page_1_widget_18, DEV_STATE_RESET); };
}

/* from custom/events.lua */
void on_widget_52_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ctrl_fan", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, DEV_STATE_RUN); };
    ui_devreg_set("cabin_fan", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_18)) { dev_set_state(ui_page_1_widget_18, DEV_STATE_RUN); };
}

/* from custom/events.lua */
void on_widget_53_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("ctrl_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_48)) { dev_set_state(ui_page_2_widget_48, DEV_STATE_STOP); };
    ui_devreg_set("cabin_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_18)) { dev_set_state(ui_page_1_widget_18, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_111_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("保存设置 · 已执行");
}

