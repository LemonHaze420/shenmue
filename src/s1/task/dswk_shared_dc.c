#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/dswk_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/model_loader_dc.h"
#include <string.h>
#if SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/map_frustum_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/scen/vm_dc.h"
#include "s1/initialization_dc.h"
#include "s1/collision_dc.h"
#include "s1/player_stats_dc.h"
#include <mathf.h>
#endif

Task *g_doorSystemTask = nullptr;
#if SHENMUE_IS_S1
int32_t g_dswk_tickTime = 0;
#endif

#if SHENMUE_IS_S1

void DSWK_GetSettingsFlags(ScenarioContext *context, void *param) {
    SCEN_WriteAccumulatorWord(context, GetAreaJumpEnabled());
}

#if SHENMUE_IS_S1
void DSWK_NoOp_0() {
}
#endif

int32_t DSWK_RequestDoor(DSWK_t *work, uint32_t actorId, int32_t door, int32_t variant, int32_t *candidate) {
    *candidate = -1;
    if (door >= 0) {
        int32_t index;
        for (index = 0; index < work->candidateCount; ++index) {
            *candidate = index;
            if (work->candDoorEntryIndices[index] == door) {
                if (work->doorTaskStateBySlot[index] != 1)
                    return DSWK_REQ_NOT_READY;
                if (work->doorEntries[door].flags & DSWK_4)
                    return DSWK_REQ_COMPLETE;
                work->doorTaskStateBySlot[index] = 5;
                SHEN_NAME_VALUE(work->owner_actor_by_slot[index]) = actorId;
                work->motion_variant_row_by_slot[index] = variant;
                return DSWK_REQ_ACTIVE;
            }
        }
    }
    return DSWK_REQ_FAILED;
}

int32_t DSWK_GetRequestState(int32_t index) {
    DSWK_t *work;
    int16_t offset;
    int32_t result;
    if (!g_doorSystemTask)
        return DSWK_REQ_FAILED;
    work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    offset = ((int16_t)(((int16_t)(index)) * sizeof(DSWKRequestSlot)));

    switch (((DSWKRequestSlot *)(((SHEN_BYTE *)(work->requestSlots)) + offset))->state) {
    case DSWK_REQ_NOT_READY:
        result = DSWK_REQ_NOT_READY;
        break;
    case DSWK_REQ_FAILED:
    default:
        result = DSWK_REQ_FAILED;
        break;
    case DSWK_REQ_COMPLETE:
        result = DSWK_REQ_COMPLETE;
        break;
    case DSWK_REQ_ACTIVE:
        result = DSWK_REQ_ACTIVE;
        break;
    case DSWK_REQ_PENDING:
        result = DSWK_REQ_PENDING;
        break;
    }
    ((DSWKRequestSlot *)(((SHEN_BYTE *)(work->requestSlots)) + offset))->releaseDelayFrames = 0;
    return result;
}

DSWKDoorEntry *g_doorSelectedEntry = nullptr;
DSWK_t *g_doorSelectedWork = nullptr;
const Vector3 *g_doorSelectedPosition = nullptr;
float g_doorSelectedMetric = 0.0f;

#endif

#if SHENMUE_IS_S1

void DSWK_BindTablesAndInitState(ScenarioContext *context, void *rawParams) {
    DSWK_t *work;
    int32_t rangeIndex;
    const DoorSystemInitParams *params;
    const int32_t *lookupKey;
    params = ((const DoorSystemInitParams *)(rawParams));
    HLib_ResumeTask(g_doorSystemTask);
    work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    lookupKey = &params->actorLookupKey;
    work->doorEntries = ((DSWKDoorEntry *)(params->doorEntriesOff));
    work->door_id_lut = ((int32_t *)(params->doorIdLookupChainsOff));
    work->res_name_tbl = ((DoorResourceDescriptor *)(params->resourceNameTableOff));
    work->map_object_records = ((MapObjectRecord *)(params->mapObjectRecordsOff));
    work->interactionState = ((DoorSlotState *)(params->systemStateOff));
    work->doorTaskStateBySlot = ((int32_t *)(params->slotStatesOff));
    work->candDoorEntryIndices = ((int32_t *)(params->candidateDoorEntryIndicesOff));
    work->owner_actor_by_slot = ((shen_name *)(params->ownerActorArrayOff));
    work->motion_variant_row_by_slot = ((int32_t *)(params->progressArrayOff));
    work->mot_selectors = ((DoorMotionSelectorBlock *)(params->auxTable0Off));
    work->mot_descs = ((ScnDoorMotionDescriptor *)(params->auxTable1Off));
    work->door_actors_by_slot = ((shen_name *)(params->doorActorHandlesOff));
    work->actor = SCEN_FindCharacterByFunctionId(context, *lookupKey);
    work->lookup_key = *lookupKey;
    work->state = DSWK_TASK_IDLE;
    work->metric_cur = 0;
    work->maxCandidates = params->maxCandidates;
    work->numEntries = 0;
    work->candidateCount = 0;
    DSWK_ResetEntries(work);
    DSWK_ResetCandidates(work);
    for (rangeIndex = 0; rangeIndex < (int32_t)(sizeof(work->requestSlots) / sizeof((work->requestSlots)[0])); ++rangeIndex) {
        work->requestSlots[rangeIndex].requestedDoorEntryIndex = 0;
        work->requestSlots[rangeIndex].requesterActorId = 0;
        work->requestSlots[rangeIndex].candidateSlotIndex = -1;
        work->requestSlots[rangeIndex].state = DSWK_REQ_FREE;
        work->requestSlots[rangeIndex].requestedMotionVariantRow = 0;
        work->requestSlots[rangeIndex].releaseDelayFrames = 5;
    }
}

