#if !defined(__cplusplus) && !defined(SHENMUE_S1_HLIB_HPP)
#define SHENMUE_S1_HLIB_HPP
#include "common/types_dc.h"
#include "shenmue_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#if defined(SHENMUE_PLATFORM_DREAMCAST)

struct TaskData {
    shen_name taskToken;
    uint32_t content_size;
    TaskData *prev_ptr;
    TaskData *next_ptr;
    shen_name status;
    uint32_t alignment;
    void (*relocateCallback)(TaskData *, void *);
    uint32_t field_1c;
};

typedef void (*TaskCallback)(TaskData *);
typedef void (*TaskFunction)(intptr_t);

struct Task {
    TaskCallback mainTaskCallbackFnPtr;
    int16_t taskIndex;
    int16_t r8b;
    Task *next;
    Task *nextInQueue;
    Task *parent;
    Task *child;
    Task *cleanupParent;
    Task *prevSibling;
    Task *nextSibling;
    TaskFunction taskFn;
    uint32_t mainExecutionIterations;
    TaskCallback initCallbackFnPtr;
    TaskCallback autoInitTaskCallbackFnPtr;
    uint32_t InitialCleanupCount;
    uint32_t AutoCleanupCount;
    TaskData *task_data_ptr;
};

#endif

#define TASK_NONE ((shen_name)(SHEN_NAME4('N', 'O', 'N', 'E')))
#define TASK_ROOT ((shen_name)(SHEN_NAME4('R', 'O', 'O', 'T')))
#define TASK_TASK ((shen_name)(SHEN_NAME4('T', 'A', 'S', 'K')))
enum { kTaskCount = SHENMUE_IS_DEMO ? 400 : 300 };

struct TaskQueue {
    Task rootTask;
    Task tasks[kTaskCount - 1];
};

struct TasksInfo {
#if defined(SHENMUE_PLATFORM_DREAMCAST)
    TaskQueue taskQueue;
#endif
    Task *moduleTaskQueue[16];
    int32_t bTaskPauseEnqueue;
    int16_t CurrTaskIdx;
    int16_t NextTaskIdx;
    Task *pPreviousTask;
    Task *pCurrentNextInQueue;
    Task *pPreviousTaskNextInQueue;
    Task *pCurrentNextInQueueNextTask;
    int32_t CurrentTaskIdx;
    Task *pWeatherTaskModule[32];
#if defined(SHENMUE_PLATFORM_DREAMCAST)
    Task *pWeatherTasks[32];
#endif
};

#if defined(SHENMUE_PLATFORM_DREAMCAST)

#endif

extern Task *NextTask;

#define TASK_DEBUG_SIGNATURE ((shen_name)(SHEN_NAME4('T', 'A', 'K', 'E')))
extern uint32_t g_currentTaskDebugValue;
SHEN_ATTR(noreturn) void ExecuteTasks();
extern SHEN_BYTE g_shcImageEnd[];
#ifdef SHENMUE_DC_HOST_HEAP_BEGIN
#define kHeapBegin ((uintptr_t)(SHENMUE_DC_HOST_HEAP_BEGIN))
#else
#define kHeapBegin (((uintptr_t)(g_shcImageEnd)) & 0x1fffffffU)
#endif
#define kHeapEnd ((uintptr_t)(SHENMUE_IS_DEMO ? 0x0cd00000 : 0x0ced0000))

enum HeapBlockFlag SHEN_ENUM_BASE(uint32_t) { KeepOnReset = 0x01, Relocatable = 0x02, AllocatedFromEnd = 0x04, Relocated = 0x08, RelocationDisabled = 0x80 };

extern TasksInfo g_TaskInfo;
extern Task *CurrentTask;

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
struct HLibBinaryTreeNode {
    HLibBinaryTreeNode *greaterChild;
    HLibBinaryTreeNode *lessChild;
    int32_t key;
};

int32_t HLib_InsertTreeNode(HLibBinaryTreeNode **root, HLibBinaryTreeNode *node);
int32_t HLib_RemoveTreeNode(HLibBinaryTreeNode **root, HLibBinaryTreeNode *node);
HLibBinaryTreeNode *HLib_FindTreeNode(HLibBinaryTreeNode *root, int32_t key);
#endif
extern TaskData *g_pFirstTaskData;
extern SHEN_BYTE *g_pCurrentTaskData;
extern TaskData *g_pFirstTaskData_0;
extern int32_t HLib_DeltaTime;
extern TaskData *g_pLastTaskData;
extern TaskData *g_pLastTaskData_0;
extern SHEN_BYTE *g_renderTaskBase;

