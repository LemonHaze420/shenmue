#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_METK_HPP)
#define SHENMUE_S1_TASK_METK_HPP
#include "s1/hlib_dc.h"

Task *METK_Init();
void METK_Callback(TaskData *taskData);

#if SHENMUE_DC_HOST
bool EnqueueMETK();
#else
void EnqueueMETK();
#endif
void DestroyMETK();

Task *METK_GetTask();

#endif
