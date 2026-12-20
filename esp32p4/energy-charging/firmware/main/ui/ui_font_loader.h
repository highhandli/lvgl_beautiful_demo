/* ui_font_loader.h - simulator helper: load .bin fonts at runtime.
 * generated UI runtime file. */
#ifndef UI_FONT_LOADER_H
#define UI_FONT_LOADER_H

#include "lvgl.h"

const lv_font_t * ui_load_font_file(const char * path);
/* Simulator text comes from Windows system fonts via the built-in TTF
 * decoder — no .bin font packs are shipped with the simulator. `size` is
 * pixel height; falls back to the LVGL default font when unavailable. */
const lv_font_t * ui_load_sys_font(int size);
/* Preload every listed font in parallel (Win32 worker threads) so the first
 * page switch does not stall on multi-megabyte .bin parsing. Call once after
 * lv_init(); safe to call with count == 0. */
void ui_fonts_preload(const char * const * paths, int count);

#endif /* UI_FONT_LOADER_H */
