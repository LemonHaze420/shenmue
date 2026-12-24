#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/mobj_dc.h"

TaggedPayload *g_pMOBJ_HeapHead = nullptr;
TaggedPayload *g_CycleManager_Current = nullptr;
TaggedPayload *g_CM_obj_list = nullptr;
CycleMoveObjectRuntime *g_tmp_MOBJ = nullptr;
CycleMoveObjectRuntime *g_cycleDynamicFreeList = nullptr;
CycleMoveObjectRuntime *g_cycleDynamicActiveList = nullptr;
void *g_MOBJ_TaskData_5 = nullptr;
void *g_MOBJ_TaskData_6 = nullptr;

int32_t EnsureHeapSpace() {
    g_MOBJ_TaskData_5 = HLib_AllocHeapMemBlock(0x4b0, TASK_MOBJ);
    g_MOBJ_TaskData_6 = HLib_AllocHeapMemBlock(0x194, TASK_MOBJ);
    if (!g_MOBJ_TaskData_5 || !g_MOBJ_TaskData_6) {
        HLib_FreeTaskDataDefault(((TaskData *)(g_MOBJ_TaskData_6)));
        HLib_FreeTaskDataDefault(((TaskData *)(g_MOBJ_TaskData_5)));
    }
    return 1;
}

bool MOBJ_AllocateTaskMemory() {
    if ((g_pMOBJ_HeapHead = ((TaggedPayload *)(HLib_AllocHeapMemBlock(0x898, TASK_MOBJ)))))
        return 1;
    return 0;
}

bool MOBJ_SetupTaskPointer() {
    if ((g_tmp_MOBJ = ((CycleMoveObjectRuntime *)(HLib_AllocHeapMemBlock(0x1000, TASK_MOBJ)))))
        return 1;
    return 0;
}

void MOBJ_FreeTaskMemory() {
    HLib_FreeTaskDataDefault(((TaskData *)(g_pMOBJ_HeapHead)));
}

void MOBJ_FreeDynamicWork() {
    HLib_FreeTaskDataDefault(((TaskData *)(g_tmp_MOBJ)));
}

void MOBJ_InitializeTaggedPayloadPool() {
    int32_t index;
    for (index = 0; index < 25; ++index) {
        TaggedPayload *payload = &(g_pMOBJ_HeapHead[index]);
        payload->identifier = 0;
        payload->model = nullptr;
        payload->next = &g_pMOBJ_HeapHead[index + 1];
        payload->drawNext = nullptr;
    }
    g_pMOBJ_HeapHead[24].next = nullptr;
    g_CycleManager_Current = g_pMOBJ_HeapHead;
    g_CM_obj_list = nullptr;
}

void MOBJ_InitializeDynamicPool() {
    int32_t index;
    for (index = 0; index < 32; index += 2) {
        g_tmp_MOBJ[index].next = &g_tmp_MOBJ[index + 1];
        g_tmp_MOBJ[index + 1].next = &g_tmp_MOBJ[index + 2];
    }
    g_tmp_MOBJ[31].next = nullptr;
    g_cycleDynamicFreeList = g_tmp_MOBJ;
    g_cycleDynamicActiveList = nullptr;
}

#endif
