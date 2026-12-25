file(GLOB UI_SOURCES
    "ui/*.c"
    "custom/*.c"
    "fonts/*.c"
    "images/*.c"
)

idf_component_register(
    SRCS main.c ${UI_SOURCES}
    INCLUDE_DIRS . ui custom fonts images
    REQUIRES esp32_p4_wifi6_touch_lcd_7b lvgl__lvgl devcomp esp_driver_gpio nvs_flash espressif__esp_mmap_assets espressif__esp_lv_fs)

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