extern TaskData *g_mallocFirst;
extern TaskData *g_mallocLast;

void HLib_TaskQueueSetNONE();
void HLib_InitTasks(TaskCallback rootCallback);
Task *HLib_EnqueueTaskWithParameter(TaskCallback callback, int16_t queue, uint16_t order, uint32_t size);
Task *HLib_FindTaskByOrder(int16_t order, int32_t occurrence);
Task *HLib_GetCurrentTask();
int16_t HLib_GetCurrentTaskIndex();
void HLib_DelayTask(Task *task, uint32_t frames);
void HLib_DelayCurrentTask(uint32_t frames);
void HLib_ResumeTask(Task *task);
int32_t HLib_QueueWeatherCallback(TaskFunction callback, Task *parameter);
int32_t HLib_DestroyTasksInQueue(int16_t queue, int16_t order);
int32_t HLib_DestroyTasksFromQueue(int32_t firstQueue);
int32_t HLib_SetTaskData(Task *task, TaskData *data);
int32_t HLib_TransferTaskData(Task *source, Task *destination);
int32_t HLib_UpdateFrameTiming();
void HLib_Init();
void HLib_AllocationFailed();
void HLib_KeepMemBlockOnReset(void *data);
#if SHENMUE_IS_S1
void HLib_RequireAllocationToken(void *data);
#endif
#if SHENMUE_IS_S1
int32_t HLib_ReserveMemBlock(uintptr_t address, uint32_t bytes, shen_name token);
void HLib_ResetArena();
#endif
#if SHENMUE_IS_DEMO
void HLib_CompactHeap();
void *HLib_RelocateMemBlock(void *data);
#endif
int32_t HLib_ShrinkMemBlock(void *data, uint32_t size);
uint32_t HLib_GetAllocationToken(const void *data);
TaskData *HLib_GetNextAllocation(TaskData *data);
uint32_t HLib_GetAllocationSize(const void *data);
#if SHENMUE_IS_S1
void *HLib_GetHeapStats(uint32_t *total, uint32_t *largest, uint32_t *fragmented);
#else
void HLib_GetHeapStats(uint32_t *total, uint32_t *largest, uint32_t *fragmented);
#endif
uint32_t HLib_Malloc();
int32_t HLib_CanAllocate64ByteBlock(int32_t blockCount);
uint32_t HLib_GetLargestMallocFreeBlock();
void HLib_FreeUseSpaces();
void *UpdateTaskData_0();
void *HLib_AllocHeapMemBlock(uint32_t size, int32_t token);
void *HLib_AllocMemBlock(uint32_t size, int32_t token);
Task *HLib_EnqueueTaskWithoutParameter(TaskCallback callbackFunction, int16_t nextFunctionIndex, uint16_t r8b);
int32_t HLib_DestroyTask(Task *task);
int32_t HLib_DestroyCurrentTask();
int32_t HLib_PauseTaskRangeExecution(int16_t firstIndex, int16_t lastIndex);
void HLib_UnpauseTaskEnqueue();
TaskData *HLib_GetTaskDataForTask(Task *task);
TaskData *HLib_AllocateTaskData(Task *task, uint32_t size);
void HLib_FreeTaskDataForTask(Task *task);
void HLib_SetTaskMainCallback(Task *task, TaskCallback callback);
void HLib_SetCurrentTaskMainCallback(TaskCallback callback);
uint32_t HLib_GetRenderTaskBaseOffset();
uint32_t HLib_GetTaskDataOffset(const void *pointer);
void HLib_SetTaskCallbackToInitCallback(TaskData *);
void HLib_ProcessGenericAutoCleanup();
void SetMainCallbackToInitForCleanup(Task *task);
void MODU_DestroyAllTasks(Task *task);
void ExecuteWeatherTaskQueue_Internal();
void HLib_EnableTokenCheck(void *taskData);
void HLib_DisableTokenCheck(void *taskData);

void ROOT_Callback(TaskData *params);
uint32_t HLib_FreeTaskDataDefault(TaskData *taskData);
#if SHENMUE_IS_DEMO
#define HLib_FreeTaskData(taskData, token) HLib_FreeTaskDataDefault(taskData)
#else
uint32_t HLib_FreeTaskData(TaskData *taskData, int32_t token);
#endif

#if defined(SHENMUE_S1_SHC)
typedef struct HLibTaskDefinition {
    TaskCallback callback;
    int16_t queue;
    uint16_t order;
    uint32_t size;
    const struct HLibTaskDefinition *child;
    const struct HLibTaskDefinition *nextSibling;
} HLibTaskDefinition;
#endif

#endif
