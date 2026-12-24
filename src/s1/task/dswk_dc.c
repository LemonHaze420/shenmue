#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/dswk_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/came_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"

void DSWK_BindTablesAndInitState(ScenarioContext *context, void *parameters) {
    const uint32_t *const params = ((const uint32_t *)(parameters));
    Task *const task = HLib_EnqueueTaskWithParameter(DoorSystemTask_Main, 4, 11, sizeof(DSWK_t));
    DSWK_t *const work = ((DSWK_t *)(HLib_GetTaskDataForTask(task)));
    g_doorSystemTask = task;
    work->doorEntries = ((DSWKDoorEntry *)(params[0]));
    work->door_id_lut = ((int32_t *)(params[1]));
    work->res_name_tbl = ((DoorResourceDescriptor *)(params[2]));
    work->map_object_records = ((MapObjectRecord *)(params[3]));
    work->interactionState = ((DoorSlotState *)(params[4]));
    work->doorTaskStateBySlot = ((int32_t *)(params[5]));
    work->candDoorEntryIndices = ((int32_t *)(params[6]));
    work->owner_actor_by_slot = ((shen_name *)(params[7]));
    work->mot_selectors = ((DoorMotionSelectorBlock *)(params[10]));
    work->mot_descs = ((ScnDoorMotionDescriptor *)(params[11]));
    work->actor = SCEN_FindCharacterByFunctionId(context, params[8]);
    work->state = DSWK_TASK_IDLE;
    work->tick = 0;
    work->metric_cur = 0;
    work->maxCandidates = ((int32_t)(params[9]));
    work->numEntries = 0;
    work->candidateCount = 0;
    DSWK_ResetEntries(work);
    DSWK_ResetCandidates(work);
    work->requestWrite = 0;
    work->requestRead = 0;
    {
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(work->requestSlots) / sizeof(work->requestSlots[0]); ++arrayIndex0) {
        DSWKRequestSlot *request = &work->requestSlots[arrayIndex0];

        (*request).requestedDoorEntryIndex = 0;
        (*request).requesterActorId = 0;
        (*request).position.x = 0.0f;
        (*request).position.y = 0.0f;
        (*request).position.z = 0.0f;
        (*request).candidateSlotIndex = -1;
        (*request).state = DSWK_REQ_PENDING;
    
    }
}
}