void DSWK_RebindDoorSystemTables(ScenarioContext *context, void *rawParams) {
    const uint32_t *params;
    DSWK_t *work;
    if (!g_doorSystemTask)
        return;
    params = ((const uint32_t *)(rawParams));
    work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    work->doorEntries = ((DSWKDoorEntry *)(params[0]));
    work->door_id_lut = ((int32_t *)(params[1]));
    work->res_name_tbl = ((DoorResourceDescriptor *)(params[2]));
    work->map_object_records = ((MapObjectRecord *)(params[3]));
    work->state = DSWK_TASK_IDLE;
    work->metric_cur = 0;
    work->maxCandidates = ((int32_t)(params[4]));
    work->numEntries = 0;
    work->candidateCount = 0;
    DSWK_ResetEntries(work);
    DSWK_ResetCandidates(work);
}

void DSWK_DoorUtils(ScenarioContext *context, void *rawParams) {
    DSWK_t *work;
    const DoorSupportCommandParams *const params = ((const DoorSupportCommandParams *)(rawParams));
    const int32_t *int4;
    const int32_t *int8;
    const int32_t *intC;
    if (!g_doorSystemTask)
        return;
    work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    int4 = &params->int4;
    int8 = &params->int8;
    intC = &params->intC;
    switch (params->command) {
    case DOOR_CMD_ALLOC_ENTRY_SLOT:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(DSWK_BeginDoorRequest(((uint32_t)(*int4)), *int8))));
        return;
    case DOOR_CMD_FIND_CLOSEST_ELEMENT:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(DSWK_BeginNearestDoorRequest(((uint32_t)(*int4)), ((const Vector3 *)(*int8)), *intC))));
        return;
    case DOOR_CMD_FIND_CLOSEST_POINT:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(DSWK_FindNearestCandidate(work, ((const Vector3 *)(*int4))))));
        return;
    case DOOR_CMD_PRIME:
    case DOOR_CMD_SET_AND_UPDATE:
        work->state = ((DSWKTaskState)(params->command));
        return;
    case DOOR_CMD_FIND_MAP_ENTRY:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(DSWK_FindMapObject(work, *int4, *int8))));
        return;
    case DOOR_CMD_FIND_BEST_DOOR_CAND:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(DSWK_FindBestCandidate(work, *((const float *)(int4))))));
        return;
    case DOOR_CMD_FIND_CLOSEST_ELEMENT_ANGLE:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(DSWK_ResolveNearestApproach(((Vector3 *)(*int4)), ((int32_t *)(*int8))))));
        return;
    case DOOR_CMD_TEST_LINE_INTERSECTION:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(DSWK_QueryDoorLine(((const Vector3 *)(*int4)), ((const Vector3 *)(*int8))))));
        return;
    case DOOR_CMD_TIMER_START:
        g_dswk_tickTime = ((int32_t)(*((volatile uint32_t *)(kTimerCounterRegister))));
        return;
    case DOOR_CMD_TIMER_GET_DELTA_SCALED:
        g_dswk_tickTime = ((int32_t)(((uint32_t)(g_dswk_tickTime)) - *((volatile uint32_t *)(kTimerCounterRegister))));
        SCEN_WriteAccumulatorFloat(context, ((float)(g_dswk_tickTime)) / 12.5f);
        return;
    case DOOR_CMD_SET_IDLE:
        work->state = DSWK_TASK_IDLE;
        return;
    case DOOR_CMD_POLL_REQUESTS:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(DSWK_GetRequestState(*int4))));
        return;
    case DOOR_CMD_CALC_VECTOR_FROM_ANGLE:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(DSWK_ComputeDoorApproachPose(*int4, ((Vector3 *)(*int8)), ((int32_t *)(*intC))))));
        return;
    default:
        return;
    }
}

#endif

int32_t DSWK_FindNearestCandidate(const DSWK_t *work, const Vector3 *position) {
    int32_t index;
    int32_t selected = -1;
    float nearest = 99999.0f;
    for (index = 0; index < work->candidateCount; ++index) {
        const int32_t door = work->candDoorEntryIndices[index];
        if (door != -1) {
            const int32_t mapIndex = DSWK_FindMapObject(work, door, 2);
            const float distance = CalculateDistanceSquaredBetweenPoints(&work->map_object_records[mapIndex].pos, position);
            if (nearest > distance) {
                selected = index;
                nearest = distance;
            }
        }
    }
    return selected;
}

#if SHENMUE_IS_S1

int32_t DSWK_BeginDoorRequest(uint32_t actorId, int32_t door) {
    DSWK_t *work;
    int32_t index;
    if (!g_doorSystemTask)
        return -1;
    work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    index = DSWK_FindFreeRequest(work);
    if (index == -1)
        return -1;
    work->requestSlots[index].requestedDoorEntryIndex = door;
    work->requestSlots[index].requesterActorId = ((int32_t)(actorId));
    work->requestSlots[index].state = DSWK_REQ_PENDING;
    work->requestSlots[index].releaseDelayFrames = 5;
    work->requestSlots[index].requestedMotionVariantRow = 0;
    return index;
}

