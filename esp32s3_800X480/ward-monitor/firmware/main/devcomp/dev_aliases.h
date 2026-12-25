#ifndef DEV_ALIASES_H
#define DEV_ALIASES_H
typedef struct { const char * alias; const char * kind; } dev_alias_t;
static const dev_alias_t DEV_ALIASES[] = {
    {"wc_e2af94b9c3", "infusion_pump"},
    {"wc_cf14436f2a", "monitor"},
    {"wc_7cd71a03ac", "oxygen"},
};
#define DEV_ALIASES_COUNT (sizeof(DEV_ALIASES) / sizeof(DEV_ALIASES[0]))
#endif
