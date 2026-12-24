#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include "s1/task/cycle_file_retail_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"
#include "s1/task/cycle_shutter_retail_dc.h"
#include "s1/task/mobj_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/time_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/file_loader_dc.h"
#include "platform/dc/sdk_dc.h"
#include <stdio.h>
#include <string.h>

extern int32_t g_actNumber;

MobjEntry *g_DormantPrograms = nullptr;
MobjEntry *g_NearQueue = nullptr;
MobjEntry *g_SimSetHead = nullptr;
MobjEntry *g_PromoteList = nullptr;
MobjEntry *g_MidQueue = nullptr;
MobjEntry *g_LoadQueue = nullptr;
MobjEntry *g_FarQueue = nullptr;
MobjEntry *g_RunningPrograms = nullptr;
MobjEntry *g_MOBJ_pData = nullptr;
MobjCycle *g_MOBJ_Cycles = nullptr;
int32_t g_MOBJ_num_entries = 0;
TaggedPayload *g_pMOBJ_HeapHead = nullptr;
void *g_pMOBJ = nullptr;
SteeringCollisionObject *g_cycleCollisionObjects = nullptr;
TaggedPayload *g_CycleManager_Current = nullptr;
TaggedPayload *g_CM_obj_list = nullptr;
void *g_MOBJ_TaskData = nullptr;
void *g_MOBJ_TaskData_0 = nullptr;
void *g_MOBJ_TaskData_1 = nullptr;
void *g_MOBJ_TaskData_2 = nullptr;
void *g_MOBJ_TaskData_3 = nullptr;
void *g_MOBJ_TaskData_4 = nullptr;
void *g_MOBJ_TaskData_5 = nullptr;
void *g_MOBJ_TaskData_6 = nullptr;
int32_t g_bHasLoadedHuman = 0;
PackSlot *g_pszTempLoadedHumanSched = nullptr;

uint32_t g_prevCycleSeconds = 0;
const int16_t *g_pCycleManagerTimeFlag = nullptr;

int32_t g_cycleClass6Count = 0;
int32_t g_debugCycleCount = 0;
int32_t g_debugCycleSelection = 0;
int32_t g_debugCycleEnabled = 0;
BuiltInModel *g_debugCycleModel = nullptr;
uint32_t g_debugCycleRetainedState[2] = SHEN_ZERO;
Vector3 g_debugCyclePosition = SHEN_ZERO;

void Setup(const char *directory, const char *filename) {
    char streamDirectory[32];
    sprintf(streamDirectory, "scene/%02d/stream", ((int)(g_sceneId)));
    if (!EnsureHeapSpace()) {
        EnsureHeapSpace();
        return;
    }
    g_MOBJ_num_entries = ReadCyclemanForScene(directory, filename);
    InitializeDebugState();
    KDAN_ResetOccupancy();
    HumansIndexTable = ((HumansEntry *)(ReadFile(streamDirectory, "HUMANS.idx", SHEN_NAME_VALUE(TASK_MOBJ))));
    gCycleManager = 1;
    g_bProcessCharaCycles = 0;
    Init();
    HLib_EnqueueTaskWithoutParameter(CoreCallback, 4, 2);
    HLib_EnqueueTaskWithoutParameter(MotionCallback, 11, 2);
}

