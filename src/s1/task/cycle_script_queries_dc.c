#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#else
#include "s1/motion_information_dc.h"
#include "s1/task/scen/scen_dc.h"
#endif

MobjCycle *FindCycleByIdentifier(uint32_t identifier) {
#if SHENMUE_IS_S1
    MobjCycle *cycle = g_MOBJ_Cycles;
    if (cycle) {
        int32_t remaining = g_MOBJ_num_entries;
        if (remaining) {
            do {
                if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier)
                    return cycle;
                ++cycle;
            } while (--remaining);
        }
    }
#else
    { int32_t index = 0;
for (; index < g_cycleArrayCount; ++index) {
        MobjCycle *const cycle = &g_cycleArray[index];
        if (cycle->moveConfig->identifier == identifier)
            return cycle;
    }
}
#endif
    return nullptr;
}

#if SHENMUE_IS_S1

int32_t GetScriptContextValue(uint32_t identifier) {
    MobjEntry *entry;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
        if (SHEN_NAME_VALUE(entry->ctx->moveConfig->obj_id) == identifier && entry->ctx->modelState)
            return entry->ctx->scriptContextValue;
    }
    {
    const MobjEntry *entry = g_RunningPrograms;
    for (; entry; entry = entry->nextDormantProgram) {
        if (SHEN_NAME_VALUE(entry->ctx->moveConfig->obj_id) == identifier)
            return entry->ctx->scriptContextValue;
    }
    }
    return -1;
}
#endif

uint32_t IsCharacterWalking(uint32_t identifier) {
    MobjEntry *entry;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
#if SHENMUE_IS_S1
        const MobjCycle *const cycle = entry->ctx;
        if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier)
            return cycle->currentOpcode == CycleOpcode_InitTimedPath && !g_scnfInteractionBlocked ? 1U : 0U;
#else
        const MobjCycle *const cycle = entry->cycle;
        if (cycle->moveConfig->identifier == identifier)
            return cycle->currentOpcode == 1 ? 1U : 0U;
#endif
    }
    return 0;
}

int32_t GetCharacterAnimation(uint32_t identifier) {
    MobjEntry *entry;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
#if SHENMUE_IS_S1
        const MobjCycle *const cycle = entry->ctx;
        if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier)
            return cycle->currentOpcode == CycleOpcode_DriveForkliftPath2D ? cycle->activeAnimId : cycle->u7.selectedMotionToken;
#else
        const MobjCycle *const cycle = entry->cycle;
        if (cycle->moveConfig->identifier == identifier)
            return cycle->currentOpcode == 28 ? cycle->activeAnimationId : cycle->selectedMotionToken;
#endif
    }
    return -1;
}

uint32_t IsCharacterActionReady(uint32_t identifier) {
    MobjEntry *entry;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
#if SHENMUE_IS_S1
        const MobjCycle *const cycle = entry->ctx;
        int32_t result;
        if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) != identifier)
            continue;
        switch (cycle->currentOpcode) {
        case CycleOpcode_InitTimedPath:
            if (!g_bGlobalFlag)
                result = -1;
            else
                result = 1;
            break;
        case CycleOpcode_DriveForkliftPath2D:
            result = -3;
            break;
        case CycleOpcode_StartLinkedCycle:
            if (cycle->linkedCycleState != 0x21)
                result = -2;
            else
                result = 1;
            break;
        default:
            result = 1;
            break;
        }
        return result;
#else
        const MobjCycle *const cycle = entry->cycle;
        if (cycle->moveConfig->identifier != identifier)
            continue;
        if (cycle->motionMode == 1 || (cycle->motion && MOTI_GetCurrentAnimationId(cycle->motion) != cycle->activeAnimationId))
            return 0;
        if (cycle->currentOpcode == 1)
            return g_bGlobalFlag != 0 ? 1U : 0U;
        if (cycle->currentOpcode == 28)
            return 0;
#endif
        return 1;
    }
    return 0;
}

int32_t GetCharacterCycleClass(uint32_t identifier) {
    MobjEntry *entry;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
#if SHENMUE_IS_S1
        shen_name name;
#endif
#if SHENMUE_IS_S1
        const MobjCycle *const cycle = entry->ctx;
        name = cycle->moveConfig->obj_id;
#else
        const MobjCycle *const cycle = entry->cycle;
        const shen_name name = cycle->moveConfig->identifier;
#endif
        if (SHEN_NAME_VALUE(name) == identifier) {
#if SHENMUE_IS_S1
            const int32_t value = ((int32_t)(cycle->moveConfig->cycleClassCode));
#else
            const int32_t value = cycle->moveConfig->cycleClass;
#endif
            return value > 1 ? 0 : value;
        }
    }
    return 0;
}