int32_t DSWK_FindCandidateByDoorEntry(const DSWK_t *work, int32_t door);

int32_t DSWK_ResolveNearestApproach(Vector3 *position, int32_t *yaw) {
    DSWK_t *work;
    int32_t candidate;
    if (!g_doorSystemTask)
        return 0;
    work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    if (!work)
        return 0;
    candidate = DSWK_FindCandidateByDoorEntry(work, DSWK_FindNearestDoorEntry(work, position));
    if (candidate == -1)
        return 0;
    if (DSWK_ComputeCandidateApproachPose(work, candidate, position, yaw))
        return 1;
    return 0;
}

int32_t DSWK_ComputeCandidateApproachPose(DSWK_t *work, int32_t candidate, Vector3 *position, int32_t *yaw) {
    int32_t map;
    MapObjectRecord *record;
    Vector3 output;
    float depth;
    int32_t result;
    if (!g_doorSystemTask)
        return 0;
    if (!work)
        work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    if (!work)
        return 0;
    if (candidate >= 0 && candidate <= work->numEntries) {
        const int32_t *entries = work->candDoorEntryIndices;
        map = DSWK_FindMapObject(work, entries[candidate], 2);
        record = &(work->map_object_records[map]);
        depth = DSWK_ResolveApproachPointAndSide(record, &work->res_name_tbl[record->resourceIndex], position, &output);
        if (0.0f > depth) {
            *yaw = record->yawFixed16 + 0x8000;
            result = 1;
        } else {
            *yaw = record->yawFixed16;
            result = -1;
        }
        position->x = output.x;
        position->y = output.y;
        position->z = output.z;
    } else {
        result = 0;
        position->x = 0.0f;
        position->y = 0.0f;
        position->z = 0.0f;
        *yaw = result;
    }
    return result;
}

int32_t DSWK_ComputeDoorApproachPose(int32_t candidate, Vector3 *position, int32_t *yaw) {
    const int32_t result = DSWK_ComputeCandidateApproachPose(nullptr, candidate, position, yaw);
    if (result) {
        position->x = SHEN_FMA(0.39999998f, SinFixed(*yaw), position->x);
        position->z = SHEN_FMA(0.39999998f, CosFixed(*yaw), position->z);
    }
    return result;
}

void DSWK_ProcessRequests(DSWK_t *work) {
    int32_t index;
    for (index = 0; index < 16; ++index) {
        switch (work->requestSlots[index].state) {
        case DSWK_REQ_FREE:
            break;
        case DSWK_REQ_PENDING: {
            int32_t candidate;
            work->requestSlots[index].state = ((DSWKDoorRequestState)(DSWK_RequestDoor(work, ((uint32_t)(work->requestSlots[index].requesterActorId)),
                work->requestSlots[index].requestedDoorEntryIndex, work->requestSlots[index].requestedMotionVariantRow, &candidate)));
            work->requestSlots[index].candidateSlotIndex = candidate;
            break;
        }
        case DSWK_REQ_NOT_READY:
        case DSWK_REQ_FAILED:
        case DSWK_REQ_COMPLETE:
            if (work->requestSlots[index].releaseDelayFrames <= 0) {
                work->requestSlots[index].state = DSWK_REQ_FREE;
                work->requestSlots[index].releaseDelayFrames = 5;
            } else {
                if (!CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask,
                        ((uint32_t)(work->requestSlots[index].requesterActorId))))
                    work->requestSlots[index].releaseDelayFrames = 0;
            }
            break;
        case DSWK_REQ_ACTIVE: {
            const int32_t candidate = work->requestSlots[index].candidateSlotIndex;
            const uint32_t requester = ((uint32_t)(work->requestSlots[index].requesterActorId));
            const uint32_t owner = SHEN_NAME_VALUE(work->owner_actor_by_slot[candidate]);
            if (!owner)
                work->requestSlots[index].state = DSWK_REQ_COMPLETE;
            else if (owner != requester)
                work->requestSlots[index].state = DSWK_REQ_FAILED;
            break;
        }
        }
    }
}

int32_t DSWK_FindFreeRequest(const DSWK_t *work) {
    int32_t index;
    for (index = 0; index < 16; ++index)
        if (work->requestSlots[index].state == DSWK_REQ_FREE)
            return index;
    return -1;
}

