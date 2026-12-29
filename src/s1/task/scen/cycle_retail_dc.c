#include "shenmue_dc.h"
#include "s1/task/scen/arguments_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/motion_manager_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/task/scen/retail_dc.h"

void SetLoadingEnabled(int32_t enabled) {
    if (enabled)
        g_cm_unk_flag = 1;
    else {
        MobjEntry *entry;
        MobjEntry *next;
        g_cm_unk_flag = 0;
        entry = g_LoadQueue;
        if (entry) {
            next = entry->nextDormantProgram;
            if (g_loadingActive)
                entry->ctx->loadQueueDisposition = 2;
            else
                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_NearQueue);
            entry = next;
            while (entry) {
                next = entry->nextDormantProgram;
                MoveQueueEntry(entry, &next, &g_LoadQueue, &g_NearQueue);
                entry = next;
            }
        }
    }
}

int32_t GetLoadingEnabled(void) {
    return g_cm_unk_flag;
}

void ReclaimLoadedModels(void) {
    MobjEntry *entry;
    MobjEntry *next;
    entry = g_FarQueue;
    if (entry) {
        while (entry) {
            next = entry->nextDormantProgram;
            ReleaseCycleModel(entry->ctx);
            MoveQueueEntry(entry, &next, &g_FarQueue, &g_NearQueue);
            entry = next;
        }
    }
    entry = g_MidQueue;
    if (entry) {
        while (entry) {
            next = entry->nextDormantProgram;
            ReleaseCycleModel(entry->ctx);
            MoveQueueEntry(entry, &next, &g_MidQueue, &g_NearQueue);
            entry = next;
        }
    }
}

void ReclaimActiveModels(void) {
    MobjEntry *entry;
    MobjEntry *next;
    entry = g_SimSetHead;
    if (entry) {
        while (entry) {
            if (entry->ctx && entry->ctx->obj)
                RemoveRenderCallbacksForParameter(entry->ctx->obj);
            next = entry->nextDormantProgram;
            ReleaseCycleModel(entry->ctx);
            MoveQueueEntry(entry, &next, &g_SimSetHead, &g_NearQueue);
            entry = next;
        }
    }
    entry = g_PromoteList;
    if (entry) {
        while (entry) {
            if (entry->ctx && entry->ctx->obj)
                RemoveRenderCallbacksForParameter(entry->ctx->obj);
            next = entry->nextDormantProgram;
            ReleaseCycleModel(entry->ctx);
            MoveQueueEntry(entry, &next, &g_PromoteList, &g_NearQueue);
            entry = next;
        }
    }
    entry = g_LoadQueue;
    if (entry) {
        entry->ctx->loadQueueDisposition = 2;
        entry = entry->nextDormantProgram;
        while (entry) {
            next = entry->nextDormantProgram;
            MoveQueueEntry(entry, &next, &g_LoadQueue, &g_NearQueue);
            entry = next;
        }
    }
    ResetPublishedSceneState();
}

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

PackSlot *ParseForScript_InternalForHuman(uint32_t identifier) {
    MobjEntry *entry;
    MobjEntry *next;
    MobjCycle *cycle;
    entry = g_SimSetHead;
    if (entry) {
        while (entry) {
            next = entry->nextDormantProgram;
            cycle = entry->ctx;
            if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                MoveQueueEntry(entry, &next, &g_SimSetHead, &g_RunningPrograms);
                CHAR_SetMotionFlags(cycle->obj, 0, 1);
                ResumeCycleFace(cycle);
                return cycle->filename;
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
                MoveQueueEntry(entry, &next, &g_PromoteList, &g_RunningPrograms);
                CHAR_SetMotionFlags(cycle->obj, 0, 1);
                ResumeCycleFace(cycle);
                return cycle->filename;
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
                MoveQueueEntry(entry, &next, &g_MidQueue, &g_RunningPrograms);
                CHAR_SetMotionFlags(cycle->obj, 0, 1);
                ResumeCycleFace(cycle);
                return cycle->filename;
            }
            entry = next;
        }
    }
    ParseForScript(identifier, 1);
    return nullptr;
}

PackSlot *SetCyclePtrByCharaID(uint32_t identifier) {
    uint32_t index;
    const MobjCycle *cycle;
    PackSlot *slot;
    if (HUMANS_AFS_Ptr && !g_loadingActive && !PACK_HasValidPack()) {
        cycle = FindCycleByIdentifier(identifier);
        if (cycle)
            index = cycle->humansIdx;
        else
            index = GetHumanIndex(identifier);
        index += index;
        slot = PACK_LoadHumanByIndex(HUMANS_AFS_Ptr, index, index + 1U);
        if (slot) {
            g_loadingActive = 1;
            g_scriptHumanCharacterId = identifier;
        }
        return slot;
    }
    return nullptr;
}

