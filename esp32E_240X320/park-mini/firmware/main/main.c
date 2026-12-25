/*
 * 2.8inch ESP32-32E display module (E32R28T / E32N28T)
 * ILI9341 240x320 SPI LCD + LVGL 9 + XPT2046 resistive touch demo
 *
 * LCD   (SPI2/HSPI): SCK=14 MISO=12 MOSI=13 CS=15 DC=2 RST=EN BL=21(active high)
 * Touch (SPI3/VSPI): SCK=25 DOUT/MISO=39 DIN/MOSI=32 CS=33 PENIRQ=36
 */

#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_ili9341.h"
#include "esp_lcd_touch.h"
#include "esp_lcd_touch_xpt2046.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "esp_lvgl_port.h"
#include "lvgl.h"
#include "ui_ai.h"

static const char *TAG = "e32r28t";

/* ---------------- LCD ---------------- */
#define LCD_HOST            SPI2_HOST
#define PIN_NUM_LCD_SCLK    14
#define PIN_NUM_LCD_MISO    12
#define PIN_NUM_LCD_MOSI    13
#define PIN_NUM_LCD_CS      15
#define PIN_NUM_LCD_DC      2
#define PIN_NUM_LCD_BL      21

#define LCD_H_RES           240
#define LCD_V_RES           320
#define LCD_PCLK_HZ         (40 * 1000 * 1000)
#define LCD_BUF_LINES       60   /* LVGL draw buffer lines */

/* ---------------- Touch (XPT2046) ---------------- */
#define TOUCH_HOST          SPI3_HOST
#define PIN_NUM_TOUCH_SCK   25
#define PIN_NUM_TOUCH_MISO  39   /* RTP_DOUT */
#define PIN_NUM_TOUCH_MOSI  32   /* RTP_DIN  */
#define PIN_NUM_TOUCH_CS    33
#define PIN_NUM_TOUCH_IRQ   36   /* RTP_IRQ (PENIRQ) */

/* Raw ADC calibration of the resistive panel -> screen pixels.
 * Tune these from the "touch raw" logs if the dot is offset. */
#define TOUCH_RAW_MIN_X     300
#define TOUCH_RAW_MAX_X     3900
#define TOUCH_RAW_MIN_Y     250
#define TOUCH_RAW_MAX_Y     3800
#define TOUCH_SWAP_XY       0
#define TOUCH_MIRROR_X      1
#define TOUCH_MIRROR_Y      0

static esp_lcd_touch_handle_t s_tp;


static int touch_map_raw(int v, int in_min, int in_max, int out_max)
{
    if (v <= in_min) {
        return 0;
    }
    if (v >= in_max) {
        return out_max;
    }
    return (v - in_min) * out_max / (in_max - in_min);
}

/* Called by esp_lcd_touch after reading the controller - apply calibration */
static void touch_process_coords(esp_lcd_touch_handle_t tp, uint16_t *x, uint16_t *y,
                                 uint16_t *strength, uint8_t *point_num,
                                 uint8_t max_point_num)
{
    if (*point_num == 0) {
        return;
    }
    int rx = x[0];
    int ry = y[0];
    int px = touch_map_raw(rx, TOUCH_RAW_MIN_X, TOUCH_RAW_MAX_X, LCD_H_RES - 1);
    int py = touch_map_raw(ry, TOUCH_RAW_MIN_Y, TOUCH_RAW_MAX_Y, LCD_V_RES - 1);
#if TOUCH_SWAP_XY
    int tmp = px;
    px = py;
    py = tmp;
#endif
#if TOUCH_MIRROR_X
    px = LCD_H_RES - 1 - px;
#endif
#if TOUCH_MIRROR_Y
    py = LCD_V_RES - 1 - py;
#endif
    x[0] = px;
    y[0] = py;

    static int64_t last_log;
    int64_t now = esp_timer_get_time();
    if (now - last_log > 500 * 1000) {
        last_log = now;
        ESP_LOGI(TAG, "touch raw(%d,%d) -> (%d,%d)", rx, ry, px, py);
    }
}

