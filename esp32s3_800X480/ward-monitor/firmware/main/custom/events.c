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

static char state_sel_patient[96] = "";
static double state_alm_level = 0.0;

static char _lua_ts[64];
static const char * _lua_tostr(double v) {
    snprintf(_lua_ts, sizeof(_lua_ts), "%g", v);
    return _lua_ts;
}

/* from custom/events.lua */
void on_widget_8_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    double v = (ui_obj_alive(ui_page_1_widget_8) ? ui_safe_has_state(ui_page_1_widget_8, LV_STATE_CHECKED) : false);
    if ((v == 1)) {
    ui_wreg_set_text("ui_page_1_widget_7", ui_page_1_widget_7, "病区模式 · 夜间静音");
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "夜间模式：告警音降至 2 级，灯光调暗");
    } else {
    ui_wreg_set_text("ui_page_1_widget_7", ui_page_1_widget_7, "病区模式 · 日间常规");
    ui_wreg_set_text("ui_page_1_widget_14", ui_page_1_widget_14, "日间模式：告警音全级，交接班提醒开启");
    }
}

/* from custom/events.lua */
void on_widget_11_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    snprintf(state_sel_patient, sizeof(state_sel_patient), "%s", "BED-12");
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_12_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    snprintf(state_sel_patient, sizeof(state_sel_patient), "%s", "BED-07");
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_13_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_FADE_ON, (uint32_t)(220), 0);
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_17_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_18_clicked(lv_event_t * e)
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
void on_widget_28_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_27", ui_page_2_widget_27, "BED-12 患者甲 · HR 118 · SpO 91%");
    ui_wreg_set_checked("ui_page_2_widget_23", ui_page_2_widget_23, (true) != 0);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_22_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_2_widget_27", ui_page_2_widget_27, "筛选：%s", (ui_obj_alive(ui_page_2_widget_22) ? ui_widget_get_text(ui_page_2_widget_22) : ""));
}

/* from custom/events.lua */
void on_widget_29_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_27", ui_page_2_widget_27, "已确认 BED-12 关注标记");
    ui_wreg_set_text("ui_page_2_widget_20", ui_page_2_widget_20, "重点关注 1 床 · 已确认");
}

/* from custom/events.lua */
void on_widget_30_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_37_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_44_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_infusion", DEV_STATE_RUN); if(ui_obj_alive(ui_page_3_widget_42)) { dev_set_state(ui_page_3_widget_42, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_3_widget_43", ui_page_3_widget_43, "● 输注泵运行中 · 42 mL/h");
    ui_wreg_set_text("ui_page_3_widget_38", ui_page_3_widget_38, "进行中 · 输液泵已启动");
}

/* from custom/events.lua */
void on_widget_45_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_infusion", DEV_STATE_PAUSE); if(ui_obj_alive(ui_page_3_widget_42)) { dev_set_state(ui_page_3_widget_42, DEV_STATE_PAUSE); };
    ui_wreg_set_text("ui_page_3_widget_43", ui_page_3_widget_43, "○ 输注泵已暂停 · 待核对");
    ui_wreg_set_text("ui_page_3_widget_38", ui_page_3_widget_38, "暂停 · 待双人核对");
}

/* from custom/events.lua */
void on_widget_46_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_infusion", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_42)) { dev_set_state(ui_page_3_widget_42, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_3_widget_43", ui_page_3_widget_43, "■ 输注泵已停止 · 待复位");
    ui_wreg_set_text("ui_page_3_widget_38", ui_page_3_widget_38, "已停止 · 请复位后重开");
}

/* from custom/events.lua */
void on_widget_47_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_infusion", DEV_STATE_RESET); if(ui_obj_alive(ui_page_3_widget_42)) { dev_set_state(ui_page_3_widget_42, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_3_widget_43", ui_page_3_widget_43, "◇ 输注泵已复位 · 待命");
    ui_wreg_set_text("ui_page_3_widget_38", ui_page_3_widget_38, "待执行 · 复位完成");
}

/* from custom/events.lua */
void on_widget_41_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_3_widget_40", ui_page_3_widget_40, "输注速率 %s mL/h", _lua_tostr((double)lv_slider_get_value(lv_event_get_target(e))));
    if(ui_obj_alive(ui_page_3_widget_42)) { dev_set_level(ui_page_3_widget_42, (int32_t)((double)lv_slider_get_value(lv_event_get_target(e)))); };
}

