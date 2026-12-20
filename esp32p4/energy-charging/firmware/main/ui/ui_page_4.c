/* ui_page_4.c - generated UI runtime file.
 * Page: ui_page_4 (1024x600).
 * Regenerate from the designer; hand edits may be overwritten. */
#include "ui_page_4.h"
#include "ui_ai.h"
#include "ui_image_loader.h"
#include "ui_font_loader.h"
#include "devcomp.h"

// global screen handle for 'ui_page_4'
lv_obj_t * ui_page_4 = NULL;

static void ui_obj_ref_deleted(lv_event_t * e)
{
    lv_obj_t ** ref = (lv_obj_t **)lv_event_get_user_data(e);
    if(ref) *ref = NULL;
    ui_alive_drop((lv_obj_t *)lv_event_get_target(e));
}

// widget: label "ui_page_4_widget_80"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_80;

void create_ui_page_4_widget_80(lv_obj_t * parent)
{
    ui_page_4_widget_80 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_4_widget_80, 20, 14);
    lv_obj_set_size(ui_page_4_widget_80, 420, 34);
    lv_label_set_text(ui_page_4_widget_80, ui_texts_get("t_5aaa4cbe"));
    lv_obj_set_style_bg_opa(ui_page_4_widget_80, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_80, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_4_widget_80, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_80, &lv_font_default_24, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_80, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_80, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_80, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_80, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_80, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_status "ui_page_4_widget_81"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_81;

void create_ui_page_4_widget_81(lv_obj_t * parent)
{
    ui_page_4_widget_81 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_4_widget_81, 772, 14);
    lv_obj_set_size(ui_page_4_widget_81, 232, 38);
    lv_obj_set_style_bg_color(ui_page_4_widget_81, lv_color_hex(0x22C55E), 0);
    lv_obj_t * _lbl = lv_label_create(ui_page_4_widget_81);
    lv_label_set_text(_lbl, ui_texts_get("t_c16644ac"));
    lv_obj_center(_lbl);
    lv_obj_set_style_bg_color(ui_page_4_widget_81, lv_color_hex(0x152A24), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_81, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_81, lv_color_hex(0x34D399), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_4_widget_81, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_81, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_81, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_81, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_4_widget_81, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_4_widget_81, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_81, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_81, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_81, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_status "ui_page_4_widget_82"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_82;

void create_ui_page_4_widget_82(lv_obj_t * parent)
{
    ui_page_4_widget_82 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_4_widget_82, 20, 64);
    lv_obj_set_size(ui_page_4_widget_82, 236, 92);
    lv_obj_set_style_bg_color(ui_page_4_widget_82, lv_color_hex(0x22C55E), 0);
    lv_obj_t * _lbl = lv_label_create(ui_page_4_widget_82);
    lv_label_set_text(_lbl, ui_texts_get("t_de62d2cf"));
    lv_obj_center(_lbl);
    lv_obj_set_style_bg_color(ui_page_4_widget_82, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_82, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_82, lv_color_hex(0x22D3EE), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_82, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_82, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_82, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_4_widget_82, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_4_widget_82, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_82, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_82, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_82, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_card "ui_page_4_widget_83"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_83;
static lv_obj_t * ui_page_4_widget_83_value;

void create_ui_page_4_widget_83(lv_obj_t * parent)
{
    ui_page_4_widget_83 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_4_widget_83, 272, 64);
    lv_obj_set_size(ui_page_4_widget_83, 236, 92);
    lv_obj_set_style_bg_color(ui_page_4_widget_83, lv_color_hex(0x1E293B), 0);
    ui_page_4_widget_83_value = lv_label_create(ui_page_4_widget_83);
    lv_obj_align(ui_page_4_widget_83_value, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(ui_page_4_widget_83_value, ui_texts_get("t_83839441"));
    lv_obj_set_style_bg_color(ui_page_4_widget_83, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_83, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_83, lv_color_hex(0x6366F1), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_83, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_83, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_83, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_4_widget_83, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_4_widget_83, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_83, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_83, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_83, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_card "ui_page_4_widget_84"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_84;
static lv_obj_t * ui_page_4_widget_84_value;

void create_ui_page_4_widget_84(lv_obj_t * parent)
{
    ui_page_4_widget_84 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_4_widget_84, 524, 64);
    lv_obj_set_size(ui_page_4_widget_84, 236, 92);
    lv_obj_set_style_bg_color(ui_page_4_widget_84, lv_color_hex(0x1E293B), 0);
    ui_page_4_widget_84_value = lv_label_create(ui_page_4_widget_84);
    lv_obj_align(ui_page_4_widget_84_value, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(ui_page_4_widget_84_value, ui_texts_get("t_2895033c"));
    lv_obj_set_style_bg_color(ui_page_4_widget_84, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_84, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_84, lv_color_hex(0xFBBF24), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_84, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_84, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_84, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_4_widget_84, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_4_widget_84, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_84, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_84, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_84, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_card "ui_page_4_widget_85"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_85;
static lv_obj_t * ui_page_4_widget_85_value;

void create_ui_page_4_widget_85(lv_obj_t * parent)
{
    ui_page_4_widget_85 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_4_widget_85, 776, 64);
    lv_obj_set_size(ui_page_4_widget_85, 228, 92);
    lv_obj_set_style_bg_color(ui_page_4_widget_85, lv_color_hex(0x1E293B), 0);
    ui_page_4_widget_85_value = lv_label_create(ui_page_4_widget_85);
    lv_obj_align(ui_page_4_widget_85_value, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(ui_page_4_widget_85_value, ui_texts_get("t_2824f3c9"));
    lv_obj_set_style_bg_color(ui_page_4_widget_85, lv_color_hex(0x2A1A1E), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_85, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_85, lv_color_hex(0xF87171), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_85, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_85, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_85, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_4_widget_85, lv_color_hex(0x4A2630), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_4_widget_85, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_85, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_85, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_85, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: panel "ui_page_4_widget_86"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_86;

void create_ui_page_4_widget_86(lv_obj_t * parent)
{
    ui_page_4_widget_86 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_4_widget_86, 20, 170);
    lv_obj_set_size(ui_page_4_widget_86, 520, 228);
    lv_obj_set_style_bg_color(ui_page_4_widget_86, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_86, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_86, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_86, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_4_widget_86, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_4_widget_86, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_86, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_86, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_86, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_4_widget_87"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_87;

void create_ui_page_4_widget_87(lv_obj_t * parent)
{
    ui_page_4_widget_87 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_4_widget_87, 36, 180);
    lv_obj_set_size(ui_page_4_widget_87, 280, 24);
    lv_label_set_text(ui_page_4_widget_87, ui_texts_get("t_ff54af16"));
    lv_obj_set_style_bg_opa(ui_page_4_widget_87, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_87, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_4_widget_87, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_87, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_87, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_87, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_87, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_87, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_87, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: device "ui_page_4_widget_88"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_88;

/* 充电枪口 A1，按钮命令通过 ui.device_state("chg_a1","run") 驱动 */
void create_ui_page_4_widget_88(lv_obj_t * parent)
{
    ui_page_4_widget_88 = dev_create(parent, "wc_4444c847d9");
    lv_obj_set_pos(ui_page_4_widget_88, 40, 216);
    lv_obj_set_size(ui_page_4_widget_88, 96, 100);
    dev_set_font(ui_page_4_widget_88, ui_load_sys_font(8));
    { int _rst = ui_devreg_get("dev_chg_a1", -1);
      if(_rst >= 0) dev_set_state(ui_page_4_widget_88, _rst); else dev_set_state(ui_page_4_widget_88, DEV_STATE_RUN); }
    lv_obj_set_style_bg_opa(ui_page_4_widget_88, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_88, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_88, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_88, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_88, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_88, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: device "ui_page_4_widget_89"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_89;

/* 充电枪口 A2，按钮命令通过 ui.device_state("chg_a2","run") 驱动 */
void create_ui_page_4_widget_89(lv_obj_t * parent)
{
    ui_page_4_widget_89 = dev_create(parent, "wc_4444c847d9");
    lv_obj_set_pos(ui_page_4_widget_89, 150, 216);
    lv_obj_set_size(ui_page_4_widget_89, 96, 100);
    dev_set_font(ui_page_4_widget_89, ui_load_sys_font(8));
    { int _rst = ui_devreg_get("dev_chg_a2", -1);
      if(_rst >= 0) dev_set_state(ui_page_4_widget_89, _rst); }
    lv_obj_set_style_bg_opa(ui_page_4_widget_89, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_89, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_89, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_89, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_89, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_89, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: device "ui_page_4_widget_90"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_90;

/* 充电枪口 B1，按钮命令通过 ui.device_state("chg_b1","run") 驱动 */
void create_ui_page_4_widget_90(lv_obj_t * parent)
{
    ui_page_4_widget_90 = dev_create(parent, "wc_4444c847d9");
    lv_obj_set_pos(ui_page_4_widget_90, 260, 216);
    lv_obj_set_size(ui_page_4_widget_90, 96, 100);
    dev_set_font(ui_page_4_widget_90, ui_load_sys_font(8));
    { int _rst = ui_devreg_get("dev_chg_b1", -1);
      if(_rst >= 0) dev_set_state(ui_page_4_widget_90, _rst); else dev_set_state(ui_page_4_widget_90, DEV_STATE_RUN); }
    lv_obj_set_style_bg_opa(ui_page_4_widget_90, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_90, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_90, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_90, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_90, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_90, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: device "ui_page_4_widget_91"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_91;

/* 储能电池簇，调度策略通过 ui.device_state("bat_1","run") 驱动 */
void create_ui_page_4_widget_91(lv_obj_t * parent)
{
    ui_page_4_widget_91 = dev_create(parent, "wc_1dbe9de6fd");
    lv_obj_set_pos(ui_page_4_widget_91, 370, 216);
    lv_obj_set_size(ui_page_4_widget_91, 96, 100);
    dev_set_font(ui_page_4_widget_91, ui_load_sys_font(8));
    { int _rst = ui_devreg_get("dev_bat_1", -1);
      if(_rst >= 0) dev_set_state(ui_page_4_widget_91, _rst); else dev_set_state(ui_page_4_widget_91, DEV_STATE_RUN); }
    lv_obj_set_style_bg_opa(ui_page_4_widget_91, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_91, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_91, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_91, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_91, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_91, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_4_widget_92"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_92;

void create_ui_page_4_widget_92(lv_obj_t * parent)
{
    ui_page_4_widget_92 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_4_widget_92, 40, 334);
    lv_obj_set_size(ui_page_4_widget_92, 480, 44);
    lv_label_set_text(ui_page_4_widget_92, ui_texts_get("t_aa1414e0"));
    lv_obj_set_style_bg_color(ui_page_4_widget_92, lv_color_hex(0x0F172A), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_92, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_92, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_4_widget_92, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_92, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_92, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_92, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_4_widget_92, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_4_widget_92, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_92, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_92, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_92, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_chart "ui_page_4_widget_93"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_93;

void create_ui_page_4_widget_93(lv_obj_t * parent)
{
    ui_page_4_widget_93 = lv_chart_create(parent);
    lv_obj_set_pos(ui_page_4_widget_93, 556, 170);
    lv_obj_set_size(ui_page_4_widget_93, 448, 228);
    lv_chart_set_type(ui_page_4_widget_93, LV_CHART_TYPE_LINE);
    lv_chart_set_range(ui_page_4_widget_93, LV_CHART_AXIS_PRIMARY_Y, 0, 100);
    lv_chart_series_t * ser = lv_chart_add_series(ui_page_4_widget_93, lv_color_hex(0x8B98A9), LV_CHART_AXIS_PRIMARY_Y);
    lv_chart_set_next_value(ui_page_4_widget_93, ser, 30);
    lv_chart_set_next_value(ui_page_4_widget_93, ser, 45);
    lv_chart_set_next_value(ui_page_4_widget_93, ser, 38);
    lv_chart_set_next_value(ui_page_4_widget_93, ser, 62);
    lv_chart_set_next_value(ui_page_4_widget_93, ser, 55);
    lv_chart_set_next_value(ui_page_4_widget_93, ser, 70);
    lv_chart_set_next_value(ui_page_4_widget_93, ser, 48);
    lv_chart_set_next_value(ui_page_4_widget_93, ser, 66);
    lv_chart_set_next_value(ui_page_4_widget_93, ser, 58);
    lv_chart_set_next_value(ui_page_4_widget_93, ser, 74);
    lv_obj_t * _lbl = lv_label_create(ui_page_4_widget_93);
    lv_label_set_text(_lbl, ui_texts_get("t_d7a5bbb1"));
    lv_obj_center(_lbl);
    lv_obj_set_style_bg_color(ui_page_4_widget_93, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_93, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_93, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_93, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_93, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_93, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_4_widget_93, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_4_widget_93, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_93, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_93, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_93, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: panel "ui_page_4_widget_94"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_94;

void create_ui_page_4_widget_94(lv_obj_t * parent)
{
    ui_page_4_widget_94 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_4_widget_94, 20, 410);
    lv_obj_set_size(ui_page_4_widget_94, 520, 106);
    lv_obj_set_style_bg_color(ui_page_4_widget_94, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_94, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_94, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_94, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_4_widget_94, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_4_widget_94, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_94, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_94, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_94, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_4_widget_95"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_95;

void create_ui_page_4_widget_95(lv_obj_t * parent)
{
    ui_page_4_widget_95 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_4_widget_95, 36, 418);
    lv_obj_set_size(ui_page_4_widget_95, 200, 22);
    lv_label_set_text(ui_page_4_widget_95, ui_texts_get("t_acc0078d"));
    lv_obj_set_style_bg_opa(ui_page_4_widget_95, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_95, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_4_widget_95, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_95, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_95, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_95, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_95, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_95, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_95, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: switch "ui_page_4_widget_96"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_96;

void create_ui_page_4_widget_96(lv_obj_t * parent)
{
    ui_page_4_widget_96 = lv_switch_create(parent);
    lv_obj_set_pos(ui_page_4_widget_96, 40, 450);
    lv_obj_set_size(ui_page_4_widget_96, 52, 28);
    lv_obj_add_state(ui_page_4_widget_96, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_page_4_widget_96, lv_color_hex(0x9CA3AF), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_96, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_4_widget_96, lv_color_hex(0x9CA3AF), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_96, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_4_widget_96, lv_color_hex(0x6366F1), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(ui_page_4_widget_96, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_page_4_widget_96, lv_color_white(), LV_PART_KNOB);
    lv_obj_set_style_bg_opa(ui_page_4_widget_96, LV_OPA_COVER, LV_PART_KNOB);
    lv_obj_set_style_radius(ui_page_4_widget_96, LV_RADIUS_CIRCLE, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_96, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_page_4_widget_96, LV_RADIUS_CIRCLE, LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_4_widget_96, 1, LV_PART_KNOB);
    lv_obj_set_style_border_color(ui_page_4_widget_96, lv_color_hex(0x9CA3AF), LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_4_widget_96, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_96, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_96, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_96, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_4_widget_97"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_97;

void create_ui_page_4_widget_97(lv_obj_t * parent)
{
    ui_page_4_widget_97 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_4_widget_97, 102, 450);
    lv_obj_set_size(ui_page_4_widget_97, 150, 28);
    lv_label_set_text(ui_page_4_widget_97, ui_texts_get("t_82304a6d"));
    lv_obj_set_style_bg_opa(ui_page_4_widget_97, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_97, lv_color_hex(0x34D399), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_4_widget_97, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_97, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_97, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_97, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_97, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_97, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_97, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: switch "ui_page_4_widget_98"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_98;

void create_ui_page_4_widget_98(lv_obj_t * parent)
{
    ui_page_4_widget_98 = lv_switch_create(parent);
    lv_obj_set_pos(ui_page_4_widget_98, 296, 450);
    lv_obj_set_size(ui_page_4_widget_98, 52, 28);
    lv_obj_set_style_bg_color(ui_page_4_widget_98, lv_color_hex(0x9CA3AF), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_98, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_4_widget_98, lv_color_hex(0x9CA3AF), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_98, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_4_widget_98, lv_color_hex(0x6366F1), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(ui_page_4_widget_98, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_page_4_widget_98, lv_color_white(), LV_PART_KNOB);
    lv_obj_set_style_bg_opa(ui_page_4_widget_98, LV_OPA_COVER, LV_PART_KNOB);
    lv_obj_set_style_radius(ui_page_4_widget_98, LV_RADIUS_CIRCLE, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_98, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_page_4_widget_98, LV_RADIUS_CIRCLE, LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_4_widget_98, 1, LV_PART_KNOB);
    lv_obj_set_style_border_color(ui_page_4_widget_98, lv_color_hex(0x9CA3AF), LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_4_widget_98, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_98, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_98, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_98, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_4_widget_99"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_99;

void create_ui_page_4_widget_99(lv_obj_t * parent)
{
    ui_page_4_widget_99 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_4_widget_99, 358, 450);
    lv_obj_set_size(ui_page_4_widget_99, 160, 28);
    lv_label_set_text(ui_page_4_widget_99, ui_texts_get("t_554f1828"));
    lv_obj_set_style_bg_opa(ui_page_4_widget_99, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_99, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_4_widget_99, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_99, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_99, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_99, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_99, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_99, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_99, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: button "ui_page_4_widget_100"
// generated for esp32p4

static void ui_page_4_widget_100_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("ui_page_4_widget_100 pressed");
    ui_nav_load(ui_page_3_create());
}

lv_obj_t * ui_page_4_widget_100;

void create_ui_page_4_widget_100(lv_obj_t * parent)
{
    ui_page_4_widget_100 = lv_btn_create(parent);
    lv_obj_set_pos(ui_page_4_widget_100, 556, 410);
    lv_obj_set_size(ui_page_4_widget_100, 136, 48);
    lv_obj_add_event_cb(ui_page_4_widget_100, ui_page_4_widget_100_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * label = lv_label_create(ui_page_4_widget_100);
    lv_label_set_text(label, ui_texts_get("t_c77a233c"));
    lv_obj_center(label);
    lv_obj_set_style_bg_color(ui_page_4_widget_100, lv_color_hex(0x1E293B), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_100, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_100, lv_color_hex(0x22D3EE), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_100, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_100, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_100, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_100, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_100, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_100, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: button "ui_page_4_widget_101"
// generated for esp32p4

static void ui_page_4_widget_101_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("ui_page_4_widget_101 pressed");
    ui_nav_load(ui_page_1_create());
}

lv_obj_t * ui_page_4_widget_101;

void create_ui_page_4_widget_101(lv_obj_t * parent)
{
    ui_page_4_widget_101 = lv_btn_create(parent);
    lv_obj_set_pos(ui_page_4_widget_101, 712, 410);
    lv_obj_set_size(ui_page_4_widget_101, 136, 48);
    lv_obj_add_event_cb(ui_page_4_widget_101, ui_page_4_widget_101_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * label = lv_label_create(ui_page_4_widget_101);
    lv_label_set_text(label, ui_texts_get("t_45f1fade"));
    lv_obj_center(label);
    lv_obj_set_style_bg_color(ui_page_4_widget_101, lv_color_hex(0x1E293B), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_101, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_101, lv_color_hex(0x6366F1), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_101, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_101, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_101, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_101, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_101, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_101, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: button "ui_page_4_widget_102"
// generated for esp32p4

static void ui_page_4_widget_102_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("ui_page_4_widget_102 pressed");
    ui_nav_load(ui_page_2_create());
}

lv_obj_t * ui_page_4_widget_102;

void create_ui_page_4_widget_102(lv_obj_t * parent)
{
    ui_page_4_widget_102 = lv_btn_create(parent);
    lv_obj_set_pos(ui_page_4_widget_102, 868, 410);
    lv_obj_set_size(ui_page_4_widget_102, 136, 48);
    lv_obj_add_event_cb(ui_page_4_widget_102, ui_page_4_widget_102_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * label = lv_label_create(ui_page_4_widget_102);
    lv_label_set_text(label, ui_texts_get("t_d96b0677"));
    lv_obj_center(label);
    lv_obj_set_style_bg_color(ui_page_4_widget_102, lv_color_hex(0x1E293B), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_102, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_102, lv_color_hex(0xFBBF24), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_102, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_102, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_102, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_102, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_102, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_102, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_4_widget_103"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_103;

void create_ui_page_4_widget_103(lv_obj_t * parent)
{
    ui_page_4_widget_103 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_4_widget_103, 20, 530);
    lv_obj_set_size(ui_page_4_widget_103, 984, 46);
    lv_label_set_text(ui_page_4_widget_103, ui_texts_get("t_6c443309"));
    lv_obj_set_style_bg_color(ui_page_4_widget_103, lv_color_hex(0x0F172A), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_4_widget_103, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_103, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_4_widget_103, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_103, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_103, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_103, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_4_widget_103, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_4_widget_103, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_103, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_103, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_103, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_4_widget_104"
// generated for esp32p4

lv_obj_t * ui_page_4_widget_104;

void create_ui_page_4_widget_104(lv_obj_t * parent)
{
    ui_page_4_widget_104 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_4_widget_104, 954, 578);
    lv_obj_set_size(ui_page_4_widget_104, 66, 20);
    lv_label_set_text(ui_page_4_widget_104, ui_texts_get("t_9f5317c6"));
    lv_obj_set_style_bg_opa(ui_page_4_widget_104, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_4_widget_104, lv_color_hex(0x8A93B0), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui_page_4_widget_104, 110, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_4_widget_104, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_4_widget_104, &lv_font_default_12, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_4_widget_104, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_4_widget_104, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_4_widget_104, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_4_widget_104, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_4_widget_104, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

static void ui_page_4_swipe(lv_event_t * e)
{
    lv_dir_t _d = lv_indev_get_gesture_dir(lv_indev_active());
    if(_d & LV_DIR_LEFT) ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, 260, 0);
    else if(_d & LV_DIR_RIGHT) ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, 260, 0);
}

// create page 'ui_page_4' widgets

lv_obj_t * ui_page_4_create(void)
{
    /* Re-entry guard: every call allocates a fresh screen, so a
     * previously leaked instance of this page must die here. But three
     * roles are referenced by LVGL's private display state and must be
     * REUSED, never deleted: the pending scr_to_load, the active screen
     * (lv_obj_delete NULLs disp->act_scr -> refr crash), and prev_scr
     * (the screen a running animation just left). */
    if(ui_page_4 && ui_page_4 == ui_pending_screen()) return ui_page_4;
#if LVGL_VERSION_MAJOR >= 9
    if(ui_page_4 && ui_page_4 == lv_screen_active()) return ui_page_4;
    if(ui_page_4 && ui_page_4 == lv_display_get_screen_prev(lv_obj_get_display(ui_page_4))) return ui_page_4;
    if(ui_page_4) { lv_obj_delete(ui_page_4); ui_page_4 = NULL; }
#else
    if(ui_page_4 && ui_page_4 == lv_scr_act()) return ui_page_4;
    if(ui_page_4 && ui_page_4 == lv_disp_get_scr_prev(lv_obj_get_disp(ui_page_4))) return ui_page_4;
    if(ui_page_4) { lv_obj_del(ui_page_4); ui_page_4 = NULL; }
#endif
    lv_obj_t * screen = lv_obj_create(NULL);
    lv_obj_set_size(screen, 1024, 600);
    lv_obj_clear_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x0B0F14), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(screen, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(screen, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(screen, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(screen, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);

    create_ui_page_4_widget_80(screen);
    ui_alive_track(ui_page_4_widget_80);
    ui_wreg_apply(ui_page_4_widget_80, "ui_page_4_widget_80");
    lv_obj_add_event_cb(ui_page_4_widget_80, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_80);
    create_ui_page_4_widget_81(screen);
    ui_alive_track(ui_page_4_widget_81);
    ui_wreg_apply(ui_page_4_widget_81, "ui_page_4_widget_81");
    lv_obj_add_event_cb(ui_page_4_widget_81, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_81);
    create_ui_page_4_widget_82(screen);
    ui_alive_track(ui_page_4_widget_82);
    ui_wreg_apply(ui_page_4_widget_82, "ui_page_4_widget_82");
    lv_obj_add_event_cb(ui_page_4_widget_82, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_82);
    create_ui_page_4_widget_83(screen);
    ui_alive_track(ui_page_4_widget_83);
    ui_wreg_apply(ui_page_4_widget_83, "ui_page_4_widget_83");
    lv_obj_add_event_cb(ui_page_4_widget_83, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_83);
    create_ui_page_4_widget_84(screen);
    ui_alive_track(ui_page_4_widget_84);
    ui_wreg_apply(ui_page_4_widget_84, "ui_page_4_widget_84");
    lv_obj_add_event_cb(ui_page_4_widget_84, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_84);
    create_ui_page_4_widget_85(screen);
    ui_alive_track(ui_page_4_widget_85);
    ui_wreg_apply(ui_page_4_widget_85, "ui_page_4_widget_85");
    lv_obj_add_event_cb(ui_page_4_widget_85, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_85);
    create_ui_page_4_widget_86(screen);
    ui_alive_track(ui_page_4_widget_86);
    ui_wreg_apply(ui_page_4_widget_86, "ui_page_4_widget_86");
    lv_obj_add_event_cb(ui_page_4_widget_86, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_86);
    create_ui_page_4_widget_87(screen);
    ui_alive_track(ui_page_4_widget_87);
    ui_wreg_apply(ui_page_4_widget_87, "ui_page_4_widget_87");
    lv_obj_add_event_cb(ui_page_4_widget_87, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_87);
    create_ui_page_4_widget_88(screen);
    ui_alive_track(ui_page_4_widget_88);
    ui_wreg_apply(ui_page_4_widget_88, "ui_page_4_widget_88");
    lv_obj_add_event_cb(ui_page_4_widget_88, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_88);
    create_ui_page_4_widget_89(screen);
    ui_alive_track(ui_page_4_widget_89);
    ui_wreg_apply(ui_page_4_widget_89, "ui_page_4_widget_89");
    lv_obj_add_event_cb(ui_page_4_widget_89, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_89);
    create_ui_page_4_widget_90(screen);
    ui_alive_track(ui_page_4_widget_90);
    ui_wreg_apply(ui_page_4_widget_90, "ui_page_4_widget_90");
    lv_obj_add_event_cb(ui_page_4_widget_90, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_90);
    create_ui_page_4_widget_91(screen);
    ui_alive_track(ui_page_4_widget_91);
    ui_wreg_apply(ui_page_4_widget_91, "ui_page_4_widget_91");
    lv_obj_add_event_cb(ui_page_4_widget_91, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_91);
    create_ui_page_4_widget_92(screen);
    ui_alive_track(ui_page_4_widget_92);
    ui_wreg_apply(ui_page_4_widget_92, "ui_page_4_widget_92");
    lv_obj_add_event_cb(ui_page_4_widget_92, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_92);
    create_ui_page_4_widget_93(screen);
    ui_alive_track(ui_page_4_widget_93);
    ui_wreg_apply(ui_page_4_widget_93, "ui_page_4_widget_93");
    lv_obj_add_event_cb(ui_page_4_widget_93, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_93);
    create_ui_page_4_widget_94(screen);
    ui_alive_track(ui_page_4_widget_94);
    ui_wreg_apply(ui_page_4_widget_94, "ui_page_4_widget_94");
    lv_obj_add_event_cb(ui_page_4_widget_94, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_94);
    create_ui_page_4_widget_95(screen);
    ui_alive_track(ui_page_4_widget_95);
    ui_wreg_apply(ui_page_4_widget_95, "ui_page_4_widget_95");
    lv_obj_add_event_cb(ui_page_4_widget_95, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_95);
    create_ui_page_4_widget_96(screen);
    ui_alive_track(ui_page_4_widget_96);
    ui_wreg_apply(ui_page_4_widget_96, "ui_page_4_widget_96");
    lv_obj_add_event_cb(ui_page_4_widget_96, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_96);
    lv_obj_add_event_cb(ui_page_4_widget_96, ui_wreg_sync_cb, LV_EVENT_VALUE_CHANGED, "ui_page_4_widget_96");
    create_ui_page_4_widget_97(screen);
    ui_alive_track(ui_page_4_widget_97);
    ui_wreg_apply(ui_page_4_widget_97, "ui_page_4_widget_97");
    lv_obj_add_event_cb(ui_page_4_widget_97, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_97);
    create_ui_page_4_widget_98(screen);
    ui_alive_track(ui_page_4_widget_98);
    ui_wreg_apply(ui_page_4_widget_98, "ui_page_4_widget_98");
    lv_obj_add_event_cb(ui_page_4_widget_98, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_98);
    lv_obj_add_event_cb(ui_page_4_widget_98, ui_wreg_sync_cb, LV_EVENT_VALUE_CHANGED, "ui_page_4_widget_98");
    create_ui_page_4_widget_99(screen);
    ui_alive_track(ui_page_4_widget_99);
    ui_wreg_apply(ui_page_4_widget_99, "ui_page_4_widget_99");
    lv_obj_add_event_cb(ui_page_4_widget_99, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_99);
    create_ui_page_4_widget_100(screen);
    ui_alive_track(ui_page_4_widget_100);
    ui_wreg_apply(ui_page_4_widget_100, "ui_page_4_widget_100");
    lv_obj_add_event_cb(ui_page_4_widget_100, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_100);
    create_ui_page_4_widget_101(screen);
    ui_alive_track(ui_page_4_widget_101);
    ui_wreg_apply(ui_page_4_widget_101, "ui_page_4_widget_101");
    lv_obj_add_event_cb(ui_page_4_widget_101, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_101);
    create_ui_page_4_widget_102(screen);
    ui_alive_track(ui_page_4_widget_102);
    ui_wreg_apply(ui_page_4_widget_102, "ui_page_4_widget_102");
    lv_obj_add_event_cb(ui_page_4_widget_102, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_102);
    create_ui_page_4_widget_103(screen);
    ui_alive_track(ui_page_4_widget_103);
    ui_wreg_apply(ui_page_4_widget_103, "ui_page_4_widget_103");
    lv_obj_add_event_cb(ui_page_4_widget_103, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_103);
    create_ui_page_4_widget_104(screen);
    ui_alive_track(ui_page_4_widget_104);
    ui_wreg_apply(ui_page_4_widget_104, "ui_page_4_widget_104");
    lv_obj_add_event_cb(ui_page_4_widget_104, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4_widget_104);

    // event bindings
    lv_obj_add_flag(ui_page_4_widget_88, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_page_4_widget_88, on_widget_88_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(ui_page_4_widget_89, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_page_4_widget_89, on_widget_89_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(ui_page_4_widget_90, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_page_4_widget_90, on_widget_90_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(ui_page_4_widget_91, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_page_4_widget_91, on_widget_91_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(ui_page_4_widget_96, on_widget_96_value_changed, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_event_cb(ui_page_4_widget_98, on_widget_98_value_changed, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_event_cb(screen, ui_page_4_swipe, LV_EVENT_GESTURE, NULL);
    ui_alive_track(screen);
    lv_obj_add_event_cb(screen, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_4);
    /* Page destructor: release page-scoped resources when the page
     * unloads (a kept-alive prev_scr must stop its timers too) and
     * again on final delete — release is idempotent. */
    lv_obj_add_event_cb(screen, ui_page_teardown, LV_EVENT_SCREEN_UNLOAD_START, NULL);
    lv_obj_add_event_cb(screen, ui_page_teardown, LV_EVENT_DELETE, NULL);

    ui_page_4 = screen;

    return screen;
}

// load this page as the active screen
void ui_page_4_screen_init(void)
{
    ui_nav_load(ui_page_4_create());
}
