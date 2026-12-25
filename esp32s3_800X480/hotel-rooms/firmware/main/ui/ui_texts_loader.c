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
    { "t_06d13296", "\u25cf \u7cfb\u7edf\u6b63\u5e38" },
    { "t_0843740f", "\u5f00\u542f\u540e\u6309\u623f\u6001\u81ea\u52a8\u8c03\u8282" },
    { "t_0cbc1ba1", "\u514d\u6253\u6270\u6a21\u5f0f" },
    { "t_0de9ab46", "\u25c6 \u573a\u666f\u5feb\u6377 \u00b7 1208 \u623f" },
    { "t_0faed542", "\u8bbe\u5b9a 24\u2103 \u00b7 \u5236\u51b7" },
    { "t_1deb052b", "\u7a7a\u8c03\u7bb1 \u00b7 \u5ba2\u623f\u4e3b\u63a7" },
    { "t_277772d2", "\u25cf \u670d\u52a1\u5728\u7ebf" },
    { "t_27fc14c0", "\u8fd1 6 \u5c0f\u65f6\u5ba4\u6e29\u66f2\u7ebf" },
    { "t_2cb9c344", "\u670d\u52a1\u547c\u53eb \u00b7 \u672a\u63d0\u4ea4" },
    { "t_2cf10254", "\u5ba4\u6e29\u5e73\u7a33\uff0c\u65e0\u9700\u5e72\u9884" },
    { "t_3667bafa", "\u4e2d\u6587 / EN" },
    { "t_39c84c41", "\u89e3\u9664\u547c\u53eb" },
    { "t_3a14a3c2", "\u2190 \u8fd4\u56de" },
    { "t_3b147393", "\u6062\u590d\u9ed8\u8ba4\u8bbe\u7f6e" },
    { "t_3fabe81a", "70 %" },
    { "t_3fd47edc", "\u5173\u95ed" },
    { "t_41fc7cdd", "\u25b6 \u79bb\u5f00" },
    { "t_449fd8d3", "\u7a97\u5e18\u63a7\u5236" },
    { "t_46c63c77", "\u7a7a\u6c14 \u4f18" },
    { "t_49183c92", "\u25c6 \u6e29\u63a7\u8c03\u8282 \u00b7 1208 \u623f" },
    { "t_499ab595", "\u95e8\u94c3 \u9759\u97f3" },
    { "t_4baeeda6", "\u4e3b\u706f \u5df2\u5f00\u542f" },
    { "t_54b0a340", "\u8bf7\u5373\u626b \u00b7 \u672a\u547c\u53eb" },
    { "t_56410fc6", "\u542f\u52a8" },
    { "t_5ae35335", "\u673a\u7ec4\u8fd0\u884c\u4e2d" },
    { "t_5b137770", "\u2600 \u660e\u4eae" },
    { "t_5dfa51ac", "\u623f\u6001 \u00b7 \u5165\u4f4f\u4e2d" },
    { "t_62580470", "\u7eff\u82af\u667a\u6167\u9152\u5e97\u5ba2\u623f\u9762\u677f \u00b7 \u56fa\u4ef6 v2.4.1\n\u623f\u53f7 1208 \u00b7 \u5df2\u63a5\u5165\u9152\u5e97\u5ba2\u63a7\u7cfb\u7edf" },
    { "t_62bf41e1", "\u25cf \u5728\u7ebf 3 \u53f0 \u00b7 \u5ba4\u6e29 23\u2103" },
    { "t_73f997ef", "\u670d\u52a1\u547c\u53eb" },
    { "t_754cd3e2", "\u5c4f\u5e55\u4eae\u5ea6" },
    { "t_7f72f06a", "\u573a\u666f" },
    { "t_802e6de4", "\u62d6\u52a8\u6ed1\u5757\u5fae\u8c03\u5f53\u524d\u573a\u666f\u4eae\u5ea6" },
    { "t_830410bd", "\u2605 \u9605\u8bfb" },
    { "t_83d38a96", "\u8fd0\u884c\u6a21\u5f0f \u00b7 \u5236\u51b7\u9001\u98ce\u4e2d" },
    { "t_8b5bc797", "\u6e29\u5ea6\u504f\u5dee\u8d85 2\u2103 \u81ea\u52a8\u63d0\u793a" },
    { "t_900fc12e", "\u25c6 \u9762\u677f\u8bbe\u7f6e \u00b7 1208 \u623f" },
    { "t_92fe0de6", "\u8fd0\u884c\u4e2d \u00b7 \u9001\u98ce 3 \u6863" },
    { "t_95ac0ce3", "\u590d\u4f4d" },
    { "t_9cabb217", "\u514d\u6253\u6270" },
    { "t_9f6fee1a", "\u8bed\u8a00" },
    { "t_a005e5ce", "\u706f\u5149 3 \u8def" },
    { "t_a0823e7e", "\u4eae\u5ea6 90 %" },
    { "t_a08742a8", "\u2601 \u7761\u7720" },
    { "t_a33db573", "\u603b\u89c8" },
    { "t_a8a98973", "\u8bf7\u5373\u626b" },
    { "t_aabeaf86", "\u514d\u6253\u6270 \u00b7 \u5df2\u5173\u95ed" },
    { "t_ae8e2b65", "\u62d6\u52a8\u8c03\u8282 16\u2103 ~ 30\u2103" },
    { "t_af68e54c", "\u4e3b\u706f\u4eae\u5ea6" },
    { "t_b1b4e50c", "\u63d0\u793a\u97f3\u91cf" },
    { "t_bd3eb6b2", "\u6e29\u63a7" },
    { "t_be085cdb", "\u4eca\u65e5\u6e05\u626b\u5df2\u5b8c\u6210 \u00b7 \u5e03\u8349\u66f4\u6362" },
    { "t_bf26d98c", "\u6700\u4f4e 21\u2103" },
    { "t_c582a8d3", "\u547c\u53eb\u524d\u53f0" },
    { "t_c771248e", "\u6253\u5f00" },
    { "t_c874c2d6", "24 \u2103" },
    { "t_c93cb8e2", "\u8bbe\u5b9a\u6e29\u5ea6" },
    { "t_ca4d973c", "\u505c\u6b62" },
    { "t_ccacc1cb", "\u6700\u9ad8 25\u2103" },
    { "t_cf698a73", "\u5747\u6e29 23\u2103" },
    { "t_d1db1653", "\u95e8\u9501 \u5df2\u95ed\u9501" },
    { "t_d53325a9", "\u91cd\u542f\u9762\u677f" },
    { "t_d6d47d1d", "\u5f53\u524d\u573a\u666f \u00b7 \u660e\u4eae" },
    { "t_d707a012", "\u81ea\u52a8\u6e29\u63a7" },
    { "t_df3d58c7", "\u8bbe\u7f6e" },
    { "t_df49a080", "\u25c6 \u5ba2\u623f\u9762\u677f \u00b7 1208 \u623f" },
    { "t_e4191393", "\u8fdb\u5165\u6e29\u63a7\u8c03\u8282" },
    { "t_e72af58d", "45 %" },
    { "t_e72ece54", "\u5ba4\u6e29 23\u2103" },
    { "t_ec309ab2", "\u670d\u52a1" },
    { "t_f54520d5", "\u7a97\u5e18 \u00b7 \u5df2\u6253\u5f00" },
    { "t_f5453cd9", "\u25c6 \u5ba2\u623f\u670d\u52a1 \u00b7 1208 \u623f" },
    { "t_fe15f151", "PM2.5 12 g" }
};
static const int s_default_count = 73;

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
