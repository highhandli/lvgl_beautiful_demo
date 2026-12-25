#ifndef DEV_ALIASES_H
#define DEV_ALIASES_H
typedef struct { const char * alias; const char * kind; } dev_alias_t;
static const dev_alias_t DEV_ALIASES[] = {
    {"wc_7f35b88022", "fan"},
    {"wc_7fe03ccc84", "greenhouse_winch"},
    {"wc_336b539db2", "irrigation_valve"},
    {"wc_c933d5da63", "light_dimmer"},
};
#define DEV_ALIASES_COUNT (sizeof(DEV_ALIASES) / sizeof(DEV_ALIASES[0]))
#endif
