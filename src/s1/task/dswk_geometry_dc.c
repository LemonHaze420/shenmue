#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/dswk_dc.h"
#include "s1/motion_dc.h"
#include "platform/dc/sdk_dc.h"

int32_t DSWK_ResolveNearestApproach(Vector3 *position, int32_t *yaw) {
    int32_t candidate;
    int32_t mapIndex;
    MapObjectRecord *record;
    DoorBehaviorId behavior;
    uint32_t direction;
    uint32_t quadrant;
    float side;
    float forward;
    int32_t angle;
    float cosZ;
    float sinZ;
    float offsetZ;
    float sinX;
    float cosX;
    float offsetX;
    DSWK_t *const work = ((DSWK_t *)(HLib_GetTaskDataForTask(g_doorSystemTask)));
    const int32_t *const candidates = work->candDoorEntryIndices;
    candidate = DSWK_FindNearestCandidate(work, position);
    if (candidate == -1)
        return 0;
    mapIndex = DSWK_FindMapObject(work, candidates[candidate], 2);
    record = &(work->map_object_records[mapIndex]);
    *yaw = record->yawFixed16;
    behavior = work->res_name_tbl[record->resourceIndex].behaviorId;
    direction = Shenmue_Atan2Fixed(position->x - record->pos.x, position->z - record->pos.z);
    quadrant = ((direction - ((uint32_t)(*yaw))) >> 14U) & 3U;
    side = 0.5f;
    forward = 0.39999998f;
    switch (behavior) {
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_A_HANDLE_LEFT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_B_HANDLE_LEFT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_C_HANDLE_LEFT:
    case DSWK_DOOR_BEHAVIOR_SINGLE_MANUAL_SUBTYPE_D_LEFT:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_A_LEAF_B_ONLY:
    case DSWK_DOOR_BEHAVIOR_SINGLE_AUTOMATIC_ALT:
    case DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_A_DIR_4000:
    case DSWK_DOOR_BEHAVIOR_SWING_SINGLE_SUBTYPE_B_DIR_4000:
        side = -0.5f;
        break;
    case DSWK_DOOR_BEHAVIOR_SWING_PAIR_SELECTABLE_SINGLE_LEAF:
    case DSWK_DOOR_BEHAVIOR_SWING_PAIR_SINGLE_LEAF_ALT:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_A_SELECTABLE:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_A_SPECIAL:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_AUTOMATIC:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_B_LEAF_A_ONLY:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_B_LEAF_B_ONLY:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_B_SELECTABLE:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_C_LEAF_A_ONLY:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_C_LEAF_B_ONLY:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_C_SELECTABLE_SINGLE_LEAF:
        if (quadrant < 2)
            side = -0.5f;
        break;
    default:
        break;
    }
    if (quadrant == 0 || quadrant == 3) {
        *yaw = ((int32_t)(((uint32_t)(*yaw)) + 0x8000U));
        forward = -forward;
    }
    angle = ((uint16_t)(*yaw));
    cosZ = njCos(angle);
    sinZ = njSin(angle);
    offsetZ = forward * cosZ - side * sinZ;
    sinX = njSin(angle);
    cosX = njCos(angle);
    offsetX = __builtin_fmaf(sinX, forward, side * cosX);
    position->x = record->pos.x + offsetX;
    position->y = record->pos.y;
    position->z = record->pos.z + offsetZ;
    return 1;
}

