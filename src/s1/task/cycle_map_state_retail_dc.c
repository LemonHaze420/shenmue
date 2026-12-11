#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/cycle_chair_retail_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/cycle_file_retail_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

int32_t gCycleManager = 0;
int32_t numCharactersSimulated = 0;
int32_t g_nearQueueCycleCount = 0;
int32_t g_midQueueCycleCount = 0;
int32_t g_farQueueCycleCount = 0;
int32_t g_promoteListCycleCount = 0;
int32_t g_perFrameNpcWorkCnt = 0;
int32_t g_cycleScriptPopulationLimit = 0;
int8_t g_lastProximityGroup = 0;
int32_t g_cycleConversationHoldActive = 0;
int32_t g_scntReferencedCycleHeld = 0;
int32_t IsDBYO = 0;
int32_t g_cycleOutsideDobuita = 0;
int32_t g_bProcessCharaCycles = 0;
int32_t g_cyclTalkCycleActive = 0;
float g_cycle_distance_check = 0.0f;
float g_fGlobalTurningRadius = 0.0f;
float g_default_turning_box_half_depth_z = 0.0f;
float g_angYoffset = 0.0f;
int16_t g_dynamicTurnCollisionVolumeCount = 0;
int16_t g_steeringIntersectionVolumeCount = 0;

int32_t g_rainModelsReady = 0;
PackSlot *g_rainPackage = nullptr;

bool SelectBranchByFlagsAndDate(MobjData *program, timeContextType_t type, SHEN_CONST TimeContext *time) {
#if MATCHING
    volatile const ConditionRow *condition = ((ConditionRow *)(((SHEN_BYTE *)(program)) + program->conditionsStartOffset));
#else
    const ConditionRow *condition = ((ConditionRow *)(((SHEN_BYTE *)(program)) + program->conditionsStartOffset));
#endif
    int32_t remaining = ((int32_t)(program->conditionCount));
    const int32_t previous = program->currentBranchOfs;
    if (type == XMAS || type == XMAS_WEEKEND) {
        if (program->timetableOffsets[NORMAL] != program->timetableOffsets[XMAS]) {
            type = XMAS;
        } else if (type == XMAS_WEEKEND) {
            type = WEEKEND;
        }
    } else if (type == NEW_YEAR && program->timetableOffsets[NORMAL] == program->timetableOffsets[NEW_YEAR]) {
        type = WEEKEND;
    }
    program->currentBranchOfs = program->timetableOffsets[type];
    for (; remaining > 0; --remaining, ++condition) {
        if (GetScenarioFlagOrStat(11, condition->clearFlagA))
            continue;
        if (condition->clearFlagB && GetScenarioFlagOrStat(11, condition->clearFlagB))
            continue;
        if (condition->endMonth && condition->endDay && !(condition->endMonth > ((int8_t)(time->month))) && !(condition->endDay > ((int8_t)(time->day))))
            continue;
        if (!GetScenarioFlagOrStat(11, condition->setFlagA))
            continue;
        if (condition->setFlagB && !GetScenarioFlagOrStat(11, condition->setFlagB))
            continue;
        if (condition->startMonth && condition->startDay && (condition->startMonth > ((int8_t)(time->month)) || condition->startDay > ((int8_t)(time->day))))
            continue;
        if (condition->dayType < 0) {
            program->currentBranchOfs = program->timetableOffsets[condition->timetable];
            remaining = 0;
        } else if (condition->dayType == type) {
            remaining = 0;
            program->currentBranchOfs = program->timetableOffsets[condition->timetable];
        }
    }
    RelinkCycleProgram(program, 0);
    if (previous == program->currentBranchOfs)
        return false;
    return true;
}

void MoveQueueEntry(MobjEntry *entry, MobjEntry **next, MobjEntry **source, MobjEntry **destination) {
    MobjEntry *const previous = entry->prev_or_backlink;
    if (previous) {
        previous->nextDormantProgram = (*next);
        entry->prev_or_backlink = nullptr;
    } else {
        (*source) = (*next);
    }
    if ((*next))
        (*next)->prev_or_backlink = previous;
    entry->nextDormantProgram = (*destination);
    if ((*destination))
        (*destination)->prev_or_backlink = entry;
    (*destination) = entry;
}

