#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_UPDB_HPP)
#define SHENMUE_S1_TASK_UPDB_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/hlib_dc.h"

struct ScenarioStepStatMapEntry {
    float stepCode;
    int32_t statBit;
};

extern float g_lastScenarioStepFrom;
extern float g_lastMajorScenarioStepFrom;
extern float g_lastMajorScenarioStepTo;
extern int32_t g_currentStepElapsedFrames;
extern int32_t g_majorStepElapsedFrames;
extern int32_t g_lastScenarioStepDurationSeconds;
extern int32_t g_lastMajorScenarioStepDurationSeconds;
extern uint8_t g_scenarioStepDebugDurationsEnabled;
void RequestStep(float requestedStep) noexcept;
void ResetScenarioProgress();
int32_t UPDB_ToggleDurationDisplay(int32_t query);
void UpdateScenarioProgressStep();
void UPDB_Callback(TaskData *taskData);

#else

#pragma once
#include "s1/hlib_dc.h"

extern uint8_t g_scenarioStepDebugDurationsEnabled;

void RequestStep(int16_t requestedStep) noexcept;
void ResetScenarioProgress();
void UPDB_Callback(TaskData *taskData);
void UpdateScenarioProgressStep();
Task *UPDB_Init();
void UPDB_Shutdown();
Task *UPDB_GetTask();
bool UPDB_ValidateLifecycle();

struct ScenarioStepStatMapEntry {
    int16_t stepCode;
    int16_t statBit;
};

#endif

#endif