void DoorSystemTask_Main(TaskData *taskData) {
    DSWK_t *work;
    Character *actor;
    int32_t cameraYaw;
    Vector3 target;
    Vector3 eye;
    Vector3 actorPosition;
    int32_t initialize;
    if (!g_doorSystemTask)
        return;
    work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    if (work->state == DSWK_TASK_PRIME_CANDIDATES) {
        actor = work->actor;
        CHAR_GetPosition(actor, &actorPosition);
        CAME_GetEyePosition(&eye);
        eye.y = actorPosition.y;
        CAME_GetTargetPosition(&target);
        cameraYaw = Shenmue_Atan2NegatedFixed(target.x - eye.x, target.z - eye.z);
        DSWK_UpdateEntryMetrics(work, &actorPosition, &eye, cameraYaw, MOTM_GetWorldYaw(actor), 1);
        DSWK_InsertCandidates(work);
        work->state = DSWK_TASK_ACTIVE_UPDATE;
        CAME_GetAuthorGameState();
    } else if (work->state == DSWK_TASK_ACTIVE_UPDATE) {
        actor = work->actor;
        CHAR_GetPosition(actor, &actorPosition);
        CAME_GetEyePosition(&eye);
        eye.y = actorPosition.y;
        CAME_GetTargetPosition(&target);
        cameraYaw = Shenmue_Atan2NegatedFixed(target.x - eye.x, target.z - eye.z);
        initialize = 0;
        if (((uintptr_t)(&cameraYaw)) != ((uintptr_t)(CAME_GetAuthorGameState()))) {
            CAME_GetAuthorGameState();
            initialize = 1;
        }
        DSWK_UpdateEntryMetrics(work, &actorPosition, &eye, cameraYaw, MOTM_GetWorldYaw(actor), initialize);
        DSWK_ResetCandidates(work);
        DSWK_InsertCandidates(work);
        DSWK_PublishCandidates(work);
        DSWK_ProcessRequests(work);
    }
}

#endif

void DSWK_ResetEntries(DSWK_t *work) {
    DSWKDoorEntry *entry = work->doorEntries;
    int32_t count = 0;
    while (entry->slot != -1) {
        entry->flags = ((DoorEntryFlags)(0));
        entry->coarse_metric = 0.0f;
        entry->selection_metric = 0.0f;
        entry->view_ang_delta = 0;
#if SHENMUE_IS_S1
        entry->group = 0;
        entry->global1 = 0xffffffffU;
        entry->global2 = 0xffffffffU;
        entry->global3 = 0xffffffffU;
        entry->sndCommandId = 0xffffffffU;
        entry->global5 = 0xffffffffU;
        entry->global6 = 0xffffffffU;
        MAPCTRL_SetCollisionMaskBit(entry->ctrl_mask_pair & 0xffffU, 1);
        MAPCTRL_SetCollisionMaskBit(((uint16_t)(((int32_t)(entry->ctrl_mask_pair)) >> 16)), 1);
#endif
        ++entry;
        ++count;
    }
    work->numEntries = count;
    if (count < work->maxCandidates)
        work->maxCandidates = count;
    work->candidateCount = 10;
    if (count < 10)
        work->candidateCount = count;
}

void DSWK_ResetCandidates(DSWK_t *work) 
#if SHENMUE_IS_S1
{
    DSWKCandidateSlot *pDVar1;
    int iVar2;
    iVar2 = 0;
    pDVar1 = work->slots;
    do {
        pDVar1->doorEntryIndex = -1;
        pDVar1->coarseMetric = 9999999.0;
        pDVar1->selectionMetric = 9999999.0;
        pDVar1->viewAngleDelta = 0;
        iVar2 = iVar2 + 2;
        pDVar1->retainedThisFrame = 0;
        pDVar1[1].doorEntryIndex = -1;
        pDVar1[1].coarseMetric = 9999999.0;
        pDVar1[1].selectionMetric = 9999999.0;
        pDVar1[1].viewAngleDelta = 0;
        pDVar1[1].retainedThisFrame = 0;
        pDVar1 = pDVar1 + 2;
    } while (iVar2 < 10);
}
#else
{
    int32_t rangeIndex;
    for (rangeIndex = 0; rangeIndex < (int32_t)(sizeof(work->slots) / sizeof((work->slots)[0])); ++rangeIndex) {
        DSWKCandidateSlot *slot = &((work->slots)[rangeIndex]);
        slot->doorEntryIndex = -1;
        slot->updatedAt = -1;
        slot->coarseMetric = kDoorEmptyMetric;
        slot->selectionMetric = kDoorEmptyMetric;
        slot->viewAngleDelta = 0;
        slot->retainedThisFrame = 0;
    }
}
#endif

#if SHENMUE_IS_S1

