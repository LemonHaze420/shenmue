#include "shenmue_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/date_time_dc.h"
#include "s1/collision_dc.h"
#include "s1/model_loader_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

void ccowEnableCharaFlags(Character *character, uint32_t flags) {
    CharacterCollisionWork *work;
    if ((work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, COMPONENT_CCOW))))) {
        work->stateByte = 0;
        work->stateFlags |= flags;
    }
}

void ccowDisableCharaFlags(Character *character, uint32_t flags) {
    CharacterCollisionWork *work;
    if ((work = ((CharacterCollisionWork *)(GetHeapMemoryForMODL(character, COMPONENT_CCOW))))) {
        work->stateByte = 0;
        work->stateFlags &= ~flags;
    }
}

void MOTI_NormalizeHeadLookCommand(MotionInformationPrefix *motion) {
    const uint16_t command = motion->headLookAngleCommand;
    uint16_t normalized = 0x8066;
    if (!(command & 0x8000U)) {
        if (command >= 0x500 && command < 0x900)
            normalized = 0x8068;
        else if (command < 0x900)
            normalized = 0x806a;
    } else {
        const uint32_t kind = command & 0x7fffU;
        if (kind >= 101 && kind <= 106) {
            normalized = command;
            if (kind == 100)
                normalized = 0x8068;
        } else if (kind > 4) {
            normalized = kind > 10 ? 0x806a : 0x8068;
        }
    }
    if (motion->headLookModeOverride)
        normalized = 0x8066;
    motion->headLookAngleCommand = normalized;
}

void MOTI_ResetHeadLookTransition(MotionInformationPrefix *motion) {
    motion->motionFlags |= 0x4000U;
    motion->motionStateFlags &= ~0x40U;
    motion->savedHeadLookAngles[0] = motion->headLookAngleBase;
    motion->savedHeadLookAngles[1] = motion->lookAtMode;
    motion->savedHeadLookAngles[2] = motion->headLookScratch[3];
    motion->headLookScratch[4] = 0;
    motion->headLookScratch[5] = 0;
    motion->headLookScratch[6] = 0;
    motion->headLookScratch[0] = 0;
    motion->headLookScratch[1] = 0;
    motion->headLookScratch[2] = 0;
    motion->headLookScratch[7] = 0;
    motion->headLookScratch[8] = 0;
    motion->headLookScratch[9] = 0;
    motion->motionStateFlags &= ~0x600U;
    motion->motionStateFlags &= 0xffe35ffcU;
}

void MOTI_SetHeadLookMode(MotionInformationPrefix *motion, int32_t mode) {
    if (mode == 1) {
        motion->motionFlags = (motion->motionFlags | 0x400000U) & ~0x800000U;
        motion->motionStateFlags &= ~0x20000U;
    } else if (mode == 2) {
        motion->motionFlags |= 0xc00000U;
        motion->motionStateFlags |= 0x20000U;
    } else if (mode == 3) {
        motion->motionFlags |= 0xc00000U;
        motion->motionStateFlags |= 0x20000U;
    } else {
        motion->motionFlags &= ~0x800000U;
        motion->motionFlags &= ~0x400000U;
        motion->motionStateFlags &= ~0x20000U;
    }
}

int32_t LKPT_HasActiveTarget(Character *character) {
    const LookPointWork *const work = ((const LookPointWork *)(GetHeapMemoryForMODL(character, COMPONENT_LKPT)));
    return work && work->active ? 1 : 0;
}

void LKPT_Callback(Character *character, void *payload) {
    LookPointWork *const work = ((LookPointWork *)(payload));
    MotionInformationPrefix * motion;

    if (!work->active)
        return;
    motion = MOTN_getMOTM(character);
    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    MOTM_SetWorldTarget(character, 6, &work->target);
    motion->motionFlags &= ~0x08000000U;
}

void SetCharaLookAtPosition(Character *character, int32_t angle, const Vector3 *target, int32_t mode) {
    LookPointWork *work;
    MotionInformationPrefix *const motion = MOTN_getMOTM(character);
    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    } else {
        motion->motionFlags &= ~0x08000000U;
        work = ((LookPointWork *)(GetHeapMemoryForMODL(character, COMPONENT_LKPT)));
        if (!work) {
            work = ((LookPointWork *)(AllocateHeapMemoryMODL(character, COMPONENT_LKPT, sizeof(LookPointWork), LKPT_Callback)));
            work->active = 0;
        }
        if (!work->active)
            motion->headLookTimer = 0;
        if (target)
            work->target = *target;
        else
            work->target = motion->rootOffsetPosition;
        MOTI_ResetHeadLookTransition(motion);
        MOTM_SetWorldTarget(character, 6, &work->target);
        if (angle >= 0) {
            if (angle >= 0x10000)
                motion->headLookAngleCommand = angle;
            else
                motion->headLookAngleCommand = kHeadLookCommands[angle];
            MOTI_NormalizeHeadLookCommand(motion);
            work->active = 1;
            motion->motionStateFlags |= 0x200000U;
            MOTI_SetHeadLookMode(motion, mode);
        } else {
            const int32_t magnitude = angle == -1 ? 12 : ((int32_t)(SHEN_FABS(((float)(angle)))));
            if (magnitude >= 0x10000)
                motion->headLookAngleCommand = magnitude;
            else
                motion->headLookAngleCommand = kHeadLookCommands[magnitude];
            MOTI_NormalizeHeadLookCommand(motion);
            work->active = 0;
            motion->headLookTimer = 0;
            motion->motionStateFlags = (motion->motionStateFlags | 0x40U) & ~0x200000U;
        }
    }
}

