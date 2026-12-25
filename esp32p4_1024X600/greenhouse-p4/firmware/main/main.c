/*
 * Energy charging station demo — ESP32-P4-WIFI6-Touch-LCD-7B
 *
 * Brings up the MIPI-DSI panel + GT911 touch through the board BSP, mounts
 * the storage-partition asset blob as LVGL drive 'P:' (runtime text table),
 * then starts the generated UI.
 *
 * SPDX-License-Identifier: MIT
 */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_mmap_assets.h"
#include "esp_lv_fs.h"
#include "nvs_flash.h"
#include "lvgl.h"
#include "bsp/esp-bsp.h"
#include "bsp/display.h"
#include "ui/ui_ai.h"

static const char *TAG = "app";

void app_main(void)
{
    ESP_ERROR_CHECK(nvs_flash_init());

    bsp_display_cfg_t cfg = {
        .lv_adapter_cfg = ESP_LV_ADAPTER_DEFAULT_CONFIG(),
        .rotation = ESP_LV_ADAPTER_ROTATE_0,   /* UI is designed 1024x600 — matches the panel, no rotation */
        .tear_avoid_mode = ESP_LV_ADAPTER_TEAR_AVOID_MODE_TRIPLE_PARTIAL,
        .touch_flags = {
            .swap_xy = 0,   /* BSP-calibrated GT911 mapping for native panel orientation */
            .mirror_x = 1,
            .mirror_y = 1,
        },
    };
    lv_display_t *display = bsp_display_start_with_config(&cfg);
    ESP_ERROR_CHECK(display != NULL ? ESP_OK : ESP_FAIL);

    bsp_display_backlight_on();

    /* Asset blob (ui_texts.txt …) on the 'storage' partition → LVGL 'P:' drive.
     * Must be up before ui_init() — labels resolve text at build time. */
    mmap_assets_handle_t assets = NULL;
    esp_lv_fs_handle_t lv_fs = NULL;
    const mmap_assets_config_t assets_cfg = {
        .partition_label = "storage",
        .max_files = 8,
        .flags = { .mmap_enable = 1, .use_fs = 0, .full_check = 0 },
    };
    if (mmap_assets_new(&assets_cfg, &assets) == ESP_OK) {
        const fs_cfg_t fs_cfg = { .fs_letter = 'P',
                                  .fs_nums = mmap_assets_get_stored_files(assets),
                                  .fs_assets = assets };
        if (esp_lv_fs_desc_init(&fs_cfg, &lv_fs) != ESP_OK) {
            ESP_LOGW(TAG, "P: drive init failed — ui_texts falls back to embedded table");
        }
    } else {
        ESP_LOGW(TAG, "storage assets blob missing — ui_texts falls back to embedded table");
    }

    ESP_ERROR_CHECK(bsp_display_lock(-1) ? ESP_OK : ESP_ERR_TIMEOUT);

    ui_init();

    bsp_display_unlock();
}
