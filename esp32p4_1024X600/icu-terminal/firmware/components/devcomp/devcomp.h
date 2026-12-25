/* devcomp.h - device-state component library, public interface.
 *
 * A device component bundles command context, confirmed state, motion
 * feedback, and anomaly indication into one widget. The internals (timers,
 * transition animations, fault handling, frame selection) live inside the
 * compiled library — callers only see this API.
 */
#ifndef DEVCOMP_H
#define DEVCOMP_H

#include "lvgl.h"

/* devcomp is statically linked inside lvgl_sim.dll — the dll boundary sits
 * at the whole-simulator level (single LVGL runtime), so component symbols
 * are plain extern unless someone builds a standalone devcomp.dll. */
#if defined(_WIN32) && !defined(DEVCOMP_STATIC)
#  if defined(DEVCOMP_BUILD_DLL)
#    define DEVCOMP_API __declspec(dllexport)
#  else
#    define DEVCOMP_API __declspec(dllimport)
#  endif
#else
#  define DEVCOMP_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    DEV_STATE_STOP  = 0,   /* confirmed stopped */
    DEV_STATE_RUN   = 1,   /* confirmed running */
    DEV_STATE_PAUSE = 2,   /* paused / standby */
    DEV_STATE_FAULT = 3,   /* anomaly latched — needs reset */
    DEV_STATE_RESET = 4    /* momentary: clears fault, returns to STOP */
} dev_state_t;

/* Called on every state change (including internal fault/reset transitions). */
typedef void (*dev_event_cb_t)(lv_obj_t *obj, int state, void *user_data);

/* Styleable parts — the rest of the container still takes ordinary
 * lv_obj_set_style_* calls directly (size/padding/layout stay standard). */
typedef enum {
    DEV_PART_RING   = 0,   /* border ring around the device frame */
    DEV_PART_BG     = 1,   /* component background */
    DEV_PART_RUN    = 2,   /* accent color used in RUN state */
    DEV_PART_FAULT  = 3,   /* accent color used in FAULT state */
    DEV_PART_STOP   = 4,   /* accent color used in STOP/RESET state */
    DEV_PART_PAUSE  = 5    /* accent color used in PAUSE state */
} dev_part_t;

/* kind: "fan", "pump", "motor", "agitator", "compressor", "valve", "heater",
 * "conveyor", "charger", "mixer", plus safety-interlock kinds converted from
 * image_copilot_2/safety: "light_curtain", "zone_scan", "jam_detect",
 * "tear_detect", "gas_monitor", "tank_press", "bat_thermal", "busbar_guard",
 * "charger_iso", "crossing", "door_guard", "intrusion", "flood", "cold_alarm",
 * "cold_fail", "oxygen", "frost", "silo_heat", "tunnel".
 * Unknown kind -> returns a plain container (never NULL crashes). */
DEVCOMP_API lv_obj_t * dev_create(lv_obj_t * parent, const char * kind);

DEVCOMP_API void dev_set_state(lv_obj_t * obj, int state);
DEVCOMP_API int  dev_get_state(lv_obj_t * obj);

/* level 1..8: rotation speed for rotating kinds, intensity otherwise. */
/* font for the state pill label; default is the inherited screen font. */
DEVCOMP_API void dev_set_font(lv_obj_t * obj, const lv_font_t * font);

/* show/hide the state word — small cards where even the smallest ladder
 * font can't fit the pill band should hide it rather than bleed text
 * outside the artwork. */
DEVCOMP_API void dev_show_state(lv_obj_t * obj, int show);

DEVCOMP_API void dev_set_level(lv_obj_t * obj, int level);
DEVCOMP_API int  dev_get_level(lv_obj_t * obj);

/* Process input (e.g. temperature). When v >= the configured threshold the
 * component latches FAULT on its own — callers only feed readings. */
DEVCOMP_API void dev_set_value(lv_obj_t * obj, float v);
DEVCOMP_API void dev_set_fault_threshold(lv_obj_t * obj, float v);

DEVCOMP_API void dev_set_event_cb(lv_obj_t * obj, dev_event_cb_t cb, void * user_data);

/* Per-part color / shape customization: ring, background, per-state accents.
 * 0xRRGGBB hex; radius in px (LV_RADIUS_CIRCLE = pill/round). */
DEVCOMP_API void dev_set_part_color(lv_obj_t * obj, int part, uint32_t hex);
DEVCOMP_API void dev_set_radius(lv_obj_t * obj, int radius);

/* Kind table: does this device kind spin while running? */
DEVCOMP_API int  dev_kind_spins(const char * kind);

/* Free-tier gate: every widget carries a faint "LVGL Creater" mark until a
 * valid server-issued license string ("name-XXXXXXXX") is passed here.
 * Call once at startup before creating widgets; returns 1 when accepted. */
DEVCOMP_API int  devcomp_license(const char * lic);

#ifdef __cplusplus
}
#endif

#endif /* DEVCOMP_H */
