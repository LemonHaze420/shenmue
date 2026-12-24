#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#include "s1/task/updb_dc.h"
#include "s1/initialization_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/debug_print_dc.h"

uint8_t g_scenarioStepDebugDurationsEnabled = 0;
float g_lastScenarioStepFrom = 0.0f;
float g_lastMajorScenarioStepFrom = 0.0f;
float g_lastMajorScenarioStepTo = 0.0f;
int32_t g_currentStepElapsedFrames = 0;
int32_t g_majorStepElapsedFrames = 0;
int32_t g_lastScenarioStepDurationSeconds = 0;
int32_t g_lastMajorScenarioStepDurationSeconds = 0;

void RequestStep(float requestedStep) noexcept {
    g_lastScenarioStepFrom = requestedStep;
    g_lastMajorScenarioStepFrom = requestedStep;
    g_lastMajorScenarioStepTo = requestedStep;
    g_currentStepElapsedFrames = 0;
    g_majorStepElapsedFrames = 0;
    g_lastScenarioStepDurationSeconds = 0;
    g_lastMajorScenarioStepDurationSeconds = 0;
}

void ResetScenarioProgress() {
    g_currentScenarioStep = 0.0f;
    RequestStep(0.0f);
}
#else
#include "s1/task/updb_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/sygh_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/task/esop_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

extern SHEN_ARRAY(uint8_t, 128, g_shenmueFlags);
extern SHEN_ARRAY(uint32_t, 5, g_saveDataRelated);
extern int32_t g_bDebugLog;
uint8_t g_scenarioStepDebugDurationsEnabled = 0;
Task *g_updbTask = nullptr;

#include "s1/task/save_retail_dc.h"

struct ScenarioStepTimers {
    int32_t currentFrames;
    int32_t majorFrames;
    int32_t lastSeconds;
    int32_t lastMajorSeconds;
};

struct ScenarioStepHistory {
    int16_t from;
    int16_t majorFrom;
    int16_t majorTo;
};

#define g_stepElapsedSeconds (g_playerStats.pages.scenarioStepElapsedSeconds)
static struct ScenarioStepTimers g_scenarioStepTimers = SHEN_ZERO;
ScenarioStepValue g_currentScenarioStep = 0;
static struct ScenarioStepHistory g_scenarioStepHistory = SHEN_ZERO;

static int16_t StepMapIndex(int16_t step) noexcept;

void UPDB_Callback(TaskData *unused) {
    UpdateScenarioProgressStep();
}

void UPDB_Nullsub() {
}

void RequestStep(int16_t requestedStep) noexcept {
    struct ScenarioStepHistory *const history = &g_scenarioStepHistory;
    int32_t index;
    history->from = requestedStep;
    history->majorFrom = requestedStep;
    history->majorTo = requestedStep;
    index = StepMapIndex(requestedStep);
    {
    int32_t *const elapsed = g_stepElapsedSeconds;
    struct ScenarioStepTimers *const timers = &g_scenarioStepTimers;
    timers->currentFrames = elapsed[index] * 30;
    timers->majorFrames = 0;
    timers->lastSeconds = elapsed[index] * 30;
    timers->lastMajorSeconds = 0;
    }
}

void ResetScenarioProgress() {
    g_currentScenarioStep = 0;
    RequestStep(0);
}
#endif

int32_t UPDB_ToggleDurationDisplay(int32_t query) {
    if (!query)
        g_scenarioStepDebugDurationsEnabled = (g_scenarioStepDebugDurationsEnabled + 1U) & 1U;
    return ((int8_t)(g_scenarioStepDebugDurationsEnabled));
}

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void UpdateScenarioProgressStep() {
    const float previousStep = g_currentScenarioStep;
    {
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(kScenarioStepStatMap) / sizeof(kScenarioStepStatMap[0]); ++arrayIndex0) {
        const ScenarioStepStatMapEntry *entry = &kScenarioStepStatMap[arrayIndex0];

        if ((*entry).stepCode == 0.0f)
            break;
        if (GetFlag(((int16_t)((*entry).statBit)))) {
            if (g_currentScenarioStep > (*entry).stepCode)
                RequestStep((*entry).stepCode);
            g_currentScenarioStep = (*entry).stepCode;
            break;
        }
    
    }
}
    ++g_currentStepElapsedFrames;
    ++g_majorStepElapsedFrames;
    if (previousStep != g_currentScenarioStep) {
        int32_t nextMajor;
        int32_t previousMajor;
        g_lastScenarioStepDurationSeconds = g_currentStepElapsedFrames / 30;
        g_currentStepElapsedFrames = 0;
        g_lastScenarioStepFrom = previousStep;
        nextMajor = ((int32_t)(g_currentScenarioStep * 10.0f)) / 10;
        previousMajor = ((int32_t)(previousStep * 10.0f)) / 10;
        if (nextMajor - previousMajor >= 1) {
            g_lastMajorScenarioStepDurationSeconds = g_majorStepElapsedFrames / 30;
            g_majorStepElapsedFrames = 0;
            g_lastMajorScenarioStepFrom = previousStep;
            g_lastMajorScenarioStepTo = g_currentScenarioStep;
        }
    }
    if (g_bDebugLog && !CVWK_QuerySequenceHold()) {
        set_debug_text_position(14, 2);
        DrawText_Debug("STEP %2.1f", g_currentScenarioStep);
        if (g_scenarioStepDebugDurationsEnabled) {
            int32_t majorSeconds;
            const int32_t seconds = g_lastScenarioStepDurationSeconds;
            set_debug_text_position(9, 3);
            DrawText_Debug("%2.1f>%2.1f %2d:%02d:%02d", g_lastScenarioStepFrom, g_currentScenarioStep, seconds / 3600, (seconds % 3600) / 60, seconds % 60);
            majorSeconds = g_lastMajorScenarioStepDurationSeconds;
            set_debug_text_position(9, 4);
            DrawText_Debug("%2.1f>%2.1f %2d:%02d:%02d", g_lastMajorScenarioStepFrom, g_lastMajorScenarioStepTo, majorSeconds / 3600, (majorSeconds % 3600) / 60,
                majorSeconds % 60);
        }
    }
}

