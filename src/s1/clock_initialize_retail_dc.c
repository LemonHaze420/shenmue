#include "s1/task/cdtt_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/time_dc.h"

#define CDTT_MODE(name) name

CDTTMode g_cdttMode = CDTT_MODE(None);
int8_t g_cdttPresentation = 0;
void ResetScenarioProgress();
void ResetFrontendPublishedState();

void CDTT_SetMode(CDTTMode mode) {
    if (g_cdttMode != CDTT_MODE(TitleOrIntroDateSetup))
        g_cdttMode = mode;
    if (g_cdttMode == CDTT_MODE(TitleOrIntroDateSetup) || g_cdttMode == CDTT_MODE(GameplayDateSetup))
        g_cdttPresentation = 0;
}

void ResetSceneClock() {
    CDTT_SetMode(CDTT_MODE(GameplayDateSetup));
    TIME_ResetDateTime(0);
    TIME_ResetDateTime(1);
    TIME_ResetDateTime(2);
    g_newCycleTime = 0.0f;
    g_timeMultiplier = 2.0f;
    g_cycleTimeMultiplier = 0.5f;
    ResetScenarioProgress();
    ResetFrontendPublishedState();
}

void InternalInit() {
    CDTT_SetMode(CDTT_MODE(TitleOrIntroDateSetup));
    ResetSceneClock();
}

#endif
