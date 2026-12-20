# The following lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.5)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

add_compile_options(-Wno-format)
add_compile_options(-Wno-ignored-qualifiers)
add_compile_options(-Wno-attributes)
add_compile_options(-Wno-unused-function)
project(esp32p4_energy_demo)

# Runtime text/image table: pack spiffs_assets/ into the 'storage' partition
# as an esp_mmap_assets blob. ui_texts_loader.c resolves P:ui_texts.txt
# through esp_lv_fs -> mmap_assets at boot.
spiffs_create_partition_assets(
    storage
    ${PROJECT_DIR}/spiffs_assets
    FLASH_IN_PROJECT
    MMAP_FILE_SUPPORT_FORMAT ".txt,.json,.png,.jpg,.bin"
)