void DSWK_UpdateEntryMetrics(DSWK_t *work, const Vector3 *actor, const Vector3 *eye, int32_t cameraYaw, int32_t actorYaw, int32_t initialize) {
    DSWKDoorEntry *entry;
    int32_t numEntries;
    int32_t updateCount;
    int32_t entryIndex;
    int32_t updated;
    DSWKDoorEntry *const entries = work->doorEntries;
    MapObjectRecord *const records = work->map_object_records;
    DoorResourceDescriptor *const resources = work->res_name_tbl;
    int32_t *const lut = work->door_id_lut;
    switch (initialize) {
    case 0:
        entryIndex = work->metric_cur;
        updateCount = work->maxCandidates;
        break;
    case 1:
        entryIndex = 0;
        updateCount = work->numEntries;
        break;
    }
    numEntries = work->numEntries;
    entry = &entries[entryIndex];
    for (updated = 0; updated < updateCount; ++updated, ++entryIndex, ++entry) {
        int32_t *chain;
        if (entryIndex >= numEntries) {
            entry = entries;
            entryIndex = 0;
        }
        chain = lut + entry->slot;
        while (*chain != -1) {
            DoorResourceDescriptor *resource;
            Vector3 approach;
            int32_t delta;
            float degrees;
            float facing;
            float facingWeight;
            float divisor;
            const MapObjectRecord *record = &records[*chain];
            if (record->kind != 2) {
                ++chain;
                continue;
            }
            resource = &resources[record->resourceIndex];
            DSWK_ComputeApproachPoint(record, resource, &approach);
            if (!MT5_TestPrimaryClipSphere(&approach, 2.5f)) {
                entry->coarse_metric = 99999.9f;
                entry->selection_metric = 99999.9f;
                break;
            }
            if (!COLS_TestWorldOcclusionSphere(&approach, 2.5f)) {
                entry->coarse_metric = 99999.0f;
                entry->selection_metric = 99999.0f;
                break;
            }
            delta = ((int16_t)(cameraYaw - Shenmue_Atan2NegatedFixed(approach.x - eye->x, approach.z - eye->z)));
            if (delta < 0)
                delta = -delta;
            entry->view_ang_delta = delta;
            degrees = ((float)(((uint16_t)(delta)))) / 182.04444f;
            if (degrees < 45.0f)
                degrees = 1.0f;
            else
                degrees = (degrees / 45.0f) * 20.0f;
            entry->coarse_metric = CalculateDistanceSquaredBetweenPoints(&approach, eye) * degrees;
            DSWK_ComputeApproachForMetric(record, resource, actor, &approach);
            delta = ((int16_t)(((int16_t)(actorYaw)) - Shenmue_Atan2NegatedFixed(approach.x - actor->x, approach.z - actor->z)));
            if (delta < 0)
                delta = -delta;
            facing = CosFixed(delta);
            facingWeight = facing < 0.0f ? -(facing * 0.29999999f) : facing;
            divisor = SHEN_FMA(0.55f, facingWeight, 0.45f);
            entry->selection_metric = CalculateDistanceSquaredBetweenPoints(&approach, actor) / (divisor * divisor);
            break;
        }
    }
    if (initialize == 0)
        work->metric_cur = entryIndex;
}

int32_t DSWK_ComputeApproachPoint(const MapObjectRecord *record, const DoorResourceDescriptor *resource, Vector3 *output) {
    int32_t dynamic = 0;
    int32_t yaw;
    float side;
    float zOffset = 0.0f;
    switch (resource->behaviorId) {
    case DSWK_DOOR_BEHAVIOR_NONE:
        break;
    case DSWK_DOOR_BEHAVIOR_SWING_PAIR_SELECTABLE_SINGLE_LEAF:
    case DSWK_DOOR_BEHAVIOR_SWING_PAIR_SINGLE_LEAF_ALT:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_A_SELECTABLE:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_A_SPECIAL:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_AUTOMATIC:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_B_SELECTABLE:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_C_SELECTABLE_SINGLE_LEAF:
    case DSWK_DOOR_BEHAVIOR_SWING_PAIR_BOTH_LEAVES_SIMULTANEOUS:
    case DSWK_DOOR_BEHAVIOR_SPECIAL_SUBTYPE_1D:
        side = 0.0f;
        dynamic = 1;
        break;
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_A_HANDLE_RIGHT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_B_HANDLE_RIGHT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_C_HANDLE_RIGHT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_D_RIGHT:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_A_LEAF_A_ONLY:
    case DSWK_DOOR_BEHAVIOR_SINGLE_AUTOMATIC:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_B_LEAF_A_ONLY:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_C_LEAF_A_ONLY:
    case DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_A_DIR_C000:
    case DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_B_DIR_C000:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_A_ALT_RIGHT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_B_ALT_RIGHT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_C_ALT_RIGHT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_AP_RIGHT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_AP_LEFT:
        side = 0.45f;
        break;
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_A_HANDLE_LEFT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_B_HANDLE_LEFT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_C_HANDLE_LEFT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_D_LEFT:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_A_LEAF_B_ONLY:
    case DSWK_DOOR_BEHAVIOR_SINGLE_AUTOMATIC_ALT:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_B_LEAF_B_ONLY:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_C_LEAF_B_ONLY:
    case DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_A_DIR_4000:
    case DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_B_DIR_4000:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_A_ALT_LEFT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_B_ALT_LEFT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_C_ALT_LEFT:
        side = -0.45f;
        break;
    }
    if (!dynamic) {
        yaw = record->yawFixed16;
        zOffset = side * SinFixed(yaw);
        side = side * CosFixed(yaw);
    }
    output->x = record->pos.x + side;
    output->y = record->pos.y;
    output->z = record->pos.z - zOffset;
    return dynamic;
}

float DSWK_ResolveApproachPointAndSide(const MapObjectRecord *record, const DoorResourceDescriptor *resource, const Vector3 *source, Vector3 *output) {
    const int32_t negativeYaw = ((int16_t)(~record->yawFixed16 + 1));
    if (DSWK_ComputeApproachPoint(record, resource, output)) {
        float dz;
        float dx;
        float sine;
        float lateral;
        int32_t yaw;
        dz = source->z - record->pos.z;
        sine = SinFixed(negativeYaw);
        dx = source->x - record->pos.x;
        if (0.0f > SHEN_FMA(dz, sine, dx * CosFixed(negativeYaw)))
            lateral = -0.45f;
        else
            lateral = 0.45f;
        yaw = record->yawFixed16;
        output->x = SHEN_FMA(lateral, CosFixed(yaw), output->x);
        output->z -= lateral * SinFixed(yaw);
    }
    {
        float depth = source->z - record->pos.z;
        float offset;
        depth *= CosFixed(negativeYaw);
        offset = source->x - record->pos.x;
        return depth - offset * SinFixed(negativeYaw);
    }
}

