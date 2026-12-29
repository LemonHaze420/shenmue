#include "common/types_dc.h"
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/cycle_man_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/task/mobj_dc.h"
#else
#include "platform/dc/matrix_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/initialization_dc.h"
#include <mathf.h>
#endif

TaggedPayload *AllocateTaggedPayload() {
    TaggedPayload *const payload = g_CycleManager_Current;
    if (payload) {
        g_CycleManager_Current = payload->next;
        payload->next = nullptr;
    }
    return payload;
}

#if SHENMUE_IS_DEMO

uint32_t QueueObjectInteraction(MobjCycle *cycle, const uint32_t *command) {
    TaggedPayload *payload;
    for (payload = cycle->taggedPayloadList; payload; payload = payload->next) {
        if (payload->identifier == command[1]) {
            const int32_t mode = ((int32_t)(command[4]));
            if (payload->boneId != mode) {
                payload->boneId = mode;
                return 1;
            }
            return 0;
        }
    }
    payload = AllocateTaggedPayload();
    if (!payload)
        return 0;
    {
const int32_t mode = ((int32_t)(command[4]));
    if (mode > 9) {
        payload->next = g_CycleManager_Current;
        g_CycleManager_Current = payload;
        return 0;
    }
    payload->boneId = mode >= 0 ? kCycleTaggedPayloadBoneIds[mode] : 0;
    payload->identifier = command[1];
    (payload->modelToken) = command[2];
    payload->flags = command[3];
    payload->model = nullptr;
    payload->position.x = u32AsFloat((uint32_t)(command[5]));
    payload->position.y = u32AsFloat((uint32_t)(command[6]));
    payload->position.z = u32AsFloat((uint32_t)(command[7]));
    payload->rotation.x = ((int32_t)(command[8]));
    payload->rotation.y = ((int32_t)(command[9]));
    payload->rotation.z = ((int32_t)(command[10]));
    payload->next = cycle->taggedPayloadList;
    cycle->taggedPayloadList = payload;
    return 1;

}
}

uint32_t RemoveObjectInteraction(MobjCycle *cycle, uint32_t identifier) {
    TaggedPayload *previous = nullptr;
    TaggedPayload *payload = cycle->taggedPayloadList;
    while (payload && payload->identifier != identifier) {
        previous = payload;
        payload = payload->next;
    }
    if (!payload)
        return 0;
    if (!previous)
        cycle->taggedPayloadList = payload->next;
    else
        previous->next = payload->next;
    payload->next = g_CycleManager_Current;
    g_CycleManager_Current = payload;
    return 1;
}
#else

uint32_t QueueObjectInteraction_MobjCycle(MobjCycle *cycle, const uint32_t *command) {
    TaggedPayload *payload = cycle->taggedPayloadList;
    bool existing = false;
    while (payload) {
        if (payload->command[1] == command[1]) {
            existing = true;
            break;
        }
        payload = payload->next;
    }
    if (!existing)
        payload = AllocateTaggedPayload();
    if (!payload)
        return 0;
    if (((int32_t)(command[4])) < 12) {
        payload->mode = command[4];
        payload->model = nullptr;
        payload->position.x = BITS_TO_FLOAT(command[6]);
        payload->position.y = BITS_TO_FLOAT(command[7]);
        payload->position.z = BITS_TO_FLOAT(command[8]);
        payload->rotation.x = ((int32_t)(command[9]));
        payload->rotation.y = ((int32_t)(command[10]));
        payload->rotation.z = ((int32_t)(command[11]));
        payload->owner = cycle;
        payload->command = command;
        payload->retainAfterFade = 0;
        if (!existing) {
            payload->next = cycle->taggedPayloadList;
            cycle->taggedPayloadList = payload;
        }
        payload->fadeState = 2;
        payload->fadeFrame = 0;
        return 1;
    }
    payload->next = g_CycleManager_Current;
    g_CycleManager_Current = payload;
    return 0;
}

uint32_t RemoveObjectInteraction(MobjCycle *cycle, uint32_t identifier) {
    TaggedPayload *payload;
    for (payload = cycle->taggedPayloadList; payload; payload = payload->next) {
        if (payload->command[1] == identifier) {
            payload->fadeState = 3;
            payload->fadeFrame = kCycleTaggedPayloadFadeFrames;
            return 1;
        }
    }
    return 0;
}

