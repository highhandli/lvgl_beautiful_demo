/* ui_image_loader.h - simulator helper: load and fit local images at runtime.
 * generated UI runtime file. */
#ifndef UI_IMAGE_LOADER_H
#define UI_IMAGE_LOADER_H

#include "lvgl.h"

#if LVGL_VERSION_MAJOR < 9
typedef lv_img_dsc_t lv_image_dsc_t;
#endif

const lv_image_dsc_t * ui_load_image_file(const char * path, int32_t box_w, int32_t box_h, const char * align);

#endif /* UI_IMAGE_LOADER_H */
