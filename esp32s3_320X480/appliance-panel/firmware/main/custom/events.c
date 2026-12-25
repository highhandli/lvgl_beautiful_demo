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

static void ui_timer_t1(lv_timer_t * t);
static void ui_timer_t2(lv_timer_t * t);
static void ui_timer_t3(lv_timer_t * t);
static void ui_timer_t4(lv_timer_t * t);
static void ui_timer_t5(lv_timer_t * t);
static void ui_timer_t6(lv_timer_t * t);
static void ui_timer_t7(lv_timer_t * t);
static void ui_timer_t8(lv_timer_t * t);
static void ui_timer_t9(lv_timer_t * t);
static double t4(double ctx);
static double t5(double ctx);
static double t6(double ctx);
static double t7(double ctx);
static double t8(double ctx);
static double t9(double ctx);

static double t4(double ctx)
{
    return 0;
}

static double t5(double ctx)
{
    return 0;
}

static double t6(double ctx)
{
    return 0;
}

static double t7(double ctx)
{
    return 0;
}

static double t8(double ctx)
{
    return 0;
}

static double t9(double ctx)
{
    return 0;
}

/* from custom/events.lua */
void on_widget_11_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("coffee_maker", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_12_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("washing_machine", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_13_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("air_purifier", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_1_widget_2", ui_page_1_widget_2, "● 晨间场景");
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_1_widget_2", ui_page_1_widget_2, "● 洁净场景");
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_19_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_20_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_21_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_22_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_35_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("coffee_maker", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_24", ui_page_2_widget_24, "● 冲煮中 · 98°C");
    ui_every((uint32_t)(1500), ui_timer_t9);
}

/* from custom/events.lua */
void on_widget_36_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("coffee_maker", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_24", ui_page_2_widget_24, "● 已停止");
    ui_every((uint32_t)(800), ui_timer_t5);
}

/* from custom/events.lua */
void on_widget_37_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("coffee_maker", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_2_widget_24", ui_page_2_widget_24, "○ 复位中");
    ui_every((uint32_t)(800), ui_timer_t4);
}

/* from custom/events.lua */
void on_widget_32_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_2_widget_28", ui_page_2_widget_28, "目标 %s ℃", _lua_tostr((ui_obj_alive(ui_page_2_widget_32) ? ui_safe_get_value(ui_page_2_widget_32) : 0)));
}

/* from custom/events.lua */
void on_widget_33_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_level(ui_page_1_widget_11, (int32_t)((ui_obj_alive(ui_page_2_widget_33) ? ui_safe_get_value(ui_page_2_widget_33) : 0))); };
    ui_wreg_set_text_fmt("ui_page_2_widget_34", ui_page_2_widget_34, "浓度档位 %s", _lua_tostr((ui_obj_alive(ui_page_2_widget_33) ? ui_safe_get_value(ui_page_2_widget_33) : 0)));
}

/* from custom/events.lua */
void on_widget_56_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("washing_machine", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_3_widget_46", ui_page_3_widget_46, "● 洗涤中");
    ui_every((uint32_t)(2000), ui_timer_t6);
}

/* from custom/events.lua */
void on_widget_57_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("washing_machine", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_3_widget_46", ui_page_3_widget_46, "○ 已暂停");
    ui_every((uint32_t)(800), ui_timer_t7);
}

/* from custom/events.lua */
void on_widget_58_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("washing_machine", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_RESET); };
    ui_wreg_set_value("ui_page_3_widget_49", ui_page_3_widget_49, (int32_t)(0));
    ui_wreg_set_text("ui_page_3_widget_50", ui_page_3_widget_50, "已完成 0%");
    ui_wreg_set_text("ui_page_3_widget_46", ui_page_3_widget_46, "○ 已复位");
    ui_every((uint32_t)(800), ui_timer_t8);
}

/* from custom/events.lua */
void on_widget_53_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_3_widget_51", ui_page_3_widget_51, "已选程序 %s", _lua_tostr((ui_obj_alive(ui_page_3_widget_53) ? ui_safe_get_selected(ui_page_3_widget_53) : 0)));
}

/* from custom/events.lua */
void on_widget_77_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("air_purifier", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_4_widget_66", ui_page_4_widget_66, "● 净化中 · 22");
    ui_every((uint32_t)(1200), ui_timer_t1);
}

