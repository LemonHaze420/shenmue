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

static uint16_t LinkedChairAnimation(MobjCycle *cycle, bool entering, int32_t *facing) {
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

static void LinkedChairAdjustedPosition(MobjCycle *cycle, McirPosition *seat, int32_t entering, Vector3 *result, McirPresetName group, int16_t *animation, int32_t *facing) {
    Vector3 root;
    Vector3 position;
    uint16_t yaw;
    float sine;
    float cosine;
    (*animation) = LinkedChairAnimation(cycle, entering, facing);
    memset(&(root), 0, sizeof(root));
    if (!entering || !cycle->linkedCyclePaused) {
        const float frame = ((float)(MOTN_GetFrameCountFromAnimId(((uint16_t)(*animation))) - motnGetRootMotionEndMarker(((uint16_t)(*animation))))) - 1.0f;
        MOTN_ReadRootPositionAtFrame3D(((uint16_t)(*animation)), ((int32_t)(cycle->moveConfig->anchorGroupCode)), frame, &root);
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

static void SetLinkedChairSteering(MobjCycle *cycle, bool seated) {
    if (!seated) {
        if (cycle->steeringProfile == 1)
            cycle->steeringProfile = 2;
    } else if (cycle->steeringProfile == 2) {
        cycle->steeringProfile = 1;
    }
    RecomputeSteeringExtents(cycle);
}

float CalculateCyclePointDistance(const Vector3 *first, const Vector3 *second);
static bool LinkedChairAnchorClear(MobjCycle *cycle, const Vector3 *anchor) {
    Vector3 player;
    MobjEntry *entry;
    Vector3 *const position = &player;
    const uint32_t group = cycle->moveObjCommand[1];
    Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (ryo) {
        CHAR_GetPosition(ryo, position);
        if (cycle->areaID == g_areaIdCopy && CalculateCyclePointDistance(anchor, position) < cycle->steeringHalfWidth + g_fGlobalTurningRadius + 0.099999994f)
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

static bool LinkedChairStandBlocked(const MobjCycle *cycle) {
    MobjEntry *entry;
    MobjEntry *heads[4];
    size_t headIndex;
    heads[0] = g_SimSetHead;
    heads[1] = g_FarQueue;
    heads[2] = g_NearQueue;
    heads[3] = g_RunningPrograms;
    for (headIndex = 0; headIndex < 4; ++headIndex)
        for (entry = heads[headIndex]; entry; entry = entry->nextDormantProgram) {
            const MobjCycle *const other = entry->ctx;
            if (cycle->areaID != g_areaIdCopy || other->areaID != g_areaIdCopy || other->moveConfig->obj_id == cycle->moveConfig->obj_id ||
                cycle->currentOpcode != CycleOpcode_StartLinkedCycle)
                continue;
            if (other->currentOpcode == CycleOpcode_RequestNearestDoorTransition || other->currentOpcode == CycleOpcode_DoorUse) {
                if (cycle->areaID != SHEN_NAME4('D', '0', '0', '0') &&
                    (cycle->areaID != SHEN_NAME4('M', 'F', 'S', 'Y') || GetMcirPresetArea(cycle->moveObjCommand[1]) != SHEN_NAME4('M', 'T', 'E', 'K')))
                    return true;
            } else if (other->currentOpcode == CycleOpcode_StartLinkedCycle) {
                const uint32_t firstArea = GetMcirPresetArea(cycle->moveObjCommand[1]);
                const uint32_t secondArea = GetMcirPresetArea(other->moveObjCommand[1]);
                const CycleMoveObjPhase phase = other->moveObjPhase;
                if (firstArea != SHEN_NAME4('_', '_', '_', '_') && secondArea != SHEN_NAME4('_', '_', '_', '_') && firstArea == secondArea &&
                    (phase == 1 || phase == 2 || phase == 9 || phase == 10 || phase == 11 || phase == 12))
                    return true;
            }
        }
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

typedef struct {
    uint8_t b0;
    uint8_t b1;
    uint8_t b2;
    uint8_t bit7 : 1;
    uint8_t bits : 6;
    uint8_t bit0 : 1;
} CycleFlagBytes;

uint32_t ExecuteMoveObjState(MobjCycle *cycle, const Vector3 *player, int32_t time, int32_t active, int32_t skipBlend) {
    int32_t state;
    int32_t next;
    McirChairGroup *chairGroup;
    McirPosition *seat;
    int16_t animation;
    int32_t facing;
    uint32_t command[3];
    Vector3 adjusted;
    Vector2 offset;
    McirPresetName group;
    uint8_t *scenarioEnabled;
    const uint32_t **subcommand;
    group.value = cycle->moveObjCommand[1];
    scenarioEnabled = &cycle->linkedCycleScenarioEnabled;
    subcommand = &cycle->moveObjSubcommandPtr;
    ((CycleFlagBytes *)&cycle->flags)->bit7 = 0;
    switch (state = cycle->linkedCycleState) {
    case 0:
        break;
    case 0x21:
        if (!TickPathFollowMotion(cycle, active))
            state = 0;
        break;
    case 2:
        if (!active || MOTI_IsAnimationComplete(cycle->mot)) {
            state = 0;
        } else if ((cycle->moveObjPhase == 3 || cycle->moveObjPhase == 9) && cycle->areaID == g_areaIdCopy) {
            AddDynamicTurnVolume(&cycle->moveObjAnchorPos, 0, cycle->steeringHalfWidth, 0.0f, 0.0f);
            ((CycleFlagBytes *)&cycle->flags)->bit0 = 0;
        }
        break;
    case 7:
        if (cycle->mot) {
            if (time > ((int32_t)(cycle->steeringWaitFrames)) && MOTI_IsAnimationComplete(cycle->mot))
                state = 0;
        } else if (time > ((int32_t)(cycle->steeringWaitFrames))) {
            state = 0;
        }
        break;
    case 0x1a:
        if (!active || MOTI_IsAnimationComplete(cycle->mot))
            state = 0;
        break;
    case 0x27:
        RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
    case 0x10:
    case 0x11:
    case 0x2d:
    case 0x2e:
        state = 0;
        break;
    default:
        RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
        return 0;
    }
    if (state)
        return 1;
    if (cycle->moveObjPhase == 2) {
        if (!LinkedChairAnchorClear(cycle, &cycle->moveObjAnchorPos))
            return 1;
        if (cycle->areaID == g_areaIdCopy) {
            AddDynamicTurnVolume(&cycle->moveObjAnchorPos, 0, cycle->steeringHalfWidth, 0.0f, 0.0f);
            ((CycleFlagBytes *)&cycle->flags)->bit0 = 0;
        }
    } else if (cycle->moveObjPhase == 8) {
        if (!LinkedChairAnchorClear(cycle, &cycle->moveObjAnchorPos))
            return 1;
        if (LinkedChairStandBlocked(cycle))
            return 1;
        if (cycle->areaID == g_areaIdCopy) {
            AddDynamicTurnVolume(&cycle->moveObjAnchorPos, 0, cycle->steeringHalfWidth, 0.0f, 0.0f);
            ((CycleFlagBytes *)&cycle->flags)->bit0 = 0;
        }
    }
    switch (cycle->moveObjPhase) {
    case 0:
        next = 1;
        break;
    case 1:
        next = 2;
        break;
    case 2:
        next = 3;
        break;
    case 3:
        cycle->moveObjSubcommandIndex = 0;
        (*subcommand) = cycle->moveObjCommand + 5;
        cycle->pos = cycle->moveObjAnchorPos;
        if (cycle->obj)
            CHAR_SetWorldPosition(cycle->obj, &cycle->pos);
        next = 4;
        break;
    case 4:
    case 5:
    case 6:
        if (((int32_t)(cycle->moveObjSubcommandIndex)) < ((int32_t)(cycle->moveObjSubcommandCount)) - 1) {
            ++cycle->moveObjSubcommandIndex;
            next = cycle->moveObjPhase;
        } else if (cycle->moveObjPhase == 5) {
            cycle->moveObjSubcommandIndex = 0;
            (*subcommand) = cycle->moveObjCommand + 5;
            next = time > cycle->linkedCycleEndTime ? 6 : 5;
        } else if (cycle->moveObjPhase == 6) {
            next = 7;
        } else {
            cycle->moveObjSubcommandIndex = 0;
            (*subcommand) = cycle->moveObjCommand + 5;
            next = 5;
        }
        break;
    case 11:
        next = 12;
        break;
    case 12:
        return 0;
    case 7:
        next = 8;
        break;
    case 8:
        next = 9;
        break;
    case 9:
        next = 10;
        break;
    case 10:
        return 0;
    default:
        RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
        return 0;
    }
    cycle->moveObjPhase = ((CycleMoveObjPhase)(next));
    switch (next) {
    case 1:
        *scenarioEnabled = 0;
        SetLinkedChairSteering(cycle, false);
        chairGroup = FindMcirChairGroup(g_mcirCharacterGroups, group);
        if (!chairGroup) {
            cycle->linkedCycleState = 0;
            cycle->moveObjPhase = CycleMoveObjPhase_Finished;
            return 1;
        }
        seat = FindMcirOccupiedPosition(SHEN_NAME_VALUE(cycle->moveConfig->obj_id), chairGroup);
        if (!seat) {
            cycle->linkedCycleState = 0;
            cycle->moveObjPhase = CycleMoveObjPhase_Finished;
            return 1;
        }
        cycle->moveObjBaseYaw = seat->yaw;
        LinkedChairAdjustedPosition(cycle, seat, 1, &adjusted, group, &animation, &facing);
        GetMcirRigOffset(((int32_t)(cycle->moveConfig->anchorGroupCode)), &offset, group);
        cycle->moveObjAnchorPos.x = SHEN_FMA(CalculateFixedCosine(seat->yaw), offset.x, SHEN_FMA(CalculateFixedSine(seat->yaw), offset.y, seat->position.x));
        cycle->moveObjAnchorPos.y = seat->position.y;
        cycle->moveObjAnchorPos.z = SHEN_FMA(CalculateFixedCosine(seat->yaw), offset.y, seat->position.z) - offset.x * CalculateFixedSine(seat->yaw);
        cycle->linkedCycleState = 0x21;
        command[0] = 0x21;
        command[1] = ((uint32_t)(seat->approachCount));
        command[2] = ((uint32_t)(seat->approach));
        seat->approach[seat->approachCount - 1] = adjusted;
        if (!cycle->linkedCyclePaused) {
            *scenarioEnabled = 1;
            InitPathFollowMotion(cycle, command, active);
        } else {
            cycle->linkedCycleState = 0;
        }
        break;
    case 2:
        *scenarioEnabled = 0;
        SetLinkedChairSteering(cycle, false);
        cycle->linkedCycleState = 0;
        if (!cycle->linkedCyclePaused)
            cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
        break;
    case 3:
        *scenarioEnabled = 0;
        SetLinkedChairSteering(cycle, false);
        chairGroup = FindMcirChairGroup(g_mcirCharacterGroups, group);
        seat = FindMcirOccupiedPosition(SHEN_NAME_VALUE(cycle->moveConfig->obj_id), chairGroup);
        LinkedChairAdjustedPosition(cycle, seat, 1, &adjusted, group, &animation, &facing);
        cycle->pos = adjusted;
        if (cycle->obj)
            CHAR_SetWorldPosition(cycle->obj, &cycle->pos);
        cycle->moveTargetYaw = ((int16_t)(cycle->moveObjBaseYaw));
        cycle->desiredPathYaw = ((int16_t)(cycle->moveObjBaseYaw));
        cycle->linkedCycleState = 2;
        if (!cycle->linkedCyclePaused)
            ApplyActiveAnimAndMotionVariant(cycle, animation, !facing);
        else
            cycle->linkedCycleState = 0;
        break;
    case 4:
    case 5:
    case 6: {
        uint32_t op;
        SetLinkedChairSteering(cycle, true);
        cycle->linkedCycleState = 0;
        op = (*subcommand)[0];
        switch (op) {
        case 2:
            if (cycle->moveObjPhase == 5) {
                *scenarioEnabled = 0;
                cycle->linkedCycleState = op;
                ApplyActiveAnimAndMotionVariant(cycle, (*subcommand)[1], 0);
            }
            (*subcommand) += 2;
            break;
        case 0x1a:
            if (cycle->moveObjPhase == 5) {
                *scenarioEnabled = 1;
                cycle->linkedCycleState = op;
                ApplyAnimationStateCommand(cycle, (*subcommand));
            }
            (*subcommand) += 4;
            break;
        case 7:
            if (cycle->moveObjPhase == 5) {
                cycle->linkedCycleState = op;
                cycle->steeringWaitFrames = ((uint32_t)(time)) + (*subcommand)[1];
            }
            (*subcommand) += 2;
            return 1;
        case 0x10:
            if (cycle->moveObjPhase == 5) {
                cycle->linkedCycleState = op;
                QueueObjectInteraction_MobjCycle(cycle, (*subcommand));
            }
            (*subcommand) += 12;
            break;
        case 0x11:
            if (cycle->moveObjPhase == 5) {
                cycle->linkedCycleState = op;
                RemoveObjectInteraction(cycle, (*subcommand)[1]);
            }
            (*subcommand) += 2;
            break;
        case 0x2d:
            if (cycle->moveObjPhase == 4) {
                cycle->linkedCycleState = op;
                QueueObjectInteraction_MobjCycle(cycle, (*subcommand));
            }
            (*subcommand) += 12;
            break;
        case 0x2e:
            if (cycle->moveObjPhase == 6) {
                cycle->linkedCycleState = op;
                RemoveObjectInteraction(cycle, (*subcommand)[1]);
            }
            (*subcommand) += 2;
            break;
        case 0x27:
        default:
            *scenarioEnabled = 0;
            RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
            cycle->moveObjPhase = CycleMoveObjPhase_EndSubcommands;
            return 1;
        }
        break;
    }
    case 7:
        *scenarioEnabled = 0;
        SetLinkedChairSteering(cycle, true);
        break;
    case 8:
        *scenarioEnabled = 0;
        SetLinkedChairSteering(cycle, true);
        chairGroup = FindMcirChairGroup(g_mcirCharacterGroups, group);
        seat = FindMcirOccupiedPosition(SHEN_NAME_VALUE(cycle->moveConfig->obj_id), chairGroup);
        LinkedChairAdjustedPosition(cycle, seat, 0, &adjusted, group, &animation, &facing);
        cycle->moveObjAnchorPos = adjusted;
        cycle->linkedCycleState = 0;
        break;
    case 9:
        *scenarioEnabled = 0;
        SetLinkedChairSteering(cycle, false);
        animation = LinkedChairAnimation(cycle, false, &facing);
        cycle->moveTargetYaw = ((int16_t)(cycle->moveObjBaseYaw));
        cycle->desiredPathYaw = ((int16_t)(cycle->moveObjBaseYaw));
        cycle->linkedCycleState = 2;
        ApplyActiveAnimAndMotionVariant(cycle, animation, !facing);
        break;
    case 10:
        *scenarioEnabled = 1;
        SetLinkedChairSteering(cycle, false);
        chairGroup = FindMcirChairGroup(g_mcirCharacterGroups, group);
        seat = FindMcirOccupiedPosition(SHEN_NAME_VALUE(cycle->moveConfig->obj_id), chairGroup);
        LinkedChairAdjustedPosition(cycle, seat, 0, &adjusted, group, &animation, &facing);
        cycle->pos = adjusted;
        SHEN_NAME_VALUE(seat->occupant) = 0;
        cycle->linkedCycleState = 0x21;
        command[0] = 0x21;
        command[1] = ((uint32_t)(seat->returnCount));
        command[2] = ((uint32_t)(seat->returnPath));
        InitPathFollowMotion(cycle, command, active);
        break;
    case 12:
        *scenarioEnabled = 1;
        SetLinkedChairSteering(cycle, false);
        chairGroup = FindMcirChairGroup(g_mcirCharacterGroups, group);
        if (!chairGroup)
            return 0;
        cycle->linkedCycleState = 0x21;
        command[0] = 0x21;
        command[1] = ((uint32_t)(chairGroup->returnCount));
        command[2] = ((uint32_t)(chairGroup->returnPath));
        InitPathFollowMotion(cycle, command, active);
        break;
    default:
        *scenarioEnabled = 0;
        SetLinkedChairSteering(cycle, false);
        RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
        return 0;
    }
    return 1;
}
#endif

#endif
