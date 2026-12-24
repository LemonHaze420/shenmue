#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"
#include <mathf.h>

MobjEntry *g_scenarioIterator = nullptr;
int32_t g_scenarioIteratorPhase = 0;
shen_name g_areaIdCopy = SHEN_ZERO;
int32_t g_cycleLoadSettleFrameCounter = 0;
MobjEntry *g_collisionIterator = nullptr;
int16_t g_steeringIntersectionIndex = 0;

MobjCycle *GetNextCollisionCycle() {
    while (g_collisionIterator) {
        MobjCycle *const cycle = g_collisionIterator->ctx;
        g_collisionIterator = g_collisionIterator->nextDormantProgram;
        if (cycle->modelState)
            return cycle;
    }
    return nullptr;
}

MobjCycle *GetFirstCollisionCycle() {
    g_collisionIterator = g_SimSetHead;
    return GetNextCollisionCycle();
}

void *GetNextCollisionTransform() {
    MobjCycle *cycle;
    if (g_collisionIterator) {
        cycle = g_collisionIterator->ctx;
        g_collisionIterator = g_collisionIterator->nextDormantProgram;
        return &cycle->pos;
    }
    return nullptr;
}

void *GetFirstCollisionTransform() {
    g_collisionIterator = g_SimSetHead;
    return GetNextCollisionTransform();
}

IntersectionEntry *GetNextIntersectionVolume() {
    int16_t index;
    if (g_steeringIntersectionIndex >= g_steeringIntersectionVolumeCount)
        return nullptr;
    index = g_steeringIntersectionIndex;
    g_steeringIntersectionIndex = ((int16_t)(((uint16_t)(((uint16_t)(index)) + 1U))));
    return g_pIntersectionPtr + index;
}

float GetMoveObjectCollisionOffset(const MobjCycle *cycle) {
    const CycleMoveObjectRuntime *const object = cycle->moveObjRuntime;
    if (!object)
        return 0.0f;
    if (object->moveObjectKind == 5)
        return 1.0f;
    if (!object->moveObjectKind || object->moveObjectKind == 1)
        return -object->tokenLocalOffset.z;
    return 0.0f;
}

void RestoreCycleGroundTransform(MobjCycle *cycle, int32_t keepPosition) {
    if (!cycle)
        return;
    if (cycle->moveConfig && ((int32_t)(cycle->moveConfig->cycleClassCode)) < 4 && !cycle->moveObjRuntime)
        cycle->steeringHalfDepth = cycle->savedSteeringHalfDepth;
    if (cycle->groundTransformMode) {
        if ((((int8_t)(cycle->groundTransformMode)) == 3 || ((int8_t)(cycle->groundTransformMode)) == 5) && cycle->obj) {
            cycle->desiredPathYaw = ((int16_t)(charaGetWorldYaw(cycle->obj)));
            CHAR_GetPosition(cycle->obj, &cycle->pos);
            charaCancelMoveRequest(cycle->obj, keepPosition);
        }
        cycle->groundTransformMode = 0;
        cycle->workFloat4C = 0.0f;
    }
    if (keepPosition)
        cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
}

void ReleaseFukuChairForArea() {
    if (g_areaIdCopy == AREA_JHD0)
        KDAN_RemoveOccupancy(-1, CYCLE_FUKU);
}

uint32_t ArePointsWithinSquareRange(const Vector3 *first, const Vector3 *second, float squaredRange) {
    const float x = first->x - second->x;
    const float y = first->y - second->y;
    const float z = first->z - second->z;
    return x * x + y * y + z * z < squaredRange ? 1U : 0U;
}

int32_t GetNextScenarioRecord(uint32_t *identifier, void **record) {
    if (!UpdateFlags(0xffffffffU, -1)) {
        float maximumSpeed;
        int32_t (*ready)(MobjCycle *);
        float fullOpacity;
        if (!g_scenarioIterator && !g_scenarioIteratorPhase) {
            g_scenarioIterator = g_RunningPrograms;
            ++g_scenarioIteratorPhase;
        }
        maximumSpeed = kScenarioMaximumPathSpeed;
        ready = IsMnrBScenarioReady;
        fullOpacity = 1.0f;
        if (g_scenarioIterator) do {
            float opacity;
            MobjCycle *const cycle = g_scenarioIterator->ctx;
            g_scenarioIterator = g_scenarioIterator->nextDormantProgram;
            if (cycle->obj && !cycle->xmResumeState && !g_scenarioIteratorPhase)
                opacity = cycle->obj->renderOpacity;
            else
                opacity = fullOpacity;
            if (cycle->loadedBinHandle && opacity > kScenarioMinimumOpacity && cycle->scriptContextValue != -999 && ready(cycle)) {
                switch ((int16_t)cycle->currentOpcode) {
                case CycleOpcode_RideVehiclePath2D:
                case CycleOpcode_RequestNearestDoorTransition:
                case CycleOpcode_DoorUse:
                case CycleOpcode_FollowStairPath2D:
                case CycleOpcode_WaitTurnAnimation:
                case CycleOpcode_SavePointerMarker:
                case CycleOpcode_SetVehicleActiveState:
                case CycleOpcode_SetShopShutterState:
                case CycleOpcode_AuxiliaryAnimationTransition:
                case CycleOpcode_BikeDismountInteraction:
                case CycleOpcode_BikeMoveInteraction:
                case CycleOpcode_Reserved3A:
                case CycleOpcode_Reserved3B:
                    break;
                case CycleOpcode_StartLinkedCycle:
                    if (!cycle->linkedCycleScenarioEnabled)
                        break;
                    goto found;
                case CycleOpcode_InitTimedPath:
                    if (cycle->animMoveSpeedScale > maximumSpeed)
                        break;
                default:
                    if (!cycle->xmResumeState && ArePointsWithinSquareRange(&cycle->pos, &g_cyclePlayerPosition, kScenarioPlayerRangeSquared))
                        break;
                found:
                    *identifier = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
                    *record = cycle->loadedBinHandle;
                    return 1;
                }
            }
            if (!g_scenarioIterator && !g_scenarioIteratorPhase) {
                g_scenarioIterator = g_RunningPrograms;
                ++g_scenarioIteratorPhase;
            }
        } while (g_scenarioIterator);
    }
    *identifier = 0;
    *record = nullptr;
    return 0;
}

