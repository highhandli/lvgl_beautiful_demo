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

static void ui_timer_t1(lv_timer_t * t);
static double t1(double ctx);

static double t1(double ctx)
{
    ui_devreg_set("car_dev", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_1_widget_9", ui_page_1_widget_9, "● 运行中");
    ui_cancel(ui_timer_t1);
    return 0;
}

/* from custom/events.lua */
void on_widget_14_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("car_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_14_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("car_dev", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("car_dev", _tgnxt); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_1_widget_8", ui_page_1_widget_8, "↑ 上行召梯已登记");
    ui_wreg_set_checked("ui_page_1_widget_18", ui_page_1_widget_18, (true) != 0);
    ui_devreg_set("car_dev", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_RUN); };
    ui_every((uint32_t)(1800), ui_timer_t1);
}

/* from custom/events.lua */
void on_widget_17_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_1_widget_8", ui_page_1_widget_8, "↓ 下行召梯已登记");
    ui_wreg_set_checked("ui_page_1_widget_18", ui_page_1_widget_18, (true) != 0);
    ui_devreg_set("car_dev", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_RUN); };
    ui_every((uint32_t)(1800), ui_timer_t1);
}

/* from custom/events.lua */
void on_widget_20_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_1_widget_9", ui_page_1_widget_9, "⚠ 困人报警已上报");
    ui_devreg_set("car_dev", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_1_widget_14)) { dev_set_state(ui_page_1_widget_14, DEV_STATE_FAULT); };
    ui_wreg_set_text("ui_page_1_widget_19", ui_page_1_widget_19, "已通知值班人员 · 请保持冷静");
}

/* from custom/events.lua */
void on_widget_20_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_1_widget_19", ui_page_1_widget_19, "⚠ 长按 1 秒确认困人报警");
}

/* from custom/events.lua */
void on_widget_21_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_22_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_23_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_24_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_25_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_30_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_27", ui_page_2_widget_27, "07");
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "▲ 上行");
    ui_devreg_set("car_dev_2", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_29)) { dev_set_state(ui_page_2_widget_29, DEV_STATE_RUN); };
}

/* from custom/events.lua */
void on_widget_31_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_27", ui_page_2_widget_27, "03");
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "▼ 下行");
    ui_devreg_set("car_dev_2", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_29)) { dev_set_state(ui_page_2_widget_29, DEV_STATE_RUN); };
}

/* from custom/events.lua */
void on_widget_32_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "■ 暂停 · 开门待客");
    ui_devreg_set("car_dev_2", DEV_STATE_PAUSE); if(ui_obj_alive(ui_page_2_widget_29)) { dev_set_state(ui_page_2_widget_29, DEV_STATE_PAUSE); };
}

/* from custom/events.lua */
void on_widget_33_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("car_dev_2", DEV_STATE_RESET); if(ui_obj_alive(ui_page_2_widget_29)) { dev_set_state(ui_page_2_widget_29, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_2_widget_28", ui_page_2_widget_28, "◇ 已复位待命");
    ui_wreg_set_text("ui_page_2_widget_27", ui_page_2_widget_27, "01");
}

/* from custom/events.lua */
void on_widget_45_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_46_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_47_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_71_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_61", ui_page_4_widget_61, "◆ 维保模式 · 检修运行中");
    ui_devreg_set("maint_dev", DEV_STATE_PAUSE); if(ui_obj_alive(ui_page_4_widget_70)) { dev_set_state(ui_page_4_widget_70, DEV_STATE_PAUSE); };
    ui_wreg_set_text("ui_page_4_widget_64", ui_page_4_widget_64, "厅外召已屏蔽，仅轿厢可操作");
}