void DSWK_ComputeApproachForMetric(const MapObjectRecord *record, const DoorResourceDescriptor *resource, const Vector3 *source, Vector3 *output) {
    const float side = DSWK_ResolveApproachPointAndSide(record, resource, source, output) < 0.0f ? -0.39999998f : 0.39999998f;
    const int32_t yaw = record->yawFixed16;
    output->x = SHEN_FMA(side, SinFixed(yaw), output->x);
    output->z = SHEN_FMA(side, CosFixed(yaw), output->z);
}

#if SHENMUE_IS_S1
void DSWK_ResetCandidates_Wrapper(DSWK_t *work) {
    DSWK_ResetCandidates(work);
}
#endif

void DSWK_PublishCandidates(DSWK_t *work) {
    int32_t index;
    int32_t assigned;
    int32_t candidateOffset;
    int32_t processed;
    const int32_t count = work->candidateCount;
    DSWKCandidateSlot *slots = work->slots;
    int32_t *states = work->doorTaskStateBySlot;
    int32_t *assignedEntries;
    shen_name *actors;
    for (index = 0; index < count; ++index) {
        slots[index].retainedThisFrame = 0;
        if (states[index] <= 2)
            states[index] = 0;
    }
    assignedEntries = work->candDoorEntryIndices;
    states = work->doorTaskStateBySlot;
    for (assigned = 0; assigned < count; ++assigned) {
        int32_t index;
        if (assignedEntries[assigned] == -1)
            continue;
        for (index = 0; index < count; ++index) {
            if (slots[index].doorEntryIndex == assignedEntries[assigned]) {
                if (states[assigned] <= 2)
                    states[assigned] = 1;
                slots[index].retainedThisFrame = 1;
                break;
            }
        }
    }
    candidateOffset = ((uint8_t)((count + 255) * sizeof(DSWKCandidateSlot)));
    for (processed = 0; processed < count; ++processed, candidateOffset -= sizeof(DSWKCandidateSlot)) {
        int32_t slot;
        const DSWKCandidateSlot *candidate = ((const DSWKCandidateSlot *)(((const SHEN_BYTE *)(work->slots)) + candidateOffset));
        if (candidate->retainedThisFrame == 1)
            continue;
        states = work->doorTaskStateBySlot;
        assignedEntries = work->candDoorEntryIndices;
        actors = work->door_actors_by_slot;
        for (slot = 0; slot < count; ++slot, ++assignedEntries, ++states, ++actors) {
            Character *character;
            int32_t mapIndex;
            const MapControlData *map;
            if (*states >= 1)
                continue;
            *assignedEntries = candidate->doorEntryIndex;
            mapIndex = DSWK_FindMapObject(work, candidate->doorEntryIndex, 2);
            character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME_VALUE(*actors));
            if (mapIndex != -1) {
                const char *modelName;
                MapObjectRecord *record;
                Vector3i rotation = {0, 0, 0};
                Vector3 position;
                DoorResourceDescriptor *resource;
                DSWKDoorEntry *entry;
                record = &(work->map_object_records[mapIndex]);
                position = record->pos;
                CHAR_SetLocalPosition(character, &position);
                CHAR_SetDisplacementHandled(character, 1);
                rotation.y = record->yawFixed16;
                CHAR_SetLocalRotation(character, &rotation);
                position = record->scale;
                CHAR_SetScale(character, &position);
                resource = &(work->res_name_tbl[record->resourceIndex]);
                modelName = ((const char *)(((uintptr_t)(SCEN_GetStartedScenarioInfo())) + ((uint32_t)(resource->modelNameOff))));
                if (!modelName) {
                    IMGM_Release(character);
            } else {
                map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                IMGM_Create(character, map->modelLoaderTask, modelName, 0);
            }
            if (character->model)
                hmdlNormalizeNodeCommandHeaders(((Mt5Object *)(character->model)));
            CHAR_SetMotionFlags(character, 3, 1);
            CHAR_SetWithinVisibleDistance(character, 0);
            CHAR_SetClipAngle(character, 2.5f);
            entry = &(work->doorEntries[candidate->doorEntryIndex]);
            switch (resource->behaviorId) {
            case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_B_SELECTABLE:
            case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_C_SELECTABLE_SINGLE_LEAF: {
                int32_t node = 0;
                float displacement = 0.0f;
                if (entry->flags & DSWK_FRONT) {
                    node = 7;
                    displacement = 0.75f;
                } else if (entry->flags & DSWK_8) {
                    node = 12;
                    displacement = -0.75f;
                }
                if (node == 7 || node == 12)
                    shenGetNodeByChildIdx(((Mt5Object *)(character->model)), node)->position.x += displacement;
                break;
            }
            case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_B_LEAF_A_ONLY:
            case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_B_LEAF_B_ONLY:
            case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_C_LEAF_A_ONLY:
            case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_C_LEAF_B_ONLY:
                break;
            case DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_A_DIR_C000:
            case DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_B_DIR_4000:
                if (entry->flags & DSWK_FRONT) {
                    Vector3i turn;
                    CHAR_GetLocalRotation(character, &turn);
                    turn.y += 15958;
                    CHAR_SetLocalRotation(character, &turn);
                }
                break;
            case DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_A_DIR_4000:
            case DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_B_DIR_C000:
                if (entry->flags & DSWK_FRONT) {
                    Vector3i turn;
                    CHAR_GetLocalRotation(character, &turn);
                    turn.y -= 15958;
                    CHAR_SetLocalRotation(character, &turn);
                }
                break;
            default:
                break;
            }
            if (shenGetNodeByChildIdx(((Mt5Object *)(character->model)), 7)) {
                if (shenGetNodeByChildIdx(((Mt5Object *)(character->model)), 5) && shenGetNodeByChildIdx(((Mt5Object *)(character->model)), 10)) {
                    Vector3 nodePosition = {0.0f, 0.0f, 0.0f};
                    Mt5Object *node;
                    nodePosition.y = entry->flags & DSWK_100 ? 0.0f : -1200.0f;
                    node = shenGetNodeByChildIdx(((Mt5Object *)(character->model)), 10);
                    node->position.x = nodePosition.x;
                    node->position.y = nodePosition.y;
                    node->position.z = nodePosition.z;
                    node = shenGetNodeByChildIdx(((Mt5Object *)(character->model)), 5);
                    node->position.x = nodePosition.x;
                    node->position.y = nodePosition.y;
                    node->position.z = nodePosition.z;
                }
            } else if (shenGetNodeByChildIdx(((Mt5Object *)(character->model)), 10)) {
                Vector3 nodePosition = {0.0f, 0.0f, 0.0f};
                Mt5Object *node;
                nodePosition.y = entry->flags & DSWK_100 ? 0.0f : -1200.0f;
                node = shenGetNodeByChildIdx(((Mt5Object *)(character->model)), 10);
                node->position.x = nodePosition.x;
                node->position.y = nodePosition.y;
                node->position.z = nodePosition.z;
            }
            if (shenGetNodeByChildIdx(((Mt5Object *)(character->model)), 8) && shenGetNodeByChildIdx(((Mt5Object *)(character->model)), 13)) {
                Vector3 first = {0.0f, 0.0f, 0.0f};
                Vector3 second = {0.0f, 0.0f, 0.0f};
                Mt5Object *node;
                if (entry->flags & DSWK_20) {
                    first.y = 0.0f;
                    second.y = -1200.0f;
                } else {
                    first.y = -1200.0f;
                    second.y = 0.0f;
                }
                node = shenGetNodeByChildIdx(((Mt5Object *)(character->model)), 13);
                node->position.x = first.x;
                node->position.y = first.y;
                node->position.z = first.z;
                node = shenGetNodeByChildIdx(((Mt5Object *)(character->model)), 8);
                node->position.x = second.x;
                node->position.y = second.y;
                node->position.z = second.z;
            }
            SHEN_NAME_VALUE(work->owner_actor_by_slot[slot]) = 0;
            } else {
                CHAR_SetMotionFlags(character, 3, 0);
            }
            *states = 1;
            break;
        }
    }
}

