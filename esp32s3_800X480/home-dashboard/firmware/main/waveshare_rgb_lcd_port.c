/*
 * SPDX-FileCopyrightText: 2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include "waveshare_rgb_lcd_port.h"

static const char *TAG = "example";

// VSYNC event callback function
IRAM_ATTR static bool rgb_lcd_on_vsync_event(esp_lcd_panel_handle_t panel, const esp_lcd_rgb_panel_event_data_t *edata, void *user_ctx)
{
    return lvgl_port_notify_rgb_vsync();
}

#if CONFIG_EXAMPLE_LCD_TOUCH_CONTROLLER_GT911
/**
 * @brief I2C master initialization
 */
#endif

static bool s_i2c_bus_ok = false;
static bool s_tp_cfg_dev_ok = false;   /* 0x38 (CH422G cfg / GT911 addr) ACKs? */
static int s_tp_state = 0; /* 0=bus dead, 1=bus ok but GT911 failed, 2=touch live */

int waveshare_rgb_lcd_tp_state(void)
{
    return s_tp_state;
}

#if CONFIG_EXAMPLE_LCD_TOUCH_CONTROLLER_GT911

/* Bit-bang one START+addr byte and sample the ACK bit. Used BEFORE the
 * legacy driver is installed: when the bus is wedged, driver transactions
 * can hang past their timeout, so probing must be pure GPIO. */
static bool i2c_bb_probe(uint8_t addr7)
{
    /* START */
    gpio_set_level(I2C_MASTER_SDA_IO, 1);
    gpio_set_level(I2C_MASTER_SCL_IO, 1);
    esp_rom_delay_us(5);
    gpio_set_level(I2C_MASTER_SDA_IO, 0);
    esp_rom_delay_us(5);
    gpio_set_level(I2C_MASTER_SCL_IO, 0);
    esp_rom_delay_us(5);
    uint8_t byte = (addr7 << 1); /* write */
    for (int i = 7; i >= 0; i--) {
        gpio_set_level(I2C_MASTER_SDA_IO, (byte >> i) & 1);
        esp_rom_delay_us(5);
        gpio_set_level(I2C_MASTER_SCL_IO, 1);
        esp_rom_delay_us(5);
        gpio_set_level(I2C_MASTER_SCL_IO, 0);
        esp_rom_delay_us(5);
    }
    /* ACK bit: release SDA, slave pulls it low */
    gpio_set_level(I2C_MASTER_SDA_IO, 1);
    esp_rom_delay_us(5);
    gpio_set_level(I2C_MASTER_SCL_IO, 1);
    esp_rom_delay_us(5);
    bool ack = (gpio_get_level(I2C_MASTER_SDA_IO) == 0);
    gpio_set_level(I2C_MASTER_SCL_IO, 0);
    esp_rom_delay_us(5);
    /* STOP */
    gpio_set_level(I2C_MASTER_SDA_IO, 0);
    esp_rom_delay_us(5);
    gpio_set_level(I2C_MASTER_SCL_IO, 1);
    esp_rom_delay_us(5);
    gpio_set_level(I2C_MASTER_SDA_IO, 1);
    esp_rom_delay_us(5);
    return ack;
}

