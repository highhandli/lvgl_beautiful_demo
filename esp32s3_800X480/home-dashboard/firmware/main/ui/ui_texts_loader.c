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
    { "t_018d5e31", "\u5367\u5ba4\u6e7f\u5ea6 52 %" },
    { "t_02c8ca92", "\u9633\u53f0\u7a97\u78c1\u5f02\u5e38 \u00b7 \u5ba2\u5385 \u00b7 09:12" },
    { "t_06730068", "\u544a\u8b66" },
    { "t_0efbe427", "\u5207\u6362\u5367\u5ba4\u706f\u5e26" },
    { "t_106d07b5", "\u26a0 \u544a\u8b66\u4e0e\u5b89\u9632" },
    { "t_148f033a", "\u79bb\u5bb6\u81ea\u52a8\u5e03\u9632 \u00b7 \u5df2\u5173\u95ed" },
    { "t_155a7074", "\u5ba2\u5385\u7a7a\u8c03 \u00b7 \u5f85\u673a" },
    { "t_18541f80", "\u7761\u7720\u6a21\u5f0f" },
    { "t_18da3a57", "\u7a97\u5e18\u72b6\u6001 \u00b7 \u5f85\u673a" },
    { "t_1cbd80a4", "\u544a\u8b66\u63a8\u9001" },
    { "t_200d6e88", "\u6df1\u7a7a\u7070" },
    { "t_23ba6460", "\u25cf \u5168\u5c4b\u603b\u5f00\u5173 \u00b7 \u5df2\u5f00\u542f" },
    { "t_24175bbc", "\u25cf \u5728\u7ebf 6 \u8bbe\u5907 \u00b7 09:41" },
    { "t_254d63da", "\u672a\u5904\u7406 2 \u00b7 \u4eca\u65e5\u65b0\u589e 3" },
    { "t_28af54f4", "\u5b9e\u65f6\u529f\u7387 1.6 kW" },
    { "t_29c7c67c", "\u754c\u9762\u4e3b\u9898 \u00b7 \u786c\u6d3e\u9ec4\u9ed1" },
    { "t_2cf7d55c", "\u56de\u5bb6\u6a21\u5f0f" },
    { "t_2ef63feb", "\u2713 \u5904\u7406" },
    { "t_3099a995", "\u5367\u5ba4\u6e7f\u5ea6\u8d85\u9608\u503c 68% \u00b7 \u5367\u5ba4 \u00b7 08:40" },
    { "t_33bb8a1c", "\u957f\u6309\u6e05\u9664\u8bb0\u5f55" },
    { "t_382bb590", "\u591c\u95f4\u5b88\u536b" },
    { "t_3a14a3c2", "\u2190 \u8fd4\u56de" },
    { "t_3a95db8d", "24 \u5c0f\u65f6\u529f\u7387\u8d8b\u52bf" },
    { "t_3c3638bb", "\u80cc\u666f\u97f3\u4e50" },
    { "t_3d1d5345", "\u79bb\u5bb6\u6a21\u5f0f" },
    { "t_3fa357e6", "\u25c0 \u8fd4\u56de\u603b\u89c8" },
    { "t_42bde5f5", "\u25c0 \u623f\u95f4\u8bbe\u5907\u63a7\u5236" },
    { "t_52d13d3b", "\u5b89\u9632\u72b6\u6001\u5df2\u5e03\u9632" },
    { "t_56410fc6", "\u542f\u52a8" },
    { "t_6794b2f8", "\u8d1f\u8f7d 68%" },
    { "t_69d1d9d7", "\u591c\u95f4\u5b88\u536b \u00b7 \u672a\u5e03\u9632" },
    { "t_75159741", "\u5f53\u524d\u60c5\u666f \u00b7 \u56de\u5bb6\u6a21\u5f0f" },
    { "t_798c13a7", "\u5ba2\u5385\u6e29\u5ea6 24 \u2103" },
    { "t_7aef50ed", "\u8bbe\u5b9a\u6e29\u5ea6 24 \u2103" },
    { "t_7b3d82eb", "\u5f53\u524d \u00b7 \u56de\u5bb6\u6a21\u5f0f" },
    { "t_81516624", "\u60c5\u666f\u4eae\u5ea6 60 %" },
    { "t_82786e3f", "\u25c7 \u4e00\u952e\u60c5\u666f\u7f16\u6392" },
    { "t_83796347", "\u672c\u5468\u62a5\u8b66\u5904\u7406\u7387 35%" },
    { "t_87cddc7a", "\u7384\u5173\u706f\u4eae\u8d77 \u00b7 \u5ba2\u5385\u7a7a\u8c03 24\u2103 \u00b7 \u7a97\u5e18\u534a\u5f00" },
    { "t_8da97ddd", "\u5f00\u542f" },
    { "t_93144710", "\u7a7a\u6c14\u8d28\u91cf\u4f18 \u00b7 PM2.5 12" },
    { "t_95ac0ce3", "\u590d\u4f4d" },
    { "t_999a459c", "\u5f85\u5904\u7406" },
    { "t_a0077b2d", "\u80cc\u666f\u97f3\u4e50 \u00b7 \u64ad\u653e\u4e2d" },
    { "t_a33db573", "\u603b\u89c8" },
    { "t_a3696571", "\u26a0 \u9ad8\u5371\u64cd\u4f5c\uff1a\u6e05\u9664\u540e\u4e0d\u53ef\u6062\u590d" },
    { "t_a838c585", "\u60c5\u666f" },
    { "t_abb0f266", "\u5168\u5c4b\u603b\u5f00\u5173" },
    { "t_b3c9001f", "\u5c4f\u5e55\u4eae\u5ea6 80 %" },
    { "t_beb54aeb", "\u25cf \u5ba2\u5385\u4e3b\u706f \u00b7 \u5f00" },
    { "t_c605abcd", "\u9759\u97f3\u544a\u8b66" },
    { "t_ca4d973c", "\u505c\u6b62" },
    { "t_cc5aa362", "\u56fa\u4ef6 v2.1 \u00b7 \u5728\u7ebf" },
    { "t_cd5ab96c", "\u623f\u95f4\u63a7\u5236" },
    { "t_d2f3eb16", "\u2605 \u5168\u5c4b\u667a\u80fd\u63a7\u5236\u53f0" },
    { "t_d31e5281", "\u591c\u84dd" },
    { "t_d7ea44dd", "\u25c6 \u7cfb\u7edf\u8bbe\u7f6e" },
    { "t_d8b54967", "\u5ba2\u5385 \u00b7 6 \u53f0\u8bbe\u5907" },
    { "t_dc6d4646", "\u5ba2\u5385\u4eae\u5ea6 70 %" },
    { "t_df3d58c7", "\u8bbe\u7f6e" },
    { "t_e803964d", "\u544a\u8b66\u63a8\u9001 \u00b7 \u5df2\u5f00\u542f" },
    { "t_f0b36036", "\u25cb \u5367\u5ba4\u706f\u5e26 \u00b7 \u5173" },
    { "t_f57e59f5", "\u5207\u6362\u5ba2\u5385\u4e3b\u706f" },
    { "t_f82f3410", "\u95ed\u5408" },
    { "t_f84e5a0f", "\u786c\u6d3e\u9ec4\u9ed1" }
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
