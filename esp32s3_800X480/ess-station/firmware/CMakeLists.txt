cmake_minimum_required(VERSION 3.16)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(lvgl_ui_s3_test)

# Runtime text table: pack spiffs_assets/ into the 'storage' partition as an
# esp_mmap_assets blob. ui_texts_loader.c resolves P:ui_texts.txt through
# esp_lv_fs -> mmap_assets at boot.
spiffs_create_partition_assets(
    storage
    ${PROJECT_DIR}/spiffs_assets
    FLASH_IN_PROJECT
    MMAP_FILE_SUPPORT_FORMAT ".txt,.json,.png,.jpg,.bin"
)
