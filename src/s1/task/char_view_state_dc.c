#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

float CHAR_GetCachedCullDistance(Character *character) {
    return character ? character->cachedCullDistance : 0.0f;
}

void CHAR_SetCachedCullDistance(Character *character, float distance) {
    if (character)
        character->cachedCullDistance = distance;
}

void CHAR_GetCachedViewPosition(Character *character, Vector3 *position) {
    if (character) {
        position->x = character->cachedViewPosition.x;
        position->y = character->cachedViewPosition.y;
        position->z = character->cachedViewPosition.z;
    } else {
        position->x = 0.0f;
        position->y = 0.0f;
        position->z = 0.0f;
    }
}

void CHAR_SetCachedViewPosition(Character *character, const Vector3 *position) {
    if (character) {
        character->cachedViewPosition.x = position->x;
        character->cachedViewPosition.y = position->y;
        character->cachedViewPosition.z = position->z;
    }
}

int32_t CHAR_IsMapOcclusionBypassed(Character *character) {
    return character && (character->flags.value & 0x40U) ? 1 : 0;
}

int32_t CHAR_IsForcedVisibilityCheck(Character *character) {
    return character && (character->flags.value & 0x200U) ? 1 : 0;
}

int32_t CHAR_IsShadowVisible(Character *character) {
    return character && (character->flags.value & 0x10U) ? 1 : 0;
}

int32_t CHAR_IsShadowEnabled(Character *character) {
    return character && (character->flags.value & 8U) ? 1 : 0;
}

#endif
