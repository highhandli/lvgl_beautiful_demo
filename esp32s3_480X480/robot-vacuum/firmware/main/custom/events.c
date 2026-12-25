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

static char state_vac[96] = "";
static char state_vac2[96] = "";

static char _lua_ts[64];
static const char * _lua_tostr(double v) {
    snprintf(_lua_ts, sizeof(_lua_ts), "%g", v);
    return _lua_ts;
}

static void ui_timer_t1(lv_timer_t * t);
static void ui_timer_t2(lv_timer_t * t);
static void ui_timer_t3(lv_timer_t * t);
static double t1(double ctx);
static double t2(double ctx);
static double t3(double ctx);

static double t1(double ctx)
{
    ui_cancel(ui_timer_t1);
    ui_wreg_set_text("ui_page_3_widget_44", ui_page_3_widget_44, "● 已停止");
    ui_wreg_set_text("ui_page_3_widget_51", ui_page_3_widget_51, "已停机 · 停靠充电座");
    ui_devreg_set("vac_robot2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_45)) { dev_set_state(ui_page_3_widget_45, DEV_STATE_STOP); };
    return 0;
}

static double t2(double ctx)
{
    ui_cancel(ui_timer_t2);
    ui_wreg_set_text("ui_page_3_widget_44", ui_page_3_widget_44, "● 待机");
    ui_wreg_set_text("ui_page_3_widget_51", ui_page_3_widget_51, "复位完成 · 等待任务下发");
    ui_devreg_set("vac_robot2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_45)) { dev_set_state(ui_page_3_widget_45, DEV_STATE_STOP); };
    return 0;
}

static double t3(double ctx)
{
    ui_cancel(ui_timer_t3);
    ui_wreg_set_text("ui_page_3_widget_44", ui_page_3_widget_44, "● 运行中");
    ui_wreg_set_text("ui_page_3_widget_51", ui_page_3_widget_51, "主刷 1200 rpm · 尘盒 68%");
    ui_devreg_set("vac_robot2", DEV_STATE_RUN); if(ui_obj_alive(ui_page_3_widget_45)) { dev_set_state(ui_page_3_widget_45, DEV_STATE_RUN); };
    return 0;
}

/* from custom/events.lua */
void on_widget_3_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("vac_robot", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_3)) { dev_set_state(ui_page_1_widget_3, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_3_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("vac_robot", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("vac_robot", _tgnxt); if(ui_obj_alive(ui_page_1_widget_3)) { dev_set_state(ui_page_1_widget_3, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_10_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_1_widget_2", ui_page_1_widget_2, "● 清扫中");
    ui_wreg_set_text("ui_page_1_widget_7", ui_page_1_widget_7, "正在清扫 · 主刷转速 1200 rpm");
    ui_devreg_set("vac_robot", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_3)) { dev_set_state(ui_page_1_widget_3, DEV_STATE_RUN); };
    snprintf(state_vac, sizeof(state_vac), "%s", "run");
}

/* from custom/events.lua */
void on_widget_11_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_1_widget_2", ui_page_1_widget_2, "● 回充中");
    ui_wreg_set_text("ui_page_1_widget_7", ui_page_1_widget_7, "正在返回充电座 · 剩余约 40 秒");
    ui_devreg_set("vac_robot", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_3)) { dev_set_state(ui_page_1_widget_3, DEV_STATE_STOP); };
    snprintf(state_vac, sizeof(state_vac), "%s", "stop");
}

/* from custom/events.lua */
void on_widget_12_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_14_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_21_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_42_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_62_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_71_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_31_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if (((double)lv_roller_get_selected(lv_event_get_target(e)) == 0)) {
    0 /* set_series: not a chart */;
    } else if (((double)lv_roller_get_selected(lv_event_get_target(e)) == 1)) {
    0 /* set_series: not a chart */;
    } else if (((double)lv_roller_get_selected(lv_event_get_target(e)) == 2)) {
    0 /* set_series: not a chart */;
    }
    ui_wreg_set_text("ui_page_2_widget_32", ui_page_2_widget_32, "当前模式已切换");
}

/* from custom/events.lua */
void on_widget_33_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_2_widget_35", ui_page_2_widget_35, "吸力档位 %s / 100", _lua_tostr((ui_obj_alive(ui_page_2_widget_33) ? ui_safe_get_value(ui_page_2_widget_33) : 0)));
    ui_wreg_set_value("ui_page_2_widget_34", ui_page_2_widget_34, (int32_t)((ui_obj_alive(ui_page_2_widget_33) ? ui_safe_get_value(ui_page_2_widget_33) : 0)));
}

/* from custom/events.lua */
void on_widget_38_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_23", ui_page_2_widget_23, "● 执行中");
    ui_wreg_set_text("ui_page_2_widget_36", ui_page_2_widget_36, "正在清扫 · 已完成 2 / 3 房间");
    snprintf(state_vac, sizeof(state_vac), "%s", "run");
}

/* from custom/events.lua */
void on_widget_39_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_23", ui_page_2_widget_23, "● 已暂停");
    ui_wreg_set_text("ui_page_2_widget_36", ui_page_2_widget_36, "任务已暂停 · 点击继续清扫");
    snprintf(state_vac, sizeof(state_vac), "%s", "pause");
}

