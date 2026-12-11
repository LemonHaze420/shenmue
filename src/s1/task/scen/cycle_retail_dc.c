#include "shenmue_dc.h"
#include "s1/task/scen/arguments_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"

void ParseForScript(uint32_t identifier, int32_t enabled) {
    MobjEntry *entry;
    MobjEntry *next;
    MobjCycle *cycle;
    TimeContext time;
    timeContextType_t type;
    if (enabled) {
        entry = g_DormantPrograms;
        if (entry) {
            while (entry) {
                next = entry->nextDormantProgram;
                cycle = entry->ctx;
                if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                    MoveQueueEntry(entry, &next, &g_DormantPrograms, &g_RunningPrograms);
                    return;
                }
                entry = next;
            }
        }
        entry = g_NearQueue;
        if (entry) {
            while (entry) {
                next = entry->nextDormantProgram;
                cycle = entry->ctx;
                if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                    MoveQueueEntry(entry, &next, &g_NearQueue, &g_RunningPrograms);
                    return;
                }
                entry = next;
            }
        }
        entry = g_SimSetHead;
        if (entry) {
            while (entry) {
                next = entry->nextDormantProgram;
                cycle = entry->ctx;
                if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                    ReleaseCycleModel(cycle);
                    MoveQueueEntry(entry, &next, &g_SimSetHead, &g_RunningPrograms);
                    return;
                }
                entry = next;
            }
        }
        entry = g_PromoteList;
        if (entry) {
            while (entry) {
                next = entry->nextDormantProgram;
                cycle = entry->ctx;
                if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                    ReleaseCycleModel(cycle);
                    MoveQueueEntry(entry, &next, &g_PromoteList, &g_RunningPrograms);
                    return;
                }
                entry = next;
            }
        }
        entry = g_MidQueue;
        if (entry) {
            while (entry) {
                next = entry->nextDormantProgram;
                cycle = entry->ctx;
                if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                    ReleaseCycleModel(cycle);
                    MoveQueueEntry(entry, &next, &g_MidQueue, &g_RunningPrograms);
                    return;
                }
                entry = next;
            }
        }
        entry = g_LoadQueue;
        if (entry) {
            cycle = entry->ctx;
            if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                cycle->loadQueueDisposition = 1;
                return;
            }
            entry = entry->nextDormantProgram;
            while (entry) {
                next = entry->nextDormantProgram;
                cycle = entry->ctx;
                if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                    MoveQueueEntry(entry, &next, &g_LoadQueue, &g_RunningPrograms);
                    return;
                }
                entry = next;
            }
        }
        entry = g_FarQueue;
        if (entry) {
            while (entry) {
                next = entry->nextDormantProgram;
                cycle = entry->ctx;
                if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                    ReleaseCycleModel(cycle);
                    MoveQueueEntry(entry, &next, &g_FarQueue, &g_RunningPrograms);
                    return;
                }
                entry = next;
            }
        }
    } else {
        entry = g_RunningPrograms;
        if (entry) {
            while (entry) {
                next = entry->nextDormantProgram;
                cycle = entry->ctx;
                if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                    if (cycle->loadedBinHandle)
                        cycle->loadedBinHandle = nullptr;
                    MoveQueueEntry(entry, &next, &g_RunningPrograms, &g_DormantPrograms);
                    type = ConstructTimeContext(&time);
                    SelectBranchByFlagsAndDate(entry->ctx->moveConfig, type, &time);
                    ResetCycleForScheduleRestart(entry->ctx);
                    Update(entry);
                    return;
                }
                entry = next;
            }
        }
    }
}