/* from custom/events.lua */
void on_widget_78_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("air_purifier", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_4_widget_66", ui_page_4_widget_66, "○ 已关闭");
    ui_every((uint32_t)(800), ui_timer_t2);
}

/* from custom/events.lua */
void on_widget_79_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("air_purifier", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_RESET); };
    ui_wreg_set_value("ui_page_4_widget_69", ui_page_4_widget_69, (int32_t)(0));
    ui_wreg_set_text("ui_page_4_widget_66", ui_page_4_widget_66, "○ 计数复位");
    ui_every((uint32_t)(800), ui_timer_t3);
}

/* from custom/events.lua */
void on_widget_74_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_level(ui_page_1_widget_13, (int32_t)((ui_obj_alive(ui_page_4_widget_74) ? ui_safe_get_value(ui_page_4_widget_74) : 0))); };
    ui_wreg_set_text_fmt("ui_page_4_widget_71", ui_page_4_widget_71, "风速 %s 档", _lua_tostr((ui_obj_alive(ui_page_4_widget_74) ? ui_safe_get_value(ui_page_4_widget_74) : 0)));
}

/* from custom/events.lua */
void on_widget_75_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if ((ui_obj_alive(ui_page_4_widget_75) ? ui_safe_has_state(ui_page_4_widget_75, LV_STATE_CHECKED) : false)) {
    ui_wreg_set_text("ui_page_4_widget_76", ui_page_4_widget_76, "● 自动模式 · 按空气联动");
    } else {
    ui_wreg_set_text("ui_page_4_widget_76", ui_page_4_widget_76, "○ 手动模式");
    }
}

/* from custom/events.lua */
void on_widget_96_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_5_widget_97", ui_page_5_widget_97, "亮度 %s %%", _lua_tostr((ui_obj_alive(ui_page_5_widget_96) ? ui_safe_get_value(ui_page_5_widget_96) : 0)));
}

/* from custom/events.lua */
void on_widget_98_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_87", ui_page_5_widget_87, "⚠ 已恢复出厂 · 重启中");
    ui_devreg_set("coffee_maker", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_11)) { dev_set_state(ui_page_1_widget_11, DEV_STATE_RESET); };
    ui_devreg_set("washing_machine", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_12)) { dev_set_state(ui_page_1_widget_12, DEV_STATE_RESET); };
    ui_devreg_set("air_purifier", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_13)) { dev_set_state(ui_page_1_widget_13, DEV_STATE_RESET); };
}

/* from custom/events.lua */
void on_widget_100_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_99_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(240), 0);
}

/* from custom/events.lua */
void on_widget_38_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_41_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_42_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_3_create());
}

/* from custom/events.lua */
void on_widget_43_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_44_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_5_create());
}

/* from custom/events.lua */
void on_widget_59_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_61_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_62_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_63_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_64_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_5_create());
}

/* from custom/events.lua */
void on_widget_80_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_82_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_83_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_84_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_3_create());
}

/* from custom/events.lua */
void on_widget_85_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_5_create());
}

/* from custom/events.lua */
void on_widget_26_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("coffee_maker_2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_26)) { dev_set_state(ui_page_2_widget_26, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_48_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("washing_machine_2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_48)) { dev_set_state(ui_page_3_widget_48, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_68_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("air_purifier_2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_68)) { dev_set_state(ui_page_4_widget_68, DEV_STATE_STOP); };
}

void t1(lv_event_t * e)
{
    LV_UNUSED(e);
    /* TODO: t1 */
}

void t2(lv_event_t * e)
{
    LV_UNUSED(e);
    /* TODO: t2 */
}

void t3(lv_event_t * e)
{
    LV_UNUSED(e);
    /* TODO: t3 */
}

static void ui_timer_t1(lv_timer_t * t)
{
    (void)t;
    t1(NULL);
}

static void ui_timer_t2(lv_timer_t * t)
{
    (void)t;
    t2(NULL);
}

static void ui_timer_t3(lv_timer_t * t)
{
    (void)t;
    t3(NULL);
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

static void ui_timer_t8(lv_timer_t * t)
{
    (void)t;
    (void)t8(0);
}

static void ui_timer_t9(lv_timer_t * t)
{
    (void)t;
    (void)t9(0);
}
