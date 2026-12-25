/* ui_event_helpers.c - runtime helpers for event scripts.
 * Auto-generated; declares ui_toast, ui_snackbar, and ui_animate_*. */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "ui_event_helpers.h"
#include "ui_font_loader.h"

/* LVGL 8 renames — this file is written against the LVGL 9 API spellings;
 * map the few names that differ so one source compiles on both majors. */
#if LVGL_VERSION_MAJOR < 9
#define lv_timer_delete        lv_timer_del
#define lv_obj_delete          lv_obj_del
#define lv_obj_remove_state    lv_obj_clear_state
#define lv_image_class         lv_img_class
#define lv_obj_get_child_count lv_obj_get_child_cnt
#define lv_anim_delete         lv_anim_del
#define lv_timer_set_user_data(t, ud) ((t)->user_data = (ud))
#endif

/* Persistent toast: ONE object reused for every ui_toast() — the dismiss
 * timer only HIDES it, never deletes it. Deleting an object inside a timer
 * callback repeatedly crashed on device (_lv_event_mark_deleted walking a
 * stale event frame). If the toast's screen dies, the DELETE cb poisons the
 * pending timer and clears the statics; a stale timer firing afterwards
 * can never pass the obj == s_toast_obj check. */
static lv_obj_t * s_toast_obj = NULL;
static lv_timer_t * s_toast_t = NULL;

static void ui_toast_fade(void * obj, int32_t v)
{
    lv_obj_set_style_opa(obj, (lv_opa_t)v, LV_PART_MAIN);
}

static void ui_toast_dismiss(lv_timer_t * t)
{
#if LVGL_VERSION_MAJOR >= 9
    lv_obj_t * obj = t ? (lv_obj_t *)lv_timer_get_user_data(t) : NULL;
#else
    lv_obj_t * obj = t ? (lv_obj_t *)t->user_data : NULL;
#endif
    if(t) lv_timer_delete(t);
    if(t == s_toast_t) s_toast_t = NULL;
    if(obj && obj == s_toast_obj) lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
}

static void ui_toast_cleanup(lv_event_t * e)
{
    LV_UNUSED(e);
    /* Toast dying with its screen: kill the pending dismiss timer and clear
     * the statics so the next ui_toast() creates a fresh one. */
    if(s_toast_t) {
        lv_timer_t * t = s_toast_t;
        s_toast_t = NULL;
        lv_timer_set_user_data(t, NULL);
        lv_timer_pause(t);
        lv_timer_delete(t);
    }
    s_toast_obj = NULL;
}

static void ui_toast_kill_timer(void)
{
    if(s_toast_t) {
        lv_timer_t * t = s_toast_t;
        s_toast_t = NULL;
        lv_timer_set_user_data(t, NULL);
        lv_timer_pause(t);
        lv_timer_delete(t);
    }
}

void ui_toast(const char * msg)
{
    if(!msg) return;
#if LVGL_VERSION_MAJOR >= 9
    lv_obj_t * scr = lv_screen_active();
#else
    lv_obj_t * scr = lv_scr_act();
#endif
    if(!scr) return;
    if(!s_toast_obj) {
        s_toast_obj = lv_obj_create(scr);
        if(!s_toast_obj) return;
        lv_obj_t * obj = s_toast_obj;
        lv_obj_set_size(obj, LV_SIZE_CONTENT, 40);
        lv_obj_set_style_min_width(obj, 160, 0);
        lv_obj_set_style_max_width(obj, 560, 0);
        lv_obj_set_style_bg_color(obj, lv_color_hex(0x333333), 0);
        lv_obj_set_style_pad_top(obj, 8, 0);
        lv_obj_set_style_pad_bottom(obj, 8, 0);
        lv_obj_set_style_pad_left(obj, 16, 0);
        lv_obj_set_style_pad_right(obj, 16, 0);
        lv_obj_set_style_border_width(obj, 0, 0);
        lv_obj_set_style_radius(obj, 8, 0);
        lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_t * label = lv_label_create(obj);
        /* Toast inherits whatever default font the target compiled in — on
         * CJK projects that default has no glyphs, so the message rendered
         * as black tofu blocks before anything readable appeared. Pin the
         * project's own font loader like every page label does. */
        {
            const lv_font_t * tf = ui_load_sys_font(14);
            if(tf) lv_obj_set_style_text_font(label, tf, 0);
        }
        /* The toast surface is always dark #333 — pin white text. Inheriting
         * the page theme made light-themed demos render dark-on-dark. */
        lv_obj_set_style_text_color(label, lv_color_hex(0xFFFFFF), 0);
        lv_obj_center(label);
        lv_obj_add_event_cb(obj, ui_toast_cleanup, LV_EVENT_DELETE, NULL);
    }
    else if(lv_obj_get_parent(s_toast_obj) != scr) {
        /* Screen switched without deleting the toast's old parent (leaked
         * screen path) — reparent so it shows on the visible screen. */
        lv_obj_set_parent(s_toast_obj, scr);
    }
    lv_obj_t * obj = s_toast_obj;
    lv_obj_align(obj, LV_ALIGN_BOTTOM_MID, 0, -84);
    lv_obj_t * label = lv_obj_get_child(obj, 0);
    if(label) lv_label_set_text(label, msg);
    lv_anim_delete(obj, ui_toast_fade);
    lv_obj_set_style_opa(obj, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_HIDDEN);
    /* fade-out + hide: hold 1.6s, fade 300ms, then hide */
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, obj);
    lv_anim_set_exec_cb(&a, ui_toast_fade);
    lv_anim_set_values(&a, LV_OPA_COVER, LV_OPA_TRANSP);
    lv_anim_set_time(&a, 300);
    lv_anim_set_delay(&a, 1600);
    lv_anim_start(&a);
    ui_toast_kill_timer();
    s_toast_t = lv_timer_create(ui_toast_dismiss, 2000, obj);
    if(s_toast_t) lv_timer_set_repeat_count(s_toast_t, 1);
}


