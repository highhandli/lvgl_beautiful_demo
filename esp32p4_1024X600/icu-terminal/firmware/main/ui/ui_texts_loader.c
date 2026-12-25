/* ui_texts_loader.c - runtime/dynamic text lookup with PSRAM support.
 * Loads P:ui_texts.txt at runtime; falls back to the embedded default table
 * if the runtime file is not available or is not valid UTF-8.
 */
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include "ui_texts_loader.h"
#include "lvgl.h"

#ifdef ESP_PLATFORM
#include "esp_heap_caps.h"
static void * ui_texts_alloc(size_t s)
{
    void * p = heap_caps_malloc(s, MALLOC_CAP_SPIRAM);
    if(!p) p = heap_caps_malloc(s, MALLOC_CAP_INTERNAL);
    return p;
}
static void * ui_texts_realloc(void * p, size_t s)
{
    /* caps flags combine as AND — SPIRAM|INTERNAL is impossible, so a single
     * heap_caps_realloc with both flags always fails. Try SPIRAM first, then
     * fall back to internal RAM (matches ui_texts_alloc). */
    void * n = heap_caps_realloc(p, s, MALLOC_CAP_SPIRAM);
    if(!n) n = heap_caps_realloc(p, s, MALLOC_CAP_INTERNAL);
    return n;
}
static void ui_texts_free(void * p)
{
    heap_caps_free(p);
}
#else
#define ui_texts_alloc(s) malloc(s)
#define ui_texts_realloc(p, s) realloc((p), (s))
#define ui_texts_free(p) free(p)
#endif

#define UI_TEXTS_FILE "P:ui_texts.txt"

typedef struct {
    const char * key;
    const char * value;
} ui_text_entry_t;

