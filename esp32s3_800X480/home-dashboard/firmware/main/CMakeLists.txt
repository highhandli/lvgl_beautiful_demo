file(GLOB UI_SOURCES
    "ui/*.c"
    "custom/*.c"
    "fonts/*.c"
    "images/*.c"
    "devcomp/*.c"
    "devcomp/images/*.c"
)

idf_component_register(
    SRCS app_main.c lvgl_port.c waveshare_rgb_lcd_port.c ${UI_SOURCES}
    INCLUDE_DIRS . ui custom fonts images devcomp
    REQUIRES lvgl__lvgl espressif__esp_lcd_touch espressif__esp_lcd_touch_gt911
             espressif__esp_lv_fs espressif__esp_mmap_assets
             esp_wifi esp_event esp_netif nvs_flash esp_driver_gpio esp_driver_i2c esp_lcd)

idf_component_get_property(LVGL_LIB lvgl__lvgl COMPONENT_LIB)
target_compile_options(
    ${LVGL_LIB}
    PRIVATE
        -DLV_LVGL_H_INCLUDE_SIMPLE
)

target_compile_options(
    ${COMPONENT_LIB}
    PRIVATE
        -DLV_LVGL_H_INCLUDE_SIMPLE
        -Wno-error=unused-value
)
