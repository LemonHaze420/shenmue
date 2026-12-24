#include "s1/lighting_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"

void lightSetRadius(Character *character, float radius) {
    if (character)
        CHAR_SetLightRadius(character, radius);
    else
        g_defaultLightRadius = radius;
}

void lightSetMaskCount(Character *character, int32_t count) {
    uint32_t mask;
    if (((uint32_t)(count)) <= 32U)
        mask = count == 32 ? ~0U : (1U << count) - 1U;
    if (character)
        CHAR_SetLightMask(character, mask);
    else
        g_defaultLightMask = mask;
}

#if SHENMUE_IS_DEMO

void lightEnableMaskBit(Character *character, uint32_t bit) {
#else

int32_t lightEnableMaskBit(Character *character, uint32_t bit) {
#endif
#if SHENMUE_IS_S1
    int32_t previous = 0;
    uint32_t mask = CHAR_GetLightMask(character);
    if ((int32_t)bit >= 0 && (int32_t)bit <= 32) {
        if (mask & (1 << (int32_t)bit))
            previous = 1;
        mask |= 1 << (int32_t)bit;
    }
#else
    uint32_t mask = CHAR_GetLightMask(character);
    if (bit <= 32)
        mask |= ((uint32_t)(1)) << (bit & 31U);
#endif
    if (character)
        CHAR_SetLightMask(character, mask);
    else
        g_defaultLightMask = mask;
#if SHENMUE_IS_S1
    return previous;
#endif
}

#if SHENMUE_IS_DEMO

void lightDisableMaskBit(Character *character, uint32_t bit) {
#else

int32_t lightDisableMaskBit(Character *character, uint32_t bit) {
#endif
#if SHENMUE_IS_S1
    int32_t previous = 0;
    uint32_t mask = CHAR_GetLightMask(character);
    if ((int32_t)bit >= 0 && (int32_t)bit <= 32) {
        const uint32_t selected = 1 << (int32_t)bit;
        if (mask & selected)
            previous = 1;
        mask &= ~selected;
    }
#else
    uint32_t mask = CHAR_GetLightMask(character);
    if (bit <= 32)
        mask &= ~(((uint32_t)(1)) << (bit & 31U));
#endif
    if (character)
        CHAR_SetLightMask(character, mask);
    else
        g_defaultLightMask = mask;
#if SHENMUE_IS_S1
    return previous;
#endif
}

void lightSetShadowMode(int32_t mode) {
    if (mode <= 2)
        g_shadowFlag = mode;
}

#endif