void Init() {
    MobjEntry *next;
    int32_t index;
    MobjCycle *cycle;
    MobjEntry *entry;
    int32_t output;
    int32_t programCount;
    TimeContext date;
    char directory[32];
    timeContextType_t type;
    g_cycle_distance_check = g_areaIdCopy == AREA_JOMO ? 2.25f : 9.0f;
    if (!g_MOBJ_needs_new_update) {
        const int32_t seconds = GetCurrentTime();
        if (((int32_t)(g_prevCycleSeconds)) < seconds - 600 || ((int32_t)(g_prevCycleSeconds)) > seconds + 600)
            g_MOBJ_needs_new_update = 1;
    }
    g_cyclTalkCycleActive = 0;
    g_cm_unk_flag = 1;
    g_bHasLoadedHuman = 0;

    sprintf(directory, "scene/%02d/stream", ((int)(g_sceneId)));

    type = ConstructTimeContext(&date);
    if (g_MOBJ_needs_new_update) {
        g_DormantPrograms = nullptr;
        g_NearQueue = nullptr;
        g_SimSetHead = nullptr;
        g_PromoteList = nullptr;
        g_MidQueue = nullptr;
        g_LoadQueue = nullptr;
        g_FarQueue = nullptr;
        g_RunningPrograms = nullptr;
        for (index = 0; index < g_MOBJ_num_entries; ++index) {
            MobjEntry *previous;
            cycle = &g_MOBJ_Cycles[index];
            entry = &g_MOBJ_pData[index];
            if (!index) {
                g_DormantPrograms = entry;
                previous = nullptr;
            } else {
                previous = &g_MOBJ_pData[index - 1];
                previous->nextDormantProgram = entry;
            }
            entry->currentScheduleEntry = nullptr;
            entry->ctx = cycle;
            entry->prev_or_backlink = previous;
            entry->nextDormantProgram = nullptr;
            memset(cycle, 0, sizeof(MobjCycle));
            cycle->currentOpcode = 0;
            cycle->humansIdx = index;
            cycle->areaID = 0;
            cycle->modeValue = 2;
            cycle->obj = nullptr;
            cycle->mot = nullptr;
            cycle->xmResumeState = 0;
            cycle->moveConfig = nullptr;
            cycle->u.trackedMobj = nullptr;
            cycle->scriptContextValue = 0;
            cycle->taggedPayloadList = nullptr;
            cycle->moveObjRuntime = nullptr;
            cycle->loadQueueDisposition = 0;
            cycle->loadedBinHandle = nullptr;
            cycle->activeCommandRecord = nullptr;
            cycle->linkedCycleState = 0;
            cycle->secondaryCommand = nullptr;
            cycle->currentAnimToken = 0;
            cycle->animHandleActive = 0;
            cycle->u7.selectedMotionToken = 0;
            cycle->animStateMode = 0;
            cycle->moveObjBaseYaw = 0;
            cycle->moveObjPhase = 0;
            cycle->linkedCycleEndTime = 0;
            cycle->moveObjCommand = nullptr;
            cycle->moveObjSubcommandCount = 0;
            cycle->moveObjSubcommandIndex = 0;
            cycle->motionBlendFrames = 5;
            cycle->steeringHalfWidth = 0.0f;
            cycle->steeringHalfDepth = 0.0f;
            cycle->animMoveSpeedScale = kCycleBaseMoveScale;
            cycle->steeringWaitFrames = 0;
            cycle->dist = 3.0f;
            cycle->range = 1.5f;
            cycle->retained14a = 0;
            cycle->steeringBlockedFrames = 0;
            cycle->previousFlags = 0;
            cycle->steeringCollisionResult = 0;
            cycle->lastMoveObjAnimId = 0;
            cycle->snapToPathStart = 0;
            cycle->modelState = 0;
            cycle->facingConstraintFlag = 0;
            cycle->environmentSoundBanks[0] = -1;
            cycle->environmentSoundBanks[1] = -1;
            cycle->reversePathFrames = 0;
            cycle->u2.entryStateCommand = nullptr;
            cycle->retained1b9 = 0;
            cycle->proximityGroup = 0;
            cycle->forcedMotionToken = 0;
            cycle->u10.unknownSteeringState = 0;
            cycle->steeringProfile = 0;
            cycle->baseMoveSpeed = 1.0f;
            cycle->pathMoveSpeed = 1.0f;
            strcpy(cycle->create_chara_name, "");
            FreeIfDoorOpeningAnim_MobjCycle(cycle);
        }
        MOBJ_InitializeTaggedPayloadPool();
        MOBJ_InitializeDynamicPool();
        InitializeMNRB();
        ClearAllMoveObjChairOccupancy();
        g_cycleCalendarDay = ((int8_t)(date.day));
        entry = g_MOBJ_pData;
        output = 0;
        programCount = ((int32_t)(g_cyclePrograms->count));
        for (index = 0; index < programCount && output < g_MOBJ_num_entries; ++index) {
            MobjData *const program = ((MobjData *)(((SHEN_BYTE *)(g_cyclePrograms)) + g_cyclePrograms->programOffsets[index]));
            SelectBranchByFlagsAndDate(program, type, &date);
            entry->currentScheduleEntry = ((CycleTimetableRow *)(((SHEN_BYTE *)(program)) + program->currentBranchOfs));
            cycle = entry->ctx;
            if (program->programIdSuffix == SHEN_NAME_VALUE(CYCLE_PROGRAM)) {
                cycle->moveConfig = program;
                cycle->activeAnimId = program->motionParamIds[0];
                cycle->u7.selectedMotionToken = program->motionParamIds[RandomInt() % 4U + 1];
                cycle->humansIdx = GetHumanIndex(SHEN_NAME_VALUE(program->obj_id == CYCLE_FUKU && SCEN_GetCurrentScenarioStep() < 60 ? CYCLE_FUK2 : program->obj_id));
                InitializeCycleMotionParameters(cycle);
                cycle->pos.x = 1000.0f;
                cycle->pos.y = 1000.0f;
                cycle->pos.z = 1000.0f;
                cycle->steeringTarget.x = cycle->pos.x;
                cycle->steeringTarget.y = cycle->pos.y;
                cycle->steeringTarget.z = cycle->pos.z;
                cycle->xmptResumePos.x = cycle->pos.x;
                cycle->xmptResumePos.y = cycle->pos.y;
                cycle->xmptResumePos.z = cycle->pos.z;
                switch (program->cycleClassCode) {
                case 6:
                    cycle->dist = 20.0f;
                    cycle->range = 10.0f;
                    break;
                case 4:
                case 5:
                case 7:
                    cycle->dist = 12.0f;
                    cycle->range = 6.0f;
                    break;
                default:
                    cycle->dist = 3.0f;
                    cycle->range = 1.5f;
                    break;
                }
                RecomputeSteeringExtents(cycle);
                ++entry;
                ++output;
            }
        }
    }
    InitializeCycleClass6List();
    HUMANS_AFS_Ptr = PACK_ReadAFS(directory, "HUMANS.afs");
    g_pszTempLoadedHumanSched = nullptr;
    PACK_SetCallbackBudget(1024);
    MaxNearNPCs = 5;
    if (g_areaIdCopy == AREA_DBYO)
        IsDBYO = 5;
    else
        IsDBYO = 4;
    if (g_MOBJ_needs_new_update) {
        ZeroFields();
        ProcessCycleInternal();
    } else {
        ResetAllCycleModelStates();
        ClearTaggedPayloadModels();
        ClearDynamicObjectModels();
        for (entry = g_NearQueue; entry; entry = next) {
            next = entry->nextDormantProgram;
            if (SelectBranchByFlagsAndDate(entry->ctx->moveConfig, type, &date) || !SHEN_NAME_VALUE(entry->ctx->areaID)) {
                MoveQueueEntry(entry, &(next), &(g_NearQueue), &(g_DormantPrograms));
                ResetCycleForScheduleRestart(entry->ctx);
                Update(entry);
            }
        }
        for (entry = g_DormantPrograms; entry; entry = next) {
            next = entry->nextDormantProgram;
            if (SelectBranchByFlagsAndDate(entry->ctx->moveConfig, type, &date) || !SHEN_NAME_VALUE(entry->ctx->areaID)) {
                ResetCycleForScheduleRestart(entry->ctx);
                Update(entry);
            }
        }
    }
    g_MOBJ_needs_new_update = 0;
}

