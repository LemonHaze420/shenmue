#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_MOBJ_HPP)
#define SHENMUE_S1_TASK_MOBJ_HPP
#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/hlib_dc.h"

#define TASK_MOBJ ((shen_name)(SHEN_NAME4('M', 'O', 'B', 'J')))
#define TASK_MOBS ((shen_name)(SHEN_NAME4('M', 'O', 'B', 'S')))

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
extern TaggedPayload *g_pMOBJ_HeapHead;
extern TaggedPayload *g_CycleManager_Current;
extern TaggedPayload *g_CM_obj_list;
extern CycleMoveObjectRuntime *g_tmp_MOBJ;
extern CycleMoveObjectRuntime *g_cycleDynamicFreeList;
extern CycleMoveObjectRuntime *g_cycleDynamicActiveList;
extern void *g_MOBJ_TaskData_5;
extern void *g_MOBJ_TaskData_6;
void MOBJ_FreeTaskMemory();
void MOBJ_FreeDynamicWork();
void MOBJ_InitializeTaggedPayloadPool();
void MOBJ_InitializeDynamicPool();
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void SetMOBJTaskPtr();
#else
bool SetMOBJTaskPtr();
#endif
bool MOBJ_AllocateTaskMemory();
bool MOBJ_SetupTaskPointer();
#if SHENMUE_IS_DEMO
bool MOBJ_Setup(const char *directory, const char *filename, shen_name areaId);
#else
bool MOBJ_Setup(const char *filename, shen_name areaId);
#endif
void MOBJ_Cleanup();
bool MOBJ_ValidateCoreLifecycle();
bool MOBJ_ValidateDynamicLifecycle();
void MOBJ_SetEnabled(bool enabled);
void MOBJ_CoreCallback(TaskData *taskData);

#endif
