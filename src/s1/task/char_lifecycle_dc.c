#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/debug_print_dc.h"
#include "s1/initialization_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/mbst_dc.h"
#include "s1/task/scen/scen_dc.h"

#include <string.h>

extern void *g_shadowMeshData;

void SetHeapMemoryFreeCallback(Character *character, uint32_t componentId, CharacterComponentCallback destroyCallback) {
    if (character) {
        CharacterComponentNode *const component =
            ((CharacterComponentNode *)(HLib_FindTreeNode(((HLibBinaryTreeNode *)(character->componentTree)), componentId)));
        component->destroyCallback = destroyCallback;
    }
}

void SetHeapMemoryDrawCallback(Character *character, uint32_t componentId, CharacterComponentCallback drawCallback) {
    if (character) {
        CharacterComponentNode *const component =
            ((CharacterComponentNode *)(HLib_FindTreeNode(((HLibBinaryTreeNode *)(character->componentTree)), componentId)));
        component->drawCallback = drawCallback;
    }
}

void CHAR_SetShadowEnabled(Character *character, int32_t enabled) {
    if (character) {
        if (enabled)
            character->flags.value |= 8U;
        else
            character->flags.value &= ~8U;
    }
}

void CHAR_SetGroup(Character *character, uint32_t group) {
    if (character)
        character->groupId = group;
}

void CHAR_SetClipAngle(Character *character, float angle) {
    if (character)
        character->clipAngle = angle;
}

float CHAR_GetClipAngle(Character *character) {
    return character ? character->clipAngle : 0.0f;
}

int32_t CHAR_IsAlternateDebugLayout() {
    return 0;
}

void CHAR_ApplyAccumulatedDisplacement(Character *character) {
    if (!character->displacementHandled &&
        (character->accumulatedDisplacement.x != 0.0f || character->accumulatedDisplacement.y != 0.0f || character->accumulatedDisplacement.z != 0.0f)) {
        character->localPosition.x += character->accumulatedDisplacement.x;
        character->localPosition.y += character->accumulatedDisplacement.y;
        character->localPosition.z += character->accumulatedDisplacement.z;
    }
    {
    character->accumulatedDisplacement.x = 0.0f;
    character->accumulatedDisplacement.y = 0.0f;
    character->accumulatedDisplacement.z = 0.0f;
}
    character->displacementHandled = 0;
}

void CHAR_TaskCallback(TaskData *data) {
    Character *const character = ((Character *)(data));
    if (character->flags.value & kCharacterComponentTiming) {
        set_debug_text_position(2, CHAR_IsAlternateDebugLayout() ? 18 : 3);
        DrawText_Debug("CharaWork %08x", character);
    }
    if ((character->flags.value & 0x24U) == 4) {
        CharacterComponentNode *component;
        int32_t debugLine = CHAR_IsAlternateDebugLayout() ? 20 : 5;
        for (component = character->componentList; component; component = component->next) {
            if ((component->flags & 1U) && component->updateCallback) {
                if (character->flags.value & kCharacterComponentTiming) {
                    uint32_t before;
                    uint32_t elapsed;
                    shen_name name;
                    const volatile uint32_t *const timer = ((volatile uint32_t *)(kTimerCounterRegister));
                    before = *timer;
                    component->updateCallback(character, component + 1);
                    elapsed = before - *timer;
                    name = component->componentId;
                    set_debug_text_position(2, debugLine);
                    DrawText_Debug(
                        "%c%c%c%c %9.2f", ((const char *)&name)[0], ((const char *)&name)[1], ((const char *)&name)[2], ((const char *)&name)[3], ((float)(elapsed)) / 12.5f);
                    ++debugLine;
                } else {
                    component->updateCallback(character, component + 1);
                }
            }
        }
    }
    CHAR_ApplyAccumulatedDisplacement(character);
}

Character *CHAR_EnqueueCharacterTask(int16_t queue, Task **task) {
    Task *const owner = HLib_EnqueueTaskWithParameter(CHAR_TaskCallback, queue, 4, sizeof(Character));
    Character * character;

    if (task)
        *task = owner;
    character = ((Character *)(HLib_GetTaskDataForTask(owner)));
    character->identifier = CHARACTER_ENTITY;
    character->transformLink = nullptr;
    {
    character->localPosition.x = 0.0f;
    character->localPosition.y = 0.0f;
    character->localPosition.z = 0.0f;
}
    {
    character->localRotation.x = 0;
    character->localRotation.y = 0;
    character->localRotation.z = 0;
}
    character->layer = 0;
    character->mapQuery = nullptr;
    {
    character->accumulatedDisplacement.x = 0.0f;
    character->accumulatedDisplacement.y = 0.0f;
    character->accumulatedDisplacement.z = 0.0f;
}
    {
    character->scale.x = 1.0f;
    character->scale.y = 1.0f;
    character->scale.z = 1.0f;
}
    {
    character->shadowPosition.x = 0.0f;
    character->shadowPosition.y = 0.0f;
    character->shadowPosition.z = 0.0f;
}
    {
    character->shadowScale.x = 1.0f;
    character->shadowScale.y = 1.0f;
    character->shadowScale.z = 1.0f;
}
    character->shadowParameter = 0;
    character->shadowMode = 0;
    character->shadowHeight = 0.0f;
    character->displacementHandled = 0;
    character->attachmentControl = nullptr;
    character->shadowObject = nullptr;
    character->flags.value = 0x85;
    character->componentAllocationBlocks = nullptr;
    character->componentList = nullptr;
    character->componentTree = nullptr;
    character->figurePoseCallback = CHAR_DrawDefaultFigure;
    character->processShadowCallback = CHAR_DrawDefaultShadow;
    character->drawCallback = MT5_DrawOpaque;
    character->alphaDrawCallback = MT5_DrawTransparent;
    character->unknownAllocationBlocks = nullptr;
    character->propertyRoot = -1;
    character->firstFreeProperty = -1;
    character->clipAngle = 1.8f;
    character->allocatedSize = sizeof(Character);
    character->groupId = 0;
    character->renderOpacity = 1.0f;
    character->lightMask = 15;
    character->lightRadius = 10.0f;
    CHAR_SetMotionFlags(character, 0, 1);
    CHAR_SetMotionFlags(character, 3, 0);
    return character;
}

#endif
