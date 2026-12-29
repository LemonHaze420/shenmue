#include "shenmue_dc.h"

#include "s1/task/cycle_man_dc.h"
#include "s1/task/ctrl_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/drwp_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/player_control_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/motion_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/map_frustum_dc.h"
#include "platform/dc/ninja_dc.h"
#define CYCLE_LIST_INSERT_VALUE(name) name
#define ID_VALUE(name) name
#include "common/float_bits_dc.h"

#if defined(SHENMUE_S1_SHC)
#include "s1/task/time_dc.h"
#include "s1/task/mobj_dc.h"
#endif

int32_t GetCurrentTimeAndRefresh() {
    GameDateTime time;
    GameDateTime *const now = &time;
#if defined(SHENMUE_S1_SHC)
    int32_t seconds;
#endif
    shenGetCurrentDateTime(now);
#if defined(SHENMUE_S1_SHC)
    seconds = ((int8_t)(now->hours)) * 3600 + ((int8_t)(now->minutes)) * 60 + ((int8_t)(now->seconds));
#endif
    if (g_cycleCalendarDay != ((int8_t)(now->day)) && !g_LoadQueue) {
        g_cycleCalendarDay = ((int8_t)(now->day));
        RefreshDaySchedules();
    }
#if defined(SHENMUE_S1_SHC)
    return seconds;
#else
    return ((int8_t)(now->hours)) * 3600 + ((int8_t)(now->minutes)) * 60 + ((int8_t)(now->seconds));
#endif
}

void SetCharacterSuspended(Character *character, int32_t suspended) {
    Task *const task = CHAR_GetOwnerTask(character);
    if (!task)
        return;
    if (suspended == 1) {
        CHAR_SetMotionFlags(character, 0, 0);
        HLib_DelayTask(task, 0);
    } else {
        HLib_ResumeTask(task);
        CHAR_SetMotionFlags(character, 0, 1);
    }
}

void SetCharacterTaskSuspended(Character *character, int32_t suspended) {
    Task *const task = CHAR_GetOwnerTask(character);
    if (!task)
        return;
    if (suspended == 1)
        HLib_DelayTask(task, 0);
    else
        HLib_ResumeTask(task);
}

void RefreshDaySchedules() {
    int32_t source;
    int32_t output;
    int32_t index;
    MobjEntry **const sources[4] = {&g_NearQueue, &g_SimSetHead, &g_MidQueue, &g_FarQueue};
    for (source = 0; source < 4; ++source) {
        MobjEntry *entry = *sources[source];
        while (entry) {
    MobjEntry * previous;
    MobjEntry * next;

            if (source)
                ReleaseCycleModel(entry->cycle);
            previous = entry->previous;
            next = entry->nextDormantProgram;
            if (previous) {
                previous->nextDormantProgram = next;
                entry->previous = nullptr;
            } else {
                *sources[source] = next;
            }
            if (next)
                next->previous = previous;
            entry->nextDormantProgram = g_DormantPrograms;
            if (g_DormantPrograms)
                g_DormantPrograms->previous = entry;
            g_DormantPrograms = entry;
            entry = next;
        }
    }
    output = 0;
    for (index = 0; index < g_cycleFileData->count && output < g_cycleArrayCount; ++index) {
        MobjEntry *entry;
        MobjMoveConfigPrefix *const header = ((MobjMoveConfigPrefix *)(((SHEN_BYTE *)(g_cycleFileData)) + g_cycleFileData->programOffsets[index]));
    MobjCycle * cycle;

        entry = &(g_cycleEntries[output]);
        entry->program = ((SHEN_BYTE *)(header)) + header->scheduleOffset;
        cycle = entry->cycle;
        if (header->tag == CYCLE_PROGRAM) {
            cycle->moveConfig = header;
            cycle->currentOpcode = 0;
            cycle->xmResumeState = 0;
            cycle->u3.retained84 = 0;
            cycle->scriptContextValue = 0;
            cycle->taggedPayloadList = nullptr;
            cycle->moveObjectRuntime = nullptr;
            cycle->streamState = 0;
            cycle->loadedBinHandle = nullptr;
            cycle->activeCommand = nullptr;
            cycle->retainedb4 = 0;
            cycle->secondaryMotionId = 0;
            cycle->activeAnimationId = header->initialAnimationId;
            cycle->selectedMotionToken = header->selectedMotionToken;
            cycle->modelIndex = GetHumanIndex((header->identifier));
            InitializeCycleMotionParameters(cycle);
            cycle->position.x = 1000.0f;
            cycle->position.y = 1000.0f;
            cycle->position.z = 1000.0f;
            ++output;
        }
    }
    ProcessInitialSchedules();
}

#define DETACH_CYCLE_ENTRY(entry, next, source, prev) \
    do { \
        prev = (entry)->previous; \
        if (!prev) \
            (*(source)) = next; \
        else { \
            (prev)->nextDormantProgram = next; \
            (entry)->previous = nullptr; \
        } \
        if (next) \
            (next)->previous = prev; \
    } while (0)

#define MOVE_CYCLE_ENTRY(entry, next, source, destination, prev) \
    do { \
        DETACH_CYCLE_ENTRY(entry, next, source, prev); \
        (entry)->nextDormantProgram = (*(destination)); \
        if ((*(destination))) \
            (*(destination))->previous = entry; \
        (*(destination)) = entry; \
    } while (0)