void TransformObjectInteraction(MobjCycle *cycle, const uint32_t *command) {
    TaggedPayload *payload;
    for (payload = cycle->taggedPayloadList; payload; payload = payload->next) {
        Matrix4x4 matrix;
        if (payload->command[1] != command[1])
            continue;
        PushUnitMatrix();
        ProcessMatrixTransformState_TaggedPayload_uint32_t(payload, command[2]);
        InvertMatrix(nullptr);
        ProcessMatrixTransformState_TaggedPayload_uint32_t(payload, payload->mode);
        TranslateVector(&payload->position);
        MATRIX_CALL(RotateAroundZ_Wrapper)(payload->rotation.z);
        MATRIX_CALL(RotateAroundY_Wrapper)(payload->rotation.y);
        MATRIX_CALL(RotateAroundX_Wrapper)(payload->rotation.x);
        GetTranslation(&payload->position);

        GetMatrix(&matrix);
        Matrix4x4_ExtractEulerAngles(&matrix, &payload->rotation);
        MATRIX_CALL(Pop)(1);
        payload->mode = command[2];
        return;
    }
}
#endif
#if SHENMUE_IS_S1
#if !defined(SHENMUE_S1_SHC)
static McirChairGroup *LinkedChairGroup(const MobjCycle *cycle) {
    return FindMcirChairGroup(g_mcirCharacterGroups, *((const McirPresetName *)(cycle->moveObjCommand + 1)));
}
static McirPosition *LinkedChairPosition(const MobjCycle *cycle) {
    return FindMcirOccupiedPosition(SHEN_NAME_VALUE(cycle->moveConfig->obj_id), LinkedChairGroup(cycle));
}
static McirChair *LinkedChairDefinition(const MobjCycle *cycle) {
    int32_t index;
    int32_t position;
    McirChairGroup *const group = LinkedChairGroup(cycle);
    if (group)
        for (index = 0; index < group->chairCount; ++index)
            for (position = 0; position < group->chairs[index].positionCount; ++position)
                if (group->chairs[index].positions[position].occupant == cycle->moveConfig->obj_id)
                    return &group->chairs[index];
    return nullptr;
}
#endif

static Vector3 LinkedChairRigPosition(const MobjCycle *cycle, SHEN_CREF(McirPosition) seat) {
    uint16_t yaw;
    Vector2 offset;
    Vector3 result;
    GetMcirRigOffset(((int32_t)(cycle->moveConfig->anchorGroupCode)), &offset, *((const McirPresetName *)(cycle->moveObjCommand + 1)));
    yaw = ((uint16_t)(seat.yaw));
    result.x = SHEN_FMA(CalculateFixedCosine(yaw), offset.x, SHEN_FMA(CalculateFixedSine(yaw), offset.y, seat.position.x));
    result.y = seat.position.y;
    result.z = SHEN_FMA(CalculateFixedCosine(yaw), offset.y, seat.position.z) - offset.x * CalculateFixedSine(yaw);
    return result;
}

#if defined(SHENMUE_S1_SHC)
uint16_t LinkedChairAnimation(MobjCycle *cycle, bool entering, int32_t *facing);
#else
static bool LinkedChairFacing(const MobjCycle *cycle, SHEN_CREF(McirPosition) seat) {
    int32_t base;
    int32_t yaw;
    Vector3 position;
    const Vector3 *previous;
    float x;
    float z;
    const float epsilon = 0.0009999999f;
    position = LinkedChairRigPosition(cycle, seat);
    previous = &(seat.approach[seat.approachCount - 2]);
    x = position.x - previous->x;
    z = position.z - previous->z;
    if (SHEN_FABS(x) < epsilon && SHEN_FABS(z) < epsilon)
        return true;
    yaw = atan2_fixed16(x, z);
    base = cycle->moveObjBaseYaw;
    return base < yaw ? ((yaw - base) & 0xffffU) <= 0x8000U : ((base - yaw) & 0xffffU) > 0x8000U;
}

uint16_t LinkedChairAnimation(MobjCycle *cycle, bool entering, int32_t *facing) {
    size_t index;
    const float epsilon = 1.1920929e-07f;
    McirPosition *const seat = LinkedChairPosition(cycle);
    const McirChair *const chair = LinkedChairDefinition(cycle);
    (*facing) = LinkedChairFacing(cycle, *seat);
    index = entering ? 0U : 1U;
    if (cycle->areaID == SHEN_NAME4('D', 'G', 'C', 'T'))
        return cycle->moveConfig->motionParamIds[29 + index];
    if (SHEN_FABS(chair->height - 0.45f) < epsilon)
        return cycle->moveConfig->motionParamIds[(chair->identifier == 0 || chair->flags == 3 ? 25 : 27) + index];
    if (SHEN_FABS(chair->height - 0.29999998f) < epsilon)
        return cycle->moveConfig->packedMotionParams[2 + index];
    if (!(SHEN_FABS(chair->height - 0.59999996f) < epsilon)) {
        RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
        RecordDebugIdentifier(cycle->moveObjCommand[1]);
        RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->areaID));
    }
    return cycle->moveConfig->packedMotionParams[index];
}
#endif

void LinkedChairAdjustedPosition(MobjCycle *cycle, McirPosition *seat, int32_t entering, Vector3 *result, McirPresetName group, int16_t *animation, int32_t *facing) {
    Vector3 root;
    Vector3 position;
    uint16_t yaw;
    float sine;
    float cosine;
    (*animation) = LinkedChairAnimation(cycle, entering, facing);
    if (entering && cycle->linkedCyclePaused) {
        root.x = 0.0f;
        root.y = 0.0f;
        root.z = 0.0f;
    } else {
        MOTN_ReadRootPositionAtEnd3D(((uint16_t)(*animation)), ((int32_t)(cycle->moveConfig->anchorGroupCode)), &root);
        if (!(*facing))
            root.x = -root.x;
        root.y = 0.0f;
    }
    position = LinkedChairRigPosition(cycle, *seat);
    yaw = ((uint16_t)(cycle->moveObjBaseYaw + (entering ? 0x8000 : 0)));
    sine = sin_fixed16(((int16_t)(yaw)));
    cosine = cos_fixed16(yaw);
    result->x = SHEN_FMA(cosine, root.x, sine * root.z) + position.x;
    result->y = root.y + position.y;
    result->z = cosine * root.z - root.x * sine + position.z;
}