void ResetCycleModelState(MobjCycle *cycle) {
    cycle->environmentSoundBanks[0] = -1;
    cycle->environmentSoundBanks[1] = -1;
    cycle->filename = nullptr;
    cycle->loadedBinHandle = nullptr;
    cycle->modelState = 0;
    cycle->groundTransformMode = 0;
    cycle->obj = nullptr;
    cycle->mot = nullptr;
    cycle->motnSteeringActive = 0;
    cycle->u10.unknownSteeringState = 0;
}

void ZeroFields() {
    if (g_mnrbFile && g_mnrbEntries && g_mnrbFile->entryCount) {
        uint32_t index;
        for (index = 0; index < g_mnrbFile->entryCount; ++index) {
            g_mnrbEntries[index].reservationCount = 0;
            g_mnrbEntries[index].reservations = nullptr;
        }
    }
    if (g_mnrbReservations) {
        size_t index;
        for (index = 0; index < kMnrbReservationCount; index += 3) {
            size_t offset;
            for (offset = 0; offset < 3; ++offset) {
                MnrbReservation *reservation = &(g_mnrbReservations[index + offset]);
                reservation->previous = nullptr;
                reservation->next = nullptr;
                reservation->owner = nullptr;
                reservation->seatOrderKey = 0;
            }
        }
    }
}

void ResetMapCycleQueues() {
    MobjEntry *entry = g_RunningPrograms;
    while (entry) {
        MobjEntry *next = entry->nextDormantProgram;
        ResetCycleModelState(entry->ctx);
        MoveQueueEntry(entry, &(next), &(g_RunningPrograms), &(g_DormantPrograms));
        entry->ctx->moveConfig->currentBranchOfs = 0;
        entry = next;
    }
    g_RunningPrograms = nullptr;
    entry = g_SimSetHead;
    while (entry) {
        MobjEntry *next = entry->nextDormantProgram;
        ResetCycleModelState(entry->ctx);
        MoveQueueEntry(entry, &(next), &(g_SimSetHead), &(g_NearQueue));
        entry = next;
    }
    g_SimSetHead = nullptr;
    entry = g_MidQueue;
    while (entry) {
        MobjEntry *next = entry->nextDormantProgram;
        ResetCycleModelState(entry->ctx);
        MoveQueueEntry(entry, &(next), &(g_MidQueue), &(g_NearQueue));
        entry = next;
    }
    g_MidQueue = nullptr;
    entry = g_FarQueue;
    while (entry) {
        MobjEntry *next = entry->nextDormantProgram;
        ResetCycleModelState(entry->ctx);
        MoveQueueEntry(entry, &(next), &(g_FarQueue), &(g_NearQueue));
        entry = next;
    }
    g_FarQueue = nullptr;
    entry = g_PromoteList;
    while (entry) {
        MobjEntry *next = entry->nextDormantProgram;
        ResetCycleModelState(entry->ctx);
        MoveQueueEntry(entry, &(next), &(g_PromoteList), &(g_NearQueue));
        entry = next;
    }
    g_PromoteList = nullptr;
    entry = g_LoadQueue;
    while (entry) {
        MobjEntry *next = entry->nextDormantProgram;
        ResetCycleModelState(entry->ctx);
        MoveQueueEntry(entry, &(next), &(g_LoadQueue), &(g_NearQueue));
        entry = next;
    }
    g_LoadQueue = nullptr;
}

void ResetAllCycleModelStates() {
    int32_t index;
    const int32_t count = g_MOBJ_num_entries;
    MobjEntry *entry = g_MOBJ_pData;
    for (index = 0; index < count; ++index, ++entry)
        ResetCycleModelState(entry->ctx);
}

void CycleManager_InitializeMapState() {
    g_cm_unk_flag = 1;
    g_cycleManagerFlags = 0;
    ResetMapCycleQueues();
    g_rainModelsReady = 0;
    g_rainPackage = nullptr;
    g_fGlobalTurningRadius = 0.39999998f;
    g_default_turning_box_half_depth_z = 0.0f;
    g_angYoffset = 0.0f;
    g_dynamicTurnCollisionVolumeCount = 0;
    g_steeringIntersectionVolumeCount = 0;
}

void ResetCycleForScheduleRestart(MobjCycle *cycle) {
    ResetCycleModelState(cycle);
    cycle->currentAnimToken = 0;
    cycle->animHandleActive = 0;
    cycle->proximityGroup = 0;
    cycle->create_chara_name[0] = 0;
    if (cycle->taggedPayloadList)
        ReleaseTaggedPayloads(cycle);
    if (cycle->moveObjRuntime) {
        ReleaseDynamicObject(cycle->moveObjRuntime);
        cycle->moveObjRuntime = nullptr;
    }
}

