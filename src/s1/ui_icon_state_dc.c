#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <stdbool.h>
#include <stdint.h>

int32_t g_commonIconTextures[15] = SHEN_ZERO;
int32_t g_commonIconSpriteCount = 0;
uint32_t g_iconModalFlags = 0;

void UI_ICONSetModalFlag(uint8_t index, uint8_t enabled) {
    if (index == 15) {
        if (enabled)
            g_iconModalFlags = 0xffffffffU;
        else
            g_iconModalFlags = 0;
    } else {
        if (enabled)
            g_iconModalFlags |= 1 << index;
        else
            g_iconModalFlags &= ~(1 << index);
    }
}

uint32_t UI_ICONGetModalFlag(uint8_t index) {
    return g_iconModalFlags & (1 << index);
}

#endif