#endif

int32_t DSWK_FindMapObject(const DSWK_t *work, int32_t doorIndex, int32_t kind) {
    const int32_t *lut = work->door_id_lut;
    const int32_t *chain = lut + work->doorEntries[doorIndex].slot;
    while (*chain != -1) {
        if (work->map_object_records[*chain].kind == kind)
            return *chain;
        ++chain;
    }
    return -1;
}

#if SHENMUE_IS_S1

int32_t DSWK_FindBestCandidate(DSWK_t *work, float threshold) {
    int32_t index;
    int32_t selected = -1;
    float nearest = 99999.0f;
    const int32_t count = work->candidateCount;
    const int32_t *door = work->candDoorEntryIndices;
    DSWKDoorEntry *const entries = work->doorEntries;
    for (index = 0; index < count; ++index, ++door) {
        if (*door != -1) {
            DSWKDoorEntry *const entry = &entries[*door];
            if (nearest > entry->selection_metric) {
                selected = index;
                g_doorSelectedEntry = entry;
                g_doorSelectedWork = work;
                nearest = entry->selection_metric;
            }
        }
    }
    if (selected != -1)
        g_doorSelectedPosition = &work->map_object_records[DSWK_FindMapObject(work, work->candDoorEntryIndices[selected], 2)].pos;
    else
        g_doorSelectedPosition = nullptr;
    if (selected != -1) {
        float distance;
        int32_t state;
        if (SCEN_IsFocusedInteractionReady(&distance, &state))
            selected = -1;
    }
    if (selected != -1 && nearest > 1.0f)
        selected = -1;
    g_doorSelectedMetric = nearest;
    return selected;
}

int32_t DSWK_BeginNearestDoorRequest(uint32_t actorId, const Vector3 *position, int32_t motionId) {
    DSWK_t *work;
    int32_t index;
    int32_t row;
    if (!g_doorSystemTask)
        return -1;
    work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    index = DSWK_FindFreeRequest(work);
    if (index == -1)
        return -1;
    work->requestSlots[index].requestedDoorEntryIndex = DSWK_FindNearestDoorEntry(work, position);
    work->requestSlots[index].requesterActorId = ((int32_t)(actorId));
    work->requestSlots[index].state = DSWK_REQ_PENDING;
    work->requestSlots[index].releaseDelayFrames = 5;
    switch (motionId) {
    case 3:
        row = 1;
        break;
    case 4:
        row = 2;
        break;
    case 7:
        row = 3;
        break;
    case 8:
        row = 4;
        break;
    case 10:
        row = 5;
        break;
    case 12:
        row = 8;
        break;
    case 13:
        row = 9;
        break;
    case 15:
        row = 7;
        break;
    case 19:
        row = 6;
        break;
    default:
        row = 9;
        break;
    }
    work->requestSlots[index].requestedMotionVariantRow = row;
    return index;
}

