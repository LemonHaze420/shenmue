#include "shenmue_dc.h"
#include "s1/task/wind_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

Task *g_defaultTextWindowTask = nullptr;

static void WindowTaskCallback(TaskData *data) {
    WindTaskData *const work = ((WindTaskData *)(data));
    int32_t index;
    for (index = 0; index < 5; ++index) {
        WindEntry *window = &work->entries[index];
        if (window->flags & 1U)
            WIND_UpdateEntry_WindEntry_WindTaskData(window, work);
    }
}

Task *EnqueueWNDT(int16_t queue) {
    WindTaskData *work;
    int32_t index;
    g_defaultTextWindowTask = HLib_EnqueueTaskWithParameter(WindowTaskCallback, queue, 2, sizeof(WindTaskData));
    work = ((WindTaskData *)(HLib_GetTaskDataForTask(g_defaultTextWindowTask)));
    work->identifier = SHEN_NAME_VALUE(TASK_WNDT);
    for (index = 0; index < 5; ++index)
        work->entries[index].flags = 0;
    work->tailWord = 1;
    return g_defaultTextWindowTask;
}

void WIND_SelectTextFont(Task *task, int32_t mode) {
    WindTaskData *work;
    if (!task)
        task = g_defaultTextWindowTask;
    work = ((WindTaskData *)(HLib_GetTaskDataForTask(task)));
    work->tailWord = mode;
}

#if SHENMUE_IS_S1
void WIND_NoOp_0(void) {
}
#endif

#if SHENMUE_IS_S1
void WIND_NoOp_1(void) {
}
#endif

#endif
