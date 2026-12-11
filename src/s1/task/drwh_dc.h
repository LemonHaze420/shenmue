#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_DRWH_HPP)
#define SHENMUE_S1_TASK_DRWH_HPP
#include "s1/hlib_dc.h"

Task *DRWH_Init();
void DRWH_Shutdown();
Task *DRWH_GetTask();
bool DRWH_ValidateLifecycle();

void CharDrawHuman_DRWH_Task_Callback(TaskData *taskData);

#endif
