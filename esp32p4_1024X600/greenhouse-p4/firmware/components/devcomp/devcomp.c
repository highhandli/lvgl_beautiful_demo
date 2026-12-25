/* devcomp.c - device-state component implementation.
 *
 * Device tile is a GIF self-animated by the design assets: the RUN state
 * spins the impeller, FAULT blinks, STOP/PAUSE/RESET are still frames.
 * devcomp maps logical states onto gif sources — LVGL gifdec drives the
 * motion, so no rotation/timer machinery lives here.
 *
 * Requires LV_USE_GIF 1 in lv_conf.h.
 */
#include "devcomp.h"
#include "dev_aliases.h"
#include <string.h>
#include <math.h>
#include <stdlib.h>
#ifdef DEVCOMP_DEBUG
#include <stdio.h>
#endif

#if !defined(LV_USE_GIF) || !LV_USE_GIF
#error "devcomp requires LV_USE_GIF 1 — enable it in lv_conf.h"
#endif

#if LVGL_VERSION_MAJOR >= 9
#if LVGL_VERSION_MAJOR > 9 || LV_VERSION_CHECK(9, 5, 0)
/* LVGL 9.5+ replaced gifdec with the AnimatedGIF library and moved lv_gif
 * to src/widgets/gif — lv_gif_t is file-private there, so we mirror its
 * layout below. */
#define DEVCOMP_GIF95 1
#include "libs/gif/AnimatedGIF.h"
#include "misc/cache/instance/lv_image_cache.h"   /* lv_image_cache_drop */
#include "widgets/image/lv_image_private.h"       /* lv_image_t complete type */
#else
#include "libs/gif/lv_gif_private.h"   /* lv_gif_t internals — we step frames
                                        * ourselves so speed is parametric */
#include "libs/gif/gifdec.h"
#endif
#else
/* ---- LVGL 8 compat shims ----
 * v8 exposes lv_gif_t (and gifdec.h through it) in the public widget header;
 * the symbol rename list below maps the v9 API names used in this file. */
#define lv_image_dsc_t           lv_img_dsc_t
#define lv_image_get_src         lv_img_get_src
#define lv_image_cache_drop      lv_img_cache_invalidate_src
#define lv_obj_delete            lv_obj_del
#define lv_timer_delete          lv_timer_del
#define lv_free                  lv_mem_free
#define lv_timer_get_user_data(t)  ((t)->user_data)
#define lv_timer_set_user_data(t, ud)  ((t)->user_data = (ud))
#define lv_obj_set_style_image_recolor      lv_obj_set_style_img_recolor
#define lv_obj_set_style_image_recolor_opa  lv_obj_set_style_img_recolor_opa
#define lv_image_set_inner_align(o, a)      ((void)0)  /* no inner align in v8 */
#define lv_image_set_scale                 lv_img_set_zoom
#define lv_image_set_pivot                 lv_img_set_pivot
#define LV_IMAGE_ALIGN_STRETCH              0
static void * lv_malloc_zeroed(size_t n)
{
    void * p = lv_mem_alloc(n);
    if(p) memset(p, 0, n);
    return p;
}
static void lv_gif_pause(lv_obj_t * g)
{
    lv_timer_pause(((lv_gif_t *)g)->timer);
}
#endif

#ifdef DEVCOMP_GIF95
/* lv_gif_t is file-private in 9.5's lv_gif.c — mirror the exact layout so
 * the manual frame stepper can reach the GIFIMAGE decoder and draw_buf. */
typedef struct {
    lv_image_t img;
    GIFIMAGE gif;
    const void * src;
    lv_color_format_t color_format;
    lv_timer_t * timer;
    lv_draw_buf_t * draw_buf;
    int32_t loop_count;
    uint32_t is_open : 1;
    uint32_t is_auto_pause : 1;
    uint32_t cur_frame_index;
} lv_gif95_t;

/* Disposal method 2 ("restore to background") — same helper lv_gif.c runs
 * before each frame; it is file-static there so we replicate it. */