#define APPEND_CYCLE_ENTRY(entry, next, source, destination, prev) \
    do { \
        DETACH_CYCLE_ENTRY(entry, next, source, prev); \
        if (!(*(destination))) \
            (*(destination)) = entry; \
        else { \
            MobjEntry *tail = (*(destination)); \
            while (tail->nextDormantProgram) \
                tail = tail->nextDormantProgram; \
            tail->nextDormantProgram = entry; \
            (entry)->previous = tail; \
        } \
        (entry)->nextDormantProgram = nullptr; \
    } while (0)

#define CYCLE_VISIBLE(cycle, radius) \
    (MT5_TestPrimaryClipSphere(&(cycle)->position, radius) && COLS_TestWorldOcclusionSphere(&(cycle)->position, (cycle)->retained12c))

#define CANCEL_CYCLE_LOAD(entry, next, cycle, target, prev) \
    do { \
        if (g_loadingActive && g_loadedHumanSchedule) { \
            if (PACK_IsReady(((PackSlot *)(g_loadedHumanSchedule)))) { \
                PACK_FreeSlot(((PackSlot *)(g_loadedHumanSchedule))); \
                g_loadedHumanSchedule = nullptr; \
                if ((cycle)->streamState == 1) \
                    MOVE_CYCLE_ENTRY(entry, next, &(g_LoadQueue), &g_RunningPrograms, prev); \
                else \
                    MOVE_CYCLE_ENTRY(entry, next, &(g_LoadQueue), target, prev); \
                (cycle)->streamState = 0; \
                g_loadingActive = 0; \
            } \
        } else { \
            if ((cycle)->streamState == 1) \
                MOVE_CYCLE_ENTRY(entry, next, &(g_LoadQueue), &g_RunningPrograms, prev); \
            else \
                MOVE_CYCLE_ENTRY(entry, next, &(g_LoadQueue), target, prev); \
            (cycle)->streamState = 0; \
        } \
    } while (0)

