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
void on_widget_14_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("room_hvac", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_14_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("room_hvac", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("room_hvac", _tgnxt); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_15_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("room_light", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("room_light", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("room_light", _tgnxt); if(ui_obj_alive(ui_page_1_widget_15)) { dev_set_state(ui_page_1_widget_15, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_16_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("room_curtain", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("room_curtain", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("room_curtain", _tgnxt); if(ui_obj_alive(ui_page_1_widget_16)) { dev_set_state(ui_page_1_widget_16, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_18_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_26_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_27_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_28_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_29_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_30_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_54_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_56_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_57_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_58_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_80_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_81_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_83_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_84_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_100_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_101_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_102_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_104_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(200), 0);
}

/* from custom/events.lua */
void on_widget_43_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double c = (ui_obj_alive(ui_page_2_widget_43) ? ui_safe_has_state(ui_page_2_widget_43, LV_STATE_CHECKED) : false);
    if ((c == 1)) {
    ui_wreg_set_text("ui_page_2_widget_32", ui_page_2_widget_32, "运行模式 · 自动");
    } else {
    ui_wreg_set_text("ui_page_2_widget_32", ui_page_2_widget_32, "运行模式 · 手动");
    }
}

/* from custom/events.lua */
void on_widget_49_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("climate_hvac", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_46)) { dev_set_state(ui_page_2_widget_46, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_32", ui_page_2_widget_32, "运行模式 · 制冷送风中");
    ui_wreg_set_checked("ui_page_2_widget_39", ui_page_2_widget_39, (true) != 0);
    ui_wreg_set_text("ui_page_2_widget_47", ui_page_2_widget_47, "运行中 · 送风 3 档");
}

/* from custom/events.lua */
void on_widget_50_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("climate_hvac", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_46)) { dev_set_state(ui_page_2_widget_46, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_32", ui_page_2_widget_32, "运行模式 · 已停机");
    ui_wreg_set_checked("ui_page_2_widget_39", ui_page_2_widget_39, (false) != 0);
    ui_wreg_set_text("ui_page_2_widget_47", ui_page_2_widget_47, "已停机 · 待启动");
}

/* from custom/events.lua */
void on_widget_51_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("climate_hvac", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_46)) { dev_set_state(ui_page_2_widget_46, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_2_widget_32", ui_page_2_widget_32, "运行模式 · 已复位待机");
    ui_wreg_set_checked("ui_page_2_widget_39", ui_page_2_widget_39, (false) != 0);
    ui_wreg_set_text("ui_page_2_widget_47", ui_page_2_widget_47, "复位完成 · 待机");
}

/* from custom/events.lua */
void on_widget_62_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "当前场景 · 明亮");
    ui_devreg_set("scene_light", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_72)) { dev_set_state(ui_page_3_widget_72, DEV_STATE_STOP); };
    ui_wreg_set_value("ui_page_3_widget_68", ui_page_3_widget_68, (int32_t)(90));
    ui_wreg_set_text("ui_page_3_widget_69", ui_page_3_widget_69, "亮度 90 %");
}

/* from custom/events.lua */
void on_widget_63_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "当前场景 · 睡眠");
    ui_devreg_set("scene_light", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_72)) { dev_set_state(ui_page_3_widget_72, DEV_STATE_STOP); };
    ui_wreg_set_value("ui_page_3_widget_68", ui_page_3_widget_68, (int32_t)(20));
    ui_wreg_set_text("ui_page_3_widget_69", ui_page_3_widget_69, "亮度 20 %");
}

/* from custom/events.lua */
void on_widget_64_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "当前场景 · 阅读");
    ui_devreg_set("scene_light", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_72)) { dev_set_state(ui_page_3_widget_72, DEV_STATE_STOP); };
    ui_wreg_set_value("ui_page_3_widget_68", ui_page_3_widget_68, (int32_t)(65));
    ui_wreg_set_text("ui_page_3_widget_69", ui_page_3_widget_69, "亮度 65 %");
}

/* from custom/events.lua */
void on_widget_65_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_60", ui_page_3_widget_60, "当前场景 · 离开");
    ui_devreg_set("scene_light", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_72)) { dev_set_state(ui_page_3_widget_72, DEV_STATE_STOP); };
    ui_wreg_set_value("ui_page_3_widget_68", ui_page_3_widget_68, (int32_t)(0));
    ui_wreg_set_text("ui_page_3_widget_69", ui_page_3_widget_69, "亮度 0 %");
}

/* from custom/events.lua */
void on_widget_46_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("climate_hvac", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_46)) { dev_set_state(ui_page_2_widget_46, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_75_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("scene_curtain", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_75)) { dev_set_state(ui_page_3_widget_75, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_72_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("scene_light", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_72)) { dev_set_state(ui_page_3_widget_72, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_46_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("climate_hvac", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("climate_hvac", _tgnxt); if(ui_obj_alive(ui_page_2_widget_46)) { dev_set_state(ui_page_2_widget_46, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_72_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("scene_light", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("scene_light", _tgnxt); if(ui_obj_alive(ui_page_3_widget_72)) { dev_set_state(ui_page_3_widget_72, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_75_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("scene_curtain", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("scene_curtain", _tgnxt); if(ui_obj_alive(ui_page_3_widget_75)) { dev_set_state(ui_page_3_widget_75, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_77_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("scene_curtain", DEV_STATE_RUN); if(ui_obj_alive(ui_page_3_widget_75)) { dev_set_state(ui_page_3_widget_75, DEV_STATE_RUN); };
    ui_toast("打开 · 已启动");
}

/* from custom/events.lua */
void on_widget_78_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("scene_curtain", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_75)) { dev_set_state(ui_page_3_widget_75, DEV_STATE_STOP); };
    ui_toast("关闭 · 已停止");
}

/* from custom/events.lua */
void on_widget_97_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("呼叫前台 · 已启动");
}

/* from custom/events.lua */
void on_widget_98_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("解除呼叫 · 已启动");
}

/* from custom/events.lua */
void on_widget_120_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("语言切换将在下次启动生效");
}

/* from custom/events.lua */
void on_widget_121_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_value("ui_page_5_widget_109", ui_page_5_widget_109, (int32_t)(70));
    ui_wreg_set_value("ui_page_5_widget_113", ui_page_5_widget_113, (int32_t)(45));
    ui_wreg_set_checked("ui_page_5_widget_117", ui_page_5_widget_117, (false) != 0);
    ui_toast("已恢复默认设置");
}

/* from custom/events.lua */
void on_widget_122_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("面板将在 3 秒后重启（演示模式不生效）");
}

/* from custom/events.lua */
void on_widget_109_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("亮度已调节");
}

/* from custom/events.lua */
void on_widget_113_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("音量已调节");
}

/* from custom/events.lua */
void on_widget_117_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("免打扰模式已切换");
}

void on_widget_124_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    /* TODO: on_widget_124_clicked */
}