void InitializeCycleClass6List() {
    int32_t count = 0;
    if (g_MOBJ_Cycles && g_MOBJ_num_entries) {
        int32_t index;
        for (index = 0; index < g_MOBJ_num_entries; ++index) {
            if (g_MOBJ_Cycles[index].moveConfig->cycleClassCode == 6)
                ++count;
        }
        if (count && g_pMOBJ) {
            int32_t index;
            MobjCycle **cycles;
            count = 0;
            cycles = ((MobjCycle **)(g_pMOBJ));
            for (index = 0; index < g_MOBJ_num_entries; ++index) {
                MobjCycle *const cycle = &g_MOBJ_Cycles[index];
                if (cycle->moveConfig->cycleClassCode == 6) {
                    cycle->motnCycleBlend = 0.5f;
                    cycle->u7.selectedMotionToken = 0;
                    cycle->morsSecondaryProgress = 0;
                    cycle->motnCycleYawDelta = 0;
                    cycle->motnCycleState = 0;
                    cycles[count++] = cycle;
                }
            }
        }
    }
    g_cycleClass6Count = count;
}

void InitializeDebugState() {
    ResetDebugState();
    g_debugCycleModel = GetBuiltInModel(3);
    g_debugCycleRetainedState[1] = 0;
    g_debugCycleRetainedState[0] = 0;
    g_debugCyclePosition.x = 0.0f;
    g_debugCyclePosition.y = 0.0f;
    g_debugCyclePosition.z = 0.0f;
}

