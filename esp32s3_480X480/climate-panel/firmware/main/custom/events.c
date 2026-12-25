/* events.c - event handler implementations. Preserved across
 * regeneration; new handlers are appended, never removed. */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include "custom.h"
#include "ui/ui_ai.h"
#if defined(__has_include) && __has_include("devcomp.h")
#include "devcomp.h"
#endif

static double state_setp = 0.0;
static double state_mode = 0.0;
static double state_fan = 0.0;
static double state_airfan = 0.0;
static double state_period = 0.0;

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

/* from custom/events.lua */
void on_widget_9_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_10_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_11_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_12_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_18_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double t = ((ui_obj_alive(ui_page_2_widget_21) ? ui_safe_get_value(ui_page_2_widget_21) : 0) - 1);
    if ((t < 16)) {
    t = 16;
    }
    ui_wreg_set_value("ui_page_2_widget_21", ui_page_2_widget_21, (int32_t)(t));
    ui_wreg_set_text_fmt("ui_page_2_widget_20", ui_page_2_widget_20, "%s ℃", _lua_tostr(t));
    state_setp = t;
}

/* from custom/events.lua */
void on_widget_19_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double t = ((ui_obj_alive(ui_page_2_widget_21) ? ui_safe_get_value(ui_page_2_widget_21) : 0) + 1);
    if ((t > 30)) {
    t = 30;
    }
    ui_wreg_set_value("ui_page_2_widget_21", ui_page_2_widget_21, (int32_t)(t));
    ui_wreg_set_text_fmt("ui_page_2_widget_20", ui_page_2_widget_20, "%s ℃", _lua_tostr(t));
    state_setp = t;
}

/* from custom/events.lua */
void on_widget_21_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double t = (ui_obj_alive(ui_page_2_widget_21) ? ui_safe_get_value(ui_page_2_widget_21) : 0);
    ui_wreg_set_text_fmt("ui_page_2_widget_20", ui_page_2_widget_20, "%s ℃", _lua_tostr(t));
    state_setp = t;
}

/* from custom/events.lua */
void on_widget_26_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double on = (ui_obj_alive(ui_page_2_widget_26) ? ui_safe_has_state(ui_page_2_widget_26, LV_STATE_CHECKED) : false);
    if ((on == true)) {
    ui_wreg_set_text("ui_page_2_widget_16", ui_page_2_widget_16, "● 运行中 · 制冷");
    ui_wreg_set_checked("ui_page_2_widget_15", ui_page_2_widget_15, (true) != 0);
    } else {
    ui_wreg_set_text("ui_page_2_widget_16", ui_page_2_widget_16, "○ 已关闭");
    ui_wreg_set_checked("ui_page_2_widget_15", ui_page_2_widget_15, (false) != 0);
    }
}

/* from custom/events.lua */
void on_widget_22_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double m = (ui_obj_alive(ui_page_2_widget_22) ? ui_safe_get_selected(ui_page_2_widget_22) : 0);
    state_mode = m;
    if ((m == 0)) {
    ui_wreg_set_text("ui_page_2_widget_16", ui_page_2_widget_16, "● 运行中 · 制冷");
    }
    if ((m == 1)) {
    ui_wreg_set_text("ui_page_2_widget_16", ui_page_2_widget_16, "● 运行中 · 制热");
    }
    if ((m == 2)) {
    ui_wreg_set_text("ui_page_2_widget_16", ui_page_2_widget_16, "● 送风模式");
    }
    if ((m == 3)) {
    ui_wreg_set_text("ui_page_2_widget_16", ui_page_2_widget_16, "● 自动调节");
    }
}

/* from custom/events.lua */
void on_widget_24_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_2_widget_24) ? ui_safe_get_value(ui_page_2_widget_24) : 0);
    ui_wreg_set_value("ui_page_2_widget_25", ui_page_2_widget_25, (int32_t)(v));
    ui_wreg_set_text_fmt("ui_page_2_widget_23", ui_page_2_widget_23, "风速 %s%%", _lua_tostr(v));
    state_fan = v;
}

