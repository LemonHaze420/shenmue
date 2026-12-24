#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

const char kmiBuildDate[] = "Feb  1 2000 13:36:14";

extern int strcmp(const char *left, const char *right);

// @verified - d
KMINT32 kmiGetProfileInt(const char *section, const char *key, KMINT32 defaultValue) {
    KMINT32 value;
    if (strcmp(section, "HARDWARE") == 0) {
        if (strcmp(key, "EnableTexture16MB") == 0) value = 0;
    } else {
        value = defaultValue;
    }
    return value;
}

#endif
