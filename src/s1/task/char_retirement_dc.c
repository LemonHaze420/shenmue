#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"

#if SHENMUE_IS_DEMO
int32_t CHAR_HasMotionFlags(Character *character, int32_t index) {
    if (character && index < 7 && (character->motionFlags & kCharacterMotionMasks[index]) == kCharacterMotionMasks[index])
        return 1;
    return 0;
}

int32_t CHAR_IsActive(Character *character) {
    return character && character->identifier == CHARACTER_ENTITY &&
        ((character->flags.value & 1U) || ((character->flags.value & 2U) && CHAR_HasMotionFlags(character, 1)));
}

int32_t CHAR_IsVisible(Character *character) {
    return character && (character->flags.value & 4U) ? 1 : 0;
}

void CHAR_DestroyAndFreeComponents(Character *character) {
    CharacterComponentNode *component;
    void *block;
    void *next;
    if (!character)
        return;
    for (component = character->componentList; component; component = component->next) {
        if (component->destroyCallback)
            component->destroyCallback(character, component + 1);
    }
    block = character->componentAllocationBlocks;
    while (block) {
        next = *((void **)(block));
        HLib_FreeTaskDataDefault(((TaskData *)(block)));
        block = next;
    }
    block = character->unknownAllocationBlocks;
    while (block) {
        next = *((void **)(block));
        HLib_FreeTaskDataDefault(((TaskData *)(block)));
        block = next;
    }
    character->identifier = 0;
}

int32_t CHAR_GetGroup(Character *character) {
    return character ? ((int32_t)(character->groupId)) : ((int32_t)(SHEN_NAME_VALUE(CHAR_GROUP_ERROR)));
}

#endif

void CHAR_RetireGroup(uint32_t group, int32_t immediate) {
    CharacterIterator iterator;
    CHAR_BeginIterator(&iterator, 0);
    while (iterator.current) {
        if (((uint32_t)(CHAR_GetGroup(iterator.current))) == group)
            CHAR_RequestRetirement(iterator.current, immediate);
        CHAR_NextIterator(&iterator);
    }
}

#endif
