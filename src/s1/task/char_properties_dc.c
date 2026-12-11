#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/collision_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/osage_dc.h"
#include "s1/motion_dc.h"
#include "s1/date_time_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/came_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/debug_print_dc.h"
#include "s1/shadow_volume_dc.h"
#endif

#if SHENMUE_IS_DEMO
int32_t CHAR_IsInvalid(Character *character) {
    return character && character->identifier == CHARACTER_ENTITY && (character->flags.value & 1U) ? 0 : 1;
}

Character *CHAR_FromTransformNode(CharacterNodePrefix *node) {
    Character *const character = ((Character *)(((uintptr_t)(node)) - offsetof(Character, transformLink)));
    return CHAR_IsInvalid(character) ? nullptr : character;
}

void CHAR_SetShadowVisible(Character *character, int32_t visible) {
    if (character) {
        if (visible)
            character->flags.value |= 0x10U;
        else
            character->flags.value &= ~0x10U;
    }
}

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

void CHAR_SetLocalHeight(Character *character, float height) {
    if (character)
        character->localPosition.y = height;
}

void ApplyEulerAnglesToNode(CharacterNodePrefix *node, const Vector3i *rotation) {
    Vector3 position;
    Matrix4x4 matrix;
    if (!node->transformLink) {
        node->localRotation = *rotation;
        return;
    }
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    TransformCharacterHierarchyZYX(node->transformLink);
    Matrix4x4_preTranslate(node->localPosition.x, node->localPosition.y, node->localPosition.z);
    GetTranslation(&position);
    njInvertMatrix(nullptr);
    Matrix4x4_preTranslate(position.x, position.y, position.z);
    CHAR_RotateHierarchyXYZ(rotation->x, rotation->y, rotation->z);
    GetMatrix(&matrix);
    Matrix4x4_Pop(1);
    Matrix4x4_ExtractEulerAngles(&matrix, &node->localRotation);
}

void CHAR_SetWorldRotation(Character *character, const Vector3i *rotation) {
    if (character)
        ApplyEulerAnglesToNode(&(*CHAR_GetTransformNode(character)), rotation);
}

void CHAR_SetLocalPosition(Character *character, const Vector3 *position) {
    if (character)
        character->localPosition = *position;
}

int32_t CHAR_GetLocalYaw(Character *character) {
    return character ? character->localRotation.y : 0;
}

void CHAR_SetLocalYaw(Character *character, int32_t yaw) {
    if (character)
        character->localRotation.y = yaw;
}

void CHAR_SetMotionFlags(Character *character, int32_t index, int32_t enabled) {
    if (character && index < 7) {
        if (enabled)
            character->motionFlags |= kCharacterMotionMasks[index];
        else
            character->motionFlags &= ((uint8_t)(~kCharacterMotionMasks[index]));
    }
}

void CHAR_SetWithinVisibleDistance(Character *character, int32_t enabled) {
    if (character) {
        if (enabled)
            character->flags.value |= 0x40U;
        else
            character->flags.value &= ~0x40U;
    }
}

void CHAR_SetWorldDisplacement(Character *character, const Vector3 *displacement) {
    Vector3 local;
    if (!character)
        return;
    local = *displacement;
    if (character->transformLink)
        WorldToEntityLocalPoint(character->transformLink, &local);
    character->accumulatedDisplacement = local;
}

int32_t SetCharacterVisibility(Character *character, int32_t visible) {
    if (character) {
        if (visible)
            character->flags.value |= 4U;
        else
            character->flags.value &= ~4U;
    }
}

void CHAR_SetForcedVisibilityCheck(Character *character, int32_t enabled) {
    if (character) {
        if (enabled)
            character->flags.value |= 0x200U;
        else
            character->flags.value &= ~0x200U;
    }
}

void CHAR_RequestRetirement(Character *character, int32_t immediate) {
    if (character) {
        if (!immediate)
            character->flags.value |= 2U;
        character->flags.value &= ~1U;
        MAPCTRL_RequestCharacterRetirement();
    }
}

int32_t CHAR_GetLayer(Character *character) {
    return character ? character->layer : 0;
}

void CHAR_SetScale(Character *character, const Vector3 *scale) {
    if (character)
        character->scale = *scale;
}

void CHAR_SetDisplacementHandled(Character *character, int32_t handled) {
    if (character)
        character->displacementHandled = handled;
}

void CHAR_SetShadowPosition(Character *character, const Vector3 *position) {
    if (character)
        character->shadowPosition = *position;
}

