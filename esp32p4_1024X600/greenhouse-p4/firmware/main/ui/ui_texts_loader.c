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
    { "t_06730068", "\u544a\u8b66" },
    { "t_0b4d5403", "\u6c14\u6e29 \u2103" },
    { "t_0b9868de", "\u7a7a\u6c14\u6e7f\u5ea6" },
    { "t_10a61739", "\u7eff\u82af\u73af\u63a7 \u00b7 \u4e09\u53f7\u8fde\u680b\u6e29\u5ba4" },
    { "t_11cb1c0f", "\u8865\u5149\u706f D" },
    { "t_13361f32", "\u6062\u590d\u8fd0\u884c\u9700\u5148\u9010\u53f0\u590d\u4f4d\u8bbe\u5907" },
    { "t_16832775", "512 h" },
    { "t_1772aea7", "05:17" },
    { "t_180d36a1", "CO2 ppm" },
    { "t_186809bb", "\u672c\u832c\u5168\u5468\u671f" },
    { "t_1ab8ca28", "\u5bfc\u51fa\u66f2\u7ebf\u6570\u636e" },
    { "t_224659f8", "\u25c6 \u663c\u591c\u73af\u5883\u66f2\u7ebf\u4e0e\u79ef\u6e29" },
    { "t_238b35a3", "\u5149\u7167\u5f3a\u5ea6" },
    { "t_2b39b90c", "\u6700\u8fd1 7 \u5929" },
    { "t_31006dba", "\u5f00\u5ea6\u8c03\u8282" },
    { "t_35b748dd", "1 \u53f7\u533a\u5892\u60c5 18% \u4f4e\u4e8e\u4e0b\u9650\uff0c\u6ef4\u704c\u5df2\u6392\u961f" },
    { "t_363b0ee6", "01:05" },
    { "t_38064d54", "\u67e5\u770b\u544a\u8b66\u8bb0\u5f55 \u25b6" },
    { "t_3842e5dc", "\u6e7f\u5ea6 %RH" },
    { "t_3a14a3c2", "\u2190 \u8fd4\u56de" },
    { "t_3cef6f89", "24.3 \u2103" },
    { "t_3d648883", "\u672a\u786e\u8ba4 2 \u6761 \u00b7 \u6545\u969c 2 \u6761 \u00b7 \u544a\u8b66 2 \u6761 \u00b7 \u63d0\u793a 2 \u6761\uff08\u8fd1 24 \u5c0f\u65f6\uff09" },
    { "t_3fa357e6", "\u25c0 \u8fd4\u56de\u603b\u89c8" },
    { "t_3fd47edc", "\u5173\u95ed" },
    { "t_4339b06e", "\u25cf \u98ce\u673a\u8fd0\u884c 980 RPM" },
    { "t_4671089b", "\u5f00\u5ea6 0%" },
    { "t_47d6c44e", "\u25c6 \u73af\u63a7\u8bbe\u5907 \u00b7 \u4e09\u53f7\u6e29\u5ba4" },
    { "t_4afece67", "\u901a\u98ce\u98ce\u673a B" },
    { "t_514c9fcf", "\u8f6c\u901f\u5f02\u5e38\u4f4e\u4e8e\u9608\u503c 320 RPM\uff0c\u5df2\u81ea\u52a8\u505c\u673a\u4fdd\u62a4" },
    { "t_52c673f3", "\u25cb \u8865\u5149\u706f\u5173\u95ed" },
    { "t_538922cc", "\u6ef4\u704c\u9600 C" },
    { "t_545466cb", "02:12" },
    { "t_55ad9574", "\u5168\u90e8\u786e\u8ba4" },
    { "t_56410fc6", "\u542f\u52a8" },
    { "t_5a0cc6c0", "\u6545\u969c" },
    { "t_5e37af4b", "\u7d2f\u8ba1\u65e5\u7167" },
    { "t_5f9e6a36", "\u25cf" },
    { "t_620a8717", "\u8fdb\u5165\u8bbe\u5907\u63a7\u5236" },
    { "t_6377cef1", "31.6 \u2103" },
    { "t_63d4c671", "\u25a0 \u7d27\u6025\u505c\u6b62" },
    { "t_66d1d815", "\u5149\u7167\u5f3a\u5ea6\u4f4e\u4e8e 20 klx\uff0c\u8865\u5149\u8ba1\u5212\u5df2\u542f\u52a8" },
    { "t_697efe26", "42 klx" },
    { "t_6b9a1206", "\u7ba1\u8def\u538b\u529b\u504f\u4f4e 0.12 MPa\uff0c\u68c0\u67e5\u6c34\u6cf5\u4e0e\u8fc7\u6ee4\u5668" },
    { "t_6ddc61e0", "\u25cf \u5728\u7ebf 6 \u53f0" },
    { "t_7693aa34", "\u65e5\u5747\u6e29" },
    { "t_7a8478b6", "24 \u5c0f\u65f6\u6c14\u6e29\u66f2\u7ebf" },
    { "t_7da5d8cf", "\u5377\u819c\u673a A" },
    { "t_7eb336e4", "\u81ea\u52a8" },
    { "t_7f3b707f", "04:58" },
    { "t_7ff7f66b", "05:42" },
    { "t_83337c34", "\u6700\u8fd1 24 \u5c0f\u65f6\u73af\u5883\u8d8b\u52bf" },
    { "t_84e41f14", "\u26a0 \u544a\u8b66\u4e2d\u5fc3 \u00b7 \u4e09\u53f7\u6e29\u5ba4" },
    { "t_8a373495", "\u25b6 \u663c\u591c\u66f2\u7ebf" },
    { "t_8b3a0018", "\u6e29\u5ea6 31.6\u2103 \u8d85\u8fc7\u8054\u52a8\u9608\u503c 30\u2103\uff0c\u6e7f\u5e18\u5df2\u5f00\u542f" },
    { "t_8da97ddd", "\u5f00\u542f" },
    { "t_90bb0f6c", "\u79ef\u6e29\u7edf\u8ba1 \u00b7 \u4e09\u53f7\u6e29\u5ba4" },
    { "t_913cfdd4", "\u8865\u5149" },
    { "t_92c5b0eb", "03:30" },
    { "t_95ac0ce3", "\u590d\u4f4d" },
    { "t_96ea0ab1", "\u25c6 \u68da\u533a\u8bbe\u5907\u901f\u89c8" },
    { "t_9c34dae3", "\u98ce\u91cf" },
    { "t_9c51fdd6", "06:40  \u5468\u56db" },
    { "t_a13d1b24", "68 %RH" },
    { "t_a913efff", "\u25b6 \u73af\u63a7\u8bbe\u5907" },
    { "t_ab2c1880", "\u6700\u8fd1 24 \u5c0f\u65f6" },
    { "t_ac3ff426", "\u65f6\u6bb5" },
    { "t_b2460b38", "\u25c0 \u8fd4\u56de\u68da\u533a\u603b\u89c8" },
    { "t_b87e67c7", "\u6307\u6807" },
    { "t_ba181f86", "\u571f\u58e4\u5892\u60c5" },
    { "t_bb3bf508", "\u26a0 \u544a\u8b66\u4e2d\u5fc3" },
    { "t_c098e854", "\u672a\u786e\u8ba4" },
    { "t_c1fb0a1e", "23 %" },
    { "t_c3733c12", "\u5c55\u5f00\u9650\u4f4d\u5f00\u5173\u672a\u89e6\u53d1\uff0c\u884c\u7a0b\u8d85\u65f6 45s" },
    { "t_c3c9bffc", "\u5207\u6362\u8865\u5149\u72b6\u6001" },
    { "t_ca4d973c", "\u505c\u6b62" },
    { "t_cd1452ea", "\u25cb \u6ef4\u704c\u9600\u5173\u95ed 0%" },
    { "t_cef5b413", "\u26a0 \u6025\u505c\u5c06\u5207\u65ad\u98ce\u673a/\u5377\u819c/\u6ef4\u704c\u9600\u52a8\u529b" },
    { "t_d393916f", "\u786e\u8ba4\u540e\u544a\u8b66\u8f6c\u5165\u5386\u53f2\u8bb0\u5f55\uff0c\u6545\u969c\u9700\u590d\u4f4d\u8bbe\u5907\u540e\u6e05\u9664" },
    { "t_d48ead12", "\u25c6 \u5f53\u524d\u7edf\u8ba1\u65f6\u6bb5\uff1a\u6700\u8fd1 24 \u5c0f\u65f6" },
    { "t_d56a511f", "\u5df2\u786e\u8ba4" },
    { "t_dc694f8d", "\u25cf \u5377\u819c\u5df2\u5f00\u542f 100%" },
    { "t_e006f542", "\u68da\u5185\u6c14\u6e29" },
    { "t_e3b27709", "386 \u2103\u00b7d" },
    { "t_ec35a25f", "\u5149\u7167 klx" },
    { "t_f164ff4a", "\u7edf\u8ba1\u7b5b\u9009" },
    { "t_f56c6c82", "\u63d0\u793a" },
    { "t_f82f3410", "\u95ed\u5408" },
    { "t_fcf90d13", "\u6709\u6548\u79ef\u6e29" },
    { "t_fd3b0985", "\u25cf \u8054\u52a8\u81ea\u52a8 \u00b7 \u9ad8\u6e29\u5f00\u6e7f\u5e18" },
    { "t_ff733861", "\u5f00\u5ea6" }
};
static const int s_default_count = 90;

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
