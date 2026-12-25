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
void on_widget_12_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("pump_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_12_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("pump_icon", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("pump_icon", _tgnxt); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_16_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("vent_icon", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("vent_icon", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("vent_icon", _tgnxt); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, _tgnxt); }; };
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
    ui_devreg_set("pump_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_59_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("vent_main", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_59)) { dev_set_state(ui_page_3_widget_59, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_33_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("pump_main", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("pump_main", _tgnxt); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_59_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("vent_main", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("vent_main", _tgnxt); if(ui_obj_alive(ui_page_3_widget_59)) { dev_set_state(ui_page_3_widget_59, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_48_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("pump_main", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_33)) { dev_set_state(ui_page_2_widget_33, DEV_STATE_RESET); };
}

/* from custom/events.lua */
void on_widget_75_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("vent_main", DEV_STATE_RESET); if(ui_obj_alive(ui_page_3_widget_59)) { dev_set_state(ui_page_3_widget_59, DEV_STATE_RESET); };
}