int32_t DSWK_FindNearestDoorEntry(const DSWK_t *work, const Vector3 *position) {
    int32_t index;
    int32_t selected = -1;
    const MapObjectRecord *records = work->map_object_records;
    float nearest = 99999.0f;
    const int32_t count = work->numEntries;
    const DSWKDoorEntry *entry = work->doorEntries;
    for (index = 0; index < count; ++index, ++entry) {
        if (entry->slot != -1) {
            const int32_t mapIndex = DSWK_FindMapObject(work, index, 2);
            const float distance = CalculateDistanceSquaredBetweenPoints(&records[mapIndex].pos, position);
            if (nearest > distance) {
                nearest = distance;
                selected = index;
            }
        }
    }
    return selected;
}

int32_t DSWK_FindCandidateByDoorEntry(const DSWK_t *work, int32_t door) {
    const int32_t *entry = work->candDoorEntryIndices;
    const int32_t count = work->candidateCount;
    int32_t candidate = -1;
    int32_t index;
    for (index = 0; index < count; ++index, ++entry) {
        if (*entry == door) {
            candidate = index;
            break;
        }
    }
    return candidate;
}

void DSWK_InsertCandidates(DSWK_t *work) {
    int32_t entryIndex;
    const int32_t count = work->candidateCount;
    const uint8_t finalOffset = ((uint8_t)((count + 255) * sizeof(DSWKCandidateSlot)));
    for (entryIndex = 0; entryIndex < work->numEntries; ++entryIndex) {
        DSWKCandidateSlot *slot;
        int32_t pending;
        int32_t scanned;
        const DSWKDoorEntry *entry = &(work->doorEntries[entryIndex]);
        float coarse = entry->coarse_metric;
        float selection = entry->selection_metric;
        int32_t angle = entry->view_ang_delta;
        if (!(work->slots[0].coarseMetric > coarse))
            continue;
        slot = ((DSWKCandidateSlot *)(((SHEN_BYTE *)(work->slots)) + finalOffset));
        pending = entryIndex;
        scanned = 0;
        while (scanned < count) {
            if (slot->doorEntryIndex == pending)
                break;
            if (slot->coarseMetric > coarse) {
                int32_t swappedIndex = slot->doorEntryIndex;
                float swappedCoarse = slot->coarseMetric;
                float swappedSelection = slot->selectionMetric;
                int32_t swappedAngle = slot->viewAngleDelta;
                slot->doorEntryIndex = pending;
                pending = swappedIndex;
                slot->coarseMetric = coarse;
                coarse = swappedCoarse;
                slot->selectionMetric = selection;
                selection = swappedSelection;
                slot->viewAngleDelta = angle;
                angle = swappedAngle;
                slot = ((DSWKCandidateSlot *)(((SHEN_BYTE *)(work->slots)) + finalOffset));
                scanned = 0;
            }
            ++scanned;
            --slot;
        }
    }
}

int32_t DSWK_QueryDoorLine(const Vector3 *start, const Vector3 *end) {
    const uint8_t *mask;
    Vector3 localEnd;
    Vector3 localStart;
    CollisionLineQuery query;
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const player = map->ryo;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(player));
    mask = MAPCTRL_GetCollisionMask();

    CHAR_WorldToLocalPoint(player, end, &localEnd);
    CHAR_WorldToLocalPoint(player, start, &localStart);
    query.mode = 1;
    query.end.x = localEnd.x;
    query.end.y = localEnd.z;
    query.start.x = localStart.x;
    query.start.y = localStart.z;
    return ExecuteMathFnWrapper(&query, mask);

}

void DSWK_AllocDoorMapcRenderState(ScenarioContext *context, void *rawParams) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    CPAM_Allocate(character);
}

void DSWK_SetActorOpacityAndDrawCallback(ScenarioContext *context, void *rawParams) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, ((const DoorActorOpacityParams *)(rawParams))->actorKey);
    *((float *)(((uintptr_t)(character)) + offsetof(Character, renderOpacity))) = *((const float *)((const uint32_t *)(rawParams) + 1));
    CHAR_SetDrawCallback(character, CharacterHandler_AlphaDraw);
}

void DSWK_AssignDoorEntryConfig(ScenarioContext *context, void *rawParams) {
    const DoorEntryConfigParams *const params = ((const DoorEntryConfigParams *)(rawParams));
    DSWK_t *work;
    DSWKDoorEntry *entry;
    if (!g_doorSystemTask)
        return;
    work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    entry = &(work->doorEntries[params->doorEntryIndex]);
    entry->group = params->group;
    entry->global1 = params->global1;
    entry->global2 = params->global2;
    entry->global3 = params->global3;
    entry->sndCommandId = params->sndCommandId;
    entry->global5 = params->global5;
    entry->global6 = params->global6;
}

void InitDoorSystemTask() {
    g_doorSystemTask = HLib_EnqueueTaskWithParameter(DoorSystemTask_Main, 5, 11, sizeof(DSWK_t));
    memset(HLib_GetTaskDataForTask(g_doorSystemTask), 0, sizeof(DSWK_t));
    HLib_DelayTask(g_doorSystemTask, 0);
}

#endif

#endif