/* Shared on-screen keyboard — created lazily on the focused textarea's
 * screen (bottom half), hidden on READY/CANCEL. The keyboard is a child of
 * the screen so it dies with it; the DELETE cb clears the static so a stale
 * pointer can never be reused. */
static lv_obj_t * s_kb = NULL;

static void ui_kb_hide(lv_event_t * e)
{
    (void)e;
    if(s_kb) lv_obj_add_flag(s_kb, LV_OBJ_FLAG_HIDDEN);
}

static void ui_kb_deleted(lv_event_t * e)
{
    if(lv_event_get_target(e) == s_kb) s_kb = NULL;
}

void ui_ta_focus_cb(lv_event_t * e)
{
#if LV_USE_KEYBOARD
    lv_obj_t * ta = (lv_obj_t *)lv_event_get_target(e);
    if(!ta || !ui_obj_alive(ta)) return;
    lv_obj_t * scr = lv_obj_get_screen(ta);
    if(!scr) return;
    if(s_kb && lv_obj_get_parent(s_kb) != scr)
        lv_obj_set_parent(s_kb, scr);
    if(!s_kb) {
        s_kb = lv_keyboard_create(scr);
        if(!s_kb) return;
        lv_obj_set_size(s_kb, LV_PCT(100), LV_PCT(50));
        lv_obj_align(s_kb, LV_ALIGN_BOTTOM_MID, 0, 0);
        lv_obj_add_event_cb(s_kb, ui_kb_hide, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(s_kb, ui_kb_hide, LV_EVENT_CANCEL, NULL);
        lv_obj_add_event_cb(s_kb, ui_kb_deleted, LV_EVENT_DELETE, NULL);
    }
    /* Spinbox is a textarea subclass — the keyboard binds to it directly,
     * but only digits make sense, so switch to the numeric map. */
#if LV_USE_SPINBOX
    if(lv_obj_check_type(ta, &lv_spinbox_class))
        lv_keyboard_set_mode(s_kb, LV_KEYBOARD_MODE_NUMBER);
    else
#endif
        lv_keyboard_set_mode(s_kb, LV_KEYBOARD_MODE_TEXT_LOWER);
    lv_keyboard_set_textarea(s_kb, ta);
    lv_obj_clear_flag(s_kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(s_kb);
    lv_obj_scroll_to_view(ta, LV_ANIM_ON);
#else
    (void)e;
#endif
}


/* Live-widget registry — replaces ui_obj_alive(), which walks the LVGL
 * display tree and proved unreliable on some ports (bk7258). Every generated
 * widget registers at create time and unregisters from its LV_EVENT_DELETE
 * callback (ui_obj_ref_deleted), so a stale global handle fails this check
 * deterministically without touching LVGL internals. */
#define UI_ALIVE_MAX 256
static lv_obj_t * s_alive[UI_ALIVE_MAX];
static int s_alive_n = 0;

void ui_alive_track(lv_obj_t * obj)
{
    if(!obj || s_alive_n >= UI_ALIVE_MAX) return;
    s_alive[s_alive_n++] = obj;
}

void ui_alive_drop(lv_obj_t * obj)
{
    int i;
    for(i = 0; i < s_alive_n; i++) {
        if(s_alive[i] != obj) continue;
        s_alive[i] = s_alive[--s_alive_n];
        return;
    }
}

int ui_obj_alive(lv_obj_t * obj)
{
    int i;
    if(!obj) return 0;
    for(i = 0; i < s_alive_n; i++)
        if(s_alive[i] == obj) return 1;
    return 0;
}

/* In-flight screen-load target. LVGL keeps the pending screen in a private
 * d->scr_to_load that lv_obj_delete() does NOT clear — freeing that screen
 * leaves a dangling pointer the next lv_screen_load_anim() dereferences
 * (ASan: heap-use-after-free in lv_obj_set_pos, triggered by rapid nav).
 * We mirror the pointer ourselves; the screen clears it on LOADED/DELETE. */
static lv_obj_t * s_pending_load = NULL;

static void ui_pending_load_ev(lv_event_t * e)
{
    if(lv_event_get_target(e) == (lv_obj_t *)s_pending_load)
        s_pending_load = NULL;
}

lv_obj_t * ui_pending_screen(void)
{
    return s_pending_load;
}

/* ui_safe_* — every generated object operation funnels through these. A
 * NULL or unregistered (freed) handle is a silent no-op; getters return
 * safe defaults; typed ops verify the LVGL class first, so a wrong-type or
 * stale call can never reach the lv_*_class extension block or pass NULL
 * into LVGL internals (lv_obj_update_layout(NULL) crashes in get_screen). */

void ui_safe_add_state(lv_obj_t * obj, uint32_t st)
{
    if(ui_obj_alive(obj)) lv_obj_add_state(obj, (lv_state_t)st);
}

void ui_safe_remove_state(lv_obj_t * obj, uint32_t st)
{
    if(ui_obj_alive(obj)) lv_obj_remove_state(obj, (lv_state_t)st);
}

void ui_safe_set_state(lv_obj_t * obj, uint32_t st, int on)
{
    if(!ui_obj_alive(obj)) return;
    if(on) lv_obj_add_state(obj, (lv_state_t)st);
    else   lv_obj_remove_state(obj, (lv_state_t)st);
}

int ui_safe_has_state(lv_obj_t * obj, uint32_t st)
{
    return ui_obj_alive(obj) && lv_obj_has_state(obj, (lv_state_t)st);
}

/* Cross-page device state registry — screens are deleted on navigate-away,
 * so a device_state write aimed at a widget living on another page used to
 * die silently inside the alive-guard: the gun you stopped on the terminals
 * page still glowed green back on the overview. The registry is keyed by
 * widget id; writes are unconditional, and device widgets restore from it
 * at creation time. */
#define UI_DEVREG_MAX 32
static struct { char id[44]; int state; } s_ui_devreg[UI_DEVREG_MAX];
static int s_ui_devreg_n = 0;

void ui_devreg_set(const char * id, int state)
{
    int i;
    if(!id) return;
    for(i = 0; i < s_ui_devreg_n; i++) {
        if(strcmp(s_ui_devreg[i].id, id) == 0) {
            s_ui_devreg[i].state = state;
            return;
        }
    }
    if(s_ui_devreg_n < UI_DEVREG_MAX) {
        strncpy(s_ui_devreg[s_ui_devreg_n].id, id, sizeof(s_ui_devreg[0].id) - 1);
        s_ui_devreg[s_ui_devreg_n].id[sizeof(s_ui_devreg[0].id) - 1] = '\0';
        s_ui_devreg[s_ui_devreg_n].state = state;
        s_ui_devreg_n++;
    }
}

int ui_devreg_get(const char * id, int fallback)
{
    int i;
    if(!id) return fallback;
    for(i = 0; i < s_ui_devreg_n; i++) {
        if(strcmp(s_ui_devreg[i].id, id) == 0) return s_ui_devreg[i].state;
    }
    return fallback;
}

/* Cross-page widget property registry — generalises the device registry to
 * plain widgets. set_text/set_value/checked writes aimed at a widget on a
 * destroyed page used to die inside the alive-guard: the overview summary
 * line ("2 guns charging") never followed the terminals-page interactions.
 * Writes are unconditional (registry first, live apply second); every widget
 * re-applies its overrides once at creation time via ui_wreg_apply().
 * Keyed by model id — mirrored widgets (same id on two pages) intentionally
 * share one slot, so mirrors stay consistent by construction. */
#define UI_WREG_MAX 64
#define UI_WREG_TEXT 96
typedef struct {
    char id[40];
    uint8_t has_text, has_value, has_checked, has_selected;
    int32_t value, checked, selected;
    char text[UI_WREG_TEXT];
} ui_wreg_t;
static ui_wreg_t s_ui_wreg[UI_WREG_MAX];
static int s_ui_wreg_n = 0;

static ui_wreg_t * ui_wreg_find(const char * id)
{
    int i;
    if(!id) return 0;
    for(i = 0; i < s_ui_wreg_n; i++) {
        if(strcmp(s_ui_wreg[i].id, id) == 0) return &s_ui_wreg[i];
    }
    return 0;
}

static ui_wreg_t * ui_wreg_slot(const char * id)
{
    ui_wreg_t * s = ui_wreg_find(id);
    if(s) return s;
    if(!id || !id[0] || s_ui_wreg_n >= UI_WREG_MAX) return 0;
    s = &s_ui_wreg[s_ui_wreg_n++];
    memset(s, 0, sizeof(*s));
    strncpy(s->id, id, sizeof(s->id) - 1);
    s->id[sizeof(s->id) - 1] = '\0';
    return s;
}

void ui_wreg_set_text(const char * id, lv_obj_t * obj, const char * txt)
{
    ui_wreg_t * s = ui_wreg_slot(id);
    if(s) {
        strncpy(s->text, txt ? txt : "", UI_WREG_TEXT - 1);
        s->text[UI_WREG_TEXT - 1] = '\0';
        s->has_text = 1;
    }
    if(obj && ui_obj_alive(obj) && lv_obj_check_type(obj, &lv_textarea_class))
        lv_textarea_set_text(obj, txt ? txt : "");
    else
        ui_widget_set_text(obj, txt);
}

void ui_wreg_set_text_fmt(const char * id, lv_obj_t * obj, const char * fmt, ...)
{
    char buf[UI_WREG_TEXT];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt ? fmt : "", ap);
    va_end(ap);
    buf[sizeof(buf) - 1] = '\0';
    ui_wreg_set_text(id, obj, buf);
}

void ui_wreg_set_value(const char * id, lv_obj_t * obj, int32_t v)
{
    ui_wreg_t * s = ui_wreg_slot(id);
    if(s) { s->value = v; s->has_value = 1; }
    ui_safe_set_value(obj, v);
}

void ui_wreg_set_selected(const char * id, lv_obj_t * obj, int32_t idx)
{
    ui_wreg_t * s = ui_wreg_slot(id);
    if(s) { s->selected = idx; s->has_selected = 1; }
    ui_safe_set_selected(obj, idx);
}

void ui_wreg_set_checked(const char * id, lv_obj_t * obj, int on)
{
    ui_wreg_t * s = ui_wreg_slot(id);
    if(s) { s->checked = on ? 1 : 0; s->has_checked = 1; }
    ui_safe_set_state(obj, LV_STATE_CHECKED, on);
}

void ui_wreg_apply(lv_obj_t * obj, const char * id)
{
    ui_wreg_t * s = ui_wreg_find(id);
    if(!s || !obj) return;
    if(s->has_text) {
        if(lv_obj_check_type(obj, &lv_textarea_class)) lv_textarea_set_text(obj, s->text);
        else ui_widget_set_text(obj, s->text);
    }
    if(s->has_value) ui_safe_set_value(obj, s->value);
    if(s->has_selected) ui_safe_set_selected(obj, s->selected);
    if(s->has_checked) ui_safe_set_state(obj, LV_STATE_CHECKED, s->checked != 0);
}

/* Intrinsic-state capture: a control the USER operates never passes through
 * lua (the knob position / checked flip is intrinsic), so nothing recorded
 * it — after page recreation the control visually reverted to the model
 * default while everything it drives kept the new values (slider knob at
 * 70% next to a restored "54 kW" text). Bound to VALUE_CHANGED on every
 * value-carrying control at creation; writes the slot directly (no live
 * apply — the control IS the live source). user_data = the registry key
 * string literal. */
void ui_wreg_sync_cb(lv_event_t * e)
{
    const char * id = (const char *)lv_event_get_user_data(e);
    lv_obj_t * t = lv_event_get_target(e);
    ui_wreg_t * s = ui_wreg_slot(id);
    if(!s || !t) return;
    if(lv_obj_check_type(t, &lv_switch_class) || lv_obj_check_type(t, &lv_checkbox_class)) {
        s->checked = lv_obj_has_state(t, LV_STATE_CHECKED) ? 1 : 0;
        s->has_checked = 1;
    }
    else if(lv_obj_check_type(t, &lv_slider_class)) { s->value = lv_slider_get_value(t); s->has_value = 1; }
    else if(lv_obj_check_type(t, &lv_arc_class)) { s->value = lv_arc_get_value(t); s->has_value = 1; }
    else if(lv_obj_check_type(t, &lv_spinbox_class)) { s->value = lv_spinbox_get_value(t); s->has_value = 1; }
    else if(lv_obj_check_type(t, &lv_dropdown_class)) { s->selected = (int32_t)lv_dropdown_get_selected(t); s->has_selected = 1; }
    else if(lv_obj_check_type(t, &lv_roller_class)) { s->selected = (int32_t)lv_roller_get_selected(t); s->has_selected = 1; }
}

void ui_safe_add_flag(lv_obj_t * obj, uint32_t f)
{
    if(ui_obj_alive(obj)) lv_obj_add_flag(obj, (lv_obj_flag_t)f);
}

void ui_safe_clear_flag(lv_obj_t * obj, uint32_t f)
{
    if(ui_obj_alive(obj)) lv_obj_clear_flag(obj, (lv_obj_flag_t)f);
}

void ui_safe_set_value(lv_obj_t * obj, int32_t v)
{
    if(!ui_obj_alive(obj)) return;
    if(lv_obj_check_type(obj, &lv_slider_class))      lv_slider_set_value(obj, v, LV_ANIM_OFF);
    else if(lv_obj_check_type(obj, &lv_bar_class))    lv_bar_set_value(obj, v, LV_ANIM_OFF);
    else if(lv_obj_check_type(obj, &lv_arc_class))    lv_arc_set_value(obj, v);
    else if(lv_obj_check_type(obj, &lv_spinbox_class)) lv_spinbox_set_value(obj, v);
}

int32_t ui_safe_get_value(lv_obj_t * obj)
{
    if(!ui_obj_alive(obj)) return 0;
    if(lv_obj_check_type(obj, &lv_slider_class))      return lv_slider_get_value(obj);
    if(lv_obj_check_type(obj, &lv_bar_class))         return lv_bar_get_value(obj);
    if(lv_obj_check_type(obj, &lv_arc_class))         return lv_arc_get_value(obj);
    if(lv_obj_check_type(obj, &lv_spinbox_class))     return lv_spinbox_get_value(obj);
    return 0;
}

void ui_safe_set_selected(lv_obj_t * obj, int32_t idx)
{
    if(!ui_obj_alive(obj)) return;
    if(lv_obj_check_type(obj, &lv_dropdown_class))    lv_dropdown_set_selected(obj, idx);
    else if(lv_obj_check_type(obj, &lv_roller_class)) lv_roller_set_selected(obj, idx, LV_ANIM_OFF);
}

int32_t ui_safe_get_selected(lv_obj_t * obj)
{
    if(!ui_obj_alive(obj)) return 0;
    if(lv_obj_check_type(obj, &lv_dropdown_class))    return (int32_t)lv_dropdown_get_selected(obj);
    if(lv_obj_check_type(obj, &lv_roller_class))      return (int32_t)lv_roller_get_selected(obj);
    return 0;
}

void ui_safe_textarea_set_text(lv_obj_t * obj, const char * s)
{
    if(ui_obj_alive(obj) && lv_obj_check_type(obj, &lv_textarea_class))
        lv_textarea_set_text(obj, s ? s : "");
}

void ui_safe_textarea_set_text_fmt(lv_obj_t * obj, const char * fmt, ...)
{
    char buf[192];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt ? fmt : "", ap);
    va_end(ap);
    ui_safe_textarea_set_text(obj, buf);
}

