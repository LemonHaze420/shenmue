#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"
#include <mathf.h>

MobjEntry *g_scenarioIterator;
int32_t g_scenarioIteratorPhase;
shen_name g_areaIdCopy;
int32_t g_cycleLoadSettleFrameCounter;
MobjEntry *g_collisionIterator;
int16_t g_steeringIntersectionIndex;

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

#if !defined(SHENMUE_S1_SHC)

void ReleaseFukuChairForArea() {
    if (g_areaIdCopy == AREA_JHD0)
        KDAN_RemoveOccupancy(-1, CYCLE_FUKU);
}
#endif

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
            if (!cycle->obj || cycle->xmResumeState || g_scenarioIteratorPhase)
                opacity = fullOpacity;
            else
                opacity = cycle->obj->renderOpacity;
            if (cycle->loadedBinHandle && opacity > kScenarioMinimumOpacity) {
                if (cycle->scriptContextValue != -999 && ready(cycle)) {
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

#if defined(SHENMUE_S1_SHC)
void ReleaseFukuChairForArea() {
    if (g_areaIdCopy == AREA_JHD0)
        KDAN_RemoveOccupancy(-1, CYCLE_FUKU);
}
#endif

#endif