/* from custom/events.lua */
void on_widget_49_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_52_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_57_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_monitor", DEV_STATE_RUN); if(ui_obj_alive(ui_page_4_widget_53)) { dev_set_state(ui_page_4_widget_53, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_4_widget_63", ui_page_4_widget_63, "监护仪 BED-12 · 运行中 · 25 fps");
}

/* from custom/events.lua */
void on_widget_58_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_monitor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_53)) { dev_set_state(ui_page_4_widget_53, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_4_widget_63", ui_page_4_widget_63, "监护仪 BED-12 · 已停止采集");
}

/* from custom/events.lua */
void on_widget_59_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_monitor", DEV_STATE_RESET); if(ui_obj_alive(ui_page_4_widget_53)) { dev_set_state(ui_page_4_widget_53, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_4_widget_63", ui_page_4_widget_63, "监护仪 BED-12 · 已复位待命");
}

/* from custom/events.lua */
void on_widget_60_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_oxygen", DEV_STATE_RUN); if(ui_obj_alive(ui_page_4_widget_54)) { dev_set_state(ui_page_4_widget_54, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_4_widget_63", ui_page_4_widget_63, "氧压监测 BED-07 · 运行中 · 3.2 bar");
}

/* from custom/events.lua */
void on_widget_61_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_oxygen", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_54)) { dev_set_state(ui_page_4_widget_54, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_4_widget_63", ui_page_4_widget_63, "氧压监测 BED-07 · 已停止供氧");
}

/* from custom/events.lua */
void on_widget_62_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_oxygen", DEV_STATE_RESET); if(ui_obj_alive(ui_page_4_widget_54)) { dev_set_state(ui_page_4_widget_54, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_4_widget_63", ui_page_4_widget_63, "氧压监测 BED-07 · 已复位");
}

/* from custom/events.lua */
void on_widget_66_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_5_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_67_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_69_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_71_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    state_alm_level = atof((ui_obj_alive(ui_page_5_widget_71) ? ui_widget_get_text(ui_page_5_widget_71) : ""));
    ui_wreg_set_text_fmt("ui_page_5_widget_72", ui_page_5_widget_72, "筛选级别：%s", (ui_obj_alive(ui_page_5_widget_71) ? ui_widget_get_text(ui_page_5_widget_71) : ""));
}

/* from custom/events.lua */
void on_widget_76_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_72", ui_page_5_widget_72, "危急已处理 · SpO 回升 94%");
    ui_wreg_set_text("ui_page_5_widget_70", ui_page_5_widget_70, "未处理 1 条 · 今日新增 6");
}

/* from custom/events.lua */
void on_widget_77_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_72", ui_page_5_widget_72, "警告已确认 · 阻塞已解除");
    ui_wreg_set_text("ui_page_5_widget_70", ui_page_5_widget_70, "未处理 0 条 · 今日新增 6");
}

/* from custom/events.lua */
void on_widget_78_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_80_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, (uint32_t)(260), 0);
}

/* from custom/events.lua */
void on_widget_32_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_33_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_34_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_5_create());
}

/* from custom/events.lua */
void on_widget_35_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_3_create());
}

/* from custom/events.lua */
void on_widget_50_clicked(lv_event_t * e)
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
void on_widget_42_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_infusion", DEV_STATE_STOP); if(ui_obj_alive(ui_page_3_widget_42)) { dev_set_state(ui_page_3_widget_42, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_54_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_oxygen", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_54)) { dev_set_state(ui_page_4_widget_54, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_53_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_monitor", DEV_STATE_STOP); if(ui_obj_alive(ui_page_4_widget_53)) { dev_set_state(ui_page_4_widget_53, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_42_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_infusion", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_infusion", _tgnxt); if(ui_obj_alive(ui_page_3_widget_42)) { dev_set_state(ui_page_3_widget_42, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_53_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_monitor", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_monitor", _tgnxt); if(ui_obj_alive(ui_page_4_widget_53)) { dev_set_state(ui_page_4_widget_53, _tgnxt); }; };
}

