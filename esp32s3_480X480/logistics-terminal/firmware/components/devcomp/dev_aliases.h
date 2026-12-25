#ifndef DEV_ALIASES_H
#define DEV_ALIASES_H
typedef struct { const char * alias; const char * kind; } dev_alias_t;
static const dev_alias_t DEV_ALIASES[] = {
    {"wc_b885010937", "agv_cart"},
    {"wc_19b357542e", "conveyor"},
    {"wc_8974db36ae", "jam_detect"},
    {"wc_0477011d44", "robot_arm"},
};
#define DEV_ALIASES_COUNT (sizeof(DEV_ALIASES) / sizeof(DEV_ALIASES[0]))
#endif