int32_t GetNextTaskPointer(PackSlot *slot) {
    int32_t ready;
    MobjEntry *entry;
    MobjEntry *next;
    MobjCycle *cycle;
    ready = PACK_IsValidSlot(slot);
    if (ready) {
        g_loadingActive = 0;
        entry = g_RunningPrograms;
        if (entry) {
            while (entry) {
                next = entry->nextDormantProgram;
                cycle = entry->ctx;
                if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == g_scriptHumanCharacterId) {
                    cycle->filename = slot;
                    cycle->loadedBinHandle =
                        LoadFileIntoHeapMem(slot, MakePackName(SHEN_NAME_VALUE(cycle->moveConfig->obj_id)), SHEN_NAME_VALUE(CYCLE_BINARY));
                    cycle->obj = CHID_Find(((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->scenarioTask,
                        SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
                    cycle->mot = MOTN_getMOTM(cycle->obj);
                    InitializeCycleFace(cycle);
                    return ready;
                }
                entry = next;
            }
        }
    }
    return ready;
}

void ReleaseHumanPack(PackSlot *slot) {
    MobjEntry *entry;
    MobjEntry *next;
    MobjCycle *cycle;
    entry = g_RunningPrograms;
    if (entry) {
        while (entry) {
            next = entry->nextDormantProgram;
            cycle = entry->ctx;
            if (cycle->filename == slot) {
                ReleaseCycleModel(cycle);
                cycle->obj = nullptr;
                cycle->mot = nullptr;
                return;
            }
            entry = next;
        }
    }
    PACK_LoadFile(slot);
}

uint32_t IsCharacterWalking(uint32_t identifier) {
    MobjEntry *entry;
    MobjEntry *next;
    const MobjCycle *cycle;
    entry = g_SimSetHead;
    if (entry) {
        while (entry) {
            next = entry->nextDormantProgram;
            cycle = entry->ctx;
            if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                int32_t result;
                if ((int16_t)cycle->currentOpcode == CycleOpcode_InitTimedPath && !g_scnfInteractionBlocked)
                    result = 1;
                else
                    result = 0;
                return result;
            }
            entry = next;
        }
    }
    return 0;
}

int32_t GetCharacterAnimation(uint32_t identifier) {
    MobjEntry *entry;
    MobjEntry *next;
    const MobjCycle *cycle;
    entry = g_SimSetHead;
    if (entry) {
        while (entry) {
            next = entry->nextDormantProgram;
            cycle = entry->ctx;
            if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                int32_t result;
                if ((int16_t)cycle->currentOpcode == CycleOpcode_DriveForkliftPath2D)
                    result = cycle->activeAnimId;
                else
                    result = cycle->u7.selectedMotionToken;
                return result;
            }
            entry = next;
        }
    }
    return -1;
}

uint32_t IsCharacterActionReady(uint32_t identifier) {
    MobjEntry *entry;
    MobjEntry *next;
    const MobjCycle *cycle;
    entry = g_SimSetHead;
    if (entry) {
        while (entry) {
            next = entry->nextDormantProgram;
            cycle = entry->ctx;
            if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                int32_t result = 1;
                switch ((int16_t)cycle->currentOpcode) {
                case CycleOpcode_InitTimedPath:
                    if (!g_bGlobalFlag)
                        result = -1;
                    break;
                case CycleOpcode_DriveForkliftPath2D:
                    result = -3;
                    break;
                case CycleOpcode_StartLinkedCycle:
                    if (cycle->linkedCycleState != 0x21)
                        result = -2;
                    break;
                }
                return result;
            }
            entry = next;
        }
    }
    return 0;
}

int32_t GetCharacterCycleClass(uint32_t identifier) {
    MobjEntry *entry;
    MobjEntry *next;
    const MobjCycle *cycle;
    entry = g_SimSetHead;
    if (entry) {
        while (entry) {
            next = entry->nextDormantProgram;
            cycle = entry->ctx;
            if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                int32_t value = (int32_t)cycle->moveConfig->cycleClassCode;
                if (value > 1)
                    value = 0;
                return value;
            }
            entry = next;
        }
    }
    return 0;
}

uint32_t SetScriptContextValue(uint32_t identifier, int32_t value) {
    MobjEntry *entry;
    MobjEntry *next;
    MobjCycle *cycle;
    entry = g_RunningPrograms;
    if (entry) {
        while (entry) {
            next = entry->nextDormantProgram;
            cycle = entry->ctx;
            if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier) {
                cycle->scriptContextValue = value;
                return 1;
            }
            entry = next;
        }
    }
    return 0;
}

int32_t GetEntryScriptContextValue(uint32_t identifier) {
    int32_t index;
    const MobjEntry *entry = g_MOBJ_pData;
    for (index = 0; index < g_MOBJ_num_entries; ++index) {
        const MobjCycle *cycle = entry->ctx;
        if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == identifier)
            return cycle->scriptContextValue;
        ++entry;
    }
    return 0;
}

int32_t CountCharactersInRadius(const Vector3 *position, float radius) {
    MobjEntry *entry;
    const float x = position->x;
    const float y = position->y;
    const float z = position->z;
    const shen_name area = g_areaIdCopy;
    int32_t count = 0;
    radius = radius * radius;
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

int32_t CountCharactersInRectangle(register const Vector3 *bounds) {
    shen_name area;
    register int32_t count;
    register MobjEntry *entry;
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

void Script_CycleManagerUtils(ScenarioContext *context, void *rawParams) {
    int32_t simulated;
    uint32_t result = 0;
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    simulated = numCharactersSimulated;
    switch (words[0]) {
    case 0:
        SHEN_NAME_VALUE(g_areaIdCopy) = words[3];
        Setup(((const char *)words[1]), ((const char *)words[2]));
        result = 1;
        break;
    case 1: {
#if defined(SHENMUE_S1_SHC)
        const uint32_t id = words[1];
        if (CHID_Find(((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->scenarioTask, id))
#else
        if (CHID_Find(((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->scenarioTask, words[1]))
#endif
            result = 1;
        break;
    }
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
        g_cyclePlayerCollision.radius = *((const float *)&words[1]);
        g_cyclePlayerCollision.halfDepth = *((const float *)&words[2]);
        g_cyclePlayerCollision.yawOffset = *((const float *)&words[3]);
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
