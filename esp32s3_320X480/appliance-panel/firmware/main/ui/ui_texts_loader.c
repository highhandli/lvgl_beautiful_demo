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
    { "t_0262234d", "\u603b\u529f\u7387" },
    { "t_06d13296", "\u25cf \u7cfb\u7edf\u6b63\u5e38" },
    { "t_095956d9", "\u7814\u78e8 15s \u00b7 \u9884\u6d78 3s \u00b7 \u53cc\u676f" },
    { "t_09713762", "\u81ea\u52a8\u8054\u52a8" },
    { "t_0aebe75f", "PM2.5 22 g/m\u00b3" },
    { "t_0b8a2520", "\u25cf \u6eda\u7b52 0 rpm" },
    { "t_0f1e00d9", "\u25b6 \u5f00\u59cb\u51b2\u716e" },
    { "t_124e97a3", "1.4kW" },
    { "t_172555b3", "\u25a0 \u5173\u95ed" },
    { "t_203c08e0", "\u9996\u9875" },
    { "t_229d1db9", "\u25b6 \u5f00\u542f\u51c0\u5316" },
    { "t_23c5137b", "\u2600 \u6668\u95f4\u5496\u5561" },
    { "t_2e94e82a", "\u25cf \u81ea\u52a8\u6a21\u5f0f \u00b7 \u6309\u7a7a\u6c14\u8054\u52a8" },
    { "t_3a14a3c2", "\u2190 \u8fd4\u56de" },
    { "t_3bcc36fa", "\u667a\u80fd\u6d17\u8863\u673a" },
    { "t_3dd46df6", "02 / \u6d17\u6da4\u7a0b\u5e8f" },
    { "t_40f3f931", "\u25cb \u63d0\u793a\u97f3\u5f00\u542f" },
    { "t_4276750e", "\u51c0\u5316\u5668" },
    { "t_42cdf823", "\u6d53\u5ea6\u6863\u4f4d 5" },
    { "t_42f0f1e8", "\u98ce\u901f 5 \u6863" },
    { "t_5062cd3d", "\u26a0 \u957f\u6309\u6062\u590d\u51fa\u5382\u8bbe\u7f6e" },
    { "t_58ef4036", "\u6ee4\u82af\u5bff\u547d 82%" },
    { "t_5d42e4b9", "\u7a7a\u6c14\u9875" },
    { "t_60449bad", "\u25c6 \u590d\u4f4d" },
    { "t_65f0765f", "\u4eca\u65e5 4 \u676f" },
    { "t_68ea5dd4", "\u7cfb\u7edf\u8bbe\u7f6e" },
    { "t_6acfa1db", "\u6d17\u8863\u673a" },
    { "t_720ec669", "\u5496\u5561" },
    { "t_754cd3e2", "\u5c4f\u5e55\u4eae\u5ea6" },
    { "t_785f3ec7", "22" },
    { "t_7a762e00", "\u5df2\u5b8c\u6210 0%" },
    { "t_7ef8edd6", "\u68c9\u7ec7\u7269" },
    { "t_81e5823a", "\u4eae\u5ea6 70 %" },
    { "t_88c79b6a", "\u53a8\u623fPM2.5" },
    { "t_8c1b25e3", "\u25b6 \u542f\u52a8\u6d17\u6da4" },
    { "t_8d0b69da", "\u76ee\u6807 92\u2103" },
    { "t_913ea1d8", "\u5496\u5561\u673a" },
    { "t_9d43989e", "\u5df2\u9009\u7a0b\u5e8f \u68c9\u7ec7\u7269" },
    { "t_a15e3531", "\u7eff\u91ce\u667a\u6167\u5bb6" },
    { "t_ab15498d", "02 / \u51b2\u716e\u53c2\u6570" },
    { "t_adf22821", "\u73b0\u78e8\u5496\u5561\u673a" },
    { "t_ae28dba0", "02 / \u98ce\u91cf\u8c03\u8282" },
    { "t_b02e0cd9", "\u6c34\u6e29 25\u2103 \u00b7 \u5269\u4f59 0min" },
    { "t_b3be332e", "\u4eca\u65e5\u5496\u5561" },
    { "t_b3c0a71b", "4 \u676f" },
    { "t_b48fd221", "\u8bbe\u7f6e\u9875" },
    { "t_b645fa90", "\u25cb \u5f85\u673a" },
    { "t_b8fb4d70", "\u6c34\u7bb1 62%" },
    { "t_b9b29d28", "\u6d17\u6da4" },
    { "t_b9bc8032", "\u25cf 3 \u53f0\u5728\u7ebf" },
    { "t_ba6f5ddc", "\u5feb\u6d17" },
    { "t_bdc11ea0", "\u53a8\u623f\u51c0\u5316\u5668" },
    { "t_c27aa1fc", "\u5f3a\u529b" },
    { "t_c3da7598", "\u25cb \u5f85\u673a \u00b7 \u5c31\u7eea" },
    { "t_c422f8ba", "\u25a0 \u505c\u6b62" },
    { "t_c65c88c1", "\u8fd1 7 \u65e5\u7528\u7535 kWh" },
    { "t_cb2d8762", "01 / \u5feb\u6377\u573a\u666f" },
    { "t_cd82e200", "\u25c6 \u6df1\u5ea6\u6d01\u51c0" },
    { "t_dd4a8750", "\u7a7a\u6c14" },
    { "t_df3d58c7", "\u8bbe\u7f6e" },
    { "t_e9ba4dd8", "\u7f8a\u6bdb" },
    { "t_f188e78e", "\u25a0 \u6682\u505c" },
    { "t_fdd8ff33", "\u63d0\u793a\u97f3" }
};
static const int s_default_count = 63;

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
