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
    { "t_0649e758", "\u25cf \u5371\u6025 \u00b7 BED-12 SpO 91% \u00b7 06:38" },
    { "t_06e315d8", "08:00 \u533b\u5631\u6838\u5bf9 \u271308:15 \u8f93\u6db2\u6cf5\u6302\u8f7d \u271308:20 \u542f\u52a8\u8f93\u6ce8\uff08\u8fdb\u884c\u4e2d\uff0908:50 \u5de1\u89c6\u8bb0\u5f55\uff08\u672a\u5f00\u59cb\uff09" },
    { "t_099eb816", "\u2713 \u786e\u8ba4\u5173\u6ce8\u6807\u8bb0" },
    { "t_09eaec4f", "\u67e5\u770b\u8bbe\u5907\u7ba1\u7406 \u25b6" },
    { "t_154af4db", "\u8f93\u6ce8\u901f\u7387 42 mL/h" },
    { "t_1b1240ba", "\u5728\u7ebf\u7387 86% \u00b7 2 \u53f0\u8fd0\u884c / 1 \u53f0\u5f85\u673a / 1 \u53f0\u7ef4\u62a4" },
    { "t_1b92ed81", "\u544a\u8b66\u4e2d\u5fc3" },
    { "t_2310d021", "\u25b6 \u542f\u52a8\u6c27\u538b\u76d1\u6d4b" },
    { "t_28dc44c1", "\u5371\u9669\u64cd\u4f5c\uff1a\u786e\u8ba4\u5904\u7406\u524d\u8bf7\u81f3\u5e8a\u65c1\u590d\u6838" },
    { "t_2bc57ebd", "\u60a3\u8005\u76d1\u62a4 \u00b7 \u75c5\u533a\u5e8a\u4f4d\u603b\u89c8" },
    { "t_2d0ea51b", "\u67e5\u770b BED-12 \u76d1\u62a4\u8be6\u60c5" },
    { "t_2d96acf2", "\u25b6 BED-07 \u60a3\u8005\u4e59 \u00b7 \u7a33\u5b9a" },
    { "t_3138dd6f", "\u25a0 \u505c\u6b62\u4f9b\u6c27" },
    { "t_32e6d3cb", "\u5371\u6025" },
    { "t_34533e7d", "\u25b6 \u542f\u52a8\u76d1\u62a4\u4eea" },
    { "t_3608206b", "\u25c7 \u8f93\u6ce8\u6cf5\u5df2\u590d\u4f4d \u00b7 \u5f85\u547d" },
    { "t_3c0c87d5", "\u63d0\u793a\uff1aBED-12 \u60a3\u8005\u7532 SpO \u4f4e\u4e8e 92% \u9608\u503c\uff0c\u4f18\u5148\u5de1\u89c6" },
    { "t_3e1a2cdc", "BED-12 \u60a3\u8005\u7532 HR 118 SpO 91%" },
    { "t_3e63e132", "\u8bbe\u5907\u5728\u7ebf\u7387   86%" },
    { "t_3fdc63d4", "\u75c5\u533a\u6a21\u5f0f \u00b7 \u65e5\u95f4\u5e38\u89c4" },
    { "t_434c9b5a", "86" },
    { "t_4564c590", "\u25c7 \u590d\u4f4d\u6c27\u538b\u76d1\u6d4b" },
    { "t_48e01ef8", "\u76d1\u62a4\u4eea BED-12" },
    { "t_4b6e4c13", "\u6c27\u538b BED-07" },
    { "t_514ff92b", "\u62a4\u7406\u4efb\u52a1   5 \u9879" },
    { "t_5327df5d", "\u591c\u95f4\u9759\u97f3" },
    { "t_553f7ebe", "\u25b6 \u542f\u52a8\u8f93\u6ce8" },
    { "t_5780f2c1", "\u25c7 \u590d\u4f4d\u76d1\u62a4\u4eea" },
    { "t_58a44868", "ICU \u75c5\u533a\u534f\u540c\u5de5\u4f5c\u53f0" },
    { "t_5c2ff912", "\u2713 \u5904\u7406\u5371\u6025\u544a\u8b66" },
    { "t_5c34db8f", "\u7b5b\u9009\u7ea7\u522b\uff1a\u5168\u90e8\u7ea7\u522b" },
    { "t_5dcb083c", "\u2190 \u8fd4\u56de\u603b\u89c8" },
    { "t_6b84a3b3", "\u65e5\u95f4\u6a21\u5f0f\uff1a\u544a\u8b66\u97f3\u5168\u7ea7\uff0c\u4ea4\u63a5\u73ed\u63d0\u9192\u5f00\u542f" },
    { "t_73475cb4", "42" },
    { "t_76494f4a", "\u672a\u5904\u7406 2 \u6761 \u00b7 \u4eca\u65e5\u65b0\u589e 6" },
    { "t_76cec746", "\u5728\u5e8a\u60a3\u8005   8 \u5e8a" },
    { "t_7dd6731c", "\u786e\u8ba4\u8b66\u544a\u544a\u8b66" },
    { "t_7e708dd4", "\u8bbe\u5907\u7ba1\u7406" },
    { "t_7eebb42d", "\u25b6 BED-12 \u60a3\u8005\u7532 \u00b7 \u91cd\u70b9\u5173\u6ce8" },
    { "t_7f32d963", "\u98ce\u9669\u7b5b\u9009" },
    { "t_80843235", "\u25cf \u63d0\u793a \u00b7 BED-07 \u6821\u51c6\u5230\u671f \u00b7 06:20" },
    { "t_81f9b555", "\u5168\u90e8\u7ea7\u522b" },
    { "t_8244ceb7", "\u524d\u5f80\u544a\u8b66\u4e2d\u5fc3 \u25b6" },
    { "t_852e5348", "\u25cf \u8b66\u544a \u00b7 BED-12 \u8f93\u6db2\u6cf5\u963b\u585e \u00b7 06:35" },
    { "t_8841dc3a", "\u533b\u5631\u4efb\u52a1" },
    { "t_8c2bab44", "\u91cd\u70b9\u5173\u6ce8 2 \u5e8a" },
    { "t_8d12fc0d", " \u6682\u505c" },
    { "t_8eead586", "\u75c5\u533a\u5b9e\u65f6\u751f\u547d\u4f53\u5f81\u8d8b\u52bf\uff08HR / SpO\uff09" },
    { "t_93b227b6", "\u5168\u90e8\u5e8a\u4f4d" },
    { "t_93cfae5d", "\u67e5\u770b\u8bbe\u5907\u8be6\u60c5 \u25b6" },
    { "t_93eb9937", "\u5f85\u5904\u7406\u544a\u8b66   2 \u6761" },
    { "t_96c1f684", "\u9ad8\u98ce\u9669" },
    { "t_978ea905", "\u533b\u5631\u4efb\u52a1 \u00b7 \u8f93\u6db2\u6cf5\u6267\u884c" },
    { "t_9c51fdd6", "06:40  \u5468\u56db" },
    { "t_9c78fceb", "\u8fd4\u56de\u60a3\u8005\u76d1\u62a4" },
    { "t_a33db573", "\u603b\u89c8" },
    { "t_a726525e", "\u60a3\u8005\u76d1\u62a4" },
    { "t_a8652f6e", "\u533b\u5631\u4efb\u52a1 \u25b6" },
    { "t_a8656f5a", "BED-12 \u98ce\u9669\u6807\u8bb0" },
    { "t_a8b7a448", "\u8b66\u544a" },
    { "t_b68e7674", "\u5f85\u6267\u884c \u00b7 \u590d\u4f4d\u5b8c\u6210" },
    { "t_becfbebc", "\u91cd\u70b9\u5173\u6ce8" },
    { "t_c34927f8", "\u544a\u8b66\u4e2d\u5fc3 \u00b7 \u75c5\u533a\u4e8b\u4ef6" },
    { "t_c422f8ba", "\u25a0 \u505c\u6b62" },
    { "t_cbc371ed", "\u7ea7\u522b\u7b5b\u9009" },
    { "t_cdf4fd23", "\u25c7 \u590d\u4f4d" },
    { "t_d242b14f", "\u76d1\u62a4\u4eea BED-12 \u00b7 \u8fd0\u884c\u4e2d \u00b7 25 fps" },
    { "t_d4ab272c", "\u8f93\u6ce8\u6cf5 BED-12" },
    { "t_de442ab4", "\u7ef4\u62a4\u63d0\u9192\uff1a\u6c27\u538b BED-07 \u5df2\u8fd0\u884c 720 h\u5efa\u8bae 72 h \u5185\u6821\u51c6" },
    { "t_eeeeafbf", "\u26a0 \u5feb\u901f\u8fdb\u5165\u544a\u8b66\u4e2d\u5fc3" },
    { "t_f2c4c11f", "91%" },
    { "t_f56c6c82", "\u63d0\u793a" },
    { "t_f8efa2ca", "\u25a0 \u505c\u6b62\u76d1\u62a4\u4eea" },
    { "t_f93542b5", "\u8bbe\u5907\u7ba1\u7406 \u00b7 \u5728\u7ebf\u7387 86%" }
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