void ProcessCharaCycles() {
    Character *ryo;
    Vector3 *player;
    Vector3 playerBone;
    int32_t time;
    int32_t rowTime;
    int32_t held;
    int32_t activeCount;
    MobjEntry *entry;
    MobjEntry *next;
    MobjEntry *previous;
    const CycleTimetableRow *row;
    MobjCycle *cycle;
    uint32_t holdAllowed;
    int32_t maximum;
    int32_t index;
    player = &g_cyclePlayerPosition;
    g_bGlobalFlag = 1;
    maximum = DRWP_SetMaximumCharacters(MaxNearNPCs);
    DRWP_SetMaximumCharacters(maximum);
    if (MaxNearNPCs < maximum)
        maximum = MaxNearNPCs;
    CAME_GetEyePosition(&g_cycleEyePosition);
    holdAllowed = SCEN_CycleHoldAllowed();
    ryo = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    BeginTaggedPayloadFrame();
    BeginDynamicObjectFrame();
    activeCount = numCharactersSimulated + g_promoteListCycleCount + g_midQueueCycleCount + g_farQueueCycleCount + g_perFrameNpcWorkCnt;
    g_cycleDormantCount = 0;
    g_nearQueueCycleCount = 0;
    numCharactersSimulated = 0;
    g_promoteListCycleCount = 0;
    g_midQueueCycleCount = 0;
    g_farQueueCycleCount = 0;
    g_perFrameNpcWorkCnt = 0;
    g_cycleScriptCount = 0;
    if (Weather_GetCurrentWeatherEffectMode() == 2)
        g_cycleLoadState = 1;
    else
        g_cycleLoadState = 0;
    if (g_cycleRenderFrame) {
        g_cycleRenderFrame = TickPlayerAvoidance(ryo);
        if (!SCEN_CycleHoldRequested()) {
            SCEN_SetCycleHold(0);
            ryoReleaseControlBlock();
            g_cycleRenderFrame = 0;
        }
    } else if (SCEN_CycleHoldRequested()) {
        if (!g_bGlobalFlag && g_areaIdCopy != SHEN_NAME4('J', 'O', 'M', 'O')) {
            g_cycleRenderFrame = BeginPlayerAvoidance(ryo);
            if (g_cycleRenderFrame)
                SCEN_SetCycleHold(1);
        }
    } else if (!g_cycleActiveFlag && !CVWK_IsSlotActive(((CVWKRuntimeSlot *)(g_cycleCollisionFunction)))) {
        if (g_cycleRetainedFlag) {
            g_cycleCollisionFunction = CVWK_OpenSequenceVoice(((const char *)(((uintptr_t)(g_cycleRetainedFlag)))));
            g_cycleRetainedFlag = 0;
        } else {
            g_cycleActiveFlag = 1;
        }
    }
    {
        float dx, dz;
        dx = player->x, dz = player->z;
        CHAR_GetPosition(ryo, player);

        MOTM_GetWorldNodePosition(ryo, 6, &playerBone);
        dx = dx - player->x, dz = dz - player->z;
        if (0.00043402772f > SHEN_DC_FMAF(dx, dx, dz * dz))
            g_cyclePlayerMoved = 0;
        else
            g_cyclePlayerMoved = 1;
    }
    ResetCollisionObjectCount();
    time = GetCurrentTimeAndRefresh();
    for (entry = g_DormantPrograms; entry;) {
        next = entry->nextDormantProgram;
        row = ((CycleTimetableRow *)(entry->program));
        if (row) {
            rowTime = row->time;
            if (rowTime < time && rowTime != -1) {
                entry->program = (CycleTimetableRow *)(row + 1);
                entry->cycle->commands = row->commands;
                if (ParseCycleCommands(entry, time, 0, 0))
                    MOVE_CYCLE_ENTRY(entry, next, &g_DormantPrograms, &g_NearQueue, previous);
            }
        }
        ++g_cycleDormantCount;
        entry = next;
    }
    if (!g_scntReferencedCycleHeld) {
        g_PromoteList = nullptr;
        for (entry = g_FarQueue; entry;) {
            cycle = entry->cycle;
            next = entry->nextDormantProgram;
            if (ParseCycleCommands(entry, time, 0, 0)) {
                Vector3 *const pos = &cycle->position;
                CHAR_SetLocalPosition(cycle->object, pos);
                if (MT5_TestPrimaryClipSphere(pos, cycle->retained12c) && COLS_TestWorldOcclusionSphere(pos, cycle->retained12c) &&
                    !IsPointWithinSquaredDistance(pos, player, 2.25f)) {
                    if (IsCycleInSimSet(cycle->u3.linkedCycle))
                        MOVE_CYCLE_ENTRY(entry, next, &g_FarQueue, &g_PromoteList, previous);
                } else if (IsPointWithinSquaredDistance(pos, &g_cycleEyePosition, 225.0f) == 0 &&
                    !(MT5_TestPrimaryClipSphere(pos, cycle->retained128) && COLS_TestWorldOcclusionSphere(pos, cycle->retained12c))) {
                    MOVE_CYCLE_ENTRY(entry, next, &g_FarQueue, &g_NearQueue, previous);
                    ReleaseCycleModel(cycle);
                }
            } else {
                MOVE_CYCLE_ENTRY(entry, next, &g_FarQueue, &g_DormantPrograms, previous);
                ReleaseCycleModel(cycle);
            }
            entry = next;
            ++g_farQueueCycleCount;
        }
    }
    entry = g_LoadQueue;
    if (entry) {

        cycle = entry->cycle;
        next = entry->nextDormantProgram;
        if (ParseCycleCommands(entry, time, 0, 0)) {
            Vector3 *const pos = &cycle->position;
            if (MT5_TestPrimaryClipSphere(pos, cycle->retained128) && COLS_TestWorldOcclusionSphere(pos, cycle->retained12c)) {
                if (g_loadingActive && g_loadedHumanSchedule) {
                    if (PACK_IsReady(((PackSlot *)(g_loadedHumanSchedule)))) {
                        if (cycle->streamState) {
                            switch (cycle->streamState) {
                            case 1:
                                MOVE_CYCLE_ENTRY(entry, next, &g_LoadQueue, &g_RunningPrograms, previous);
                                break;
                            case 2:
                            default:
                                MOVE_CYCLE_ENTRY(entry, next, &g_LoadQueue, &g_NearQueue, previous);
                                break;
                            }
                            cycle->streamState = 0;
                            PACK_FreeSlot(((PackSlot *)(g_loadedHumanSchedule)));
                            g_loadedHumanSchedule = nullptr;
                        } else {
                            ResetGroundTransformState(cycle);
                            switch (cycle->moveConfig->cycleClass) {
                            case 4:
                            case 5:
                            case 6:
                                if (MT5_TestPrimaryClipSphere(pos, cycle->retained12c) && COLS_TestWorldOcclusionSphere(pos, cycle->retained12c))
                                    MOVE_CYCLE_ENTRY(entry, next, &g_LoadQueue, &g_MidQueue, previous);
                                else
                                    MOVE_CYCLE_ENTRY(entry, next, &g_LoadQueue, &g_FarQueue, previous);
                                break;
                            default:
                                MOVE_CYCLE_ENTRY(entry, next, &g_LoadQueue, &g_FarQueue, previous);
                                break;
                            }
                            cycle->pack = ((PackSlot *)(g_loadedHumanSchedule));
                            g_loadedHumanSchedule = nullptr;
                            {
                                MapControlData *const currentControl = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                                cycle->object = CHID_Find(currentControl->scenarioTask, (cycle->moveConfig->identifier));
                                if (!cycle->object)
                                    RecordDebugIdentifier((cycle->moveConfig->identifier));
                                cycle->motion = MOTN_getMOTM(cycle->object);
                                if (cycle->motion) {
                                    MOTI_InitializeIdleLook(cycle->motion);
                                    SetTransitionParameters(cycle);
                                    MOTI_SetPendingAnimation(cycle->motion, ((uint16_t)(cycle->activeAnimationId)));
                                    cycle->motion->motionFlags |= 0x10000000U;
                                    if (cycle->secondaryMotionId)
                                        ApplySecondaryMotionCommand(cycle, cycle->secondaryCommand);
                                    CHAR_ResetAttachedSimulation(cycle->object);
                                }
                                cycle->loadedBinHandle = PACK_FindChunk(cycle->pack, MakePackName((cycle->moveConfig->identifier)), PACK_BIN);
                                InitializeCycleFace(cycle);
                                CHAR_SetAttachedControlFlags(cycle->object, 8, 1);
                                ccowDisableCharaFlags(cycle->object, 6);
                                CHAR_SetWorldPosition(cycle->object, pos);
                                CHAR_SetWorldYaw(cycle->object, cycle->desiredPathYaw);
                                SetCharacterSuspended(cycle->object, 1);
                            }
                        }
                        g_loadingActive = 0;
                    }
                } else {

                    if (cycle->streamState) {
                        switch (cycle->streamState) {
                        case 1:
                            MOVE_CYCLE_ENTRY(entry, next, &g_LoadQueue, &g_RunningPrograms, previous);
                            break;
                        case 2:
                        default:
                            MOVE_CYCLE_ENTRY(entry, next, &g_LoadQueue, &g_NearQueue, previous);
                            break;
                        }
                        cycle->streamState = 0;
                    } else if (!PACK_HasValidPack()) {
                        uint32_t total, largest, fragmented;
                        HLib_GetHeapStats(&total, &largest, &fragmented);
                        {
                            KMUINT32 textureTotal, textureLargest;
                            kmGetFreeTextureMem(&textureTotal, &textureLargest);
                            if (largest > 0x32400U && textureLargest > 0x32400U) {
                                g_loadedHumanSchedule =
                                    PACK_LoadHumanByIndex(HUMANS_AFS_Ptr, (uint32_t)cycle->modelIndex * 2U, (uint32_t)cycle->modelIndex * 2U + 1U);
                                if (g_loadedHumanSchedule)
                                    g_loadingActive = 1;
                            }
                        }
                    }
                }
            } else {
                CANCEL_CYCLE_LOAD(entry, next, cycle, &g_NearQueue, previous);
            }
        } else {
            CANCEL_CYCLE_LOAD(entry, next, cycle, &g_DormantPrograms, previous);
        }
        ++g_perFrameNpcWorkCnt;
        if (next) {
            MobjEntry *remaining;
            if (g_LoadQueue == next) {
                next = SortQueueDistancePass(next);
                g_LoadQueue = next;
            } else {
                next = SortQueueDistancePass(next);
                g_LoadQueue->nextDormantProgram = next;
            }
            for (remaining = next; remaining;) {
                MobjEntry *const after = remaining->nextDormantProgram;
                MobjCycle *const pending = remaining->cycle;
                if (!CYCLE_VISIBLE(pending, pending->retained128))
                    MOVE_CYCLE_ENTRY(remaining, after, &g_LoadQueue, &g_NearQueue, previous);
                ++g_perFrameNpcWorkCnt;
                remaining = after;
            }
        }
    }
    if (!g_scntReferencedCycleHeld) {
        const bool loadingEnabled = g_cm_unk_flag != 0;
        {
            entry = g_NearQueue;
            for (; entry;) {
                next = entry->nextDormantProgram;
                cycle = entry->cycle;
                if (!ParseCycleCommands(entry, time, 0, 0))
                    MOVE_CYCLE_ENTRY(entry, next, &g_NearQueue, &g_DormantPrograms, previous);
                else if (loadingEnabled && cycle->areaId == g_areaIdCopy && CYCLE_VISIBLE(cycle, cycle->retained128) && activeCount < 10) {
                    MapControlData *const currentControl = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                    cycle->object = CHID_Find(currentControl->scenarioTask, (cycle->moveConfig->identifier));
                    if (cycle->object) {
                        cycle->motion = MOTN_getMOTM(cycle->object);
                        if (!cycle->motion)
                            RecordDebugIdentifier((cycle->moveConfig->identifier));
                        MOVE_CYCLE_ENTRY(entry, next, &g_NearQueue, &g_FarQueue, previous);
                        cycle->pack = nullptr;
                    } else {
                        APPEND_CYCLE_ENTRY(entry, next, &g_NearQueue, &g_LoadQueue, previous);
                        ++activeCount;
                    }
                }
                ++g_nearQueueCycleCount;
                entry = next;
            }
        }
    }
    g_scntReferencedCycleHeld = 0;
    for (entry = g_SimSetHead; entry;) {
        next = entry->nextDormantProgram;
        cycle = entry->cycle;
        held = 0;
        if (holdAllowed) {
            if (SCEN_GetCharacterReferenceList((cycle->moveConfig->identifier))) {
                held = 1;
                cycle->xmResumeState = 1;
                g_scntReferencedCycleHeld = 1;
            }
        } else {
            g_cycleConversationHoldActive = 0;
        }
        if (!held && cycle->xmResumeState) {
            if (!holdAllowed)
                cycle->xmResumeState = 0;
            held = 1;
        }
        if (ParseCycleCommands(entry, time, 1, held)) {
            const bool keep = (cycle->areaId == g_areaIdCopy && CYCLE_VISIBLE(cycle, cycle->retained12c)) || held ||
                IsPointWithinSquaredDistance(&cycle->position, player, 16.0f);
            if (!keep && cycle->currentOpcode != 14) {
                if (cycle->streamState) {
                    if (cycle->streamState == 1)
                        MOVE_CYCLE_ENTRY(entry, next, &g_SimSetHead, &g_RunningPrograms, previous);
                    else
                        MOVE_CYCLE_ENTRY(entry, next, &g_SimSetHead, &g_NearQueue, previous);
                    cycle->streamState = 0;
                    ReleaseCycleModel(cycle);
                } else {
                    MOVE_CYCLE_ENTRY(entry, next, &g_SimSetHead, &g_FarQueue, previous);
                    SetCharacterSuspended(cycle->object, 1);
                }
            }
            ++numCharactersSimulated;
        } else if (cycle->currentOpcode != 14) {
            if (cycle->streamState == 1)
                MOVE_CYCLE_ENTRY(entry, next, &g_SimSetHead, &g_RunningPrograms, previous);
            else
                MOVE_CYCLE_ENTRY(entry, next, &g_SimSetHead, &g_DormantPrograms, previous);
            cycle->streamState = 0;
            ReleaseCycleModel(cycle);
        }
        entry = next;
    }
    g_SimSetHead = SortQueueByDistance(g_SimSetHead);
    numCharactersSimulated = 0;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram)
        if (entry->cycle->u14.modelState || entry->cycle->xmResumeState)
            ++numCharactersSimulated;
    index = 0;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram, ++index) {
        cycle = entry->cycle;
        if (cycle->u14.modelState || cycle->xmResumeState) {
            if (index >= maximum) {
                const float opacity = cycle->object->renderOpacity - 0.099999994f;
                if (opacity < 0.0f && !cycle->xmResumeState) {
                    cycle->u14.modelState = 0;
                    SetCharacterSuspended(cycle->object, 1);
                    cycle->object->renderOpacity = 0.0f;
                } else {
                    cycle->object->renderOpacity = opacity;
                }
            }
        } else if (numCharactersSimulated < maximum) {
            SetCharacterSuspended(cycle->object, 0);
            cycle->u14.modelState = 1;
            CHAR_SetWorldPosition(cycle->object, &cycle->position);
            CHAR_SetWorldYaw(cycle->object, cycle->desiredPathYaw);
            ++numCharactersSimulated;
        }
        if (cycle->u14.modelState) {
            if (g_cycleLoadState)
                DebugUpdateNoOp();
            if (cycle->taggedPayloadList)
                SubmitTaggedPayloads(cycle->object, cycle);
            if (cycle->moveObjectRuntime)
                SubmitVehicleRuntime(cycle);
        } else {
            SetCharacterSuspended(cycle->object, 1);
            cycle->object->renderOpacity = 0.0f;
            ++g_midQueueCycleCount;
        }
    }
    {
        entry = g_PromoteList;
        for (; entry;) {
            next = entry->nextDormantProgram;
            cycle = entry->cycle;
            MOVE_CYCLE_ENTRY(entry, next, &g_PromoteList, &g_SimSetHead, previous);
            SetCharacterTaskSuspended(cycle->object, 0);
            CHAR_SetWorldPosition(cycle->object, &cycle->position);
            CHAR_SetWorldYaw(cycle->object, cycle->desiredPathYaw);
            cycle->object->renderOpacity = 0.0f;
            cycle->u14.modelState = 0;
            ++g_promoteListCycleCount;
            entry = next;
        }
    }
    {
        entry = g_MidQueue;
        for (; entry;) {
            next = entry->nextDormantProgram;
            cycle = entry->cycle;
            if (!ParseCycleCommands(entry, time, 0, 0)) {
                MOVE_CYCLE_ENTRY(entry, next, &g_MidQueue, &g_DormantPrograms, previous);
                ReleaseCycleModel(cycle);
            } else if (!CYCLE_VISIBLE(cycle, cycle->retained12c)) {
                MOVE_CYCLE_ENTRY(entry, next, &g_MidQueue, &g_FarQueue, previous);
                SetCharacterSuspended(cycle->object, 1);
            }
            ++g_midQueueCycleCount;
            entry = next;
        }
    }
    if (g_PromoteList) {
        if (!g_MidQueue)
            g_MidQueue = g_PromoteList;
        else {
            MobjEntry *tail = g_MidQueue;
            while (tail->nextDormantProgram)
                tail = tail->nextDormantProgram;
            tail->nextDormantProgram = g_PromoteList;
            g_PromoteList->previous = tail;
        }
    }
    {
        entry = g_RunningPrograms;
        for (; entry; entry = entry->nextDormantProgram) {
            cycle = entry->cycle;
            if (cycle->object)
                CHAR_GetPosition(cycle->object, &cycle->position);
            if (!holdAllowed)
                g_cycleConversationHoldActive = 0;
            else if (SCEN_GetCharacterReferenceList((cycle->moveConfig->identifier)))
                g_cycleConversationHoldActive = 1;
            ++g_cycleScriptCount;
        }
    }
}
#undef MOVE_CYCLE_ENTRY
#undef APPEND_CYCLE_ENTRY
#undef DETACH_CYCLE_ENTRY
#undef CANCEL_CYCLE_LOAD
#undef CYCLE_VISIBLE