/* from custom/events.lua */
void on_widget_27_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_16", ui_page_2_widget_16, "⚠ 强力模式 · 20 分钟后恢复");
    ui_wreg_set_value("ui_page_2_widget_24", ui_page_2_widget_24, (int32_t)(100));
    ui_wreg_set_value("ui_page_2_widget_25", ui_page_2_widget_25, (int32_t)(100));
    ui_wreg_set_text("ui_page_2_widget_23", ui_page_2_widget_23, "风速 100%");
    state_fan = 100;
}

/* from custom/events.lua */
void on_widget_13_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_28_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_45_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_60_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_41_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double on = (ui_obj_alive(ui_page_3_widget_41) ? ui_safe_has_state(ui_page_3_widget_41, LV_STATE_CHECKED) : false);
    if ((on == true)) {
    ui_wreg_set_text("ui_page_3_widget_31", ui_page_3_widget_31, "● 净化中 · 自动");
    ui_wreg_set_checked("ui_page_3_widget_30", ui_page_3_widget_30, (true) != 0);
    } else {
    ui_wreg_set_text("ui_page_3_widget_31", ui_page_3_widget_31, "○ 已停机");
    ui_wreg_set_checked("ui_page_3_widget_30", ui_page_3_widget_30, (false) != 0);
    }
}

/* from custom/events.lua */
void on_widget_35_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_3_widget_35) ? ui_safe_get_value(ui_page_3_widget_35) : 0);
    ui_wreg_set_value("ui_page_3_widget_36", ui_page_3_widget_36, (int32_t)(v));
    ui_wreg_set_text_fmt("ui_page_3_widget_34", ui_page_3_widget_34, "风量 %s%%", _lua_tostr(v));
    state_airfan = v;
}

/* from custom/events.lua */
void on_widget_38_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_3_widget_38) ? ui_safe_get_value(ui_page_3_widget_38) : 0);
    ui_wreg_set_text_fmt("ui_page_3_widget_37", ui_page_3_widget_37, "开度 %s%%", _lua_tostr(v));
    ui_wreg_set_value("ui_page_3_widget_39", ui_page_3_widget_39, (int32_t)(v));
}

/* from custom/events.lua */
void on_widget_40_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double on = (ui_obj_alive(ui_page_3_widget_40) ? ui_safe_has_state(ui_page_3_widget_40, LV_STATE_CHECKED) : false);
    if ((on == true)) {
    ui_wreg_set_text("ui_page_3_widget_43", ui_page_3_widget_43, "✓ 自动联动已开 · PM2.5 超标自动升档");
    } else {
    ui_wreg_set_text("ui_page_3_widget_43", ui_page_3_widget_43, "○ 已切换手动 · 需手动调风量");
    }
}

/* from custom/events.lua */
void on_widget_42_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_value("ui_page_3_widget_35", ui_page_3_widget_35, (int32_t)(100));
    ui_wreg_set_value("ui_page_3_widget_36", ui_page_3_widget_36, (int32_t)(100));
    ui_wreg_set_text("ui_page_3_widget_34", ui_page_3_widget_34, "风量 100%");
    ui_wreg_set_text("ui_page_3_widget_43", ui_page_3_widget_43, "⚠ 强力净化 15 分钟");
    ui_wreg_set_checked("ui_page_3_widget_30", ui_page_3_widget_30, (true) != 0);
}

/* from custom/events.lua */
void on_widget_49_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if (((double)lv_dropdown_get_selected(lv_event_get_target(e)) == 0)) {
    if(ui_obj_alive(ui_page_4_widget_54)) { { static lv_coord_t _sd[] = {64,51,42,22,15,5,7,6,31,43}; ui_set_series(ui_page_4_widget_54, _sd, 10); }; };
    } else if (((double)lv_dropdown_get_selected(lv_event_get_target(e)) == 1)) {
    if(ui_obj_alive(ui_page_4_widget_54)) { { static lv_coord_t _sd[] = {51,48,34,17,9,17,28,54,50,43}; ui_set_series(ui_page_4_widget_54, _sd, 10); }; };
    } else if (((double)lv_dropdown_get_selected(lv_event_get_target(e)) == 2)) {
    if(ui_obj_alive(ui_page_4_widget_54)) { { static lv_coord_t _sd[] = {45,54,25,5,5,26,42,46,17,5}; ui_set_series(ui_page_4_widget_54, _sd, 10); }; };
    }
    double p = (ui_obj_alive(ui_page_4_widget_49) ? ui_safe_get_selected(ui_page_4_widget_49) : 0);
    state_period = p;
    if ((p == 0)) {
    ui_wreg_set_text("ui_page_4_widget_48", ui_page_4_widget_48, "● 已启用 · 早 06:30 升温至 24℃");
    }
    if ((p == 1)) {
    ui_wreg_set_text("ui_page_4_widget_48", ui_page_4_widget_48, "● 已启用 · 午 12:00 节能 26℃");
    }
    if ((p == 2)) {
    ui_wreg_set_text("ui_page_4_widget_48", ui_page_4_widget_48, "● 已启用 · 晚 22:30 睡眠 23℃");
    }
}