int32_t GetFirstScenarioRecord(uint32_t *identifier, void **record) {
    g_scenarioIteratorPhase = 0;
    g_scenarioIterator = g_SimSetHead;
    return GetNextScenarioRecord(identifier, record);
}

IntersectionEntry *GetFirstIntersectionVolume() {
    g_steeringIntersectionIndex = 0;
    return GetNextIntersectionVolume();
}

float GetMnrBProgress(const MobjCycle *cycle, int32_t kind) {
    const float scale = 500.0f;
    float progress = ((float)(kind == 1 ? cycle->u7.morsPrimaryProgress : cycle->morsSecondaryProgress));
    progress /= scale;
    return progress;
}

#if SHENMUE_IS_S1
void KDAN_NoOp_0() {
}
#endif

void KDAN_RemoveOccupancy(int32_t guideEntryId, shen_name characterId) {
    KaidanOccupancyEntry *entry;
    KaidanOccupancyEntry *other;
    int32_t match;
    for (entry = g_kaidanOccupancyHead; entry; entry = entry->activeNext) {
        match = 0;
        if (guideEntryId == -1) {
            if (entry->charaId == characterId)
                match = 1;
        } else {
            if (entry->charaId == characterId && entry->stairGuideEntryId == guideEntryId)
                match = 1;
        }
        if (match) {
            if (entry == g_kaidanOccupancyHead) {
                other = entry->activeNext;
                other->freeNext = nullptr;
                g_kaidanOccupancyHead = other;
                other = entry;
                other->freeNext = g_kaidanFreeListHead;
                g_kaidanFreeListHead = other;
            } else {
                other = entry->freeNext;
                entry->activeNext->freeNext = other;
                other->activeNext = entry->activeNext;
                other = entry;
                other->freeNext = g_kaidanFreeListHead;
                g_kaidanFreeListHead = other;
            }
        }
    }
}

int32_t CountCharactersInRadius(const Vector3 *position, float radius) {
    MobjEntry *entry;
    const float x = position->x;
    const float y = position->y;
    const float z = position->z;
    const shen_name area = g_areaIdCopy;
    int32_t count = 0;
    radius *= radius;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
        const MobjCycle *const cycle = entry->ctx;
        if (cycle->areaID == area) {
            const Vector3 *const point = &cycle->pos;
            const float dx = x - point->x;
            const float dy = y - point->y;
            const float dz = z - point->z;
            if (radius > dx * dx + dy * dy + dz * dz)
                ++count;
        }
    }
    for (entry = g_RunningPrograms; entry; entry = entry->nextDormantProgram) {
        const MobjCycle *const cycle = entry->ctx;
        if (cycle->obj) {
            const Vector3 *const point = &cycle->pos;
            const float dx = x - point->x;
            const float dy = y - point->y;
            const float dz = z - point->z;
            if (radius > dx * dx + dy * dy + dz * dz)
                ++count;
        }
    }
    return count;
}

int32_t CountCharactersInRectangle(const Vector3 *bounds) {
    shen_name area;
    int32_t count;
    MobjEntry *entry;
    Vector3 corners[4];
    corners[0].x = bounds[0].x;
    corners[0].z = bounds[0].z;
    corners[1].x = bounds[1].x;
    corners[1].z = bounds[0].z;
    corners[2].x = bounds[1].x;
    corners[2].z = bounds[1].z;
    corners[3].x = bounds[0].x;
    corners[3].z = bounds[1].z;
    area = g_areaIdCopy;
    count = 0;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
        const MobjCycle *const cycle = entry->ctx;
        if (cycle->areaID == area && CAME_IsPointInTerrainQuad(&corners[0], &corners[1], &corners[2], &corners[3], &cycle->pos))
            ++count;
    }
    for (entry = g_RunningPrograms; entry; entry = entry->nextDormantProgram) {
        const MobjCycle *const cycle = entry->ctx;
        if (cycle->obj && CAME_IsPointInTerrainQuad(&corners[0], &corners[1], &corners[2], &corners[3], &cycle->pos))
            ++count;
    }
    return count;
}

#endif
