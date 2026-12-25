/* ui_event_helpers.h - runtime helpers for event scripts. */
#ifndef UI_EVENT_HELPERS_H
#define UI_EVENT_HELPERS_H

#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

void ui_toast(const char * msg);
void ui_snackbar(const char * msg);
void ui_animate_x(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur);
void ui_animate_y(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur);
void ui_animate_width(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur);
void ui_animate_height(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur);
void ui_animate_opa(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur);
void ui_animate_rot(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur);
void ui_animate_arc_value(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur);
void ui_animate_bar_value(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur);
void ui_animate_slider_value(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur);
void ui_animate_spinbox_value(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur);
void ui_spin(lv_obj_t * obj, uint32_t period_ms);
void ui_spin_stop(lv_obj_t * obj);
void ui_every(uint32_t ms, lv_timer_cb_t cb);
void ui_cancel(lv_timer_cb_t cb);
/* Screen teardown: cancels every ui.every() timer the dying page armed.
 * Called from the screen's LV_EVENT_DELETE — page-scoped "destructor". */
void ui_timers_release(lv_obj_t * screen);
void ui_page_teardown(lv_event_t * e);

/* Live-widget registry: ui_obj_alive() is the generator's validity check —
 * NULL + unregistered/freed handles return 0 without touching LVGL. */
void ui_alive_track(lv_obj_t * obj);
void ui_alive_drop(lv_obj_t * obj);
int  ui_obj_alive(lv_obj_t * obj);

/* Safe wrappers: NULL/stale handle -> no-op; typed ops verify LVGL class. */
void ui_safe_add_state(lv_obj_t * obj, uint32_t st);
void ui_safe_remove_state(lv_obj_t * obj, uint32_t st);
void ui_safe_set_state(lv_obj_t * obj, uint32_t st, int on);
int  ui_safe_has_state(lv_obj_t * obj, uint32_t st);
void ui_safe_add_flag(lv_obj_t * obj, uint32_t f);
void ui_safe_clear_flag(lv_obj_t * obj, uint32_t f);
void ui_safe_set_value(lv_obj_t * obj, int32_t v);
int32_t ui_safe_get_value(lv_obj_t * obj);
void ui_safe_set_selected(lv_obj_t * obj, int32_t idx);
int32_t ui_safe_get_selected(lv_obj_t * obj);
void ui_safe_textarea_set_text(lv_obj_t * obj, const char * s);
void ui_safe_textarea_set_text_fmt(lv_obj_t * obj, const char * fmt, ...);
const char * ui_safe_textarea_get_text(lv_obj_t * obj);
void ui_safe_set_image(lv_obj_t * obj, const void * src);
void ui_safe_set_pivot(lv_obj_t * obj);

void ui_widget_set_text(lv_obj_t * obj, const char * s);
void ui_widget_set_text_fmt(lv_obj_t * obj, const char * fmt, ...);
const char * ui_widget_get_text(lv_obj_t * obj);
void ui_widget_set_bg_color(lv_obj_t * obj, const char * hex);
void ui_widget_set_text_color(lv_obj_t * obj, const char * hex);
void ui_widget_set_border_color(lv_obj_t * obj, const char * hex);
void ui_widget_set_border_width(lv_obj_t * obj, int32_t width);

/* Cross-page device state registry — see ui_event_helpers.c. */
void ui_devreg_set(const char * id, int state);
int ui_devreg_get(const char * id, int fallback);

/* Cross-page widget property registry — writes land in the registry even
 * when the target object is dead; creation re-applies via ui_wreg_apply. */
void ui_wreg_set_text(const char * id, lv_obj_t * obj, const char * txt);
void ui_wreg_set_text_fmt(const char * id, lv_obj_t * obj, const char * fmt, ...);
void ui_wreg_set_value(const char * id, lv_obj_t * obj, int32_t v);
void ui_wreg_set_selected(const char * id, lv_obj_t * obj, int32_t idx);
void ui_wreg_set_checked(const char * id, lv_obj_t * obj, int on);
void ui_wreg_apply(lv_obj_t * obj, const char * id);
void ui_wreg_sync_cb(lv_event_t * e);

/* Navigation: load a freshly created screen and free the replaced one. */
void ui_nav_load(lv_obj_t * new_screen);
void ui_nav_load_anim(lv_obj_t * new_screen, uint32_t anim, uint32_t time_ms, uint32_t delay_ms);
/* The screen a lv_screen_load_anim is currently flying in — page create
 * guards must reuse it (LVGL would dereference it otherwise). */
lv_obj_t * ui_pending_screen(void);

/* Textarea focus callback — generated for every textarea widget: opens the
 * shared on-screen keyboard bound to the focused text area. */
void ui_ta_focus_cb(lv_event_t * e);

#ifdef __cplusplus
}
#endif

#endif /* UI_EVENT_HELPERS_H */
