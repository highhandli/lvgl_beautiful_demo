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

/* from custom/events.lua */
void on_widget_8_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_winch", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_8)) { dev_set_state(ui_page_1_widget_8, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_8_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_winch", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_winch", _tgnxt); if(ui_obj_alive(ui_page_1_widget_8)) { dev_set_state(ui_page_1_widget_8, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_9_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_STOP); };
}

/* from custom/events.lua */
void on_widget_9_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    { int _tgst = ui_devreg_get("dev_fan", DEV_STATE_STOP); int _tgnxt = (_tgst == DEV_STATE_RUN) ? DEV_STATE_STOP : DEV_STATE_RUN; ui_devreg_set("dev_fan", _tgnxt); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, _tgnxt); }; };
}

/* from custom/events.lua */
void on_widget_11_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_12_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_3_create());
}

/* from custom/events.lua */
void on_widget_13_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_14_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_5_create());
}

/* from custom/events.lua */
void on_widget_38_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_2_widget_39", ui_page_2_widget_39, "补光灯 — %s%%", _lua_tostr((ui_obj_alive(ui_page_2_widget_38) ? ui_safe_get_value(ui_page_2_widget_38) : 0)));
    ui_wreg_set_value("ui_page_2_widget_37", ui_page_2_widget_37, (int32_t)((ui_obj_alive(ui_page_2_widget_38) ? ui_safe_get_value(ui_page_2_widget_38) : 0)));
}

/* from custom/events.lua */
void on_widget_41_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_2_widget_40", ui_page_2_widget_40, "湿帘 — %s%%", _lua_tostr((ui_obj_alive(ui_page_2_widget_41) ? ui_safe_get_value(ui_page_2_widget_41) : 0)));
    ui_wreg_set_value("ui_page_2_widget_42", ui_page_2_widget_42, (int32_t)((ui_obj_alive(ui_page_2_widget_41) ? ui_safe_get_value(ui_page_2_widget_41) : 0)));
}

/* from custom/events.lua */
void on_widget_75_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    if (((ui_obj_alive(ui_page_5_widget_75) ? ui_safe_has_state(ui_page_5_widget_75, LV_STATE_CHECKED) : false) > 50)) {
    ui_wreg_set_text("ui_page_5_widget_74", ui_page_5_widget_74, "自动联动 — 已开启");
    } else {
    ui_wreg_set_text("ui_page_5_widget_74", ui_page_5_widget_74, "自动联动 — 已关闭");
    }
}

/* from custom/events.lua */
void on_widget_73_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_5_widget_71", ui_page_5_widget_71, "目标温度 %s ℃", _lua_tostr((ui_obj_alive(ui_page_5_widget_73) ? ui_safe_get_value(ui_page_5_widget_73) : 0)));
}

/* from custom/events.lua */
void on_widget_50_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("导出昼夜曲线数据");
    ui_wreg_set_text("ui_page_3_widget_49", ui_page_3_widget_49, "数据已导出 ✓");
}

/* from custom/events.lua */
void on_widget_64_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_55", ui_page_4_widget_55, "未处理 1 项");
    ui_wreg_set_text("ui_page_4_widget_59", ui_page_4_widget_59, "✓ 高温告警 已确认处理");
    ui_wreg_set_checked("ui_page_4_widget_58", ui_page_4_widget_58, (false) != 0);
}

/* from custom/events.lua */
void on_widget_65_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_66", ui_page_4_widget_66, "警报静音 15 分钟");
}

/* from custom/events.lua */
void on_widget_67_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_4_widget_55", ui_page_4_widget_55, "未处理 0 项");
    ui_wreg_set_checked("ui_page_4_widget_58", ui_page_4_widget_58, (false) != 0);
    ui_wreg_set_checked("ui_page_4_widget_60", ui_page_4_widget_60, (false) != 0);
}

/* from custom/events.lua */
void on_widget_81_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("参数已保存");
    ui_wreg_set_text("ui_page_5_widget_80", ui_page_5_widget_80, "参数已保存 ✓");
}

/* from custom/events.lua */
void on_widget_77_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text_fmt("ui_page_5_widget_76", ui_page_5_widget_76, "通风档位 %s", (ui_obj_alive(ui_page_5_widget_77) ? ui_widget_get_text(ui_page_5_widget_77) : ""));
}

/* from custom/events.lua */
void on_widget_79_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_5_widget_78", ui_page_5_widget_78, "界面亮度调节");
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_44_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_54_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_70_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_21_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_winch", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_8)) { dev_set_state(ui_page_1_widget_8, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_20", ui_page_2_widget_20, "● 卷帘展开中");
}

/* from custom/events.lua */
void on_widget_22_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_winch", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_8)) { dev_set_state(ui_page_1_widget_8, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_20", ui_page_2_widget_20, "● 卷帘收拢中");
}

/* from custom/events.lua */
void on_widget_27_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_fan", DEV_STATE_RUN); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_RUN); };
    ui_wreg_set_text("ui_page_2_widget_26", ui_page_2_widget_26, "● 运行中 · 620 m³/h");
}

/* from custom/events.lua */
void on_widget_28_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_fan", DEV_STATE_STOP); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_STOP); };
    ui_wreg_set_text("ui_page_2_widget_26", ui_page_2_widget_26, "● 已停止");
}

/* from custom/events.lua */
void on_widget_29_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_devreg_set("dev_fan", DEV_STATE_RESET); if(ui_obj_alive(ui_page_1_widget_9)) { dev_set_state(ui_page_1_widget_9, DEV_STATE_RESET); };
    ui_wreg_set_text("ui_page_2_widget_26", ui_page_2_widget_26, "● 已复位待命");
}

/* from custom/events.lua */
void on_widget_34_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_33", ui_page_2_widget_33, "● 开启 · 压力 0.2 bar");
}

/* from custom/events.lua */
void on_widget_35_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_wreg_set_text("ui_page_2_widget_33", ui_page_2_widget_33, "● 关闭 · 压力 0.2 bar");
}