void CHAR_SetShadowScale(Character *character, const Vector3 *scale) {
    if (character)
        character->shadowScale = *scale;
}

void CHAR_SetShadowYaw(Character *character, int32_t yaw) {
    if (character)
        character->shadowParameter = yaw;
}

void CHAR_SetShadowMode(Character *character, int32_t mode) {
    if (character)
        character->shadowMode = mode;
}

void CHAR_SetShadowHeight(Character *character, float height) {
    if (character)
        character->shadowHeight = height;
}

void CHAR_SetStoredShadowHeightEnabled(Character *character, int32_t enabled) {
    if (character) {
        if (enabled)
            character->flags.value |= 0x100U;
        else
            character->flags.value &= ~0x100U;
    }
}

bool ccowHasAnyCharaFlags(Character *character, uint32_t flags) {
    return CCOW_CheckStateFlags(character, flags) != 0;
}

void CHAR_SetAttachedControlFlags(Character *character, uint8_t flags, int32_t enable) {
    if (character->attachmentControl && character->attachmentControl->flags) {
        uint8_t *const state = character->attachmentControl->flags;
        *state = enable ? ((uint8_t)(*state | flags)) : ((uint8_t)(*state & ~flags));
    }
}

#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/collision_dc.h"
#include "s1/initialization_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/shadow_volume_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/obje_dc.h"

#include <string.h>

typedef struct CharacterPropertyEntry {
    int16_t greater;
    int16_t less;
    uint32_t key;
    uint32_t value;
} CharacterPropertyEntry;

typedef struct CharacterPropertyBlock CharacterPropertyBlock;
struct CharacterPropertyBlock {
    CharacterPropertyBlock *next;
    CharacterPropertyEntry entries[32];
};

void DrawProjectedCharacterShadow(CharacterDrawCallback draw, const Vector3 *position, const Vector3i *rotation, const Vector3 *scale, void *posedModel,
    void *shadowModel, Character *character, float groundHeight, float direction);

Character *CHAR_FromTransformNode(CharacterNode *node) {
    Character *const character = ((Character *)(((uintptr_t)(node)) - offsetof(Character, entity.node)));
    return CHAR_IsInvalid(character) ? nullptr : character;
}

void HLTaskFunc_CharacterHandler_Callback(TaskData *taskData) {
    Character *const character = ((Character *)(taskData));
    if (character->entity.name != SHEN_NAME_VALUE(CHARACTER_ENTITY))
        return;
    if ((character->flags.value & 0x24u) == CharacterFlagVisible) {
        CharacterComponentNode *component;
        for (component = character->componentList; component; component = component->next) {
            if ((component->flags & 1u) && component->updateCallback) {
                component->updateCallback(character, component + 1);
            }
        }
    }
    CHAR_ApplyAccumulatedDisplacement(character);
}

void CHAR_ApplyAccumulatedDisplacement(Character *character) {
    if (character->skipRootMotionDelta == 0 &&
        (character->rootMotionDelta.x != 0.0f || character->rootMotionDelta.y != 0.0f || character->rootMotionDelta.z != 0.0f)) {
        character->entity.node.position.x += character->rootMotionDelta.x;
        character->entity.node.position.y += character->rootMotionDelta.y;
        character->entity.node.position.z += character->rootMotionDelta.z;
    }
    character->rootMotionDelta.x = 0.0f;
    character->rootMotionDelta.y = 0.0f;
    character->rootMotionDelta.z = 0.0f;
    character->skipRootMotionDelta = 0;
}

