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
    { "t_01d7df3d", "\u7eff\u5b85 \u00b7 \u5ba2\u9910\u5385" },
    { "t_1209d188", "\u56fa\u4ef6 V2.4 \u00b7 \u7f51\u7edc\u5df2\u8fde\u63a5" },
    { "t_197fb964", "\u7a7a\u6c14 \u4f18 \u00b7 PM2.5 18" },
    { "t_1d2b29e4", "\u65e9\u6668 06:30 24\u2103" },
    { "t_24471f69", "24.5\u2103" },
    { "t_28420fb1", "\u79bb\u5bb6\u4fdd\u62a4 \u00b7 \u5df2\u5f00\u542f" },
    { "t_2b8660c2", "\u4e00\u5468\u5ba4\u6e29\u8fbe\u6807\u7387 66%" },
    { "t_2e9a10df", "\u4eae\u5ea6 70%" },
    { "t_390e3788", "PM2.5  18 \u00b5g/m\u00b3" },
    { "t_39cf0002", "07:42 \u5468\u56db" },
    { "t_3a14a3c2", "\u2190 \u8fd4\u56de" },
    { "t_415677bd", "\u65b0\u98ce" },
    { "t_4e038d00", "\u8fd1 6 \u5c0f\u65f6\u5ba4\u6e29\u8d8b\u52bf" },
    { "t_5062cd3d", "\u26a0 \u957f\u6309\u6062\u590d\u51fa\u5382\u8bbe\u7f6e" },
    { "t_51ba19f9", "23 \u2103" },
    { "t_53baea61", "\u98ce\u91cf 60%" },
    { "t_542afa8a", "\u5f3a\u529b\u51c0\u5316" },
    { "t_5e4ed88d", "23\u2103" },
    { "t_5ec713c8", "\u53bb\u65b0\u98ce" },
    { "t_6393a7c3", "\u5ba2\u9910\u5385\u6e29\u63a7" },
    { "t_65546fd5", "\u2713 \u4fdd\u5b58\u8ba1\u5212" },
    { "t_6b96162f", "\u591c\u95f4 22:30 23\u2103" },
    { "t_6f743af0", "\u25cf \u8212\u9002 \u00b7 \u5ba2\u5385 24.5\u2103 / \u6e7f\u5ea6 48%" },
    { "t_72726d88", "\u4e2d\u6587" },
    { "t_7ab8ff2f", "\u5236\u51b7" },
    { "t_7eb336e4", "\u81ea\u52a8" },
    { "t_7f87ad1c", "\u98ce\u901f 60%" },
    { "t_88b023f2", "\u25cf \u51c0\u5316\u4e2d \u00b7 \u81ea\u52a8" },
    { "t_8ae71746", "\u5f00\u5ea6 42%" },
    { "t_8b307f25", "PM2.5 \u5c0f\u65f6\u8d8b\u52bf" },
    { "t_91980a98", "\u5f3a\u529b\u6a21\u5f0f" },
    { "t_92312a83", "\u9762\u677f\u8bbe\u7f6e" },
    { "t_93112c23", "\u53bb\u8bbe\u7f6e" },
    { "t_96ba5739", "\u5171 3 \u6761\u8ba1\u5212 \u00b7 \u4eca\u65e5\u5df2\u6267\u884c 1 \u6761" },
    { "t_9f2ef0fc", "CO2  680 ppm" },
    { "t_a14f23af", "\u65e5\u7a0b" },
    { "t_a318c242", "+" },
    { "t_af0a1639", "70%" },
    { "t_b3aa2193", "\u5348\u95f4 12:00 26\u2103" },
    { "t_b802138f", "\u53bb\u6e29\u63a7" },
    { "t_ba0b62dd", "\u25cf \u8fd0\u884c\u4e2d \u00b7 \u5236\u51b7" },
    { "t_ba118bf7", "English" },
    { "t_bd3eb6b2", "\u6e29\u63a7" },
    { "t_c5c0af80", "\u5236\u70ed" },
    { "t_cde510b1", "\u5b9e\u65f6\u529f\u7387 1.24 kW \u25bc6%" },
    { "t_ce599bf0", "\u5916\u51fa\u6a21\u5f0f" },
    { "t_d0486479", "\u5b9a\u65f6\u8ba1\u5212" },
    { "t_d0ff5100", "\u25cf \u5df2\u542f\u7528 \u00b7 \u65e9 06:30 \u5347\u6e29\u81f3 24\u2103" },
    { "t_d3a74b12", "\u9001\u98ce" },
    { "t_d9bbb015", "\u6309\u952e\u97f3 \u00b7 \u5df2\u5f00\u542f" },
    { "t_df3d58c7", "\u8bbe\u7f6e" },
    { "t_e0f10c3a", "\u2713 \u81ea\u52a8\u8054\u52a8\u5df2\u5f00" },
    { "t_e9c47046", "\u76ee\u6807 23\u2103 \u00b7 \u5236\u51b7" },
    { "t_f6f7583f", "\u65b0\u98ce\u51c0\u5316" },
    { "t_fa85a88e", "\u5927\u5b57\u6a21\u5f0f" }
};
static const int s_default_count = 55;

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
