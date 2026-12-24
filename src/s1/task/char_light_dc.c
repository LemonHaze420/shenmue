#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"

uint32_t CHAR_GetLightMask(Character *character) {
    return character ? character->lightMask : 0;
}

void CHAR_SetLightMask(Character *character, uint32_t mask) {
    if (character)
        character->lightMask = mask;
}

float CHAR_GetLightRadius(Character *character) {
    return character ? character->lightRadius : 0.0f;
}

void CHAR_SetLightRadius(Character *character, float radius) {
    if (character)
        character->lightRadius = radius;
}

uint32_t CHAR_GetFlags(Character *character) {
    return character->flags.value;
}

CharacterShadowState *GetCharacterShadowState(Character *character) {
    return character ? &character->shadowState : nullptr;
}

#endif