void SetLookPointDetails(Character *character, int32_t angle, const Vector3 *target, int32_t mode) {
    MotionInformationPrefix *const motion = MOTN_getMOTM(character);
    LookPointWork * work;

    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    work = ((LookPointWork *)(GetHeapMemoryForMODL(character, COMPONENT_LKPT)));
    if (!work || !work->active || (motion->motionStateFlags & 0x40U)) {
        SetCharaLookAtPosition(character, angle, target, mode);
        return;
    }
    if (!target) {
        work->target = motion->rootOffsetPosition;
        return;
    }
    if (work->currentCommand == 0x8065)
        motion->headLookAngleCommand = work->savedCommand;
    if (motion->headLookAngleCommand != 0x8065)
        work->savedCommand = motion->headLookAngleCommand;
    work->currentCommand = motion->headLookAngleCommand;
    work->target = *target;
}

int32_t CHAR_BeginIterator(CharacterIterator *iterator, uint32_t flags) {
    int32_t bucket;
    for (bucket = 0; bucket < 13; ++bucket) {
        CharacterBucketNode *node;
        for (node = ((CharacterBucketNode *)(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->characterBuckets[bucket])); node;
             node = node->next) {
            if ((flags & 1U) || CHAR_IsActive(node->character)) {
                iterator->flags = flags;
                iterator->bucketIndex = bucket;
                iterator->node = node;
                iterator->current = node->character;
                return 1;
            }
        }
    }
    iterator->node = nullptr;
    iterator->current = nullptr;
    return 0;
}

int32_t CHAR_NextIterator(CharacterIterator *iterator) {
    CharacterBucketNode *node;
    if (!iterator->node)
        return 0;
    node = iterator->node->next;
    for (;;) {
        while (!node) {
    const MapControlData * control;

            ++iterator->bucketIndex;
            if (iterator->bucketIndex > 12) {
                iterator->node = nullptr;
                iterator->current = nullptr;
                return 0;
            }
            control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            node = ((CharacterBucketNode *)(control->characterBuckets[iterator->bucketIndex]));
        }
        if ((iterator->flags & 1U) || CHAR_IsActive(node->character)) {
            iterator->node = node;
            iterator->current = node->character;
            return 1;
        }
        node = node->next;
    }
}

int32_t ForEachCewpEntityApplyCallback(int32_t parameter, int32_t (*callback)(Character *, int32_t), uint32_t flags) {
    int32_t bucket;
    for (bucket = 0; bucket < 13; ++bucket) {
        CharacterBucketNode *node;
        for (node = ((CharacterBucketNode *)(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->characterBuckets[bucket])); node;
             node = node->next) {
            if (((flags & 1U) || CHAR_IsActive(node->character)) && !callback(node->character, parameter))
                return 0;
        }
    }
    return 1;
}

float ShcReadFr0(void);
float CHAR_GetLocalY(Character *character) {
    if (character)
        return character->localPosition.y;
#if SHENMUE_DC_HOST
    return 0.0f;
#else
    return ShcReadFr0();
#endif
}

float CHAR_QueryFloorHeightAtPoint(Character *character, Vector3 *position) {
    float height;
    const float originalY = position->y;
    position->y += 1.0f;
    height = MapProbe_UpdateIntersectionStateAtPoint(position);
    position->y = originalY;
    if (character) {
        CharacterNodePrefix *node;
        for (node = CHAR_GetTransformNode(character)->transformLink; node; node = node->transformLink)
            height += node->localPosition.y;
    }
    return height;
}

void MOTM_GetParentNodePosition(Character *character, int32_t nodeId, Vector3 *position) {
    const SHEN_BYTE *const component = ((const SHEN_BYTE *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
    if (component) {
        if (MOTN_GetNodePosition(nodeId, ((const MotionInformationPrefix *)(component + 0x14))->previousNodes, position)) {
            CharacterNodePrefix *const node = CHAR_GetTransformNode(character);
            if (node->transformLink)
                LocalToEntityWorldPoint(node->transformLink, position);
            return;
        }
    }
    CHAR_GetLocalPosition(character, position);
}

void MOTM_GetParentEffectorPosition(Character *character, int32_t nodeId, Vector3 *position) {
    Vector3 translation;
    Vector3i rotation;
    const SHEN_BYTE *const component = ((const SHEN_BYTE *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
    if (!MOTN_GetNodeCachedPosition(nodeId, ((const MotionInformationPrefix *)(component + 0x14))->cachedNodes, position)) {
        CHAR_GetLocalPosition(character, position);
        return;
    }

    CHAR_GetLocalPosition(character, &translation);
    CHAR_GetLocalRotation(character, &rotation);
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    njTranslate(nullptr, translation.x, translation.y, translation.z);
    if (rotation.z)
        Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(rotation.z)));
    if (rotation.y)
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(rotation.y)));
    if (rotation.x)
        Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(rotation.x)));
    Matrix4x4_TransformPoint(&(*position), &(*position));
    Matrix4x4_Pop(1);
}