static esp_err_t i2c_master_init(void)
{
    int i2c_master_port = I2C_MASTER_NUM;

    /* Bus recovery: a mid-transaction reset can leave the IO expander holding
     * SDA low, which deadlocks the first i2c_master_write_to_device. Bit-bang
     * up to 9 SCL clocks + STOP before installing the driver. */
    gpio_set_direction(I2C_MASTER_SDA_IO, GPIO_MODE_INPUT_OUTPUT_OD);
    gpio_set_direction(I2C_MASTER_SCL_IO, GPIO_MODE_INPUT_OUTPUT_OD);
    gpio_set_level(I2C_MASTER_SDA_IO, 1);
    gpio_set_level(I2C_MASTER_SCL_IO, 1);
    esp_rom_delay_us(5);
    for (int i = 0; i < 9 && gpio_get_level(I2C_MASTER_SDA_IO) == 0; i++) {
        gpio_set_level(I2C_MASTER_SCL_IO, 0);
        esp_rom_delay_us(5);
        gpio_set_level(I2C_MASTER_SCL_IO, 1);
        esp_rom_delay_us(5);
    }
    /* STOP: SDA low -> high while SCL high */
    gpio_set_level(I2C_MASTER_SDA_IO, 0);
    esp_rom_delay_us(5);
    gpio_set_level(I2C_MASTER_SDA_IO, 1);
    esp_rom_delay_us(5);

    /* If the CH422G expander does not ACK, the bus is still wedged — leave
     * s_i2c_bus_ok false and skip every driver transaction (they can hang
     * past their timeout on this driver). */
    s_i2c_bus_ok = i2c_bb_probe(0x24);
    s_tp_cfg_dev_ok = i2c_bb_probe(0x38);
    ESP_LOGI(TAG, "i2c probe 0x24 -> %s, 0x38 -> %s",
             s_i2c_bus_ok ? "ACK" : "NO ACK (bus wedged?)",
             s_tp_cfg_dev_ok ? "ACK" : "NO ACK");

    if (!s_i2c_bus_ok) {
        return ESP_ERR_NOT_FOUND;
    }

    i2c_config_t i2c_conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_MASTER_FREQ_HZ,
    };

    // Configure I2C parameters
    i2c_param_config(i2c_master_port, &i2c_conf);

    // Install I2C driver
    return i2c_driver_install(i2c_master_port, i2c_conf.mode, 0, 0, 0);
}

// GPIO initialization
void gpio_init(void)
{
    // Zero-initialize the config structure
    gpio_config_t io_conf = {};
    // Disable interrupt
    io_conf.intr_type = GPIO_INTR_DISABLE;
    // Bit mask of the pins, use GPIO4 here
    io_conf.pin_bit_mask = GPIO_INPUT_PIN_SEL;
    // Set as input mode
    io_conf.mode = GPIO_MODE_OUTPUT;

    gpio_config(&io_conf);
}

/* Bit-bang a full write transaction (START, addr|W, data byte, STOP).
 * Works only while the legacy i2c driver does NOT own the pins. */
static void i2c_bb_write(uint8_t addr7, uint8_t data)
{
    gpio_set_direction(I2C_MASTER_SDA_IO, GPIO_MODE_INPUT_OUTPUT_OD);
    gpio_set_direction(I2C_MASTER_SCL_IO, GPIO_MODE_INPUT_OUTPUT_OD);
    /* START */
    gpio_set_level(I2C_MASTER_SDA_IO, 1);
    gpio_set_level(I2C_MASTER_SCL_IO, 1);
    esp_rom_delay_us(5);
    gpio_set_level(I2C_MASTER_SDA_IO, 0);
    esp_rom_delay_us(5);
    gpio_set_level(I2C_MASTER_SCL_IO, 0);
    esp_rom_delay_us(5);
    for (int phase = 0; phase < 2; phase++) {
        uint8_t byte = phase == 0 ? (uint8_t)(addr7 << 1) : data;
        for (int i = 7; i >= 0; i--) {
            gpio_set_level(I2C_MASTER_SDA_IO, (byte >> i) & 1);
            esp_rom_delay_us(5);
            gpio_set_level(I2C_MASTER_SCL_IO, 1);
            esp_rom_delay_us(5);
            gpio_set_level(I2C_MASTER_SCL_IO, 0);
            esp_rom_delay_us(5);
        }
        /* ACK bit: release SDA, sample (ignored) */
        gpio_set_level(I2C_MASTER_SDA_IO, 1);
        esp_rom_delay_us(5);
        gpio_set_level(I2C_MASTER_SCL_IO, 1);
        esp_rom_delay_us(5);
        gpio_set_level(I2C_MASTER_SCL_IO, 0);
        esp_rom_delay_us(5);
    }
    /* STOP */
    gpio_set_level(I2C_MASTER_SDA_IO, 0);
    esp_rom_delay_us(5);
    gpio_set_level(I2C_MASTER_SCL_IO, 1);
    esp_rom_delay_us(5);
    gpio_set_level(I2C_MASTER_SDA_IO, 1);
    esp_rom_delay_us(5);
}

