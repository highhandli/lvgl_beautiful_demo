/* ui_texts_loader.h - runtime local text lookup.
 * generated UI runtime file. */
#ifndef UI_TEXTS_LOADER_H
#define UI_TEXTS_LOADER_H

#include <stddef.h>
#include "lvgl.h"

const char * ui_texts_get(const char * key);
void ui_texts_reset_cache(void);
/* Join "
"-separated lookups into buf — options/items lists ride the same
 * table so their literals never have to cross the wire. */
void ui_texts_join(char * buf, size_t buf_sz, ...);
/* Fill a table widget's cells from "
"-row / "	"-or-","-cell text. */
void ui_table_fill(lv_obj_t * table, const char * text);

#endif /* UI_TEXTS_LOADER_H */
