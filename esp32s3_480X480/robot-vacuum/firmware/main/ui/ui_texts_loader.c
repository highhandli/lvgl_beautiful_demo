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
    { "t_00ee8639", "\u25cf \u5c31\u7eea" },
    { "t_08ac10b6", "\u8986\u76d6\u623f\u95f4 2 / 3 \u95f4" },
    { "t_0bd0dc6d", "\u5438\u529b\u6863\u4f4d 70 / 100" },
    { "t_0f68010b", "\u7ae5\u9501" },
    { "t_102a848d", "\u25cf \u5f85\u673a" },
    { "t_1427ee86", "\u6e05\u626b\u5730\u56fe \u00b7 \u5168\u5c4b" },
    { "t_1d37988d", "\u4ec5\u5f02\u5e38" },
    { "t_2955b9fa", "\u25b6 \u6267\u884c\u6e05\u626b\u4efb\u52a1" },
    { "t_2b1e1cc9", "\u7535\u91cf 78% \u00b7 \u5c18\u76d2 68%" },
    { "t_2b27a297", "\u25c0 \u6e05\u626b\u5730\u56fe" },
    { "t_2cd8461b", "\u5171 7 \u6761\u8bb0\u5f55" },
    { "t_2d485391", "\u6e05\u626b\u8bb0\u5f55 \u00b7 \u672c\u5468" },
    { "t_34964e08", "\u2713 \u5ba2\u5385 \u00b7 \u5df2\u6e05\u626b \u00b7 \u9762\u79ef 18.4 m\u00b2" },
    { "t_35b5d291", "42.6 m\u00b2" },
    { "t_3dbf9ce8", "\u6062\u590d\u51fa\u5382\u5c06\u6e05\u9664\u5168\u90e8\u914d\u7f6e" },
    { "t_40b9b197", "\u5f53\u524d\u6a21\u5f0f \u00b7 \u5168\u5c4b\u6e05\u626b" },
    { "t_4188f74a", "\u25c0 \u8fd4\u56de" },
    { "t_4dd4ce35", " \u56de\u5145" },
    { "t_4e1cbb29", "\u6e05\u626b\u65f6\u957f 36 \u5206\u949f" },
    { "t_524a5497", "\u26a0 \u6025\u505c" },
    { "t_5a03119f", "\u25cf \u6fc0\u5149\u96f7\u8fbe\u6b63\u5e38 \u00b7 \u78b0\u649e\u4f20\u611f\u5668\u65e0\u89e6\u53d1" },
    { "t_5b1f28e6", "\u6bcf\u65e5 09:00" },
    { "t_5ecade45", "\u5168\u5c4b\u6e05\u626b" },
    { "t_60c2601f", "\u65e0\u5f02\u5e38" },
    { "t_61fe3b83", "\u5de5\u4f5c\u65e5 10:00" },
    { "t_622f134d", "\u6c34\u7bb1 52% \u00b7 \u6ee4\u7f51 84%" },
    { "t_65fcb243", "\u25b6 \u4e66\u623f \u00b7 \u6e05\u626b\u4e2d \u00b7 \u9762\u79ef 8.6 m\u00b2" },
    { "t_6a52f818", "\u63d0\u793a\u97f3\u97f3\u91cf 60 %" },
    { "t_6dd39b74", "\u4efb\u52a1\u5f85\u4e0b\u53d1 \u00b7 \u7535\u91cf\u5145\u8db3" },
    { "t_7402e75f", "\u8bbe\u5907\u63a7\u5236 \u25b6" },
    { "t_76420433", "\u5bfc\u51fa" },
    { "t_7749ad7d", "\u6062\u590d\u51fa\u5382\u8bbe\u7f6e" },
    { "t_8168d4fc", "\u81ea\u52a8\u56de\u5145" },
    { "t_8d12fc0d", " \u6682\u505c" },
    { "t_908f91a2", "\u8bbe\u5907\u63a7\u5236 \u00b7 \u626b\u5730\u673a A" },
    { "t_93d685c8", "\u6e05\u626b\u8f68\u8ff9\u901f\u5ea6\u8d8b\u52bf" },
    { "t_95448511", "\u25b6 \u5f00\u59cb\u6e05\u626b" },
    { "t_95ac0ce3", " \u590d\u4f4d" },
    { "t_979d23de", "\u25b6 \u542f\u52a8" },
    { "t_99281a0b", "78%" },
    { "t_9dd36432", "\u63a7\u5236 \u25b6" },
    { "t_9fad24e2", "\u8bb0\u5f55" },
    { "t_a1ca56ea", "\u65e0\u4efb\u52a1\u6267\u884c \u00b7 \u505c\u9760\u5145\u7535\u5ea7" },
    { "t_a6980e09", "\u626b\u5730\u673a\u5668\u4eba \u00b7 \u5ba2\u5385" },
    { "t_b4b536b7", "\u4ec5\u770b\u5f02\u5e38" },
    { "t_b4ed18a8", "\u25cb \u53a8\u623f \u00b7 \u5f85\u6e05\u626b \u00b7 \u9762\u79ef 6.2 m\u00b2" },
    { "t_c3ce31d2", "\u6bcf\u65e5 14:00" },
    { "t_c422f8ba", "\u25a0 \u505c\u6b62" },
    { "t_c60837dd", "\u5730\u56fe\u8986\u76d6 58% \u00b7 \u9884\u8ba1\u5269\u4f59 12 \u5206\u949f" },
    { "t_c6962703", "\u5bb6\u5ead Wi-Fi" },
    { "t_c95950dd", "\u4e3b\u5237\u8f6c\u901f 1200 rpm" },
    { "t_d5b11aca", "\u5c18\u76d2\u5bb9\u91cf 68% \u53ef\u7528" },
    { "t_d88bf8ba", "\u4ec5\u5b8c\u6210" },
    { "t_da22bc1a", "\u5b9a\u65f6\u6e05\u626b\u65f6\u6bb5" },
    { "t_df3d58c7", "\u8bbe\u7f6e" },
    { "t_dfa63091", "\u5b9a\u70b9\u6e05\u626b" },
    { "t_e1c202d8", "\u4eca\u65e5\u6e05\u626b\u9762\u79ef" },
    { "t_e40e27ba", "\u8fd1 7 \u65e5\u6e05\u626b\u9762\u79ef" },
    { "t_e4257920", "\u5168\u90e8\u8bb0\u5f55" },
    { "t_e5f111ab", "\u4efb\u52a1\u5c1a\u672a\u5f00\u59cb \u00b7 \u53ef\u70b9\u51fb\u4e0b\u65b9\u6309\u94ae" },
    { "t_eca39ebf", "\u98ce\u673a\u6863\u4f4d 45 %" },
    { "t_f1dbb9dd", "\u672c\u5468\u7d2f\u8ba1\u6e05\u626b 7 \u6b21 \u00b7 \u603b\u65f6\u957f 4 \u5c0f\u65f6 12 \u5206" },
    { "t_f5190464", "\u6cbf\u8fb9\u6e05\u626b" },
    { "t_f6942601", "\u7535\u91cf \u00b7 \u5269\u4f59\u7eed\u822a 68 \u5206" },
    { "t_fb1400d7", "\u2713 \u5367\u5ba4 \u00b7 \u5df2\u6e05\u626b \u00b7 \u9762\u79ef 12.8 m\u00b2" }
};
static const int s_default_count = 65;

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