uint32_t SetScriptContextValue(uint32_t identifier, int32_t value) {
    MobjEntry *entry;
    for (entry = g_RunningPrograms; entry; entry = entry->nextDormantProgram) {
#if SHENMUE_IS_S1
        shen_name name;
#endif
#if SHENMUE_IS_S1
        MobjCycle *const cycle = entry->ctx;
        name = cycle->moveConfig->obj_id;
#else
        MobjCycle *const cycle = entry->cycle;
        const shen_name name = cycle->moveConfig->identifier;
#endif
        if (SHEN_NAME_VALUE(name) == identifier) {
            cycle->scriptContextValue = value;
            return 1;
        }
    }
    return 0;
}

int32_t GetEntryScriptContextValue(uint32_t identifier) {
    int32_t index;
#if SHENMUE_IS_S1
    const int32_t count = g_MOBJ_num_entries;
    const MobjEntry *const entries = g_MOBJ_pData;
#else
    const int32_t count = g_cycleArrayCount;
    const MobjEntry *const entries = g_cycleEntries;
#endif
    for (index = 0; index < count; ++index) {
#if SHENMUE_IS_S1
        shen_name name;
#endif
#if SHENMUE_IS_S1
        const MobjCycle *const cycle = entries[index].ctx;
        name = cycle->moveConfig->obj_id;
#else
        const MobjCycle *const cycle = entries[index].cycle;
        const shen_name name = cycle->moveConfig->identifier;
#endif
        if (SHEN_NAME_VALUE(name) == identifier)
            return cycle->scriptContextValue;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/cycle_man_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

int16_t g_dynamicTurnCollisionVolumeCursor = 0;

static bool IsCycleInteractionPositionBounded(const MobjCycle *cycle) {
    switch (cycle->currentOpcode) {
    case CycleOpcode_SetActiveAnimAndMotionVariant:
    case CycleOpcode_ScheduleBoundary:
    case CycleOpcode_WaitSeconds:
    case CycleOpcode_WaitForTaggedCycleInRadius:
    case CycleOpcode_WaitForTaggedTalkMoveInRadius:
    case CycleOpcode_WaitHold:
    case CycleOpcode_UseMnrBEntry:
    case CycleOpcode_ScheduleMnrBEntry:
    case CycleOpcode_PayloadYield:
    case CycleOpcode_SetAnimationState:
    case CycleOpcode_PlayEntryStateAnimPoolUntilTime:
        return true;
    default:
        return cycle->currentOpcode == CycleOpcode_StartLinkedCycle && (cycle->moveObjPhase == 4 || cycle->moveObjPhase == 5 || cycle->moveObjPhase == 6);
    }
}

int32_t GetCharacterTransformReady(uint32_t identifier) {
    int32_t index;
    for (index = 0; index < g_MOBJ_num_entries; ++index) {
        const MobjCycle *cycle = &(g_MOBJ_Cycles[index]);
        if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier)
            return cycle->xformDirty;
    }
    return 1;
}

int32_t GetCharacterResumePosition(Character *character, Vector3 *position) {
    int32_t index;
    int32_t result = 0;
    MobjCycle *cycle = g_MOBJ_Cycles;
    for (index = 0; index < g_MOBJ_num_entries; ++index) {
        if (!cycle)
            continue;
        if (cycle->obj == character) {
            result = IsCycleInteractionPositionBounded(cycle);
            break;
        }
        ++cycle;
    }
    if (result)
        *position = cycle->xmptResumePos;
    else
        CHAR_GetPosition(character, position);
    return result;
}

int32_t checkCharacterDistanceFromCoords(uint32_t identifier, float distance) {
    int32_t index;
    int32_t result = 1;
    MobjCycle *cycle = g_MOBJ_Cycles;
    const float radiusSquared = distance * distance;
    for (index = 0; index < g_MOBJ_num_entries; ++index) {
        if (!cycle)
            continue;
        if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier && IsCycleInteractionPositionBounded(cycle)) {
            float dx;
            float dz;
            Vector3 position;
            if (cycle->obj && cycle->mot && cycle->modelState)
                CHAR_GetPosition(cycle->obj, &position);
            else {
                position.x = cycle->pos.x;
                position.z = cycle->pos.z;
            }
            dx = cycle->xmptResumePos.x - position.x;
            dz = cycle->xmptResumePos.z - position.z;
            if (SHEN_FMA(dx, dx, dz * dz) > radiusSquared)
                result = 0;
        }
        ++cycle;
    }
    return result;
}

