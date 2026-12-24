#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#include <stdbool.h>
#include <stdint.h>

uint8_t g_characterControlState = 0;
uint8_t g_characterControlFlags = 0;

void RestoreCharacterInitializationState() {
    g_characterControlState = 1;
    g_characterControlFlags = 1;
}

void ResetCharacterInitializationState() {
    g_characterControlState = 0;
    g_characterControlFlags = 0;
}

int32_t GetCharacterInitializationFlags() {
    if (g_characterControlFlags)
        return -1;
    return 0;
}

#endif