void InitializeCycleMotionParameters(MobjCycle *unused0) {
}

int32_t EnsureHeapSpace() {
    g_MOBJ_TaskData = HLib_AllocHeapMemBlock(0x80, SHEN_NAME_VALUE(TASK_MOBJ));
    g_MOBJ_TaskData_0 = HLib_AllocHeapMemBlock(0x100, SHEN_NAME_VALUE(TASK_MOBJ));
    g_MOBJ_TaskData_1 = HLib_AllocHeapMemBlock(0x300, SHEN_NAME_VALUE(TASK_MOBJ));
    g_MOBJ_TaskData_2 = HLib_AllocHeapMemBlock(0x100, SHEN_NAME_VALUE(TASK_MOBJ));
    g_MOBJ_TaskData_3 = HLib_AllocHeapMemBlock(0x100, SHEN_NAME_VALUE(TASK_MOBJ));
    g_MOBJ_TaskData_4 = HLib_AllocHeapMemBlock(0x100, SHEN_NAME_VALUE(TASK_MOBJ));
    g_MOBJ_TaskData_5 = HLib_AllocHeapMemBlock(0x4b0, SHEN_NAME_VALUE(TASK_MOBJ));
    g_MOBJ_TaskData_6 = HLib_AllocHeapMemBlock(0x194, SHEN_NAME_VALUE(TASK_MOBJ));
    if (!g_MOBJ_TaskData_5 || !g_MOBJ_TaskData_6) {
        HLib_FreeTaskDataDefault(((TaskData *)(g_MOBJ_TaskData_6)));
        HLib_FreeTaskDataDefault(((TaskData *)(g_MOBJ_TaskData_5)));
        HLib_FreeTaskDataDefault(((TaskData *)(g_MOBJ_TaskData_4)));
        HLib_FreeTaskDataDefault(((TaskData *)(g_MOBJ_TaskData_3)));
        HLib_FreeTaskDataDefault(((TaskData *)(g_MOBJ_TaskData_2)));
        HLib_FreeTaskDataDefault(((TaskData *)(g_MOBJ_TaskData_1)));
        HLib_FreeTaskDataDefault(((TaskData *)(g_MOBJ_TaskData_0)));
        HLib_FreeTaskDataDefault(((TaskData *)(g_MOBJ_TaskData)));
    }
    return 1;
}

#if SHENMUE_IS_S1
int32_t MOBJ_ReturnZero_0() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t MOBJ_ReturnZero_1() {
    return 0;
}
#endif

uint32_t SetTimeFlag(uint32_t unused0, const int16_t *flag) {
    g_pCycleManagerTimeFlag = flag;
    return 1;
}