uint32_t IsPointWithinSquaredDistance(const Vector3 *first, const Vector3 *second, float squaredDistance) {
    const float dx = first->x - second->x;
    const float dy = first->y - second->y;
    const float dz = first->z - second->z;
#if defined(SHENMUE_S1_SHC)
    return dx * dx + dy * dy + dz * dz < squaredDistance ? 1U : 0U;
#else
    const float distance = SHEN_DC_FMAF(dz, dz, SHEN_DC_FMAF(dx, dx, dy * dy));
    return squaredDistance > distance ? 1U : 0U;
#endif
}

static MobjEntry *SortCycleQueue(MobjEntry *head, bool simulated) {
    Vector3 eye;
    MobjEntry *entry;
    int32_t pass;
    MobjEntry *current;
    if (!head || !head->nextDormantProgram || (simulated && head == head->nextDormantProgram))
        return head;
    eye = g_cycleEyePosition;
    for (entry = head; entry; entry = entry->nextDormantProgram) {
        float dy, dx, dz;
        MobjCycle *const cycle = entry->cycle;
        dy = cycle->position.y - eye.y, dx = cycle->position.x - eye.x, dz = cycle->position.z - eye.z;
        cycle->u5.cameraSortDistanceSq = SHEN_DC_FMAF(dz, dz, SHEN_DC_FMAF(dx, dx, dy * dy));
    }
    pass = 0;
    for (current = head; current;) {
        const MobjCycle *best = current->cycle;
        MobjEntry *const before = current->previous;
        { MobjEntry *entry = current->nextDormantProgram;
for (; entry; entry = entry->nextDormantProgram) {
            if (!(best->u5.cameraSortDistanceSq > entry->cycle->u5.cameraSortDistanceSq))
                continue;
            {
MobjEntry *const previous = entry->previous;
            MobjEntry *const old = current;
            MobjEntry *const next = current->nextDormantProgram;
            current = entry;
            if (old == previous)
                old->previous = entry;
            else {
                old->previous = previous;
                previous->nextDormantProgram = old;
            }
            old->nextDormantProgram = entry->nextDormantProgram;
            if (old->nextDormantProgram)
                old->nextDormantProgram->previous = old;
            entry->previous = before;
            if (simulated && before)
                before->nextDormantProgram = entry;
            if (entry == next)
                entry->nextDormantProgram = old;
            else {
                entry->nextDormantProgram = next;
                next->previous = entry;
            }
            best = entry->cycle;
            entry = old;
            if (!pass)
                head = current;

}
}
}
        if (!simulated)
            break;
        ++pass;
        current = current->nextDormantProgram;
    }
    return head;
}

