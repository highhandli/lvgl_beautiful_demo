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
    { "t_00bd3960", "\u5c55\u5f00" },
    { "t_030470ff", "\u7a7a\u6c14\u6e7f\u5ea6 68 %" },
    { "t_08057e1e", "\u901a\u98ce\u98ce\u673a" },
    { "t_0e65776c", "\u25c0 \u53c2\u6570\u8bbe\u7f6e" },
    { "t_140ede26", "\u6697" },
    { "t_1634a842", "\u4eca\u65e5\u6e29\u6e7f\u5ea6\u66f2\u7ebf" },
    { "t_183a9065", "\u25cf \u5728\u7ebf 3 \u53f0" },
    { "t_1a4b053d", "\u6267\u884c\u673a\u6784" },
    { "t_1b92ed81", "\u544a\u8b66\u4e2d\u5fc3" },
    { "t_1d1f258e", "CO2 \u6d53\u5ea6 520 ppm" },
    { "t_206f6c20", "\u4eca\u65e5\u65b0\u589e 5 \u6761" },
    { "t_3066ecfc", "\u672a\u5904\u7406 2 \u9879" },
    { "t_3ad228bf", "\u65e5\u5747\u6e7f\u5ea6 64 %" },
    { "t_3caf7286", "\u5df2\u6062\u590d 3 \u6761" },
    { "t_3fd47edc", "\u5173\u95ed" },
    { "t_41d52c21", "\u25c0 \u544a\u8b66\u4e2d\u5fc3" },
    { "t_4575e09d", "\u6ef4\u704c\u9600" },
    { "t_56410fc6", "\u542f\u52a8" },
    { "t_572cf45b", "\u8fd4\u56de" },
    { "t_5f2cfbfe", "\u5feb\u6377\u5165\u53e3" },
    { "t_61fc39b8", "\u6536\u62e2" },
    { "t_65f6fb50", "\u26a0 \u9ad8\u6e29\u544a\u8b66 \u00b7 3 \u53f7\u68da 12:40" },
    { "t_663c63bf", "\u7eff\u5883\u73af\u63a7 \u00b7 3 \u53f7\u68da" },
    { "t_6a45a1fc", "\u53c2\u6570\u8bbe\u7f6e" },
    { "t_6bea77ac", "\u6807\u51c6" },
    { "t_6de2d929", "\u901a\u98ce\u6863\u4f4d \u4e2d" },
    { "t_73bf00bc", "\u25c0 \u6267\u884c\u673a\u6784\u63a7\u5236" },
    { "t_7438fdc0", "\u68da\u5185\u6e29\u5ea6 24 \u2103" },
    { "t_7c812bdf", "\u754c\u9762\u4eae\u5ea6\u8c03\u8282" },
    { "t_7e1d1343", "\u6e29\u5ba4\u5377\u819c\u673a" },
    { "t_7e78ebc5", "\u91c7\u6837\u95f4\u9694 10 \u5206\u949f" },
    { "t_7efedc85", "\u25cf \u5377\u5e18\u5c55\u5f00\u4e2d" },
    { "t_80475620", "\u8865\u5149\u706f \u2014 40%" },
    { "t_846f2881", "\u544a\u8b66\u9608\u503c\u53ef\u5728\u53c2\u6570\u8bbe\u7f6e\u4e2d\u8c03\u6574" },
    { "t_873f79e4", "\u663c\u591c\u66f2\u7ebf" },
    { "t_8ad8b547", "\u957f\u6309\u6e05\u9664\u5168\u90e8\u544a\u8b66" },
    { "t_8da97ddd", "\u5f00\u542f" },
    { "t_8fc77c46", "\u9759\u97f3\u8b66\u62a5" },
    { "t_92306948", "\u2713 \u98ce\u673a\u8fc7\u8f7d \u5df2\u6062\u590d \u00b7 10:02" },
    { "t_94976387", "\u4fdd\u5b58\u53c2\u6570" },
    { "t_95ac0ce3", "\u590d\u4f4d" },
    { "t_983824d1", "\u25cf \u8fd0\u884c\u4e2d \u00b7 620 m3/h" },
    { "t_9fcef2fb", "\u8f83\u4eae" },
    { "t_a420031d", "\u76ee\u6807\u6e29\u5ea6 24 \u2103" },
    { "t_a567bdaa", "\u4e2d" },
    { "t_aa9e366f", "\u4f4e" },
    { "t_abcaef69", "\u25cf \u5173\u95ed \u00b7 \u538b\u529b 0.2 bar" },
    { "t_ac7ad599", "\u25c0 \u663c\u591c\u73af\u5883\u66f2\u7ebf" },
    { "t_b1c27820", "\u9ad8" },
    { "t_bd607ff2", "\u79ef\u6e29\u21911.8 \u2103" },
    { "t_c0516617", "\u786e\u8ba4\u5904\u7406" },
    { "t_c566931d", "\u8865\u5149\u706f 0-100%" },
    { "t_ca4d973c", "\u505c\u6b62" },
    { "t_cb476176", "\u591c\u95f4\u4f4e\u6e29\u89e6\u53d1\u4e86\u8865\u5149\uff0c\u767d\u5929\u6e7f\u5e18\u964d\u6e29\u65f6\u6bb5\u7ea6\u5360 3 \u5c0f\u65f6\u3002" },
    { "t_cbae5e0a", "\u6e29\u5ea6 / \u5149\u7167 \u663c\u591c\u53d8\u5316" },
    { "t_d0469c39", "\u8f83\u6697" },
    { "t_d680f3d3", "\u4eae" },
    { "t_da8b7a80", "\u65e5\u5747\u6e29 22.8 \u2103" },
    { "t_df650c7e", "\u6e7f\u5e18 \u2014 0%" },
    { "t_e86dd4d0", "\u5bfc\u51fa\u6570\u636e" },
    { "t_f560d1fe", "\u81ea\u52a8\u8054\u52a8 \u2014 \u5df2\u5f00\u542f" },
    { "t_fcdb3a0e", "\u26a0 \u6e7f\u5ea6\u504f\u4f4e \u00b7 2 \u53f7\u68da 11:15" }
};
static const int s_default_count = 62;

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