const char * ui_safe_textarea_get_text(lv_obj_t * obj)
{
    if(ui_obj_alive(obj) && lv_obj_check_type(obj, &lv_textarea_class))
        return lv_textarea_get_text(obj);
    return "";
}

void ui_safe_set_image(lv_obj_t * obj, const void * src)
{
    if(!ui_obj_alive(obj) || !src) return;
    if(!lv_obj_check_type(obj, &lv_image_class)) return;
#if LVGL_VERSION_MAJOR >= 9
    lv_image_set_src(obj, src);
#else
    lv_img_set_src(obj, src);
#endif
}

void ui_safe_set_pivot(lv_obj_t * obj)
{
    if(!ui_obj_alive(obj)) return;
#if LVGL_VERSION_MAJOR >= 9
    lv_image_set_pivot(obj, lv_obj_get_width(obj) / 2, lv_obj_get_height(obj) / 2);
#else
    lv_img_set_pivot(obj, lv_obj_get_width(obj) / 2, lv_obj_get_height(obj) / 2);
#endif
}

/* ui.set_text on a non-label object used to hard-crash: lv_label_set_text()
 * reads the lv_label_t ext struct past the 64-byte lv_obj_t block
 * (ASan: heap-buffer-overflow, sensor_status badge on Detail page).
 * Route through type-check + label-child scan instead. */
