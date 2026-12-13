#include "shenmue_dc.h"

#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/mobj_dc.h"
#include "s1/file_loader_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"

CycleFileHeader *g_cycleFileData = nullptr;
int32_t g_mnrBLoadRequested = 0;

uint32_t RelinkUseMnrBEntry(void *param) {
    if (!g_mnrBLoadRequested)
        g_mnrBLoadRequested = 1;
    return 0x38;
}

uint32_t RelinkScheduleMnrBEntry(void *param) {
    if (!g_mnrBLoadRequested)
        g_mnrBLoadRequested = 1;
    return 0x28;
}

int32_t GetType(MobjMoveConfigPrefix *unused, uint32_t **cursor) {
    if (**cursor == 23) {
        *cursor = ((uint32_t *)(((SHEN_BYTE *)(*cursor)) + RelinkUseMnrBEntry(*cursor)));
        return 1;
    }
    if (**cursor == 24) {
        *cursor = ((uint32_t *)(((SHEN_BYTE *)(*cursor)) + RelinkScheduleMnrBEntry(*cursor)));
        return 1;
    }
    return 0;
}

int32_t ReadCyclemanForScene(const char *directory, const char *filename) {
    int32_t count;
    int32_t index;
    g_cycleFileData = ((CycleFileHeader *)(ReadFile(directory, filename, TASK_MOBJ)));
    count = g_cycleFileData->count;
    for (index = 0; index < count; ++index) {
        CycleTimetableRow *row;
        int32_t offset;
        MobjMoveConfigPrefix *const header = ((MobjMoveConfigPrefix *)(((SHEN_BYTE *)(g_cycleFileData)) + g_cycleFileData->programOffsets[index]));
        row = ((CycleTimetableRow *)(((SHEN_BYTE *)(header)) + header->scheduleOffset));
        offset = SignedModulo(((int32_t)(RandomInt())), 600) - 300;
        while (row->time != -1) {
            uint32_t *cursor;
            row->commands = ((uint32_t *)(((uintptr_t)(row->commands)) + ((uintptr_t)(header))));
            row->time = ((int32_t)(((uint32_t)(row->time)) + ((uint32_t)(offset))));
            cursor = row->commands;
            while (*cursor != 0 && *cursor != 4 && *cursor != 18 && ((int32_t)(*cursor)) < 32) {
                if (GetType(header, &cursor))
                    continue;
                switch (*cursor) {
                case 1:
                case 19:
                case 21:
                case 27:
                    if (cursor[3] < ((uintptr_t)(header)))
                        cursor[3] += ((uintptr_t)(header));
                    cursor += 5;
                    break;
                case 3:
                    cursor += 5;
                    break;
                case 5:
                    if (cursor[4] < ((uintptr_t)(header)))
                        cursor[4] += ((uintptr_t)(header));
                    cursor += 6;
                    break;
                case 2:
                case 7:
                case 8:
                case 9:
                case 15:
                case 17:
                    cursor += 2;
                    break;
                case 11:
                case 25:
                    cursor += 6;
                    break;
                case 12:
                case 22:
                    cursor += 3;
                    break;
                case 16:
                    cursor += 11;
                    break;
                case 26:
                    cursor += 4;
                    break;
                case 28:
                    if (cursor[4] < ((uintptr_t)(header)))
                        cursor[4] += ((uintptr_t)(header));
                    cursor += 7;
                    break;
                case 29:
                    cursor += 9;
                    break;
                default:
                    ++cursor;
                    break;
                }
            }
            ++row;
        }
    }
    return count;
}

void ReplayExpiredCommands(MobjCycle *cycle, uint32_t *commands, int32_t time, int32_t commandState) {
    cycle->commands = commands;
    while (ReplayCycleCommand(cycle, time, &commandState)) {
    }
}