/* from custom/events.lua */
void on_widget_72_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_61", ui_page_4_widget_61, "◇ 维保模式已退出");
    ui_devreg_set("maint_dev", DEV_STATE_RESET); if(ui_obj_alive(ui_page_4_widget_70)) { dev_set_state(ui_page_4_widget_70, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_4_widget_64", ui_page_4_widget_64, "召梯恢复正常");
}

/* from custom/events.lua */
void on_widget_62_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if (((ui_obj_alive(ui_page_4_widget_62) ? ui_safe_has_state(ui_page_4_widget_62, LV_STATE_CHECKED) : false) == true)) {
    ui_wreg_set_text("ui_page_4_widget_61", ui_page_4_widget_61, "◆ 维保模式已启用");
    ui_wreg_set_text("ui_page_4_widget_64", ui_page_4_widget_64, "厅外召已屏蔽，仅轿厢可操作");
    } else {
    ui_wreg_set_text("ui_page_4_widget_61", ui_page_4_widget_61, "◇ 维保模式已关闭");
    ui_wreg_set_text("ui_page_4_widget_64", ui_page_4_widget_64, "召梯恢复正常");
    }
}

/* from custom/events.lua */
void on_widget_74_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_75_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_76_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_54_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_49", ui_page_3_widget_49, "未处理 0 条");
    ui_wreg_set_text("ui_page_3_widget_51", ui_page_3_widget_51, "✓ 困人报警 · 已确认 · 值班人员 A");
    ui_wreg_set_text("ui_page_3_widget_50", ui_page_3_widget_50, "● 全部告警已确认");
}

/* from custom/events.lua */
void on_widget_55_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_51", ui_page_3_widget_51, "○ 困人报警 · 已挂起待复查");
}

/* from custom/events.lua */
void on_widget_57_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_58_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_59_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_78_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if (((double)lv_dropdown_get_selected(lv_event_get_target(e)) == 0)) {
    if(ui_obj_alive(ui_page_5_widget_80)) { { static lv_coord_t _sd[] = {70,49,31,18,13,5,5,11,27,45}; ui_set_series(ui_page_5_widget_80, _sd, 10); }; };
    } else if (((double)lv_dropdown_get_selected(lv_event_get_target(e)) == 1)) {
    if(ui_obj_alive(ui_page_5_widget_80)) { { static lv_coord_t _sd[] = {57,70,57,48,20,6,11,30,50,67}; ui_set_series(ui_page_5_widget_80, _sd, 10); }; };
    } else if (((double)lv_dropdown_get_selected(lv_event_get_target(e)) == 2)) {
    if(ui_obj_alive(ui_page_5_widget_80)) { { static lv_coord_t _sd[] = {54,58,26,8,5,31,57,55,22,5}; ui_set_series(ui_page_5_widget_80, _sd, 10); }; };
    }
    ui_wreg_set_text_fmt("ui_page_5_widget_79", ui_page_5_widget_79, "筛选 %s · 共 12 条", (ui_obj_alive(ui_page_5_widget_78) ? ui_widget_get_text(ui_page_5_widget_78) : ""));
}

/* from custom/events.lua */
void on_widget_84_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_79", ui_page_5_widget_79, "✓ 运行记录已导出 12 条");
}

/* from custom/events.lua */
void on_widget_85_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_86_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_87_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_88_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_29_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("car_dev_2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_29)) { dev_set_state(ui_page_2_widget_29, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_70_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("maint_dev", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_70)) { dev_set_state(ui_page_4_widget_70, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_29_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("car_dev_2", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("car_dev_2", _tgnxt); if(ui_obj_alive(ui_page_2_widget_29)) { dev_set_state(ui_page_2_widget_29, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_70_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("maint_dev", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("maint_dev", _tgnxt); if(ui_obj_alive(ui_page_4_widget_70)) { dev_set_state(ui_page_4_widget_70, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_38_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("car_dev_2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_2_widget_29)) { dev_set_state(ui_page_2_widget_29, DEV_STATE_STOP); };
    ui_toast("关门运行 · 已停止");
}

/* from custom/events.lua */
void on_widget_37_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("car_dev_2", DEV_STATE_RUN); if(ui_obj_alive(ui_page_2_widget_29)) { dev_set_state(ui_page_2_widget_29, DEV_STATE_RUN); };
    ui_toast("保持开门 · 已启动");
}

static void ui_timer_t1(lv_timer_t * t)
{
    (void)t;
    (void)t1(0);
}