static bool SegmentHitsCircleXZ(const Vector3 *start, const Vector3 *end, const Vector3 *center, float radius) {
    float segmentZ;
    float segmentX;
    float segmentLength;
    int16_t segmentYaw;
    int16_t angle;
    float sine;
    const float startX = start->x - center->x;
    const float startZ = start->z - center->z;
    const float radiusSquared = radius * radius;
    const float startDistance = SHEN_FMA(startX, startX, startZ * startZ);
    const float endX = end->x - center->x;
    const float endZ = end->z - center->z;
    const float endDistance = SHEN_FMA(endX, endX, endZ * endZ);
    if (radiusSquared > startDistance && radiusSquared > endDistance)
        return true;
    segmentZ = start->z - end->z;
    segmentX = start->x - end->x;
    segmentLength = SHEN_FMA(segmentX, segmentX, segmentZ * segmentZ);
    if (radiusSquared <= startDistance) {
        if (radiusSquared > endDistance)
            return true;
    } else if (startDistance > segmentLength) {
        return true;
    }
    segmentYaw = ((int16_t)(Shenmue_Atan2Fixed(segmentX, segmentZ)));
    angle = ((int16_t)(Shenmue_Atan2Fixed(startX, startZ) - segmentYaw));
    if (angle > 0x4000 || angle < -0x4000)
        return false;
    sine = njSin(angle);
    if ((segmentLength * sine) * sine > radiusSquared)
        return false;
    return !(segmentLength < startDistance);
}

static bool SegmentIntersectsEdgeXZ(const Vector3 *start, const Vector3 *end, const Vector3 *edgeStart, const Vector3 *edgeEnd) {
    float edgeParameter;
    float segmentParameter;
    const float edgeX = edgeEnd->x - edgeStart->x;
    const float edgeZ = edgeEnd->z - edgeStart->z;
    const float segmentZ = end->z - start->z;
    const float segmentX = end->x - start->x;
    const float denominator = edgeX * segmentZ - segmentX * edgeZ;
    if (SHEN_FABS(denominator) < 1.1920929e-07f)
        return false;
    edgeParameter = ((edgeStart->z - start->z) * segmentX - (edgeStart->x - start->x) * segmentZ) / denominator;
    segmentParameter = ((start->x - edgeStart->x) * edgeZ - (start->z - edgeStart->z) * edgeX) / denominator;
    return !(0.0f > segmentParameter || segmentParameter > 1.0f || 0.0f > edgeParameter || edgeParameter > 1.0f);
}

static bool SegmentHitsTurnGateXZ(const Vector3 *start, const Vector3 *end, const IntersectionEntry *volume) {
    float negativeSine;
    float negativeCosine;
    float depthZ;
    float offsetZ;
    float widthZ;
    float offsetX;
    float widthX;
    float depthX;
    float frontX;
    float sideX;
    float frontZ;
    float sideZ;
    const Vector3 *center;
    int32_t edge;
    if (!(volume->halfDepth > 0.0f))
        return SegmentHitsCircleXZ(start, end, &volume->position, volume->halfWidth);
    negativeSine = -njSin(((int16_t)(volume->yaw)));
    negativeCosine = -njCos(((int16_t)(volume->yaw)));
    depthZ = volume->halfDepth * negativeCosine;
    offsetZ = -volume->yawOffset * negativeCosine;
    widthZ = volume->halfWidth * negativeCosine;
    offsetX = -volume->yawOffset * negativeSine;
    widthX = volume->halfWidth * negativeSine;
    depthX = volume->halfDepth * negativeSine;
    frontX = depthZ + widthX;
    sideX = widthX - depthZ;
    frontZ = widthZ - depthX;
    sideZ = depthX + widthZ;
    center = &(volume->position);
    {
    Vector3 corners[4];
    corners[0].x = (frontX + center->x) + offsetX;
    corners[0].y = center->y;
    corners[0].z = (frontZ + center->z) + offsetZ;
    corners[1].x = (center->x - sideX) + offsetX;
    corners[1].y = center->y;
    corners[1].z = (center->z - sideZ) + offsetZ;
    corners[2].x = (center->x - frontX) + offsetX;
    corners[2].y = center->y;
    corners[2].z = (center->z - frontZ) + offsetZ;
    corners[3].x = (sideX + center->x) + offsetX;
    corners[3].y = center->y;
    corners[3].z = (sideZ + center->z) + offsetZ;
    for (edge = 0; edge < 4; ++edge) {
        if (SegmentIntersectsEdgeXZ(start, end, &corners[edge], &corners[(edge + 1) & 3]))
            return true;
    }
    return false;
}
}

bool CheckVectorIntersectionWithMaxAngleAndIterate(const Vector3 *start, const Vector3 *end) {
    IntersectionEntry *volume;
    g_dynamicTurnCollisionVolumeCursor = 0;
    while (g_dynamicTurnCollisionVolumeCursor < g_dynamicTurnCollisionVolumeCount) {
        const int16_t index = g_dynamicTurnCollisionVolumeCursor++;
        if (SegmentHitsTurnGateXZ(start, end, &g_cycleSteeringVolumes[index]))
            return true;
    }
    for (volume = GetFirstIntersectionVolume(); volume; volume = GetNextIntersectionVolume()) {
        if (SegmentHitsTurnGateXZ(start, end, volume))
            return true;
    }
    return false;
}

#endif