/* Config write that survives the legacy-i2c deadlock: the CH422G writes at
 * 0x38 wedge i2c_master_write_to_device mid-transaction on this board, so
 * the driver is torn down, the byte goes out bit-banged, and the driver is
 * reinstalled for the GT911/esp_lcd path that follows. */
static esp_err_t i2c_cfg_write(uint8_t addr7, uint8_t data)
{
    ESP_LOGI(TAG, "cfg_write %02x <- %02x : del", addr7, data);
    i2c_driver_delete(I2C_MASTER_NUM);
    ESP_LOGI(TAG, "cfg_write %02x : bb", addr7);
    i2c_bb_write(addr7, data);
    ESP_LOGI(TAG, "cfg_write %02x : reinst", addr7);
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_MASTER_FREQ_HZ,
    };
    i2c_param_config(I2C_MASTER_NUM, &conf);
    return i2c_driver_install(I2C_MASTER_NUM, I2C_MODE_MASTER, 0, 0, 0);
}

// Reset the touch screen
void waveshare_esp32_s3_touch_reset()
{
    uint8_t write_buf = 0x01;
    esp_err_t r;
    r = i2c_master_write_to_device(I2C_MASTER_NUM, 0x24, &write_buf, 1, I2C_MASTER_TIMEOUT_MS / portTICK_PERIOD_MS);
    ESP_LOGI(TAG, "tp_reset w1 -> %s", esp_err_to_name(r));

    if (!s_tp_cfg_dev_ok) {
        ESP_LOGW(TAG, "tp_reset: 0x38 no ACK — skipping cfg writes");
        gpio_set_level(GPIO_INPUT_IO_4, 0);
        esp_rom_delay_us(300 * 1000);
        return;
    }

    // Reset the touch screen. It is recommended to reset the touch screen before using it.
    r = i2c_cfg_write(0x38, 0x2C);
    ESP_LOGI(TAG, "tp_reset w2 -> %s", esp_err_to_name(r));
    esp_rom_delay_us(100 * 1000);
    gpio_set_level(GPIO_INPUT_IO_4, 0);
    esp_rom_delay_us(100 * 1000);
    r = i2c_cfg_write(0x38, 0x2E);
    ESP_LOGI(TAG, "tp_reset w3 -> %s", esp_err_to_name(r));
    esp_rom_delay_us(200 * 1000);
}

#endif

static esp_lcd_panel_handle_t s_panel_handle = NULL;

esp_lcd_panel_handle_t waveshare_rgb_lcd_get_panel(void)
{
    return s_panel_handle;
}