void SetLinkedChairSteering(MobjCycle *cycle, bool seated) {
    if (!seated) {
        if (cycle->steeringProfile == 1)
            cycle->steeringProfile = 2;
    } else if (cycle->steeringProfile == 2) {
        cycle->steeringProfile = 1;
    }
    RecomputeSteeringExtents(cycle);
}

float CalculateCyclePointDistance(const Vector3 *first, const Vector3 *second);
bool LinkedChairAnchorClear(MobjCycle *cycle, const Vector3 *anchor) {
    Vector3 player;
    MobjEntry *entry;
    Vector3 *const position = &player;
    const uint32_t group = cycle->moveObjCommand[1];
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (ryo) {
        CHAR_GetPosition(ryo, position);
        if (cycle->areaID == g_areaIdCopy && CalculateCyclePointDistance(anchor, position) < cycle->steeringHalfWidth + g_cyclePlayerCollision.radius + 0.099999994f)
            return false;
    }
    entry = g_SimSetHead;
    if (entry)
        do {
            MobjCycle *const other = entry->ctx;
            if (cycle->moveConfig->obj_id != other->moveConfig->obj_id && cycle->areaID == other->areaID && GetMcirPresetArea(group) != SHEN_NAME4('M', 'T', 'E', 'K') &&
                CalculateCyclePointDistance(anchor, &other->pos) < cycle->steeringHalfWidth + other->steeringHalfWidth + 0.0f)
                return false;
        } while ((entry = entry->nextDormantProgram) != nullptr);
    entry = g_RunningPrograms;
    if (entry)
        do {
            MobjCycle *const other = entry->ctx;
            if (cycle->moveConfig->obj_id != other->moveConfig->obj_id && cycle->areaID == other->areaID && GetMcirPresetArea(group) != SHEN_NAME4('M', 'T', 'E', 'K') &&
                CalculateCyclePointDistance(anchor, &other->pos) < cycle->steeringHalfWidth + other->steeringHalfWidth + 0.0f)
                return false;
        } while ((entry = entry->nextDormantProgram) != nullptr);
    return true;
}

bool LinkedChairSharesPresetArea(const MobjCycle *cycle, const MobjCycle *other);
bool LinkedChairBlockedByDoor(const MobjCycle *cycle, const MobjCycle *other);
static bool LinkedChairStandBlockedInList(MobjEntry *entry, const MobjCycle *cycle);
bool LinkedChairStandBlocked(const MobjCycle *cycle) {
    return LinkedChairStandBlockedInList(g_SimSetHead, cycle) || LinkedChairStandBlockedInList(g_FarQueue, cycle) ||
        LinkedChairStandBlockedInList(g_NearQueue, cycle) || LinkedChairStandBlockedInList(g_RunningPrograms, cycle);
}

static bool LinkedChairStandBlockedInList(MobjEntry *entry, const MobjCycle *cycle) {
    if (entry)
        do {
            const MobjCycle *const other = entry->ctx;
            if (cycle->areaID != g_areaIdCopy || other->areaID != g_areaIdCopy || other->moveConfig->obj_id == cycle->moveConfig->obj_id ||
                ((int16_t)(cycle->currentOpcode)) != CycleOpcode_StartLinkedCycle)
                continue;
            switch (((int16_t)(other->currentOpcode))) {
            case CycleOpcode_StartLinkedCycle:
                if (LinkedChairSharesPresetArea(cycle, other)) {
                    const CycleMoveObjPhase phase = other->moveObjPhase;
                    if (phase == 1 || phase == 2 || phase == 9 || phase == 10 || phase == 11 || phase == 12)
                        return true;
                }
                break;
            case CycleOpcode_RequestNearestDoorTransition:
            case CycleOpcode_DoorUse:
                if (LinkedChairBlockedByDoor(cycle, other))
                    return true;
                break;
            }
        } while ((entry = entry->nextDormantProgram) != nullptr);
    return false;
}

void WrapLinkedCycleEndTimes() {
    int32_t index;
    MobjEntry *entry;
    const int32_t day = 86400;
    for (index = 0, entry = g_MOBJ_pData; index < g_MOBJ_num_entries; ++index, ++entry) {
        MobjCycle *const cycle = entry->ctx;
        if (((int16_t)(cycle->currentOpcode)) == CycleOpcode_StartLinkedCycle && cycle->linkedCycleEndTime >= day)
            cycle->linkedCycleEndTime -= day;
    }
}
#endif

#endif
