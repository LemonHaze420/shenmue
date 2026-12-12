#include "shenmue_dc.h"
#include "s1/task/motf_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/motion_registry_dc.h"
#endif

enum { kMotionFreeQueue = 12 };
enum { kMotionFreePriority = 2 };
static constexpr int32_t kMotionFreeTaskToken = ((int32_t)(SHEN_NAME4('M', 'O', 'T', 'F')));
static constexpr int32_t kTaskDataToken = ((int32_t)(SHEN_NAME4('T', 'A', 'S', 'K')));
static constexpr int32_t kUnfoAllocationToken = ((int32_t)(SHEN_NAME4('U', 'N', 'F', 'O')));



struct MotionFreeTaskData {
    uint32_t reserved_00;
};


#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
static Task *g_motionFreeTask = nullptr;
#endif

InvalidatedMotionRange *g_invalidatedMotionRange = nullptr;

void MOTF_DrainInvalidatedRanges() {
    InvalidatedMotionRange *range = g_invalidatedMotionRange;
    while (range) {
        InvalidatedMotionRange *const next = range->next;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
        UNFO_FreeMemory(range);
#else
        HLib_FreeTaskDataDefault(((TaskData *)(range)));
#endif
        range = next;
    }
    g_invalidatedMotionRange = nullptr;
}

bool MOTF_RegisterInvalidatedRange(uint16_t firstAnimId, uint16_t endAnimId) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    InvalidatedMotionRange *range;
    while (g_invalidatedMotionRange)
        g_invalidatedMotionRange = g_invalidatedMotionRange->next;
    range = ((InvalidatedMotionRange *)(UNFO_AllocateZeroedMemory(sizeof(InvalidatedMotionRange))));
    g_invalidatedMotionRange = range;
    range->endAnimId = endAnimId;
    range->firstAnimId = firstAnimId;
    range->next = nullptr;
    return true;
#else
    auto *const range = ((InvalidatedMotionRange *)(HLib_AllocMemBlock(sizeof(InvalidatedMotionRange), kUnfoAllocationToken)));
    if (!range)
        return false;

    range->endAnimId = endAnimId;
    range->firstAnimId = firstAnimId;
    range->reserved_04 = 0;
    range->next = nullptr;

    g_invalidatedMotionRange = range;
    return true;
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1

int32_t MOTF_IsAnimationOutsideRanges(uint16_t animationId) {
    InvalidatedMotionRange *range;
    for (range = g_invalidatedMotionRange; range; range = range->next) {
        if (animationId <= range->endAnimId && animationId >= range->firstAnimId)
            return 0;
    }
    return 1;
}
#else
bool MOTF_IsAnimationInvalidated(uint16_t animationId) {
    { const InvalidatedMotionRange *range = g_invalidatedMotionRange;
for (; range; range = range->next) {
        if (animationId >= range->firstAnimId && animationId <= range->endAnimId) {
            return true;
        }
    }
}
    return false;
}
#endif

void MotionFree_Callback(TaskData *taskData) {
    MOTF_DrainInvalidatedRanges();
}

#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
Task *MOTF_GetTask() {
    return g_motionFreeTask;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1

static void MotionFree_TaskCallback(TaskData *data) {
    MotionFree_Callback(data);
}

Task *MOTF_Init(int16_t queue) {
    return HLib_EnqueueTaskWithParameter(MotionFree_TaskCallback, queue, 2, sizeof(MotionFreeTaskData));
}
#else
Task *MOTF_Init() {
    Task *const task = HLib_EnqueueTaskWithoutParameter(MotionFree_Callback, kMotionFreeQueue, kMotionFreePriority);
    if (!task) {
        g_motionFreeTask = nullptr;
        return nullptr;
    }

    if (task->task_data_ptr) {
        task->initCallbackFnPtr = nullptr;
        task->mainTaskCallbackFnPtr = std::bit_cast<TaskCallback>(&HLib_DestroyCurrentTask);
        task->autoInitTaskCallbackFnPtr = nullptr;
        g_motionFreeTask = nullptr;
        return nullptr;
    }

    void *const data = HLib_AllocHeapMemBlock(sizeof(MotionFreeTaskData), kTaskDataToken);
    task->task_data_ptr = ((TaskData *)(data));
    if (!data) {
        task->initCallbackFnPtr = nullptr;
        task->mainTaskCallbackFnPtr = std::bit_cast<TaskCallback>(&HLib_DestroyCurrentTask);
        task->autoInitTaskCallbackFnPtr = nullptr;
        g_motionFreeTask = nullptr;
        return nullptr;
    }

    HLib_EnableTokenCheck(data);
    g_motionFreeTask = task;
    return task;
}
#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
void MOTF_Shutdown() {
    MOTF_DrainInvalidatedRanges();
    if (g_motionFreeTask)
        HLib_DestroyTask(g_motionFreeTask);
    g_motionFreeTask = nullptr;
}
#endif