MobjEntry *SortQueueDistancePass(MobjEntry *head) {
    return SortCycleQueue(head, false);
}

MobjEntry *SortQueueByDistance(MobjEntry *head) {
    return SortCycleQueue(head, true);
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/drwp_dc.h"
#include "s1/task/cycle_file_retail_dc.h"
#include "s1/task/cycle_shutter_retail_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/legacy_renderer_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/map_frustum_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/cycle_human_packages_dc.h"
#include "s1/collision_dc.h"
#include "s1/face_dc.h"
#include "s1/initialization_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/osage_dc.h"
#include "s1/task/wexe_dc.h"
#include "platform/dc/ninja_dc.h"
#include <mathf.h>

Vector3 g_cycleEyePosition = SHEN_ZERO;
CyclePlayerCollision g_cyclePlayerCollision = SHEN_ZERO;
int32_t g_cyclePlayerMoved = 0;
int32_t g_cycleDormantCount = 0;
int32_t g_cycleScriptCount = 0;
const int32_t *g_cycleCollisionFunction = nullptr;

void AttachEntityAndInitCycle(Character *character, int32_t hidden) {
    Task *const task = CHAR_GetOwnerTask(character);
    if (!task)
        return;
    if (hidden == 1) {
        CHAR_SetMotionFlags(character, 0, 0);
        HLib_DelayTask(task, 0);
    } else {
        HLib_ResumeTask(task);
        CHAR_SetMotionFlags(character, 0, 1);
    }
}

int32_t Weather_ProcessRain();
void AttachEntityAndInitCycle(Character *character, int32_t hidden);
void MaterializeCycle(MobjCycle *cycle, int32_t raining);
void InitializeLoadedCycleMotion(MobjCycle *cycle);
bool IsVehicleCycleBlocked(MobjCycle *cycle);
void UpdateShopShutters();
uint32_t GetHumanResourceBytes(int32_t index);
void HideVehicleNode(Character *character, int32_t node);
void PublishVisibleMoveObject(MobjCycle *cycle);
void PublishVisibleParkedMoveObjects();
void AppendParkedVehicleSteeringVolumes();
void UpdateDobuitaContainment();
void UpdateClass6DoorNodes();
void UpdateVehicleWheelNodes(MobjEntry *entry);
int32_t GetBikeSoundsForArea(MobjCycle *cycle);

void ApplyUmbrellaWalk(MobjCycle *cycle);
void MOTM_ResetCycleRequests(Character *character);

uint32_t GetHumanResourceBytes(int32_t index) {
    const uint32_t *sizes;
    if (HumansIndexTable->count <= index)
        return 0x28400;
    sizes = ((const uint32_t *)(HumansIndexTable->identifiers + HumansIndexTable->count));
    return sizes[index] + 0xc18U;
}

void MOTM_ResetCycleRequests(Character *character) {
#if defined(SHENMUE_S1_SHC)
    MotionManagerWork *const work = (MotionManagerWork *)GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM));
    MotionInformationWork *const motion = &work->motion;