static const ui_text_entry_t s_default_texts[] = {
    { "t_019eb6de", "\u62a4\u58eb\u547c\u53eb" },
    { "t_021b8ec8", "5 cmH2O" },
    { "t_02a0b1f7", "\u6f6e\u6c14\u91cf 480 mL\u547c\u5438 14 bpmPEEP 5 cmH2O" },
    { "t_02a46b23", "\u62a5\u8b66\u9608\u503c 300 mmHg" },
    { "t_06901ee7", "09:15 \u547c\u5438\u673a \u547c\u5438 24bpm \u5df2\u786e\u8ba4" },
    { "t_06d13296", "\u25cf \u7cfb\u7edf\u6b63\u5e38" },
    { "t_0fa92e71", "\u62a4\u58eb\u547c\u53eb \u00b7 \u5df2\u5f00\u542f" },
    { "t_11ed20e5", "168 mL \u00b7 68%" },
    { "t_17f29e42", "MEDIVEIL \u91cd\u75c7\u76d1\u62a4\u7ec8\u7aef" },
    { "t_193a52f0", "\u8fd1 30 \u5206\u949f \u8840\u6d41\u901f\u7387" },
    { "t_1da37b39", "\u25c0 \u8f93\u6db2\u63a7\u5236" },
    { "t_1e135f45", "\u5269\u4f59\u836f\u6db2" },
    { "t_1fa6b0a6", "\u6f6e\u6c14\u91cf 480 mL \u00b7 PEEP 5" },
    { "t_221437d8", "\u25b2 \u547c\u5438\u673a\u652f\u6301" },
    { "t_2752d357", "\u547c\u5438\u673a \u00b7 \u8fd0\u884c\u4e2d" },
    { "t_28767021", "\u9759\u97f3 \u00b7 \u672a\u5f00\u542f" },
    { "t_2ade0ed8", "\u25b6 \u542f\u52a8\u901a\u6c14" },
    { "t_2e990f89", "\u963b\u585e\u62a5\u8b66 \u00b7 \u5df2\u5f00\u542f" },
    { "t_316f1dcf", "\u5f53\u524d\u6a21\u5f0f \u00b7 SIMV" },
    { "t_31dfb5ad", "\u2713 \u4fdd\u5b58\u53c2\u6570" },
    { "t_322adaa9", "\u25c0 \u8f93\u6db2\u6cf5\u63a7\u5236" },
    { "t_32e6d3cb", "\u5371\u6025" },
    { "t_35ca5758", "\u963b\u585e\u62a5\u8b66" },
    { "t_377859e2", "\u672a\u5904\u7406 2" },
    { "t_38baf772", "\u9759\u97f3 60 \u79d2" },
    { "t_398070ea", " \u6025\u505c\u957f\u6309" },
    { "t_40bbef84", "\u7b5b\u9009 \u00b7 \u5168\u90e8" },
    { "t_40fc3ed6", "\u901f\u7387 42 mL/h \u00b7 \u5269\u4f59 168 mL" },
    { "t_55477494", "\u4eae\u5ea6 75 %" },
    { "t_56a8e5aa", " 09:41 \u8f93\u6db2\u7ba1\u963b\u585e \u5df2\u786e\u8ba4" },
    { "t_5b6e436e", "\u6a21\u5f0f \u00b7 SIMV" },
    { "t_5c55a679", "\u5168\u90e8" },
    { "t_5dcb083c", "\u2190 \u8fd4\u56de\u603b\u89c8" },
    { "t_5fdac2ea", "PSV" },
    { "t_683052b9", "09:41 \u8f93\u6db2\u6cf5 \u963b\u585e\u538b\u529b\u8d85\u9608 \u62a4\u58ebA\u5df2\u5904\u7406" },
    { "t_6975a3d7", "\u25b2 \u547c\u5438\u652f\u6301" },
    { "t_6a45a1fc", " \u53c2\u6570\u8bbe\u7f6e" },
    { "t_6fb07bc0", "\u26a0 \u62a5\u8b66\u8bb0\u5f55" },
    { "t_72a2fb1c", "\u9636\u6bb5 \u00b7 \u8f93\u6ce8\u8fdb\u884c\u4e2d" },
    { "t_74c0118a", "\u5df2\u6062\u590d 3" },
    { "t_754cd3e2", "\u5c4f\u5e55\u4eae\u5ea6" },
    { "t_7c7b44be", "\u25cf LIVE \u5b9e\u65f6\u91c7\u96c6\u4e2d" },
    { "t_7cc1f0d3", "42 mL/h" },
    { "t_84d19200", "PEEP \u8bbe\u5b9a" },
    { "t_853f7fd4", "\u26a0 08:50 \u7535\u6c60\u7535\u91cf\u4f4e" },
    { "t_8d5c7475", "\u5df2\u8f93\u5165 832 mL \u00b7 \u4f59 01:24" },
    { "t_91bb4364", "09:38 \u542f\u52a8\u8f93\u6ce8 09:20 \u66f4\u6362\u836f\u888b 08:55 \u62a5\u8b66\u5904\u7406" },
    { "t_9497bdbf", "\u4eca\u65e5\u65b0\u589e 5" },
    { "t_95ac0ce3", " \u590d\u4f4d" },
    { "t_979d23de", "\u25b6 \u542f\u52a8" },
    { "t_99fe37b2", "\u5f85\u5904\u7406\u62a5\u8b66" },
    { "t_a1335e48", "A/C" },
    { "t_a8b7a448", "\u8b66\u544a" },
    { "t_ac0c5fe4", "\u91cd\u70b9\uff1a\u963b\u585e\u62a5\u8b66\u9700\u957f\u6309\u786e\u8ba4\u9632\u6b62\u8bef\u89e6\u5c4f\u853d" },
    { "t_b23d9a53", "\u6ce2\u52a8 \u00b13 mL/h \u00b7 \u7a33\u5b9a" },
    { "t_bc26561e", "\u5e8a\u4f4d A-03 \u00b7 \u62a4\u58eb A" },
    { "t_bf91fff6", "\u4e0a\u9650 60 mL/h" },
    { "t_c097a6d8", "\u5b89\u5168\u9650\u503c" },
    { "t_c422f8ba", "\u25a0 \u505c\u6b62" },
    { "t_c50894b6", "08:50 \u76d1\u62a4\u4eea \u7535\u91cf 18% \u5df2\u6062\u590d" },
    { "t_c825a3ee", "14 bpm" },
    { "t_c847c165", "09:41 \u00b7 \u5e8a\u65c1 A" },
    { "t_caea5871", "CPAP" },
    { "t_cd088401", "\u2713 \u786e\u8ba4\u5904\u7406" },
    { "t_cee429be", "\u26a0 09:15 \u547c\u5438\u9891\u7387\u8d85\u4e0a\u9650" },
    { "t_df34c51d", "\u25a0 \u505c\u6b62\u901a\u6c14" },
    { "t_e245a8d4", "2 \u6761" },
    { "t_e592de55", "\u8f93\u6db2\u6cf5 \u00b7 \u8fd0\u884c\u4e2d" },
    { "t_e99c5e45", "\u547c\u5438\u6ce2\u5f62 30s" },
    { "t_eb9910ed", "SIMV" },
    { "t_efceeebf", "\u25cf \u8fd0\u884c\u4e2d" },
    { "t_f30ba0fd", "\u6d41\u901f\u8bbe\u5b9a" },
    { "t_f56c6c82", "\u63d0\u793a" },
    { "t_fbc248dc", "\u6d41\u901f\u4e0a\u9650" }
};
static const int s_default_count = 74;

static ui_text_entry_t * s_texts = (ui_text_entry_t *)s_default_texts;
static int s_count = 0;
static int s_loaded = 0;
static int s_using_default = 0;

