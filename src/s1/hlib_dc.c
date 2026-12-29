#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "s1/timing_dc.h"

#include <string.h>

#if defined(SHENMUE_S1_SHC)
static Task g_taskQueue[kTaskCount];
static Task *g_moduleTaskQueue[16];
#define TASK_QUEUE_TAIL(index) g_moduleTaskQueue[(index)]
static struct {
    int32_t bTaskPauseEnqueue;
    int16_t CurrTaskIdx;
    int16_t NextTaskIdx;
    Task *pPreviousTask;
    Task *pCurrentNextInQueue;
    Task *pPreviousTaskNextInQueue;
    Task *pCurrentNextInQueueNextTask;
} g_pauseState;
static int32_t g_weatherCount;
static Task *g_weatherModules[32];
static Task *g_weatherTasks[32];
#else
TasksInfo g_TaskInfo = SHEN_ZERO;
#define g_taskQueue (&g_TaskInfo.taskQueue.rootTask)
#define g_moduleTaskQueue g_TaskInfo.moduleTaskQueue
#define TASK_QUEUE_TAIL(index) (&g_TaskInfo)->moduleTaskQueue[(index)]
#define g_pauseState g_TaskInfo
#define g_weatherCount g_TaskInfo.CurrentTaskIdx
#define g_weatherModules g_TaskInfo.pWeatherTaskModule
#define g_weatherTasks g_TaskInfo.pWeatherTasks
#endif

Task *CurrentTask = nullptr;
int32_t HLib_DeltaTime = 0;

int32_t HLib_QueueWeatherCallback(TaskFunction callback, Task *parameter) {
    if (g_weatherCount < 32) {
        CurrentTask->taskFn = callback;
        g_weatherModules[g_weatherCount] = CurrentTask;
        g_weatherTasks[g_weatherCount] = parameter;
        ++g_weatherCount;
        return 1;
    }
    return 0;
}

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO
int32_t HLib_InsertTreeNode(HLibBinaryTreeNode **root, HLibBinaryTreeNode *node) {
    node->greaterChild = nullptr;
    node->lessChild = nullptr;
    for (;;) {
        HLibBinaryTreeNode *const current = *root;
        if (!current) {
            *root = node;
            return 1;
        }
        if (node->key == current->key)
            return 0;
        root = node->key > current->key ? &current->greaterChild : &current->lessChild;
    }
}

int32_t HLib_RemoveTreeNode(HLibBinaryTreeNode **root, HLibBinaryTreeNode *node) {
    const int32_t key = node->key;
    HLibBinaryTreeNode *current;
    for (;;) {
        current = *root;
        if (current == node)
            break;
        if (current->key == key)
            return 0;
        root = key > current->key ? &current->greaterChild : &current->lessChild;
    }
    if (!node->greaterChild) {
        *root = node->lessChild;
    } else if (!node->lessChild) {
        *root = node->greaterChild;
    } else {
        HLibBinaryTreeNode **replacement = &node->lessChild;
        for (;;) {
            current = *replacement;
            if (!current->greaterChild)
                break;
            replacement = &current->greaterChild;
        }
        *replacement = current->lessChild;
        current->lessChild = node->lessChild;
        current->greaterChild = node->greaterChild;
        *root = current;
    }
    return 1;
}

HLibBinaryTreeNode *HLib_FindTreeNode(HLibBinaryTreeNode *root, int32_t key) {
    while (root && key != root->key)
        root = key > root->key ? root->greaterChild : root->lessChild;
    return root;
}
#endif

Task *NextTask = nullptr;

uint32_t g_currentTaskDebugValue = SHEN_NAME4('T', 'A', 'K', 'E');

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO
TaskData *HLib_AllocateTaskData(Task *task, uint32_t size) {
    TaskData *data = nullptr;
    if (!task->task_data_ptr) {
        data = ((TaskData *)(HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(TASK_TASK))));
        if (data)
            task->task_data_ptr = data;
    }
    return data;
}
#endif

