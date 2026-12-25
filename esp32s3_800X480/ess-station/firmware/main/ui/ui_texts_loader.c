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
    { "t_0061af9d", "\u53ef\u7528\u7387 97.5 %" },
    { "t_05fe98e2", "\u8ba2\u5355\u7ed3\u7b97" },
    { "t_0659c0ec", "\u529f\u7387\u8c03\u5ea6" },
    { "t_06730068", "\u544a\u8b66" },
    { "t_07118ef8", "\u7edf\u8ba1\u5468\u671f \u8fd1 7 \u5929" },
    { "t_0a1e11cd", "\u7535\u6c60\u7c07 SOC 76 %" },
    { "t_0d84f231", "\u672c\u5468\u6536\u5165\u8d8b\u52bf" },
    { "t_10fb00e1", "\u5bfc\u51fa\u5bf9\u8d26\u5355" },
    { "t_1469ed52", "\u4e0b\u53d1\u8c03\u5ea6\u7b56\u7565" },
    { "t_1636e044", "\u25cf \u5145\u7535\u4e2d" },
    { "t_1684ecdc", "\u67aa\u53e3 8 \u652f \u00b7 \u5145\u7535\u4e2d 3" },
    { "t_1b92ed81", "\u544a\u8b66\u4e2d\u5fc3" },
    { "t_2261b067", "\u8fd1 7 \u5929" },
    { "t_239a9138", "\u7ad9\u70b9\u529f\u7387\u6c60 480 kW \u00b7 \u4f59\u91cf 168" },
    { "t_329e2527", "\u4e1c\u73af\u7ad9" },
    { "t_337c927d", "\u672a\u5904\u7406 3" },
    { "t_373c7bed", "\u50a8\u80fd\u8865\u507f\u653e\u7535 60 kW \u00b7 SOC 76 %" },
    { "t_3993e09b", "\u529f\u7387" },
    { "t_3a14a3c2", "\u2190 \u8fd4\u56de" },
    { "t_3d5436ea", "\u8ba2\u5355" },
    { "t_3eebb527", "\u5df2\u7528 312 / 480 kW" },
    { "t_4023dc44", "\u50a8\u80fd\u51fa\u529b" },
    { "t_413f644a", "8 \u652f\u67aa \u00b7 \u5145\u7535\u4e2d 3 \u00b7 \u6545\u969c 1" },
    { "t_43c14611", "60 kW" },
    { "t_452b62d3", "\u8fd1 6 \u5c0f\u65f6\u529f\u7387\u66f2\u7ebf" },
    { "t_463678b5", "400 kW" },
    { "t_46a4531b", "\u50a8\u80fd\u7c07 SOC \u504f\u4f4e" },
    { "t_55ad9574", "\u5168\u90e8\u786e\u8ba4" },
    { "t_56410fc6", "\u542f\u52a8" },
    { "t_5c8649b7", "\u5bf9\u8d26\u5355\u5305\u542b\u6bcf\u7b14\u8ba2\u5355\u7535\u91cf\u3001\u7535\u4ef7\u4e0e\u5206\u65f6\u660e\u7ec6" },
    { "t_6225b2df", "\u544a\u8b66\u5217\u8868\uff1aB1 \u67aa\u53e3\u8fc7\u6e29\u3001A2 \u901a\u4fe1\u6296\u52a8\u3001\u50a8\u80fd\u7c07 SOC \u504f\u4f4e" },
    { "t_625beec4", "\u67aa\u53e3" },
    { "t_6f16141c", "\u5cf0\u503c\u9650\u5236" },
    { "t_70662ad0", "\u5168\u90e8\u7ad9\u70b9" },
    { "t_74ff18a3", "\u7ad9\u70b9 \u5168\u90e8\u7ad9\u70b9" },
    { "t_79f84d94", "\u5145\u7535\u6536\u5165\u00a5 5,420" },
    { "t_7ff9f4b2", "\u670d\u52a1\u8d39\u00a5 1,286" },
    { "t_81d079dd", "\u8c03\u5ea6\u52a8\u4f5c\uff1a\u9650\u5236\u5cf0\u503c \u2192 \u589e\u52a0\u50a8\u80fd\u8865\u507f \u2192 \u5747\u5206\u5269\u4f59\u529f\u7387\u81f3\u5145\u7535\u7ec8\u7aef" },
    { "t_8cc637b6", "\u63d0\u793a\uff1a\u6545\u969c\u67aa\u53e3\u9700\u5148\u590d\u4f4d\u518d\u6295\u5165\u670d\u52a1" },
    { "t_94ac9a7b", "\u4e2d\u5fc3\u7ad9" },
    { "t_95ac0ce3", "\u590d\u4f4d" },
    { "t_9658f7ab", "\u7ed3\u7b97\u5355\u6570 47 \u5355" },
    { "t_a27f5d6f", "\u4eca\u65e5\u8ba2\u5355 47 \u5355" },
    { "t_a6e897c1", "\u670d\u52a1\u8d39\u6536\u5165 \u00a5 1,286" },
    { "t_a75c39c1", "14:26 \u5468\u56db" },
    { "t_a765157c", "\u5b9e\u65f6\u529f\u7387 312 kW" },
    { "t_a8b0bd9c", "\u5f85\u786e\u8ba4" },
    { "t_a8caefb7", "312 A" },
    { "t_a941c0bf", "B1 \u67aa\u53e3\u8fc7\u6e29" },
    { "t_af6a72c7", "A2 \u901a\u4fe1\u6296\u52a8" },
    { "t_b00606c0", "\u50a8\u80fd\u5145\u7535\u8fd0\u8425\u53f0" },
    { "t_b8323ee3", "\u5145\u7535\u67aa\u53e3\u77e9\u9635" },
    { "t_ba5a5ea3", "\u5df2\u6062\u590d 1" },
    { "t_baffe288", "\u4eca\u65e5\u65b0\u589e 3" },
    { "t_bcb56f9e", "\u25cf \u81ea\u52a8\u8c03\u5ea6\u5df2\u542f\u7528" },
    { "t_c1c5918b", "\u4f59\u91cf 168 kW" },
    { "t_ca4d973c", "\u505c\u6b62" },
    { "t_dd332deb", "\u26a0 \u6545\u969c" },
    { "t_e0827d8b", "\u67aa\u53e3\u6e29\u5ea6\u8d8b\u52bf" },
    { "t_eb425e08", "\u5317\u56ed\u7ad9" },
    { "t_f3e78c73", "\u5f53\u524d\u4f1a\u8bdd \u8f66\u8f86\u7532\u5b9e\u65f6\u8f93\u51fa 96 kW \u00b7 42 min" },
    { "t_f5098d40", "\u7ad9\u70b9\u529f\u7387\u6c60" },
    { "t_f729bb3d", "\u8fd1 30 \u5929" },
    { "t_fc32cde8", "\u5145\u7535\u5360 80% \u00b7 \u670d\u52a1\u8d39 20%" }
};
static const int s_default_count = 64;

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