void Script_CycleManagerUtils(ScenarioContext *context, void *rawParams) {
    int32_t simulated;
    uint32_t result;
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    simulated = numCharactersSimulated;
    result = 0;
    switch (words[0]) {
    case 0:
        SHEN_NAME_VALUE(g_areaIdCopy) = words[3];
        Setup(((const char *)words[1]), ((const char *)words[2]));
        result = 1;
        break;
    case 1:
        if (CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, words[1]))
            result = 1;
        break;
    case 2:
        SetLoadingEnabled(((int32_t)words[1]));
        result = 1;
        break;
    case 3:
        ReclaimLoadedModels();
        result = 1;
        break;
    case 4:
        if (!words[2])
            ReleaseFukuChairForArea();
        ParseForScript(words[1], ((int32_t)words[2]));
        result = 1;
        break;
    case 5:
        result = ((uint32_t)(SetCyclePtrByCharaID(words[1])));
        break;
    case 6:
        result = ((uint32_t)(GetNextTaskPointer(((PackSlot *)words[1]))));
        break;
    case 7:
        ReleaseHumanPack(((PackSlot *)words[1]));
        result = 1;
        break;
    case 8:
        if (words[1]) {
            if (!gCycleManager) {
                gCycleManager = 1;
                ProcessCycle(1);
            }
        } else if (gCycleManager) {
            gCycleManager = 0;
        }
        result = 1;
        break;
    case 9:
        result = IsCharacterWalking(words[1]);
        break;
    case 10:
        result = ((uint32_t)(GetCharacterAnimation(words[1])));
        break;
    case 11:
        result = IsCharacterActionReady(words[1]);
        break;
    case 12:
        result = ((uint32_t)(GetCharacterCycleClass(words[1])));
        break;
    case 13:
        result = SetScriptContextValue(words[1], ((int32_t)words[2]));
        break;
    case 14:
        result = SetTimeFlag(words[1], ((const int16_t *)words[2]));
        break;
    case 15:
        result = ((uint32_t)(g_nearQueueCycleCount)) + ((uint32_t)(simulated)) + ((uint32_t)(g_perFrameNpcWorkCnt)) + ((uint32_t)(g_farQueueCycleCount)) +
            ((uint32_t)(g_midQueueCycleCount)) + ((uint32_t)(g_promoteListCycleCount));
        break;
    case 16:
        result = ((uint32_t)(simulated < g_cycleScriptPopulationLimit ? simulated : g_cycleScriptPopulationLimit));
        break;
    case 17:
        result = ((uint32_t)(GetEntryScriptContextValue(words[1])));
        break;
    case 18:
        ReclaimLoadedModels();
        ReclaimActiveModels();
        result = 1;
        break;
    case 19:
        result = ((uint32_t)(CountCharactersInRadius(((const Vector3 *)words[1]), *((const float *)&words[2]))));
        break;
    case 20:
        result = ((uint32_t)(CountCharactersInRectangle(((const Vector3 *)words[1]))));
        break;
    case 21:
        ParseProgramForChara(words[1], ((int32_t)words[2]));
        break;
    case 22:
        g_fGlobalTurningRadius = *((const float *)&words[1]);
        g_default_turning_box_half_depth_z = *((const float *)&words[2]);
        g_angYoffset = *((const float *)&words[3]);
        break;
    case 23:
        BeginScriptTransformOverride(words[1]);
        break;
    case 24:
        EndScriptTransformOverride(words[1]);
        break;
    case 25:
        SetScriptTransformOverridePosition(words[1], *((const float *)&words[2]), *((const float *)&words[3]), *((const float *)&words[4]), ((int32_t)words[5]));
        break;
    case 26:
        SetScriptTransformOverrideAnimation(words[1], words[2]);
        break;
    case 27:
        result = ((uint32_t)(ParseForScript_InternalForHuman(words[1])));
        break;
    case 28:
        g_cycleLoadSettleFrameCounter = 0;
        break;
    case 29:
        result = PollLoadPending();
        break;
    case 30:
        result = IsDoorOrDefaultMode(words[1]);
        break;
    case 31:
        AddIntersectionVolume(*((const float *)&words[1]), *((const float *)&words[2]), *((const float *)&words[3]), words[4], *((const float *)&words[5]), *((const float *)&words[6]), *((const float *)&words[7]));
        break;
    case 600:
        result = ((uint32_t)(((int32_t)(GetCharacterMotionFraction(words[1], 1) * 100.0f))));
        break;
    case 601:
        result = ((uint32_t)(((int32_t)(GetCharacterMotionFraction(words[1], ((int32_t)words[2])) * 100.0f))));
        break;
    case 602:
        SetMorsRequest(words[1], ((int32_t)words[2]));
        break;
    case 666:
        result = GetMorsDeadline(words[1]);
        break;
    }
    SCEN_WriteAccumulatorWord(context, result);
}

#endif