void HLib_SetTaskCallbackToInitCallback(TaskData *taskData) {
#if defined(SHENMUE_S1_SHC)
    if (--CurrentTask->mainExecutionIterations == 0) {
#else
    if (CurrentTask->mainExecutionIterations-- == 1) {
#endif
        CurrentTask->mainTaskCallbackFnPtr = CurrentTask->initCallbackFnPtr;
        CurrentTask->initCallbackFnPtr = nullptr;
    }
}

void SetMainCallbackToInitForCleanup(Task *task) {
    if (!task || !task->initCallbackFnPtr) {
        return;
    }
    if (task->autoInitTaskCallbackFnPtr && task->mainTaskCallbackFnPtr == ((TaskCallback)(&HLib_ProcessGenericAutoCleanup))) {
        task->autoInitTaskCallbackFnPtr = task->initCallbackFnPtr;
        task->initCallbackFnPtr = nullptr;
    } else {
        task->mainTaskCallbackFnPtr = task->initCallbackFnPtr;
        task->initCallbackFnPtr = nullptr;
    }
}

void MODU_DestroyAllTasks(Task *task) {
    while (task) {
        Task *const child = task->child;
        Task *grandchild;
        task->mainTaskCallbackFnPtr = ((TaskCallback)(&HLib_DestroyCurrentTask));
        if (!child) {
            break;
        }
        grandchild = child->child;
        child->mainTaskCallbackFnPtr = ((TaskCallback)(&HLib_DestroyCurrentTask));
        if (grandchild) {
            MODU_DestroyAllTasks(grandchild);
        }
        task = child->nextSibling;
    }
}

void ExecuteWeatherTaskQueue_Internal() {
    int32_t taskIndex;
    Task *const previousCurrentTask = CurrentTask;
#if defined(SHENMUE_S1_SHC)
    for (taskIndex = 0; taskIndex < g_weatherCount; ++taskIndex) {
        CurrentTask = g_weatherModules[taskIndex];
        CurrentTask->taskFn((intptr_t)g_weatherTasks[taskIndex]);
    }
    CurrentTask = previousCurrentTask;
    g_weatherCount = 0;
#else
    taskIndex = 0;
    if (g_weatherCount <= 0) {
        g_weatherCount = 0;
        return;
    }

    do {
        Task *const parameter = g_weatherTasks[taskIndex];
        CurrentTask = g_weatherModules[taskIndex];
        CurrentTask->taskFn(((intptr_t)(parameter)));
        ++taskIndex;
    } while (taskIndex < g_weatherCount);

    g_weatherCount = 0;
    CurrentTask = previousCurrentTask;
#endif
}

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void HLib_EnableTokenCheck(void *taskData) {
    if (taskData) {
        TaskData *const header = ((TaskData *)(taskData)) - 1;
        header->alignment |= 0x10;
    }
}

void HLib_DisableTokenCheck(void *taskData) {
    if (taskData) {
        TaskData *const header = ((TaskData *)(taskData)) - 1;
        header->alignment &= ~0x10;
    }
}
#endif

void HLib_InitTasks(TaskCallback rootCallback) {
    Task *root;
    int32_t index;
    int32_t nextIndex;
    for (nextIndex = 1, index = 0; index < kTaskCount; ++index) {
        g_taskQueue[index].mainTaskCallbackFnPtr = nullptr;
        g_taskQueue[index].taskIndex = 0;
        g_taskQueue[index].r8b = 0;
        g_taskQueue[index].next = &g_taskQueue[nextIndex++];
        g_taskQueue[index].nextInQueue = nullptr;
        g_taskQueue[index].parent = nullptr;
        g_taskQueue[index].child = nullptr;
        g_taskQueue[index].prevSibling = nullptr;
        g_taskQueue[index].nextSibling = nullptr;
        g_taskQueue[index].cleanupParent = nullptr;
        g_taskQueue[index].taskFn = nullptr;
        g_taskQueue[index].mainExecutionIterations = 0;
        g_taskQueue[index].initCallbackFnPtr = nullptr;
        g_taskQueue[index].autoInitTaskCallbackFnPtr = nullptr;
        g_taskQueue[index].InitialCleanupCount = 0;
        g_taskQueue[index].AutoCleanupCount = 0;
        g_taskQueue[index].task_data_ptr = nullptr;
    }

    root = g_taskQueue;
    root->mainTaskCallbackFnPtr = rootCallback;
    root->taskIndex = 0;
    root->r8b = 1;
    root->next = root;
    root->nextInQueue = root;

    NextTask = &g_taskQueue[1];
    g_pauseState.bTaskPauseEnqueue = 0;
    for (index = 0; index < 16; ++index)
        g_moduleTaskQueue[index] = root;
    for (index = 0; index < 32; ++index)
        g_weatherModules[index] = nullptr;
    g_weatherCount = 0;
    CurrentTask = g_taskQueue;
}

SHEN_ATTR(noreturn) void ExecuteTasks() {
    CurrentTask = g_taskQueue;
    for (;;) {
        g_currentTaskDebugValue = CurrentTask->InitialCleanupCount;
        CurrentTask->mainTaskCallbackFnPtr(CurrentTask->task_data_ptr);
        CurrentTask = CurrentTask->nextInQueue;
    }
}

Task *HLib_EnqueueTaskWithoutParameter(TaskCallback callbackFunction, int16_t nextFunctionIndex, uint16_t r8b) {
    Task *task;
    Task *previous;
    Task *following;
    int32_t index;
    if (nextFunctionIndex >= 16 || g_pauseState.bTaskPauseEnqueue || !NextTask) {
        return nullptr;
    }

    task = NextTask;
    NextTask = task->next;

    previous = TASK_QUEUE_TAIL(nextFunctionIndex);
    following = previous->nextInQueue;
    task->next = previous;
    task->nextInQueue = following;
    previous->nextInQueue = task;
    following->next = task;

    task->taskIndex = nextFunctionIndex;
    task->r8b = ((int16_t)(r8b));
    task->mainTaskCallbackFnPtr = callbackFunction;
    task->parent = CurrentTask;
    task->child = nullptr;
    task->cleanupParent = nullptr;
    task->initCallbackFnPtr = nullptr;
    task->autoInitTaskCallbackFnPtr = nullptr;
    task->task_data_ptr = nullptr;
    task->nextSibling = nullptr;

    for (index = nextFunctionIndex; index < 16; ++index) {
        if (TASK_QUEUE_TAIL(index) == previous) {
            TASK_QUEUE_TAIL(index) = task;
        }
    }

    task->prevSibling = CurrentTask->cleanupParent;
    if (task->prevSibling) {
        CurrentTask->cleanupParent->nextSibling = task;
    } else {
        CurrentTask->child = task;
    }
    CurrentTask->cleanupParent = task;
    return task;
}

#if defined(SHENMUE_S1_SHC)
Task *HLib_EnqueueTaskInCurrentQueue(TaskCallback callback, uint16_t order) {
    return HLib_EnqueueTaskWithoutParameter(callback, CurrentTask->taskIndex, order);
}

Task *HLib_EnqueueChildTaskWithoutParameter(Task *parent, TaskCallback callback, int16_t queue, uint16_t order) {
    Task *previous;
    Task *task;
    if (!parent)
        return nullptr;
    previous = CurrentTask;
    CurrentTask = parent;
    task = HLib_EnqueueTaskWithoutParameter(callback, queue, order);
    CurrentTask = previous;
    return task;
}
#endif

int32_t HLib_DestroyTask(Task *task) {
    int32_t wasPaused;
    Task *child;
    Task *parent;
    int32_t index;
    if (!task || !task->mainTaskCallbackFnPtr) {
        return 0;
    }

    wasPaused = g_pauseState.bTaskPauseEnqueue;
#if SHENMUE_IS_DEMO
    if (wasPaused) {
        return 0;
    }
#else
    if (wasPaused) {
        HLib_UnpauseTaskEnqueue();
    }
#endif

    for (index = task->taskIndex; index < 16; ++index) {
        if (g_moduleTaskQueue[index] == task) {
            TASK_QUEUE_TAIL(index) = task->next;
        }
    }

    task->next->nextInQueue = task->nextInQueue;
    task->nextInQueue->next = task->next;
    task->next = NextTask;
    NextTask = task;
    task->mainTaskCallbackFnPtr = nullptr;

    for (child = task->child; child; child = child->nextSibling) {
        child->parent = nullptr;
    }
    parent = task->parent;
    if (parent) {
        if (parent->child == task) {
            parent->child = task->nextSibling;
        }
        if (parent->cleanupParent == task) {
            parent->cleanupParent = task->prevSibling;
        }
    }
    if (task->prevSibling) {
        task->prevSibling->nextSibling = task->nextSibling;
    }
    if (task->nextSibling) {
        task->nextSibling->prevSibling = task->prevSibling;
    }

    task->prevSibling = nullptr;
    task->nextSibling = nullptr;
    task->child = nullptr;
    task->cleanupParent = nullptr;
    if (task->task_data_ptr) {
        HLib_FreeTaskDataForTask(task);
    }
    if (wasPaused) {
        HLib_PauseTaskRangeExecution(g_pauseState.CurrTaskIdx, g_pauseState.NextTaskIdx);
    }
    return 1;
}

#if defined(SHENMUE_S1_SHC)
int32_t HLib_DestroyAllTasksInQueue(int16_t queue) {
    return HLib_DestroyTasksInQueue(queue, -1);
}
#endif

int32_t HLib_DestroyTasksInQueue(int16_t queue, int16_t order) {
    Task *task;
    if (!g_pauseState.bTaskPauseEnqueue && queue > 0 && queue < 16) {
        task = g_moduleTaskQueue[queue - 1]->nextInQueue;
        while (task->taskIndex == queue) {
            if (order == -1)
                task->mainTaskCallbackFnPtr = ((TaskCallback)(&HLib_DestroyCurrentTask));
            else if (task->r8b == order)
                task->mainTaskCallbackFnPtr = ((TaskCallback)(&HLib_DestroyCurrentTask));
            task = task->nextInQueue;
        }
        return 1;
    }
    return 0;
}

#if SHENMUE_IS_S1
int32_t HLib_DestroyTasksFromQueueByOrder(int32_t firstQueue, int16_t order);

int32_t HLib_DestroyTasksFromQueue(int32_t firstQueue) {
    return HLib_DestroyTasksFromQueueByOrder(firstQueue, -1);
}

int32_t HLib_DestroyTasksFromQueueByOrder(int32_t firstQueue, int16_t order) {
    int32_t index = firstQueue;
    if (g_pauseState.bTaskPauseEnqueue)
        return 0;
    for (; ((int16_t)(index)) < 16; ++index)
        HLib_DestroyTasksInQueue(((int16_t)(index)), order);
    return 1;
}
#else
int32_t HLib_DestroyTasksFromQueue(int32_t firstQueue) {
    uint32_t index;
    if (g_pauseState.bTaskPauseEnqueue)
        return 0;
    for (index = ((uint32_t)(firstQueue)); ((int16_t)(index)) < 16; ++index)
        HLib_DestroyTasksInQueue(((int16_t)(index)), -1);
    return 1;
}
#endif

#if defined(SHENMUE_S1_SHC)
int32_t HLib_IsTaskActive(Task *task) {
#if SHENMUE_IS_DEMO
    return task->mainTaskCallbackFnPtr != nullptr;
#else
    if (task)
        return task->mainTaskCallbackFnPtr != nullptr;
    return 0;
#endif
}
#endif

Task *HLib_GetCurrentTask() {
    return CurrentTask;
}

#if defined(SHENMUE_S1_SHC)
Task *HLib_GetCurrentTaskNext() {
    Task *value;
    if (!CurrentTask)
        value = nullptr;
    else
        value = CurrentTask->next;
    return value;
}

Task *HLib_GetTaskNext(Task *task) {
    if (!task)
        return nullptr;
    return task->next;
}

Task *HLib_GetCurrentTaskNextInQueue() {
    Task *value;
    if (!CurrentTask)
        value = nullptr;
    else
        value = CurrentTask->nextInQueue;
    return value;
}

Task *HLib_GetTaskNextInQueue(Task *task) {
    if (!task)
        return nullptr;
    return task->nextInQueue;
}

Task *HLib_GetCurrentTaskParent() {
    Task *value;
    if (!CurrentTask)
        value = nullptr;
    else
        value = CurrentTask->parent;
    return value;
}

Task *HLib_GetTaskParent(Task *task) {
    if (!task)
        return nullptr;
    return task->parent;
}

Task *HLib_GetCurrentTaskChild() {
    Task *value;
    if (!CurrentTask)
        value = nullptr;
    else
        value = CurrentTask->child;
    return value;
}

Task *HLib_GetTaskChild(Task *task) {
    if (!task)
        return nullptr;
    return task->child;
}

Task *HLib_GetCurrentTaskPreviousSibling() {
    Task *value;
    if (!CurrentTask)
        value = nullptr;
    else
        value = CurrentTask->prevSibling;
    return value;
}

Task *HLib_GetTaskPreviousSibling(Task *task) {
    if (!task)
        return nullptr;
    return task->prevSibling;
}

Task *HLib_GetCurrentTaskNextSibling() {
    Task *value;
    if (!CurrentTask)
        value = nullptr;
    else
        value = CurrentTask->nextSibling;
    return value;
}

Task *HLib_GetTaskNextSibling(Task *task) {
    if (!task)
        return nullptr;
    return task->nextSibling;
}

#endif

int16_t HLib_GetCurrentTaskIndex() {
    int16_t index;
    if (!CurrentTask)
        index = 0;
    else
        index = CurrentTask->taskIndex;
    return index;
}

#if defined(SHENMUE_S1_SHC)

int16_t HLib_GetTaskIndex(Task *task) {
    if (!task)
        return 0;
    return task->taskIndex;
}

int16_t HLib_GetCurrentTaskOrder() {
    int16_t value;
    if (!CurrentTask)
        value = 0;
    else
        value = CurrentTask->r8b;
    return value;
}

int16_t HLib_GetTaskOrder(Task *task) {
    if (!task)
        return 0;
    return task->r8b;
}

Task *HLib_GetFirstTaskInQueue(int16_t queue) {
    if (queue == 0)
        return g_taskQueue;
    if (queue > 0 && queue < 16) {
        Task *task = g_moduleTaskQueue[queue - 1]->nextInQueue;
        if (task->taskIndex == queue)
            return task;
    }
    return nullptr;
}

Task *HLib_GetLastTaskInQueue(int16_t queue) {
    if (queue > 0 && queue < 16) {
        Task *task = g_moduleTaskQueue[queue];
        if (task->taskIndex == queue)
            return task;
    }
    return nullptr;
}
#endif

Task *HLib_FindTaskByOrder(int16_t order, int32_t occurrence) {
    Task *task;
    Task *const root = g_taskQueue;
    task = root;
    for (;;) {
        if (task->r8b == order) {
            occurrence = ((int32_t)(((uint32_t)(occurrence)) - 1U));
            if (occurrence <= 0)
                return task;
        }
        task = task->nextInQueue;
        if (task == root)
            return nullptr;
    }
}

void HLib_SetCurrentTaskMainCallback(TaskCallback callback) {
    HLib_SetTaskMainCallback(CurrentTask, callback);
}

void HLib_SetTaskMainCallback(Task *task, TaskCallback callback) {
    if (task) {
        task->mainTaskCallbackFnPtr = callback;
        task->initCallbackFnPtr = nullptr;
        task->autoInitTaskCallbackFnPtr = nullptr;
    }
}

void HLib_DelayCurrentTask(uint32_t frames) {
    HLib_DelayTask(CurrentTask, frames);
}

void HLib_DelayTask(Task *task, uint32_t frames) {
    if (task) {
        if (!task->initCallbackFnPtr) {
            task->initCallbackFnPtr = task->mainTaskCallbackFnPtr;
            task->mainExecutionIterations = frames;
            task->mainTaskCallbackFnPtr = HLib_SetTaskCallbackToInitCallback;
        }
        task->mainExecutionIterations = frames;
    }
}

void HLib_ProcessGenericAutoCleanup() {
#if defined(SHENMUE_S1_SHC)
    if (--CurrentTask->AutoCleanupCount == 0) {
#else
    if (CurrentTask->AutoCleanupCount-- == 1) {
#endif
        CurrentTask->AutoCleanupCount = CurrentTask->InitialCleanupCount;
        CurrentTask->autoInitTaskCallbackFnPtr(CurrentTask->task_data_ptr);
    }
}

#if defined(SHENMUE_S1_SHC)
void HLib_ResumeCurrentTask() {
    HLib_ResumeTask(CurrentTask);
}
#endif

void HLib_ResumeTask(Task *task) {
    if (!task || !task->initCallbackFnPtr)
        return;
    if (task->autoInitTaskCallbackFnPtr && task->mainTaskCallbackFnPtr == ((TaskCallback)(&HLib_ProcessGenericAutoCleanup)))
        task->autoInitTaskCallbackFnPtr = task->initCallbackFnPtr;
    else
        task->mainTaskCallbackFnPtr = task->initCallbackFnPtr;
    task->initCallbackFnPtr = nullptr;
}

#if defined(SHENMUE_S1_SHC)
TaskData *HLib_GetCurrentTaskData() {
    TaskData *data;
    if (!CurrentTask)
        data = nullptr;
    else
        data = CurrentTask->task_data_ptr;
    return data;
}
#endif

TaskData *HLib_GetTaskDataForTask(Task *task) {
    if (!task)
        return nullptr;
    return task->task_data_ptr;
}

#if defined(SHENMUE_S1_SHC)
int32_t HLib_SetCurrentTaskData(TaskData *data) {
    return HLib_SetTaskData(CurrentTask, data);
}
#endif

int32_t HLib_SetTaskData(Task *task, TaskData *data) {
    if (!task)
        return 0;
    if (task->task_data_ptr)
        return 0;
    task->task_data_ptr = data;
    return 1;
}

#if defined(SHENMUE_S1_SHC)
TaskData *HLib_AllocateCurrentTaskData(uint32_t size) {
    return HLib_AllocateTaskData(CurrentTask, size);
}

#if SHENMUE_IS_S1
TaskData *HLib_AllocateTaskDataWithToken(Task *task, uint32_t size, int32_t token) {
    TaskData *data;
    if (!task || task->task_data_ptr)
        return nullptr;
    data = HLib_AllocHeapMemBlock(size, token);
    HLib_EnableTokenCheck(data);
    task->task_data_ptr = data;
    return data;
}

TaskData *HLib_AllocateTaskData(Task *task, uint32_t size) {
    return HLib_AllocateTaskDataWithToken(task, size, SHEN_NAME_VALUE(TASK_TASK));
}
#endif

void HLib_FreeCurrentTaskData() {
    HLib_FreeTaskDataForTask(CurrentTask);
}
#endif

void HLib_FreeTaskDataForTask(Task *task) {
    if (task && task->task_data_ptr) {
        HLib_FreeTaskData(task->task_data_ptr, ((int32_t)(SHEN_NAME_VALUE(TASK_TASK))));
        task->task_data_ptr = nullptr;
    }
}

#if defined(SHENMUE_S1_SHC)
int32_t HLib_TransferCurrentTaskData(Task *destination) {
    Task *source = CurrentTask;
    return HLib_TransferTaskData(source, destination);
}
#endif

int32_t HLib_TransferTaskData(Task *source, Task *destination) {
    if (!source || !destination || destination->task_data_ptr)
        return 0;
    destination->task_data_ptr = source->task_data_ptr;
    source->task_data_ptr = nullptr;
    return 1;
}

Task *HLib_EnqueueTaskWithParameter(TaskCallback callback, int16_t queue, uint16_t order, uint32_t size) {
    Task *task;
    if ((task = HLib_EnqueueTaskWithoutParameter(callback, queue, order)) != nullptr) {
        if (HLib_AllocateTaskData(task, size))
            return task;
        HLib_SetTaskMainCallback(task, ((TaskCallback)(&HLib_DestroyCurrentTask)));
    }
    return nullptr;
}

#if defined(SHENMUE_S1_SHC)
Task *HLib_EnqueueChildTask(Task *parent, TaskCallback callback, int16_t queue, uint16_t order, uint32_t size) {
    Task *previous;
    Task *task;
    if (!parent)
        return nullptr;
    previous = CurrentTask;
    CurrentTask = parent;
    task = HLib_EnqueueTaskWithParameter(callback, queue, order, size);
    CurrentTask = previous;
    return task;
}
#endif

int32_t HLib_DestroyCurrentTask() {
    return HLib_DestroyTask(CurrentTask);
}

#if defined(SHENMUE_S1_SHC)

static uint32_t g_enqueuedTaskCount;
static Task *g_enqueuedTaskRoot;

void MarkTaskForDestruction(Task *task);

static int32_t HLib_EnqueueTaskBranch(const HLibTaskDefinition *definition) {
    Task *const previous = CurrentTask;
    int32_t success = 1;
    if ((CurrentTask = HLib_EnqueueTaskWithParameter(definition->callback, definition->queue, definition->order, definition->size)) == nullptr) {
        if (g_enqueuedTaskCount)
            MarkTaskForDestruction(g_enqueuedTaskRoot);
        success = 0;
    } else {
        ++g_enqueuedTaskCount;
    }
    if (success && definition->child)
        success = HLib_EnqueueTaskBranch(definition->child);
    CurrentTask = previous;
    if (success && definition->nextSibling)
        success = HLib_EnqueueTaskBranch(definition->nextSibling);
    return success;
}

Task *HLib_EnqueueTaskTree(const HLibTaskDefinition *definition) {
    g_enqueuedTaskCount = 0;
    g_enqueuedTaskRoot = NextTask;
    if (HLib_EnqueueTaskBranch(definition))
        return g_enqueuedTaskRoot;
    return nullptr;
}

#if !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#include "s1/hlib_task_destroy_dc.inc"
#endif
#endif

int32_t HLib_PauseTaskRangeExecution(int16_t firstIndex, int16_t lastIndex) {
    Task *previousTask;
    Task *nextInQueue;
    if (firstIndex > 0 && lastIndex < 16 && firstIndex <= lastIndex) {
        if (g_pauseState.bTaskPauseEnqueue) {
            HLib_UnpauseTaskEnqueue();
        }
        previousTask = g_moduleTaskQueue[firstIndex - 1];
        nextInQueue = g_moduleTaskQueue[lastIndex]->nextInQueue;
        g_pauseState.CurrTaskIdx = firstIndex;
        g_pauseState.NextTaskIdx = lastIndex;
        g_pauseState.pPreviousTask = previousTask;
        g_pauseState.pCurrentNextInQueue = nextInQueue;
        g_pauseState.pPreviousTaskNextInQueue = previousTask->nextInQueue;
        g_pauseState.pCurrentNextInQueueNextTask = nextInQueue->next;
        g_pauseState.bTaskPauseEnqueue = 1;
        previousTask->nextInQueue = nextInQueue;
        nextInQueue->next = previousTask;
        return 1;
    }
    return 0;
}

void HLib_UnpauseTaskEnqueue() {
    if (!g_pauseState.bTaskPauseEnqueue) {
        return;
    }
    g_pauseState.bTaskPauseEnqueue = 0;
    g_pauseState.pPreviousTask->nextInQueue = g_pauseState.pPreviousTaskNextInQueue;
    g_pauseState.pCurrentNextInQueue->next = g_pauseState.pCurrentNextInQueueNextTask;
}

#if defined(SHENMUE_S1_SHC)
int32_t HLib_IsTaskEnqueuePaused() {
    return g_pauseState.bTaskPauseEnqueue;
}
#endif

#if SHENMUE_IS_S1
void HLib_NoOp_1() {
}
#endif
