#include "shenmue_dc.h"
#include "s1/task/time_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/time_dc.h"
#include "s1/task/cdtt_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/ui_dc.h"
#include "s1/ui_help_dc.h"
#include "s1/boot_dc.h"

uint8_t g_timeValue = 0;
uint8_t g_freezeTime = 0;
uint8_t g_timeDisabled = 0;
uint8_t g_timeBlockedUpdate = 0;
uint8_t g_shouldTimeAdvance = 0;
uint8_t g_hasIncrementedYear = 0;
uint8_t g_hasIncrementedMonth = 0;
uint8_t g_hasIncrementedDay = 0;
uint8_t g_hasIncrementedMinutes = 0;
uint8_t g_hasIncrementedSeconds = 0;
uint8_t g_unusedTimeFlag3 = 0;
uint8_t g_shouldUpdateClockUi = 0;
uint8_t g_disableClockAndActionSelector = 0;
ScreenSpaceParams g_clockSprites[3] = {0};
extern int32_t g_sceneId;
extern uint32_t g_areaId;
void ResetScenarioProgress();
int32_t SCNC_GetCurrentActionType();

void TIME_ResetTrialClock() {
    TIME_ResetDateTime(0);
    TIME_ResetDateTime(1);
    TIME_ResetDateTime(2);
    g_newCycleTime = 0.0f;
    g_timeMultiplier = 1.5f;
    g_cycleTimeMultiplier = 0.6666666f;
}

void TIME_InitializeTrialClock() {
    CDTT_SetMode(TitleOrIntroDateSetup);
    CDTT_SetMode(GameplayDateSetup);
    TIME_ResetTrialClock();
    ResetScenarioProgress();
}

DateComparisonResult CompareDates(SHEN_CONST GameDateTime *first, SHEN_CONST GameDateTime *second) {
    if (((int8_t)(first->year)) < ((int8_t)(second->year)) || ((int8_t)(first->month)) < ((int8_t)(second->month)) ||
        ((int8_t)(first->day)) < ((int8_t)(second->day)) || ((int8_t)(first->hours)) < ((int8_t)(second->hours)) ||
        ((int8_t)(first->minutes)) < ((int8_t)(second->minutes)))
        return lessThan;
    if (first->seconds == second->seconds)
        return equal;
    return ((int8_t)(first->seconds)) > ((int8_t)(second->seconds)) ? greaterThan : lessThan;
}

bool shenGetCanUpdate() {
    return ((int8_t)(GetTrialInventoryItemCount(14))) && !SCNC_GetCurrentActionType() && !UI_InventoryAllowsClock() && !g_disableClockAndActionSelector;
}

static void DrawClock(void * unused) {
    if (shenGetCanUpdate()) {
        AdjustScreenSpaceWithParams(&g_clockSprites[0], 0xcc000000U, 0);
        AdjustScreenSpaceWithParams(&g_clockSprites[1], 0x7f000000U, 0);
        AdjustScreenSpaceWithParams(&g_clockSprites[2], 0x7f000000U, 0);
    }
}

void TIME_UpdateClockUI() {
    const int32_t seconds = ((int8_t)(g_currentDateTime.seconds));
    const int32_t minutes = ((int8_t)(g_currentDateTime.minutes));
    const int32_t hours = ((int8_t)(g_currentDateTime.hours));
    g_clockSprites[2].angle = 0U - ((uint16_t)(-minutes * 1092 - seconds * 18));
    g_clockSprites[1].angle = 0U - ((uint16_t)(-hours * 5461 - minutes * 91 - seconds));
    SubmitRenderCallback(DrawClock, nullptr);
}

void TIME_SetupGVars() {
    int32_t index;
    g_disableClockAndActionSelector = 0;
    for (index = 0; index < 3; ++index) {
        ScreenSpaceParams *sprite = &(g_clockSprites[index]);
        sprite->pvrSurfaceIndex = index ? 61 : 60;
        sprite->alignmentType = kClockSpriteAlignments[index];
        sprite->halfScreenX = 584.0f;
        sprite->halfScreenY = 418.0f;
        sprite->scaledWidth = kClockSpriteSizes[index];
        sprite->scaledHeight = kClockSpriteSizes[index];
        sprite->positionScaleX = kClockSpriteScaleX[index];
        sprite->positionScaleY = kClockSpriteScaleY[index];
        sprite->flags14 = 0;
        sprite->angle = 0;
        sprite->depthOrScale = kClockSpriteDepth[index];
    }
}