void MOTM_GetLocalEffectorPosition(Character *character, int32_t nodeId, Vector3 *position) {
    const SHEN_BYTE *const component = ((const SHEN_BYTE *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
    if (MOTN_GetNodeCachedPosition(nodeId, ((const MotionInformationPrefix *)(component + 0x14))->cachedNodes, position))
        WorldToEntityLocalPoint(CHAR_GetTransformNode(character), position);
    else
        CHAR_GetPosition(character, position);
}

void MOTM_GetWorldEffectorPosition(Character *character, int32_t nodeId, Vector3 *position) {
    const SHEN_BYTE *const component = ((const SHEN_BYTE *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
    if (!MOTN_GetNodeCachedPosition(nodeId, ((const MotionInformationPrefix *)(component + 0x14))->cachedNodes, position))
    {
        position->z = 0.0f;
        position->y = 0.0f;
        position->x = 0.0f;
    }
}

uint32_t shenGetNextCharaFromTable(Task *scenario, Character *character) {
    uint32_t bucket;
    CharacterIdLookupNode **link;
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    bucket = ((uintptr_t)(character)) % 13U;
    link = &work->characterBuckets[bucket];
    while (*link) {
        CharacterIdLookupNode *const node = *link;
        if (node->character == character) {
            *link = node->bucketNext;
            node->bucketNext = work->characterBuckets[bucket];
            work->characterBuckets[bucket] = node;
            return node->id;
        }
        link = &node->bucketNext;
    }
    return 0;
}

void MOTI_GetRootDisplacement(MotionInformationPrefix *motion, Vector3 *displacement) {
    displacement->x = motion->rootDisplacement.x;
    displacement->y = motion->rootDisplacement.y;
    displacement->z = motion->rootDisplacement.z;
}

uint32_t cpctGetAccumYaw(Character *character) {
    uint32_t yaw;
    CharacterNodePrefix *node;
    const SHEN_BYTE *const component = ((const SHEN_BYTE *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
    const MotionInformationPrefix * motion;

    if (!component)
        return CHAR_GetLocalYaw(character);
    motion = ((const MotionInformationPrefix *)(component + 0x14));
    yaw = ((uint32_t)(motion->extractedYaw));
    for (node = CHAR_GetTransformNode(character)->transformLink; node; node = node->transformLink)
        yaw -= ((uint32_t)(node->localRotation.y));
    return ((int32_t)(((int16_t)(yaw))));
}

int32_t CHAR_SetClipComponent(Character *character, const void *clip) {
    const MapControlData * control;

    if (CHAR_IsComponentActive(character, COMPONENT_CLIP)) {
        const void **const payload = ((const void **)(GetHeapMemoryForMODL(character, COMPONENT_CLIP)));
        if (payload) {
            *payload = clip;
            return 1;
        }
    }
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    return 0;
}

int32_t cewpGetFlag(Character *character) {
    if (character) {
        int32_t bucket;
        for (bucket = 0; bucket < 13; ++bucket) {
            CharacterBucketNode *node;
            const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            for (node = ((CharacterBucketNode *)(control->characterBuckets[bucket])); node; node = node->next) {
                if (CHAR_IsActive(node->character) && character == node->character)
                    return 1;
            }
        }
    }
    return 0;
}

uint32_t MOTM_GetCacheParticipation(Character *character) {
    const uint32_t *const motion = ((const uint32_t *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
    return *motion & 2U;
}

uint32_t SCEN_PromoteCharacterIndexNode(Task *scenarioTask, Character *character) {
    size_t bucket;
    CharacterIdLookupNode **link;
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenarioTask)));
    bucket = ((uintptr_t)(character)) % 13U;
    link = &work->characterBuckets[bucket];
    while (*link) {
        if ((*link)->character == character) {
            CharacterIdLookupNode *const node = *link;
            *link = node->bucketNext;
            node->bucketNext = work->characterBuckets[bucket];
            work->characterBuckets[bucket] = node;
            return node->id;
        }
        link = &(*link)->bucketNext;
    }
    return 0;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const uint32_t kHeadLookCommands[22] = {0x1000, 0x800, 0x200, 0x80, 0x40, 0x20, 0x1000, 0x800, 0x8002, 0x8003, 0x8004, 0x8006, 0x8008, 0x800a,
    0x800, 0x8066, 0x8068, 0x806c, 0x800, 0x800, 0x8065, 0x800};
#endif
