/* ui_ai.h - generated UI runtime file.
 * Aggregates all generated pages and declares the UI entry points. */
#ifndef UI_AI_H
#define UI_AI_H

#include "lvgl.h"
#include "ui_image_loader.h"
#include "ui_texts_loader.h"
#include "ui_event_helpers.h"
#include "custom/custom.h"
#include "driver/gpio.h"
#include "esp_log.h"

LV_FONT_DECLARE(lv_font_default_8);
LV_FONT_DECLARE(lv_font_default_10);
LV_FONT_DECLARE(lv_font_default_12);
LV_FONT_DECLARE(lv_font_default_14);
LV_FONT_DECLARE(lv_font_default_16);
LV_FONT_DECLARE(lv_font_default_18);
LV_FONT_DECLARE(lv_font_default_24);

#define PROJECT_NAME "lvgl_project_demo"
#define TARGET_CHIP "esp32"
#define TARGET_FAMILY "esp32"

#include "ui_page_1.h"
#include "ui_page_2.h"
#include "ui_page_3.h"
#include "ui_page_4.h"

/* global handles: page screens + every widget, defined in each page .c.
 * User code (e.g. custom/) can reference them after ui_init(). */
extern lv_obj_t * ui_page_1;
extern lv_obj_t * ui_page_1_widget_1;
extern lv_obj_t * ui_page_1_widget_2;
extern lv_obj_t * ui_page_1_widget_3;
extern lv_obj_t * ui_page_1_widget_4;
extern lv_obj_t * ui_page_1_widget_5;
extern lv_obj_t * ui_page_1_widget_6;
extern lv_obj_t * ui_page_1_widget_7;
extern lv_obj_t * ui_page_1_widget_8;
extern lv_obj_t * ui_page_1_widget_9;
extern lv_obj_t * ui_page_1_widget_10;
extern lv_obj_t * ui_page_1_widget_11;
extern lv_obj_t * ui_page_1_widget_12;
extern lv_obj_t * ui_page_1_widget_13;
extern lv_obj_t * ui_page_1_widget_14;
extern lv_obj_t * ui_page_1_widget_15;
extern lv_obj_t * ui_page_1_widget_16;
extern lv_obj_t * ui_page_1_widget_17;
extern lv_obj_t * ui_page_1_widget_18;
extern lv_obj_t * ui_page_1_widget_19;
extern lv_obj_t * ui_page_1_widget_20;
extern lv_obj_t * ui_page_1_widget_21;
extern lv_obj_t * ui_page_1_widget_22;
extern lv_obj_t * ui_page_1_widget_23;
extern lv_obj_t * ui_page_1_widget_24;
extern lv_obj_t * ui_page_1_widget_25;
extern lv_obj_t * ui_page_1_widget_26;
extern lv_obj_t * ui_page_2;
extern lv_obj_t * ui_page_2_widget_27;
extern lv_obj_t * ui_page_2_widget_28;
extern lv_obj_t * ui_page_2_widget_29;
extern lv_obj_t * ui_page_2_widget_30;
extern lv_obj_t * ui_page_2_widget_31;
extern lv_obj_t * ui_page_2_widget_32;
extern lv_obj_t * ui_page_2_widget_33;
extern lv_obj_t * ui_page_2_widget_34;
extern lv_obj_t * ui_page_2_widget_35;
extern lv_obj_t * ui_page_2_widget_36;
extern lv_obj_t * ui_page_2_widget_37;
extern lv_obj_t * ui_page_2_widget_38;
extern lv_obj_t * ui_page_2_widget_39;
extern lv_obj_t * ui_page_2_widget_40;
extern lv_obj_t * ui_page_2_widget_41;
extern lv_obj_t * ui_page_2_widget_42;
extern lv_obj_t * ui_page_2_widget_43;
extern lv_obj_t * ui_page_2_widget_44;
extern lv_obj_t * ui_page_2_widget_45;
extern lv_obj_t * ui_page_2_widget_46;
extern lv_obj_t * ui_page_2_widget_47;
extern lv_obj_t * ui_page_2_widget_48;
extern lv_obj_t * ui_page_3;
extern lv_obj_t * ui_page_3_widget_49;
extern lv_obj_t * ui_page_3_widget_50;
extern lv_obj_t * ui_page_3_widget_51;
extern lv_obj_t * ui_page_3_widget_52;
extern lv_obj_t * ui_page_3_widget_53;
extern lv_obj_t * ui_page_3_widget_54;
extern lv_obj_t * ui_page_3_widget_55;
extern lv_obj_t * ui_page_3_widget_56;
extern lv_obj_t * ui_page_3_widget_57;
extern lv_obj_t * ui_page_3_widget_58;
extern lv_obj_t * ui_page_3_widget_59;
extern lv_obj_t * ui_page_3_widget_60;
extern lv_obj_t * ui_page_3_widget_61;
extern lv_obj_t * ui_page_3_widget_62;
extern lv_obj_t * ui_page_3_widget_63;
extern lv_obj_t * ui_page_3_widget_64;
extern lv_obj_t * ui_page_3_widget_65;
extern lv_obj_t * ui_page_3_widget_66;
extern lv_obj_t * ui_page_3_widget_67;
extern lv_obj_t * ui_page_3_widget_68;
extern lv_obj_t * ui_page_3_widget_69;
extern lv_obj_t * ui_page_3_widget_70;
extern lv_obj_t * ui_page_3_widget_71;
extern lv_obj_t * ui_page_3_widget_72;
extern lv_obj_t * ui_page_3_widget_73;
extern lv_obj_t * ui_page_3_widget_74;
extern lv_obj_t * ui_page_3_widget_75;
extern lv_obj_t * ui_page_3_widget_76;
extern lv_obj_t * ui_page_3_widget_77;
extern lv_obj_t * ui_page_3_widget_78;
extern lv_obj_t * ui_page_3_widget_79;
extern lv_obj_t * ui_page_4;
extern lv_obj_t * ui_page_4_widget_80;
extern lv_obj_t * ui_page_4_widget_81;
extern lv_obj_t * ui_page_4_widget_82;
extern lv_obj_t * ui_page_4_widget_83;
extern lv_obj_t * ui_page_4_widget_84;
extern lv_obj_t * ui_page_4_widget_85;
extern lv_obj_t * ui_page_4_widget_86;
extern lv_obj_t * ui_page_4_widget_87;
extern lv_obj_t * ui_page_4_widget_88;
extern lv_obj_t * ui_page_4_widget_89;
extern lv_obj_t * ui_page_4_widget_90;
extern lv_obj_t * ui_page_4_widget_91;
extern lv_obj_t * ui_page_4_widget_92;
extern lv_obj_t * ui_page_4_widget_93;
extern lv_obj_t * ui_page_4_widget_94;
extern lv_obj_t * ui_page_4_widget_95;
extern lv_obj_t * ui_page_4_widget_96;
extern lv_obj_t * ui_page_4_widget_97;
extern lv_obj_t * ui_page_4_widget_98;
extern lv_obj_t * ui_page_4_widget_99;
extern lv_obj_t * ui_page_4_widget_100;
extern lv_obj_t * ui_page_4_widget_101;
extern lv_obj_t * ui_page_4_widget_102;
extern lv_obj_t * ui_page_4_widget_103;
extern lv_obj_t * ui_page_4_widget_104;

void ui_init(void);
void ui_deinit(void);

#endif /* UI_AI_H */
