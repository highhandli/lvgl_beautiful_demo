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

/* from custom/events.lua */
void on_widget_13_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_13_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_14_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_14_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_15_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_15_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_16_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_16_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_17_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_17_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_18_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_18_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_27_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_29_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_30_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_3_create());
}

/* from custom/events.lua */
void on_widget_31_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_4_create());
}

/* from custom/events.lua */
void on_widget_32_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_5_create());
}

/* from custom/events.lua */
void on_widget_38_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_76_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_91_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_95_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_2_create());
}

/* from custom/events.lua */
void on_widget_109_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_nav_load(ui_page_1_create());
}

/* from custom/events.lua */
void on_widget_113_clicked(lv_event_t * e)
{
    LV_UNUSED(e);

}

/* from custom/events.lua */
void on_widget_64_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_53_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_42_long_pressed(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_42_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_53_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_64_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    NULL;
}

/* from custom/events.lua */
void on_widget_99_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("确认 · 已执行");
}

/* from custom/events.lua */
void on_widget_101_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("确认 · 已执行");
}

/* from custom/events.lua */
void on_widget_103_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("长按清除 · 已执行");
}

/* from custom/events.lua */
void on_widget_71_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("⚠ 全线急停 · 已停止");
}

/* from custom/events.lua */
void on_widget_60_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("○ 复位 · 已复位");
}

/* from custom/events.lua */
void on_widget_58_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("✓ 启动 · 已启动");
}

/* from custom/events.lua */
void on_widget_59_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("■ 停止 · 已停止");
}

/* from custom/events.lua */
void on_widget_49_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("○ 复位 · 已复位");
}

/* from custom/events.lua */
void on_widget_47_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("✓ 启动 · 已启动");
}

/* from custom/events.lua */
void on_widget_48_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("■ 停止 · 已停止");
}

/* from custom/events.lua */
void on_widget_81_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("⇩ 导出报表 · 已执行");
}

/* from custom/events.lua */
void on_widget_68_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("■ 关阀 · 已停止");
}

/* from custom/events.lua */
void on_widget_67_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("✓ 开阀 · 已启动");
}

/* from custom/events.lua */
void on_widget_69_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("○ 复位 · 已复位");
}

/* from custom/events.lua */
void on_widget_121_clicked(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_toast("✓ 保存并下发 · 已执行");
}

