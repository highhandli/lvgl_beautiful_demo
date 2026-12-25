#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_check.h"
#include "esp_mmap_assets.h"
#include "esp_lv_fs.h"
#include "esp_lcd_panel_rgb.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "nvs_flash.h"

#include "ui/ui_ai.h"
#include "waveshare_rgb_lcd_port.h"
#include "lvgl_port.h"

#define DEV_WIFI_SSID "JH-061058"
#define DEV_WIFI_PASS "gaowenli"

static const char *TAG = "app";

/* Dev debug: dump the RGB panel framebuffer (2x downsampled RGB565) over
 * UART0. LVGL8 has no lv_snapshot — the panel fb IS the rendered image.
 * Row markers let the host tolerate serial byte loss without shear. */
static void fb_dump_task(void *arg)
{
    vTaskDelay(pdMS_TO_TICKS(6000));
    /* Two dumps cover the regression capture window; afterwards the task
     * exits and the UART/CPU go back to normal operation. An always-on
     * dump loop drowns UART0 (~400KB/frame) and starves the touch path. */
    for (int round = 0; round < 2; round++) {
        esp_lcd_panel_handle_t panel = waveshare_rgb_lcd_get_panel();
        if (!panel) {
            printf("@@SNAPFAIL nopanel@@\n");
            vTaskDelete(NULL);
            return;
        }
        void *fb[2] = { NULL, NULL };
        if (esp_lcd_rgb_panel_get_frame_buffer(panel, 2, &fb[0], &fb[1]) != ESP_OK) {
            printf("@@SNAPFAIL nofb@@\n");
            vTaskDelete(NULL);
            return;
        }
        const int W = 800, H = 480;
        /* pick the buffer with more non-background pixels — the other may be stale */
        const uint16_t *best = fb[0];
        if (fb[1]) {
            const uint16_t *a = fb[0], *b = fb[1];
            int64_t sa = 0, sb = 0;
            for (int i = 0; i < W * H; i += 97) { sa += a[i] & 0xFF; sb += b[i] & 0xFF; }
            if (sb > sa) best = fb[1];
        }
        esp_log_level_set("*", ESP_LOG_NONE);
        printf("@@SNAP %d %d tp=%d@@\n", W, H, waveshare_rgb_lcd_tp_state());
        const uint16_t *px = best;
        static const char HEX[] = "0123456789abcdef";
        for (int y = 0; y + 1 < H; y += 2) {
            printf("R%03d ", y);
            for (int x = 0; x + 1 < W; x += 2) {
                uint16_t p = px[y * W + x];
                char b[5] = { HEX[(p >> 12) & 15], HEX[(p >> 8) & 15], HEX[(p >> 4) & 15], HEX[p & 15], 0 };
                printf("%s", b);
            }
            putchar('\n');
        }
        printf("@@END@@\n");
        vTaskDelay(pdMS_TO_TICKS(4000));   /* re-dump so late monitors can still grab a frame */
    }
    /* Restore console logging — the dump mutes it to keep the stream clean. */
    esp_log_level_set("*", ESP_LOG_INFO);
    printf("@@SNAPDONE@@\n");
    vTaskDelete(NULL);
}

static void wifi_event_handler(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
        ESP_LOGW(TAG, "disconnected, retrying");
        esp_wifi_connect();
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        const ip_event_got_ip_t *e = (const ip_event_got_ip_t *)data;
        ESP_LOGI(TAG, "got ip: " IPSTR, IP2STR(&e->ip_info.ip));
    }
}

/* Dev hook: station mode. Runs async — the UI does not wait for an IP. */
static void wifi_hook_init(void)
{
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID,
                                                      wifi_event_handler, NULL, NULL));
    ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP,
                                                      wifi_event_handler, NULL, NULL));
    wifi_config_t sta = {
        .sta = {
            .ssid = DEV_WIFI_SSID,
            .password = DEV_WIFI_PASS,
            .threshold.authmode = WIFI_AUTH_WPA2_PSK,
        },
    };
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &sta));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_LOGI(TAG, "connecting to %s", DEV_WIFI_SSID);
}

void app_main(void)
{
    ESP_LOGI(TAG, "lvgl_ui_s3_test started");

    esp_err_t nvs_ret = nvs_flash_init();
    if (nvs_ret == ESP_ERR_NVS_NO_FREE_PAGES || nvs_ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        nvs_ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(nvs_ret);

    ESP_ERROR_CHECK(waveshare_esp32_s3_rgb_lcd_init());
    ESP_ERROR_CHECK(wavesahre_rgb_lcd_bl_on());

    /* Asset blob (ui_texts.txt) on the 'storage' partition -> LVGL 'P:' drive.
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

    /* Block until the LVGL mutex is ours. lvgl_port_lock(0) is a try-lock:
     * when the lvgl task already holds it, ui_init() would run unlocked and
     * race lv_timer_handler on lv_event_send()'s global event_head list —
     * leaving a stale stack pointer that crashed the first object delete. */
    if(lvgl_port_lock(-1)) {
        ui_init();
        lvgl_port_unlock();
    }

    /* WiFi last: async connect so it cannot stall the LCD/touch probe chain.
     * (Starting it before waveshare init wedged the CH422G i2c reset write.) */
    wifi_hook_init();

    /* Priority 1: below the LVGL task (2) so the UART TX spin-wait can't
     * starve lv_timer_handler (it starved touch input before). */
    xTaskCreate(fb_dump_task, "fbdump", 6144, NULL, 1, NULL);

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
