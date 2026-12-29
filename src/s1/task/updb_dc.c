#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#include "s1/task/updb_dc.h"
#include "s1/initialization_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/debug_print_dc.h"

static const ScenarioStepStatMapEntry kScenarioStepStatMap[56] = {{28.099999f, 841}, {27.099999f, 540}, {25.199999f, 530}, {25.099999f, 520}, {24.5f, 510},
    {24.4f, 500}, {24.3f, 490}, {24.199999f, 480}, {24.099999f, 470}, {22.3f, 460}, {22.199999f, 450}, {22.099999f, 440}, {21.099999f, 430}, {20.199999f, 420},
    {20.099999f, 410}, {19.3f, 400}, {19.199999f, 390}, {19.099999f, 380}, {18.099999f, 370}, {17.5f, 360}, {17.4f, 350}, {17.3f, 340}, {17.199999f, 330},
    {17.099999f, 320}, {16.3f, 310}, {16.199999f, 300}, {16.099999f, 290}, {15.0999995f, 280}, {14.0999995f, 270}, {13.0999995f, 260}, {12.2999993f, 250},
    {12.2f, 240}, {12.0999995f, 230}, {11.2f, 220}, {11.0999995f, 210}, {10.2f, 200}, {10.0999995f, 190}, {9.0999995f, 180}, {8.2f, 170}, {8.0999995f, 160},
    {7.1f, 150}, {6.1f, 140}, {5.2999998f, 130}, {5.2f, 120}, {5.1f, 110}, {4.1f, 100}, {3.1999999f, 80}, {3.1f, 70}, {2.3f, 60}, {2.1999999f, 50}, {2.1f, 40},
    {1.4f, 30}, {1.3f, 20}, {1.19999994f, 10}, {1.09999991f, 5}, {0.0f, 0}};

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

static const SHEN_ARRAY(ScenarioStepStatMapEntry, 81, kScenarioStepStatMap) = {SHEN_ARRAY_BEGIN{979, 979}, {241, 550}, {234, 545}, {233, 540},
    {232, 535}, {231, 530}, {225, 527}, {224, 525}, {223, 520}, {222, 510}, {221, 500}, {218, 480}, {217, 475}, {216, 470}, {215, 460}, {214, 450}, {213, 440},
    {212, 430}, {211, 420}, {203, 415}, {202, 410}, {201, 400}, {193, 395}, {192, 390}, {191, 380}, {181, 370}, {176, 360}, {175, 350}, {174, 345}, {173, 340},
    {172, 330}, {171, 320}, {164, 310}, {163, 305}, {162, 300}, {161, 290}, {154, 287}, {153, 285}, {152, 283}, {151, 280}, {141, 270}, {133, 266}, {132, 263},
    {131, 260}, {125, 250}, {124, 249}, {123, 248}, {122, 245}, {121, 242}, {114, 240}, {113, 230}, {112, 220}, {111, 210}, {102, 200}, {101, 190}, {91, 180},
    {84, 170}, {83, 168}, {82, 165}, {81, 160}, {71, 155}, {62, 150}, {61, 140}, {53, 130}, {52, 120}, {51, 110}, {43, 106}, {42, 103}, {41, 100}, {33, 90},
    {32, 80}, {31, 70}, {24, 65}, {23, 60}, {22, 50}, {21, 40}, {14, 30}, {13, 20}, {12, 10}, {11, 5}, {0, 0} SHEN_ARRAY_END};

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
    register int32_t index;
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