static void ComputeApproachForMetric(
    const MapObjectRecord *record, const DoorResourceDescriptor *resource, const Vector3 *actor, int32_t actorYaw, Vector3 *output) {
    float forward;
    float sinX;
    float x;
    float cosX;
    float cosZ;
    float z;
    float sinZ;
    const int32_t yaw = record->yawFixed16;
    const int32_t inverseYaw = ((int16_t)(0U - ((uint32_t)(yaw))));
    const float deltaZ = actor->z - record->pos.z;
    const float sinLocalX = njSin(inverseYaw);
    const float deltaX = actor->x - record->pos.x;
    const float cosLocalX = njCos(inverseYaw);
    const float localX = __builtin_fmaf(sinLocalX, deltaZ, deltaX * cosLocalX);
    const float cosLocalZ = njCos(inverseYaw);
    const float sinLocalZ = njSin(inverseYaw);
    const float localZ = (actor->z - record->pos.z) * cosLocalZ - (actor->x - record->pos.x) * sinLocalZ;
    float lateral;
    switch (resource->behaviorId) {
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
        lateral = 0.45f;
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
        lateral = -0.45f;
        break;
    case DSWK_DOOR_BEHAVIOR_SWING_PAIR_SELECTABLE_SINGLE_LEAF:
    case DSWK_DOOR_BEHAVIOR_SWING_PAIR_SINGLE_LEAF_ALT:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_A_SELECTABLE:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_A_SPECIAL:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_AUTOMATIC:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_B_SELECTABLE:
    case DSWK_DOOR_BEHAVIOR_SLIDING_PAIR_SUBTYPE_C_SELECTABLE_SINGLE_LEAF:
    case DSWK_DOOR_BEHAVIOR_SWING_PAIR_BOTH_LEAVES_SIMULTANEOUS:
        lateral = localX < 0.0f ? -0.45f : 0.45f;
        break;
    default:
        for (;;) {
        }
    }
    forward = localZ < 0.0f ? -0.39999998f : 0.39999998f;
    sinX = njSin(yaw);
    x = __builtin_fmaf(forward, sinX, record->pos.x);
    cosX = njCos(yaw);
    output->x = __builtin_fmaf(cosX, lateral, x);
    output->y = record->pos.y;
    cosZ = njCos(yaw);
    z = __builtin_fmaf(forward, cosZ, record->pos.z);
    sinZ = njSin(yaw);
    output->z = z - lateral * sinZ;
}

void DSWK_UpdateEntryMetrics(DSWK_t *work, const Vector3 *actor, int32_t cameraYaw, int32_t actorYaw, int32_t initialize) {
    int32_t entryIndex;
    int32_t updateCount;
    int32_t count;
    int32_t updated;
    DSWKDoorEntry *const entries = work->doorEntries;
    const MapObjectRecord *const map = work->map_object_records;
    const DoorResourceDescriptor *const resources = work->res_name_tbl;
    const int32_t *const lookup = work->door_id_lut;

    if (initialize == 0) {
        entryIndex = work->metric_cur;
        updateCount = work->maxCandidates;
    } else if (initialize == 1) {
        entryIndex = 0;
        updateCount = work->numEntries;
    } else {
        for (;;) {
        }
    }
    count = work->numEntries;
    for (updated = 0; updated < updateCount; ++updated, ++entryIndex) {
        DSWKDoorEntry *entry;
        int32_t *chain;
        if (entryIndex >= count)
            entryIndex = 0;
        entry = &(entries[entryIndex]);
        chain = lookup + entry->slot;
        while (*chain != -1) {
            Vector3 approach;
            uint32_t angle;
            int32_t delta;
            float degrees;
            float angleWeight;
            float facing;
            float facingWeight;
            float divisor;
            const MapObjectRecord *record = &(map[*chain]);
            if (record->kind != 2) {
                ++chain;
                continue;
            }

            ComputeApproachForMetric(&(*record), &resources[record->resourceIndex], actor, actorYaw, &approach);
            angle = Shenmue_Atan2Fixed(approach.x - actor->x, approach.z - actor->z);
            delta = ((int16_t)(((uint32_t)(cameraYaw)) - angle));
            if (delta < 0)
                delta = -delta;
            entry->view_ang_delta = delta;
            degrees = ((float)(((uint16_t)(delta)))) / 182.04443f;
            angleWeight = degrees < 60.0f ? 1.0f : (degrees / 60.0f) * 20.0f;
            entry->coarse_metric = CalculateDistanceSquaredBetweenPoints(&approach, actor) * angleWeight;
            delta = ((int16_t)(((uint32_t)(actorYaw)) - angle));
            if (delta < 0)
                delta = -delta;
            facing = njCos(delta);
            facingWeight = facing < 0.0f ? -(facing * 0.29999998f) : facing;
            divisor = __builtin_fmaf(0.54999995f, facingWeight, 0.45f);
            entry->selection_metric = CalculateDistanceSquaredBetweenPoints(&approach, actor) / (divisor * divisor);
            break;
        }
    }
    if (initialize == 0)
        work->metric_cur = entryIndex;
}

#endif