#else
    MotionInformationWork *const motion = MOTN_getMOTM(character);
#endif
    MOTM_ClearMovementRequests(character);
    MOTI_ResetKeepingPrimaryBuffers(motion);
}

void ApplyUmbrellaWalk(MobjCycle *cycle) {
    int32_t useDefault;
    if (!cycle->currentAnimToken) {
        if (!cycle->mot)
            return;
        if (cycle->mot->secondaryAnimId)
            MOTN_ClearSecondaryMotion(cycle->mot);
        useDefault = 1;
    } else {
        if (!cycle->animHandleActive)
            return;
        if (cycle->mot)
            MOTN_ClearSecondaryMotion(cycle->mot);
        useDefault = 0;
    }
    if (StartUmbrellaOverlay(cycle, useDefault))
        RecomputeSteeringExtents(cycle);
}

#if defined(SHENMUE_S1_SHC)
int32_t ResolveCycleRainModels(void) {
    static const shen_name names[] = {
        SHEN_NAME4('R', 'A', 'I', 'N'), SHEN_NAME4('R', 'A', 'I', '2'), SHEN_NAME4('R', 'A', 'I', '1'), SHEN_NAME4('R', 'A', 'I', '3')};
    int32_t index;
    for (index = 0; index < 4; ++index) {
        Character *const character = CHID_Find(((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->scenarioTask, SHEN_NAME_VALUE(names[index]));
        if (!character)
            return 0;
        g_rainStateModels[index] = character->model;
        if (!g_rainStateModels[index])
            return 0;
    }
    return 1;
}
#else
void LoadCycleRainPackage(void);
int32_t Weather_ProcessRain() {
    if (Weather_GetCurrentWeatherEffectMode() != 2 || WEXE_GetRainIntensity() < 0.14999999f)
        return 0;
    if (g_rainModelsReady)
        return 1;
    if (!g_rainPackage) {
        if (!PACK_HasValidPack() && !g_rainPackage) {
            LoadCycleRainPackage();
        }
    } else if (PACK_IsValidSlot(g_rainPackage)) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (CHID_Find(control->scenarioTask, SHEN_NAME4('R', 'A', 'I', 'N'))) {
            const shen_name names[] = {
                SHEN_NAME4('R', 'A', 'I', 'N'), SHEN_NAME4('R', 'A', 'I', '2'), SHEN_NAME4('R', 'A', 'I', '1'), SHEN_NAME4('R', 'A', 'I', '3')};
            int32_t index = 0;
            for (; index < 4; ++index) {
                Character *const character = CHID_Find(control->scenarioTask, SHEN_NAME_VALUE(names[index]));
                if (!character)
                    break;
                g_rainStateModels[index] = character->model;
                if (!character->model)
                    break;
            }
            g_rainModelsReady = index == 4;
        }
    }
    return 0;
}
#endif

#if !defined(SHENMUE_S1_SHC)
MobjEntry *SortCycleQueue(MobjEntry *head, int32_t simulated) {
    uint16_t yaw;
    float x;
    float y;
    float z;
    MobjEntry *entry;
    int32_t pass;
    MobjEntry *current;
    if (!head || !head->nextDormantProgram || (simulated && head == head->nextDormantProgram))
        return head;
    yaw = ((uint16_t)(g_cameState.yaw));
    x = SHEN_FMA(3.0f, sin_fixed16(((int16_t)(yaw))), g_cycleEyePosition.x);
    y = g_cycleEyePosition.y;
    z = g_cycleEyePosition.z - 3.0f * cos_fixed16(yaw);
    for (entry = head; entry; entry = entry->nextDormantProgram) {
        int32_t kind;
        float dx;
        float dy;
        float dz;
        float distance;
        MobjCycle *const cycle = entry->ctx;
        kind = ((int32_t)(cycle->moveConfig->cycleClassCode));
        dx = cycle->pos.x - x, dy = cycle->pos.y - y, dz = cycle->pos.z - z;
        distance = SHEN_FMA(dz, dz, SHEN_FMA(dx, dx, dy * dy));
        if (kind == 6)
            cycle->cameraSortDistanceSq = 0.5f;
        else if (kind == 4 || kind == 5 || kind == 7)
            cycle->cameraSortDistanceSq = cycle->currentOpcode != CycleOpcode_DriveVehiclePath2D && distance < 225.0f ? 1.0f : distance;
        else
            cycle->cameraSortDistanceSq = distance;
    }
    pass = 0;
    for (current = head; current;) {
        const MobjCycle *best = current->ctx;
        MobjEntry *const before = current->prev_or_backlink;
        for (entry = current->nextDormantProgram; entry; entry = entry->nextDormantProgram) {
            MobjEntry *previous;
            MobjEntry *old;
            MobjEntry *next;
            if (!(best->cameraSortDistanceSq > entry->ctx->cameraSortDistanceSq))
                continue;
            previous = entry->prev_or_backlink;
            old = current;
            next = current->nextDormantProgram;
            current = entry;
            if (old == previous)
                old->prev_or_backlink = entry;
            else {
                old->prev_or_backlink = previous;
                previous->nextDormantProgram = old;
            }
            old->nextDormantProgram = entry->nextDormantProgram;
            if (old->nextDormantProgram)
                old->nextDormantProgram->prev_or_backlink = old;
            entry->prev_or_backlink = before;
            if (simulated && before)
                before->nextDormantProgram = entry;
            if (entry == next)
                entry->nextDormantProgram = old;
            else {
                entry->nextDormantProgram = next;
                next->prev_or_backlink = entry;
            }
            best = entry->ctx;
            entry = old;
            if (!pass)
                head = current;
        }
        if (!simulated)
            break;
        ++pass;
        current = current->nextDormantProgram;
    }
    return head;
}
#endif

bool IsCycleInSimSet(const MobjCycle *cycle) {
    MobjEntry *entry;
    if (!cycle)
        return true;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram)
        if (cycle == entry->ctx)
            return true;
    return false;
}

