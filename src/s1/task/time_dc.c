#include "shenmue_dc.h"
#include "s1/task/time_dc.h"

GameDateTime g_clockDates[4] = SHEN_ZERO;
uint8_t g_shouldTimeAdvance = 0;
uint8_t g_timeValue = 0;
uint8_t g_freezeTime = 0;
uint8_t g_timeDisabled = 0;
uint8_t g_unusedTimeFlag2 = 0;
uint8_t g_shouldUpdateClockUi = 0;
uint8_t g_timeBlockedUpdate = 0;

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t TIME_ReturnZero_0() {
    return 0;
}

void TIME_NoOp_0() {
}

void TIME_NoOp_1() {
}

int32_t TIME_ReturnZero_1() {
    return 0;
}

void TIME_NoOp_2() {
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/player_stats_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/ui_dc.h"
#include "s1/ui_help_dc.h"
#include "s1/boot_dc.h"

static const uint8_t kClockSpriteAlignments[3] = {5, 9, 9};
static const int16_t kClockSpriteSizes[3] = {64, 16, 16};
static const float kClockSpriteScaleX[3] = {1.0f, 0.25f, 0.2f};
static const float kClockSpriteScaleY[3] = {1.0f, 1.0f, 1.6f};
static const float kClockSpriteDepth[3] = {4.0f, 5.0f, 6.0f};

uint8_t g_disableClockAndActionSelector = 0;
ScreenSpaceParams g_clockSprites[3] = {0};
int32_t SCNC_GetCurrentActionType();

static void DrawClock(void *parameter);

void TIME_SetupGVars() {
    int32_t index;
    g_disableClockAndActionSelector = 0;
    for (index = 0; index < 3; ++index) {
        ScreenSpaceParams *sprite;
        if (!index)
            g_clockSprites[index].pvrSurfaceIndex = 60;
        else
            g_clockSprites[index].pvrSurfaceIndex = 61;
        sprite = &g_clockSprites[index];
        sprite->alignmentType = kClockSpriteAlignments[index];
        sprite->halfScreenX = 584.0f;
        sprite->halfScreenY = 418.0f;
        sprite->scaledWidth = kClockSpriteSizes[index];
        sprite->scaledHeight = kClockSpriteSizes[index];
        sprite->positionScaleX = kClockSpriteScaleX[index];
        sprite->positionScaleY = kClockSpriteScaleY[index];
        sprite->flags14 = 0;
        sprite->depthOrScale = kClockSpriteDepth[index];
        sprite->angle = 0;
    }
}

void TIME_UpdateClockUI() {
    g_clockSprites[2].angle = 0U - ((uint16_t)(-((uint16_t)((int8_t)(g_currentDateTime.minutes)) * 1092) - ((int8_t)(g_currentDateTime.seconds)) * 18));
    g_clockSprites[1].angle = 0U - ((uint16_t)(-((uint16_t)((int8_t)(g_currentDateTime.hours)) * 5461) -
        ((uint16_t)((int8_t)(g_currentDateTime.minutes))) * 91 - ((int8_t)(g_currentDateTime.seconds))));
    SubmitRenderCallback(DrawClock, nullptr);
}

void HUD_SetDefaultPromptsSuppressed(uint8_t suppressed) {
    g_disableClockAndActionSelector = suppressed;
}

bool shenGetCanUpdate() {
    return (int8_t)GetTrialInventoryItemCount(14) && !SCNC_GetCurrentActionType() && !(uint8_t)UI_InventoryAllowsClock() && !g_disableClockAndActionSelector;
}

static void DrawClock(void *parameter) {
    if (shenGetCanUpdate()) {
        AdjustScreenSpaceWithParams(&g_clockSprites[0], 0xcc000000U, 0);
        AdjustScreenSpaceWithParams(&g_clockSprites[1], 0x7f000000U, 0);
        AdjustScreenSpaceWithParams(&g_clockSprites[2], 0x7f000000U, 0);
    }
}

#endif
