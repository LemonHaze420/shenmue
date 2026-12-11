#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/render_callbacks_dc.h"
#include "s1/task/mobj_dc.h"
#include "s1/task/time_dc.h"
#include "s1/input_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/game_display_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_retail_dc.h"
#endif

uint32_t g_cycleManagerFlags = 0;
Vector3 g_cyclePlayerPosition = SHEN_ZERO;
int32_t g_cm_unk_flag = 0;
int32_t g_loadingActive = 0;

void ResetDebugState() {
    int32_t index;
    g_debugCycleCount = 0;
    g_debugCycleSelection = 0;
    g_debugCycleEnabled = 1;
    {
    uint32_t *const words = ((uint32_t *)(g_MOBJ_TaskData_6));
    for (index = 0; index < 21; index += 3) {
        words[index] = 0;
        words[index + 1] = 0;
        words[index + 2] = 0;
    }
}
}

#if SHENMUE_IS_S1
int32_t GetCurrentTimeAndRefresh() {
    GameDateTime time;
    GameDateTime *const now = &time;
    int32_t seconds;
    shenGetCurrentDateTime(now);
    seconds = ((int8_t)(now->hours)) * 3600 + ((int8_t)(now->minutes)) * 60 + ((int8_t)(now->seconds));
    if (((int8_t)(now->day)) != g_cycleCalendarDay && !g_LoadQueue) {
        g_cycleCalendarDay = ((int8_t)(now->day));
        ProcessCycle(0);
    }
    return seconds;
}

#endif
int32_t GetCurrentTime() {
    GameDateTime time;
    GameDateTime *const now = &time;
    int32_t seconds;
    shenGetCurrentDateTime(now);
    seconds = ((int8_t)(now->hours)) * 3600;
    seconds += ((int8_t)(now->minutes)) * 60;
    seconds += (int8_t)(now->seconds);
    return seconds;
}

#if SHENMUE_IS_S1

