#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_METK_HPP)
#define SHENMUE_S1_TASK_METK_HPP
#include "s1/hlib_dc.h"

Task *METK_Init();
void METK_Callback(TaskData *taskData);

bool EnqueueMETK();
void DestroyMETK();

Task *METK_GetTask();

#endif