static void gif95_disposal_last_frame(GIFIMAGE * gif, lv_draw_buf_t * drawbuf)
{
    int x = gif->iX;
    int y = gif->iY;
    int w = gif->iWidth;
    int h = gif->iHeight;
    int disposal_method = (gif->ucGIFBits & 0x1c) >> 2;
    int i, j;
    if(x < 0 || y < 0 || w <= 0 || h <= 0 ||
       x + w > drawbuf->header.w || y + h > drawbuf->header.h) {
        return;
    }
    if(disposal_method == 2) {
        unsigned char bg = gif->ucBackground;
        unsigned char * palette = (unsigned char *)(gif->bUseLocalPalette ? gif->pLocalPalette : gif->pPalette);
        switch(gif->ucPaletteType) {
            case GIF_PALETTE_RGB565_LE:
            case GIF_PALETTE_RGB565_BE: {
                    unsigned short * palette16 = (unsigned short *)palette;
                    for(i = y; i < y + h; i++) {
                        uint8_t * dst = drawbuf->data + drawbuf->header.stride * i;
                        for(j = x; j < x + w; j++) {
                            *(uint16_t *)(dst + 2 * j) = palette16[bg];
                        }
                    }
                }
                break;
            case GIF_PALETTE_RGB888:
                for(i = y; i < y + h; i++) {
                    uint8_t * dst = drawbuf->data + drawbuf->header.stride * i;
                    for(j = x; j < x + w; j++) {
                        dst[3 * j] = palette[(bg * 3) + 2];
                        dst[3 * j + 1] = palette[(bg * 3) + 1];
                        dst[3 * j + 2] = palette[(bg * 3) + 0];
                    }
                }
                break;
            case GIF_PALETTE_RGB8888: {
                    lv_color32_t bg_color = lv_color32_make(palette[(bg * 3) + 2], palette[(bg * 3) + 1], palette[(bg * 3)], 0xff);
                    if(gif->ucGIFBits & 1) {
                        bg_color = lv_color32_make(0, 0, 0, 0);
                    }
                    for(i = y; i < y + h; i++) {
                        uint8_t * dst = drawbuf->data + drawbuf->header.stride * i;
                        for(j = x; j < x + w; j++) {
                            *(lv_color32_t *)(dst + 4 * j) = bg_color;
                        }
                    }
                }
                break;
            default:
                break;
        }
    }
}
#endif /* DEVCOMP_GIF95 */

/* ---- per-kind asset tables (generated by devcomp/gen_gifs.py) ---- */
/* ==DEV_IMG_DECLS== */
LV_IMG_DECLARE(gif_devstate_fan_fault);
LV_IMG_DECLARE(gif_devstate_fan_run);
LV_IMG_DECLARE(gif_devstate_fan_stop);
#define gif_devstate_fan_pause gif_devstate_fan_stop
#define gif_devstate_fan_reset gif_devstate_fan_stop
LV_IMG_DECLARE(gif_devstate_greenhouse_winch_fault);
LV_IMG_DECLARE(gif_devstate_greenhouse_winch_run);
LV_IMG_DECLARE(gif_devstate_greenhouse_winch_stop);
#define gif_devstate_greenhouse_winch_pause gif_devstate_greenhouse_winch_stop
#define gif_devstate_greenhouse_winch_reset gif_devstate_greenhouse_winch_stop
LV_IMG_DECLARE(gif_devstate_irrigation_valve_fault);
LV_IMG_DECLARE(gif_devstate_irrigation_valve_run);
LV_IMG_DECLARE(gif_devstate_irrigation_valve_stop);
#define gif_devstate_irrigation_valve_pause gif_devstate_irrigation_valve_stop
#define gif_devstate_irrigation_valve_reset gif_devstate_irrigation_valve_stop
LV_IMG_DECLARE(gif_devstate_light_dimmer_fault);
LV_IMG_DECLARE(gif_devstate_light_dimmer_run);
LV_IMG_DECLARE(gif_devstate_light_dimmer_stop);
#define gif_devstate_light_dimmer_pause gif_devstate_light_dimmer_stop
#define gif_devstate_light_dimmer_reset gif_devstate_light_dimmer_stop
/* ==/DEV_IMG_DECLS== */

typedef struct {
    const char * kind;
    const lv_image_dsc_t * gifs[5];   /* indexed by dev_state_t */
    int spins;                        /* RUN state visually rotates */
} dev_kind_t;