// Initialize RGB LCD
esp_err_t waveshare_esp32_s3_rgb_lcd_init()
{
    ESP_LOGI(TAG, "Install RGB LCD panel driver"); // Log the start of the RGB LCD panel driver installation
    esp_lcd_panel_handle_t panel_handle = NULL; // Declare a handle for the LCD panel
    esp_lcd_rgb_panel_config_t panel_config = {
        .clk_src = LCD_CLK_SRC_DEFAULT, // Set the clock source for the panel
        .timings =  {
            .pclk_hz = EXAMPLE_LCD_PIXEL_CLOCK_HZ, // Pixel clock frequency
            .h_res = EXAMPLE_LCD_H_RES, // Horizontal resolution
            .v_res = EXAMPLE_LCD_V_RES, // Vertical resolution
            .hsync_pulse_width = 4, // Horizontal sync pulse width
            .hsync_back_porch = 8, // Horizontal back porch
            .hsync_front_porch = 8, // Horizontal front porch
            .vsync_pulse_width = 4, // Vertical sync pulse width
            .vsync_back_porch = 8, // Vertical back porch
            .vsync_front_porch = 8, // Vertical front porch
            .flags = {
                .pclk_active_neg = 1, // Active low pixel clock
            },
        },
        .data_width = EXAMPLE_RGB_DATA_WIDTH, // Data width for RGB
        .bits_per_pixel = EXAMPLE_RGB_BIT_PER_PIXEL, // Bits per pixel
        .num_fbs = LVGL_PORT_LCD_RGB_BUFFER_NUMS, // Number of frame buffers
        .bounce_buffer_size_px = EXAMPLE_RGB_BOUNCE_BUFFER_SIZE, // Bounce buffer size in pixels
        .sram_trans_align = 4, // SRAM transaction alignment
        .psram_trans_align = 64, // PSRAM transaction alignment
        .hsync_gpio_num = EXAMPLE_LCD_IO_RGB_HSYNC, // GPIO number for horizontal sync
        .vsync_gpio_num = EXAMPLE_LCD_IO_RGB_VSYNC, // GPIO number for vertical sync
        .de_gpio_num = EXAMPLE_LCD_IO_RGB_DE, // GPIO number for data enable
        .pclk_gpio_num = EXAMPLE_LCD_IO_RGB_PCLK, // GPIO number for pixel clock
        .disp_gpio_num = EXAMPLE_LCD_IO_RGB_DISP, // GPIO number for display
        .data_gpio_nums = {
            EXAMPLE_LCD_IO_RGB_DATA0,
            EXAMPLE_LCD_IO_RGB_DATA1,
            EXAMPLE_LCD_IO_RGB_DATA2,
            EXAMPLE_LCD_IO_RGB_DATA3,
            EXAMPLE_LCD_IO_RGB_DATA4,
            EXAMPLE_LCD_IO_RGB_DATA5,
            EXAMPLE_LCD_IO_RGB_DATA6,
            EXAMPLE_LCD_IO_RGB_DATA7,
            EXAMPLE_LCD_IO_RGB_DATA8,
            EXAMPLE_LCD_IO_RGB_DATA9,
            EXAMPLE_LCD_IO_RGB_DATA10,
            EXAMPLE_LCD_IO_RGB_DATA11,
            EXAMPLE_LCD_IO_RGB_DATA12,
            EXAMPLE_LCD_IO_RGB_DATA13,
            EXAMPLE_LCD_IO_RGB_DATA14,
            EXAMPLE_LCD_IO_RGB_DATA15,
        },
        .flags = {
            .fb_in_psram = 1, // Use PSRAM for framebuffer
        },
    };

    // Create a new RGB panel with the specified configuration
    ESP_ERROR_CHECK(esp_lcd_new_rgb_panel(&panel_config, &panel_handle));

    ESP_LOGI(TAG, "Initialize RGB LCD panel"); // Log the initialization of the RGB LCD panel
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel_handle)); // Initialize the LCD panel
    s_panel_handle = panel_handle; // stash for framebuffer diagnostics

    esp_lcd_touch_handle_t tp_handle = NULL; // Declare a handle for the touch panel
