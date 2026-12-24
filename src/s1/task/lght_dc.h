#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_LGHT_HPP)
#define SHENMUE_S1_TASK_LGHT_HPP
#include "s1/hlib_dc.h"

extern Task *g_lghtTask;

Task *LGHT_InitializeTask();
void LGHT_TaskCallback(TaskData *taskData);
void Script_lightCreatePoint(ScenarioContext *context, void *arguments);
void Script_lightUtils(ScenarioContext *context, void *arguments);
void Script_GetCameraInputDetails(ScenarioContext *context, void *arguments);
void UpdateEffectLightFromCameraAndBones(int32_t lightIndex);

#endif
