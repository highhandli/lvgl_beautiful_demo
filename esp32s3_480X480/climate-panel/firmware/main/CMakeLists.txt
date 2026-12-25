set(EXTRA_REQUIRES)
list(APPEND EXTRA_REQUIRES nvs_flash devcomp)

file(GLOB UI_SOURCES
    "ui/*.c"
    "custom/*.c"
    "fonts/*.c"
    "images/*.c"
)

idf_component_register(
    SRCS main.c ${UI_SOURCES}
    INCLUDE_DIRS . ui custom fonts images
    REQUIRES ${EXTRA_REQUIRES})

idf_component_get_property(LVGL_LIB lvgl__lvgl COMPONENT_LIB)
target_compile_options(
    ${LVGL_LIB}
    PRIVATE
        -Wno-error=attributes
        -DLV_LVGL_H_INCLUDE_SIMPLE
)

target_compile_options(
    ${COMPONENT_LIB}
    PRIVATE
        -DLV_LVGL_H_INCLUDE_SIMPLE
        -Wno-error=unused-value
)
