/* ui_page_1.c - generated UI runtime file.
 * Page: ui_page_1 (1024x600).
 * Regenerate from the designer; hand edits may be overwritten. */
#include "ui_page_1.h"
#include "ui_ai.h"
#include "ui_image_loader.h"
#include "ui_font_loader.h"

// global screen handle for 'ui_page_1'
lv_obj_t * ui_page_1 = NULL;

static void ui_obj_ref_deleted(lv_event_t * e)
{
    lv_obj_t ** ref = (lv_obj_t **)lv_event_get_user_data(e);
    if(ref) *ref = NULL;
    ui_alive_drop((lv_obj_t *)lv_event_get_target(e));
}

// widget: label "ui_page_1_widget_1"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_1;

void create_ui_page_1_widget_1(lv_obj_t * parent)
{
    ui_page_1_widget_1 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_1_widget_1, 20, 14);
    lv_obj_set_size(ui_page_1_widget_1, 400, 34);
    lv_label_set_text(ui_page_1_widget_1, ui_texts_get("t_eab6ef46"));
    lv_obj_set_style_bg_opa(ui_page_1_widget_1, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_1, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_1_widget_1, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_1, &lv_font_default_24, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_1, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_1, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_1, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_1, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_1, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_status "ui_page_1_widget_2"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_2;

void create_ui_page_1_widget_2(lv_obj_t * parent)
{
    ui_page_1_widget_2 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_1_widget_2, 700, 14);
    lv_obj_set_size(ui_page_1_widget_2, 304, 38);
    lv_obj_set_style_bg_color(ui_page_1_widget_2, lv_color_hex(0x22C55E), 0);
    lv_obj_t * _lbl = lv_label_create(ui_page_1_widget_2);
    lv_label_set_text(_lbl, ui_texts_get("t_2d465cdc"));
    lv_obj_center(_lbl);
    lv_obj_set_style_bg_color(ui_page_1_widget_2, lv_color_hex(0x152A24), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_2, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_2, lv_color_hex(0x34D399), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_1_widget_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_2, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_2, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_2, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_1_widget_2, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_1_widget_2, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_2, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_2, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_2, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: panel "ui_page_1_widget_3"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_3;

void create_ui_page_1_widget_3(lv_obj_t * parent)
{
    ui_page_1_widget_3 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_1_widget_3, 20, 66);
    lv_obj_set_size(ui_page_1_widget_3, 480, 220);
    lv_obj_set_style_bg_color(ui_page_1_widget_3, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_3, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_3, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_3, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_1_widget_3, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_1_widget_3, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_3, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_3, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_3, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_1_widget_4"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_4;

void create_ui_page_1_widget_4(lv_obj_t * parent)
{
    ui_page_1_widget_4 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_1_widget_4, 36, 76);
    lv_obj_set_size(ui_page_1_widget_4, 240, 24);
    lv_label_set_text(ui_page_1_widget_4, ui_texts_get("t_f4b19b72"));
    lv_obj_set_style_bg_opa(ui_page_1_widget_4, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_4, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_1_widget_4, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_4, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_4, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_4, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_4, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_4, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_4, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_1_widget_5"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_5;

void create_ui_page_1_widget_5(lv_obj_t * parent)
{
    ui_page_1_widget_5 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_1_widget_5, 36, 112);
    lv_obj_set_size(ui_page_1_widget_5, 180, 30);
    lv_label_set_text(ui_page_1_widget_5, ui_texts_get("t_b994b6ad"));
    lv_obj_set_style_bg_opa(ui_page_1_widget_5, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_5, lv_color_hex(0x22D3EE), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_1_widget_5, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_5, &lv_font_default_24, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_5, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_5, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_5, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_5, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_5, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: slider "ui_page_1_widget_6"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_6;

void create_ui_page_1_widget_6(lv_obj_t * parent)
{
    ui_page_1_widget_6 = lv_slider_create(parent);
    lv_obj_set_pos(ui_page_1_widget_6, 36, 154);
    lv_obj_set_size(ui_page_1_widget_6, 440, 22);
    lv_slider_set_range(ui_page_1_widget_6, 0, 100);
    lv_slider_set_value(ui_page_1_widget_6, 70, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(ui_page_1_widget_6, lv_color_hex(0x6366F1), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_6, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_6, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_6, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_6, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_6, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_6, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_1_widget_6, lv_color_hex(0x5F78EE), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(ui_page_1_widget_6, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_page_1_widget_6, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);
    lv_obj_set_style_pad_top(ui_page_1_widget_6, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(ui_page_1_widget_6, 8, LV_PART_MAIN);
    lv_obj_set_style_bg_color(ui_page_1_widget_6, lv_color_white(), LV_PART_KNOB);
    lv_obj_set_style_bg_opa(ui_page_1_widget_6, LV_OPA_COVER, LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_1_widget_6, 2, LV_PART_KNOB);
    lv_obj_set_style_border_color(ui_page_1_widget_6, lv_color_hex(0x5F78EE), LV_PART_KNOB);
    lv_obj_set_style_pad_all(ui_page_1_widget_6, 5, LV_PART_KNOB);
}

// widget: bar "ui_page_1_widget_7"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_7;

void create_ui_page_1_widget_7(lv_obj_t * parent)
{
    ui_page_1_widget_7 = lv_bar_create(parent);
    lv_obj_set_pos(ui_page_1_widget_7, 36, 192);
    lv_obj_set_size(ui_page_1_widget_7, 440, 16);
    lv_bar_set_range(ui_page_1_widget_7, 0, 100);
    lv_bar_set_value(ui_page_1_widget_7, 70, LV_ANIM_OFF);
    lv_obj_set_style_bg_opa(ui_page_1_widget_7, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_7, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_7, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_7, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_7, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_7, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_1_widget_7, lv_color_hex(0x5F78EE), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(ui_page_1_widget_7, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_page_1_widget_7, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);
    lv_obj_set_style_pad_top(ui_page_1_widget_7, 5, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(ui_page_1_widget_7, 5, LV_PART_MAIN);
}

// widget: label "ui_page_1_widget_8"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_8;

void create_ui_page_1_widget_8(lv_obj_t * parent)
{
    ui_page_1_widget_8 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_1_widget_8, 36, 218);
    lv_obj_set_size(ui_page_1_widget_8, 440, 22);
    lv_label_set_text(ui_page_1_widget_8, ui_texts_get("t_1a4abf29"));
    lv_obj_set_style_bg_opa(ui_page_1_widget_8, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_8, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_1_widget_8, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_8, &lv_font_default_12, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_8, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_8, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_8, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_8, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_8, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: dropdown "ui_page_1_widget_9"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_9;

void create_ui_page_1_widget_9(lv_obj_t * parent)
{
    ui_page_1_widget_9 = lv_dropdown_create(parent);
    lv_obj_set_pos(ui_page_1_widget_9, 36, 242);
    lv_obj_set_size(ui_page_1_widget_9, 200, 36);
    { static char _ob[768]; ui_texts_join(_ob, sizeof(_ob), "t_ad1d25ae", "t_edf50e3b", "t_6054342e", NULL); lv_dropdown_set_options(ui_page_1_widget_9, _ob); }
    lv_obj_set_style_bg_color(ui_page_1_widget_9, lv_color_hex(0x1E293B), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_9, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_9, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_9, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_9, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_9, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_9, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_9, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_9, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_1_widget_10"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_10;

void create_ui_page_1_widget_10(lv_obj_t * parent)
{
    ui_page_1_widget_10 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_1_widget_10, 252, 246);
    lv_obj_set_size(ui_page_1_widget_10, 232, 28);
    lv_label_set_text(ui_page_1_widget_10, ui_texts_get("t_a77b0ff6"));
    lv_obj_set_style_bg_opa(ui_page_1_widget_10, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_10, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_1_widget_10, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_10, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_10, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_10, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_10, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_10, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_10, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: panel "ui_page_1_widget_11"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_11;

void create_ui_page_1_widget_11(lv_obj_t * parent)
{
    ui_page_1_widget_11 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_1_widget_11, 516, 66);
    lv_obj_set_size(ui_page_1_widget_11, 488, 220);
    lv_obj_set_style_bg_color(ui_page_1_widget_11, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_11, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_11, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_11, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_1_widget_11, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_1_widget_11, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_11, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_11, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_11, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_1_widget_12"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_12;

void create_ui_page_1_widget_12(lv_obj_t * parent)
{
    ui_page_1_widget_12 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_1_widget_12, 532, 76);
    lv_obj_set_size(ui_page_1_widget_12, 240, 24);
    lv_label_set_text(ui_page_1_widget_12, ui_texts_get("t_b120811d"));
    lv_obj_set_style_bg_opa(ui_page_1_widget_12, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_12, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_1_widget_12, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_12, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_12, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_12, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_12, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_12, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_12, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: switch "ui_page_1_widget_13"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_13;

void create_ui_page_1_widget_13(lv_obj_t * parent)
{
    ui_page_1_widget_13 = lv_switch_create(parent);
    lv_obj_set_pos(ui_page_1_widget_13, 532, 114);
    lv_obj_set_size(ui_page_1_widget_13, 52, 28);
    lv_obj_add_state(ui_page_1_widget_13, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_page_1_widget_13, lv_color_hex(0x9CA3AF), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_13, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_1_widget_13, lv_color_hex(0x9CA3AF), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_13, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_1_widget_13, lv_color_hex(0x6366F1), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(ui_page_1_widget_13, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_page_1_widget_13, lv_color_white(), LV_PART_KNOB);
    lv_obj_set_style_bg_opa(ui_page_1_widget_13, LV_OPA_COVER, LV_PART_KNOB);
    lv_obj_set_style_radius(ui_page_1_widget_13, LV_RADIUS_CIRCLE, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_13, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_page_1_widget_13, LV_RADIUS_CIRCLE, LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_1_widget_13, 1, LV_PART_KNOB);
    lv_obj_set_style_border_color(ui_page_1_widget_13, lv_color_hex(0x9CA3AF), LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_1_widget_13, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_13, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_13, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_13, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_1_widget_14"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_14;

void create_ui_page_1_widget_14(lv_obj_t * parent)
{
    ui_page_1_widget_14 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_1_widget_14, 596, 114);
    lv_obj_set_size(ui_page_1_widget_14, 180, 28);
    lv_label_set_text(ui_page_1_widget_14, ui_texts_get("t_82304a6d"));
    lv_obj_set_style_bg_opa(ui_page_1_widget_14, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_14, lv_color_hex(0x34D399), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_1_widget_14, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_14, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_14, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_14, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_14, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_14, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_14, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: switch "ui_page_1_widget_15"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_15;

void create_ui_page_1_widget_15(lv_obj_t * parent)
{
    ui_page_1_widget_15 = lv_switch_create(parent);
    lv_obj_set_pos(ui_page_1_widget_15, 532, 158);
    lv_obj_set_size(ui_page_1_widget_15, 52, 28);
    lv_obj_set_style_bg_color(ui_page_1_widget_15, lv_color_hex(0x9CA3AF), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_15, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_1_widget_15, lv_color_hex(0x9CA3AF), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_15, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_1_widget_15, lv_color_hex(0x6366F1), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(ui_page_1_widget_15, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_page_1_widget_15, lv_color_white(), LV_PART_KNOB);
    lv_obj_set_style_bg_opa(ui_page_1_widget_15, LV_OPA_COVER, LV_PART_KNOB);
    lv_obj_set_style_radius(ui_page_1_widget_15, LV_RADIUS_CIRCLE, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_15, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_page_1_widget_15, LV_RADIUS_CIRCLE, LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_1_widget_15, 1, LV_PART_KNOB);
    lv_obj_set_style_border_color(ui_page_1_widget_15, lv_color_hex(0x9CA3AF), LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_1_widget_15, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_15, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_15, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_15, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_1_widget_16"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_16;

void create_ui_page_1_widget_16(lv_obj_t * parent)
{
    ui_page_1_widget_16 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_1_widget_16, 596, 158);
    lv_obj_set_size(ui_page_1_widget_16, 200, 28);
    lv_label_set_text(ui_page_1_widget_16, ui_texts_get("t_554f1828"));
    lv_obj_set_style_bg_opa(ui_page_1_widget_16, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_16, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_1_widget_16, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_16, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_16, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_16, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_16, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_16, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_16, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: switch "ui_page_1_widget_17"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_17;

void create_ui_page_1_widget_17(lv_obj_t * parent)
{
    ui_page_1_widget_17 = lv_switch_create(parent);
    lv_obj_set_pos(ui_page_1_widget_17, 532, 202);
    lv_obj_set_size(ui_page_1_widget_17, 52, 28);
    lv_obj_add_state(ui_page_1_widget_17, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_page_1_widget_17, lv_color_hex(0x9CA3AF), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_17, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_1_widget_17, lv_color_hex(0x9CA3AF), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_17, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_1_widget_17, lv_color_hex(0x6366F1), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(ui_page_1_widget_17, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_page_1_widget_17, lv_color_white(), LV_PART_KNOB);
    lv_obj_set_style_bg_opa(ui_page_1_widget_17, LV_OPA_COVER, LV_PART_KNOB);
    lv_obj_set_style_radius(ui_page_1_widget_17, LV_RADIUS_CIRCLE, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_17, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_page_1_widget_17, LV_RADIUS_CIRCLE, LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_1_widget_17, 1, LV_PART_KNOB);
    lv_obj_set_style_border_color(ui_page_1_widget_17, lv_color_hex(0x9CA3AF), LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_1_widget_17, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_17, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_17, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_17, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_1_widget_18"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_18;

void create_ui_page_1_widget_18(lv_obj_t * parent)
{
    ui_page_1_widget_18 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_1_widget_18, 596, 202);
    lv_obj_set_size(ui_page_1_widget_18, 200, 28);
    lv_label_set_text(ui_page_1_widget_18, ui_texts_get("t_6711bae7"));
    lv_obj_set_style_bg_opa(ui_page_1_widget_18, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_18, lv_color_hex(0x22D3EE), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_1_widget_18, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_18, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_18, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_18, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_18, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_18, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_18, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: bar "ui_page_1_widget_19"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_19;

void create_ui_page_1_widget_19(lv_obj_t * parent)
{
    ui_page_1_widget_19 = lv_bar_create(parent);
    lv_obj_set_pos(ui_page_1_widget_19, 532, 244);
    lv_obj_set_size(ui_page_1_widget_19, 456, 18);
    lv_bar_set_range(ui_page_1_widget_19, 0, 100);
    lv_bar_set_value(ui_page_1_widget_19, 42, LV_ANIM_OFF);
    lv_obj_set_style_bg_opa(ui_page_1_widget_19, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_19, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_19, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_19, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_19, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_19, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_1_widget_19, lv_color_hex(0x5F78EE), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(ui_page_1_widget_19, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_page_1_widget_19, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);
    lv_obj_set_style_pad_top(ui_page_1_widget_19, 6, LV_PART_MAIN);
    lv_obj_set_style_pad_bottom(ui_page_1_widget_19, 6, LV_PART_MAIN);
}

// widget: sensor_chart "ui_page_1_widget_20"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_20;

void create_ui_page_1_widget_20(lv_obj_t * parent)
{
    ui_page_1_widget_20 = lv_chart_create(parent);
    lv_obj_set_pos(ui_page_1_widget_20, 20, 302);
    lv_obj_set_size(ui_page_1_widget_20, 640, 150);
    lv_chart_set_type(ui_page_1_widget_20, LV_CHART_TYPE_LINE);
    lv_chart_set_range(ui_page_1_widget_20, LV_CHART_AXIS_PRIMARY_Y, 0, 100);
    lv_chart_series_t * ser = lv_chart_add_series(ui_page_1_widget_20, lv_color_hex(0x8B98A9), LV_CHART_AXIS_PRIMARY_Y);
    lv_chart_set_next_value(ui_page_1_widget_20, ser, 30);
    lv_chart_set_next_value(ui_page_1_widget_20, ser, 45);
    lv_chart_set_next_value(ui_page_1_widget_20, ser, 38);
    lv_chart_set_next_value(ui_page_1_widget_20, ser, 62);
    lv_chart_set_next_value(ui_page_1_widget_20, ser, 55);
    lv_chart_set_next_value(ui_page_1_widget_20, ser, 70);
    lv_chart_set_next_value(ui_page_1_widget_20, ser, 48);
    lv_chart_set_next_value(ui_page_1_widget_20, ser, 66);
    lv_chart_set_next_value(ui_page_1_widget_20, ser, 58);
    lv_chart_set_next_value(ui_page_1_widget_20, ser, 74);
    lv_obj_t * _lbl = lv_label_create(ui_page_1_widget_20);
    lv_label_set_text(_lbl, ui_texts_get("t_c6b84a77"));
    lv_obj_center(_lbl);
    lv_obj_set_style_bg_color(ui_page_1_widget_20, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_20, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_20, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_20, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_20, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_20, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_1_widget_20, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_1_widget_20, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_20, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_20, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_20, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: panel "ui_page_1_widget_21"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_21;

void create_ui_page_1_widget_21(lv_obj_t * parent)
{
    ui_page_1_widget_21 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_1_widget_21, 680, 302);
    lv_obj_set_size(ui_page_1_widget_21, 324, 150);
    lv_obj_set_style_bg_color(ui_page_1_widget_21, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_21, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_21, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_21, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_1_widget_21, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_1_widget_21, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_21, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_21, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_21, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_1_widget_22"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_22;

void create_ui_page_1_widget_22(lv_obj_t * parent)
{
    ui_page_1_widget_22 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_1_widget_22, 696, 312);
    lv_obj_set_size(ui_page_1_widget_22, 220, 24);
    lv_label_set_text(ui_page_1_widget_22, ui_texts_get("t_a3c8220e"));
    lv_obj_set_style_bg_opa(ui_page_1_widget_22, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_22, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_1_widget_22, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_22, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_22, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_22, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_22, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_22, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_22, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: button "ui_page_1_widget_23"
// generated for esp32p4

static void ui_page_1_widget_23_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("ui_page_1_widget_23 pressed");
}

lv_obj_t * ui_page_1_widget_23;

void create_ui_page_1_widget_23(lv_obj_t * parent)
{
    ui_page_1_widget_23 = lv_btn_create(parent);
    lv_obj_set_pos(ui_page_1_widget_23, 696, 346);
    lv_obj_set_size(ui_page_1_widget_23, 292, 46);
    lv_obj_add_event_cb(ui_page_1_widget_23, ui_page_1_widget_23_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * label = lv_label_create(ui_page_1_widget_23);
    lv_label_set_text(label, ui_texts_get("t_6ebc109a"));
    lv_obj_center(label);
    lv_obj_set_style_bg_color(ui_page_1_widget_23, lv_color_hex(0x6366F1), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_23, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_23, lv_color_hex(0xFFFFFF), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_23, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_23, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_23, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_23, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_23, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_23, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: button "ui_page_1_widget_24"
// generated for esp32p4

static void ui_page_1_widget_24_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("ui_page_1_widget_24 pressed");
}

lv_obj_t * ui_page_1_widget_24;

void create_ui_page_1_widget_24(lv_obj_t * parent)
{
    ui_page_1_widget_24 = lv_btn_create(parent);
    lv_obj_set_pos(ui_page_1_widget_24, 696, 400);
    lv_obj_set_size(ui_page_1_widget_24, 292, 40);
    lv_obj_add_event_cb(ui_page_1_widget_24, ui_page_1_widget_24_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * label = lv_label_create(ui_page_1_widget_24);
    lv_label_set_text(label, ui_texts_get("t_5dcb083c"));
    lv_obj_center(label);
    lv_obj_set_style_bg_color(ui_page_1_widget_24, lv_color_hex(0x1E293B), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_24, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_24, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_24, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_24, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_24, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_24, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_24, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_24, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_1_widget_25"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_25;

void create_ui_page_1_widget_25(lv_obj_t * parent)
{
    ui_page_1_widget_25 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_1_widget_25, 20, 530);
    lv_obj_set_size(ui_page_1_widget_25, 984, 46);
    lv_label_set_text(ui_page_1_widget_25, ui_texts_get("t_f9840b58"));
    lv_obj_set_style_bg_color(ui_page_1_widget_25, lv_color_hex(0x0F172A), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_1_widget_25, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_25, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_1_widget_25, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_25, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_25, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_25, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_1_widget_25, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_1_widget_25, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_25, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_25, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_25, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_1_widget_26"
// generated for esp32p4

lv_obj_t * ui_page_1_widget_26;

void create_ui_page_1_widget_26(lv_obj_t * parent)
{
    ui_page_1_widget_26 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_1_widget_26, 954, 578);
    lv_obj_set_size(ui_page_1_widget_26, 66, 20);
    lv_label_set_text(ui_page_1_widget_26, ui_texts_get("t_9f5317c6"));
    lv_obj_set_style_bg_opa(ui_page_1_widget_26, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_1_widget_26, lv_color_hex(0x8A93B0), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui_page_1_widget_26, 110, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_1_widget_26, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_1_widget_26, &lv_font_default_12, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_1_widget_26, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_1_widget_26, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_1_widget_26, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_1_widget_26, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_1_widget_26, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

static void ui_page_1_swipe(lv_event_t * e)
{
    lv_dir_t _d = lv_indev_get_gesture_dir(lv_indev_active());
    if(_d & LV_DIR_LEFT) ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, 260, 0);
    else if(_d & LV_DIR_RIGHT) ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, 260, 0);
}

// create page 'ui_page_1' widgets

lv_obj_t * ui_page_1_create(void)
{
    /* Re-entry guard: every call allocates a fresh screen, so a
     * previously leaked instance of this page must die here. But three
     * roles are referenced by LVGL's private display state and must be
     * REUSED, never deleted: the pending scr_to_load, the active screen
     * (lv_obj_delete NULLs disp->act_scr -> refr crash), and prev_scr
     * (the screen a running animation just left). */
    if(ui_page_1 && ui_page_1 == ui_pending_screen()) return ui_page_1;
#if LVGL_VERSION_MAJOR >= 9
    if(ui_page_1 && ui_page_1 == lv_screen_active()) return ui_page_1;
    if(ui_page_1 && ui_page_1 == lv_display_get_screen_prev(lv_obj_get_display(ui_page_1))) return ui_page_1;
    if(ui_page_1) { lv_obj_delete(ui_page_1); ui_page_1 = NULL; }
#else
    if(ui_page_1 && ui_page_1 == lv_scr_act()) return ui_page_1;
    if(ui_page_1 && ui_page_1 == lv_disp_get_scr_prev(lv_obj_get_disp(ui_page_1))) return ui_page_1;
    if(ui_page_1) { lv_obj_del(ui_page_1); ui_page_1 = NULL; }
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

    create_ui_page_1_widget_1(screen);
    ui_alive_track(ui_page_1_widget_1);
    ui_wreg_apply(ui_page_1_widget_1, "ui_page_1_widget_1");
    lv_obj_add_event_cb(ui_page_1_widget_1, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_1);
    create_ui_page_1_widget_2(screen);
    ui_alive_track(ui_page_1_widget_2);
    ui_wreg_apply(ui_page_1_widget_2, "ui_page_1_widget_2");
    lv_obj_add_event_cb(ui_page_1_widget_2, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_2);
    create_ui_page_1_widget_3(screen);
    ui_alive_track(ui_page_1_widget_3);
    ui_wreg_apply(ui_page_1_widget_3, "ui_page_1_widget_3");
    lv_obj_add_event_cb(ui_page_1_widget_3, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_3);
    create_ui_page_1_widget_4(screen);
    ui_alive_track(ui_page_1_widget_4);
    ui_wreg_apply(ui_page_1_widget_4, "ui_page_1_widget_4");
    lv_obj_add_event_cb(ui_page_1_widget_4, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_4);
    create_ui_page_1_widget_5(screen);
    ui_alive_track(ui_page_1_widget_5);
    ui_wreg_apply(ui_page_1_widget_5, "ui_page_1_widget_5");
    lv_obj_add_event_cb(ui_page_1_widget_5, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_5);
    create_ui_page_1_widget_6(screen);
    ui_alive_track(ui_page_1_widget_6);
    ui_wreg_apply(ui_page_1_widget_6, "ui_page_1_widget_6");
    lv_obj_add_event_cb(ui_page_1_widget_6, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_6);
    lv_obj_add_event_cb(ui_page_1_widget_6, ui_wreg_sync_cb, LV_EVENT_VALUE_CHANGED, "ui_page_1_widget_6");
    create_ui_page_1_widget_7(screen);
    ui_alive_track(ui_page_1_widget_7);
    ui_wreg_apply(ui_page_1_widget_7, "ui_page_1_widget_7");
    lv_obj_add_event_cb(ui_page_1_widget_7, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_7);
    create_ui_page_1_widget_8(screen);
    ui_alive_track(ui_page_1_widget_8);
    ui_wreg_apply(ui_page_1_widget_8, "ui_page_1_widget_8");
    lv_obj_add_event_cb(ui_page_1_widget_8, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_8);
    create_ui_page_1_widget_9(screen);
    ui_alive_track(ui_page_1_widget_9);
    ui_wreg_apply(ui_page_1_widget_9, "ui_page_1_widget_9");
    lv_obj_add_event_cb(ui_page_1_widget_9, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_9);
    lv_obj_add_event_cb(ui_page_1_widget_9, ui_wreg_sync_cb, LV_EVENT_VALUE_CHANGED, "ui_page_1_widget_9");
    create_ui_page_1_widget_10(screen);
    ui_alive_track(ui_page_1_widget_10);
    ui_wreg_apply(ui_page_1_widget_10, "ui_page_1_widget_10");
    lv_obj_add_event_cb(ui_page_1_widget_10, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_10);
    create_ui_page_1_widget_11(screen);
    ui_alive_track(ui_page_1_widget_11);
    ui_wreg_apply(ui_page_1_widget_11, "ui_page_1_widget_11");
    lv_obj_add_event_cb(ui_page_1_widget_11, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_11);
    create_ui_page_1_widget_12(screen);
    ui_alive_track(ui_page_1_widget_12);
    ui_wreg_apply(ui_page_1_widget_12, "ui_page_1_widget_12");
    lv_obj_add_event_cb(ui_page_1_widget_12, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_12);
    create_ui_page_1_widget_13(screen);
    ui_alive_track(ui_page_1_widget_13);
    ui_wreg_apply(ui_page_1_widget_13, "ui_page_1_widget_13");
    lv_obj_add_event_cb(ui_page_1_widget_13, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_13);
    lv_obj_add_event_cb(ui_page_1_widget_13, ui_wreg_sync_cb, LV_EVENT_VALUE_CHANGED, "ui_page_1_widget_13");
    create_ui_page_1_widget_14(screen);
    ui_alive_track(ui_page_1_widget_14);
    ui_wreg_apply(ui_page_1_widget_14, "ui_page_1_widget_14");
    lv_obj_add_event_cb(ui_page_1_widget_14, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_14);
    create_ui_page_1_widget_15(screen);
    ui_alive_track(ui_page_1_widget_15);
    ui_wreg_apply(ui_page_1_widget_15, "ui_page_1_widget_15");
    lv_obj_add_event_cb(ui_page_1_widget_15, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_15);
    lv_obj_add_event_cb(ui_page_1_widget_15, ui_wreg_sync_cb, LV_EVENT_VALUE_CHANGED, "ui_page_1_widget_15");
    create_ui_page_1_widget_16(screen);
    ui_alive_track(ui_page_1_widget_16);
    ui_wreg_apply(ui_page_1_widget_16, "ui_page_1_widget_16");
    lv_obj_add_event_cb(ui_page_1_widget_16, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_16);
    create_ui_page_1_widget_17(screen);
    ui_alive_track(ui_page_1_widget_17);
    ui_wreg_apply(ui_page_1_widget_17, "ui_page_1_widget_17");
    lv_obj_add_event_cb(ui_page_1_widget_17, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_17);
    lv_obj_add_event_cb(ui_page_1_widget_17, ui_wreg_sync_cb, LV_EVENT_VALUE_CHANGED, "ui_page_1_widget_17");
    create_ui_page_1_widget_18(screen);
    ui_alive_track(ui_page_1_widget_18);
    ui_wreg_apply(ui_page_1_widget_18, "ui_page_1_widget_18");
    lv_obj_add_event_cb(ui_page_1_widget_18, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_18);
    create_ui_page_1_widget_19(screen);
    ui_alive_track(ui_page_1_widget_19);
    ui_wreg_apply(ui_page_1_widget_19, "ui_page_1_widget_19");
    lv_obj_add_event_cb(ui_page_1_widget_19, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_19);
    create_ui_page_1_widget_20(screen);
    ui_alive_track(ui_page_1_widget_20);
    ui_wreg_apply(ui_page_1_widget_20, "ui_page_1_widget_20");
    lv_obj_add_event_cb(ui_page_1_widget_20, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_20);
    create_ui_page_1_widget_21(screen);
    ui_alive_track(ui_page_1_widget_21);
    ui_wreg_apply(ui_page_1_widget_21, "ui_page_1_widget_21");
    lv_obj_add_event_cb(ui_page_1_widget_21, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_21);
    create_ui_page_1_widget_22(screen);
    ui_alive_track(ui_page_1_widget_22);
    ui_wreg_apply(ui_page_1_widget_22, "ui_page_1_widget_22");
    lv_obj_add_event_cb(ui_page_1_widget_22, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_22);
    create_ui_page_1_widget_23(screen);
    ui_alive_track(ui_page_1_widget_23);
    ui_wreg_apply(ui_page_1_widget_23, "ui_page_1_widget_23");
    lv_obj_add_event_cb(ui_page_1_widget_23, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_23);
    create_ui_page_1_widget_24(screen);
    ui_alive_track(ui_page_1_widget_24);
    ui_wreg_apply(ui_page_1_widget_24, "ui_page_1_widget_24");
    lv_obj_add_event_cb(ui_page_1_widget_24, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_24);
    create_ui_page_1_widget_25(screen);
    ui_alive_track(ui_page_1_widget_25);
    ui_wreg_apply(ui_page_1_widget_25, "ui_page_1_widget_25");
    lv_obj_add_event_cb(ui_page_1_widget_25, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_25);
    create_ui_page_1_widget_26(screen);
    ui_alive_track(ui_page_1_widget_26);
    ui_wreg_apply(ui_page_1_widget_26, "ui_page_1_widget_26");
    lv_obj_add_event_cb(ui_page_1_widget_26, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1_widget_26);

    // event bindings
    lv_obj_add_event_cb(ui_page_1_widget_6, on_widget_6_value_changed, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_event_cb(ui_page_1_widget_9, on_widget_9_value_changed, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_event_cb(ui_page_1_widget_13, on_widget_13_value_changed, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_event_cb(ui_page_1_widget_15, on_widget_15_value_changed, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_event_cb(ui_page_1_widget_17, on_widget_17_value_changed, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_flag(ui_page_1_widget_23, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_page_1_widget_23, on_widget_23_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(ui_page_1_widget_24, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_page_1_widget_24, on_widget_24_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(screen, ui_page_1_swipe, LV_EVENT_GESTURE, NULL);
    ui_alive_track(screen);
    lv_obj_add_event_cb(screen, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_1);
    /* Page destructor: release page-scoped resources when the page
     * unloads (a kept-alive prev_scr must stop its timers too) and
     * again on final delete — release is idempotent. */
    lv_obj_add_event_cb(screen, ui_page_teardown, LV_EVENT_SCREEN_UNLOAD_START, NULL);
    lv_obj_add_event_cb(screen, ui_page_teardown, LV_EVENT_DELETE, NULL);

    ui_page_1 = screen;

    return screen;
}

// load this page as the active screen
void ui_page_1_screen_init(void)
{
    ui_nav_load(ui_page_1_create());
}