void ui_widget_set_text(lv_obj_t * obj, const char * s)
{
    /* Screen transitions asynchronously delete old page trees. Reject stale
     * cross-page global handles before any LVGL object dereference. */
    if(!obj || !ui_obj_alive(obj)) return;
    if(!s) s = "";
    if(lv_obj_check_type(obj, &lv_label_class)) {
        lv_label_set_text(obj, s);
        return;
    }
    uint32_t n = lv_obj_get_child_count(obj);
    for(uint32_t i = 0; i < n; i++) {
        lv_obj_t * ch = lv_obj_get_child(obj, (int32_t)i);
        if(ch && lv_obj_check_type(ch, &lv_label_class)) {
            lv_label_set_text(ch, s);
            return;
        }
    }
}

void ui_widget_set_text_fmt(lv_obj_t * obj, const char * fmt, ...)
{
    char buf[192];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt ? fmt : "", ap);
    va_end(ap);
    ui_widget_set_text(obj, buf);
}

const char * ui_widget_get_text(lv_obj_t * obj)
{
    if(!obj || !ui_obj_alive(obj)) return "";
    if(lv_obj_check_type(obj, &lv_label_class)) return lv_label_get_text(obj);
    uint32_t n = lv_obj_get_child_count(obj);
    for(uint32_t i = 0; i < n; i++) {
        lv_obj_t * ch = lv_obj_get_child(obj, (int32_t)i);
        if(ch && lv_obj_check_type(ch, &lv_label_class)) return lv_label_get_text(ch);
    }
    return "";
}

