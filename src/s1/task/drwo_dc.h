#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_DRWO_HPP)
#define SHENMUE_S1_TASK_DRWO_HPP
#include "s1/hlib_dc.h"

Task *DRWO_Init();
void DRWO_Shutdown();
Task *DRWO_GetTask();
bool DRWO_ValidateLifecycle();

void CharDrawObject_DRWO_Task_Callback(TaskData *taskData);

#endif
