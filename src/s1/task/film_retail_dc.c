#include "shenmue_dc.h"
#include "s1/task/film_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#include <string.h>

int32_t g_shouldUseTemporaryClearColour = 0;
Colour4b g_temporaryClearColour = SHEN_ZERO;

void ResetTemporaryClearColour() {
    g_shouldUseTemporaryClearColour = 0;
    g_temporaryClearColour.red = 0xff;
    g_temporaryClearColour.green = 0;
    g_temporaryClearColour.blue = 0;
    g_temporaryClearColour.alpha = 0;
}

Task *FILM_Init(uint16_t queue) {
    Task *const task = HLib_EnqueueTaskWithParameter(FILM_Callback, queue, 2, sizeof(FilmTaskData));
    FilmTaskData *const work = ((FilmTaskData *)(HLib_GetTaskDataForTask(task)));
    memset(work, 0, sizeof(*work));
    work->token = TASK_SCFT;
    HLib_DelayTask(task, 0);
    return task;
}

#endif
