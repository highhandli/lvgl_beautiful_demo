/* ui_ai.c - generated UI runtime file. Loads the home page on init. */
#include "ui_ai.h"

// entry point: load the home page as the active screen
void ui_init(void)
{
    ui_page_4_screen_init();
    custom_init();   // user hook in custom/custom.c
}

void ui_deinit(void)
{
    custom_deinit();
}
