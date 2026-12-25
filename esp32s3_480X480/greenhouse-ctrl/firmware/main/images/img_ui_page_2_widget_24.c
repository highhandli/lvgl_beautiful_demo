#include "lvgl.h"

#ifndef LV_ATTRIBUTE_MEM_ALIGN
#define LV_ATTRIBUTE_MEM_ALIGN
#endif
#ifndef LV_ATTRIBUTE_IMG_IMG_UI_PAGE_2_WIDGET_24
#define LV_ATTRIBUTE_IMG_IMG_UI_PAGE_2_WIDGET_24
#endif

static const LV_ATTRIBUTE_MEM_ALIGN LV_ATTRIBUTE_IMG_IMG_UI_PAGE_2_WIDGET_24 uint8_t img_ui_page_2_widget_24_map[] = {0x00, 0x00, 0x00};

const lv_img_dsc_t img_ui_page_2_widget_24 = {
    .header.always_zero = 0,
    .header.w = 1,
    .header.h = 1,
    .data_size = sizeof(img_ui_page_2_widget_24_map),
    .header.cf = LV_IMG_CF_TRUE_COLOR_ALPHA,
    .data = img_ui_page_2_widget_24_map,
};