void DSWK_RebindDoorSystemTables(ScenarioContext * unusedParameter0, void *parameters) {
    const uint32_t *const params = ((const uint32_t *)(parameters));
    DSWK_t *const work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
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

static int32_t FindBestCandidate(const DSWK_t *work) {
    int32_t index;
    int32_t selected = -1;
    float metric = 99999.0f;
    for (index = 0; index < work->candidateCount; ++index) {
        const int32_t door = work->candDoorEntryIndices[index];
        if (door != -1 && metric > work->doorEntries[door].selection_metric) {
            metric = work->doorEntries[door].selection_metric;
            selected = index;
        }
    }
    return metric > 1.0f ? -1 : selected;
}

static int32_t RequestDoor(DSWK_t *work, int32_t actorId, int32_t door, int32_t *candidate) {
    int32_t index;
    *candidate = -1;
    for (index = 0; index < work->candidateCount; ++index) {
        if (work->candDoorEntryIndices[index] == door) {
            if (work->doorTaskStateBySlot[index] != 1)
                return -2;
            *candidate = index;
            work->doorTaskStateBySlot[index] = 5;
            work->owner_actor_by_slot[index] = ((shen_name)(((uint32_t)(actorId))));
            return 1;
        }
    }
    return -1;
}

static int32_t RequestNearestDoor(DSWK_t *work, int32_t actorId, const Vector3 *position, int32_t *candidate) {
    int32_t index;
    *candidate = -1;
    index = DSWK_FindNearestCandidate(work, position);
    if (index == -1)
        return -1;
    if (work->doorTaskStateBySlot[index] != 1)
        return -2;
    *candidate = index;
    work->doorTaskStateBySlot[index] = 5;
    work->owner_actor_by_slot[index] = ((shen_name)(((uint32_t)(actorId))));
    return 1;
}

static int32_t AllocateRequest(int32_t actorId, int32_t door, const Vector3 *position) {
    DSWKRequestSlot *request;
    DSWK_t *const work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    if (work->requestRead - work->requestWrite == 1)
        return -1;
    ++work->requestWrite;
    if (work->requestWrite >= 16)
        work->requestWrite = 0;
    request = &(work->requestSlots[work->requestWrite]);
    request->requestedDoorEntryIndex = door;
    request->requesterActorId = actorId;
    if (position)
        request->position = *position;
    request->state = DSWK_REQ_PENDING;
    return work->requestWrite;
}

int32_t DSWK_BeginNearestDoorRequest(uint32_t actorId, const Vector3 *position) {
    DSWKRequestSlot *request;
    DSWK_t *const work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    if (work->requestRead - work->requestWrite == 1)
        return -1;
    ++work->requestWrite;
    if (work->requestWrite > 15)
        work->requestWrite = 0;
    request = &(work->requestSlots[work->requestWrite]);
    request->requestedDoorEntryIndex = -1;
    request->requesterActorId = ((int32_t)(actorId));
    request->position = *position;
    request->state = DSWK_REQ_PENDING;
    return work->requestWrite;
}

void DSWK_DoorUtils(ScenarioContext *context, void *parameters) {
    DSWK_t *const work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    const int32_t *const params = ((const int32_t *)(parameters));
    switch (params[0]) {
    case 1:
    case 2:
        work->state = ((DSWKTaskState)(params[0]));
        break;
    case 3:
        context->stack->accumulator = ((uint32_t)(DSWK_FindMapObject(work, params[1], params[2])));
        break;
    case 4:
        context->stack->accumulator = ((uint32_t)(FindBestCandidate(work)));
        break;
    case 5:
        context->stack->accumulator = ((uint32_t)(DSWK_FindNearestCandidate(work, ((const Vector3 *)(params[1])))));
        break;
    case 6:
        AllocateRequest(params[1], params[2], nullptr);
        break;
    case 7:
        AllocateRequest(params[1], -1, ((const Vector3 *)(params[2])));
        break;
    case 8:
        context->stack->accumulator = ((uint32_t)(DSWK_ResolveNearestApproach(((Vector3 *)(params[1])), ((int32_t *)(params[2])))));
        break;
    case 9:
        context->stack->accumulator = ((uint32_t)(DSWK_QueryDoorLine(((const Vector3 *)(params[1])), ((const Vector3 *)(params[2])))));
        break;
    }
}

void DSWK_ProcessRequests(DSWK_t *work) {
    DSWKRequestSlot *request;
    int32_t candidate;
     int32_t result;

    if (work->requestRead == work->requestWrite)
        return;
    request = &(work->requestSlots[work->requestWrite]);

    result = request->requestedDoorEntryIndex == -1 ? RequestNearestDoor(work, request->requesterActorId, &request->position, &candidate) :
                                                                    RequestDoor(work, request->requesterActorId, request->requestedDoorEntryIndex, &candidate);
    request->state = ((DSWKDoorRequestState)(result));
    request->candidateSlotIndex = candidate;
    ++work->requestRead;
    if (work->requestRead >= 16)
        work->requestRead = 0;
}

int32_t DSWK_GetRequestState(int32_t index) {
    DSWKRequestSlot *request;
    const DSWK_t *const work = ((const DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    request = &(work->requestSlots[index]);
    switch (request->state) {
    case DSWK_REQ_NOT_READY:
        return DSWK_REQ_NOT_READY;
    case DSWK_REQ_FAILED:
        return DSWK_REQ_FAILED;
    case DSWK_REQ_COMPLETE:
        return DSWK_REQ_COMPLETE;
    case DSWK_REQ_ACTIVE:
        return (work->owner_actor_by_slot[request->candidateSlotIndex]) == ((uint32_t)(request->requesterActorId)) ? DSWK_REQ_ACTIVE : DSWK_REQ_COMPLETE;
    case DSWK_REQ_PENDING:
        return DSWK_REQ_PENDING;
    default:
        return DSWK_REQ_FAILED;
    }
}

void DSWK_RefreshCandidates(DSWK_t *work) {
    int32_t index;
    float largest = 0.0f;
    int32_t selected = -1;
    for (index = 0; index < work->candidateCount; ++index) {
        DSWKCandidateSlot *slot = &(work->slots[index]);
        slot->retainedThisFrame = 0;
        if (slot->doorEntryIndex != -1) {
            DSWKDoorEntry *entry = &(work->doorEntries[slot->doorEntryIndex]);
            entry->flags = ((DoorEntryFlags)(entry->flags | 1U));
            slot->coarseMetric = entry->coarse_metric;
            slot->selectionMetric = entry->selection_metric;
            slot->viewAngleDelta = ((int32_t)(entry->view_ang_delta));
            if (slot->coarseMetric > largest) {
                largest = slot->coarseMetric;
                selected = index;
            }
        }
    }
    if (selected > 0) {
        DSWKCandidateSlot first;
    first = work->slots[0];
        work->slots[0] = work->slots[selected];
        work->slots[selected] = first;
        work->slots[selected].updatedAt = ((int8_t)(first.updatedAt));
        work->slots[selected].retainedThisFrame = ((int8_t)(first.retainedThisFrame));
    }
}

void DSWK_InsertCandidates(DSWK_t *work) {
    int32_t index;
    for (index = 0; index < work->numEntries; ++index) {
        float selection;
        int32_t angle;
        int32_t door;
        int32_t updatedAt;
        int32_t candidate;
        const DSWKDoorEntry *entry = &(work->doorEntries[index]);
        float coarse = entry->coarse_metric;
    DSWKCandidateSlot *slot;

        if (!(coarse < work->slots[0].coarseMetric) || (entry->flags & 1U))
            continue;
        selection = entry->selection_metric;
        angle = ((int32_t)(entry->view_ang_delta));
        door = index;
        updatedAt = work->tick;
        slot = ((DSWKCandidateSlot *)(((SHEN_BYTE *)(work->slots)) + ((uint8_t)((work->candidateCount - 1) * sizeof(DSWKCandidateSlot)))));
        for (candidate = 0; candidate < work->candidateCount; ++candidate, --slot) {
            if (slot->doorEntryIndex == door)
                break;
            if (coarse < slot->coarseMetric) {
                DSWKCandidateSlot previous;
    previous = *slot;
                slot->doorEntryIndex = door;
                slot->coarseMetric = coarse;
                slot->selectionMetric = selection;
                slot->updatedAt = ((int8_t)(updatedAt));
                slot->viewAngleDelta = angle;
                door = previous.doorEntryIndex;
                coarse = previous.coarseMetric;
                selection = previous.selectionMetric;
                angle = previous.viewAngleDelta;
                updatedAt = previous.updatedAt;
            }
        }
        work->doorEntries[door].flags = ((DoorEntryFlags)(work->doorEntries[door].flags & ~1U));
    }
}

void DSWK_PublishCandidates(DSWK_t *work) {
    int32_t index;
    for (index = 0; index < work->candidateCount; ++index) {
        work->slots[index].retainedThisFrame = 0;
        if (work->doorTaskStateBySlot[index] < 3)
            work->doorTaskStateBySlot[index] = 0;
    }
    { int32_t index = 0;
for (; index < work->candidateCount; ++index) {
        int32_t candidate;
        const int32_t door = work->candDoorEntryIndices[index];
        if (door == -1)
            continue;
        for (candidate = 0; candidate < work->candidateCount; ++candidate) {
            if (work->slots[candidate].doorEntryIndex == door) {
                if (work->doorTaskStateBySlot[index] < 3)
                    work->doorTaskStateBySlot[index] = 1;
                work->slots[candidate].retainedThisFrame = 1;
                break;
            }
        }
    }
}
    { int32_t index = 0;
for (; index < work->candidateCount; ++index) {
        int32_t candidate;
        if (work->slots[index].retainedThisFrame == 1)
            continue;
        for (candidate = 0; candidate < work->candidateCount; ++candidate) {
            if (work->doorTaskStateBySlot[candidate] < 1) {
                work->candDoorEntryIndices[candidate] = work->slots[index].doorEntryIndex;
                work->doorTaskStateBySlot[candidate] = 2;
                break;
            }
        }
    }
}
}

void DoorSystemTask_Main(TaskData * unusedParameter0) {
    DSWK_t *const work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    if (work->state == DSWK_TASK_PRIME_CANDIDATES || work->state == DSWK_TASK_ACTIVE_UPDATE) {
        Vector3 eye;
        Vector3 target;
        int32_t cameraYaw;
        int32_t actorYaw;
        bool prime;
        Vector3 actor;
        CHAR_GetPosition(work->actor, &actor);

        CAME_GetEyePosition(&eye);
        eye.y = actor.y;

        CAME_GetTargetPosition(&target);
        cameraYaw = Shenmue_Atan2Fixed(target.x - eye.x, target.z - eye.z);
        actorYaw = MOTM_GetWorldYaw(work->actor);
        prime = work->state == DSWK_TASK_PRIME_CANDIDATES;
        DSWK_UpdateEntryMetrics(work, &actor, cameraYaw, actorYaw, prime ? 1 : 0);
        if (!prime)
            DSWK_RefreshCandidates(work);
        DSWK_InsertCandidates(work);
        if (prime) {
            work->state = DSWK_TASK_ACTIVE_UPDATE;
        } else {
            DSWK_PublishCandidates(work);
            DSWK_ProcessRequests(work);
        }
    }
    ++work->tick;
}

int32_t DSWK_QueryDoorLine(const Vector3 *start, const Vector3 *end) {
    Vector3 localEnd;
    Vector3 localStart;
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const actor = control->ryo;
    const uint8_t * mask;

    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(actor));
    mask = MAPCTRL_GetCollisionMask();

    CHAR_LocalToWorldPoint(actor, end, &localEnd);

    CHAR_LocalToWorldPoint(actor, start, &localStart);
    {
CollisionLineQuery query = {0};
    query.mode = 1;
    query.end.x = localEnd.x;
    query.end.y = localEnd.z;
    query.start.x = localStart.x;
    query.start.y = localStart.z;
    return ((int8_t)(ExecuteMathFnWrapper(&query, mask)));

}
}

#endif
