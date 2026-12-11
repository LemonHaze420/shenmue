#include "s1/task/char_hand_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

HandMotionEntry g_handMotionTable[65] = {{"YKA", nullptr, 0, 0}, {"YKB", nullptr, 0, 0}, {"YKD", nullptr, 0, 0}, {"HGY", nullptr, 0, 0}, {"SYP", nullptr, 0, 0},
    {"SYE", nullptr, 0, 0}, {"REN", nullptr, 0, 0}, {"TOG", nullptr, 0, 0}, {"KW1", nullptr, 0, 0}, {"TOJ", nullptr, 0, 0}, {"SIN", nullptr, 0, 0},
    {"HGR", nullptr, 0, 0}, {"CHA", nullptr, 0, 0}, {"HGC", nullptr, 0, 0}, {"IWA", nullptr, 0, 0}, {"IWO", nullptr, 0, 0}, {"KOK", nullptr, 0, 0},
    {"SYG", nullptr, 0, 0}, {"CHJ", nullptr, 0, 0}, {"WHO", nullptr, 0, 0}, {"FUK", nullptr, 0, 0}, {"FUB", nullptr, 0, 0}, {"FUC", nullptr, 0, 0},
    {"FUD", nullptr, 0, 0}, {"SFF", nullptr, 0, 0}, {"EIN", nullptr, 0, 0}, {"KOT", nullptr, 0, 0}, {"INE", nullptr, 0, 0}, {"JKB", nullptr, 0, 0},
    {"SAN", nullptr, 0, 0}, {"KEK", nullptr, 0, 0}, {"KIS", nullptr, 0, 0}, {"SYU", nullptr, 0, 0}, {"JIM", nullptr, 0, 0}, {"BTN", nullptr, 0, 0},
    {"ASD", nullptr, 0, 0}, {"AMG", nullptr, 0, 0}, {"YMG", nullptr, 0, 0}, {"KAS", nullptr, 0, 0}, {"KHI", nullptr, 0, 0}, {"YWT", nullptr, 0, 0},
    {"ACS", nullptr, 0, 0}, {"KOG", nullptr, 0, 0}, {"JOJ", nullptr, 0, 0}, {"FRO", nullptr, 0, 0}, {"YAA", nullptr, 0, 0}, {"GIC", nullptr, 0, 0},
    {"BIK", nullptr, 0, 0}, {"GIJ", nullptr, 0, 0}, {"GIB", nullptr, 0, 0}, {"KWD", nullptr, 0, 0}, {"X70", nullptr, 0, 0}, {"BIS", nullptr, 0, 0},
    {"NZM", nullptr, 0, 0}, {"KMA", nullptr, 0, 0}, {"RFD", nullptr, 0, 0}, {"TPL", nullptr, 0, 0}, {"KMB", nullptr, 0, 0}, {"YAB", nullptr, 0, 0},
    {"TAT", nullptr, 0, 0}, {"GID", nullptr, 0, 0}, {"MIA", nullptr, 0, 0}, {"MIB", nullptr, 0, 0}, {"GIE", nullptr, 0, 0}, {"", nullptr, 0, 0}};

#endif
