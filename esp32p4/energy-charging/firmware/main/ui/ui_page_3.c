/* ui_page_3.c - generated UI runtime file.
 * Page: ui_page_3 (1024x600).
 * Regenerate from the designer; hand edits may be overwritten. */
#include "ui_page_3.h"
#include "ui_ai.h"
#include "ui_image_loader.h"
#include "ui_font_loader.h"

// global screen handle for 'ui_page_3'
lv_obj_t * ui_page_3 = NULL;

static void ui_obj_ref_deleted(lv_event_t * e)
{
    lv_obj_t ** ref = (lv_obj_t **)lv_event_get_user_data(e);
    if(ref) *ref = NULL;
    ui_alive_drop((lv_obj_t *)lv_event_get_target(e));
}

// widget: label "ui_page_3_widget_49"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_49;

void create_ui_page_3_widget_49(lv_obj_t * parent)
{
    ui_page_3_widget_49 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_3_widget_49, 20, 14);
    lv_obj_set_size(ui_page_3_widget_49, 360, 34);
    lv_label_set_text(ui_page_3_widget_49, ui_texts_get("t_a9073db8"));
    lv_obj_set_style_bg_opa(ui_page_3_widget_49, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_49, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_49, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_49, &lv_font_default_24, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_49, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_49, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_49, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_49, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_49, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_card "ui_page_3_widget_50"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_50;
static lv_obj_t * ui_page_3_widget_50_value;

void create_ui_page_3_widget_50(lv_obj_t * parent)
{
    ui_page_3_widget_50 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_3_widget_50, 700, 14);
    lv_obj_set_size(ui_page_3_widget_50, 304, 38);
    lv_obj_set_style_bg_color(ui_page_3_widget_50, lv_color_hex(0x1E293B), 0);
    ui_page_3_widget_50_value = lv_label_create(ui_page_3_widget_50);
    lv_obj_align(ui_page_3_widget_50_value, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(ui_page_3_widget_50_value, ui_texts_get("t_d40be2ee"));
    lv_obj_set_style_bg_color(ui_page_3_widget_50, lv_color_hex(0x152A24), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_50, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_50, lv_color_hex(0x34D399), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_50, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_50, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_50, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_50, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_3_widget_50, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_3_widget_50, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_50, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_50, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_50, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: panel "ui_page_3_widget_51"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_51;

void create_ui_page_3_widget_51(lv_obj_t * parent)
{
    ui_page_3_widget_51 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_3_widget_51, 20, 66);
    lv_obj_set_size(ui_page_3_widget_51, 310, 196);
    lv_obj_set_style_bg_color(ui_page_3_widget_51, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_51, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_51, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_51, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_3_widget_51, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_3_widget_51, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_51, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_51, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_51, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_3_widget_52"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_52;

void create_ui_page_3_widget_52(lv_obj_t * parent)
{
    ui_page_3_widget_52 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_3_widget_52, 36, 76);
    lv_obj_set_size(ui_page_3_widget_52, 200, 24);
    lv_label_set_text(ui_page_3_widget_52, ui_texts_get("t_faf92d80"));
    lv_obj_set_style_bg_opa(ui_page_3_widget_52, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_52, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_52, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_52, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_52, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_52, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_52, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_52, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_52, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_3_widget_53"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_53;

void create_ui_page_3_widget_53(lv_obj_t * parent)
{
    ui_page_3_widget_53 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_3_widget_53, 36, 106);
    lv_obj_set_size(ui_page_3_widget_53, 278, 24);
    lv_label_set_text(ui_page_3_widget_53, ui_texts_get("t_ccf83ae4"));
    lv_obj_set_style_bg_opa(ui_page_3_widget_53, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_53, lv_color_hex(0x34D399), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_53, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_53, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_53, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_53, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_53, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_53, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_53, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: meter "ui_page_3_widget_54"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_54;

void create_ui_page_3_widget_54(lv_obj_t * parent)
{
    ui_page_3_widget_54 = lv_arc_create(parent);
    lv_obj_set_pos(ui_page_3_widget_54, 36, 138);
    lv_obj_set_size(ui_page_3_widget_54, 96, 96);
    lv_arc_set_range(ui_page_3_widget_54, 0, 100);
    lv_arc_set_value(ui_page_3_widget_54, 62);
    lv_obj_set_style_arc_color(ui_page_3_widget_54, lv_color_hex(0x22D3EE), LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(ui_page_3_widget_54, lv_color_hex(0xD8E0DD), LV_PART_MAIN);
    lv_obj_set_style_arc_width(ui_page_3_widget_54, 10, LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(ui_page_3_widget_54, 10, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_page_3_widget_54, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_54, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_54, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_54, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_54, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_54, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_3_widget_55"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_55;

void create_ui_page_3_widget_55(lv_obj_t * parent)
{
    ui_page_3_widget_55 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_3_widget_55, 148, 144);
    lv_obj_set_size(ui_page_3_widget_55, 166, 26);
    lv_label_set_text(ui_page_3_widget_55, ui_texts_get("t_323a0850"));
    lv_obj_set_style_bg_opa(ui_page_3_widget_55, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_55, lv_color_hex(0x22D3EE), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_55, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_55, &lv_font_default_18, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_55, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_55, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_55, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_55, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_55, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: switch "ui_page_3_widget_56"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_56;

void create_ui_page_3_widget_56(lv_obj_t * parent)
{
    ui_page_3_widget_56 = lv_switch_create(parent);
    lv_obj_set_pos(ui_page_3_widget_56, 148, 180);
    lv_obj_set_size(ui_page_3_widget_56, 52, 28);
    lv_obj_add_state(ui_page_3_widget_56, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_page_3_widget_56, lv_color_hex(0x9CA3AF), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_56, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_3_widget_56, lv_color_hex(0x9CA3AF), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_56, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_3_widget_56, lv_color_hex(0x6366F1), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(ui_page_3_widget_56, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_page_3_widget_56, lv_color_white(), LV_PART_KNOB);
    lv_obj_set_style_bg_opa(ui_page_3_widget_56, LV_OPA_COVER, LV_PART_KNOB);
    lv_obj_set_style_radius(ui_page_3_widget_56, LV_RADIUS_CIRCLE, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_56, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_page_3_widget_56, LV_RADIUS_CIRCLE, LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_3_widget_56, 1, LV_PART_KNOB);
    lv_obj_set_style_border_color(ui_page_3_widget_56, lv_color_hex(0x9CA3AF), LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_3_widget_56, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_56, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_56, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_56, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: button "ui_page_3_widget_57"
// generated for esp32p4

static void ui_page_3_widget_57_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("ui_page_3_widget_57 pressed");
}

lv_obj_t * ui_page_3_widget_57;

void create_ui_page_3_widget_57(lv_obj_t * parent)
{
    ui_page_3_widget_57 = lv_btn_create(parent);
    lv_obj_set_pos(ui_page_3_widget_57, 148, 216);
    lv_obj_set_size(ui_page_3_widget_57, 96, 36);
    lv_obj_add_event_cb(ui_page_3_widget_57, ui_page_3_widget_57_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * label = lv_label_create(ui_page_3_widget_57);
    lv_label_set_text(label, ui_texts_get("t_95ac0ce3"));
    lv_obj_center(label);
    lv_obj_set_style_bg_color(ui_page_3_widget_57, lv_color_hex(0x3A1F26), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_57, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_57, lv_color_hex(0xF87171), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_57, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_57, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_57, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_57, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_57, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_57, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: panel "ui_page_3_widget_58"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_58;

void create_ui_page_3_widget_58(lv_obj_t * parent)
{
    ui_page_3_widget_58 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_3_widget_58, 354, 66);
    lv_obj_set_size(ui_page_3_widget_58, 310, 196);
    lv_obj_set_style_bg_color(ui_page_3_widget_58, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_58, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_58, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_58, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_3_widget_58, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_3_widget_58, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_58, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_58, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_58, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_3_widget_59"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_59;

void create_ui_page_3_widget_59(lv_obj_t * parent)
{
    ui_page_3_widget_59 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_3_widget_59, 370, 76);
    lv_obj_set_size(ui_page_3_widget_59, 200, 24);
    lv_label_set_text(ui_page_3_widget_59, ui_texts_get("t_4aaa8d73"));
    lv_obj_set_style_bg_opa(ui_page_3_widget_59, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_59, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_59, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_59, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_59, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_59, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_59, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_59, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_59, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_3_widget_60"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_60;

void create_ui_page_3_widget_60(lv_obj_t * parent)
{
    ui_page_3_widget_60 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_3_widget_60, 370, 106);
    lv_obj_set_size(ui_page_3_widget_60, 278, 24);
    lv_label_set_text(ui_page_3_widget_60, ui_texts_get("t_762431d8"));
    lv_obj_set_style_bg_opa(ui_page_3_widget_60, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_60, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_60, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_60, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_60, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_60, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_60, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_60, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_60, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: arc "ui_page_3_widget_61"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_61;

void create_ui_page_3_widget_61(lv_obj_t * parent)
{
    ui_page_3_widget_61 = lv_arc_create(parent);
    lv_obj_set_pos(ui_page_3_widget_61, 370, 138);
    lv_obj_set_size(ui_page_3_widget_61, 96, 96);
    lv_arc_set_range(ui_page_3_widget_61, 0, 100);
    lv_arc_set_value(ui_page_3_widget_61, 18);
    lv_obj_set_style_arc_color(ui_page_3_widget_61, lv_color_hex(0x22D3EE), LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(ui_page_3_widget_61, lv_color_hex(0xD8E0DD), LV_PART_MAIN);
    lv_obj_set_style_arc_width(ui_page_3_widget_61, 10, LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(ui_page_3_widget_61, 10, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_page_3_widget_61, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_61, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_61, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_61, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_61, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_61, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_3_widget_62"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_62;

void create_ui_page_3_widget_62(lv_obj_t * parent)
{
    ui_page_3_widget_62 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_3_widget_62, 482, 144);
    lv_obj_set_size(ui_page_3_widget_62, 166, 26);
    lv_label_set_text(ui_page_3_widget_62, ui_texts_get("t_6b7491c9"));
    lv_obj_set_style_bg_opa(ui_page_3_widget_62, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_62, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_62, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_62, &lv_font_default_18, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_62, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_62, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_62, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_62, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_62, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: switch "ui_page_3_widget_63"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_63;

void create_ui_page_3_widget_63(lv_obj_t * parent)
{
    ui_page_3_widget_63 = lv_switch_create(parent);
    lv_obj_set_pos(ui_page_3_widget_63, 482, 180);
    lv_obj_set_size(ui_page_3_widget_63, 52, 28);
    lv_obj_set_style_bg_color(ui_page_3_widget_63, lv_color_hex(0x9CA3AF), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_63, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_3_widget_63, lv_color_hex(0x9CA3AF), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_63, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_3_widget_63, lv_color_hex(0x6366F1), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(ui_page_3_widget_63, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_page_3_widget_63, lv_color_white(), LV_PART_KNOB);
    lv_obj_set_style_bg_opa(ui_page_3_widget_63, LV_OPA_COVER, LV_PART_KNOB);
    lv_obj_set_style_radius(ui_page_3_widget_63, LV_RADIUS_CIRCLE, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_63, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_page_3_widget_63, LV_RADIUS_CIRCLE, LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_3_widget_63, 1, LV_PART_KNOB);
    lv_obj_set_style_border_color(ui_page_3_widget_63, lv_color_hex(0x9CA3AF), LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_3_widget_63, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_63, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_63, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_63, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: led "ui_page_3_widget_64"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_64;

void create_ui_page_3_widget_64(lv_obj_t * parent)
{
    ui_page_3_widget_64 = lv_led_create(parent);
    lv_obj_set_pos(ui_page_3_widget_64, 606, 116);
    lv_obj_set_size(ui_page_3_widget_64, 22, 22);
    lv_led_set_color(ui_page_3_widget_64, lv_color_hex(0xFF0000));
    lv_led_on(ui_page_3_widget_64);
    lv_obj_set_style_bg_opa(ui_page_3_widget_64, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_64, LV_RADIUS_CIRCLE, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_64, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_64, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_64, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_64, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: panel "ui_page_3_widget_65"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_65;

void create_ui_page_3_widget_65(lv_obj_t * parent)
{
    ui_page_3_widget_65 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_3_widget_65, 688, 66);
    lv_obj_set_size(ui_page_3_widget_65, 316, 196);
    lv_obj_set_style_bg_color(ui_page_3_widget_65, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_65, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_65, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_65, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_3_widget_65, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_3_widget_65, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_65, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_65, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_65, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_3_widget_66"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_66;

void create_ui_page_3_widget_66(lv_obj_t * parent)
{
    ui_page_3_widget_66 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_3_widget_66, 704, 76);
    lv_obj_set_size(ui_page_3_widget_66, 200, 24);
    lv_label_set_text(ui_page_3_widget_66, ui_texts_get("t_b7922164"));
    lv_obj_set_style_bg_opa(ui_page_3_widget_66, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_66, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_66, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_66, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_66, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_66, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_66, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_66, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_66, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_3_widget_67"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_67;

void create_ui_page_3_widget_67(lv_obj_t * parent)
{
    ui_page_3_widget_67 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_3_widget_67, 704, 106);
    lv_obj_set_size(ui_page_3_widget_67, 284, 24);
    lv_label_set_text(ui_page_3_widget_67, ui_texts_get("t_2225a8ca"));
    lv_obj_set_style_bg_opa(ui_page_3_widget_67, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_67, lv_color_hex(0x34D399), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_67, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_67, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_67, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_67, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_67, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_67, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_67, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: meter "ui_page_3_widget_68"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_68;

void create_ui_page_3_widget_68(lv_obj_t * parent)
{
    ui_page_3_widget_68 = lv_arc_create(parent);
    lv_obj_set_pos(ui_page_3_widget_68, 704, 138);
    lv_obj_set_size(ui_page_3_widget_68, 96, 96);
    lv_arc_set_range(ui_page_3_widget_68, 0, 100);
    lv_arc_set_value(ui_page_3_widget_68, 85);
    lv_obj_set_style_arc_color(ui_page_3_widget_68, lv_color_hex(0x22D3EE), LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(ui_page_3_widget_68, lv_color_hex(0xD8E0DD), LV_PART_MAIN);
    lv_obj_set_style_arc_width(ui_page_3_widget_68, 10, LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(ui_page_3_widget_68, 10, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(ui_page_3_widget_68, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_68, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_68, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_68, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_68, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_68, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_3_widget_69"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_69;

void create_ui_page_3_widget_69(lv_obj_t * parent)
{
    ui_page_3_widget_69 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_3_widget_69, 816, 144);
    lv_obj_set_size(ui_page_3_widget_69, 172, 26);
    lv_label_set_text(ui_page_3_widget_69, ui_texts_get("t_1c78b554"));
    lv_obj_set_style_bg_opa(ui_page_3_widget_69, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_69, lv_color_hex(0x22D3EE), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_69, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_69, &lv_font_default_18, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_69, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_69, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_69, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_69, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_69, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: switch "ui_page_3_widget_70"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_70;

void create_ui_page_3_widget_70(lv_obj_t * parent)
{
    ui_page_3_widget_70 = lv_switch_create(parent);
    lv_obj_set_pos(ui_page_3_widget_70, 816, 180);
    lv_obj_set_size(ui_page_3_widget_70, 52, 28);
    lv_obj_add_state(ui_page_3_widget_70, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_page_3_widget_70, lv_color_hex(0x9CA3AF), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_70, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_3_widget_70, lv_color_hex(0x9CA3AF), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_70, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_page_3_widget_70, lv_color_hex(0x6366F1), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(ui_page_3_widget_70, LV_OPA_COVER, LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ui_page_3_widget_70, lv_color_white(), LV_PART_KNOB);
    lv_obj_set_style_bg_opa(ui_page_3_widget_70, LV_OPA_COVER, LV_PART_KNOB);
    lv_obj_set_style_radius(ui_page_3_widget_70, LV_RADIUS_CIRCLE, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_70, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);
    lv_obj_set_style_radius(ui_page_3_widget_70, LV_RADIUS_CIRCLE, LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_3_widget_70, 1, LV_PART_KNOB);
    lv_obj_set_style_border_color(ui_page_3_widget_70, lv_color_hex(0x9CA3AF), LV_PART_KNOB);
    lv_obj_set_style_border_width(ui_page_3_widget_70, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_70, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_70, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_70, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: button "ui_page_3_widget_71"
// generated for esp32p4

static void ui_page_3_widget_71_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("ui_page_3_widget_71 pressed");
}

lv_obj_t * ui_page_3_widget_71;

void create_ui_page_3_widget_71(lv_obj_t * parent)
{
    ui_page_3_widget_71 = lv_btn_create(parent);
    lv_obj_set_pos(ui_page_3_widget_71, 884, 216);
    lv_obj_set_size(ui_page_3_widget_71, 104, 36);
    lv_obj_add_event_cb(ui_page_3_widget_71, ui_page_3_widget_71_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * label = lv_label_create(ui_page_3_widget_71);
    lv_label_set_text(label, ui_texts_get("t_979d23de"));
    lv_obj_center(label);
    lv_obj_set_style_bg_color(ui_page_3_widget_71, lv_color_hex(0x6366F1), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_71, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_71, lv_color_hex(0xFFFFFF), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_71, &lv_font_default_14, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_71, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_71, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_71, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_71, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_71, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: sensor_chart "ui_page_3_widget_72"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_72;

void create_ui_page_3_widget_72(lv_obj_t * parent)
{
    ui_page_3_widget_72 = lv_chart_create(parent);
    lv_obj_set_pos(ui_page_3_widget_72, 20, 282);
    lv_obj_set_size(ui_page_3_widget_72, 640, 170);
    lv_chart_set_type(ui_page_3_widget_72, LV_CHART_TYPE_LINE);
    lv_chart_set_range(ui_page_3_widget_72, LV_CHART_AXIS_PRIMARY_Y, 0, 100);
    lv_chart_series_t * ser = lv_chart_add_series(ui_page_3_widget_72, lv_color_hex(0x8B98A9), LV_CHART_AXIS_PRIMARY_Y);
    lv_chart_set_next_value(ui_page_3_widget_72, ser, 30);
    lv_chart_set_next_value(ui_page_3_widget_72, ser, 45);
    lv_chart_set_next_value(ui_page_3_widget_72, ser, 38);
    lv_chart_set_next_value(ui_page_3_widget_72, ser, 62);
    lv_chart_set_next_value(ui_page_3_widget_72, ser, 55);
    lv_chart_set_next_value(ui_page_3_widget_72, ser, 70);
    lv_chart_set_next_value(ui_page_3_widget_72, ser, 48);
    lv_chart_set_next_value(ui_page_3_widget_72, ser, 66);
    lv_chart_set_next_value(ui_page_3_widget_72, ser, 58);
    lv_chart_set_next_value(ui_page_3_widget_72, ser, 74);
    lv_obj_t * _lbl = lv_label_create(ui_page_3_widget_72);
    lv_label_set_text(_lbl, ui_texts_get("t_62b13378"));
    lv_obj_center(_lbl);
    lv_obj_set_style_bg_color(ui_page_3_widget_72, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_72, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_72, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_72, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_72, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_72, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_3_widget_72, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_3_widget_72, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_72, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_72, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_72, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: panel "ui_page_3_widget_73"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_73;

void create_ui_page_3_widget_73(lv_obj_t * parent)
{
    ui_page_3_widget_73 = lv_obj_create(parent);
    lv_obj_set_pos(ui_page_3_widget_73, 680, 282);
    lv_obj_set_size(ui_page_3_widget_73, 324, 170);
    lv_obj_set_style_bg_color(ui_page_3_widget_73, lv_color_hex(0x151B23), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_73, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_73, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_73, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_3_widget_73, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_3_widget_73, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_73, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_73, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_73, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_3_widget_74"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_74;

void create_ui_page_3_widget_74(lv_obj_t * parent)
{
    ui_page_3_widget_74 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_3_widget_74, 696, 292);
    lv_obj_set_size(ui_page_3_widget_74, 220, 24);
    lv_label_set_text(ui_page_3_widget_74, ui_texts_get("t_10c94164"));
    lv_obj_set_style_bg_opa(ui_page_3_widget_74, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_74, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_74, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_74, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_74, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_74, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_74, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_74, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_74, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: button "ui_page_3_widget_75"
// generated for esp32p4

static void ui_page_3_widget_75_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("ui_page_3_widget_75 pressed");
}

lv_obj_t * ui_page_3_widget_75;

void create_ui_page_3_widget_75(lv_obj_t * parent)
{
    ui_page_3_widget_75 = lv_btn_create(parent);
    lv_obj_set_pos(ui_page_3_widget_75, 696, 328);
    lv_obj_set_size(ui_page_3_widget_75, 292, 46);
    lv_obj_add_event_cb(ui_page_3_widget_75, ui_page_3_widget_75_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * label = lv_label_create(ui_page_3_widget_75);
    lv_label_set_text(label, ui_texts_get("t_4390c55e"));
    lv_obj_center(label);
    lv_obj_set_style_bg_color(ui_page_3_widget_75, lv_color_hex(0x6366F1), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_75, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_75, lv_color_hex(0xFFFFFF), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_75, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_75, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_75, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_75, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_75, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_75, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: button "ui_page_3_widget_76"
// generated for esp32p4

static void ui_page_3_widget_76_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("ui_page_3_widget_76 pressed");
}

lv_obj_t * ui_page_3_widget_76;

void create_ui_page_3_widget_76(lv_obj_t * parent)
{
    ui_page_3_widget_76 = lv_btn_create(parent);
    lv_obj_set_pos(ui_page_3_widget_76, 696, 386);
    lv_obj_set_size(ui_page_3_widget_76, 140, 46);
    lv_obj_add_event_cb(ui_page_3_widget_76, ui_page_3_widget_76_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * label = lv_label_create(ui_page_3_widget_76);
    lv_label_set_text(label, ui_texts_get("t_33a0be67"));
    lv_obj_center(label);
    lv_obj_set_style_bg_color(ui_page_3_widget_76, lv_color_hex(0x3A1F26), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_76, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_76, lv_color_hex(0xF87171), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_76, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_76, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_76, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_76, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_76, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_76, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: button "ui_page_3_widget_77"
// generated for esp32p4

static void ui_page_3_widget_77_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG_USER("ui_page_3_widget_77 pressed");
}

lv_obj_t * ui_page_3_widget_77;

void create_ui_page_3_widget_77(lv_obj_t * parent)
{
    ui_page_3_widget_77 = lv_btn_create(parent);
    lv_obj_set_pos(ui_page_3_widget_77, 848, 386);
    lv_obj_set_size(ui_page_3_widget_77, 140, 46);
    lv_obj_add_event_cb(ui_page_3_widget_77, ui_page_3_widget_77_event_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * label = lv_label_create(ui_page_3_widget_77);
    lv_label_set_text(label, ui_texts_get("t_5dcb083c"));
    lv_obj_center(label);
    lv_obj_set_style_bg_color(ui_page_3_widget_77, lv_color_hex(0x1E293B), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_77, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_77, lv_color_hex(0xE6EDF3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_77, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_77, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_77, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_77, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_77, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_77, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_3_widget_78"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_78;

void create_ui_page_3_widget_78(lv_obj_t * parent)
{
    ui_page_3_widget_78 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_3_widget_78, 20, 530);
    lv_obj_set_size(ui_page_3_widget_78, 984, 46);
    lv_label_set_text(ui_page_3_widget_78, ui_texts_get("t_2bd71402"));
    lv_obj_set_style_bg_color(ui_page_3_widget_78, lv_color_hex(0x0F172A), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_page_3_widget_78, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_78, lv_color_hex(0x8B98A9), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_78, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_78, &lv_font_default_16, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_78, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_78, 1, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_page_3_widget_78, lv_color_hex(0x263142), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_page_3_widget_78, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_78, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_78, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_78, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// widget: label "ui_page_3_widget_79"
// generated for esp32p4

lv_obj_t * ui_page_3_widget_79;

void create_ui_page_3_widget_79(lv_obj_t * parent)
{
    ui_page_3_widget_79 = lv_label_create(parent);
    lv_obj_set_pos(ui_page_3_widget_79, 954, 578);
    lv_obj_set_size(ui_page_3_widget_79, 66, 20);
    lv_label_set_text(ui_page_3_widget_79, ui_texts_get("t_9f5317c6"));
    lv_obj_set_style_bg_opa(ui_page_3_widget_79, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui_page_3_widget_79, lv_color_hex(0x8A93B0), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui_page_3_widget_79, 110, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_page_3_widget_79, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_page_3_widget_79, &lv_font_default_12, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_page_3_widget_79, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_page_3_widget_79, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(ui_page_3_widget_79, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui_page_3_widget_79, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui_page_3_widget_79, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

static void ui_page_3_swipe(lv_event_t * e)
{
    lv_dir_t _d = lv_indev_get_gesture_dir(lv_indev_active());
    if(_d & LV_DIR_LEFT) ui_nav_load_anim(ui_page_4_create(), LV_SCR_LOAD_ANIM_MOVE_LEFT, 260, 0);
    else if(_d & LV_DIR_RIGHT) ui_nav_load_anim(ui_page_2_create(), LV_SCR_LOAD_ANIM_MOVE_RIGHT, 260, 0);
}

// create page 'ui_page_3' widgets

lv_obj_t * ui_page_3_create(void)
{
    /* Re-entry guard: every call allocates a fresh screen, so a
     * previously leaked instance of this page must die here. But three
     * roles are referenced by LVGL's private display state and must be
     * REUSED, never deleted: the pending scr_to_load, the active screen
     * (lv_obj_delete NULLs disp->act_scr -> refr crash), and prev_scr
     * (the screen a running animation just left). */
    if(ui_page_3 && ui_page_3 == ui_pending_screen()) return ui_page_3;
#if LVGL_VERSION_MAJOR >= 9
    if(ui_page_3 && ui_page_3 == lv_screen_active()) return ui_page_3;
    if(ui_page_3 && ui_page_3 == lv_display_get_screen_prev(lv_obj_get_display(ui_page_3))) return ui_page_3;
    if(ui_page_3) { lv_obj_delete(ui_page_3); ui_page_3 = NULL; }
#else
    if(ui_page_3 && ui_page_3 == lv_scr_act()) return ui_page_3;
    if(ui_page_3 && ui_page_3 == lv_disp_get_scr_prev(lv_obj_get_disp(ui_page_3))) return ui_page_3;
    if(ui_page_3) { lv_obj_del(ui_page_3); ui_page_3 = NULL; }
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

    create_ui_page_3_widget_49(screen);
    ui_alive_track(ui_page_3_widget_49);
    ui_wreg_apply(ui_page_3_widget_49, "ui_page_3_widget_49");
    lv_obj_add_event_cb(ui_page_3_widget_49, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_49);
    create_ui_page_3_widget_50(screen);
    ui_alive_track(ui_page_3_widget_50);
    ui_wreg_apply(ui_page_3_widget_50, "ui_page_3_widget_50");
    lv_obj_add_event_cb(ui_page_3_widget_50, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_50);
    create_ui_page_3_widget_51(screen);
    ui_alive_track(ui_page_3_widget_51);
    ui_wreg_apply(ui_page_3_widget_51, "ui_page_3_widget_51");
    lv_obj_add_event_cb(ui_page_3_widget_51, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_51);
    create_ui_page_3_widget_52(screen);
    ui_alive_track(ui_page_3_widget_52);
    ui_wreg_apply(ui_page_3_widget_52, "ui_page_3_widget_52");
    lv_obj_add_event_cb(ui_page_3_widget_52, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_52);
    create_ui_page_3_widget_53(screen);
    ui_alive_track(ui_page_3_widget_53);
    ui_wreg_apply(ui_page_3_widget_53, "ui_page_3_widget_53");
    lv_obj_add_event_cb(ui_page_3_widget_53, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_53);
    create_ui_page_3_widget_54(screen);
    ui_alive_track(ui_page_3_widget_54);
    ui_wreg_apply(ui_page_3_widget_54, "ui_page_3_widget_54");
    lv_obj_add_event_cb(ui_page_3_widget_54, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_54);
    create_ui_page_3_widget_55(screen);
    ui_alive_track(ui_page_3_widget_55);
    ui_wreg_apply(ui_page_3_widget_55, "ui_page_3_widget_55");
    lv_obj_add_event_cb(ui_page_3_widget_55, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_55);
    create_ui_page_3_widget_56(screen);
    ui_alive_track(ui_page_3_widget_56);
    ui_wreg_apply(ui_page_3_widget_56, "ui_page_3_widget_56");
    lv_obj_add_event_cb(ui_page_3_widget_56, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_56);
    lv_obj_add_event_cb(ui_page_3_widget_56, ui_wreg_sync_cb, LV_EVENT_VALUE_CHANGED, "ui_page_3_widget_56");
    create_ui_page_3_widget_57(screen);
    ui_alive_track(ui_page_3_widget_57);
    ui_wreg_apply(ui_page_3_widget_57, "ui_page_3_widget_57");
    lv_obj_add_event_cb(ui_page_3_widget_57, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_57);
    create_ui_page_3_widget_58(screen);
    ui_alive_track(ui_page_3_widget_58);
    ui_wreg_apply(ui_page_3_widget_58, "ui_page_3_widget_58");
    lv_obj_add_event_cb(ui_page_3_widget_58, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_58);
    create_ui_page_3_widget_59(screen);
    ui_alive_track(ui_page_3_widget_59);
    ui_wreg_apply(ui_page_3_widget_59, "ui_page_3_widget_59");
    lv_obj_add_event_cb(ui_page_3_widget_59, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_59);
    create_ui_page_3_widget_60(screen);
    ui_alive_track(ui_page_3_widget_60);
    ui_wreg_apply(ui_page_3_widget_60, "ui_page_3_widget_60");
    lv_obj_add_event_cb(ui_page_3_widget_60, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_60);
    create_ui_page_3_widget_61(screen);
    ui_alive_track(ui_page_3_widget_61);
    ui_wreg_apply(ui_page_3_widget_61, "ui_page_3_widget_61");
    lv_obj_add_event_cb(ui_page_3_widget_61, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_61);
    lv_obj_add_event_cb(ui_page_3_widget_61, ui_wreg_sync_cb, LV_EVENT_VALUE_CHANGED, "ui_page_3_widget_61");
    create_ui_page_3_widget_62(screen);
    ui_alive_track(ui_page_3_widget_62);
    ui_wreg_apply(ui_page_3_widget_62, "ui_page_3_widget_62");
    lv_obj_add_event_cb(ui_page_3_widget_62, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_62);
    create_ui_page_3_widget_63(screen);
    ui_alive_track(ui_page_3_widget_63);
    ui_wreg_apply(ui_page_3_widget_63, "ui_page_3_widget_63");
    lv_obj_add_event_cb(ui_page_3_widget_63, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_63);
    lv_obj_add_event_cb(ui_page_3_widget_63, ui_wreg_sync_cb, LV_EVENT_VALUE_CHANGED, "ui_page_3_widget_63");
    create_ui_page_3_widget_64(screen);
    ui_alive_track(ui_page_3_widget_64);
    ui_wreg_apply(ui_page_3_widget_64, "ui_page_3_widget_64");
    lv_obj_add_event_cb(ui_page_3_widget_64, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_64);
    create_ui_page_3_widget_65(screen);
    ui_alive_track(ui_page_3_widget_65);
    ui_wreg_apply(ui_page_3_widget_65, "ui_page_3_widget_65");
    lv_obj_add_event_cb(ui_page_3_widget_65, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_65);
    create_ui_page_3_widget_66(screen);
    ui_alive_track(ui_page_3_widget_66);
    ui_wreg_apply(ui_page_3_widget_66, "ui_page_3_widget_66");
    lv_obj_add_event_cb(ui_page_3_widget_66, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_66);
    create_ui_page_3_widget_67(screen);
    ui_alive_track(ui_page_3_widget_67);
    ui_wreg_apply(ui_page_3_widget_67, "ui_page_3_widget_67");
    lv_obj_add_event_cb(ui_page_3_widget_67, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_67);
    create_ui_page_3_widget_68(screen);
    ui_alive_track(ui_page_3_widget_68);
    ui_wreg_apply(ui_page_3_widget_68, "ui_page_3_widget_68");
    lv_obj_add_event_cb(ui_page_3_widget_68, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_68);
    create_ui_page_3_widget_69(screen);
    ui_alive_track(ui_page_3_widget_69);
    ui_wreg_apply(ui_page_3_widget_69, "ui_page_3_widget_69");
    lv_obj_add_event_cb(ui_page_3_widget_69, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_69);
    create_ui_page_3_widget_70(screen);
    ui_alive_track(ui_page_3_widget_70);
    ui_wreg_apply(ui_page_3_widget_70, "ui_page_3_widget_70");
    lv_obj_add_event_cb(ui_page_3_widget_70, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_70);
    lv_obj_add_event_cb(ui_page_3_widget_70, ui_wreg_sync_cb, LV_EVENT_VALUE_CHANGED, "ui_page_3_widget_70");
    create_ui_page_3_widget_71(screen);
    ui_alive_track(ui_page_3_widget_71);
    ui_wreg_apply(ui_page_3_widget_71, "ui_page_3_widget_71");
    lv_obj_add_event_cb(ui_page_3_widget_71, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_71);
    create_ui_page_3_widget_72(screen);
    ui_alive_track(ui_page_3_widget_72);
    ui_wreg_apply(ui_page_3_widget_72, "ui_page_3_widget_72");
    lv_obj_add_event_cb(ui_page_3_widget_72, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_72);
    create_ui_page_3_widget_73(screen);
    ui_alive_track(ui_page_3_widget_73);
    ui_wreg_apply(ui_page_3_widget_73, "ui_page_3_widget_73");
    lv_obj_add_event_cb(ui_page_3_widget_73, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_73);
    create_ui_page_3_widget_74(screen);
    ui_alive_track(ui_page_3_widget_74);
    ui_wreg_apply(ui_page_3_widget_74, "ui_page_3_widget_74");
    lv_obj_add_event_cb(ui_page_3_widget_74, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_74);
    create_ui_page_3_widget_75(screen);
    ui_alive_track(ui_page_3_widget_75);
    ui_wreg_apply(ui_page_3_widget_75, "ui_page_3_widget_75");
    lv_obj_add_event_cb(ui_page_3_widget_75, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_75);
    create_ui_page_3_widget_76(screen);
    ui_alive_track(ui_page_3_widget_76);
    ui_wreg_apply(ui_page_3_widget_76, "ui_page_3_widget_76");
    lv_obj_add_event_cb(ui_page_3_widget_76, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_76);
    create_ui_page_3_widget_77(screen);
    ui_alive_track(ui_page_3_widget_77);
    ui_wreg_apply(ui_page_3_widget_77, "ui_page_3_widget_77");
    lv_obj_add_event_cb(ui_page_3_widget_77, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_77);
    create_ui_page_3_widget_78(screen);
    ui_alive_track(ui_page_3_widget_78);
    ui_wreg_apply(ui_page_3_widget_78, "ui_page_3_widget_78");
    lv_obj_add_event_cb(ui_page_3_widget_78, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_78);
    create_ui_page_3_widget_79(screen);
    ui_alive_track(ui_page_3_widget_79);
    ui_wreg_apply(ui_page_3_widget_79, "ui_page_3_widget_79");
    lv_obj_add_event_cb(ui_page_3_widget_79, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3_widget_79);

    // event bindings
    lv_obj_add_event_cb(ui_page_3_widget_56, on_widget_56_value_changed, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_flag(ui_page_3_widget_57, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_page_3_widget_57, on_widget_57_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(ui_page_3_widget_63, on_widget_63_value_changed, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_event_cb(ui_page_3_widget_70, on_widget_70_value_changed, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_add_flag(ui_page_3_widget_71, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_page_3_widget_71, on_widget_71_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(ui_page_3_widget_75, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_page_3_widget_75, on_widget_75_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(ui_page_3_widget_76, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_page_3_widget_76, on_widget_76_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_flag(ui_page_3_widget_77, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_page_3_widget_77, on_widget_77_clicked, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(screen, ui_page_3_swipe, LV_EVENT_GESTURE, NULL);
    ui_alive_track(screen);
    lv_obj_add_event_cb(screen, ui_obj_ref_deleted, LV_EVENT_DELETE, &ui_page_3);
    /* Page destructor: release page-scoped resources when the page
     * unloads (a kept-alive prev_scr must stop its timers too) and
     * again on final delete — release is idempotent. */
    lv_obj_add_event_cb(screen, ui_page_teardown, LV_EVENT_SCREEN_UNLOAD_START, NULL);
    lv_obj_add_event_cb(screen, ui_page_teardown, LV_EVENT_DELETE, NULL);

    ui_page_3 = screen;

    return screen;
}

// load this page as the active screen
void ui_page_3_screen_init(void)
{
    ui_nav_load(ui_page_3_create());
}