void ProcessInitialSchedules() {
    const int32_t time = GetCurrentTime();
    MobjEntry *entry = g_DormantPrograms;
    while (entry) {
        CycleTimetableRow *row = ((CycleTimetableRow *)(entry->program));
        MobjCycle *const cycle = entry->cycle;
        MobjEntry *const next = entry->nextDormantProgram;
        if (row) {
            while (row->time < time && row->time != -1) {
                const int32_t end = ((int32_t)(((uint32_t)(row->time)) + 300U));
                if (time < end) {
                    cycle->commands = row->commands;
                    ParseCycleCommands(entry, time, 0, 0);
                } else {
                    ReplayExpiredCommands(cycle, row->commands, time, row->time);
                }
                ++row;
            }
            if (cycle->currentOpcode) {
                MobjEntry *const previous = entry->previous;
                if (previous) {
                    previous->nextDormantProgram = next;
                    entry->previous = nullptr;
                } else {
                    g_DormantPrograms = next;
                }
                if (next)
                    next->previous = previous;
                entry->nextDormantProgram = g_NearQueue;
                if (g_NearQueue)
                    g_NearQueue->previous = entry;
                g_NearQueue = entry;
            }
            entry->program = row;
        }
        entry = next;
    }
}

void ResetEntrySchedule(MobjEntry *entry) {
    CycleTimetableRow *row;
    const int32_t time = GetCurrentTimeAndRefresh();
    MobjCycle * cycle;
    MobjEntry * next;

    if (!entry)
        return;
    cycle = entry->cycle;
    row = ((CycleTimetableRow *)(((SHEN_BYTE *)(cycle->moveConfig)) + cycle->moveConfig->scheduleOffset));
    entry->program = row;
    next = entry->nextDormantProgram;
    if (!row)
        return;
    while (row->time < time && row->time != -1) {
        const int32_t end = ((int32_t)(((uint32_t)(row->time)) + 300U));
        if (time < end) {
            cycle->commands = row->commands;
            ParseCycleCommands(entry, time, 0, 0);
        } else {
            ReplayExpiredCommands(cycle, row->commands, time, row->time);
        }
        ++row;
    }
    if (cycle->currentOpcode) {
        MobjEntry *const previous = entry->previous;
        if (previous) {
            previous->nextDormantProgram = next;
            entry->previous = nullptr;
        } else {
            g_DormantPrograms = next;
        }
        if (next)
            next->previous = previous;
        entry->nextDormantProgram = g_NearQueue;
        if (g_NearQueue)
            g_NearQueue->previous = entry;
        g_NearQueue = entry;
    }
    entry->program = row;
}

