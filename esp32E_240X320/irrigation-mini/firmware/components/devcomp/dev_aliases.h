#ifndef DEV_ALIASES_H
#define DEV_ALIASES_H
typedef struct { const char * alias; const char * kind; } dev_alias_t;
static const dev_alias_t DEV_ALIASES[] = {
    {"wc_336b539db2", "irrigation_valve"},
};
#define DEV_ALIASES_COUNT (sizeof(DEV_ALIASES) / sizeof(DEV_ALIASES[0]))
#endif
