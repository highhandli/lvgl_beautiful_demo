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
    { "t_0a35eacd", "14.2 kWh" },
    { "t_0a6c337d", "\u9a7e\u9a76\u6a21\u5f0f" },
    { "t_0b1fc4d3", "\u8fd1 7 \u65e5\u80fd\u8017\u6784\u6210" },
    { "t_17108619", "\u9a71\u52a8\u7cfb\u7edf\u5360\u6bd4" },
    { "t_1a7b60ea", "\u7535\u6c60\u5065\u5eb7\u5ea6" },
    { "t_1ae1e7d5", "\u5ea7\u8231\u7a7a\u8c03\u7bb1" },
    { "t_1eef1f57", "\u7cfb\u7edf\u7248\u672c \u00b7 v4.2.1 \u5728\u7ebf\u8bbe\u5907 6 \u53f0 \u00b7 \u4fe1\u53f7\u826f\u597d" },
    { "t_205b699c", "\u63d0\u793a\uff1a\u70b9\u51fb\u4e0b\u65b9\u9875\u7b7e\u5207\u6362\u529f\u80fd" },
    { "t_2317df28", "\u98ce\u91cf 60 %" },
    { "t_254f2a68", "\u5ea7\u8231\u6e29\u5ea6\u8bbe\u5b9a" },
    { "t_2a1fe0bd", "\u25cf \u5728\u7ebf 6 \u53f0 \u00b7 \u6b63\u5e38" },
    { "t_2ab07247", "\u7a7a\u8c03\u80fd\u8017\u5360\u6bd4" },
    { "t_2c513df3", "\u5ea7\u8231\u6e29\u5ea6" },
    { "t_3231a2de", "23.5 \u2103" },
    { "t_380c636f", "\u767e\u516c\u91cc\u7535\u8017" },
    { "t_38d05526", "\u7535\u6c60\u7535\u538b" },
    { "t_3a047e96", "\u25c6 \u8f66\u8f86\u63a7\u5236" },
    { "t_4188f74a", "\u25c0 \u8fd4\u56de" },
    { "t_419fd39f", "mile \u00b7 \u82f1\u5236" },
    { "t_4f620edb", "\u9a7e\u9a76\u6a21\u5f0f \u00b7 \u8212\u9002" },
    { "t_5001cd2d", "\u9a7e\u9a76" },
    { "t_518a5c1b", "\u96ea\u5730" },
    { "t_521479cd", "\u8212\u9002" },
    { "t_56410fc6", "\u542f\u52a8" },
    { "t_5670c4e1", "\u26a0 \u80ce\u538b\u504f\u4f4e" },
    { "t_5890d33d", "\u25cb \u81ea\u9002\u5e94\u5de1\u822a" },
    { "t_59414b20", "\u8f66\u8f7d\u7535\u5668\u5360\u6bd4" },
    { "t_5953f43e", "\u957f\u6309\u6062\u590d\u51fa\u5382" },
    { "t_59b69d8b", "\u540e\u6392\u9001\u98ce" },
    { "t_5c9f1cfd", "\u25cf \u540e\u6392\u9001\u98ce \u00b7 \u5df2\u5f00\u542f" },
    { "t_6ccc7bdb", "\u7ecf\u6d4e" },
    { "t_6ed1cf66", "\u25cb \u5185\u5faa\u73af \u00b7 \u5df2\u5173\u95ed" },
    { "t_754cd3e2", "\u5c4f\u5e55\u4eae\u5ea6" },
    { "t_75c83805", "\u25cf \u8f66\u9053\u4fdd\u6301" },
    { "t_7b13a8b7", "86.4 km \u25b2" },
    { "t_7eb336e4", "\u81ea\u52a8" },
    { "t_84b56dba", "96 %" },
    { "t_8664162f", "386 km" },
    { "t_8c13acc1", "\u4fee\u6539\u540e\u8bf7\u70b9\u51fb\u4fdd\u5b58" },
    { "t_927f2124", "\u63d0\u793a\u97f3\u97f3\u91cf" },
    { "t_93933a17", "\u25c6 \u80fd\u8017\u4e0e\u91cc\u7a0b" },
    { "t_95ac0ce3", "\u590d\u4f4d" },
    { "t_98862213", "\u8fd1 20 \u5206\u949f\u80fd\u8017\u66f2\u7ebf" },
    { "t_9d0cfc45", "km \u00b7 \u516c\u5236" },
    { "t_a12d672b", "\u25c6 \u5ea7\u8231\u9a7e\u9a76\u603b\u89c8" },
    { "t_a2802b83", "\u80fd\u8017\u8d8b\u52bf" },
    { "t_a362db0a", "\u25cf \u9664\u971c \u00b7 \u5de5\u4f5c\u4e2d" },
    { "t_a8a1d06d", "\u25c6 \u5ea7\u8231\u8bbe\u7f6e" },
    { "t_a9d130d7", "\u8fd0\u52a8" },
    { "t_aaddbda8", "\u26a0 \u5371\u9669\u64cd\u4f5c\u533a" },
    { "t_ad52f45b", "\u9001\u98ce\u673a\u98ce\u91cf" },
    { "t_b24c15c0", "\u5bf9\u6bd4\u4e0a\u5468\u4e0b\u964d \u21938.2%\uff0c\u9a7e\u9a76\u5efa\u8bae\u4fdd\u6301\u7ecf\u6d4e\u6a21\u5f0f" },
    { "t_b4a24747", "\u4eca\u65e5\u91cc\u7a0b" },
    { "t_c0e6d82e", "78 km/h \u00b7 \u5de1\u822a\u4e2d" },
    { "t_c55a0736", "\u8fd4\u56de\u603b\u89c8" },
    { "t_c8550237", "\u4fdd\u5b58\u8bbe\u7f6e" },
    { "t_c874c2d6", "24 \u2103" },
    { "t_ca4d973c", "\u505c\u6b62" },
    { "t_cc258dfc", "\u547d\u4ee4\u4e0b\u53d1\u540e\u8fdb\u5165\u8fc7\u6e21\u6001\u518d\u786e\u8ba4" },
    { "t_d3d5e245", "\u5f53\u524d\u6863\u4f4d \u00b7 \u4e2d\u901f" },
    { "t_d3f61758", "\u5ea7\u8231\u7cfb\u7edf\u81ea\u68c0\u6b63\u5e38" },
    { "t_db302ed4", "\u5ea7\u8231\u65f6\u949f \u00b7 17:42" },
    { "t_dbc6e385", "\u5269\u4f59\u7eed\u822a" },
    { "t_e0f0f9fd", "\u591c\u95f4\u6a21\u5f0f" },
    { "t_e5db3573", "392 V" },
    { "t_e72af58d", "45 %" },
    { "t_eb0d4bda", "\u8f66\u8f86\u63a7\u5236" },
    { "t_ebae04b2", "\u6321\u4f4d D \u00b7 \u7535\u6c60 82%" },
    { "t_f131eb56", "\u540e\u6392\u51fa\u98ce\u53e3" },
    { "t_f3b6411a", "\u6062\u590d\u51fa\u5382\u5c06\u6e05\u9664\u9a7e\u9a76\u504f\u597d\u4e0e\u80fd\u8017\u8bb0\u5f55\uff0c\u65e0\u6cd5\u64a4\u9500" },
    { "t_f4368144", "\u8f66\u8f7d\u9001\u98ce\u673a" },
    { "t_f5d0ee0d", "\u5ea7\u8231\u8bbe\u7f6e" },
    { "t_fd2556bb", "\u5de6\u53f3\u62d6\u52a8\u8c03\u8282\u76ee\u6807\u6e29\u5ea6 16~30 \u2103" },
    { "t_fda19003", "\u5355\u4f4d\u9009\u62e9" }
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