#if CONFIG_EXAMPLE_LCD_TOUCH_CONTROLLER_GT911
    ESP_LOGI(TAG, "Initialize I2C bus"); // Log the initialization of the I2C bus
    i2c_master_init(); // Initialize the I2C master (probes the bus first)
    ESP_LOGI(TAG, "Initialize GPIO"); // Log GPIO initialization
    gpio_init(); // Initialize GPIO pins
    ESP_LOGI(TAG, "Initialize Touch LCD"); // Log touch LCD initialization
    /* Only run the CH422G reset sequence + GT911 init when the bus actually
     * ACKs — a wedged bus wedges driver writes past their timeout. */
    if (s_i2c_bus_ok) {
    waveshare_esp32_s3_touch_reset(); // Reset the touch panel

    esp_lcd_panel_io_handle_t tp_io_handle = NULL; // Declare a handle for touch panel I/O
    esp_lcd_panel_io_i2c_config_t tp_io_config = ESP_LCD_TOUCH_IO_I2C_GT911_CONFIG(); // Configure I2C for GT911 touch controller
    tp_io_config.scl_speed_hz = 0; // Legacy I2C driver does not use this field

    ESP_LOGI(TAG, "Initialize I2C panel IO"); // Log I2C panel I/O initialization
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c((esp_lcd_i2c_bus_handle_t)I2C_MASTER_NUM, &tp_io_config, &tp_io_handle)); // Create new I2C panel I/O

    ESP_LOGI(TAG, "Initialize touch controller GT911"); // Log touch controller initialization
    const esp_lcd_touch_config_t tp_cfg = {
        .x_max = EXAMPLE_LCD_H_RES, // Set maximum X coordinate
        .y_max = EXAMPLE_LCD_V_RES, // Set maximum Y coordinate
        .rst_gpio_num = EXAMPLE_PIN_NUM_TOUCH_RST, // GPIO number for reset
        .int_gpio_num = EXAMPLE_PIN_NUM_TOUCH_INT, // GPIO number for interrupt
        .levels = {
            .reset = 0, // Reset level
            .interrupt = 0, // Interrupt level
        },
        .flags = {
            .swap_xy = 0, // No swap of X and Y
            .mirror_x = 0, // No mirroring of X
            .mirror_y = 0, // No mirroring of Y
        },
    };
    esp_err_t tp_ret = esp_lcd_touch_new_i2c_gt911(tp_io_handle, &tp_cfg, &tp_handle); // Create new I2C GT911 touch controller
    if (tp_ret != ESP_OK) {
        ESP_LOGW(TAG, "GT911 init failed (%s) — continuing without touch", esp_err_to_name(tp_ret));
        tp_handle = NULL;
        s_tp_state = 1;
    } else {
        s_tp_state = 2;
        ESP_LOGI(TAG, "GT911 touch ready");
    }
    } else {
        ESP_LOGW(TAG, "I2C bus dead — continuing without touch");
    }
#endif // CONFIG_EXAMPLE_LCD_TOUCH_CONTROLLER_GT911

    ESP_ERROR_CHECK(lvgl_port_init(panel_handle, tp_handle)); // Initialize LVGL with the panel and touch handles

    // Register callbacks for RGB panel events
    esp_lcd_rgb_panel_event_callbacks_t cbs = {
#if EXAMPLE_RGB_BOUNCE_BUFFER_SIZE > 0
        .on_bounce_frame_finish = rgb_lcd_on_vsync_event, // Callback for bounce frame finish
#else
        .on_vsync = rgb_lcd_on_vsync_event, // Callback for vertical sync
#endif
    };
    ESP_ERROR_CHECK(esp_lcd_rgb_panel_register_event_callbacks(panel_handle, &cbs, NULL)); // Register event callbacks

    return ESP_OK; // Return success 
}

/******************************* Turn on the screen backlight **************************************/
esp_err_t wavesahre_rgb_lcd_bl_on()
{
    if (!s_i2c_bus_ok || !s_tp_cfg_dev_ok) return ESP_ERR_INVALID_STATE;
    //Configure CH422G to output mode 
    i2c_cfg_write(0x24, 0x01);

    //Pull the backlight pin high to light the screen backlight 
    i2c_cfg_write(0x38, 0x1E);
    return ESP_OK;
}

/******************************* Turn off the screen backlight **************************************/
esp_err_t wavesahre_rgb_lcd_bl_off()
{
    if (!s_i2c_bus_ok || !s_tp_cfg_dev_ok) return ESP_ERR_INVALID_STATE;
    //Configure CH422G to output mode 
    i2c_cfg_write(0x24, 0x01);

    //Turn off the screen backlight by pulling the backlight pin low 
    i2c_cfg_write(0x38, 0x1A);
    return ESP_OK;
}