/* from custom/events.lua */
void on_widget_50_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double on = (ui_obj_alive(ui_page_4_widget_50) ? ui_safe_has_state(ui_page_4_widget_50, LV_STATE_CHECKED) : false);
    if ((on == true)) {
    ui_wreg_set_text("ui_page_4_widget_48", ui_page_4_widget_48, "● 已启用 · 早 06:30 升温至 24℃");
    ui_wreg_set_checked("ui_page_4_widget_47", ui_page_4_widget_47, (true) != 0);
    } else {
    ui_wreg_set_text("ui_page_4_widget_48", ui_page_4_widget_48, "○ 已暂停全部计划");
    ui_wreg_set_checked("ui_page_4_widget_47", ui_page_4_widget_47, (false) != 0);
    }
}

/* from custom/events.lua */
void on_widget_51_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double on = (ui_obj_alive(ui_page_4_widget_51) ? ui_safe_has_state(ui_page_4_widget_51, LV_STATE_CHECKED) : false);
    if ((on == true)) {
    ui_wreg_set_text("ui_page_4_widget_52", ui_page_4_widget_52, "外出 · 已开");
    ui_wreg_set_text("ui_page_4_widget_48", ui_page_4_widget_48, "● 外出节能 · 保持 28℃");
    } else {
    ui_wreg_set_text("ui_page_4_widget_52", ui_page_4_widget_52, "外出模式");
    ui_wreg_set_text("ui_page_4_widget_48", ui_page_4_widget_48, "● 已启用 · 早 06:30 升温至 24℃");
    }
}

/* from custom/events.lua */
void on_widget_55_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_56", ui_page_4_widget_56, "✓ 计划已保存 · 3 条生效");
    LV_LOG_USER("schedule saved");
}

/* from custom/events.lua */
void on_widget_57_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_58_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_59_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_63_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_5_widget_63) ? ui_safe_get_value(ui_page_5_widget_63) : 0);
    ui_wreg_set_value("ui_page_5_widget_64", ui_page_5_widget_64, (int32_t)(v));
    ui_wreg_set_text_fmt("ui_page_5_widget_62", ui_page_5_widget_62, "亮度 %s%%", _lua_tostr(v));
}

/* from custom/events.lua */
void on_widget_66_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double on = (ui_obj_alive(ui_page_5_widget_66) ? ui_safe_has_state(ui_page_5_widget_66, LV_STATE_CHECKED) : false);
    if ((on == true)) {
    ui_wreg_set_text("ui_page_5_widget_65", ui_page_5_widget_65, "按键音 · 已开启");
    } else {
    ui_wreg_set_text("ui_page_5_widget_65", ui_page_5_widget_65, "按键音 · 已静音");
    }
}

/* from custom/events.lua */
void on_widget_68_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double on = (ui_obj_alive(ui_page_5_widget_68) ? ui_safe_has_state(ui_page_5_widget_68, LV_STATE_CHECKED) : false);
    if ((on == true)) {
    ui_wreg_set_text("ui_page_5_widget_67", ui_page_5_widget_67, "离家保护 · 已开启");
    } else {
    ui_wreg_set_text("ui_page_5_widget_67", ui_page_5_widget_67, "离家保护 · 已关闭");
    }
}

/* from custom/events.lua */
void on_widget_70_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_69", ui_page_5_widget_69, "⚠ 已恢复出厂设置 · 正在重启");
}

/* from custom/events.lua */
void on_widget_70_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_69", ui_page_5_widget_69, "长按 3 秒确认恢复出厂设置");
}

/* from custom/events.lua */
void on_widget_71_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_72_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_73_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