static int ui_hex_digit(char c)
{
    if(c >= '0' && c <= '9') return c - '0';
    if(c >= 'a' && c <= 'f') return c - 'a' + 10;
    if(c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static lv_color_t ui_color_from_hex(const char * s)
{
    if(!s) return lv_color_hex(0);
    if(s[0] == '#') s++;
    uint32_t v = 0;
    for(int i = 0; i < 6; i++) {
        int d = ui_hex_digit(s[i]);
        if(d < 0) return lv_color_hex(0);
        v = (v << 4) | (uint32_t)d;
    }
    return lv_color_hex(v);
}

void ui_widget_set_bg_color(lv_obj_t * obj, const char * hex)
{
    if(!obj || !ui_obj_alive(obj)) return;
    lv_obj_set_style_bg_color(obj, ui_color_from_hex(hex), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
}

static void ui_text_color_deep(lv_obj_t * obj, lv_color_t color)
{
    if(!obj) return;
    lv_obj_set_style_text_color(obj, color, LV_PART_MAIN | LV_STATE_DEFAULT);
    uint32_t n = lv_obj_get_child_count(obj);
    for(uint32_t i = 0; i < n; i++)
        ui_text_color_deep(lv_obj_get_child(obj, (int32_t)i), color);
}

void ui_widget_set_text_color(lv_obj_t * obj, const char * hex)
{
    if(!obj || !ui_obj_alive(obj)) return;
    ui_text_color_deep(obj, ui_color_from_hex(hex));
}

void ui_widget_set_border_color(lv_obj_t * obj, const char * hex)
{
    if(!obj || !ui_obj_alive(obj)) return;
    lv_obj_set_style_border_color(obj, ui_color_from_hex(hex), LV_PART_MAIN | LV_STATE_DEFAULT);
}

void ui_widget_set_border_width(lv_obj_t * obj, int32_t width)
{
    if(!obj || !ui_obj_alive(obj)) return;
    if(width < 0) width = 0;
    lv_obj_set_style_border_width(obj, (lv_coord_t)width, LV_PART_MAIN | LV_STATE_DEFAULT);
}

void ui_snackbar(const char * msg)
{
    ui_toast(msg);
}

static void ui_anim_set_x(void * obj, int32_t v) { lv_obj_set_x(obj, (lv_coord_t)v); }
static void ui_anim_set_y(void * obj, int32_t v) { lv_obj_set_y(obj, (lv_coord_t)v); }
static void ui_anim_set_width(void * obj, int32_t v) { lv_obj_set_width(obj, (lv_coord_t)v); }
static void ui_anim_set_height(void * obj, int32_t v) { lv_obj_set_height(obj, (lv_coord_t)v); }
static void ui_anim_set_opa(void * obj, int32_t v) { lv_obj_set_style_opa(obj, (lv_opa_t)v, LV_PART_MAIN); }
static void ui_anim_set_rot(void * obj, int32_t v) {
#if LVGL_VERSION_MAJOR >= 9
    lv_image_set_rotation(obj, (int32_t)v);
#else
    lv_img_set_angle(obj, (lv_coord_t)v);
#endif
}
static void ui_anim_set_arc_value(void * obj, int32_t v) { lv_arc_set_value(obj, v); }
static void ui_anim_set_bar_value(void * obj, int32_t v) { lv_bar_set_value(obj, v, LV_ANIM_OFF); }
static void ui_anim_set_slider_value(void * obj, int32_t v) { lv_slider_set_value(obj, v, LV_ANIM_OFF); }
static void ui_anim_set_spinbox_value(void * obj, int32_t v) { lv_spinbox_set_value(obj, v); }

static void ui_run_anim(lv_obj_t * obj, lv_anim_exec_xcb_t exec, int32_t from, int32_t to, uint32_t dur)
{
    if(!obj || !ui_obj_alive(obj) || !exec) return;
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, obj);
    lv_anim_set_exec_cb(&a, exec);
    lv_anim_set_values(&a, from, to);
    lv_anim_set_time(&a, dur);
    lv_anim_start(&a);
}

void ui_animate_x(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur) { ui_run_anim(obj, ui_anim_set_x, from, to, dur); }
void ui_animate_y(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur) { ui_run_anim(obj, ui_anim_set_y, from, to, dur); }
void ui_animate_width(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur) { ui_run_anim(obj, ui_anim_set_width, from, to, dur); }
void ui_animate_height(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur) { ui_run_anim(obj, ui_anim_set_height, from, to, dur); }
void ui_animate_opa(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur) { ui_run_anim(obj, ui_anim_set_opa, from, to, dur); }
void ui_animate_rot(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur) { ui_run_anim(obj, ui_anim_set_rot, from, to, dur); }
void ui_animate_arc_value(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur) { ui_run_anim(obj, ui_anim_set_arc_value, from, to, dur); }
void ui_animate_bar_value(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur) { ui_run_anim(obj, ui_anim_set_bar_value, from, to, dur); }
void ui_animate_slider_value(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur) { ui_run_anim(obj, ui_anim_set_slider_value, from, to, dur); }
void ui_animate_spinbox_value(lv_obj_t * obj, int32_t from, int32_t to, uint32_t dur) { ui_run_anim(obj, ui_anim_set_spinbox_value, from, to, dur); }

/* Infinite rotation — the cheap "device is running" motion. period_ms is one
 * full revolution; 0 = smooth continuous. Stops via ui_spin_stop(). */
void ui_spin(lv_obj_t * obj, uint32_t period_ms)
{
    if(!obj || !ui_obj_alive(obj)) return;
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, obj);
    lv_anim_set_exec_cb(&a, ui_anim_set_rot);
    lv_anim_set_values(&a, 0, 3600);
    lv_anim_set_time(&a, period_ms ? period_ms : 1200);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_start(&a);
}

void ui_spin_stop(lv_obj_t * obj)
{
    if(!obj || !ui_obj_alive(obj)) return;
    lv_anim_delete(obj, ui_anim_set_rot);
#if LVGL_VERSION_MAJOR >= 9
    lv_image_set_rotation(obj, 0);
#else
    lv_img_set_angle(obj, 0);
#endif
}

/* One-shot timer registry — ui.every() fires once. A callback that needs a
 * repeating task must explicitly call ui.every() again. Clear the slot before
 * dispatch so self-rearming and later cancellation never reuse a dead timer.
 *
 * Page ownership: every slot is bound to the screen that armed it (the
 * active screen at ui.every() call time, i.e. the page whose handler ran).
 * ui_timers_release() — invoked from the screen's LV_EVENT_DELETE — cancels
 * everything the dying page left armed, so periodic handlers never fire on
 * a deleted page and slots can't leak across navigation. */
#define UI_TIMER_MAX 12
typedef struct {
    lv_timer_t * timer;
    lv_timer_cb_t cb;
    lv_obj_t * owner;
} ui_timer_slot_t;
static ui_timer_slot_t s_ui_timers[UI_TIMER_MAX];
static int s_ui_timer_n = 0;

static void ui_timer_dispatch(lv_timer_t * timer)
{
    if(!timer) return;
#if LVGL_VERSION_MAJOR >= 9
    ui_timer_slot_t * slot = (ui_timer_slot_t *)lv_timer_get_user_data(timer);
#else
    ui_timer_slot_t * slot = (ui_timer_slot_t *)timer->user_data;
#endif
    if(!slot) return;
    lv_timer_cb_t cb = slot->cb;
    if(slot->timer == timer) slot->timer = NULL;
    if(cb) cb(timer);
}

static lv_timer_t * ui_timer_create(ui_timer_slot_t * slot, uint32_t ms)
{
    if(!slot || !ms) return NULL;
    lv_timer_t * timer = lv_timer_create(ui_timer_dispatch, ms, slot);
    if(timer) lv_timer_set_repeat_count(timer, 1);
    return timer;
}

void ui_every(uint32_t ms, lv_timer_cb_t cb)
{
    if(!cb) return;
    /* The owning screen is whatever page is active when ui.every() runs —
     * handlers always execute in the context of their page. */
#if LVGL_VERSION_MAJOR >= 9
    lv_obj_t * owner = lv_screen_active();
#else
    lv_obj_t * owner = lv_scr_act();
#endif
    int i;
    for (i = 0; i < s_ui_timer_n; i++) {
        if (s_ui_timers[i].cb != cb) continue;
        if (s_ui_timers[i].timer) {
            lv_timer_del(s_ui_timers[i].timer);
            s_ui_timers[i].timer = NULL;
        }
        s_ui_timers[i].owner = owner;
        s_ui_timers[i].timer = ui_timer_create(&s_ui_timers[i], ms);
        return;
    }
    if (!ms || s_ui_timer_n >= UI_TIMER_MAX) return;
    s_ui_timers[s_ui_timer_n].cb = cb;
    s_ui_timers[s_ui_timer_n].owner = owner;
    s_ui_timers[s_ui_timer_n].timer = ui_timer_create(&s_ui_timers[s_ui_timer_n], ms);
    s_ui_timer_n++;
}

void ui_cancel(lv_timer_cb_t cb)
{
    if(!cb) return;
    for(int i = 0; i < s_ui_timer_n; i++) {
        if(s_ui_timers[i].cb != cb) continue;
        if(s_ui_timers[i].timer) {
            lv_timer_del(s_ui_timers[i].timer);
            s_ui_timers[i].timer = NULL;
        }
        s_ui_timers[i].owner = NULL;
        return;
    }
}

/* Screen DELETE — the "destructor" for resources the page armed through
 * ui.every(). Timers keyed to a still-alive screen are left alone; only
 * slots owned by the dying screen are cancelled and released. */
void ui_timers_release(lv_obj_t * screen)
{
    if(!screen) return;
    for(int i = 0; i < s_ui_timer_n; i++) {
        if(s_ui_timers[i].owner != screen) continue;
        if(s_ui_timers[i].timer) {
            lv_timer_del(s_ui_timers[i].timer);
            s_ui_timers[i].timer = NULL;
        }
        s_ui_timers[i].owner = NULL;
    }
}

void ui_page_teardown(lv_event_t * e)
{
    ui_timers_release((lv_obj_t *)lv_event_get_target(e));
}

/* Deferred screen delete with fire-time re-validation. An async delete
 * queued for a screen can land AFTER that screen was re-activated (user
 * navigated back within the same tick) — deleting lv_screen_active()
 * NULLs disp->act_scr and the refr timer hangs in lv_obj_get_screen.
 * Re-check every role at fire time; a screen LVGL still references is
 * kept alive and simply leaks until a later nav frees it. */
static void ui_screen_delete_fire(void * p)
{
    lv_obj_t * scr = (lv_obj_t *)p;
    if(!scr || !ui_obj_alive(scr)) return;
#if LVGL_VERSION_MAJOR >= 9
    lv_display_t * d = lv_obj_get_display(scr);
    if(!d) return;
    if(lv_display_get_screen_active(d) == scr) return;
    if(lv_display_get_screen_prev(d) == scr) return;
#else
    lv_disp_t * d = lv_obj_get_disp(scr);
    if(!d) return;
    if(lv_disp_get_scr_act(d) == scr) return;
    if(lv_disp_get_scr_prev(d) == scr) return;
#endif
    if(scr == s_pending_load) return;
    lv_obj_delete(scr);
}

/* Navigation helpers — every *_create() allocates a NEW screen object, so a
 * bare lv_scr_load() leaks the whole previous widget tree on each hop (and
 * keeps its spin/anim timers running on the hidden screen). ui_nav_load()
 * frees the old screen asynchronously because we may be inside one of its
 * events; ui_nav_load_anim() uses LVGL's auto_del for the same purpose. */
void ui_nav_load(lv_obj_t * new_screen)
{
    if(!new_screen) return;
    /* If a load animation is still armed (s_pending_load mirrors
     * disp->scr_to_load), an instant load makes LVGL activate that pending
     * screen first and then immediately unload it again — it ends up an
     * orphan nobody frees. Remember it now; it is scheduled for deletion
     * below once the load has settled. */
    lv_obj_t * superseded = s_pending_load;
#if LVGL_VERSION_MAJOR >= 9
    lv_obj_t * old = lv_screen_active();
    lv_screen_load(new_screen);
    /* lv_screen_load may already have deleted `old` (it frees prev_scr when
     * del_prev is latched true); the alive registry knows for sure. A screen
     * that is still disp->prev_scr (an in-flight load animation just left
     * it) must NOT be deleted — LVGL dereferences prev_scr when the anim
     * finishes. */
    if(old && old != new_screen && ui_obj_alive(old)
       && old != lv_display_get_screen_prev(lv_obj_get_display(new_screen)))
        lv_async_call(ui_screen_delete_fire, old);
    if(superseded && superseded != new_screen && ui_obj_alive(superseded)
       && superseded != lv_display_get_screen_active(lv_obj_get_display(new_screen))
       && superseded != lv_display_get_screen_prev(lv_obj_get_display(new_screen)))
        lv_async_call(ui_screen_delete_fire, superseded);
#else
    lv_obj_t * old = lv_scr_act();
    lv_scr_load(new_screen);
    if(old && old != new_screen && ui_obj_alive(old)
       && old != lv_disp_get_scr_prev(lv_obj_get_disp(new_screen)))
        lv_async_call(ui_screen_delete_fire, old);
    if(superseded && superseded != new_screen && ui_obj_alive(superseded)
       && superseded != lv_scr_act()
       && superseded != lv_disp_get_scr_prev(lv_obj_get_disp(new_screen)))
        lv_async_call(ui_screen_delete_fire, superseded);
#endif
}

void ui_nav_load_anim(lv_obj_t * new_screen, uint32_t anim, uint32_t time_ms, uint32_t delay_ms)
{
    if(!new_screen) return;
    /* Mark the screen as the pending load target so *_create() re-entry
     * guards reuse it instead of deleting it out from under LVGL. Both
     * events fire through ui_pending_load_ev to release the marker. */
    lv_obj_add_event_cb(new_screen, ui_pending_load_ev, LV_EVENT_SCREEN_LOADED, NULL);
    lv_obj_add_event_cb(new_screen, ui_pending_load_ev, LV_EVENT_DELETE, NULL);
    s_pending_load = new_screen;
    /* LVGL quirk: lv_screen_load_anim() deletes d->prev_scr when auto_del
     * is set — and prev_scr can BE new_screen when the user navigates back
     * to the screen an in-flight animation just left. Deleting the load
     * target leaves act_scr/scr_to_load dangling and crashes the refr
     * timer. Pass auto_del=false for that case: prev_scr is just nulled,
     * and the displaced screen stays a live singleton reusable later. */
#if LVGL_VERSION_MAJOR >= 9
    bool is_prev = (lv_display_get_screen_prev(lv_obj_get_display(new_screen)) == new_screen);
    lv_screen_load_anim(new_screen, (lv_screen_load_anim_t)anim, time_ms, delay_ms, !is_prev);
#else
    bool is_prev = (lv_disp_get_scr_prev(lv_obj_get_disp(new_screen)) == new_screen);
    lv_scr_load_anim(new_screen, (lv_scr_load_anim_t)anim, time_ms, delay_ms, !is_prev);
#endif
}
