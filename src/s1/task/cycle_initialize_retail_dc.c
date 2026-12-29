#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include "s1/collision_dc.h"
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

MobjEntry *g_DormantPrograms;
MobjEntry *g_NearQueue;
MobjEntry *g_SimSetHead;
MobjEntry *g_PromoteList;
MobjEntry *g_MidQueue;
MobjEntry *g_LoadQueue;
MobjEntry *g_FarQueue;
MobjEntry *g_RunningPrograms;
MobjEntry *g_MOBJ_pData;
MobjCycle *g_MOBJ_Cycles;
int32_t g_MOBJ_num_entries;
TaggedPayload *g_pMOBJ_HeapHead;
void *g_pMOBJ = nullptr;
SteeringCollisionObject *g_cycleCollisionObjects;
TaggedPayload *g_CycleManager_Current;
TaggedPayload *g_CM_obj_list;
void *g_MOBJ_TaskData;
void *g_MOBJ_TaskData_0;
void *g_MOBJ_TaskData_1;
void *g_MOBJ_TaskData_2;
void *g_MOBJ_TaskData_3;
void *g_MOBJ_TaskData_4;
void *g_MOBJ_TaskData_5;
void *g_MOBJ_TaskData_6;
int32_t g_bHasLoadedHuman;
PackSlot *g_pszTempLoadedHumanSched;

uint32_t g_prevCycleSeconds;
const int16_t *g_pCycleManagerTimeFlag = nullptr;

int32_t g_cycleClass6Count;
int32_t g_debugCycleCount = 0;
int32_t g_debugCycleSelection = 0;
int32_t g_debugCycleEnabled = 0;
BuiltInModel *g_debugCycleModel = nullptr;
uint32_t g_debugCycleRetainedState[2];
Vector3 g_debugCyclePosition;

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

int8_t g_cycleCalendarDay;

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

IntersectionEntry *GetNextDynamicTurnVolume() {
    IntersectionEntry *volume;
    if (g_dynamicTurnCollisionVolumeCursor < g_dynamicTurnCollisionVolumeCount)
        volume = &g_cycleSteeringVolumes[g_dynamicTurnCollisionVolumeCursor++];
    else
        volume = nullptr;
    return volume;
}

IntersectionEntry *GetFirstDynamicTurnVolume() {
    g_dynamicTurnCollisionVolumeCursor = 0;
    return GetNextDynamicTurnVolume();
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

void CollectCollisionObjects() {
    Character *character;
    const CollisionQuery *shape;
    g_mobjCollisionObjectCount = 0;
    for (shape = COLS_BeginCharacterCollisionShape(&character); shape; shape = COLS_NextCharacterCollisionShape(&character)) {
        SteeringCollisionObject *object;
        if (g_mobjCollisionObjectCount >= 40)
            break;
        object = &g_cycleCollisionObjects[g_mobjCollisionObjectCount];
        object->character = character;
        object->shape = shape;
        g_mobjCollisionObjectCount++;
    }
}

SteeringCollisionObject *GetFirstSteeringCollisionObject() {
    g_mobjCollisionObjectCursor = 0;
    return GetNextSteeringCollisionObject();
}

SteeringCollisionObject *GetNextSteeringCollisionObject() {
    SteeringCollisionObject *object = nullptr;
    if (g_mobjCollisionObjectCursor < g_mobjCollisionObjectCount) {
        object = &g_cycleCollisionObjects[g_mobjCollisionObjectCursor];
        g_mobjCollisionObjectCursor++;
    }
    return object;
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
