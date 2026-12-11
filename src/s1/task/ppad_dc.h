#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_PPAD_HPP)
#define SHENMUE_S1_TASK_PPAD_HPP
#include "s1/hlib_dc.h"

extern int32_t g_ppadNeedsSetup;

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void PPAD_Init(uint16_t queue);
void PPAD_RequestSetup();
#else
void PPAD_Init();
#endif
void PPAD_Callback(TaskData *taskData);

#endif