#if defined(SHENMUE_S1_SHC)
#include "platform/dc/sdk_dc.h"

#define UPDATE_CYCLE_SORT_DISTANCES(head) \
    { \
        int32_t yaw; \
        float x; \
        float y; \
        float z; \
        MobjEntry *entry; \
        yaw = ReturnCurrentFixed16Angle(); \
        x = g_cycleEyePosition.x + 3.0f * SinFixed(yaw); \
        y = g_cycleEyePosition.y; \
        z = g_cycleEyePosition.z - 3.0f * CosFixed(yaw); \
        for (entry = head; entry; entry = entry->nextDormantProgram) { \
            MobjCycle *const cycle = entry->ctx; \
            const Vector3 *position; \
            float dx; \
            float dy; \
            float dz; \
            switch (cycle->moveConfig->cycleClassCode) { \
            case 6: \
                cycle->cameraSortDistanceSq = 0.5f; \
                break; \
            case 4: \
            case 5: \
            case 7: \
                position = &cycle->pos; \
                dy = position->y - y; \
                dx = position->x - x; \
                dz = position->z - z; \
                cycle->cameraSortDistanceSq = dx * dx + dy * dy + dz * dz; \
                if ((int16_t)cycle->currentOpcode != CycleOpcode_DriveVehiclePath2D && cycle->cameraSortDistanceSq < 225.0f) \
                    cycle->cameraSortDistanceSq = 1.0f; \
                break; \
            default: \
                position = &cycle->pos; \
                dy = position->y - y; \
                dx = position->x - x; \
                dz = position->z - z; \
                cycle->cameraSortDistanceSq = dx * dx + dy * dy + dz * dz; \
                break; \
            } \
        } \
    }