void ParseForScript(uint32_t identifier, int32_t enabled) {
    int32_t source;
    if (!enabled) {
        MobjEntry *entry;
        for (entry = g_RunningPrograms; entry; entry = entry->nextDormantProgram) {
            MobjCycle *const cycle = entry->cycle;
    MobjEntry * previous;
    MobjEntry * next;

            if ((cycle->moveConfig->identifier) != identifier)
                continue;
            if (cycle->loadedBinHandle)
                cycle->loadedBinHandle = nullptr;
            previous = entry->previous;
            next = entry->nextDormantProgram;
            if (previous) {
                previous->nextDormantProgram = next;
                entry->previous = nullptr;
            } else {
                g_RunningPrograms = next;
            }
            if (next)
                next->previous = previous;
            entry->nextDormantProgram = g_DormantPrograms;
            if (g_DormantPrograms)
                g_DormantPrograms->previous = entry;
            g_DormantPrograms = entry;
            ResetEntrySchedule(entry);
            return;
        }
        return;
    }
    {
MobjEntry **const sources[7] = {&g_DormantPrograms, &g_NearQueue, &g_SimSetHead, &g_PromoteList, &g_MidQueue, &g_LoadQueue, &g_FarQueue};
    for (source = 0; source < 7; ++source) {
        MobjEntry *entry;
        for (entry = *sources[source]; entry; entry = entry->nextDormantProgram) {
            MobjCycle *const cycle = entry->cycle;
    MobjEntry * previous;
    MobjEntry * next;

            if ((cycle->moveConfig->identifier) != identifier)
                continue;
            if (source == 5 && entry == g_LoadQueue) {
                cycle->streamState = 1;
                return;
            }
            if (source == 2 || source == 3 || source == 4 || source == 6)
                ReleaseCycleModel(cycle);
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
            entry->nextDormantProgram = g_RunningPrograms;
            if (g_RunningPrograms)
                g_RunningPrograms->previous = entry;
            g_RunningPrograms = entry;
            return;
        }
    }

}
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
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/cycle_file_retail_dc.h"
#include "s1/task/cycle_shutter_retail_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"

void ParseProgramForChara(uint32_t identifier, int32_t programIndex) {
    MobjData *program;
    MobjEntry *const entry = FindEntryByIdentifier(identifier);
    if (!entry)
        return;
    program = entry->ctx->moveConfig;
    program->currentBranchOfs = program->timetableOffsets[programIndex];
    RelinkCycleProgram(program, 0);
    RecordDebugIdentifier(identifier);
}

int32_t GetType(MobjData *program, uint32_t **cursor) {
    int32_t result = 1;
    uint32_t *command;
    switch (**cursor) {
    case CycleOpcode_UseMnrBEntry:
        command = *cursor;
        *cursor = ((uint32_t *)(((SHEN_BYTE *)(command)) + RelinkUseMnrBEntry(command)));
        break;
    case CycleOpcode_ScheduleMnrBEntry:
        command = *cursor;
        *cursor = ((uint32_t *)(((SHEN_BYTE *)(command)) + RelinkScheduleMnrBEntry(command)));
        break;
    case CycleOpcode_PlayEntryStateAnimPoolUntilTime:
        command = *cursor;
        *cursor = ((uint32_t *)(((SHEN_BYTE *)(command)) + RelinkEntryStateAnimPool(program, command)));
        break;
    default:
        result = 0;
    }
    return result;
}

uint32_t RelinkUseMnrBEntry(void *unused0) {
    return 0x38;
}

uint32_t RelinkScheduleMnrBEntry(void *unused0) {
    return 0x28;
}

typedef struct CycleAnimPoolCommand {
    uint32_t opcode;
    uint32_t argument;
    uint32_t offset;
} CycleAnimPoolCommand;

uint32_t RelinkEntryStateAnimPool(MobjData *program, uint32_t *command) {
    CycleAnimPoolCommand *pool = ((CycleAnimPoolCommand *)(command));
    if (pool->offset && pool->offset < ((uintptr_t)(program)) && *((const int32_t *)(((uintptr_t)(program)) + pool->offset)) != -1)
        pool->offset = ((uintptr_t)(program)) + pool->offset;
    return 0xc;
}

int32_t IsMnrBScenarioReady(MobjCycle *cycle) {
    int32_t ready = 1;
    switch (((int16_t)(cycle->currentOpcode))) {
    case CycleOpcode_UseMnrBEntry:
        ready = GetMnrBUseReadiness(cycle, 1);
        break;
    case CycleOpcode_ScheduleMnrBEntry:
        ready = GetMnrBScheduleReadiness(cycle, 1);
        break;
    case CycleOpcode_PlayEntryStateAnimPoolUntilTime:
        break;
    }
    return ready;
}

#if SHENMUE_IS_S1
void CYCLE_NoOp_0() {
}
#endif

#if SHENMUE_IS_S1
int32_t CYCLE_ReturnOne_0() {
    return 1;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CYCLE_NoOp_4() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t CYCLE_ReturnOne_5() {
    return 1;
}
#endif

void ResetShutterDispatchTimes() {
    if (g_shutterCount) {
        int32_t index;
        for (index = 0; index < g_shutterCount; ++index)
            g_shutterStates[index].lastDispatchTime = -1;
    }
}

void CopyCycleValues() {
    if (g_shutterCount) {
        int32_t index;
        for (index = 0; index < g_shutterCount; ++index) {
            g_shutterStates[index].position.y = g_shutterStates[index].startHeight;
            g_shutterStates[index].state = 0;
        }
    }
}

bool IsCurrentTimetableRow(const uint32_t *commands, int32_t time, int32_t rowTime) {
    uint32_t uVar1;
    int iVar2;
    iVar2 = 0;
    if (*commands == 0x16) {
        if ((int)commands[2] < 0) {
            uVar1 = rowTime - commands[2];
        }
        else {
            uVar1 = commands[2];
        }
        if ((time < rowTime + 300) || (time < (int)uVar1)) {
            iVar2 = 1;
        }
    }
    else if (time < rowTime + 300) {
        iVar2 = 1;
    }
    return iVar2;
}

void ReplayExpiredCommands(MobjCycle *cycle, uint32_t *commands, int32_t time, int32_t commandState) {
    cycle->cycleCommandPtr = ((char *)(commands));
    while (ReplayCycleCommand(cycle, time, &commandState)) {
    }
}

void ProcessCycleInternal() {
    int32_t time;
    MobjEntry *entry;
    MobjEntry *next;
    ResetShutterDispatchTimes();
    CopyCycleValues();
    time = GetCurrentTime();
    entry = g_DormantPrograms;
    while (entry) {
        CycleTimetableRow *row;
        int32_t marker;
        MobjCycle *const cycle = entry->ctx;
        MobjData *const program = cycle->moveConfig;
        row = ((CycleTimetableRow *)(((SHEN_BYTE *)(program)) + program->currentBranchOfs));
        entry->currentScheduleEntry = row;
        next = entry->nextDormantProgram;
        if (cycle->taggedPayloadList)
            ReleaseTaggedPayloads(cycle);
        if (cycle->moveObjRuntime) {
            ReleaseDynamicObject(cycle->moveObjRuntime);
            cycle->moveObjRuntime = nullptr;
        }
        cycle->u.retained7c = 0;
        if (row) {
            marker = row->timeOrEndMarker;
            while (marker < time && marker != -1) {
                if (IsCurrentTimetableRow(((uint32_t *)(row->commandStreamOffset)), time, marker)) {
                    entry->currentScheduleEntry = row;
                    cycle->branchResumeCommandPtr = nullptr;
                    cycle->cycleCommandPtr = ((char *)(row->commandStreamOffset));
                    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
                    ParseCycleCommands(entry, time, 0, 0);
                    ++row;
                    break;
                }
                cycle->branchResumeCommandPtr = nullptr;
                ReplayExpiredCommands(cycle, ((uint32_t *)(row->commandStreamOffset)), time, marker);
                ++row;
                marker = row->timeOrEndMarker;
            }
            if (cycle->currentOpcode != CycleOpcode_RemoveCharacter)
                MoveQueueEntry(entry, &(next), &(g_DormantPrograms), &(g_NearQueue));
            entry->currentScheduleEntry = row;
        }
        entry = next;
    }
}

void Update(MobjEntry *entry) {
    MobjCycle *cycle;
    MobjData *program;
    CycleTimetableRow *row;
    MobjEntry *next;
    const int32_t time = GetCurrentTime();
    if (!entry)
        return;
    cycle = entry->ctx;
    if (cycle->currentOpcode == CycleOpcode_UseMnrBEntry) {
        if (cycle->morsEntry && cycle->u5.morsReservation) {
            RemoveMnrbReservation(cycle->morsEntry, cycle->u5.morsReservation);
            cycle->morsEntry = nullptr;
        }
        cycle->u5.morsReservation = nullptr;
    }
    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
    program = cycle->moveConfig;
    row = ((CycleTimetableRow *)(((SHEN_BYTE *)(program)) + program->currentBranchOfs));
    entry->currentScheduleEntry = row;
    next = entry->nextDormantProgram;
    if (!row)
        return;
    while (row->timeOrEndMarker < time && row->timeOrEndMarker != -1) {
        uint32_t *const commands = ((uint32_t *)(row->commandStreamOffset));
        cycle->branchResumeCommandPtr = nullptr;
        if (IsCurrentTimetableRow(commands, time, row->timeOrEndMarker)) {
            entry->currentScheduleEntry = row;
            cycle->cycleCommandPtr = ((char *)(commands));
            ParseCycleCommands(entry, time, 0, 0);
        } else {
            ReplayExpiredCommands(cycle, commands, time, row->timeOrEndMarker);
        }
        ++row;
    }
    if (cycle->currentOpcode != CycleOpcode_RemoveCharacter)
        MoveQueueEntry(entry, &(next), &(g_DormantPrograms), &(g_NearQueue));
    entry->currentScheduleEntry = row;
}

MobjEntry *FindEntryByIdentifier(uint32_t token) {
    MobjEntry *pMVar1;
    int iVar2;
    iVar2 = 0;
    pMVar1 = (MobjEntry *)g_MOBJ_pData;
    if (0 < g_MOBJ_num_entries) {
        do {
            if (pMVar1->ctx->moveConfig->obj_id == token) {
                return pMVar1;
            }
            iVar2 = iVar2 + 1;
            pMVar1 = pMVar1 + 1;
        } while (iVar2 < g_MOBJ_num_entries);
    }
    return (MobjEntry *)0x0;
}

void WrapLinkedCycleEndTimes();

void ProcessCycle(int32_t resetActive) {
    int32_t output;
    int32_t count;
    int32_t index;
    MobjEntry *programEntry;
    MobjEntry *next;
    MobjEntry *entry = g_NearQueue;
    if (entry)
        while (entry) {
            next = entry->nextDormantProgram;
            entry->ctx->currentOpcode = CycleOpcode_RemoveCharacter;
            MoveQueueEntry(entry, &(next), &(g_NearQueue), &(g_DormantPrograms));
            entry = next;
        }
    if (resetActive) {
        entry = g_SimSetHead;
        if (entry)
            while (entry) {
                ReleaseCycleModel(entry->ctx);
                next = entry->nextDormantProgram;
                entry->ctx->currentOpcode = CycleOpcode_RemoveCharacter;
                MoveQueueEntry(entry, &(next), &(g_SimSetHead), &(g_DormantPrograms));
                entry = next;
            }
    }
    entry = g_MidQueue;
    if (entry)
        while (entry) {
            ReleaseCycleModel(entry->ctx);
            next = entry->nextDormantProgram;
            entry->ctx->currentOpcode = CycleOpcode_RemoveCharacter;
            MoveQueueEntry(entry, &(next), &(g_MidQueue), &(g_DormantPrograms));
            entry = next;
        }
    entry = g_FarQueue;
    if (entry)
        while (entry) {
            next = entry->nextDormantProgram;
            if (resetActive || entry->ctx->currentOpcode != CycleOpcode_StartLinkedCycle) {
                ReleaseCycleModel(entry->ctx);
                entry->ctx->currentOpcode = CycleOpcode_RemoveCharacter;
                MoveQueueEntry(entry, &(next), &(g_FarQueue), &(g_DormantPrograms));
            }
            entry = next;
        }
    CopyCycleValues();
    output = 0;
    count = ((int32_t)(g_cyclePrograms->count));
    programEntry = g_MOBJ_pData;
    for (index = 0; index < count && output < g_MOBJ_num_entries; ++index) {
        MobjCycle *cycle;
        MobjData *const program = ((MobjData *)(((SHEN_BYTE *)(g_cyclePrograms)) + g_cyclePrograms->programOffsets[index]));
        programEntry->currentScheduleEntry = ((CycleTimetableRow *)(((SHEN_BYTE *)(program)) + program->currentBranchOfs));
        cycle = programEntry->ctx;
        if (program->programIdSuffix == CYCLE_PROGRAM) {
            cycle->moveConfig = program;
            ++programEntry;
            cycle->steeringWaitFrames = 0;
            ++output;
        }
    }
    ZeroFields();
    WrapLinkedCycleEndTimes();
    ProcessCycleInternal();
}
#endif
