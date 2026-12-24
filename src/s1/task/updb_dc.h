#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_UPDB_HPP)
#define SHENMUE_S1_TASK_UPDB_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/hlib_dc.h"

struct ScenarioStepStatMapEntry {
    float stepCode;
    int32_t statBit;
};

SHEN_INLINE constexpr ScenarioStepStatMapEntry kScenarioStepStatMap[56] = {{ 28.099998f,  841}, { 27.099998f,  540},
    { 25.199999f,  530}, { 25.099998f,  520}, { 24.5f,  510},
    { 24.4f,  500}, { 24.3f,  490}, { 24.199999f,  480},
    { 24.099998f,  470}, { 22.3f,  460}, { 22.199999f,  450},
    { 22.099998f,  440}, { 21.099998f,  430}, { 20.199999f,  420},
    { 20.099998f,  410}, { 19.3f,  400}, { 19.199999f,  390},
    { 19.099998f,  380}, { 18.099998f,  370}, { 17.5f,  360},
    { 17.4f,  350}, { 17.3f,  340}, { 17.199999f,  330},
    { 17.099998f,  320}, { 16.3f,  310}, { 16.199999f,  300},
    { 16.099998f,  290}, { 15.099999f,  280}, { 14.099999f,  270},
    { 13.099999f,  260}, { 12.299999f,  250}, { 12.2f,  240},
    { 12.099999f,  230}, { 11.2f,  220}, { 11.099999f,  210},
    { 10.2f,  200}, { 10.099999f,  190}, { 9.099999f,  180}, { 8.2f,  170},
    { 8.099999f,  160}, { 7.1f,  150}, { 6.1f,  140}, { 5.2999997f,  130},
    { 5.2f,  120}, { 5.1f,  110}, { 4.1f,  100}, { 3.1999998f,  80},
    { 3.1f,  70}, { 2.3f,  60}, { 2.1999998f,  50}, { 2.1f,  40},
    { 1.4f,  30}, { 1.3f,  20}, { 1.1999999f,  10}, { 1.0999999f,  5},
    { 0.0f,  0}};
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

SHEN_INLINE constexpr SHEN_ARRAY(ScenarioStepStatMapEntry, 81, kScenarioStepStatMap) = {SHEN_ARRAY_BEGIN{979, 979}, {241, 550}, {234, 545}, {233, 540},
    {232, 535}, {231, 530}, {225, 527}, {224, 525}, {223, 520}, {222, 510}, {221, 500}, {218, 480}, {217, 475}, {216, 470}, {215, 460}, {214, 450}, {213, 440},
    {212, 430}, {211, 420}, {203, 415}, {202, 410}, {201, 400}, {193, 395}, {192, 390}, {191, 380}, {181, 370}, {176, 360}, {175, 350}, {174, 345}, {173, 340},
    {172, 330}, {171, 320}, {164, 310}, {163, 305}, {162, 300}, {161, 290}, {154, 287}, {153, 285}, {152, 283}, {151, 280}, {141, 270}, {133, 266}, {132, 263},
    {131, 260}, {125, 250}, {124, 249}, {123, 248}, {122, 245}, {121, 242}, {114, 240}, {113, 230}, {112, 220}, {111, 210}, {102, 200}, {101, 190}, {91, 180},
    {84, 170}, {83, 168}, {82, 165}, {81, 160}, {71, 155}, {62, 150}, {61, 140}, {53, 130}, {52, 120}, {51, 110}, {43, 106}, {42, 103}, {41, 100}, {33, 90},
    {32, 80}, {31, 70}, {24, 65}, {23, 60}, {22, 50}, {21, 40}, {14, 30}, {13, 20}, {12, 10}, {11, 5}, {0, 0} SHEN_ARRAY_END};

#endif

#endif