/* from custom/events.lua */
void on_widget_40_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_52_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_44", ui_page_3_widget_44, "● 启动中");
    ui_devreg_set("vac_robot2", DEV_STATE_RUN); if(ui_obj_alive(ui_page_3_widget_45)) { dev_set_state(ui_page_3_widget_45, DEV_STATE_RUN); };
    snprintf(state_vac2, sizeof(state_vac2), "%s", "run");
    ui_every((uint32_t)(900), ui_timer_t3);
}

/* from custom/events.lua */
void on_widget_53_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_44", ui_page_3_widget_44, "● 停止中");
    ui_wreg_set_text("ui_page_3_widget_51", ui_page_3_widget_51, "正在停机 · 主刷降速中");
    ui_devreg_set("vac_robot2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_45)) { dev_set_state(ui_page_3_widget_45, DEV_STATE_STOP); };
    snprintf(state_vac2, sizeof(state_vac2), "%s", "stop");
    ui_every((uint32_t)(900), ui_timer_t1);
}

/* from custom/events.lua */
void on_widget_54_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_44", ui_page_3_widget_44, "● 复位中");
    ui_wreg_set_text("ui_page_3_widget_51", ui_page_3_widget_51, "设备复位 · 清除卡困标记");
    ui_devreg_set("vac_robot2", DEV_STATE_RESET); if(ui_obj_alive(ui_page_3_widget_45)) { dev_set_state(ui_page_3_widget_45, DEV_STATE_RESET); };
    ui_every((uint32_t)(900), ui_timer_t2);
}

/* from custom/events.lua */
void on_widget_55_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_3_widget_44", ui_page_3_widget_44, "● 急停");
    ui_wreg_set_text("ui_page_3_widget_51", ui_page_3_widget_51, "⚠ 已急停 · 长按复位解除");
    ui_devreg_set("vac_robot2", DEV_STATE_FAULT); if(ui_obj_alive(ui_page_3_widget_45)) { dev_set_state(ui_page_3_widget_45, DEV_STATE_FAULT); };
    snprintf(state_vac2, sizeof(state_vac2), "%s", "fault");
}

/* from custom/events.lua */
void on_widget_56_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_3_widget_58", ui_page_3_widget_58, "风机档位 %s %%", _lua_tostr((ui_obj_alive(ui_page_3_widget_56) ? ui_safe_get_value(ui_page_3_widget_56) : 0)));
    ui_wreg_set_value("ui_page_3_widget_57", ui_page_3_widget_57, (int32_t)((ui_obj_alive(ui_page_3_widget_56) ? ui_safe_get_value(ui_page_3_widget_56) : 0)));
}

/* from custom/events.lua */
void on_widget_65_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_64", ui_page_4_widget_64, "已切换视图 · 共 7 条记录");
}

/* from custom/events.lua */
void on_widget_66_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_64", ui_page_4_widget_64, "仅看异常记录已切换");
}

/* from custom/events.lua */
void on_widget_68_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_64", ui_page_4_widget_64, "✓ 清扫记录已生成 · 待同步至手机");
}

/* from custom/events.lua */
void on_widget_74_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_73", ui_page_5_widget_73, "家庭 Wi-Fi · 已切换");
}

/* from custom/events.lua */
void on_widget_76_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_75", ui_page_5_widget_75, "童锁 · 已切换");
}

/* from custom/events.lua */
void on_widget_77_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_5_widget_79", ui_page_5_widget_79, "提示音音量 %s %%", _lua_tostr((ui_obj_alive(ui_page_5_widget_77) ? ui_safe_get_value(ui_page_5_widget_77) : 0)));
    ui_wreg_set_value("ui_page_5_widget_78", ui_page_5_widget_78, (int32_t)((ui_obj_alive(ui_page_5_widget_77) ? ui_safe_get_value(ui_page_5_widget_77) : 0)));
}

/* from custom/events.lua */
void on_widget_80_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_81", ui_page_5_widget_81, "时段 · 已选择");
}

/* from custom/events.lua */
void on_widget_83_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_82", ui_page_5_widget_82, "长按下方红色按钮方可恢复出厂");
}

/* from custom/events.lua */
void on_widget_83_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_82", ui_page_5_widget_82, "✓ 已恢复出厂配置 · 请重新配网");
}

/* from custom/events.lua */
void on_widget_45_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("vac_robot2", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_45)) { dev_set_state(ui_page_3_widget_45, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_45_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("vac_robot2", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("vac_robot2", _tgnxt); if(ui_obj_alive(ui_page_3_widget_45)) { dev_set_state(ui_page_3_widget_45, _tgnxt); }; };
}

static void ui_timer_t1(lv_timer_t * t)
{
    (void)t;
    (void)t1(0);
}

static void ui_timer_t2(lv_timer_t * t)
{
    (void)t;
    (void)t2(0);
}

static void ui_timer_t3(lv_timer_t * t)
{
    (void)t;
    (void)t3(0);
}