void ClearTaggedPayloadModels() {
    int32_t index;
    for (index = 0; index < kCycleTaggedPayloadPoolSize; index += 2) {
        g_pMOBJ_HeapHead[index].model = nullptr;
        g_pMOBJ_HeapHead[index + 1].model = nullptr;
    }
}

void RecomputeSteeringExtents(MobjCycle *cycle) {
    const MobjData *program;
    if (cycle->moveObjRuntime)
        return;
    if (cycle->motnSteeringActive) {
        cycle->steeringHalfWidth = 0.5f;
        cycle->steeringHalfDepth = 0.0f;
        return;
    }
    program = cycle->moveConfig;
    if (!program)
        return;
    if (program->cycleClassCode == 4 || program->cycleClassCode == 5 || program->cycleClassCode == 6 || program->cycleClassCode == 7) {
        cycle->steeringHalfWidth = program->steeringBodyHalfWidth;
        cycle->steeringHalfDepth = program->steeringBodyHalfDepth;
    } else if (cycle->steeringProfile == 1) {
        cycle->steeringHalfWidth = program->steeringBodyHalfWidth + kCycleSteeringExtraWidth;
        cycle->steeringHalfDepth = program->steeringBodyHalfDepth;
    } else {
        cycle->steeringHalfWidth =
            program->steeringBodyHalfWidth > program->steeringBodyHalfDepth ? program->steeringBodyHalfWidth : program->steeringBodyHalfDepth;
        if (cycle->steeringHalfWidth > kCycleSteeringWidthThreshold)
            cycle->steeringHalfWidth = kCycleSteeringClampedWidth;
        cycle->steeringHalfDepth = 0.0f;
    }
}

void AddIntersectionVolume(float x, float y, float z, uint32_t yaw, float halfWidth, float halfDepth, float yawOffset) {
    IntersectionEntry *volume = g_pIntersectionPtr;
    if (!volume || g_steeringIntersectionVolumeCount >= ((int32_t)(kIntersectionVolumeCapacity)))
        return;
    volume = &volume[g_steeringIntersectionVolumeCount++];
    volume->position.x = x;
    volume->position.y = y;
    volume->position.z = z;
    volume->yaw = yaw;
    volume->halfWidth = halfWidth;
    volume->halfDepth = halfDepth;
    volume->yawOffset = yawOffset;
}

timeContextType_t ConstructTimeContext(TimeContext *time) {
    timeContextType_t type = NORMAL;
    int32_t dayOfWeek;
    shenGetCurrentDateTime(time);
    dayOfWeek = time->dayOfWeek;
    if (dayOfWeek == 0 || dayOfWeek == 6)
        type = WEEKEND;
    if (((int8_t)(time->month)) == 12 && ((int8_t)(time->day)) >= 15 && ((int8_t)(time->day)) <= 25) {
        if (type == WEEKEND)
            type = XMAS_WEEKEND;
        else
            type = XMAS;
    }
    if (((int8_t)(time->month)) == 1 && ((int8_t)(time->day)) >= 1 && ((int8_t)(time->day)) <= 3)
        type = NEW_YEAR;
    return type;
}

void FreeIfDoorOpeningAnim_MobjCycle(MobjCycle *cycle) {
    if (cycle->mot) {
        if (cycle->mot->secondaryAnimId == 0x60b)
            MOTN_ClearSecondaryMotion(cycle->mot);
        if (cycle->mot->mobjCallback == ((void *)(cyclUmbrellaHandCallback)))
            cycle->mot->mobjCallback = nullptr;
        if (cycle->mot->mobjCallbackUser == cycle)
            cycle->mot->mobjCallbackUser = nullptr;
    }
    cycle->motnSteeringActive = 0;
    RecomputeSteeringExtents(cycle);
}

void ClearAllMoveObjChairOccupancy() {
    int32_t group;
    if (!g_mcirCharacterGroups)
        return;
    for (group = 0; group < g_mcirCharacterGroups->count; ++group) {
        int32_t chair;
        McirChairGroup *entry = &(g_mcirCharacterGroups->groups[group]);
        for (chair = 0; chair < entry->chairCount; ++chair) {
            int32_t position;
            McirChair *row = &(entry->chairs[chair]);
            for (position = 0; position < row->positionCount; ++position)
                row->positions[position].occupant = 0;
        }
    }
}

#endif