static int ui_texts_is_valid_utf8(const char * s)
{
    while(*s) {
        unsigned char c = (unsigned char)*s;
        int n = 0;
        if(c < 0x80) n = 0;
        else if((c & 0xe0) == 0xc0) n = 1;
        else if((c & 0xf0) == 0xe0) n = 2;
        else if((c & 0xf8) == 0xf0) n = 3;
        else return 0;
        s++;
        for(int i = 0; i < n; i++) {
            if(!*s || ((*s) & 0xc0) != 0x80) return 0;
            s++;
        }
    }
    return 1;
}

static void ui_texts_unescape(char * dst, const char * src, size_t max)
{
    size_t i = 0, j = 0;
    while(src[j] && i < max - 1) {
        if(src[j] == '\\' && src[j+1]) {
            j++;
            if(src[j] == 'n') dst[i++] = '\n';
            else if(src[j] == 't') dst[i++] = '\t';
            else if(src[j] == 'r') dst[i++] = '\r';
            else dst[i++] = src[j];
            j++;
        } else {
            dst[i++] = src[j++];
        }
    }
    dst[i] = '\0';
}

/* x1: values are xor+base64 so the on-disk text table is not plaintext. */
static const unsigned char UI_TEXTS_XK[8] = {0x4C, 0x56, 0x47, 0x4C, 0x2D, 0x55, 0x49, 0x21};

static int _b64_val(char c)
{
    if(c >= 'A' && c <= 'Z') return c - 'A';
    if(c >= 'a' && c <= 'z') return c - 'a' + 26;
    if(c >= '0' && c <= '9') return c - '0' + 52;
    if(c == '+') return 62;
    if(c == '/') return 63;
    return -1;
}

static size_t ui_texts_decode_x1(const char * in, char * out, size_t out_sz)
{
    size_t i = 0, o = 0;
    while(in[i] && in[i] != '=' && o + 3 < out_sz) {
        int a = _b64_val(in[i]), b = _b64_val(in[i+1]);
        int c = _b64_val(in[i+2]), d = _b64_val(in[i+3]);
        if(a < 0 || b < 0) break;
        unsigned trip = ((unsigned)a << 18) | ((unsigned)b << 12)
                      | ((unsigned)(c < 0 ? 0 : c) << 6)
                      | (unsigned)(d < 0 ? 0 : d);
        out[o] = (char)(((trip >> 16) & 0xFF) ^ UI_TEXTS_XK[o % 8]); o++;
        if(c >= 0) { out[o] = (char)(((trip >> 8) & 0xFF) ^ UI_TEXTS_XK[o % 8]); o++; }
        if(d >= 0) { out[o] = (char)((trip & 0xFF) ^ UI_TEXTS_XK[o % 8]); o++; }
        i += (c < 0) ? 2 : (d < 0 ? 3 : 4);
    }
    out[o] = '\0';
    return o;
}

static int ui_texts_add(const char * key, const char * value)
{
    if(!key || !value) return -1;
    size_t kl = strlen(key) + 1;
    size_t vl = strlen(value) + 1;
    ui_text_entry_t * tmp = (ui_text_entry_t *)ui_texts_realloc((void *)s_texts, (s_count + 1) * sizeof(ui_text_entry_t));
    if(!tmp) return -1;
    s_texts = tmp;
    char * kbuf = (char *)ui_texts_alloc(kl);
    char * vbuf = (char *)ui_texts_alloc(vl);
    if(!kbuf || !vbuf) {
        if(kbuf) ui_texts_free(kbuf);
        if(vbuf) ui_texts_free(vbuf);
        return -1;
    }
    memcpy(kbuf, key, kl);
    if(strncmp(value, "x1:", 3) == 0) {
        /* x1: is the packed form — even when the payload is empty the
         * decoded value is an empty string, never the literal "x1:". */
        char * dec = (char *)ui_texts_alloc(vl);
        if(dec) {
            ui_texts_decode_x1(value + 3, dec, vl);
            ui_texts_unescape(vbuf, dec, vl);
            ui_texts_free(dec);
        } else {
            vbuf[0] = '\0';
        }
    } else {
        ui_texts_unescape(vbuf, value, vl);
    }
    s_texts[s_count].key = kbuf;
    s_texts[s_count].value = vbuf;
    s_count++;
    return 0;
}