Character *HLTaskFunc_CharacterHandler_Enqueue(uint16_t taskIndex, Task **taskOut) {
    Character *character;
    Vector3i *rotation;
    Task *const task = HLib_EnqueueTaskWithParameter(HLTaskFunc_CharacterHandler_Callback, ((int16_t)(taskIndex)), 4, sizeof(Character));
    if (taskOut)
        *taskOut = task;
    character = ((Character *)(HLib_GetTaskDataForTask(task)));
    character->entity.name = SHEN_NAME_VALUE(CHARACTER_ENTITY);
    character->entity.node.child = nullptr;
    character->entity.node.position.x = character->entity.node.position.y = character->entity.node.position.z = 0;
    rotation = &character->entity.node.rotation;
    rotation->x = rotation->y = rotation->z = 0;
    character->eventGroup = 0;
    character->collisionQuery = nullptr;
    character->rootMotionDelta.x = character->rootMotionDelta.y = character->rootMotionDelta.z = 0;
    character->scale.x = character->scale.y = character->scale.z = 1.0f;
    character->shadowPosition.x = character->shadowPosition.y = character->shadowPosition.z = 0;
    character->shadowScale.x = character->shadowScale.y = character->shadowScale.z = 1.0f;
    character->shadowYaw = 0;
    character->shadowMode = 0;
    character->shadowHeight = 0.0f;
    character->skipRootMotionDelta = 0;
    character->model = nullptr;
    character->shadowModel = nullptr;
    character->flags.value = 0x85;
    character->componentAllocationBlocks = nullptr;
    character->componentList = nullptr;
    character->componentTree = nullptr;
    character->figurePoseCallback = CharacterHandler_FigurePose;
    character->processShadowCallback = CharacterHandler_ProcessShadow;
    character->drawCallback = CharacterHandler_DrawSubmitAndScale;
    character->alphaDrawCallback = CharacterHandler_AlphaDraw;
    character->unknownAllocationBlocks = nullptr;
    character->unknown_C4 = -1;
    character->unknown_C6 = -1;
    character->clipAngle = 1.8f;
    character->allocatedSize = sizeof(Character);
    character->groupId = 0;
    character->renderOpacity = 1.0f;
    character->lightMask = 7;
    character->lightRadius = 10.0f;
    character->shadowState.lightIndex[0] = -1;
    character->shadowState.lightIndex[1] = -1;
    character->shadowState.fade[0] = 0.0f;
    character->shadowState.fade[1] = 0.0f;
    character->shadowState.flag[0] = 1;
    character->shadowState.flag[1] = 1;
    character->viewDistance = 0.0f;
    character->viewPosition.x = 0;
    character->viewPosition.y = 0;
    character->viewPosition.z = 0;
    CHAR_SetMotionFlags(character, 0, 1);
    CHAR_SetMotionFlags(character, 3, 0);
    return character;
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
    character->entity.name = 0;
}

void CHAR_RequestRetirement(Character *character, int32_t immediate) {
    if (character) {
        if (!immediate)
            character->flags.value |= 2U;
        character->flags.value &= ~1U;
        MAPCTRL_RequestCharacterRetirement();
    }
}

int32_t CHAR_IsActive(Character *character) {
    return character && character->entity.name == SHEN_NAME_VALUE(CHARACTER_ENTITY) &&
        ((character->flags.value & 1U) || ((character->flags.value & 2U) && CHAR_HasMotionFlags(character, 1)));
}