void UPDB_Callback(TaskData * unused) {
    UpdateScenarioProgressStep();
}
#else
void SCEN_SetCurrentScenarioStep(ScenarioStepValue step) noexcept {
    if (g_currentScenarioStep > step)
        RequestStep(step);
    g_currentScenarioStep = step;
}

ScenarioStepValue SCEN_GetCurrentScenarioStep() noexcept {
    return g_currentScenarioStep;
}

static void DoStepDebug() {
    set_debug_text_position(14, 2);
    DrawText_Debug("STEP %2d.%1d", g_currentScenarioStep / 10, g_currentScenarioStep % 10);
}

static int16_t StepMapIndex(int16_t step) noexcept {
    int32_t index;
    for (index = 0;; ++index) {
        if (kScenarioStepStatMap[index].stepCode == 0)
            break;
        if (kScenarioStepStatMap[index].stepCode == step)
            break;
    }
    return index;
}

void UpdateScenarioProgressStep() {
    const int16_t previousStep = g_currentScenarioStep;
    int32_t entry;
    for (entry = 0; kScenarioStepStatMap[entry].stepCode != 0; ++entry) {
        if (GetFlag(kScenarioStepStatMap[entry].statBit)) {
            if (g_currentScenarioStep > kScenarioStepStatMap[entry].stepCode)
                RequestStep(kScenarioStepStatMap[entry].stepCode);
            g_currentScenarioStep = kScenarioStepStatMap[entry].stepCode;
            break;
        }
    }
    {
    struct ScenarioStepTimers *const timers = &g_scenarioStepTimers;
    struct ScenarioStepHistory *history;
    int32_t *const elapsed = g_stepElapsedSeconds;
    int32_t index;
    ++timers->currentFrames;
    ++timers->majorFrames;
    index = StepMapIndex(previousStep);
    elapsed[index] = timers->currentFrames / 30;
    history = &g_scenarioStepHistory;
    if (g_currentScenarioStep != previousStep) {
        timers->lastSeconds = elapsed[index];
        timers->currentFrames = elapsed[StepMapIndex(g_currentScenarioStep)] * 30;
        history->from = previousStep;
        if (g_currentScenarioStep / 10 > previousStep / 10) {
            timers->lastMajorSeconds = timers->majorFrames / 30;
            timers->majorFrames = 0;
            history->majorFrom = previousStep;
            history->majorTo = g_currentScenarioStep;
            SYGH_ApplyMajorStepMoveSkillProgression();
        }
        SAVE_SetGameCounter(4, 0);
        ResetPlayerRecentItems();
    }
    if (g_bDebugLog && !CVWK_QuerySequenceHold()) {
        DoStepDebug();
        if (g_scenarioStepDebugDurationsEnabled) {
            {
            const int32_t duration = timers->lastSeconds;
            const int32_t hours = duration / 3600;
            const int32_t minutes = duration % 3600 / 60;
            const int32_t seconds = duration % 3600 % 60;
            set_debug_text_position(9, 3);
            DrawText_Debug("%2d.%1d>%2d.%1d %2d:%02d:%02d", history->from / 10, history->from % 10, g_currentScenarioStep / 10, g_currentScenarioStep % 10, hours,
                minutes, seconds);
            }
            {
            const int32_t duration = timers->lastMajorSeconds;
            const int32_t hours = duration / 3600;
            const int32_t minutes = duration % 3600 / 60;
            const int32_t seconds = duration % 3600 % 60;
            set_debug_text_position(9, 4);
            DrawText_Debug("%2d.%1d>%2d.%1d %2d:%02d:%02d", history->majorFrom / 10, history->majorFrom % 10, history->majorTo / 10, history->majorTo % 10, hours,
                minutes, seconds);
            }
        }
    }
    }
}

void ESOP_RequestOpen(uint8_t menu) {
    EasyOptionState *const state = &g_easyOptionState;
    state->state = 1;
    state->embeddedOwner = menu;
}

uint32_t ESOP_IsActive() {
    EasyOptionState *const state = &g_easyOptionState;
    if (state->state)
        return 1;
    return 0;
}
#endif
