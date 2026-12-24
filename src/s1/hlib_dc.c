#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "s1/timing_dc.h"

#include <string.h>

TasksInfo g_TaskInfo = SHEN_ZERO;
Task *CurrentTask = nullptr;
int32_t HLib_DeltaTime = 0;

int32_t HLib_QueueWeatherCallback(TaskFunction callback, Task *parameter) {
    if (g_TaskInfo.CurrentTaskIdx < 32) {
        CurrentTask->taskFn = callback;
        g_TaskInfo.pWeatherTaskModule[g_TaskInfo.CurrentTaskIdx] = CurrentTask;
        g_TaskInfo.pWeatherTasks[g_TaskInfo.CurrentTaskIdx] = parameter;
        ++g_TaskInfo.CurrentTaskIdx;
        return 1;
    }
    return 0;
}

#if SHENMUE_IS_DEMO || SHENMUE_IS_S1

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

TaskData *HLib_AllocateTaskData(Task *task, uint32_t size) {
    TaskData *data = nullptr;
    if (!task->task_data_ptr) {
        data = ((TaskData *)(HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(TASK_TASK))));
        if (data)
            task->task_data_ptr = data;
    }
    return data;
}

void HLib_SetTaskCallbackToInitCallback(TaskData *taskData) {
    if (CurrentTask->mainExecutionIterations-- == 1) {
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
    taskIndex = 0;
    if (g_TaskInfo.CurrentTaskIdx <= 0) {
        g_TaskInfo.CurrentTaskIdx = 0;
        return;
    }

    do {
        Task *const parameter = g_TaskInfo.pWeatherTasks[taskIndex];
        CurrentTask = g_TaskInfo.pWeatherTaskModule[taskIndex];
        CurrentTask->taskFn(((intptr_t)(parameter)));
        ++taskIndex;
    } while (taskIndex < g_TaskInfo.CurrentTaskIdx);

    g_TaskInfo.CurrentTaskIdx = 0;
    CurrentTask = previousCurrentTask;
}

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

void HLib_InitTasks(TaskCallback rootCallback) {
    Task *const tasks = &(g_TaskInfo.taskQueue.rootTask);
    Task *root;
    Task *task;
    int32_t index;
    for (index = 1, task = tasks; index <= kTaskCount; ++index, ++task) {
        task->mainTaskCallbackFnPtr = nullptr;
        task->taskIndex = 0;
        task->r8b = 0;
        task->next = &tasks[index];
        task->nextInQueue = nullptr;
        task->parent = nullptr;
        task->child = nullptr;
        task->prevSibling = nullptr;
        task->nextSibling = nullptr;
        task->cleanupParent = nullptr;
        task->taskFn = nullptr;
        task->mainExecutionIterations = 0;
        task->initCallbackFnPtr = nullptr;
        task->autoInitTaskCallbackFnPtr = nullptr;
        task->InitialCleanupCount = 0;
        task->AutoCleanupCount = 0;
        task->task_data_ptr = nullptr;
    }

    root = tasks;
    root->mainTaskCallbackFnPtr = rootCallback;
    root->taskIndex = 0;
    root->r8b = 1;
    root->next = root;
    root->nextInQueue = root;

    NextTask = &tasks[1];
    g_TaskInfo.bTaskPauseEnqueue = 0;
    for (index = 0; index < 16; ++index)
        g_TaskInfo.moduleTaskQueue[index] = root;
    for (index = 0; index < 32; ++index)
        g_TaskInfo.pWeatherTaskModule[index] = nullptr;
    g_TaskInfo.CurrentTaskIdx = 0;
    CurrentTask = root;
}

SHEN_ATTR(noreturn) void ExecuteTasks() {
    CurrentTask = &g_TaskInfo.taskQueue.rootTask;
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
    if (nextFunctionIndex >= 16 || g_TaskInfo.bTaskPauseEnqueue || !NextTask) {
        return nullptr;
    }

    task = NextTask;
    NextTask = task->next;

    previous = (&g_TaskInfo)->moduleTaskQueue[nextFunctionIndex];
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
        if ((&g_TaskInfo)->moduleTaskQueue[index] == previous) {
            (&g_TaskInfo)->moduleTaskQueue[index] = task;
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

int32_t HLib_DestroyTask(Task *task) {
    int32_t wasPaused;
    Task *child;
    Task *parent;
    int32_t index;
    if (!task || !task->mainTaskCallbackFnPtr) {
        return 0;
    }

    wasPaused = g_TaskInfo.bTaskPauseEnqueue;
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
        if (g_TaskInfo.moduleTaskQueue[index] == task) {
            (&g_TaskInfo)->moduleTaskQueue[index] = task->next;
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
        HLib_PauseTaskRangeExecution(g_TaskInfo.CurrTaskIdx, g_TaskInfo.NextTaskIdx);
    }
    return 1;
}

int16_t HLib_GetCurrentTaskIndex() {
    int16_t index;
    if (!CurrentTask)
        index = 0;
    else
        index = CurrentTask->taskIndex;
    return index;
}

int32_t HLib_DestroyTasksInQueue(int16_t queue, int16_t order) {
    Task *task;
    if (!g_TaskInfo.bTaskPauseEnqueue && queue > 0 && queue < 16) {
        task = g_TaskInfo.moduleTaskQueue[queue - 1]->nextInQueue;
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
    if (g_TaskInfo.bTaskPauseEnqueue)
        return 0;
    for (; ((int16_t)(index)) < 16; ++index)
        HLib_DestroyTasksInQueue(((int16_t)(index)), order);
    return 1;
}
#else
int32_t HLib_DestroyTasksFromQueue(int32_t firstQueue) {
    uint32_t index;
    if (g_TaskInfo.bTaskPauseEnqueue)
        return 0;
    for (index = ((uint32_t)(firstQueue)); ((int16_t)(index)) < 16; ++index)
        HLib_DestroyTasksInQueue(((int16_t)(index)), -1);
    return 1;
}
#endif

Task *HLib_GetCurrentTask() {
    return CurrentTask;
}

Task *HLib_FindTaskByOrder(int16_t order, int32_t occurrence) {
    Task *task;
    Task *const root = &g_TaskInfo.taskQueue.rootTask;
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
    if (CurrentTask->AutoCleanupCount-- == 1) {
        CurrentTask->AutoCleanupCount = CurrentTask->InitialCleanupCount;
        CurrentTask->autoInitTaskCallbackFnPtr(CurrentTask->task_data_ptr);
    }
}

void HLib_ResumeTask(Task *task) {
    if (!task || !task->initCallbackFnPtr)
        return;
    if (task->autoInitTaskCallbackFnPtr && task->mainTaskCallbackFnPtr == ((TaskCallback)(&HLib_ProcessGenericAutoCleanup)))
        task->autoInitTaskCallbackFnPtr = task->initCallbackFnPtr;
    else
        task->mainTaskCallbackFnPtr = task->initCallbackFnPtr;
    task->initCallbackFnPtr = nullptr;
}

TaskData *HLib_GetTaskDataForTask(Task *task) {
    if (!task)
        return nullptr;
    return task->task_data_ptr;
}

int32_t HLib_SetTaskData(Task *task, TaskData *data) {
    if (!task)
        return 0;
    if (task->task_data_ptr)
        return 0;
    task->task_data_ptr = data;
    return 1;
}

void HLib_FreeTaskDataForTask(Task *task) {
    if (task && task->task_data_ptr) {
        HLib_FreeTaskData(task->task_data_ptr, ((int32_t)(SHEN_NAME_VALUE(TASK_TASK))));
        task->task_data_ptr = nullptr;
    }
}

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

int32_t HLib_DestroyCurrentTask() {
    return HLib_DestroyTask(CurrentTask);
}

int32_t HLib_PauseTaskRangeExecution(int16_t firstIndex, int16_t lastIndex) {
    Task *previousTask;
    Task *nextInQueue;
    if (firstIndex > 0 && lastIndex < 16 && firstIndex <= lastIndex) {
        if (g_TaskInfo.bTaskPauseEnqueue) {
            HLib_UnpauseTaskEnqueue();
        }
        previousTask = g_TaskInfo.moduleTaskQueue[firstIndex - 1];
        nextInQueue = g_TaskInfo.moduleTaskQueue[lastIndex]->nextInQueue;
        g_TaskInfo.CurrTaskIdx = firstIndex;
        g_TaskInfo.NextTaskIdx = lastIndex;
        g_TaskInfo.pPreviousTask = previousTask;
        g_TaskInfo.pCurrentNextInQueue = nextInQueue;
        g_TaskInfo.pPreviousTaskNextInQueue = previousTask->nextInQueue;
        g_TaskInfo.pCurrentNextInQueueNextTask = nextInQueue->next;
        g_TaskInfo.bTaskPauseEnqueue = 1;
        previousTask->nextInQueue = nextInQueue;
        nextInQueue->next = previousTask;
        return 1;
    }
    return 0;
}

void HLib_UnpauseTaskEnqueue() {
    if (!g_TaskInfo.bTaskPauseEnqueue) {
        return;
    }
    g_TaskInfo.bTaskPauseEnqueue = 0;
    g_TaskInfo.pPreviousTask->nextInQueue = g_TaskInfo.pPreviousTaskNextInQueue;
    g_TaskInfo.pCurrentNextInQueue->next = g_TaskInfo.pCurrentNextInQueueNextTask;
}

#if SHENMUE_IS_S1
void HLib_NoOp_1() {
}
#endif