void CoreCallback(TaskData *unused) {
#else

void CoreCallback_Mo_Exec(TaskData * unused) {
#endif
    if ((g_inputState.slots[0].pressedPriority & 0x800U) && g_bProcessCharaCycles)
        gCycleManager = gCycleManager ? 0 : 1;
    if (gCycleManager && !g_bProcessCharaCycles)
#if SHENMUE_IS_S1
        UpdateCharaCycles();
#else
        ProcessCharaCycles();
#endif
}

#if SHENMUE_IS_S1

void MotionCallback(TaskData *unused) {
#else

void MotionCallback_Mo_Exec2(TaskData * unused) {
#endif
    if (gCycleManager) {
#if SHENMUE_IS_S1
        UpdateMOTNSplines();
#endif
        SubmitRenderCallback(RenderCycleObjects, nullptr);
#if SHENMUE_IS_S1
        g_steeringIntersectionVolumeCount = 0;
#endif
    }
}

void RenderCycleObjects(void *unused) {
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
#endif
    if (!g_bProcessCharaCycles) {
#if SHENMUE_IS_S1
        if (!g_bShouldDraw)
            return;
#endif
        RenderTaggedPayloads();
#if SHENMUE_IS_S1
        RenderMoveObjects();
        DrawUmbrellas(g_SimSetHead);
#else
        RenderDynamicObjects();
#endif
    }
}

#if SHENMUE_IS_S1

void UpdateMOTNSplines() {
    MobjEntry *entry;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
        MobjCycle *const cycle = entry->ctx;
        if (cycle->modelState)
            UpdateNpcSteeringFromMOTN(cycle, 1);
    }
}

#endif

static inline void MoveToNearQueue(MobjEntry *entry, MobjEntry **head) {
#if SHENMUE_IS_S1
    MobjEntry *next = entry->nextDormantProgram;
    MoveQueueEntry(entry, &(next), &((*head)), &(g_NearQueue));
#else
    MobjEntry *const previous = entry->previous;
    MobjEntry *const next = entry->nextDormantProgram;
    if (previous) {
        previous->nextDormantProgram = next;
        entry->previous = nullptr;
    } else {
        (*head) = next;
    }
    if (next) {
        next->previous = previous;
    }
    entry->nextDormantProgram = g_NearQueue;
    if (g_NearQueue) {
        g_NearQueue->previous = entry;
    }
    g_NearQueue = entry;
#endif
}

void SetLoadingEnabled(int32_t enabled) {
#if SHENMUE_IS_S1
    if (enabled)
        g_cm_unk_flag = 1;
    else
#else
    if (enabled) {
        g_cm_unk_flag = 1;
        return;
    }
#endif
#if SHENMUE_IS_S1
    {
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
#else
    g_cm_unk_flag = 0;
    if (g_LoadQueue) {
        MobjEntry *entry;
        MobjEntry *const first = g_LoadQueue;
        entry = first->nextDormantProgram;
        if (!g_loadingActive)
            MoveToNearQueue(first, &(g_LoadQueue));
        else {
            first->cycle->streamState = 2;
        }
        while (entry) {
            MobjEntry *const next = entry->nextDormantProgram;
            MoveToNearQueue(entry, &(g_LoadQueue));
            entry = next;
        }
    }
#endif
}

#if SHENMUE_IS_S1
void ReclaimLoadedModels() {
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

void ReclaimActiveModels() {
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
#else
void ReclaimLoadedModels() {
    MobjEntry *entry = g_FarQueue;
    while (entry) {
        MobjEntry *const next = entry->nextDormantProgram;
        ReleaseCycleModel(entry->cycle);
        MoveToNearQueue(entry, &(g_FarQueue));
        entry = next;
    }
    entry = g_MidQueue;
    while (entry) {
        MobjEntry *const next = entry->nextDormantProgram;
        ReleaseCycleModel(entry->cycle);
        MoveToNearQueue(entry, &(g_MidQueue));
        entry = next;
    }
}

void ReclaimActiveModels() {
    MobjEntry *entry = g_SimSetHead;
    while (entry) {
        {
        MobjEntry *const next = entry->nextDormantProgram;
        ReleaseCycleModel(entry->cycle);
        MoveToNearQueue(entry, &(g_SimSetHead));
        entry = next;
    }
    }
    entry = g_PromoteList;
    while (entry) {
        {
        MobjEntry *const next = entry->nextDormantProgram;
        ReleaseCycleModel(entry->cycle);
        MoveToNearQueue(entry, &(g_PromoteList));
        entry = next;
    }
    }
}

#endif

uint32_t UpdateFlags(uint32_t mask, int32_t mode) {
    const uint32_t previous = g_cycleManagerFlags;
    switch (mode) {
    case 1:
        g_cycleManagerFlags |= mask;
        break;
    case 0:
        g_cycleManagerFlags &= ~mask;
        break;
    }
    return previous & mask;
}

#if SHENMUE_IS_DEMO
MobjCycle *FindConfiguredCycle(uint32_t identifier) {
    int32_t index;
    const int32_t count = g_cycleArrayCount;
    MobjCycle *const cycles = g_cycleArray;
    for (index = 0; index < count; ++index) {
        MobjCycle *const cycle = &cycles[index];
        if (cycle->moveConfig && (cycle->moveConfig->identifier) == identifier)
            return cycle;
    }
    return nullptr;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/player_control_dc.h"
#include "s1/task/char_dc.h"
#include "s1/collision_dc.h"
#include "s1/face_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <stdio.h>
#include "s1/task/mobj_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/initialization_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/motion_information_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/render_callbacks_dc.h"

MobjEntry *g_DormantPrograms = nullptr;
MobjEntry *g_NearQueue = nullptr;
MobjEntry *g_SimSetHead = nullptr;
MobjEntry *g_PromoteList = nullptr;
MobjEntry *g_MidQueue = nullptr;
MobjEntry *g_LoadQueue = nullptr;
MobjEntry *g_FarQueue = nullptr;
MobjEntry *g_RunningPrograms = nullptr;
int32_t g_mobjCollisionObjectCount = 0;
MobjEntry *g_scenarioIterator = nullptr;
int32_t g_scenarioIteratorPhase = 0;
int32_t g_scenarioGate = 0;
MobjCycle *g_cycleArray = nullptr;
MobjEntry *g_cycleEntries = nullptr;
CycleSteeringRegion *g_steeringRegions = nullptr;
uint32_t g_steeringRegionAreaId = 0;
CycleSteeringRegionCounters g_steeringRegionCounters = SHEN_ZERO;
int32_t g_cycleArrayCount = 0;
MobjEntry *g_collisionIterator = nullptr;

MobjCycle *GetNextCollisionCycle() {
    if (!g_collisionIterator)
        return nullptr;
    {
MobjCycle *const cycle = g_collisionIterator->cycle;
    g_collisionIterator = g_collisionIterator->nextDormantProgram;
    return cycle;

}
}

MobjCycle *GetFirstCollisionCycle() {
    g_collisionIterator = g_SimSetHead;
    return GetNextCollisionCycle();
}

void *GetNextCollisionTransform() {
    if (!g_collisionIterator)
        return nullptr;
    {
MobjCycle *const cycle = GetNextCollisionCycle();
    return ((void *)(((uintptr_t)(cycle)) + offsetof(MobjCycle, position)));

}
}

void *GetFirstCollisionTransform() {
    g_collisionIterator = g_SimSetHead;
    return GetNextCollisionTransform();
}

int32_t GetScriptContextValue(uint32_t identifier) {
    int32_t index;
    MobjCycle *cycle = g_cycleArray;
    for (index = 0; index < g_cycleArrayCount; ++index, ++cycle) {
        if ((cycle->moveConfig->identifier) == identifier)
            return cycle->scriptContextValue;
    }
    return 0;
}

int32_t GetScenarioGate() {
    return g_scenarioGate;
}

int32_t GetNextScenarioRecord(uint32_t *identifier, void **record) {
    if (!UpdateFlags(0xffffffffU, -1)) {
        if (!g_scenarioIterator && !g_scenarioIteratorPhase) {
            g_scenarioIterator = g_RunningPrograms;
            ++g_scenarioIteratorPhase;
        }
        while (g_scenarioIterator) {
            float opacity;
            MobjCycle *const cycle = g_scenarioIterator->cycle;
            g_scenarioIterator = g_scenarioIterator->nextDormantProgram;
            opacity = cycle->object && !cycle->xmResumeState ? cycle->object->renderOpacity : 1.0f;
            if (cycle->loadedBinHandle && !(1.0f > opacity)) {
                bool eligible;
                if (cycle->currentOpcode == 1)
                    eligible = !(cycle->animMoveSpeedScale > 0.062499996f);
                else
                    eligible = cycle->currentOpcode != 3 && cycle->currentOpcode != 5 && cycle->currentOpcode != 14 && cycle->currentOpcode != 21 &&
                        cycle->currentOpcode != 30;
                if (eligible) {
                    *identifier = (cycle->moveConfig->identifier);
                    *record = cycle->loadedBinHandle;
                    return 1;
                }
            }
            if (!g_scenarioIterator && !g_scenarioIteratorPhase) {
                g_scenarioIterator = g_RunningPrograms;
                ++g_scenarioIteratorPhase;
            }
        }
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

int32_t GetPlayerAnimationState() {
    return g_ryoCurrentAnimationState;
}

void ResetCollisionObjectCount() {
    g_mobjCollisionObjectCount = 0;
}

void NPC_ApplyCachedGroundTransforms() {
    MobjEntry *entry;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
        MobjCycle *const cycle = entry->cycle;
        if (cycle->xmResumeState && cycle->object) {
            Vector3 position;
            Character *const character = cycle->object;
            CHAR_SetWorldPosition(character, &cycle->position);

            CHAR_GetLocalPosition(character, &position);
            position.y = MapProbe_UpdateIntersectionStateAtPoint(&position);
            CHAR_SetLocalPosition(character, &position);
            cycle->groundTransformState[0] = 0;
            cycle->groundTransformState[1] = 0;
        }
    }
}

void CycleManager_InitializeMapState() {
    ResetCollisionObjectCount();
    g_cm_unk_flag = 1;
    g_cycleManagerFlags = 0;
    g_DormantPrograms = nullptr;
    g_NearQueue = nullptr;
    g_SimSetHead = nullptr;
    g_PromoteList = nullptr;
    g_MidQueue = nullptr;
    g_LoadQueue = nullptr;
    g_FarQueue = nullptr;
    g_RunningPrograms = nullptr;
}

uint32_t SetSteeringRegions(CycleSteeringRegion *regions, uint32_t areaId) {
    g_steeringRegions = regions;
    g_steeringRegionAreaId = areaId;
    g_steeringRegionCount = 0;
    while (regions[g_steeringRegionCount].coordinates[0] != 100000.0f)
        g_steeringRegionCount = ((int16_t)(((uint16_t)(((uint16_t)(g_steeringRegionCount)) + 1U))));
    return 1;
}

int32_t gCycleManager = 0;
int32_t g_bProcessCharaCycles = 0;
int32_t MaxNearNPCs = 0;
int32_t numCharactersSimulated = 0;
int32_t g_nearQueueCycleCount = 0;
int32_t g_midQueueCycleCount = 0;
int32_t g_farQueueCycleCount = 0;
int32_t g_promoteListCycleCount = 0;
int32_t g_perFrameNpcWorkCnt = 0;
shen_name g_areaIdCopy = SHEN_ZERO;
uint32_t g_cycleLastDebugIdentifier = 0;
int32_t g_cycleLoadState = 0;
int32_t g_cycleDormantCount = 0;
int32_t g_cycleScriptCount = 0;
void *g_cycleCollisionFunction = nullptr;
Vector3 g_cycleEyePosition = SHEN_ZERO;
int32_t g_cyclePlayerMoved = 0;
int32_t g_cycleConversationHoldActive = 0;
int32_t g_scntReferencedCycleHeld = 0;
int8_t g_cycleCalendarDay = 0;
int32_t g_cycleUpdateFrame = 0;
int32_t g_cycleActiveFlag = 0;
int32_t g_cycleRetainedFlag = 0;
int32_t g_cycleRenderFrame = 0;
void *g_loadedHumanSchedule = nullptr;
int32_t g_debugCycleCount = 0;
int32_t g_debugCycleSelection = 0;
int32_t g_debugCycleEnabled = 0;
BuiltInModel *g_debugCycleModel = nullptr;
uint32_t g_debugCycleMotionStorage[kCycleDebugMotionBytes / 4] = {0};

void InitializeDebugState() {
    ResetDebugState();
    g_debugCycleModel = GetBuiltInModel(3);
    {
MotionInformationPrefix *const motion = ((MotionInformationPrefix *)(g_debugCycleMotionStorage));
    MOTI_Initialize(motion);
    motion->motionFlags |= 8U;
    motion->pendingAnimationId = 102;
    motion->currentAnimationId = 0;
    motion->rootReferencePosition.z = 0.0f;
    motion->rootRotation.y = 0;
    motion->playbackRate = 1.0f;
    motion->rootReferencePosition.x = motion->rootReferencePosition.z;
    motion->rootReferencePosition.y = motion->rootReferencePosition.z;

}
}

uint32_t *RecordDebugIdentifier(uint32_t identifier) {
    g_cycleLastDebugIdentifier = identifier;
    return &g_cycleLastDebugIdentifier;
}

void InitializeCycleMotionParameters(MobjCycle *cycle) {
    cycle->retainedfc = 1;
    cycle->motionBlendFrames = 20;
    cycle->retained108 = 0.0f;
    cycle->motionRate = 1.0f;
    cycle->retained100 = 0;
    cycle->retained104 = 10;
    cycle->retained10c = 0;
    cycle->retained110 = 0;
}

int32_t GetCurrentTimeAndRefresh() {
    GameDateTime time;
    shenGetCurrentDateTime(&time);
    if (g_cycleCalendarDay != ((int32_t)(((int8_t)(time.day)))) && !g_LoadQueue) {
        g_cycleCalendarDay = ((int8_t)(time.day));
        RefreshDaySchedules();
    }
    return ((int32_t)(((int8_t)(time.hours)))) * 3600 + ((int32_t)(((int8_t)(time.minutes)))) * 60 + ((int8_t)(time.seconds));
}

void Init() {
    char directory[32];
    int32_t index;
    GameDateTime date;
    int32_t output;
    g_cycleRenderFrame = 0;
    g_cycleUpdateFrame = 0;
    g_cycleActiveFlag = 1;
    g_cycleRetainedFlag = 0;
    MaxNearNPCs = 7;

    sprintf(directory, "scene/%02d/stream", g_sceneId);
    g_DormantPrograms = nullptr;
    g_NearQueue = nullptr;
    g_SimSetHead = nullptr;
    g_PromoteList = nullptr;
    g_MidQueue = nullptr;
    g_LoadQueue = nullptr;
    g_FarQueue = nullptr;
    g_RunningPrograms = nullptr;
    g_loadingActive = 0;
    for (index = 0; index < g_cycleArrayCount; ++index) {
        MobjCycle *cycle = &(g_cycleArray[index]);
        MobjEntry *entry = &(g_cycleEntries[index]);
        MobjEntry *previous;
        if (index == 0) {
            previous = nullptr;
            g_DormantPrograms = &(*entry);
        } else {
            previous = &g_cycleEntries[index - 1];
            previous->nextDormantProgram = &(*entry);
        }
        entry->program = nullptr;
        entry->cycle = &(*cycle);
        entry->previous = previous;
        entry->nextDormantProgram = nullptr;
        cycle->currentOpcode = 0;
        cycle->modelIndex = index;
        cycle->areaId = CYCLE_INITIAL_AREA;
        cycle->motionState = 1;
        cycle->object = nullptr;
        cycle->motion = nullptr;
        cycle->xmResumeState = 0;
        cycle->moveConfig = nullptr;
        cycle->u3.retained84 = 0;
        cycle->scriptContextValue = 0;
        cycle->taggedPayloadList = nullptr;
        cycle->moveObjectRuntime = nullptr;
        cycle->streamState = 0;
        cycle->loadedBinHandle = nullptr;
        cycle->activeCommand = nullptr;
        cycle->retainedb4 = 0;
        cycle->secondaryMotionId = 0;
        cycle->selectedMotionToken = 0;
        cycle->motionMode = 0;
        cycle->motionBlendFrames = 5;
        cycle->retained7c = 0;
        cycle->retained128 = 3.0f;
        cycle->retained12c = 1.5f;
        cycle->retained130 = 0;
    }
    MOBJ_InitializeTaggedPayloadPool();
    MOBJ_InitializeDynamicPool();

    shenGetCurrentDateTime(&date);
    g_cycleCalendarDay = ((int8_t)(date.day));
    output = 0;
    { int32_t index = 0;
for (; index < g_cycleFileData->count && output < g_cycleArrayCount; ++index) {
        MobjEntry *entry;
        MobjMoveConfigPrefix *const header = ((MobjMoveConfigPrefix *)(((SHEN_BYTE *)(g_cycleFileData)) + g_cycleFileData->programOffsets[index]));
        entry = &(g_cycleEntries[output]);
        entry->program = ((SHEN_BYTE *)(header)) + header->scheduleOffset;
        {
MobjCycle *const cycle = entry->cycle;
        if (header->tag == CYCLE_PROGRAM) {
            cycle->moveConfig = header;
            cycle->activeAnimationId = header->initialAnimationId;
            cycle->selectedMotionToken = header->selectedMotionToken;
            cycle->modelIndex = GetHumanIndex((header->identifier));
            InitializeCycleMotionParameters(cycle);
            cycle->position.x = 1000.0f;
            cycle->position.y = 1000.0f;
            cycle->position.z = 1000.0f;
            if (header->cycleClass == 4 || header->cycleClass == 5) {
                cycle->retained128 = 10.0f;
                cycle->retained12c = 4.0f;
            } else if (header->cycleClass == 6) {
                cycle->retained128 = 20.0f;
                cycle->retained12c = 10.0f;
            } else {
                cycle->retained128 = 3.0f;
                cycle->retained12c = 1.5f;
            }
            ++output;
        }
    
}
}
}
    HUMANS_AFS_Ptr = PACK_ReadAFS(directory, "HUMANS.afs");
    g_loadedHumanSchedule = nullptr;
    PACK_SetCallbackBudget(2048);
    ProcessInitialSchedules();
}

void ReleaseCycleAuxiliaryWork() {
}

void ReleaseMnrBScene() {
}

void Setup(const char *directory, const char *filename) {
    bool payloads;
    bool dynamics;
    char streamDirectory[36];
    sprintf(streamDirectory, "scene/%02d/stream", g_sceneId);
    if (!EnsureHeapSpace()) {
        EnsureHeapSpace();
        return;
    }
    g_cycleArrayCount = ReadCyclemanForScene(directory, filename);
    g_cycleEntries = ((MobjEntry *)(HLib_AllocHeapMemBlock(((uint32_t)(g_cycleArrayCount)) * sizeof(MobjEntry), TASK_MOBJ)));
    g_cycleArray = ((MobjCycle *)(HLib_AllocHeapMemBlock(((uint32_t)(g_cycleArrayCount)) * sizeof(MobjCycle), TASK_MOBJ)));
    payloads = MOBJ_AllocateTaskMemory();
    dynamics = MOBJ_SetupTaskPointer();
    if (!g_cycleEntries || !g_cycleArray || !payloads || !dynamics || !InitializeMnrBForScene(directory, g_cycleArrayCount, g_cycleArray)) {
        ReleaseCycleAuxiliaryWork();
        ReleaseMnrBScene();
        MOBJ_FreeDynamicWork();
        MOBJ_FreeTaskMemory();
        HLib_FreeTaskDataDefault(((TaskData *)(g_cycleArray)));
        HLib_FreeTaskDataDefault(((TaskData *)(g_cycleEntries)));
        return;
    }
    InitializeDebugState();
    g_cycleLoadState = 0;
    HumansIndexTable = ((HumansEntry *)(ReadFile(streamDirectory, "HUMANS.idx", TASK_MOBJ)));
    gCycleManager = 1;
    g_bProcessCharaCycles = 0;
    Init();
    HLib_EnqueueTaskWithoutParameter(CoreCallback_Mo_Exec, 4, 2);
    HLib_EnqueueTaskWithoutParameter(MotionCallback_Mo_Exec2, 12, 2);
}

void MotionCallbackNoOp() {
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

uint32_t IsCycleInSimSet(MobjCycle *cycle) {
    MobjEntry *entry;
    if (!cycle)
        return 1;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
        if (cycle == entry->cycle)
            return 1;
    }
    return 0;
}

void DebugUpdateNoOp() {
}

void BeginTaggedPayloadFrame() {
    g_CM_obj_list = nullptr;
}

void BeginDynamicObjectFrame() {
    g_cycleDynamicActiveList = nullptr;
}

void SubmitTaggedPayloads(Character *character, MobjCycle *cycle) {
    TaggedPayload *payload;
    for (payload = cycle->taggedPayloadList; payload; payload = payload->next) {
        if (!payload->model) {
            const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            Character *const model = CHID_Find(control->scenarioTask, (payload->modelToken));
            if (model)
                payload->model = ((Mt5Object *)(model->attachmentControl));
        }
        if (payload->model) {
            payload->character = character;
            payload->modelKind = cycle->motion->basePoseTemplateIndex;
            payload->drawNext = g_CM_obj_list;
            g_CM_obj_list = payload;
        }
    }
}

void SubmitVehicleRuntime(MobjCycle *cycle) {
    CycleMoveObjectRuntime *const runtime = cycle->moveObjectRuntime;
    if (!runtime)
        return;
    if (!runtime->model) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        Character *const model = CHID_Find(control->scenarioTask, (runtime->modelToken));
        if (model)
            runtime->model = ((Mt5Object *)(model->attachmentControl));
        else
            RecordDebugIdentifier((runtime->modelToken));
    }
    if (runtime->model) {
        runtime->position = cycle->position;
        runtime->next = g_cycleDynamicActiveList;
        g_cycleDynamicActiveList = runtime;
    }
}

void SetTransitionParameters(MobjCycle *cycle) {
    MotionInformationPrefix *const motion = cycle->motion;
    if (!motion)
        return;
    motion->blendMode = ((uint8_t)(cycle->retainedfc));
    motion->blendFrameCount = ((uint16_t)(cycle->motionBlendFrames));
    MOTI_SetPlaybackRate(motion, cycle->motionRate);
    motion->frameAccumulator = cycle->retained108;
    motion->pendingTurnYaw = ((int32_t)(cycle->retained100));
    motion->trackedNodeIndex = cycle->retained104;
}

void ApplyActiveAnimation(MobjCycle *cycle, int32_t enableRootMotion) {
    MotionInformationPrefix *const motion = cycle->motion;
    if (!motion)
        return;
    if (cycle->object)
        MOTM_SetBudgeted(cycle->object, enableRootMotion);
    if (MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimationId) {
        motion->activeBasePoseAnimationIndex = 7;
        SetTransitionParameters(cycle);
        MOTI_SetPendingAnimation(motion, ((uint16_t)(cycle->activeAnimationId)));
    }
}

void BeginActiveAnimation(MobjCycle *cycle, int32_t animation) {
    if (cycle->object)
        CHAR_SetWorldYaw(cycle->object, cycle->desiredPathYaw);
    cycle->activeAnimationId = animation;
    cycle->motionRate = 1.0f;
    cycle->baseMoveSpeed = 1.0f;
    cycle->selectedMotionToken = cycle->moveConfig->selectedMotionToken;
    cycle->motionMode = 0;
}

void BeginTimedWaypointPath(MobjCycle *cycle, const uint32_t *command, int32_t time) {
    cycle->activeCommand = command;
    cycle->pathPointCount = ((int16_t)(((uint16_t)(command[2]))));
    cycle->pathPoints = ((Vector3 *)(command[3]));
    cycle->pathPointIndex = -1;
    cycle->retained7c = ((uint32_t)(time)) + command[4];
    cycle->retainedb4 = 0;
}

void BeginWaitOutsideRadius(MobjCycle *cycle) {
    cycle->u9.savedRadiusWaitOpcode = cycle->currentOpcode;
    cycle->u10.savedRadiusWaitAnimation = cycle->activeAnimationId;
    cycle->currentOpcode = 31;
    cycle->activeAnimationId = cycle->moveConfig->initialAnimationId;
    {
MotionInformationPrefix *const motion = cycle->motion;
    if (motion) {
        MOTI_SetPendingAnimation(motion, ((uint16_t)(cycle->activeAnimationId)));
        motion->blendMode = 1;
        motion->blendFrameCount = 5;
    }

}
}

#endif
