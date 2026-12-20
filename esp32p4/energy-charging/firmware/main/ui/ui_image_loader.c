/* ui_image_loader.c - simulator helper: load and fit local images at runtime.
 * generated UI runtime file. */
#include <stdlib.h>
#include <string.h>

#include "ui_image_loader.h"
#include "lvgl.h"

#if LVGL_VERSION_MAJOR >= 9 && defined(_WIN32)
/* stb_image is a simulator-only dependency; on MCU targets this file
 * compiles to nothing (like crash_guard.c) so the whole generated tree can
 * be copied into a board project and built without exclusions. */

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define UI_IMAGE_CACHE_SIZE 8

static const char * cache_path[UI_IMAGE_CACHE_SIZE];
static int32_t cache_w[UI_IMAGE_CACHE_SIZE];
static int32_t cache_h[UI_IMAGE_CACHE_SIZE];
static const char * cache_align[UI_IMAGE_CACHE_SIZE];
static lv_image_dsc_t * cache_dsc[UI_IMAGE_CACHE_SIZE];
static int cache_count = 0;

static lv_color32_t ui_pixel_from_stbi(const uint8_t * p)
{
    lv_color32_t c;
    c.blue = p[2];
    c.green = p[1];
    c.red = p[0];
    c.alpha = p[3];
    return c;
}

static void ui_image_scale(const char * align, const uint8_t * src, int32_t src_w, int32_t src_h,
                           int32_t box_w, int32_t box_h, lv_color32_t * dst)
{
    int32_t x, y;
    lv_color32_t transparent;
    memset(&transparent, 0, sizeof(transparent));

    /* Default / all others -> contain/center the fitted image in the box. */
    int is_stretch = (lv_strcmp(align, "stretch") == 0 || lv_strcmp(align, "auto") == 0);
    int is_cover = (lv_strcmp(align, "cover") == 0);

    /* Clear to transparent. */
    for(y = 0; y < box_h; y++) {
        for(x = 0; x < box_w; x++) {
            dst[y * box_w + x] = transparent;
        }
    }

    if(src_w <= 0 || src_h <= 0 || box_w <= 0 || box_h <= 0) return;

    if(is_stretch) {
        for(y = 0; y < box_h; y++) {
            int32_t sy = (int32_t)(((int64_t)y * src_h) / box_h);
            if(sy >= src_h) sy = src_h - 1;
            for(x = 0; x < box_w; x++) {
                int32_t sx = (int32_t)(((int64_t)x * src_w) / box_w);
                if(sx >= src_w) sx = src_w - 1;
                dst[y * box_w + x] = ui_pixel_from_stbi(&src[(sy * src_w + sx) * 4]);
            }
        }
    }
    else if(is_cover) {
        float rx = (float)box_w / (float)src_w;
        float ry = (float)box_h / (float)src_h;
        float r = (rx > ry) ? rx : ry;
        int32_t out_w = (int32_t)((float)src_w * r);
        int32_t out_h = (int32_t)((float)src_h * r);
        if(out_w < box_w) out_w = box_w;
        if(out_h < box_h) out_h = box_h;
        int32_t crop_x = (out_w - box_w) / 2;
        int32_t crop_y = (out_h - box_h) / 2;
        for(y = 0; y < box_h; y++) {
            for(x = 0; x < box_w; x++) {
                int32_t ox = x + crop_x;
                int32_t oy = y + crop_y;
                int32_t sx = (int32_t)(((int64_t)ox * src_w) / out_w);
                int32_t sy = (int32_t)(((int64_t)oy * src_h) / out_h);
                if(sx >= src_w) sx = src_w - 1;
                if(sy >= src_h) sy = src_h - 1;
                dst[y * box_w + x] = ui_pixel_from_stbi(&src[(sy * src_w + sx) * 4]);
            }
        }
    }
    else {
        /* contain / center / top / bottom / left / right / tile: fit inside box. */
        float rx = (float)box_w / (float)src_w;
        float ry = (float)box_h / (float)src_h;
        float r = (rx < ry) ? rx : ry;
        if(r > 1.0f && lv_strcmp(align, "contain") != 0 && lv_strcmp(align, "center") != 0) {
            /* For "center" with a small image, keep original size. */
            r = 1.0f;
        }
        int32_t out_w = (int32_t)((float)src_w * r);
        int32_t out_h = (int32_t)((float)src_h * r);
        if(out_w > box_w) out_w = box_w;
        if(out_h > box_h) out_h = box_h;
        int32_t off_x = (box_w - out_w) / 2;
        int32_t off_y = (box_h - out_h) / 2;
        for(y = 0; y < out_h; y++) {
            int32_t sy = (int32_t)(((int64_t)y * src_h) / out_h);
            if(sy >= src_h) sy = src_h - 1;
            for(x = 0; x < out_w; x++) {
                int32_t sx = (int32_t)(((int64_t)x * src_w) / out_w);
                if(sx >= src_w) sx = src_w - 1;
                dst[(off_y + y) * box_w + (off_x + x)] = ui_pixel_from_stbi(&src[(sy * src_w + sx) * 4]);
            }
        }
    }
}

