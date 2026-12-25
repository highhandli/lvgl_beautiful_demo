file(GLOB UI_SOURCES
    "ui/*.c"
    "custom/*.c"
    "fonts/*.c"
    "images/*.c"
)

idf_component_register(SRCS "main.c" ${UI_SOURCES}
                    INCLUDE_DIRS "." ui custom fonts images)
