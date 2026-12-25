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
    { "t_0003f6bb", "\u25cf \u4ea7\u7ebf\u8fd0\u884c\u4e2d \u00b7 \u538b\u529b\u7a33\u5b9a" },
    { "t_01a40f57", "\u25c6 \u53c2\u6570\u8bbe\u7f6e" },
    { "t_02c5b93c", "\u25c6 \u4ea7\u7ebf\u63a7\u5236\u53f0" },
    { "t_0654f644", "\u5f53\u524d\u6307\u6807\uff1a\u51fa\u53e3\u538b\u529b" },
    { "t_0792ba59", "\u4eca\u65e5\u4ea7\u91cf 12,480 \u4ef6" },
    { "t_081ad577", "\u25c6 \u5de5\u827a\u53c2\u6570" },
    { "t_08654d69", "\u7ed5\u7ec4\u6e29\u5ea6" },
    { "t_0b538350", "\u25c6 \u544a\u8b66\u4e2d\u5fc3" },
    { "t_0c3e8352", "\u672a\u5904\u7406 3 \u6761" },
    { "t_0c8055b9", "\u8c03\u8282\u9600 V-305" },
    { "t_0d6c1e2c", "\u26a0 \u7535\u673a\u7ed5\u7ec4\u6e29\u5ea6\u6ce2\u52a8" },
    { "t_0d94cbe7", "\u5f00\u5ea6 50%" },
    { "t_1c26f938", "\u7edf\u8ba1\u5468\u671f\uff1a\u8fd1 1 \u5c0f\u65f6" },
    { "t_206f6c20", "\u4eca\u65e5\u65b0\u589e 5 \u6761" },
    { "t_2261b067", "\u8fd1 7 \u5929" },
    { "t_23cb4d41", "\u21e9 \u5bfc\u51fa\u62a5\u8868" },
    { "t_2824f3c9", "\u672a\u5904\u7406\u544a\u8b66 3 \u6761" },
    { "t_2930572b", "\u6d41\u91cf 248 L/min" },
    { "t_2fc2c19d", "\u25cf \u81ea\u52a8\u6a21\u5f0f" },
    { "t_30adcc17", "\u4ec5\u8b66\u544a" },
    { "t_31700402", "\u7ebf\u901f\u8bbe\u5b9a 55 %" },
    { "t_36f1abde", "\u7535\u673a\u7ed5\u7ec4\u6e29\u5ea6 58 \u2103 / \u9608\u503c 90" },
    { "t_36f33ada", "\u786e\u8ba4" },
    { "t_3d8d7ae6", "\u25b2 \u8d8b\u52bf\u5206\u6790" },
    { "t_3ef59632", "\u7ebf\u901f\u5ea6" },
    { "t_40c7798b", "\u8fd1 8 \u5c0f\u65f6" },
    { "t_4188f74a", "\u25c0 \u8fd4\u56de" },
    { "t_4196d896", "\u25c6 \u544a\u8b66\u8be6\u60c5" },
    { "t_48d2961d", "\u544a\u8b66\u8702\u9e23" },
    { "t_4fb87d68", "6.2 bar" },
    { "t_505be28d", "\u26a0 \u544a\u8b66" },
    { "t_51b08381", "\u25c6 \u5173\u952e\u8bbe\u5907\u72b6\u6001" },
    { "t_553c8bbd", "\u5c4f\u4eae\u5ea6 70 %" },
    { "t_56e90376", "\u51fa\u53e3\u538b\u529b\u8d8b\u52bf" },
    { "t_61d139a8", "\u4ec5\u6545\u969c" },
    { "t_6783273a", "\u26a0 \u8c03\u8282\u9600\u53cd\u9988\u504f\u5dee" },
    { "t_6c170051", "\u2713 \u4fdd\u5b58\u5e76\u4e0b\u53d1" },
    { "t_6d57dba7", "\u5c4f\u4eae\u5ea6" },
    { "t_71ed3747", "\u9a71\u52a8\u7535\u673a M-203" },
    { "t_7cb023fb", "\u51fa\u53e3\u538b\u529b" },
    { "t_7dcd7589", "\u544a\u8b66\u6765\u6e90\uff1aP-101 \u4e3b\u5faa\u73af\u6cf5\u89e6\u53d1\u9608\u503c\uff1a\u51fa\u53e3\u538b\u529b > 6.0 bar\u5efa\u8bae\u52a8\u4f5c\uff1a\u68c0\u67e5\u4e0b\u6e38\u9600\u95e8\u5f00\u5ea6" },
    { "t_7f4bb327", "\u8fd1 24 \u5c0f\u65f6" },
    { "t_81a9d0b5", "\u6d41\u91cf" },
    { "t_83e83578", "\u25cb \u590d\u4f4d" },
    { "t_85416838", "\u25a0 \u5173\u9600" },
    { "t_864954bc", "\u25cf \u544a\u8b66\u8702\u9e23 \u5f00" },
    { "t_954943ac", "\u4e3b\u5faa\u73af\u6cf5 P-101" },
    { "t_967e7b09", "HMI \u7248\u672c\uff1av2.4.1PLC \u901a\u8baf\uff1a\u6b63\u5e38\u91c7\u6837\u5468\u671f\uff1a200 ms\u8bbe\u5907\u603b\u6570\uff1a8 \u53f0" },
    { "t_969502f1", "\u25c6 \u5b9e\u65f6\u5de5\u827a\u53c2\u6570" },
    { "t_9914b1fb", "\u8fd1 30 \u5206\u949f\u4ea7\u7ebf\u8d1f\u8f7d" },
    { "t_9b8f7d78", "\u5728\u7ebf 8" },
    { "t_9e8dd4eb", "\u26a0 \u5168\u7ebf\u6025\u505c" },
    { "t_a3aa2078", "\u5168\u90e8\u544a\u8b66" },
    { "t_a748cc07", "\u67e5\u770b\u8be6\u60c5" },
    { "t_a7b01ae6", "\u26a0 \u4e3b\u6cf5\u51fa\u53e3\u538b\u529b\u504f\u9ad8" },
    { "t_a7b56fd0", "\u6e29\u5ea6\u8bbe\u5b9a\u503c" },
    { "t_a9d67945", "08:42:15" },
    { "t_abf3ecd7", "\u25b6 \u4ea7\u7ebf\u63a7\u5236" },
    { "t_b860fb98", "\u6025\u505c\u5c06\u540c\u65f6\u7f6e\u6545\u969c\u72b6\u6001\uff0c\u9700\u6392\u67e5\u540e\u9010\u53f0\u590d\u4f4d" },
    { "t_bbb597f5", "\u25c6 \u544a\u8b66\u5217\u8868" },
    { "t_bbc14855", "\u8fd0\u884c\u8bbe\u5907 5 / 8 \u53f0" },
    { "t_bd1ddeb9", "\u957f\u6309\u6e05\u9664" },
    { "t_c422f8ba", "\u25a0 \u505c\u6b62" },
    { "t_c7448471", "\u25c6 \u7cfb\u7edf\u4fe1\u606f" },
    { "t_c9f69bdf", "\u4ec5\u672a\u5904\u7406" },
    { "t_cc5c2908", "\u25cf \u8fd0\u884c 5 \u53f0  \u25cb \u5f85\u673a 1 \u53f0  \u26a0 \u6545\u969c 0 \u53f0" },
    { "t_cf9f068e", "\u8fd1 1 \u5c0f\u65f6" },
    { "t_d2715dbf", "\u63d0\u793a\uff1a\u9009\u62e9\u5468\u671f\u4e0e\u6307\u6807\u540e\u56fe\u8868\u81ea\u52a8\u5237\u65b0" },
    { "t_d5dc1f66", "\u4ea7\u7ebf\u7efc\u5408\u6548\u7387 OEE86.4 %" },
    { "t_d81ea2fe", "\u26a0 \u67e5\u770b\u544a\u8b66\u4e2d\u5fc3" },
    { "t_d8937faf", "\u25c6 \u51fa\u53e3\u538b\u529b\u8d8b\u52bf\uff08bar\uff09" },
    { "t_e036a875", "\u25c6 \u8d8b\u52bf\u5206\u6790" },
    { "t_efceeebf", "\u25cf \u8fd0\u884c\u4e2d" },
    { "t_f09fe0c6", "\u2713 \u5f00\u9600" },
    { "t_f3557ea4", "\u2713 \u542f\u52a8" },
    { "t_f7ed128f", "\u25c6 \u51b2\u538b\u4ea7\u7ebf HMI" },
    { "t_fb5fcdd6", "\u5f53\u524d\u7b5b\u9009\uff1a\u5168\u90e8\u544a\u8b66" },
    { "t_ffdb1eab", "\u6e29\u5ea6\u8bbe\u5b9a\u503c 60 \u2103" }
};
static const int s_default_count = 78;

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
