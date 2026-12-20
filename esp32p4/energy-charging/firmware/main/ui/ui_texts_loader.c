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
    { "t_07990708", "EV-04 \u67aa \u00b7 \u5145\u7535 44.6 kWh \u00b7 \u00a562.40 \u00b7 \u5f85\u7ed3\u7b97" },
    { "t_10c94164", "\u6279\u91cf\u64cd\u4f5c" },
    { "t_1a4abf29", "0 kW                                             600 kW" },
    { "t_1c78b554", "\u8f93\u51fa 162 kW" },
    { "t_2225a8ca", "\u25cf B1\u67aa \u00b7 \u5145\u7535\u4e2d 85%" },
    { "t_2824f3c9", "\u672a\u5904\u7406\u544a\u8b66 3 \u6761" },
    { "t_2895033c", "\u4eca\u65e5\u7535\u91cf 1.28 MWh" },
    { "t_2bd71402", "\u25c6 \u5145\u7535\u7ec8\u7aef\u9875 \u00b7 \u67aa\u53e3\u77e9\u9635\u63a7\u5236\u4e0e\u6279\u91cf\u542f\u505c" },
    { "t_2d465cdc", "\u25cf \u7b56\u7565\u8fd0\u884c\u4e2d \u00b7 \u524a\u5cf0\u5df2\u542f\u7528" },
    { "t_3122af37", "\u25c6 \u8ba2\u5355\u7ed3\u7b97 \u00b7 \u5bf9\u8d26\u4e2d\u5fc3" },
    { "t_323a0850", "\u8f93\u51fa 118 kW" },
    { "t_33a0be67", "\u25a0 \u5168\u90e8\u505c\u6b62" },
    { "t_41406cb1", "EV-01 \u67aa \u00b7 \u5145\u7535 42.5 kWh \u00b7 \u00a558.80 \u00b7 \u5df2\u7ed3\u7b97" },
    { "t_4390c55e", "\u25b6 \u5168\u90e8\u67aa\u53e3\u542f\u52a8" },
    { "t_45f1fade", "\u25c6 \u8c03\u5ea6" },
    { "t_4aaa8d73", "A2 \u67aa\u4f4d \u00b7 \u8d85\u5145" },
    { "t_4d364699", "\u25c6 \u8ba2\u5355\u7ed3\u7b97\u9875 \u00b7 \u6536\u5165 / \u670d\u52a1\u8d39 / \u7ed3\u7b97\u7387" },
    { "t_554f1828", "\u25cb \u50a8\u80fd\u8865\u507f \u00b7 \u5f85\u673a" },
    { "t_5aaa4cbe", "\u25c6 \u73af\u80fd\u50a8\u80fd \u00b7 \u5145\u7535\u7ad9\u8fd0\u8425\u603b\u89c8" },
    { "t_5dcb083c", "\u2190 \u8fd4\u56de\u603b\u89c8" },
    { "t_6054342e", "\u50a8\u80fd\u4f18\u5148" },
    { "t_62b13378", "\u67aa\u53e3\u5b9e\u65f6\u8f93\u51fa\u529f\u7387\u8d8b\u52bf" },
    { "t_6711bae7", "\u25cf \u8c37\u6bb5\u5145\u7535 \u00b7 \u81ea\u52a8" },
    { "t_692e41ae", "\u7ed3\u7b97\u7387 90%" },
    { "t_6b7491c9", "\u5f85\u673a \u00b7 0 kW" },
    { "t_6c443309", "\u2605 \u7ad9\u70b9\uff1a\u6ee8\u6cb3\u50a8\u80fd\u5145\u7535\u7ad9 \u00b7 \u529f\u7387\u6c60 480 kW \u00b7 \u503c\u73ed\u4eba\u5458 A" },
    { "t_6ebc109a", "\u2713 \u5e94\u7528\u8c03\u5ea6\u7b56\u7565" },
    { "t_708eba6d", "\u670d\u52a1\u8d39 \u00a5318" },
    { "t_723e0a39", "\u5f85\u7ed3\u7b97  \u00a5133.80" },
    { "t_762431d8", "\u25cb A2\u67aa \u00b7 \u7a7a\u95f2" },
    { "t_82304a6d", "\u25cf \u5cf0\u503c\u524a\u5cf0 \u00b7 \u5df2\u542f\u7528" },
    { "t_83839441", "\u50a8\u80fd SOC 63 %" },
    { "t_8783b6b9", "EV-05 \u67aa \u00b7 \u5145\u7535 27.8 kWh \u00b7 \u00a538.90 \u00b7 \u5df2\u7ed3\u7b97" },
    { "t_8ac4151f", "\u4eca\u65e5\u8ba2\u5355 42 \u7b14" },
    { "t_95ac0ce3", "\u590d\u4f4d" },
    { "t_979d23de", "\u25b6 \u542f\u52a8" },
    { "t_9f5317c6", "\u25c6 AI" },
    { "t_a3c8220e", "\u8c03\u5ea6\u52a8\u4f5c" },
    { "t_a77b0ff6", "\u5f53\u524d\u7b56\u7565\uff1a\u524a\u5cf0\u4f18\u5148" },
    { "t_a808aec7", "EV-03 \u67aa \u00b7 \u5145\u7535 38.2 kWh \u00b7 \u00a552.10 \u00b7 \u5df2\u7ed3\u7b97" },
    { "t_a9073db8", "\u25c6 \u5145\u7535\u7ec8\u7aef \u00b7 \u67aa\u53e3\u63a7\u5236" },
    { "t_aa1414e0", "\u25cf 2 \u67aa\u5145\u7535\u4e2d \u00b7 1 \u67aa\u7a7a\u95f2 \u00b7 \u50a8\u80fd\u7c07\u8fd0\u884c" },
    { "t_ac7981f4", "\u672c\u6708\u6536\u5165  \u00a568,930" },
    { "t_acc0078d", "\u5feb\u6377\u7b56\u7565\u5f00\u5173\u7ec4" },
    { "t_ad1d25ae", "\u524a\u5cf0\u4f18\u5148" },
    { "t_b120811d", "\u50a8\u80fd\u8865\u507f\u4e0e\u8c37\u6bb5\u7b56\u7565" },
    { "t_b313c2cd", "EV-02 \u67aa \u00b7 \u5145\u7535 51.0 kWh \u00b7 \u00a571.40 \u00b7 \u5f85\u7ed3\u7b97" },
    { "t_b6ebe6db", "\u25cf \u4eca\u65e5\u8ba2\u5355 42 \u7b14 \u00b7 \u5df2\u7ed3\u7b97 38 \u7b14" },
    { "t_b7922164", "B1 \u67aa\u4f4d \u00b7 \u5feb\u5145" },
    { "t_b994b6ad", "420 kW" },
    { "t_c16644ac", "\u25cf \u5728\u7ebf 7 \u53f0 \u00b7 \u670d\u52a1\u53ef\u7528\u7387 96%" },
    { "t_c5ed4d15", "\u7ed3\u7b97\u6c47\u603b" },
    { "t_c6b84a77", "\u8d1f\u8377\u5cf0\u8c37\u4e0e\u50a8\u80fd\u8865\u507f\u66f2\u7ebf" },
    { "t_c77a233c", "\u25b6 \u7ec8\u7aef" },
    { "t_ccf83ae4", "\u25cf A1\u67aa \u00b7 \u5145\u7535\u4e2d 62%" },
    { "t_cda5d742", "\u8fd1\u671f\u8ba2\u5355" },
    { "t_cf85f899", "\u672c\u5468\u6536\u5165  \u00a516,420" },
    { "t_d40be2ee", "\u25cf 2 \u67aa\u5145\u7535\u4e2d \u00b7 \u529f\u7387\u6c60 480kW" },
    { "t_d7a5bbb1", "\u8fd1 12 \u5c0f\u65f6\u7ad9\u70b9\u529f\u7387\u66f2\u7ebf" },
    { "t_d889abb3", "\u4e00\u952e\u7ed3\u7b97" },
    { "t_d96b0677", "\u25a0 \u8ba2\u5355" },
    { "t_de62d2cf", "\u5b9e\u65f6\u529f\u7387 486.2 kW" },
    { "t_eab6ef46", "\u25c6 \u529f\u7387\u8c03\u5ea6 \u00b7 \u50a8\u80fd\u8865\u507f" },
    { "t_edf50e3b", "\u5747\u8861\u5206\u914d" },
    { "t_f4b19b72", "\u529f\u7387\u6c60\u9650\u5236\u8bbe\u7f6e" },
    { "t_f9840b58", "\u25c6 \u529f\u7387\u8c03\u5ea6\u9875 \u00b7 \u5cf0\u503c\u9650\u5236 / \u50a8\u80fd\u8865\u507f / \u8c37\u6bb5\u7b56\u7565" },
    { "t_faf92d80", "A1 \u67aa\u4f4d \u00b7 \u5feb\u5145" },
    { "t_fb1b23ee", "\u5145\u7535\u6536\u5165 \u00a52,486" },
    { "t_ff54af16", "\u67aa\u53e3\u8fd0\u884c\u77e9\u9635" }
};
static const int s_default_count = 69;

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
