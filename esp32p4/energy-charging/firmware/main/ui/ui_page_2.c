/* ui_page_2.c - generated UI runtime file.
 * Page: ui_page_2 (1024x600).
 * Regenerate from the designer; hand edits may be overwritten. */
#include "ui_page_2.h"
#include "ui_ai.h"
#include "ui_image_loader.h"
#include "ui_font_loader.h"

// global screen handle for 'ui_page_2'
lv_obj_t * ui_page_2 = NULL;

static void ui_obj_ref_deleted(lv_event_t * e)
{
    lv_obj_t ** ref = (lv_obj_t **)lv_event_get_user_data(e);
    if(ref) *ref = NULL;
    ui_alive_drop((lv_obj_t *)lv_event_get_target(e));
}

// widget: label "ui_page_2_widget_27"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_27;

void create_ui_page_2_widget_27(lv_obj_t * parent)
{
    ui_page_2_widget_27 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_2_widget_27, 20, 14);
    lv_obj_set_size(ui_page_2_widget_27, 360, 34);
    lv_label_set_text(ui_page_2_widget_27, ui_texts_get("t_3122af37"));
    lv_obj_set_style_bg_opa(ui_page_2_widget_27, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_27, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_27, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_27, &lv_font_default_24, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_27, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_27, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_27, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_27, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_27, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_status "ui_page_2_widget_28"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_28;

void create_ui_page_2_widget_28(lv_obj_t * parent)
{
    ui_page_2_widget_28 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_2_widget_28, 700, 14);
    lv_obj_set_size(ui_page_2_widget_28, 304, 38);
    lv_obj_set_style_bg_color(ui_page_2_widget_28, lv_color_hex(0x22C55E), 0);
    lv_obj_t * _lbl = lv_label_create(ui_page_2_widget_28);
    lv_label_set_text(_lbl, ui_texts_get("t_b6ebe6db"));
    lv_obj_center(_lbl);
    lv_obj_set_style_bg_color(ui_page_2_widget_28, lv_color_hex(0x152A24), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_2_widget_28, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_28, lv_color_hex(0x34D399), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_28, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_28, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_28, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_28, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_2_widget_28, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_2_widget_28, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_28, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_28, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_28, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_card "ui_page_2_widget_29"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_29;
static lv_obj_t * ui_page_2_widget_29_value;

void create_ui_page_2_widget_29(lv_obj_t * parent)
{
    ui_page_2_widget_29 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_2_widget_29, 20, 66);
    lv_obj_set_size(ui_page_2_widget_29, 236, 92);
    lv_obj_set_style_bg_color(ui_page_2_widget_29, lv_color_hex(0x1E293B), 0);
    ui_page_2_widget_29_value = lv_label_create(ui_page_2_widget_29);
    lv_obj_align(ui_page_2_widget_29_value, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(ui_page_2_widget_29_value, ui_texts_get("t_fb1b23ee"));
    lv_obj_set_style_bg_color(ui_page_2_widget_29, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_2_widget_29, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_29, lv_color_hex(0xFBBF24), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_29, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_29, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_29, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_2_widget_29, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_2_widget_29, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_29, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_29, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_29, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_card "ui_page_2_widget_30"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_30;
static lv_obj_t * ui_page_2_widget_30_value;

void create_ui_page_2_widget_30(lv_obj_t * parent)
{
    ui_page_2_widget_30 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_2_widget_30, 272, 66);
    lv_obj_set_size(ui_page_2_widget_30, 236, 92);
    lv_obj_set_style_bg_color(ui_page_2_widget_30, lv_color_hex(0x1E293B), 0);
    ui_page_2_widget_30_value = lv_label_create(ui_page_2_widget_30);
    lv_obj_align(ui_page_2_widget_30_value, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(ui_page_2_widget_30_value, ui_texts_get("t_708eba6d"));
    lv_obj_set_style_bg_color(ui_page_2_widget_30, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_2_widget_30, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_30, lv_color_hex(0x22D3EE), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_30, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_30, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_30, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_2_widget_30, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_2_widget_30, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_30, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_30, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_30, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_status "ui_page_2_widget_31"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_31;

void create_ui_page_2_widget_31(lv_obj_t * parent)
{
    ui_page_2_widget_31 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_2_widget_31, 524, 66);
    lv_obj_set_size(ui_page_2_widget_31, 236, 92);
    lv_obj_set_style_bg_color(ui_page_2_widget_31, lv_color_hex(0x22C55E), 0);
    lv_obj_t * _lbl = lv_label_create(ui_page_2_widget_31);
    lv_label_set_text(_lbl, ui_texts_get("t_8ac4151f"));
    lv_obj_center(_lbl);
    lv_obj_set_style_bg_color(ui_page_2_widget_31, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_2_widget_31, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_31, lv_color_hex(0x22D3EE), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_31, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_31, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_31, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_2_widget_31, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_2_widget_31, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_31, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_31, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_31, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_status "ui_page_2_widget_32"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_32;

void create_ui_page_2_widget_32(lv_obj_t * parent)
{
    ui_page_2_widget_32 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_2_widget_32, 776, 66);
    lv_obj_set_size(ui_page_2_widget_32, 228, 92);
    lv_obj_set_style_bg_color(ui_page_2_widget_32, lv_color_hex(0x22C55E), 0);
    lv_obj_t * _lbl = lv_label_create(ui_page_2_widget_32);
    lv_label_set_text(_lbl, ui_texts_get("t_692e41ae"));
    lv_obj_center(_lbl);
    lv_obj_set_style_bg_color(ui_page_2_widget_32, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_2_widget_32, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_32, lv_color_hex(0x34D399), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_32, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_32, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_32, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_2_widget_32, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_2_widget_32, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_32, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_32, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_32, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: panel "ui_page_2_widget_33"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_33;

void create_ui_page_2_widget_33(lv_obj_t * parent)
{
    ui_page_2_widget_33 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_2_widget_33, 20, 174);
    lv_obj_set_size(ui_page_2_widget_33, 664, 316);
    lv_obj_set_style_bg_color(ui_page_2_widget_33, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_2_widget_33, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_33, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_33, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_2_widget_33, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_2_widget_33, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_33, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_33, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_33, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_2_widget_34"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_34;

void create_ui_page_2_widget_34(lv_obj_t * parent)
{
    ui_page_2_widget_34 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_2_widget_34, 36, 184);
    lv_obj_set_size(ui_page_2_widget_34, 280, 24);
    lv_label_set_text(ui_page_2_widget_34, ui_texts_get("t_cda5d742"));
    lv_obj_set_style_bg_opa(ui_page_2_widget_34, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_34, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_34, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_34, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_34, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_34, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_34, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_34, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_34, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_2_widget_35"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_35;

void create_ui_page_2_widget_35(lv_obj_t * parent)
{
    ui_page_2_widget_35 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_2_widget_35, 40, 222);
    lv_obj_set_size(ui_page_2_widget_35, 610, 36);
    lv_label_set_text(ui_page_2_widget_35, ui_texts_get("t_41406cb1"));
    lv_obj_set_style_bg_opa(ui_page_2_widget_35, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_35, lv_color_hex(0x34D399), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_35, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_35, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_35, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_35, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_35, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_35, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_35, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_2_widget_36"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_36;

void create_ui_page_2_widget_36(lv_obj_t * parent)
{
    ui_page_2_widget_36 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_2_widget_36, 40, 274);
    lv_obj_set_size(ui_page_2_widget_36, 610, 36);
    lv_label_set_text(ui_page_2_widget_36, ui_texts_get("t_a808aec7"));
    lv_obj_set_style_bg_opa(ui_page_2_widget_36, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_36, lv_color_hex(0x34D399), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_36, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_36, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_36, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_36, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_36, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_36, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_36, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_2_widget_37"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_37;

void create_ui_page_2_widget_37(lv_obj_t * parent)
{
    ui_page_2_widget_37 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_2_widget_37, 40, 326);
    lv_obj_set_size(ui_page_2_widget_37, 610, 36);
    lv_label_set_text(ui_page_2_widget_37, ui_texts_get("t_b313c2cd"));
    lv_obj_set_style_bg_opa(ui_page_2_widget_37, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_37, lv_color_hex(0xFBBF24), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_37, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_37, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_37, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_37, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_37, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_37, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_37, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_2_widget_38"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_38;

void create_ui_page_2_widget_38(lv_obj_t * parent)
{
    ui_page_2_widget_38 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_2_widget_38, 40, 378);
    lv_obj_set_size(ui_page_2_widget_38, 610, 36);
    lv_label_set_text(ui_page_2_widget_38, ui_texts_get("t_8783b6b9"));
    lv_obj_set_style_bg_opa(ui_page_2_widget_38, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_38, lv_color_hex(0x34D399), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_38, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_38, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_38, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_38, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_38, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_38, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_38, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_2_widget_39"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_39;

void create_ui_page_2_widget_39(lv_obj_t * parent)
{
    ui_page_2_widget_39 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_2_widget_39, 40, 430);
    lv_obj_set_size(ui_page_2_widget_39, 610, 36);
    lv_label_set_text(ui_page_2_widget_39, ui_texts_get("t_07990708"));
    lv_obj_set_style_bg_opa(ui_page_2_widget_39, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_39, lv_color_hex(0xFBBF24), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_39, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_39, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_39, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_39, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_39, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_39, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_39, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: panel "ui_page_2_widget_40"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_40;

void create_ui_page_2_widget_40(lv_obj_t * parent)
{
    ui_page_2_widget_40 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_2_widget_40, 700, 174);
    lv_obj_set_size(ui_page_2_widget_40, 304, 316);
    lv_obj_set_style_bg_color(ui_page_2_widget_40, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_2_widget_40, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_40, 12, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_40, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_2_widget_40, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_2_widget_40, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_40, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_40, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_40, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_2_widget_41"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_41;

void create_ui_page_2_widget_41(lv_obj_t * parent)
{
    ui_page_2_widget_41 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_2_widget_41, 716, 184);
    lv_obj_set_size(ui_page_2_widget_41, 200, 24);
    lv_label_set_text(ui_page_2_widget_41, ui_texts_get("t_c5ed4d15"));
    lv_obj_set_style_bg_opa(ui_page_2_widget_41, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_41, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_41, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_41, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_41, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_41, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_41, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_41, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_41, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_2_widget_42"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_42;

void create_ui_page_2_widget_42(lv_obj_t * parent)
{
    ui_page_2_widget_42 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_2_widget_42, 720, 222);
    lv_obj_set_size(ui_page_2_widget_42, 260, 24);
    lv_label_set_text(ui_page_2_widget_42, ui_texts_get("t_cf85f899"));
    lv_obj_set_style_bg_opa(ui_page_2_widget_42, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_42, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_42, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_42, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_42, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_42, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_42, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_42, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_42, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_2_widget_43"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_43;

void create_ui_page_2_widget_43(lv_obj_t * parent)
{
    ui_page_2_widget_43 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_2_widget_43, 720, 258);
    lv_obj_set_size(ui_page_2_widget_43, 260, 24);
    lv_label_set_text(ui_page_2_widget_43, ui_texts_get("t_ac7981f4"));
    lv_obj_set_style_bg_opa(ui_page_2_widget_43, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_43, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_43, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_43, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_43, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_43, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_43, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_43, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_43, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_2_widget_44"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_44;

void create_ui_page_2_widget_44(lv_obj_t * parent)
{
    ui_page_2_widget_44 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_2_widget_44, 720, 294);
    lv_obj_set_size(ui_page_2_widget_44, 260, 24);
    lv_label_set_text(ui_page_2_widget_44, ui_texts_get("t_723e0a39"));
    lv_obj_set_style_bg_opa(ui_page_2_widget_44, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_44, lv_color_hex(0xFBBF24), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_44, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_44, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_44, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_44, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_44, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_44, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_44, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: button "ui_page_2_widget_45"
// generated for esp32p4

static void ui_page_2_widget_45_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("ui_page_2_widget_45 pressed");
}

lv_obj_t * ui_page_2_widget_45;

void create_ui_page_2_widget_45(lv_obj_t * parent)
{
    ui_page_2_widget_45 = lv_btn_create(parent);
    lv_obj_set_pos(ui_page_2_widget_45, 732, 342);
    lv_obj_set_size(ui_page_2_widget_45, 240, 48);
    lv_obj_add_event_cb(ui_page_2_widget_45, ui_page_2_widget_45_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * label = lv_label_create(ui_page_2_widget_45);
    lv_label_set_text(label, ui_texts_get("t_d889abb3"));
    lv_obj_center(label);
    lv_obj_set_style_bg_color(ui_page_2_widget_45, lv_color_hex(0x1D3A5F), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_2_widget_45, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_45, lv_color_hex(0x4F8CFF), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_45, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_45, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_45, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_45, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_45, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_45, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: button "ui_page_2_widget_46"
// generated for esp32p4

static void ui_page_2_widget_46_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("ui_page_2_widget_46 pressed");
    ui_nav_load(ui_page_4_create());
}

lv_obj_t * ui_page_2_widget_46;

void create_ui_page_2_widget_46(lv_obj_t * parent)
{
    ui_page_2_widget_46 = lv_btn_create(parent);
    lv_obj_set_pos(ui_page_2_widget_46, 732, 410);
    lv_obj_set_size(ui_page_2_widget_46, 240, 48);
    lv_obj_add_event_cb(ui_page_2_widget_46, ui_page_2_widget_46_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * label = lv_label_create(ui_page_2_widget_46);
    lv_label_set_text(label, ui_texts_get("t_5dcb083c"));
    lv_obj_center(label);
    lv_obj_set_style_bg_color(ui_page_2_widget_46, lv_color_hex(0x1E293B), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_2_widget_46, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_46, lv_color_hex(0x22D3EE), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_46, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_46, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_46, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_46, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_46, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_46, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_2_widget_47"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_47;

void create_ui_page_2_widget_47(lv_obj_t * parent)
{
    ui_page_2_widget_47 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_2_widget_47, 20, 530);
    lv_obj_set_size(ui_page_2_widget_47, 984, 46);
    lv_label_set_text(ui_page_2_widget_47, ui_texts_get("t_4d364699"));
    lv_obj_set_style_bg_opa(ui_page_2_widget_47, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_47, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_47, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_47, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_47, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_47, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_47, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_47, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_47, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_2_widget_48"
// generated for esp32p4

lv_obj_t * ui_page_2_widget_48;

void create_ui_page_2_widget_48(lv_obj_t * parent)
{
    ui_page_2_widget_48 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_2_widget_48, 954, 578);
    lv_obj_set_size(ui_page_2_widget_48, 66, 20);
    lv_label_set_text(ui_page_2_widget_48, ui_texts_get("t_9f5317c6"));
    lv_obj_set_style_bg_opa(ui_page_2_widget_48, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_2_widget_48, lv_color_hex(0x8A93B0), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui_page_2_widget_48, 110, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_2_widget_48, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_2_widget_48, &lv_font_default_12, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_2_widget_48, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_2_widget_48, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_2_widget_48, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_2_widget_48, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_2_widget_48, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

static void ui_page_2_swipe(lv_event_t * e)
{
    lv_dir_t _d = lv_indev_get_gesture_dir(lv_indev_active());
    if(_d & LV_DIR_LEFT) ui_nav_load_anim(ui_page_3_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, 260, 0);
    else if(_d & LV_DIR_RIGHT) ui_nav_load_anim(ui_page_1_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, 260, 0);
}

// create page 'ui_page_2' widgets

lv_obj_t * ui_page_2_create(void)
{
    /* Re-entry guard: every call allocates a fresh screen, so a
     * previously leaked instance of this page must die here. But three
     * roles are referenced by LVGL's private display state and must be
     * REUSED, never deleted: the pending scr_to_load, the active screen
     * (lv_obj_delete NULLs disp->act_scr -> refr crash), and prev_scr
     * (the screen a running animation just left). */
    if(ui_page_2 && ui_page_2 == ui_pending_screen()) return ui_page_2;
#if LVGL_VERSION_MAJOR >= 9
    if(ui_page_2 && ui_page_2 == lv_screen_active()) return ui_page_2;
    if(ui_page_2 && ui_page_2 == lv_display_get_screen_prev(lv_obj_get_display(ui_page_2))) return ui_page_2;
    if(ui_page_2) { lv_obj_delete(ui_page_2); ui_page_2 = NULL; }
#else
    if(ui_page_2 && ui_page_2 == lv_scr_act()) return ui_page_2;
    if(ui_page_2 && ui_page_2 == lv_disp_get_scr_prev(lv_obj_get_disp(ui_page_2))) return ui_page_2;
    if(ui_page_2) { lv_obj_del(ui_page_2); ui_page_2 = NULL; }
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

    create_ui_page_2_widget_27(screen);
    ui_alive_track(ui_page_2_widget_27);
    ui_wreg_apply(ui_page_2_widget_27, "ui_page_2_widget_27");
    lv_obj_add_event_cb(ui_page_2_widget_27, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_27);
    create_ui_page_2_widget_28(screen);
    ui_alive_track(ui_page_2_widget_28);
    ui_wreg_apply(ui_page_2_widget_28, "ui_page_2_widget_28");
    lv_obj_add_event_cb(ui_page_2_widget_28, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_28);
    create_ui_page_2_widget_29(screen);
    ui_alive_track(ui_page_2_widget_29);
    ui_wreg_apply(ui_page_2_widget_29, "ui_page_2_widget_29");
    lv_obj_add_event_cb(ui_page_2_widget_29, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_29);
    create_ui_page_2_widget_30(screen);
    ui_alive_track(ui_page_2_widget_30);
    ui_wreg_apply(ui_page_2_widget_30, "ui_page_2_widget_30");
    lv_obj_add_event_cb(ui_page_2_widget_30, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_30);
    create_ui_page_2_widget_31(screen);
    ui_alive_track(ui_page_2_widget_31);
    ui_wreg_apply(ui_page_2_widget_31, "ui_page_2_widget_31");
    lv_obj_add_event_cb(ui_page_2_widget_31, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_31);
    create_ui_page_2_widget_32(screen);
    ui_alive_track(ui_page_2_widget_32);
    ui_wreg_apply(ui_page_2_widget_32, "ui_page_2_widget_32");
    lv_obj_add_event_cb(ui_page_2_widget_32, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_32);
    create_ui_page_2_widget_33(screen);
    ui_alive_track(ui_page_2_widget_33);
    ui_wreg_apply(ui_page_2_widget_33, "ui_page_2_widget_33");
    lv_obj_add_event_cb(ui_page_2_widget_33, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_33);
    create_ui_page_2_widget_34(screen);
    ui_alive_track(ui_page_2_widget_34);
    ui_wreg_apply(ui_page_2_widget_34, "ui_page_2_widget_34");
    lv_obj_add_event_cb(ui_page_2_widget_34, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_34);
    create_ui_page_2_widget_35(screen);
    ui_alive_track(ui_page_2_widget_35);
    ui_wreg_apply(ui_page_2_widget_35, "ui_page_2_widget_35");
    lv_obj_add_event_cb(ui_page_2_widget_35, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_35);
    create_ui_page_2_widget_36(screen);
    ui_alive_track(ui_page_2_widget_36);
    ui_wreg_apply(ui_page_2_widget_36, "ui_page_2_widget_36");
    lv_obj_add_event_cb(ui_page_2_widget_36, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_36);
    create_ui_page_2_widget_37(screen);
    ui_alive_track(ui_page_2_widget_37);
    ui_wreg_apply(ui_page_2_widget_37, "ui_page_2_widget_37");
    lv_obj_add_event_cb(ui_page_2_widget_37, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_37);
    create_ui_page_2_widget_38(screen);
    ui_alive_track(ui_page_2_widget_38);
    ui_wreg_apply(ui_page_2_widget_38, "ui_page_2_widget_38");
    lv_obj_add_event_cb(ui_page_2_widget_38, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_38);
    create_ui_page_2_widget_39(screen);
    ui_alive_track(ui_page_2_widget_39);
    ui_wreg_apply(ui_page_2_widget_39, "ui_page_2_widget_39");
    lv_obj_add_event_cb(ui_page_2_widget_39, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_39);
    create_ui_page_2_widget_40(screen);
    ui_alive_track(ui_page_2_widget_40);
    ui_wreg_apply(ui_page_2_widget_40, "ui_page_2_widget_40");
    lv_obj_add_event_cb(ui_page_2_widget_40, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_40);
    create_ui_page_2_widget_41(screen);
    ui_alive_track(ui_page_2_widget_41);
    ui_wreg_apply(ui_page_2_widget_41, "ui_page_2_widget_41");
    lv_obj_add_event_cb(ui_page_2_widget_41, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_41);
    create_ui_page_2_widget_42(screen);
    ui_alive_track(ui_page_2_widget_42);
    ui_wreg_apply(ui_page_2_widget_42, "ui_page_2_widget_42");
    lv_obj_add_event_cb(ui_page_2_widget_42, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_42);
    create_ui_page_2_widget_43(screen);
    ui_alive_track(ui_page_2_widget_43);
    ui_wreg_apply(ui_page_2_widget_43, "ui_page_2_widget_43");
    lv_obj_add_event_cb(ui_page_2_widget_43, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_43);
    create_ui_page_2_widget_44(screen);
    ui_alive_track(ui_page_2_widget_44);
    ui_wreg_apply(ui_page_2_widget_44, "ui_page_2_widget_44");
    lv_obj_add_event_cb(ui_page_2_widget_44, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_44);
    create_ui_page_2_widget_45(screen);
    ui_alive_track(ui_page_2_widget_45);
    ui_wreg_apply(ui_page_2_widget_45, "ui_page_2_widget_45");
    lv_obj_add_event_cb(ui_page_2_widget_45, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_45);
    create_ui_page_2_widget_46(screen);
    ui_alive_track(ui_page_2_widget_46);
    ui_wreg_apply(ui_page_2_widget_46, "ui_page_2_widget_46");
    lv_obj_add_event_cb(ui_page_2_widget_46, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_46);
    create_ui_page_2_widget_47(screen);
    ui_alive_track(ui_page_2_widget_47);
    ui_wreg_apply(ui_page_2_widget_47, "ui_page_2_widget_47");
    lv_obj_add_event_cb(ui_page_2_widget_47, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_47);
    create_ui_page_2_widget_48(screen);
    ui_alive_track(ui_page_2_widget_48);
    ui_wreg_apply(ui_page_2_widget_48, "ui_page_2_widget_48");
    lv_obj_add_event_cb(ui_page_2_widget_48, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2_widget_48);

    // event bindings
    lv_obj_add_flag(ui_page_2_widget_45, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_page_2_widget_45, on_widget_45_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(screen, ui_page_2_swipe, LV_EVENT_GESTURE, NULL);
    ui_alive_track(screen);
    lv_obj_add_event_cb(screen, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_2);
    /* Page destructor: release page-scoped resources when the page
     * unloads (a kept-alive prev_scr must stop its timers too) and
     * again on final delete — release is idempotent. */
    lv_obj_add_event_cb(screen, ui_page_teardown, LV_EVENT_SCREEN_UNLOAD_START, NULL);
    lv_obj_add_event_cb(screen, ui_page_teardown, LV_EVENT_DELETE, NULL);

    ui_page_2 = screen;

    return screen;
}

// load this page as the active screen
void ui_page_2_screen_init(void)
{
    ui_nav_load(ui_page_2_create());
}