MobjEntry *SortQueueDistancePass(MobjEntry *head) {
    MobjEntry *entry;
    MobjCycle *best;
    MobjEntry *before;
    if (!head || !head->nextDormantProgram)
        return head;
    UPDATE_CYCLE_SORT_DISTANCES(head);
    best = head->ctx;
    before = head->prev_or_backlink;
    for (entry = head->nextDormantProgram; entry; entry = entry->nextDormantProgram) {
        MobjEntry *old;
        MobjEntry *next;
        if (!(best->cameraSortDistanceSq > entry->ctx->cameraSortDistanceSq))
            continue;
        old = head;
        next = head->nextDormantProgram;
        head = entry;
        if (old == entry->prev_or_backlink)
            old->prev_or_backlink = entry;
        else {
            old->prev_or_backlink = entry->prev_or_backlink;
            old->prev_or_backlink->nextDormantProgram = old;
        }
        old->nextDormantProgram = entry->nextDormantProgram;
        if (old->nextDormantProgram)
            old->nextDormantProgram->prev_or_backlink = old;
        head->prev_or_backlink = before;
        if (head == next)
            head->nextDormantProgram = old;
        else {
            head->nextDormantProgram = next;
            next->prev_or_backlink = head;
        }
        best = head->ctx;
        entry = old;
    }
    return head;
}

MobjEntry *SortQueueByDistance(MobjEntry *head) {
    MobjEntry *entry;
    int32_t pass;
    MobjEntry *current;
    if (!head || head == head->nextDormantProgram || !head->nextDormantProgram)
        return head;
    UPDATE_CYCLE_SORT_DISTANCES(head);
    pass = 0;
    for (current = head; current; current = current->nextDormantProgram, ++pass) {
        MobjCycle *best = current->ctx;
        for (entry = current->nextDormantProgram; entry; entry = entry->nextDormantProgram) {
            MobjEntry *before;
            MobjEntry *old;
            MobjEntry *next;
            if (!(best->cameraSortDistanceSq > entry->ctx->cameraSortDistanceSq))
                continue;
            old = current;
            before = current->prev_or_backlink;
            next = current->nextDormantProgram;
            current = entry;
            if (old == entry->prev_or_backlink)
                old->prev_or_backlink = entry;
            else {
                old->prev_or_backlink = entry->prev_or_backlink;
                old->prev_or_backlink->nextDormantProgram = old;
            }
            old->nextDormantProgram = entry->nextDormantProgram;
            if (old->nextDormantProgram)
                old->nextDormantProgram->prev_or_backlink = old;
            current->prev_or_backlink = before;
            if (before)
                before->nextDormantProgram = current;
            if (current == next)
                current->nextDormantProgram = old;
            else {
                current->nextDormantProgram = next;
                next->prev_or_backlink = current;
            }
            best = current->ctx;
            entry = old;
            if (!pass)
                head = current;
        }
    }
    return head;
}
#undef UPDATE_CYCLE_SORT_DISTANCES
#endif

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/cycle_man_dc.h"

bool GetCycleFlagForSpecificChara(uint32_t token) {
    const MobjCycle *const cycle = FindCycleByIdentifier(token);
    return cycle && cycle->motnSteeringActive != 0;
}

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

#if !defined(SHENMUE_TARGET_WHATS_DC)
uint32_t IsDoorOrDefaultMode(uint32_t identifier) {
    const MobjCycle *cycle;
    if (identifier == SHEN_NAME_VALUE(CYCLE_DOOR))
        return 1;
    cycle = FindCycleByIdentifier(identifier);
    return cycle && cycle->modeValue == 2 ? 1U : 0U;
}
#endif

#endif