#define DEV_KIND_ENTRY(K, SP)                                          \
    {#K,                                                               \
     {&gif_devstate_##K##_stop, &gif_devstate_##K##_run,               \
      &gif_devstate_##K##_pause, &gif_devstate_##K##_fault,            \
      &gif_devstate_##K##_reset},                                      \
     SP}

static const dev_kind_t KINDS[] = {
    /* ==DEV_KIND_ENTRIES== */
    DEV_KIND_ENTRY(fan, 1),
    DEV_KIND_ENTRY(greenhouse_winch, 1),
    DEV_KIND_ENTRY(irrigation_valve, 0),
    DEV_KIND_ENTRY(light_dimmer, 0),
    /* ==/DEV_KIND_ENTRIES== */
};

/* Contract (image_copilot_2 SVG_RUNTIME_CONTRACT): frames carry NO text —
 * title and state words are LVGL labels rendered in the project font, so
 * they stay sharp at any size and are localizable later. */
typedef struct {
    const dev_kind_t * kind;
    int state;
    int level;                  /* 1..8 — drives gif playback speed */
    float value;                /* process input (temperature etc.) */
    float threshold;            /* value >= threshold -> FAULT */
    lv_obj_t * gif;             /* the animated tile */
    lv_obj_t * state_lbl;       /* state word on the bottom pill */
    lv_obj_t * wm;              /* free-tier mark, hidden by devcomp_license */
    lv_timer_t * motion;        /* manual frame stepper — speed = period */
    lv_timer_t * reset_t;       /* one-shot: RESET -> STOP */
    lv_image_dsc_t sdsc;        /* widget-sized frame descriptor (scale-free) */
    uint8_t * sbuf;             /* resampled pixels, fw*fh*4 ARGB8888 */
    int fw, fh;                 /* aspect-fit target size inside the box */
    dev_event_cb_t cb;
    void * cb_ud;
    lv_color_t ring_c;          /* border ring */
    lv_color_t bg_c;            /* component background */
} dev_ctx_t;

/* ---- free-tier watermark + license gate ------------------------------ *
 * The mark lives inside the compiled component: removing it means doing
 * without devcomp at all, which is the point. devcomp_license() takes a
 * server-issued "name-XXXXXXXX" string; the check is a compile-time-salted
 * fnv1a — cheap to meet, awkward to forge without the salt. */
#ifndef DEV_LIC_SALT
#define DEV_LIC_SALT "devcomp-lic-2026"
#endif

static int s_licensed = 0;

static uint32_t _lic_sig(const char * name)
{
    uint32_t h = 2166136261u;
    const char * p;
    for(p = DEV_LIC_SALT; *p; p++) { h ^= (uint8_t)*p; h *= 16777619u; }
    h ^= '|'; h *= 16777619u;
    for(p = name; *p; p++) { h ^= (uint8_t)*p; h *= 16777619u; }
    return h;
}

int devcomp_license(const char * lic)
{
    if(!lic) return 0;
    const char * dash = strrchr(lic, '-');
    if(!dash || dash == lic || strlen(dash + 1) != 8) return 0;
    size_t nl = (size_t)(dash - lic);
    char nm[64];
    if(nl >= sizeof(nm)) return 0;
    memcpy(nm, lic, nl);
    nm[nl] = 0;
    uint32_t want = (uint32_t)strtoul(dash + 1, NULL, 16);
    if(want != _lic_sig(nm)) return 0;
    s_licensed = 1;
    return 1;
}


/* indexed by dev_state_t */
static const char * const _STATE_TEXT[] = {"停止", "运行", "暂停", "故障", "复位中"};
static const char * _state_text(int s)
{
    if(s < DEV_STATE_STOP || s > DEV_STATE_RESET) return "";
    return _STATE_TEXT[s];
}

#define RESET_MS        450
/* frame-step period by speed level: level 1 ≈ 2.4 s/rev … level 8 ≈ 0.4 s/rev
 * (12 frames per loop → period*12 = rev time) */
#define SPEED_BASE_MS   200     /* level 1 frame period */
#define SPEED_MIN_MS    30      /* level 8 frame period */

static int _level_period(int level)
{
    int p = SPEED_BASE_MS - level * 21;
    return p < SPEED_MIN_MS ? SPEED_MIN_MS : p;
}

static void _fire(dev_ctx_t * c, lv_obj_t * obj)
{
    if(c && c->cb) c->cb(obj, c->state, c->cb_ud);
}

#if LVGL_VERSION_MAJOR >= 9 && !defined(DEVCOMP_GIF95)
#define DEVCOMP_RESAMPLE 1
#endif

#ifdef DEVCOMP_RESAMPLE
/* Runtime resample — the gifdec canvas stays at the embedded raster size
 * (192x204) and every frame is bilinearly resampled into a widget-sized
 * buffer we own. The image then draws at scale 1:1 (LV_SCALE_NONE), so
 * LVGL's transform path never runs for device tiles: no per-frame
 * transform rendering, no transform edge-case heap exposure, and the
 * artwork is supersampled-down (crisper than a small direct raster).
 * Channel order follows ARGB8888 little-endian (all targets are LE). */
static void _resample_bilinear(const uint8_t * src, int sw, int sh,
                               uint8_t * dst, int dw, int dh)
{
    int x, y, ch;
    for(y = 0; y < dh; y++) {
        float fy = ((float)y + 0.5f) * (float)sh / (float)dh - 0.5f;
        int y0 = (int)floorf(fy);
        float wy = fy - (float)y0;
        int y1 = y0 + 1;
        if(y0 < 0) y0 = 0;
        if(y0 >= sh) y0 = sh - 1;
        if(y1 < 0) y1 = 0;
        if(y1 >= sh) y1 = sh - 1;
        for(x = 0; x < dw; x++) {
            float fx = ((float)x + 0.5f) * (float)sw / (float)dw - 0.5f;
            int x0 = (int)floorf(fx);
            float wx = fx - (float)x0;
            int x1 = x0 + 1;
            if(x0 < 0) x0 = 0;
            if(x0 >= sw) x0 = sw - 1;
            if(x1 < 0) x1 = 0;
            if(x1 >= sw) x1 = sw - 1;
            const uint8_t * p00 = src + (y0 * sw + x0) * 4;
            const uint8_t * p10 = src + (y0 * sw + x1) * 4;
            const uint8_t * p01 = src + (y1 * sw + x0) * 4;
            const uint8_t * p11 = src + (y1 * sw + x1) * 4;
            uint8_t * d = dst + (y * dw + x) * 4;
            float w00 = (1.0f - wx) * (1.0f - wy);
            float w10 = wx * (1.0f - wy);
            float w01 = (1.0f - wx) * wy;
            float w11 = wx * wy;
            for(ch = 0; ch < 4; ch++) {
                float v = w00 * p00[ch] + w10 * p10[ch] + w01 * p01[ch] + w11 * p11[ch];
                d[ch] = (uint8_t)(v < 0.f ? 0 : v > 255.f ? 255 : v + 0.5f);
            }
        }
    }
}

/* Blit the gif decoder's current canvas into the widget-sized buffer and
 * repoint the image at our descriptor. Idempotent; safe to call after
 * every frame step, state change or resize. */
static void _blit_scaled(dev_ctx_t * c)
{
    if(!c || !c->gif) return;
    if(c->fw <= 0 || c->fh <= 0) return;
    lv_gif_t * g = (lv_gif_t *)c->gif;
    const uint8_t * canvas = (const uint8_t *)g->imgdsc.data;
    if(!canvas) return;
    int nw = (int)g->imgdsc.header.w;
    int nh = (int)g->imgdsc.header.h;
    if(nw <= 0 || nh <= 0) return;
    size_t need = (size_t)c->fw * (size_t)c->fh * 4u;
    if(!c->sbuf || c->sdsc.header.w != (uint32_t)c->fw || c->sdsc.header.h != (uint32_t)c->fh) {
        if(c->sbuf) lv_free(c->sbuf);
        c->sbuf = (uint8_t *)lv_malloc(need);
        if(!c->sbuf) return;
        memset(&c->sdsc, 0, sizeof(c->sdsc));
        c->sdsc.header.magic = LV_IMAGE_HEADER_MAGIC;
        c->sdsc.header.flags = LV_IMAGE_FLAGS_MODIFIABLE;
        c->sdsc.header.cf = LV_COLOR_FORMAT_ARGB8888;
        c->sdsc.header.w = (uint32_t)c->fw;
        c->sdsc.header.h = (uint32_t)c->fh;
        c->sdsc.header.stride = (uint32_t)(c->fw * 4);
        c->sdsc.data_size = (uint32_t)need;
        c->sdsc.data = c->sbuf;
    }
    _resample_bilinear(canvas, nw, nh, c->sbuf, c->fw, c->fh);
    if(lv_image_get_src(c->gif) != &c->sdsc)
        lv_image_set_src(c->gif, &c->sdsc);
    lv_image_cache_drop(&c->sdsc);
    lv_obj_invalidate(c->gif);
}
#else
/* v8 and LVGL 9.5+ keep the legacy pivot/scale transform path — the
 * resample is only proven on the 9.x gifdec canvas layout. */
static void _blit_scaled(dev_ctx_t * c)
{
    (void)c;
}
#endif

static void _frame(dev_ctx_t * c)
{
    lv_gif_set_src(c->gif, c->kind->gifs[c->state]);
    /* we drive frame stepping ourselves — pause the gif's internal 10 ms
     * poll so speed stays under dev_set_level control */
    lv_gif_pause(c->gif);
    _blit_scaled(c);
}

/* Manual gif frame stepper — gd_get_frame/render_frame straight on the
 * decoder handle. Speed is the timer period, so dev_set_level gives real
 * parametric RPM instead of another baked asset. */
static void _motion_cb(lv_timer_t * t)
{
    lv_obj_t * obj = (lv_obj_t *)lv_timer_get_user_data(t);
    if(!obj) return;
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    if(!c || !c->gif) return;
    if(c->state != DEV_STATE_RUN && c->state != DEV_STATE_FAULT) return;
#ifdef DEVCOMP_GIF95
    lv_gif95_t * g = (lv_gif95_t *)c->gif;
    if(!g->is_open || !g->draw_buf) return;
    gif95_disposal_last_frame(&g->gif, g->draw_buf);
    int ms_delay_next;
    if(GIF_playFrame(&g->gif, &ms_delay_next, g) <= 0) {
        /* finite loop finished — rewind so RUN keeps spinning */
        GIF_reset(&g->gif);
        GIF_playFrame(&g->gif, &ms_delay_next, g);
    }
    lv_draw_buf_flush_cache(g->draw_buf, NULL);
    lv_image_cache_drop(lv_image_get_src(c->gif));
    lv_obj_invalidate(c->gif);
#else
    lv_gif_t * g = (lv_gif_t *)c->gif;
    if(!g->gif) return;
    if(gd_get_frame(g->gif) == 0) {
        /* finite loop finished — hold last frame */
        lv_timer_pause(t);
        return;
    }
    gd_render_frame(g->gif, (uint8_t *)g->imgdsc.data);
    _blit_scaled(c);
#endif
}

static void _reset_done(lv_timer_t * t)
{
    lv_obj_t * obj = (lv_obj_t *)lv_timer_get_user_data(t);
    if(!obj) { lv_timer_delete(t); return; }
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    lv_timer_delete(t);
    if(c) c->reset_t = NULL;
    if(c && c->state == DEV_STATE_RESET)
        dev_set_state(obj, DEV_STATE_STOP);
}

/* Timers are global in LVGL — object deletion does NOT stop them.
 * Free ctx + kill both timers here, else the stepper fires into a
 * freed gif canvas (heap corruption reported at exit). */
static void _on_delete(lv_event_t * e)
{
    lv_obj_t * obj = (lv_obj_t *)lv_event_get_target(e);
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    if(!c) return;
    if(c->motion) {
        lv_timer_pause(c->motion);
        lv_timer_set_user_data(c->motion, NULL);
        lv_timer_delete(c->motion);
        c->motion = NULL;
    }
    if(c->reset_t) {
        lv_timer_pause(c->reset_t);
        lv_timer_set_user_data(c->reset_t, NULL);
        lv_timer_delete(c->reset_t);
        c->reset_t = NULL;
    }
    lv_obj_set_user_data(obj, NULL);
    if(c->sbuf) lv_free(c->sbuf);
    lv_free(c);
}

static const dev_kind_t * _find_kind(const char * kind)
{
    if(!kind) return NULL;
    for(size_t i = 0; i < sizeof(KINDS) / sizeof(KINDS[0]); i++)
        if(strcmp(KINDS[i].kind, kind) == 0) return &KINDS[i];
    /* Public alias surface: generated code and page models carry salted
     * wc_ aliases, never real kind names — resolve them here so the
     * catalog stays un-enumerable client-side. */
    for(size_t i = 0; i < DEV_ALIASES_COUNT; i++)
        if(strcmp(DEV_ALIASES[i].alias, kind) == 0)
            return _find_kind(DEV_ALIASES[i].kind);
    /* unknown kind names from AI fall back to the generic motor tile */
    for(size_t i = 0; i < sizeof(KINDS) / sizeof(KINDS[0]); i++)
        if(strcmp(KINDS[i].kind, "motor") == 0) return &KINDS[i];
    return NULL;
}

/* Frames are rasterized at 2x the nominal tile (was 96x102) — baked state
 * text blurred badly when widgets upscaled the 96px art. 192x204 keeps text
 * crisp through LVGL's centre-pivot scale; zoom math adapts automatically. */
#define DEVCOMP_GIF_W 192
#define DEVCOMP_GIF_H 204

/* The artwork is a fixed 96x102 card. Scale it to fit whatever box the
 * design gave us, preserving aspect, and center it — stretching distorts
 * the card and makes the device look misplaced. */
static void _fit_gif(lv_obj_t * obj)
{
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    if(!c || !c->gif) return;
    lv_coord_t w = lv_obj_get_width(obj);
    lv_coord_t h = lv_obj_get_height(obj);
    if(w <= 0 || h <= 0) return;
    /* Keep the gif object at its embedded size and scale the *drawing* about
     * the image centre. In v8's VIRTUAL size mode zoom transforms the
     * object's own area — sizing the object to the scaled dims plus a zoom
     * would double-shrink the art and anchor it to the top-left corner
     * (the "misplaced pump" bug). A centre pivot keeps the scaled card
     * centred inside the container on both LVGL 8 and 9.
     * Use the image's REAL dims — a gif rebuilt at a different raster size
     * (96x102 default vs 192x204 asset) must not silently render half-size
     * inside the box ("base doesn't fill the widget"). */
    /* Native canvas dims come from the decoder descriptor — NOT from
     * lv_image_get_src, which we repoint at the resampled sdsc. */
#ifdef DEVCOMP_GIF95
    lv_gif95_t * gg95 = (lv_gif95_t *)c->gif;
    lv_coord_t src_w = (gg95->draw_buf && gg95->draw_buf->header.w) ? (lv_coord_t)gg95->draw_buf->header.w : DEVCOMP_GIF_W;
    lv_coord_t src_h = (gg95->draw_buf && gg95->draw_buf->header.h) ? (lv_coord_t)gg95->draw_buf->header.h : DEVCOMP_GIF_H;
#else
    lv_gif_t * gg = (lv_gif_t *)c->gif;
    lv_coord_t src_w = gg->imgdsc.header.w ? (lv_coord_t)gg->imgdsc.header.w : DEVCOMP_GIF_W;
    lv_coord_t src_h = gg->imgdsc.header.h ? (lv_coord_t)gg->imgdsc.header.h : DEVCOMP_GIF_H;
#endif
    /* aspect-fit the card into the box, integer pixels, no transform */
    int32_t fw = (int32_t)w;
    int32_t fh = (int32_t)w * src_h / src_w;
    if(fh > h) {
        fh = (int32_t)h;
        fw = (int32_t)h * src_w / src_h;
    }
    if(fw < 8) fw = 8;
    if(fh < 8) fh = 8;
#ifdef DEVCOMP_RESAMPLE
    c->fw = (int)fw;
    c->fh = (int)fh;
    lv_obj_set_size(c->gif, (lv_coord_t)fw, (lv_coord_t)fh);
    lv_image_set_scale(c->gif, 256);   /* LV_SCALE_NONE — 1:1 blit only */
    lv_obj_center(c->gif);
    _blit_scaled(c);
#else
    {
        int32_t zw = (int32_t)w * 256 / src_w;
        int32_t zh = (int32_t)h * 256 / src_h;
        int32_t z = zw < zh ? zw : zh;
        if(z < 16) z = 16;
        lv_obj_set_size(c->gif, src_w, src_h);
        lv_image_set_pivot(c->gif, src_w / 2, src_h / 2);
        lv_image_set_scale(c->gif, (uint16_t)z);
        lv_obj_center(c->gif);
    }
#endif
    /* State word anchors at the SVG pill slot (centred at viewBox 90,169 —
     * pill moved to y157 in the 2026-10 gap fix so it clears the animation).
     * No bitmap zoom — a real 12px font stays crisp at any card size.
     * The y coord was a baseline centre in the svg, so offset by half the
     * font height. */
    if(c->state_lbl) {
        const lv_font_t * f = lv_obj_get_style_text_font(c->state_lbl, LV_PART_MAIN);
        int fh = f ? (int)lv_font_get_line_height(f) : 12;
        lv_obj_align(c->state_lbl, LV_ALIGN_TOP_MID, 0, h * 169 / 190 - fh / 2);
    }
    if(c->wm) {
        lv_obj_align(c->wm, LV_ALIGN_BOTTOM_RIGHT, -2, -1);
        if(s_licensed) lv_obj_add_flag(c->wm, LV_OBJ_FLAG_HIDDEN);
        else lv_obj_clear_flag(c->wm, LV_OBJ_FLAG_HIDDEN);
    }
}

static void _on_resize(lv_event_t * e)
{
    _fit_gif((lv_obj_t *)lv_event_get_target(e));
}

lv_obj_t * dev_create(lv_obj_t * parent, const char * kind)
{
    if(!parent) return NULL;
    lv_obj_t * obj = lv_obj_create(parent);
    if(!obj) return NULL;

    dev_ctx_t * c = (dev_ctx_t *)lv_malloc_zeroed(sizeof(dev_ctx_t));
    if(!c) { lv_obj_delete(obj); return NULL; }

    c->kind = _find_kind(kind);
    c->state = DEV_STATE_STOP;
    c->level = 3;
    c->threshold = 1e9f;
    c->ring_c = lv_color_hex(0xff334155);
    c->bg_c = lv_color_hex(0xff0f172a);

    /* tile chrome: the gif carries its own rounded card artwork — the
     * container stays transparent so the art owns the corners */
    lv_obj_remove_style_all(obj);
    lv_obj_set_size(obj, 96, 101);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(obj, 0, 0);
    lv_obj_set_style_bg_color(obj, c->bg_c, 0);
    lv_obj_set_style_bg_opa(obj, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_color(obj, c->ring_c, 0);
    lv_obj_set_style_border_opa(obj, LV_OPA_TRANSP, 0);
    lv_obj_set_style_pad_all(obj, 0, 0);

    if(c->kind) {
        c->gif = lv_gif_create(obj);
        lv_obj_clear_flag(c->gif, LV_OBJ_FLAG_CLICKABLE);
        lv_gif_set_src(c->gif, c->kind->gifs[DEV_STATE_STOP]);
        /* Stop the gif's own playback timer immediately — all frame
         * advancement is driven by c->motion so speed stays parametric.
         * Without this an untouched widget (no dev_set_state yet) keeps
         * the internal 10 ms poll rendering + invalidating forever. */
        lv_gif_pause(c->gif);
    } else {
        /* unknown device kind — bare labelled card */
        lv_obj_t * lbl = lv_label_create(obj);
        lv_label_set_text(lbl, kind ? kind : "?");
        lv_obj_center(lbl);
    }
    if(c->gif) {
        /* The state word is an LVGL label (contract), not baked pixels —
         * it inherits the screen's text font, so project CJK fonts cover it.
         * Kind title intentionally absent: the host card already names the
         * device; a duplicate in the art is redundant. */
        c->state_lbl = lv_label_create(obj);
        lv_label_set_text(c->state_lbl, _state_text(c->state));
        lv_obj_set_style_text_color(c->state_lbl, lv_color_hex(0x0b0f14), 0);
    }

    /* Free-tier mark — created for every device widget, hidden once a
     * valid devcomp_license() lands. Low alpha keeps it present but
     * unobtrusive (the brief: watermark, not defacement). */
    c->wm = lv_label_create(obj);
    lv_label_set_text(c->wm, "LVGL Creater");
    lv_obj_set_style_text_opa(c->wm, LV_OPA_30, LV_PART_MAIN);
#if defined(LV_FONT_MONTSERRAT_8) && LV_FONT_MONTSERRAT_8
    lv_obj_set_style_text_font(c->wm, &lv_font_montserrat_8, LV_PART_MAIN);
#endif
    if(s_licensed) lv_obj_add_flag(c->wm, LV_OBJ_FLAG_HIDDEN);

    c->motion = lv_timer_create(_motion_cb, _level_period(c->level), obj);
    lv_timer_pause(c->motion);

    lv_obj_set_user_data(obj, c);
    lv_obj_add_event_cb(obj, _on_delete, LV_EVENT_DELETE, NULL);
    lv_obj_add_event_cb(obj, _on_resize, LV_EVENT_SIZE_CHANGED, NULL);
    _fit_gif(obj);
    return obj;
}

void dev_set_state(lv_obj_t * obj, int state)
{
    if(!obj) return;
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    if(!c || !c->kind) return;
    if(state < DEV_STATE_STOP || state > DEV_STATE_RESET) return;
    if(state == c->state && state != DEV_STATE_RESET) return;
    /* fault latches: only RESET clears it */
    if(c->state == DEV_STATE_FAULT && state != DEV_STATE_RESET) return;

    c->state = state;
    _frame(c);
    if(c->state_lbl) {
        lv_label_set_text(c->state_lbl, _state_text(state));
        _fit_gif(obj);   /* text width changed — re-anchor pivot/zoom */
    }
#ifdef DEVCOMP_DEBUG
    fprintf(stderr, "[devcomp] state=%d\n", state);
#endif
    /* animated states (run/fault) get stepped by our timer so speed is
     * parametric; static states show their single frame directly */
    if(state == DEV_STATE_RUN || state == DEV_STATE_FAULT) {
        lv_timer_set_period(c->motion, _level_period(c->level));
        lv_timer_resume(c->motion);
    } else {
        lv_timer_pause(c->motion);
    }
    if(state == DEV_STATE_RESET) {
        if(!c->reset_t)
            c->reset_t = lv_timer_create(_reset_done, RESET_MS, obj);
        lv_timer_set_repeat_count(c->reset_t, 1);
    }
    _fire(c, obj);
}

int dev_get_state(lv_obj_t * obj)
{
    if(!obj) return -1;
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    return c ? c->state : -1;
}

/* Swap the state label's font — generated code passes the project's own
 * ladder font (ui_load_sys_font) so the pill text renders at a real 12px
 * instead of the inherited default size. */
void dev_set_font(lv_obj_t * obj, const lv_font_t * font)
{
    if(!obj || !font) return;
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    if(!c || !c->state_lbl) return;
    lv_obj_set_style_text_font(c->state_lbl, font, 0);
    _fit_gif(obj);
}

void dev_show_state(lv_obj_t * obj, int show)
{
    if(!obj) return;
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    if(!c || !c->state_lbl) return;
    if(show) lv_obj_clear_flag(c->state_lbl, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_add_flag(c->state_lbl, LV_OBJ_FLAG_HIDDEN);
}

void dev_set_level(lv_obj_t * obj, int level)
{
    if(!obj) return;
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    if(!c) return;
    if(level < 1) level = 1;
    if(level > 8) level = 8;
    c->level = level;
    if(c->motion)
        lv_timer_set_period(c->motion, _level_period(level));
    _fire(c, obj);
}

int dev_get_level(lv_obj_t * obj)
{
    if(!obj) return 0;
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    return c ? c->level : 0;
}

void dev_set_value(lv_obj_t * obj, float v)
{
    if(!obj) return;
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    if(!c) return;
    c->value = v;
    if(v >= c->threshold && c->state != DEV_STATE_FAULT)
        dev_set_state(obj, DEV_STATE_FAULT);
}

void dev_set_fault_threshold(lv_obj_t * obj, float v)
{
    if(!obj) return;
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    if(!c) return;
    c->threshold = v;
    if(c->value >= v && c->state != DEV_STATE_FAULT)
        dev_set_state(obj, DEV_STATE_FAULT);
}

void dev_set_event_cb(lv_obj_t * obj, dev_event_cb_t cb, void * user_data)
{
    if(!obj) return;
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    if(!c) return;
    c->cb = cb;
    c->cb_ud = user_data;
}

void dev_set_part_color(lv_obj_t * obj, int part, uint32_t hex)
{
    if(!obj) return;
    dev_ctx_t * c = (dev_ctx_t *)lv_obj_get_user_data(obj);
    if(!c) return;
    lv_color_t col = lv_color_hex(hex | 0xff000000);
    switch(part) {
        case DEV_PART_RING:
            c->ring_c = col;
            lv_obj_set_style_border_color(obj, col, 0);
            lv_obj_set_style_border_opa(obj, LV_OPA_COVER, 0);
            lv_obj_set_style_border_width(obj, 2, 0);
            break;
        case DEV_PART_BG:
            c->bg_c = col;
            lv_obj_set_style_bg_color(obj, col, 0);
            lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
            break;
        default:
            /* accent parts are baked into the gif artwork — recolour the
             * whole tile lightly to keep the API meaningful */
            if(c->gif) {
                lv_obj_set_style_image_recolor_opa(c->gif, LV_OPA_40, 0);
                lv_obj_set_style_image_recolor(c->gif, col, 0);
            }
            break;
    }
}

void dev_set_radius(lv_obj_t * obj, int radius)
{
    if(!obj) return;
    lv_obj_set_style_radius(obj, radius, 0);
    lv_obj_set_style_clip_corner(obj, radius > 0, 0);
}

int dev_kind_spins(const char * kind)
{
    const dev_kind_t * k = _find_kind(kind);
    return k ? k->spins : 0;
}
