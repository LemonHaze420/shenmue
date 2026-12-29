#include "shenmue_dc.h"
#include "s1/task/wind_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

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