static void ui_texts_load(void)
{
    if(s_loaded) return;
    s_loaded = 1;

    s_texts = (ui_text_entry_t *)s_default_texts;
    s_count = s_default_count;
    s_using_default = 1;

    lv_fs_file_t f;
    memset(&f, 0, sizeof(f));
    if(lv_fs_open(&f, UI_TEXTS_FILE, LV_FS_MODE_RD) != LV_FS_RES_OK) {
        return;
    }

    uint32_t file_size = 0;
    if(lv_fs_seek(&f, 0, LV_FS_SEEK_END) != LV_FS_RES_OK ||
       lv_fs_tell(&f, &file_size) != LV_FS_RES_OK ||
       lv_fs_seek(&f, 0, LV_FS_SEEK_SET) != LV_FS_RES_OK ||
       file_size == 0) {
        lv_fs_close(&f);
        return;
    }

    char * buf = (char *)ui_texts_alloc(file_size + 1);
    if(!buf) {
        lv_fs_close(&f);
        return;
    }
    uint32_t br = 0;
    if(lv_fs_read(&f, buf, file_size, &br) != LV_FS_RES_OK || br != file_size) {
        ui_texts_free(buf);
        lv_fs_close(&f);
        return;
    }
    buf[br] = '\0';
    lv_fs_close(&f);

    /* Whole-file packed form: "x1f:" + base64(xor(inner plain-format text)).
     * A shipped table then reads as one opaque blob — no greppable keys or
     * line structure — while the decoded interior stays the plain
     * key<tab>value format (per-value x1: entries still decode inside). */
    if(strncmp(buf, "x1f:", 4) == 0) {
        char * dec = (char *)ui_texts_alloc(file_size + 8);
        if(!dec) { ui_texts_free(buf); return; }
        ui_texts_decode_x1(buf + 4, dec, file_size + 7);
        ui_texts_free(buf);
        buf = dec;
    }

    if(!ui_texts_is_valid_utf8(buf)) {
        LV_LOG_WARN("ui_texts: %s is not valid UTF-8, using defaults", UI_TEXTS_FILE);
        ui_texts_free(buf);
        return;
    }

    // switch from static default to dynamic table
    s_texts = NULL;
    s_count = 0;
    s_using_default = 0;

    char * p = buf;
    while(*p) {
        char * end = p;
        while(*end && *end != '\n' && *end != '\r') end++;
        char term = *end;
        *end = '\0';
        while(*p == ' ' || *p == '\t') p++;
        if(*p && *p != '#') {
            char * tab = p;
            while(*tab && *tab != '\t') tab++;
            if(*tab == '\t') {
                *tab = '\0';
                char * v = tab + 1;
                ui_texts_add(p, v);
            }
        }
        p = end;
        if(term) p++;
        if(*p == '\n' || *p == '\r') p++;
    }
    ui_texts_free(buf);

    if(s_count == 0) {
        s_texts = (ui_text_entry_t *)s_default_texts;
        s_count = s_default_count;
        s_using_default = 1;
    }
}

const char * ui_texts_get(const char * key)
{
    if(!key) return "";
    ui_texts_load();
    for(int i = 0; i < s_count; i++) {
        if(strcmp(s_texts[i].key, key) == 0)
            return s_texts[i].value;
    }
    /* Never leak the lookup key onto the screen — a t_xxxxxx token is a
     * resource-table artifact, not displayable text. */
    return "";
}

void ui_texts_reset_cache(void)
{
    if(!s_using_default && s_texts) {
        for(int i = 0; i < s_count; i++) {
            ui_texts_free((void *)s_texts[i].key);
            ui_texts_free((void *)s_texts[i].value);
        }
        ui_texts_free((void *)s_texts);
    }
    s_texts = (ui_text_entry_t *)s_default_texts;
    s_count = s_default_count;
    s_using_default = 1;
    s_loaded = 0;
}

void ui_texts_join(char * buf, size_t buf_sz, ...)
{
    va_list ap;
    const char * key;
    if(!buf || buf_sz == 0) return;
    va_start(ap, buf_sz);
    buf[0] = 0;
    while((key = va_arg(ap, const char *)) != NULL) {
        const char * v = ui_texts_get(key);
        size_t left;
        if(buf[0]) {
            left = buf_sz - strlen(buf) - 1;
            if(left) strncat(buf, "\n", left);
        }
        left = buf_sz - strlen(buf) - 1;
        if(v && left) strncat(buf, v, left);
    }
    va_end(ap);
}

void ui_table_fill(lv_obj_t * table, const char * text)
{
    /* Row separator '\n'; cell separator '\t' (',' when the source text is
     * CSV-shaped). Grid is capped at 32x16 — the configured row/col counts
     * already bound what LVGL renders. */
    int r = 0, c = 0, ci = 0;
    char cell[96];
    if(!table || !text) return;
    while(*text && r < 32) {
        char ch = *text++;
        if(ch == '\n' || ch == '\t' || ch == ',') {
            cell[ci] = 0;
            if(c < 16) lv_table_set_cell_value(table, r, c, cell);
            ci = 0;
            if(ch == '\n') { r++; c = 0; } else c++;
        } else if(ci < (int)sizeof(cell) - 1) {
            cell[ci++] = ch;
        }
    }
    if(ci && r < 32 && c < 16) {
        cell[ci] = 0;
        lv_table_set_cell_value(table, r, c, cell);
    }
}