const lv_image_dsc_t * ui_load_image_file(const char * path, int32_t box_w, int32_t box_h, const char * align)
{
    if(path == NULL || box_w <= 0 || box_h <= 0) return NULL;
    if(align == NULL) align = "stretch";

    int i;
    for(i = 0; i < cache_count; i++) {
        if(cache_w[i] == box_w && cache_h[i] == box_h
           && lv_strcmp(cache_path[i], path) == 0
           && lv_strcmp(cache_align[i], align) == 0)
            return cache_dsc[i];
    }

    lv_fs_file_t f;
    memset(&f, 0, sizeof(f));
    if(lv_fs_open(&f, path, LV_FS_MODE_RD) != LV_FS_RES_OK) {
        LV_LOG_WARN("ui_load_image_file: cannot open %s", path);
        return NULL;
    }

    uint32_t file_size = 0;
    if(lv_fs_seek(&f, 0, LV_FS_SEEK_END) != LV_FS_RES_OK ||
       lv_fs_tell(&f, &file_size) != LV_FS_RES_OK ||
       lv_fs_seek(&f, 0, LV_FS_SEEK_SET) != LV_FS_RES_OK ||
       file_size == 0) {
        lv_fs_close(&f);
        LV_LOG_WARN("ui_load_image_file: cannot seek %s", path);
        return NULL;
    }

    uint8_t * file_buf = (uint8_t *)malloc(file_size);
    if(file_buf == NULL) {
        lv_fs_close(&f);
        LV_LOG_WARN("ui_load_image_file: cannot allocate %u bytes for %s", (unsigned)file_size, path);
        return NULL;
    }

    uint32_t br = 0;
    if(lv_fs_read(&f, file_buf, file_size, &br) != LV_FS_RES_OK || br != file_size) {
        free(file_buf);
        lv_fs_close(&f);
        LV_LOG_WARN("ui_load_image_file: cannot read %s (%u/%u)", path, (unsigned)br, (unsigned)file_size);
        return NULL;
    }
    lv_fs_close(&f);

    int src_w = 0, src_h = 0;
    stbi_uc * src = stbi_load_from_memory(file_buf, (int)br, &src_w, &src_h, NULL, 4);
    free(file_buf);

    if(src == NULL || src_w <= 0 || src_h <= 0) {
        LV_LOG_WARN("ui_load_image_file: cannot decode %s", path);
        if(src) stbi_image_free(src);
        return NULL;
    }

    lv_color32_t * dst = (lv_color32_t *)malloc((uint32_t)box_w * (uint32_t)box_h * sizeof(lv_color32_t));
    if(dst == NULL) {
        stbi_image_free(src);
        return NULL;
    }

    ui_image_scale(align, src, src_w, src_h, box_w, box_h, dst);
    stbi_image_free(src);

    lv_image_dsc_t * dsc = (lv_image_dsc_t *)malloc(sizeof(lv_image_dsc_t));
    if(dsc == NULL) {
        free(dst);
        return NULL;
    }
    memset(dsc, 0, sizeof(lv_image_dsc_t));
    dsc->header.magic = LV_IMAGE_HEADER_MAGIC;
    dsc->header.cf = LV_COLOR_FORMAT_ARGB8888;
    dsc->header.w = box_w;
    dsc->header.h = box_h;
    dsc->header.stride = box_w * (int32_t)sizeof(lv_color32_t);
    dsc->header.flags = 0;
    dsc->data_size = (uint32_t)box_w * (uint32_t)box_h * sizeof(lv_color32_t);
    dsc->data = (uint8_t *)dst;

    if(cache_count < UI_IMAGE_CACHE_SIZE) {
        cache_path[cache_count] = lv_strdup(path);
        cache_w[cache_count] = box_w;
        cache_h[cache_count] = box_h;
        cache_align[cache_count] = lv_strdup(align);
        cache_dsc[cache_count] = dsc;
        cache_count++;
    }

    return dsc;
}

#else

#include "ui_image_loader.h"

const lv_image_dsc_t * ui_load_image_file(const char * path, int32_t box_w, int32_t box_h, const char * align)
{
    (void)path;
    (void)box_w;
    (void)box_h;
    (void)align;
    return NULL;
}

#endif