int32_t CHAR_IsInvalid(Character *character) {
    return character && character->entity.name == SHEN_NAME_VALUE(CHARACTER_ENTITY) && (character->flags.value & 1U) ? 0 : 1;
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

void *GetHeapMemoryForMODL(Character *character, uint32_t componentId) {
    HLibBinaryTreeNode *node;
    if (!character)
        return nullptr;
    node = HLib_FindTreeNode(((HLibBinaryTreeNode *)(character->componentTree)), componentId);
    if (!node)
        return nullptr;
    return ((CharacterComponentNode *)(node)) + 1;
}

int32_t CHAR_SetComponentActive(Character *character, uint32_t component, int32_t active) {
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

int32_t CHAR_IsComponentActive(Character *character, uint32_t componentId) {
    HLibBinaryTreeNode *node;
    if (!character)
        return 0;
    node = HLib_FindTreeNode(((HLibBinaryTreeNode *)(character->componentTree)), componentId);
    if (!node || !(((const CharacterComponentNode *)(node))->flags & 1U))
        return 0;
    return 1;
}

int32_t CHAR_SetVisibilityEnabled(Character *character, int32_t visible) {
    if (character) {
        if (visible)
            character->flags.value |= 4U;
        else
            character->flags.value &= ~4U;
    }
}

int32_t CHAR_IsVisible(Character *character) {
    return character && (character->flags.value & 4U) ? 1 : 0;
}

void CHAR_SetUpdateSuspended(Character *character, int32_t suspended) {
    if (character) {
        if (suspended)
            character->flags.value |= 0x20U;
        else
            character->flags.value &= ~0x20U;
    }
}

void SetHeapMemoryFreeCallback(Character *character, uint32_t componentId, void (*destroyCallback)(Character *, void *)) {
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

void CHAR_DrawComponentCallbacks(Character *character) {
    if (character) {
        CharacterComponentNode *component;
        for (component = character->componentList; component; component = component->next) {
            if (component->drawCallback)
                component->drawCallback(character, component + 1);
        }
    }
}

void CHAR_GetLocalPosition(Character *character, Vector3 *position) {
    if (character) {
        *position = character->entity.node.position;
    } else {
        position->x = 0.0f;
        position->y = 0.0f;
        position->z = 0.0f;
    }
}

void CHAR_SetLocalPosition(Character *character, const Vector3 *position) {
    if (character)
        character->entity.node.position = *position;
}

float CHAR_GetLocalY(Character *character) {
    return character ? character->entity.node.position.y : 0.0f;
}

void CHAR_SetLocalHeight(Character *character, float height) {
    if (character)
        character->entity.node.position.y = height;
}

void CHAR_SetLocalRotation(Character *character, const Vector3i *rotation) {
    if (character) {
        character->entity.node.rotation.x = rotation->x;
        character->entity.node.rotation.y = rotation->y;
        character->entity.node.rotation.z = rotation->z;
    }
}

void CHAR_SetLocalYaw(Character *character, int32_t yaw) {
    if (character)
        character->entity.node.rotation.y = yaw;
}

void CHAR_GetLocalRotation(Character *character, Vector3i *rotation) {
    if (character) {
        rotation->x = character->entity.node.rotation.x;
        rotation->y = character->entity.node.rotation.y;
        rotation->z = character->entity.node.rotation.z;
    }
}

int32_t CHAR_GetLocalYaw(Character *character) {
    return character ? character->entity.node.rotation.y : 0;
}

float CHAR_GetOpacity(Character *character) {
    return character ? character->renderOpacity : 0.0f;
}

void CHAR_SetRenderOpacity(Character *character, float opacity) {
    if (character)
        character->renderOpacity = opacity;
}

float CHAR_GetCachedCullDistance(Character *character) {
    return character ? character->viewDistance : 0.0f;
}

void CHAR_SetCachedCullDistance(Character *character, float distance) {
    if (character)
        character->viewDistance = distance;
}

void CHAR_GetCachedViewPosition(Character *character, Vector3 *position) {
    if (character) {
        position->x = character->viewPosition.x;
        position->y = character->viewPosition.y;
        position->z = character->viewPosition.z;
    } else {
        position->x = 0.0f;
        position->y = 0.0f;
        position->z = 0.0f;
    }
}

void CHAR_SetCachedViewPosition(Character *character, const Vector3 *position) {
    if (character) {
        character->viewPosition.x = position->x;
        character->viewPosition.y = position->y;
        character->viewPosition.z = position->z;
    }
}

void CHAR_GetPosition(Character *character, Vector3 *position) {
    if (character) {
        GetPositionForEntity_Vector3(&character->entity.node, position);
    } else {
        position->x = 0.0f;
        position->y = 0.0f;
        position->z = 0.0f;
    }
}

void CHAR_SetWorldPosition(Character *character, const Vector3 *position) {
    if (character)
        SetPositionForEntity(&character->entity.node, position);
}

void CHAR_GetWorldRotation(Character *character, Vector3i *rotation) {
    if (character)
        GetEulerAnglesForEntity_Vector3i(&character->entity.node, rotation);
    else
    {
        rotation->x = 0;
        rotation->y = 0;
        rotation->z = 0;
    }
}

void CHAR_SetWorldRotation(Character *character, const Vector3i *rotation) {
    if (character)
        ApplyEulerAnglesToNode(&(*CHAR_GetTransformNode(character)), rotation);
}

int32_t charaGetWorldYaw(Character *character) {
    const CharacterNode *node;
    uint32_t yaw;
    if (!character)
        return 0;
    yaw = 0;
    for (node = &character->entity.node; node; node = node->child)
        yaw += ((uint32_t)(node->rotation.y));
    return ((int16_t)(yaw));
}

void CHAR_SetWorldYaw(Character *character, int32_t yaw) {
    const CharacterNode *node;
    uint32_t localYaw;
    if (!character)
        return;
    localYaw = ((uint32_t)(yaw));
    for (node = character->entity.node.child; node; node = node->child)
        localYaw -= ((uint32_t)(node->rotation.y));
    character->entity.node.rotation.y = ((int16_t)(localYaw));
}

CharacterNode *CHAR_GetTransformNode(Character *character) {
    return character ? &character->entity.node : nullptr;
}

void CHAR_GetAccumulatedDisplacement(Character *character, Vector3 *displacement) {
    if (character)
        *displacement = character->rootMotionDelta;
}

void CHAR_SetAccumulatedDisplacement(Character *character, const Vector3 *displacement) {
    if (character)
        character->rootMotionDelta = *displacement;
}

void CHAR_SetWorldDisplacement(Character *character, const Vector3 *displacement) {
    Vector3 local;
    if (!character)
        return;
    local = *displacement;
    if (character->entity.node.child)
        WorldToEntityLocalVector(character->entity.node.child, &local);
    character->rootMotionDelta = local;
}

void CHAR_AddDisplacement(Character *character, const Vector3 *displacement) {
    if (character) {
        character->rootMotionDelta.x += displacement->x;
        character->rootMotionDelta.y += displacement->y;
        character->rootMotionDelta.z += displacement->z;
    }
}

void CHAR_AddAccumulatedDisplacement(Character *character, const Vector3 *displacement) {
    Vector3 local;
    if (!character)
        return;
    local = *displacement;
    if (character->entity.node.child)
        WorldToEntityLocalVector(character->entity.node.child, &local);
    character->rootMotionDelta.x += local.x;
    character->rootMotionDelta.y += local.y;
    character->rootMotionDelta.z += local.z;
}

void CHAR_SetDisplacementHandled(Character *character, int32_t handled) {
    if (character)
        character->skipRootMotionDelta = handled;
}

void CHAR_SetScale(Character *character, const Vector3 *scale) {
    if (character)
        character->scale = *scale;
}

void CHAR_GetScale(Character *character, Vector3 *scale) {
    if (character)
        *scale = character->scale;
}

void CHAR_SetShadowPosition(Character *character, const Vector3 *position) {
    if (character)
        character->shadowPosition = *position;
}

void CHAR_GetShadowPosition(Character *character, Vector3 *position) {
    if (character)
        *position = character->shadowPosition;
}

void CHAR_SetShadowScale(Character *character, const Vector3 *scale) {
    if (character)
        character->shadowScale = *scale;
}

void CHAR_GetShadowScale(Character *character, Vector3 *scale) {
    if (character)
        *scale = character->shadowScale;
}

void CHAR_SetShadowYaw(Character *character, int32_t yaw) {
    if (character)
        character->shadowYaw = ((uint32_t)(yaw));
}

int32_t CHAR_GetShadowYaw(Character *character) {
    return character ? ((int32_t)(character->shadowYaw)) : 0;
}

void CHAR_SetShadowMode(Character *character, int32_t mode) {
    if (character)
        character->shadowMode = mode;
}

int32_t CHAR_GetShadowMode(Character *character) {
    return character ? character->shadowMode : -1;
}

void CHAR_SetShadowHeight(Character *character, float height) {
    if (character)
        character->shadowHeight = height;
}

float CHAR_GetShadowHeight(Character *character) {
    return character ? character->shadowHeight : 0.0f;
}

void CHAR_SetMotionFlags(Character *character, int32_t index, int32_t enabled) {
    if (character && index < 7) {
        if (enabled)
            character->motionFlags |= kCharacterMotionMasks[index];
        else
            character->motionFlags &= ((uint8_t)(~kCharacterMotionMasks[index]));
    }
}

int32_t CHAR_HasMotionFlags(Character *character, int32_t index) {
    const uint8_t *flags;
    uint8_t mask;
    if (character && index < 7) {
        flags = &character->motionFlags;
        mask = kCharacterMotionMasks[index];
        if ((*flags & mask) == mask)
            return 1;
    }
    return 0;
}

void CHAR_SetShadowEnabled(Character *character, int32_t enabled) {
    if (character) {
        if (enabled)
            character->flags.value |= 8U;
        else
            character->flags.value &= ~8U;
    }
}

int32_t CHAR_IsShadowEnabled(Character *character) {
    return character && (character->flags.value & 8U) ? 1 : 0;
}

void CHAR_SetShadowVisible(Character *character, int32_t visible) {
    if (character) {
        if (visible)
            character->flags.value |= 0x10U;
        else
            character->flags.value &= ~0x10U;
    }
}

int32_t CHAR_IsShadowVisible(Character *character) {
    if (!character)
        return 0;
    if (character->flags.value & 0x10U)
        return 1;
    return 0;
}

void CHAR_SetStoredShadowHeightEnabled(Character *character, int32_t enabled) {
    if (character) {
        if (enabled)
            character->flags.value |= 0x100U;
        else
            character->flags.value &= ~0x100U;
    }
}

int32_t CHAR_IsStoredShadowHeightEnabled(Character *character) {
    if (!character)
        return 0;
    if (character->flags.value & 0x100U)
        return 1;
    return 0;
}

void CHAR_SetWithinVisibleDistance(Character *character, int32_t enabled) {
    if (character) {
        if (enabled)
            character->flags.value |= 0x40U;
        else
            character->flags.value &= ~0x40U;
    }
}

int32_t CHAR_IsMapOcclusionBypassed(Character *character) {
    return character && (character->flags.value & 0x40U) ? 1 : 0;
}

void CHAR_SetForcedVisibilityCheck(Character *character, int32_t enabled) {
    if (character) {
        if (enabled)
            character->flags.value |= 0x200U;
        else
            character->flags.value &= ~0x200U;
    }
}

int32_t CHAR_IsForcedVisibilityCheck(Character *character) {
    return character && (character->flags.value & 0x200U) ? 1 : 0;
}

CharacterPoseCallback CHAR_SetFigurePoseCallback(Character *character, CharacterPoseCallback callback) {
    CharacterPoseCallback previous;
    if (character) {
        previous = character->figurePoseCallback;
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

CharacterDrawCallback CHAR_GetDrawCallback(Character *character) {
    return character ? character->drawCallback : nullptr;
}

CharacterDrawCallback CHAR_GetAlphaDrawCallback(Character *character) {
    return character ? character->alphaDrawCallback : nullptr;
}

void CHAR_DrawFigure(Character *character) {
    if (CHAR_HasMotionFlags(character, 0))
        SubmitRenderCallback(((RenderCallback)(character->figurePoseCallback)), character);
}

void CHAR_DrawShadow(Character *character) {
    if (CHAR_IsShadowVisible(character))
        SubmitRenderCallback(((RenderCallback)(character->processShadowCallback)), character);
}

void CharacterHandler_FigurePose(Character *character) {
    CharacterDrawCallback draw;
#if defined(SHENMUE_TARGET_S1_DC_JP)
    if (!character->model)
#else
    if (!g_framePresentationPermission || !character->model)
#endif
        return;
    Matrix4x4_Push(nullptr);
    TransformCharacterHierarchyZYX(&character->entity.node);
    if (character->scale.x != 1.0f || character->scale.y != 1.0f || character->scale.z != 1.0f) {
        Matrix4x4_Scale(character->scale.x, character->scale.y, character->scale.z);
        SetModelScale(character->scale.x);
    }
    draw = CHAR_GetDrawCallback(character);
    ResetGraphicsWorkspace();
    draw(character->model, character->renderOpacity);
    SetModelScale(1.0f);
    if (OBJE_ShouldReflectCharacter(character)) {
        Matrix4x4_Pop(1);
        Matrix4x4_Push(nullptr);
        Matrix4x4_Multiply(OBJE_GetReflectionMatrix());
        TransformCharacterHierarchyZYX(&character->entity.node);
        if (character->scale.x != 1.0f || character->scale.y != 1.0f || character->scale.z != 1.0f)
            Matrix4x4_Scale(character->scale.x, character->scale.y, character->scale.z);
        SetModelCullMode(1);
        ResetGraphicsWorkspace();
        draw(character->model, 1.0f);
        SetModelCullMode(0);
    }
    Matrix4x4_Pop(1);
}

static void CharacterHandler_FigurePoseYZX(Character *character) {
    CharacterNode *node;
    CharacterDrawCallback draw;
#if defined(SHENMUE_TARGET_S1_DC_JP)
    if (!character->model)
#else
    if (!g_framePresentationPermission || !character->model)
#endif
        return;
    Matrix4x4_Push(nullptr);
    node = &character->entity.node;
    if (node->child)
        TransformCharacterHierarchyZYX(node->child);
    Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
    if (node->rotation.y)
        Matrix4x4_RotateAroundY_Wrapper(node->rotation.y);
    if (node->rotation.z)
        Matrix4x4_RotateAroundZ_Wrapper(node->rotation.z);
    if (node->rotation.x)
        Matrix4x4_RotateAroundX_Wrapper(node->rotation.x);
    if (character->scale.x != 1.0f || character->scale.y != 1.0f || character->scale.z != 1.0f)
        Matrix4x4_Scale(character->scale.x, character->scale.y, character->scale.z);
    draw = CHAR_GetDrawCallback(character);
    ResetGraphicsWorkspace();
    draw(character->model, character->renderOpacity);
    Matrix4x4_Pop(1);
}

void CHAR_UseFigurePoseYZX(Character *character) {
    CHAR_SetFigurePoseCallback(character, CharacterHandler_FigurePoseYZX);
}

void CharacterHandler_ProcessShadow(Character *character) {
    Vector3 position;
    Vector3 scale;
    Vector3 offset;
    Vector3i rotation;
    CharacterDrawCallback draw;
    float height;
    Vector3i *rot;
    void *model;
    if (!g_framePresentationPermission)
        return;
    if (!character->shadowModel)
        return;
    Matrix4x4_Push(nullptr);
    CHAR_GetLocalPosition(character, &position);
    if (!CHAR_IsStoredShadowHeightEnabled(character)) {
        COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
        height = MapProbe_UpdateIntersectionStateAtPoint(&position);
    } else {
        height = CHAR_GetShadowHeight(character);
    }
    CHAR_GetPosition(character, &position);
    rot = &rotation;
    CHAR_GetWorldRotation(character, rot);
    draw = CHAR_GetAlphaDrawCallback(character);
    ResetGraphicsWorkspace();
    switch (CHAR_GetShadowMode(character)) {
    case 2: {
        BuiltInModel *const model = GetBuiltInModel(5);
        uint32_t yaw;
        CHAR_GetShadowPosition(character, &offset);
        yaw = CHAR_GetShadowYaw(character);
        CHAR_GetShadowScale(character, &scale);
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        rot->y += yaw;
        DrawProjectedBuiltInShadow(&position, rot, &scale, model, character, height, -1.0f);
        break;
    }
    case 9: {
        BuiltInModel *const model = GetBuiltInModel(5);
        uint32_t yaw;
        CHAR_GetShadowPosition(character, &offset);
        yaw = CHAR_GetShadowYaw(character);
        CHAR_GetShadowScale(character, &scale);
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        rot->y += yaw;
        DrawProjectedBuiltInShadow(&position, rot, &scale, model, character, height, 1.0f);
        break;
    }
    case 3: {
        BuiltInModel *const model = GetBuiltInModel(4);
        uint32_t yaw;
        CHAR_GetShadowPosition(character, &offset);
        yaw = CHAR_GetShadowYaw(character);
        CHAR_GetShadowScale(character, &scale);
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        rot->y += yaw;
        DrawProjectedBuiltInShadow(&position, rot, &scale, model, character, height, -1.0f);
        break;
    }
    case 1:
        model = character->shadowModel == GetShadowMeshData() ? character->model : character->shadowModel;
        CHAR_GetScale(character, &scale);
        DrawProjectedCharacterShadow(draw, &position, rot, &scale, character->model, model, character, height, 1.0f);
        break;
    case 10:
        model = character->shadowModel == GetShadowMeshData() ? character->model : character->shadowModel;
        CHAR_GetScale(character, &scale);
        DrawProjectedCharacterShadow(draw, &position, rot, &scale, character->model, model, character, height, -1.0f);
        break;
    case 6:
        model = character->model;
        CHAR_GetScale(character, &scale);
        DrawProjectedCharacterShadow(draw, &position, rot, &scale, character->model, model, character, height, 0.5f);
        break;
    case 0:
    case 4:
    case 5:
    case 7:
    default:
        model = character->model;
        CHAR_GetScale(character, &scale);
        DrawProjectedCharacterShadow(draw, &position, rot, &scale, character->model, model, character, height, -1.0f);
        break;
    case 8:
        model = character->model;
        CHAR_GetScale(character, &scale);
        DrawProjectedCharacterShadow(draw, &position, rot, &scale, character->model, model, character, height, 1.0f);
        break;
    case 11:
        model = character->model;
        CHAR_GetScale(character, &scale);
        DrawProjectedCharacterShadow(draw, &position, rot, &scale, character->model, model, character, height, -2.0f);
        break;
    }
    Matrix4x4_Pop(1);
}


void CHAR_ApplyTransformAndScale(Character *character) {
    if (character) {
        TransformCharacterHierarchyZYX(&character->entity.node);
        if (character->scale.x != 1.0f || character->scale.y != 1.0f || character->scale.z != 1.0f)
            Matrix4x4_Scale(character->scale.x, character->scale.y, character->scale.z);
    }
}

CharacterPropertyEntry *CHAR_GetPropertyEntry(Character *character, int32_t index) {
    CharacterPropertyBlock *block;
    if (!character || index == -1)
        return nullptr;
    block = ((CharacterPropertyBlock *)(character->unknownAllocationBlocks));
    while (index >= 32) {
        index -= 32;
        block = block->next;
    }
    return &block->entries[((int16_t)(index))];
}

void CHAR_AllocatePropertyBlock(Character *character) {
    CharacterPropertyBlock **link;
    int32_t base;
    CharacterPropertyBlock *block;
    int32_t index;
    if (!character)
        return;
    link = ((CharacterPropertyBlock **)(&character->unknownAllocationBlocks));
    for (base = 0; *link; base += 32)
        link = &(*link)->next;
    block = ((CharacterPropertyBlock *)(HLib_AllocHeapMemBlock(sizeof(CharacterPropertyBlock), SHEN_NAME4('P', 'R', 'O', 'P'))));
    *link = block;
    block->next = nullptr;
    for (index = 0; index < 31; ++index)
        block->entries[((int16_t)(index))].greater = ((int16_t)(++base));
    block->entries[((int16_t)(index))].greater = character->unknown_C6;
    character->unknown_C6 = ((int16_t)(base - 31));
}

CharacterPropertyEntry *CHAR_FindProperty(Character *character, uint32_t key) {
    int16_t *link;
    CharacterPropertyEntry *entry;
    int32_t index;
    if (!character)
        return nullptr;
    link = &character->unknown_C4;
    while (*link != -1) {
        entry = CHAR_GetPropertyEntry(character, *link);
        if (entry->key < key)
            link = &entry->greater;
        else if (entry->key > key)
            link = &entry->less;
        else
            return entry;
    }
    if (character->unknown_C6 == -1)
        CHAR_AllocatePropertyBlock(character);
    index = character->unknown_C6;
    entry = CHAR_GetPropertyEntry(character, index);
    character->unknown_C6 = entry->greater;
    entry->greater = entry->less = -1;
    entry->key = key;
    entry->value = 0;
    *link = ((int16_t)(index));
    return entry;
}

void CHAR_SetProperty(Character *character, uint32_t key, uint32_t value) {
    if (character)
        CHAR_FindProperty(character, key)->value = value;
}

uint32_t CHAR_GetProperty(Character *character, uint32_t key) {
    if (character)
        return CHAR_FindProperty(character, key)->value;
    return 0;
}

void CHAR_SetFlagBit31(Character *character, int32_t enabled) {
    if (character) {
        if (enabled)
            character->flags.value |= 0x80000000U;
        else
            character->flags.value &= ~0x80000000U;
    }
}

int32_t CHAR_HasFlagBit31(Character *character) {
    return character && (character->flags.value & 0x80000000U) ? 1 : 0;
}

void CHAR_SetClipAngle(Character *character, float angle) {
    if (character)
        character->clipAngle = angle;
}

float CHAR_GetClipAngle(Character *character) {
    return character ? character->clipAngle : 0.0f;
}

int32_t CHAR_GetLayer(Character *character) {
    return character ? ((int32_t)(character->eventGroup)) : 0;
}

uint32_t CHAR_GetAllocatedSize(Character *character) {
    return character ? character->allocatedSize : 0;
}

int32_t CHAR_GetGroup(Character *character) {
    return character ? ((int32_t)(character->groupId)) : ((int32_t)(SHEN_NAME_VALUE(CHAR_GROUP_ERROR)));
}

void CHAR_SetGroup(Character *character, uint32_t group) {
    if (character)
        character->groupId = group;
}

void CHAR_SetMirrored(Character *character, int32_t mirrored) {
    if (character) {
        if (mirrored)
            character->flags.value |= 0x80U;
        else
            character->flags.value &= ~0x80U;
    }
}

uint32_t CHAR_IsMirrored(Character *character) {
    return character ? (character->flags.value & 0x80U) : 0;
}

void ApplyEulerAnglesToNode(CharacterNode *node, const Vector3i *rotation) {
    Vector3 position;
    Matrix4x4 matrix;
    if (!node->child) {
        node->rotation = *rotation;
        return;
    }
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    TransformCharacterHierarchyZYX(node->child);
    Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
    GetTranslation(&position);
    njInvertMatrix(nullptr);
    Matrix4x4_preTranslate(position.x, position.y, position.z);
    CHAR_RotateHierarchyXYZ(rotation->x, rotation->y, rotation->z);
    GetMatrix(&matrix);
    Matrix4x4_Pop(1);
    Matrix4x4_ExtractEulerAngles(&matrix, &node->rotation);
}

#endif
