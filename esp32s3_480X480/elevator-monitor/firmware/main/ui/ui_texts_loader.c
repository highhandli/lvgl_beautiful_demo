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
    { "t_05d1758c", "\u25b2 \u4e0a\u884c" },
    { "t_06730068", "\u544a\u8b66" },
    { "t_0b70b8f8", "\u5173\u95e8\u8fd0\u884c" },
    { "t_0b784bff", "\u25b2 \u4e0a\u884c\u542f\u52a8" },
    { "t_0cbdd59f", "\u26a0 \u56f0\u4eba\u62a5\u8b66\uff08\u957f\u6309\u786e\u8ba4\uff09" },
    { "t_147ab1c4", "\u2191 \u4e0a\u884c\u53ec\u68af" },
    { "t_165a7f34", "\u25cf \u52a0\u901f\u65f6\u95f4 24 s" },
    { "t_19b100ab", "07" },
    { "t_1b92ed81", "\u544a\u8b66\u4e2d\u5fc3" },
    { "t_1e2162d8", "\u53ec\u68af\u6062\u590d\u6b63\u5e38" },
    { "t_2261b067", "\u8fd1 7 \u5929" },
    { "t_24e339ed", "\u7b5b\u9009 \u4eca\u65e5 \u00b7 \u5171 12 \u6761" },
    { "t_26562224", "\u7ef4\u4fdd\u6a21\u5f0f \u00b7 \u68c0\u4fee" },
    { "t_2c8a65ca", "08:40  \u5e73\u5c42\u504f\u5dee\u63d0\u793a \u00b7 09 \u5c42" },
    { "t_2e6c2d27", "\u95e8 \u00b7 \u5173\u95ed" },
    { "t_31a3c85a", "09:38  \u56f0\u4eba\u62a5\u8b66 \u00b7 07 \u5c42" },
    { "t_325d22cb", "09:12  \u95e8\u9501\u5f02\u5e38 \u00b7 03 \u5c42" },
    { "t_383ac2d9", "\u2193 \u4e0b\u884c\u53ec\u68af" },
    { "t_39d3dda7", "\u62d6\u52a8\u8c03\u8282 \u00b7 \u8d85 80% \u9884\u8b66" },
    { "t_3d0e8b76", "\u7ef4\u4fdd" },
    { "t_3fa357e6", "\u25c0 \u8fd4\u56de\u603b\u89c8" },
    { "t_426700dc", "\u68c0\u4fee\u671f\u95f4\u8f7f\u53a2\u9650\u901f\u8fd0\u884c \u00b7 \u7981\u6b62\u8f7d\u5ba2" },
    { "t_426aa5cd", "\u25c6 \u7ef4\u4fdd\u6a21\u5f0f" },
    { "t_430c666a", "\u25cb \u5e73\u5c42\u504f\u5dee\u63d0\u793a \u00b7 09 \u5c42 \u00b7 08:40" },
    { "t_463c3e06", "\u8f7f\u53a2\u64cd\u63a7 \u25b6" },
    { "t_4791b0cc", "\u7b49\u5f85\u53ec\u68af\u6307\u4ee4" },
    { "t_4918b584", "\u8f7f\u53a2\u8fd0\u884c\u697c\u5c42\u66f2\u7ebf" },
    { "t_4bcffd1f", "\u26a0 \u56f0\u4eba\u62a5\u8b66 \u00b7 07 \u5c42 \u00b7 09:38" },
    { "t_5155204a", "09:41 \u5728\u7ebf 1 \u53f0" },
    { "t_5c9cf5e0", "\u4eca\u65e5" },
    { "t_5e8b8231", "\u8c03\u6574\u4ec5\u5f71\u54cd\u68c0\u4fee\u8fd0\u884c\u901f\u5ea6" },
    { "t_5f0693c3", "\u4fdd\u6301\u5f00\u95e8" },
    { "t_6267c647", "\u8f7f\u53a2\u64cd\u63a7\u9762\u677f" },
    { "t_6478a247", "\u25b2 \u8f7f\u53a2\u5185\u64cd\u4f5c\u4f18\u5148 \u00b7 \u5385\u5916\u53ec\u6309\u5e8f\u5e94\u7b54" },
    { "t_6c50ac56", "\u542f\u7528\u7ef4\u4fdd \u00b7 \u5c4f\u853d\u5385\u5916\u53ec\u68af" },
    { "t_6e55e0f2", "\u8fd0\u884c\u8bb0\u5f55" },
    { "t_6f4b8336", "\u672a\u5904\u7406 2 \u6761" },
    { "t_70f22c16", "\u95e8\u5df2\u5173\u95ed \u00b7 \u53ef\u8fd0\u884c" },
    { "t_7919552a", "LIFT \u00b7 \u7535\u68af\u8f7f\u53a2" },
    { "t_79ee7114", "\u8f7d\u91cd 42 %" },
    { "t_7c3368af", "\u2191 \u5bfc\u51fa\u8bb0\u5f55" },
    { "t_88b6751d", "\u25c6 \u5f00\u59cb\u68c0\u4fee" },
    { "t_938db8c9", "01" },
    { "t_9cd4015c", "\u25c7 \u9000\u51fa\u7ef4\u4fdd" },
    { "t_9e6e64a1", "\u25bc \u4e0b\u884c\u542f\u52a8" },
    { "t_9fad24e2", "\u8bb0\u5f55" },
    { "t_a164a36e", "\u8f7f\u53a2" },
    { "t_a4626633", "\u53ec\u68af\u706f \u00b7 \u672a\u767b\u8bb0" },
    { "t_a5c57e41", "\u25cf \u5f85\u547d" },
    { "t_ad6fdc3a", "\u25cf \u542b 1 \u6761\u56f0\u4eba\u62a5\u8b66" },
    { "t_b43e07cf", "\u8bb0\u5f55 \u25b6" },
    { "t_baf925a6", "\u26a0 \u95e8\u9501\u5f02\u5e38 \u00b7 03 \u5c42 \u00b7 09:12" },
    { "t_bb3bf508", "\u26a0 \u544a\u8b66\u4e2d\u5fc3" },
    { "t_bb643bc7", "\u25cf \u8f7d\u91cd\u6b63\u5e38" },
    { "t_be855756", "\u56f0\u4eba\u62a5\u8b66\u987b\u7531\u503c\u73ed\u4eba\u5458 A \u73b0\u573a\u786e\u8ba4\u540e\u65b9\u53ef\u590d\u4f4d" },
    { "t_c41228ea", "\u25c7 \u7ef4\u4fdd\u6a21\u5f0f\u5df2\u5173\u95ed" },
    { "t_cd088401", "\u2713 \u786e\u8ba4\u5904\u7406" },
    { "t_cdf4fd23", "\u25c7 \u590d\u4f4d" },
    { "t_e085b96a", "\u5385\u5916\u53ec\u68af" },
    { "t_e11b2566", "\u25c7 \u5df2\u590d\u4f4d\u5f85\u547d" },
    { "t_e694fa02", "\u26a0 \u67e5\u770b\u544a\u8b66" },
    { "t_f188e78e", "\u25a0 \u6682\u505c" },
    { "t_f4921f3e", "\u25cb \u6302\u8d77\u5f85\u590d\u67e5" },
    { "t_f67ab10a", "F" },
    { "t_f729bb3d", "\u8fd1 30 \u5929" }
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
