#include "s1/character_control_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

uint8_t g_characterControlState = 0;
uint32_t g_characterControlFlags = 0;

void ResetCharacterInitializationState() {
    g_characterControlState = 0;
    g_characterControlFlags = 0;
}

#endif
