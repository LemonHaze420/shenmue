#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#include <string.h>

CharacterPoseCallback CHAR_SetFigurePoseCallback(Character *character, CharacterPoseCallback callback) {
    if (character) {
        const CharacterPoseCallback previous = character->figurePoseCallback;
        character->figurePoseCallback = callback;
        return previous;
    }
    return nullptr;
}

CharacterPoseCallback CHAR_SetShadowCallback(Character *character, CharacterPoseCallback callback) {
    CharacterPoseCallback previous;
    if (character) {
        previous = character->processShadowCallback;
        character->processShadowCallback = callback;
        return previous;
    }
    return nullptr;
}

void *AllocateHeapMemoryMODL(Character *character, uint32_t componentId, int32_t payloadSize, CharacterComponentCallback updateCallback) {
    CharacterComponentNode *component;
    uint32_t allocationSize;
    CharacterComponentHeapBlock *block;
    uint32_t capacity;
    uint32_t usedSize;
    CharacterComponentNode **tail;
    if (!character)
        return nullptr;
    allocationSize = (((uint32_t)(payloadSize)) + sizeof(CharacterComponentNode) + 3U) & ~3U;
    block = nullptr;
    capacity = allocationSize;
    if (allocationSize < 512U) {
        capacity = 512;
        for (block = character->componentAllocationBlocks; block && block->usedSize + allocationSize > capacity; block = block->next) {
        }
    }
    if (!block) {
        block = ((CharacterComponentHeapBlock *)(HLib_AllocHeapMemBlock(capacity + sizeof(CharacterComponentHeapBlock), SHEN_NAME_VALUE(COMPONENT_MODL))));
        block->usedSize = 0;
        block->next = character->componentAllocationBlocks;
        character->componentAllocationBlocks = block;
        character->allocatedSize = ((uint16_t)(character->allocatedSize + capacity + sizeof(CharacterComponentHeapBlock)));
    }
    usedSize = block->usedSize;
    block->usedSize += allocationSize;
    component = ((CharacterComponentNode *)(((SHEN_BYTE *)(block + 1)) + usedSize));
    memset(component, 0, allocationSize);
    component->flags = 1;
    component->updateCallback = updateCallback;
    component->destroyCallback = nullptr;
    component->drawCallback = nullptr;
    component->componentId = componentId;
    HLib_InsertTreeNode(((HLibBinaryTreeNode **)(&character->componentTree)), ((HLibBinaryTreeNode *)(component)));
    component->next = nullptr;
    tail = &character->componentList;
    while (*tail)
        tail = &(*tail)->next;
    *tail = component;
    return component + 1;
}

CharacterDrawCallback CHAR_SetDrawCallback(Character *character, CharacterDrawCallback callback) {
    CharacterDrawCallback previous;
    if (character) {
        previous = character->drawCallback;
        character->drawCallback = callback;
        return previous;
    }
    return nullptr;
}

CharacterDrawCallback CHAR_SetAlphaDrawCallback(Character *character, CharacterDrawCallback callback) {
    CharacterDrawCallback previous;
    if (character) {
        previous = character->alphaDrawCallback;
        character->alphaDrawCallback = callback;
        return previous;
    }
    return nullptr;
}

void *GetHeapMemoryForMODL(Character *character, uint32_t componentId) {
    HLibBinaryTreeNode *node;
    if (!character)
        return nullptr;
    node = HLib_FindTreeNode(((HLibBinaryTreeNode *)(character->componentTree)), componentId);
    if (!node)
        return nullptr;
    return ((CharacterComponentNode *)(node)) + 1;
}

int32_t CHAR_IsComponentActive(Character *character, uint32_t componentId) {
    HLibBinaryTreeNode *node;
    if (!character)
        return 0;
    node = HLib_FindTreeNode(((HLibBinaryTreeNode *)(character->componentTree)), componentId);
    if (!node || !(((const CharacterComponentNode *)(node))->flags & 1U))
        return 0;
    return 1;
}

int32_t CHAR_SetComponentActive(Character *character, shen_name component, int32_t active) {
    if (character) {
        HLibBinaryTreeNode *const node = HLib_FindTreeNode(((HLibBinaryTreeNode *)(character->componentTree)), component);
        if (node) {
            CharacterComponentNode *const record = ((CharacterComponentNode *)(node));
            if (active)
                record->flags |= 1U;
            else
                record->flags &= ~1U;
            return 1;
        }
    }
    return 0;
}

#endif
