#include "s1/task/warn_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

int32_t g_warningMessageIndex = 0;
int32_t g_warningChoiceOrDisc = 0;
uint32_t g_warningShowColour = 0;

uint32_t WARN_SetShowColour(uint32_t colour) {
    const uint32_t previous = g_warningShowColour;
    g_warningShowColour = colour;
    return previous;
}

#endif