int8_t g_cycleCalendarDay = 0;

void ResetClock() {
    g_prevCycleSeconds = 0;
    strcpy(g_tmp_cm_path, "");
}

IntersectionEntry *g_cycleSteeringVolumes = nullptr;
IntersectionEntry *g_pIntersectionPtr = nullptr;

bool InitMemory() {
    bool result;
    IntersectionEntry **const intersection = &g_pIntersectionPtr;
    g_cycleSteeringVolumes = ((IntersectionEntry *)(HLib_AllocHeapMemBlock(0x700, SHEN_NAME_VALUE(TASK_MOBJ))));
    *intersection = nullptr;
    if (g_cycleSteeringVolumes) {
        HLib_KeepMemBlockOnReset(g_cycleSteeringVolumes);
        *intersection = g_cycleSteeringVolumes + kDynamicTurnVolumeCapacity;
        result = true;
    } else {
        result = false;
    }
    return result;
}

bool AllocateSoundWork() {
    bool result = false;
    void *const objects = HLib_AllocHeapMemBlock(0x140, SHEN_NAME_VALUE(TASK_MOBJ));
    g_cycleCollisionObjects = objects;
    if (objects) {
        HLib_KeepMemBlockOnReset(objects);
        result = true;
    }
    return result;
}

void MOBJ_InitializeTaggedPayloadPool() {
    int32_t index;
    for (index = 0; index < kCycleTaggedPayloadPoolSize; ++index) {
        TaggedPayload *const payload = &g_pMOBJ_HeapHead[index];
        payload->model = nullptr;
        payload->next = &g_pMOBJ_HeapHead[index + 1];
        payload->drawNext = nullptr;
    }
    g_pMOBJ_HeapHead[kCycleTaggedPayloadPoolSize - 1].next = nullptr;
    g_CycleManager_Current = g_pMOBJ_HeapHead;
    g_CM_obj_list = nullptr;
}

void BeginTaggedPayloadFrame() {
    g_CM_obj_list = nullptr;
}

void SetMOBJTaskPtr() {
    g_pMOBJ = HLib_AllocHeapMemBlock(0x40, SHEN_NAME_VALUE(TASK_MOBS));
    HLib_KeepMemBlockOnReset(g_pMOBJ);
}

void PreLoad_InitCycleman() {
    char directory[32];
    g_DormantPrograms = nullptr;
    g_NearQueue = nullptr;
    g_SimSetHead = nullptr;
    g_PromoteList = nullptr;
    g_MidQueue = nullptr;
    g_LoadQueue = nullptr;
    g_FarQueue = nullptr;
    g_RunningPrograms = nullptr;
    g_MOBJ_pData = nullptr;
    g_MOBJ_num_entries = 0;
    g_MOBJ_Cycles = nullptr;
    if (g_actNumber <= 0 || g_actNumber > 4)
        return;
    sprintf(directory, "misc", g_actNumber);
    g_MOBJ_num_entries = MoveObj_FindEntry_MSCR(directory, "CM_D000.BIN");
    g_MOBJ_pData = ((MobjEntry *)(HLib_AllocHeapMemBlock(g_MOBJ_num_entries * sizeof(MobjEntry), SHEN_NAME_VALUE(TASK_MOBJ))));
    g_MOBJ_Cycles = ((MobjCycle *)(HLib_AllocHeapMemBlock(g_MOBJ_num_entries * sizeof(MobjCycle), SHEN_NAME_VALUE(TASK_MOBJ))));
    HLib_KeepMemBlockOnReset(g_MOBJ_pData);
    HLib_KeepMemBlockOnReset(g_MOBJ_Cycles);
    MOBJ_AllocateTaskMemory();
    MOBJ_SetupTaskPointer();
    InitMemory();
    LoadMCIR();
    LoadMNRB();
    SetMOBJTaskPtr();
    LoadSHUT();
    AllocateSoundWork();
}

#endif
