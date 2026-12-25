#ifndef DEV_ALIASES_H
#define DEV_ALIASES_H
typedef struct { const char * alias; const char * kind; } dev_alias_t;
static const dev_alias_t DEV_ALIASES[] = {
    {"wc_283377f6da", "air_purifier"},
    {"wc_bc8553df69", "coffee_maker"},
    {"wc_752a11335d", "washing_machine"},
};
#define DEV_ALIASES_COUNT (sizeof(DEV_ALIASES) / sizeof(DEV_ALIASES[0]))
#endif