/* ---------------- HW init ---------------- */
static esp_lcd_panel_handle_t lcd_init(esp_lcd_panel_io_handle_t *out_io)
{
    ESP_LOGI(TAG, "Initialize LCD SPI bus");
    spi_bus_config_t buscfg = {
        .sclk_io_num = PIN_NUM_LCD_SCLK,
        .mosi_io_num = PIN_NUM_LCD_MOSI,
        .miso_io_num = PIN_NUM_LCD_MISO,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = LCD_H_RES * LCD_BUF_LINES * sizeof(uint16_t) + 8,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(LCD_HOST, &buscfg, SPI_DMA_CH_AUTO));

    esp_lcd_panel_io_handle_t io_handle = NULL;
    esp_lcd_panel_io_spi_config_t io_config = {
        .dc_gpio_num = PIN_NUM_LCD_DC,
        .cs_gpio_num = PIN_NUM_LCD_CS,
        .pclk_hz = LCD_PCLK_HZ,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
        .spi_mode = 0,
        .trans_queue_depth = 10,
    };
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)LCD_HOST,
                                           &io_config, &io_handle));

    esp_lcd_panel_handle_t panel_handle = NULL;
    esp_lcd_panel_dev_config_t panel_config = {
        .reset_gpio_num = -1, /* LCD reset wired to ESP32 EN */
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_BGR,
        .bits_per_pixel = 16,
    };
    ESP_ERROR_CHECK(esp_lcd_new_panel_ili9341(io_handle, &panel_config,
                                              &panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_reset(panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_mirror(panel_handle, false, false));
    ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel_handle, true));

    gpio_config_t bk = {
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = 1ULL << PIN_NUM_LCD_BL,
    };
    ESP_ERROR_CHECK(gpio_config(&bk));
    gpio_set_level(PIN_NUM_LCD_BL, 1);

    *out_io = io_handle;
    return panel_handle;
}

static void touch_init(void)
{
    ESP_LOGI(TAG, "Initialize touch SPI bus (XPT2046)");
    spi_bus_config_t buscfg = {
        .sclk_io_num = PIN_NUM_TOUCH_SCK,
        .mosi_io_num = PIN_NUM_TOUCH_MOSI,
        .miso_io_num = PIN_NUM_TOUCH_MISO,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 32,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(TOUCH_HOST, &buscfg, SPI_DMA_DISABLED));

    esp_lcd_panel_io_handle_t tp_io = NULL;
    esp_lcd_panel_io_spi_config_t tp_io_config =
        ESP_LCD_TOUCH_IO_SPI_XPT2046_CONFIG(PIN_NUM_TOUCH_CS);
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)TOUCH_HOST,
                                           &tp_io_config, &tp_io));

    esp_lcd_touch_config_t tp_cfg = {
        .x_max = 4096,   /* raw ADC range; screen mapping done in process_coordinates */
        .y_max = 4096,
        .rst_gpio_num = GPIO_NUM_NC,
        .int_gpio_num = GPIO_NUM_NC, /* PENIRQ unused, polling by pressure */
        .levels = {
            .reset = 0,
            .interrupt = 0,
        },
        .flags = {
            .swap_xy = 0,
            .mirror_x = 0,
            .mirror_y = 0,
        },
        .process_coordinates = touch_process_coords,
    };
    ESP_ERROR_CHECK(esp_lcd_touch_new_spi_xpt2046(tp_io, &tp_cfg, &s_tp));
}

void app_main(void)
{
    esp_lcd_panel_io_handle_t lcd_io = NULL;
    esp_lcd_panel_handle_t panel = lcd_init(&lcd_io);
    touch_init();

    ESP_LOGI(TAG, "Initialize LVGL port");
    const lvgl_port_cfg_t lvgl_cfg = ESP_LVGL_PORT_INIT_CONFIG();
    ESP_ERROR_CHECK(lvgl_port_init(&lvgl_cfg));

    const lvgl_port_display_cfg_t disp_cfg = {
        .io_handle = lcd_io,
        .panel_handle = panel,
        .control_handle = NULL,
        .buffer_size = LCD_H_RES * LCD_BUF_LINES,
        .double_buffer = true,
        .trans_size = 0,
        .hres = LCD_H_RES,
        .vres = LCD_V_RES,
        .monochrome = false,
        .rotation = {
            .swap_xy = false,
            .mirror_x = true,
            .mirror_y = false,
        },
        .rounder_cb = NULL,
        .color_format = LV_COLOR_FORMAT_RGB565,
        .flags = {
            .buff_dma = true,
            .buff_spiram = false,
            .sw_rotate = false,
            .swap_bytes = true,
            .full_refresh = false,
            .direct_mode = false,
        },
    };
    lv_display_t *disp = lvgl_port_add_disp(&disp_cfg);
    ESP_LOGI(TAG, "LVGL display %p", disp);

    const lvgl_port_touch_cfg_t touch_cfg = {
        .disp = disp,
        .handle = s_tp,
        .scale = { .x = 0, .y = 0 }, /* 1.0 */
    };
    lv_indev_t *touch_indev = lvgl_port_add_touch(&touch_cfg);
    ESP_LOGI(TAG, "LVGL touch indev %p", touch_indev);

    lvgl_port_lock(0);
    ui_init();
    lvgl_port_unlock();

    ESP_LOGI(TAG, "UI ready");
}
