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
    { "t_0a78bc7c", "\u8bf7\u5373\u626b \u00b7 \u672a\u9884\u7ea6" },
    { "t_0f0aa84e", "\u623f\u6001 \u00b7 \u5165\u4f4f" },
    { "t_18dade05", "\u706f\u7ec4\u4eae\u5ea6 85%" },
    { "t_1e31786e", "\u5f53\u524d \u00b7 \u660e\u4eae" },
    { "t_2cbefaa0", "24\u2103" },
    { "t_35f0b1eb", "\u25cf \u5728\u7ebf 6 \u53f0 \u00b7 2 \u6761\u5f85\u5904\u7406\u544a\u8b66" },
    { "t_3b016585", "\u25cf \u8212\u9002" },
    { "t_3e18d5ea", "\u5ba2\u623f\u670d\u52a1" },
    { "t_3e95818a", "\u573a\u666f \u00b7 \u660e\u4eae" },
    { "t_412c51e7", "\u26a0 \u544a\u8b66\u8bb0\u5f55" },
    { "t_41665be2", "\u26a0 \u547c\u53eb\u524d\u53f0" },
    { "t_4e75da5e", "\u2605 \u573a\u666f\u6a21\u5f0f" },
    { "t_56410fc6", "\u542f\u52a8" },
    { "t_5800fd71", "\u26a0 \u5367\u5ba4\u6e29\u5ea6 28.5\u2103 \u00b7 10:42" },
    { "t_5883b725", "\u8bf7\u53ca\u65f6\u5904\u7406 \u00b7 \u524d\u53f0\u5c06\u6536\u5230\u901a\u77e5" },
    { "t_5b137770", "\u2600 \u660e\u4eae" },
    { "t_5dcb083c", "\u2190 \u8fd4\u56de\u603b\u89c8" },
    { "t_617026c7", "\u5ba4\u5185\u7a7a\u6c14PM2.5 \u4f18" },
    { "t_6787794a", "\u544a\u8b66\u8bb0\u5f55" },
    { "t_690e401d", "\u8282\u80fd \u00b7 \u5df2\u5173\u95ed" },
    { "t_6a918a38", "\u260e \u5ba2\u623f\u670d\u52a1" },
    { "t_6b82c7ab", "\u260e \u547c\u53eb\u95e8\u94c3" },
    { "t_76eed539", "\u5168\u706f\u4eae\u8d77 \u00b7 \u7a97\u5e18\u534a\u5f00 \u00b7 \u7a7a\u8c03 24\u2103" },
    { "t_79a30e5e", "\u8bbe\u5b9a 24\u2103" },
    { "t_79e1c4ee", "02 / \u544a\u8b66\u8be6\u60c5" },
    { "t_7db2e189", "\u9759\u97f3" },
    { "t_7f87ad1c", "\u98ce\u901f 60%" },
    { "t_821343c8", "85%" },
    { "t_82163a4d", "\u25cf \u573a\u666f\u5df2\u540c\u6b65\u81f3\u7a7a\u8c03\u4e0e\u7a97\u5e18" },
    { "t_830410bd", "\u2605 \u9605\u8bfb" },
    { "t_88a72273", "\u81ea\u52a8\u6a21\u5f0f \u00b7 \u6309\u623f\u6001\u8c03\u8282" },
    { "t_898b2750", "\u25c0 \u79bb\u5f00" },
    { "t_8b24452f", "\u957f\u6309\u547c\u53eb\u524d\u53f0 \u00b7 \u8bf7\u8c28\u614e\u64cd\u4f5c" },
    { "t_8ec7cb78", "\u25cf \u95e8\u78c1\u672a\u95ed \u00b7 10:20" },
    { "t_95ac0ce3", "\u590d\u4f4d" },
    { "t_9c24990e", "01 / \u5feb\u6377\u5165\u53e3" },
    { "t_a08742a8", "\u2601 \u7761\u7720" },
    { "t_a264e670", "\u5ba2\u623f\u4e2d\u63a7" },
    { "t_aabeaf86", "\u514d\u6253\u6270 \u00b7 \u5df2\u5173\u95ed" },
    { "t_bd3eb6b2", "\u6e29\u63a7" },
    { "t_c7920b97", "\u573a\u666f\u6a21\u5f0f" },
    { "t_ca4d973c", "\u505c\u6b62" },
    { "t_cd088401", "\u2713 \u786e\u8ba4\u5904\u7406" },
    { "t_e69b4be2", "2 \u6761\u5f85\u5904\u7406" },
    { "t_e7922ad6", "\u623f\u95f4 XX-808" },
    { "t_e8f84e7d", "\u6e29\u5ea6\u63a7\u5236" },
    { "t_ec309ab2", "\u670d\u52a1" },
    { "t_efceeebf", "\u25cf \u8fd0\u884c\u4e2d" },
    { "t_fa5433b1", "\u26a0 \u5ba4\u6e29\u5f02\u5e38 \u00b7 28.5\u2103" },
    { "t_fb99c5b4", "\u95e8\u94c3 \u00b7 \u5f85\u673a" }
};
static const int s_default_count = 50;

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