void TIME_Callback_0(TaskData * unused) {
    if (UI_HELPGetActiveFlag() || g_timeBlockedUpdate)
        return;
    if (g_freezeTime != 1) {
        g_hasIncrementedYear = 0;
        g_hasIncrementedMonth = 0;
        g_hasIncrementedDay = 0;
        g_hasIncrementedMinutes = 0;
        g_hasIncrementedSeconds = 0;
        g_unusedTimeFlag3 = 0;
        if (g_shouldTimeAdvance == 1) {
            UpdateTime();
            if (CompareDates(&g_currentDateTime, &g_maximumDateTime) != lessThan)
                g_shouldTimeAdvance = 2;
        }
    }
    g_shouldUpdateClockUi = ((uint8_t)(GetTrialInventoryItemCount(14)));
    if (!g_timeDisabled && g_shouldUpdateClockUi)
        TIME_UpdateClockUI();
}

void TIME_Callback(TaskData * unused) {
    HLib_SetCurrentTaskMainCallback(TIME_Callback_0);
}

void EnqueueTIME() {
    HLib_EnqueueTaskWithoutParameter(TIME_Callback, 7, 0);
    g_freezeTime = 0;
    g_timeDisabled = 0;
    g_shouldUpdateClockUi = 30;
    g_timeBlockedUpdate = 0;
    g_timeValue = 1;
    if (!g_sceneId)
        g_timeValue = 0;
    else if (g_sceneId == 80) {
        {
    const shen_name *rangeValuesarrayIndex0 = kClockSuppressedAreas;
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(kClockSuppressedAreas) / sizeof(kClockSuppressedAreas[0]); ++arrayIndex0) {
        const shen_name area = rangeValuesarrayIndex0[arrayIndex0];

            int32_t shift;
            bool match = true;
            for (shift = 0; shift < 32; shift += 8) {
                const uint8_t value = ((uint8_t)(g_areaId >> shift));
                const uint8_t folded = value >= 'a' && value <= 'z' ? value - 'a' + 'A' : value;
                if (folded != ((uint8_t)(area >> shift)))
                    match = false;
            }
            if (match)
                g_timeValue = 0;
        
    }
}
        if (!g_timeValue)
            g_timeBlockedUpdate = 1;
    }
    g_shouldTimeAdvance = g_timeValue;
    g_maximumDateTime.year = 99;
    g_maximumDateTime.month = 12;
    g_maximumDateTime.day = 31;
    g_maximumDateTime.hours = 23;
    g_maximumDateTime.minutes = 59;
    g_maximumDateTime.seconds = 59;
    g_hasIncrementedYear = 0;
    g_hasIncrementedMonth = 0;
    g_hasIncrementedDay = 0;
    g_hasIncrementedMinutes = 0;
    g_hasIncrementedSeconds = 0;
    g_unusedTimeFlag3 = 0;
    TIME_SetupGVars();
}

#endif

void TIME_SetUpdateEnabled(uint8_t state) {
    if (g_timeValue)
        g_shouldTimeAdvance = state;
}


#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const shen_name kClockSuppressedAreas[8] = {SHEN_NAME4('S', 'Y', 'P', 'F'), SHEN_NAME4('C', 'H', 'A', 'F'), SHEN_NAME4('K', 'O', 'T', 'F'),
    SHEN_NAME4('G', 'I', 'C', 'F'), SHEN_NAME4('H', 'G', 'R', 'F'), SHEN_NAME4('H', 'G', 'Y', 'F'), SHEN_NAME4('H', 'G', 'M', 'F'),
    SHEN_NAME4('H', 'G', 'S', 'F')};
#endif
