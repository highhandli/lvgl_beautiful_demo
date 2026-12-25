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
    { "t_008cc55b", "\u25cf \u8fd0\u884c\u4e2d \u00b7 1450 rpm" },
    { "t_04071afb", "\u77ac\u65f6\u6d41\u91cf 1260 m\u00b3/h" },
    { "t_057a12b3", "\u8c03\u5ea6\u6a21\u5f0f \u00b7 \u81ea\u52a8" },
    { "t_0806172f", "\u5168\u7ad9\u590d\u4f4d" },
    { "t_0f9c70b1", "\u84dd\u8272 \u00b7 \u4e0a\u6e38\u96e8\u91cf 18mm \u6301\u7eed\u4e0a\u5347" },
    { "t_0fdd92fb", "\u25cf \u7ad9\u63a7\u5728\u7ebf \u00b7 \u6c34\u4f4d\u6b63\u5e38" },
    { "t_14ac1ac9", "\u2192 \u95f8\u6cf5\u63a7\u5236" },
    { "t_14adf978", "\u5f00\u5ea6 78%" },
    { "t_17533455", "\u5f53\u524d\u9875 \u00b7 \u603b\u89c8" },
    { "t_17c56694", "\u2192 \u6c5b\u60c5\u544a\u8b66" },
    { "t_1a81c681", "\u95f8\u6cf5\u63a7\u5236" },
    { "t_1e0104fb", "\u7ea2\u8272 \u00b7 \u6cf5\u524d\u6c60\u6c34\u4f4d 3.9m \u903c\u8fd1\u8b66\u6212" },
    { "t_22850354", "\u8fdb\u6c34\u7535\u52a8\u9600" },
    { "t_26beebc4", "\u6025\u505c\u5373\u6309\u5373\u505c\u590d\u4f4d\u540e\u91cd\u65b0\u542f\u673a" },
    { "t_304417b0", "\u96c6\u6c34\u4e95\u6db2\u4f4d 62% \u00b7 \u672a\u8fbe\u542f\u6cf5\u9608\u503c" },
    { "t_369db608", "\u5904\u7406\u52a8\u4f5c\u4f18\u5148\u4e8e\u5ffd\u7565\u786e\u8ba4\u540e\u8bb0\u5f55\u5f52\u6863" },
    { "t_37bba41f", "\u25cb \u5f85\u673a \u00b7 0 rpm" },
    { "t_38577092", "2 \u53f7\u6cf5 \u00b7 \u8fd0\u884c\u4e2d" },
    { "t_3fd47edc", "\u5173\u95ed" },
    { "t_4188f74a", "\u25c0 \u8fd4\u56de" },
    { "t_4bc8a704", "\u4ec5\u7ea2\u8272\u6c5b\u60c5" },
    { "t_56410fc6", "\u542f\u52a8" },
    { "t_5c55a679", "\u5168\u90e8" },
    { "t_5c86e8c0", "\u9ec4\u8272 \u00b7 2 \u53f7\u6cf5\u7535\u673a\u6e29\u5347\u504f\u9ad8 \u00b7 \u5df2\u786e\u8ba4" },
    { "t_67597af8", "\u4eca\u65e5\u7d2f\u8ba1 8420 m\u00b3" },
    { "t_7a7397b4", "\u25c6 \u897f\u6e20\u53d6\u6c34\u6cf5\u7ad9" },
    { "t_7aa70ea6", "24h \u6c34\u4f4d\u8d8b\u52bf" },
    { "t_7eb336e4", "\u81ea\u52a8" },
    { "t_8b0c701c", "\u25cf \u81ea\u52a8\u8c03\u5ea6\u5df2\u5f00\u542f \u00b7 \u6309\u6c34\u4f4d\u8054\u9501\u542f\u505c" },
    { "t_8da97ddd", "\u5f00\u542f" },
    { "t_95ac0ce3", "\u590d\u4f4d" },
    { "t_9853f4ef", "\u25c6 \u6c5b\u60c5\u544a\u8b66\u4e2d\u5fc3" },
    { "t_a0eb0dc4", "\u76ee\u6807\u5f00\u5ea6 78% \u00b7 \u786e\u8ba4\u540e\u4e0b\u53d1" },
    { "t_a4091d5d", "\u6c5b\u60c5\u544a\u8b66" },
    { "t_a7dee121", "\u25c6 \u95f8\u6cf5\u63a7\u5236\u53f0" },
    { "t_aa692b1b", "\u25cf \u5f00\u5ea6\u8c03\u8282\u4e2d" },
    { "t_aeb850e1", "\u2713 \u786e\u8ba4\u5df2\u5904\u7406" },
    { "t_b9b2a0f8", "\u26a0 \u6025\u505c\u5168\u7ad9" },
    { "t_bfdae3d8", "1 \u53f7\u6cf5 \u00b7 \u8fd0\u884c\u4e2d" },
    { "t_ca4d973c", "\u505c\u6b62" },
    { "t_cef15338", "\u8fd1 6h \u6c34\u4f4d\u62ac\u5347" },
    { "t_cf80f51e", "\u25cf \u6a59\u8272 \u00b7 \u5357\u6e20\u6c34\u4f4d\u8d85\u9650 \u00b7 \u6e20\u9996\u7ad9 06:42" },
    { "t_d2040e2b", "07:20 \u5468\u56db" },
    { "t_d929f9d3", "\u901a\u98ce\u673a \u00b7 \u5f85\u673a" },
    { "t_e0ccc1da", "\u7b5b\u9009 \u00b7 \u5168\u90e8\u7ea7\u522b" },
    { "t_e420b635", "\u672a\u5904\u7406 3 \u00b7 \u4eca\u65e5\u65b0\u589e 5 \u00b7 \u5df2\u6062\u590d 12" },
    { "t_e7f0c531", "\u786e\u8ba4\u4e0b\u53d1\u5f00\u5ea6" },
    { "t_f0b2520e", "\u673a\u7ec4\u8fd0\u884c\u6982\u89c8" },
    { "t_fabf9451", "\u6cf5\u623f\u901a\u98ce\u673a" },
    { "t_fc4652a1", "\u8fdb\u6c34\u9600 \u00b7 \u5f00 78%" },
    { "t_fccc4703", "1 \u53f7\u53d6\u6c34\u6cf5" },
    { "t_fd787f52", "\u524d\u6c60\u6c34\u4f4d 3.42 m" }
};
static const int s_default_count = 52;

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
