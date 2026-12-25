/* ui_mem_guard.c - LVGL allocator core (LV_STDLIB_CUSTOM) with quarantine.
 *
 * LVGL keeps private object pointers that generated code cannot clear
 * (display->scr_to_load, animation vars, timer user_data, image cache,
 * decoder handles). Freeing those objects leaves them dangling; any later
 * dereference faults. Quarantining freed blocks keeps them mapped so stale
 * writes land in dead-but-valid memory instead of corrupting the heap.
 *
 * Three modes, selected at compile time:
 *
 *   _WIN32 (simulator)           -> bounded ring quarantine: the last
 *                                   UI_MEM_QUARANTINE freed blocks (and up to
 *                                   UI_MEM_QUARANTINE_BYTES total) stay alive.
 *                                   Immortal quarantine grew the sim's heap
 *                                   on every page hop — the "memory problem"
 *                                   users reported. Bounded still covers the
 *                                   stale-pointer window (one animation/nav
 *                                   cycle) without leaking forever.
 *   MCU + LV_MEM_GUARD_QUARANTINE-> bounded ring quarantine: the last N freed
 *      (default 32 blocks)        blocks stay alive; when the ring is full
 *                                   the oldest block is freed for real. A
 *                                   stale pointer survives one rotation —
 *                                   enough for animation/timer lifetimes —
 *                                   with a hard memory bound.
 *   otherwise                    -> plain malloc/free passthrough (identical
 *                                   semantics to LV_STDLIB_CLIB).
 *
 * Every block carries a small size header so realloc can copy without a
 * platform _msize. Only lv_* allocations route here; plain malloc/free in
 * app code is untouched. */
#if defined(_WIN32) || (defined(LV_USE_STDLIB_MALLOC) && LV_USE_STDLIB_MALLOC == LV_STDLIB_CUSTOM)

#include "lvgl.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#if defined(_WIN32)
    #ifndef UI_MEM_QUARANTINE
        /* A full page switch frees a few hundred blocks (screen tree, styles,
         * image descriptors). 4096 covers dozens of nav hops — far more than
         * any stale-pointer lifetime — while bounding the heap. */
        #define UI_MEM_QUARANTINE        4096
    #endif
    #ifndef UI_MEM_QUARANTINE_BYTES
        /* Big blocks (image buffers, fonts) can dominate bytes long before
         * the block count does — cap both. ~32MB worst case on the sim. */
        #define UI_MEM_QUARANTINE_BYTES  (32u * 1024 * 1024)
    #endif
#elif defined(LV_MEM_GUARD_QUARANTINE)
    #define UI_MEM_QUARANTINE        LV_MEM_GUARD_QUARANTINE
    #define UI_MEM_QUARANTINE_BYTES  0
#else
    #define UI_MEM_QUARANTINE        0   /* MCU default: passthrough */
    #define UI_MEM_QUARANTINE_BYTES  0
#endif

typedef struct {
    size_t size;
} ui_mem_hdr_t;

#if UI_MEM_QUARANTINE > 0
static void * s_quarantine[UI_MEM_QUARANTINE];
static unsigned s_q_head = 0;   /* next slot to overwrite */
static unsigned s_q_tail = 0;   /* oldest live slot */
static unsigned s_q_count = 0;
static size_t   s_q_bytes = 0;

static void ui_quarantine_free_oldest(void)
{
    void * oldest;
    ui_mem_hdr_t * h;
    if(!s_q_count) return;
    oldest = s_quarantine[s_q_tail];
    s_quarantine[s_q_tail] = NULL;
    s_q_tail = (s_q_tail + 1) % UI_MEM_QUARANTINE;
    s_q_count--;
    if(!oldest) return;
    h = ((ui_mem_hdr_t *)oldest) - 1;
    s_q_bytes -= h->size;
    free(h);
}
#endif

static ui_mem_hdr_t * ui_mem_hdr(void * p)
{
    return p ? ((ui_mem_hdr_t *)p) - 1 : NULL;
}

void lv_mem_init(void) {}
void lv_mem_deinit(void) {}
lv_mem_pool_t lv_mem_add_pool(void * mem, size_t bytes) { (void)mem; (void)bytes; return NULL; }
void lv_mem_remove_pool(lv_mem_pool_t pool) { (void)pool; }

void * lv_malloc_core(size_t size)
{
    ui_mem_hdr_t * h = (ui_mem_hdr_t *)malloc(sizeof(ui_mem_hdr_t) + (size ? size : 1));
    if(!h) return NULL;
    h->size = size;
    return h + 1;
}

void * lv_realloc_core(void * p, size_t new_size)
{
    ui_mem_hdr_t * h;
    void * q;
    if(!p) return lv_malloc_core(new_size);
    if(!new_size) { lv_free_core(p); return NULL; }
    h = ui_mem_hdr(p);
    q = lv_malloc_core(new_size);
    if(!q) return NULL;
    memcpy(q, p, h->size < new_size ? h->size : new_size);
    lv_free_core(p);
    return q;
}

void lv_free_core(void * p)
{
#if UI_MEM_QUARANTINE > 0
    if(!p) return;
    /* Push p into the ring, evicting the oldest block when either bound is
     * exceeded. The byte cap keeps big image/font buffers from pinning
     * hundreds of MB even while the block count is low. */
    if(s_q_count == UI_MEM_QUARANTINE) ui_quarantine_free_oldest();
    s_quarantine[s_q_head] = p;
    s_q_head = (s_q_head + 1) % UI_MEM_QUARANTINE;
    s_q_count++;
    s_q_bytes += ((ui_mem_hdr_t *)p - 1)->size;
    while(UI_MEM_QUARANTINE_BYTES && s_q_bytes > UI_MEM_QUARANTINE_BYTES && s_q_count)
        ui_quarantine_free_oldest();
#else
    free(ui_mem_hdr(p));
#endif
}

lv_result_t lv_mem_test_core(void) { return LV_RESULT_OK; }
void lv_mem_monitor_core(lv_mem_monitor_t * mon_p)
{
    if(mon_p) memset(mon_p, 0, sizeof(*mon_p));
}

#endif /* _WIN32 || LV_STDLIB_CUSTOM */
