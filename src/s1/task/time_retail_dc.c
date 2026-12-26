#include "shenmue_dc.h"
#include "s1/task/time_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#define DATE_COMPARE_LESS lessThan
#include "s1/player_stats_dc.h"
#include "s1/player_control_dc.h"
#include "s1/initialization_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/fork_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/ui_help_dc.h"
#include "enhancements/misc_mods_dc.h"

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
uint8_t g_unusedTimeFlag2 = 0;
uint8_t g_shouldUpdateClockUi = 0;
uint8_t g_disableClockAndActionSelector = 0;
ScreenSpaceParams g_clockSprites[3] = SHEN_ZERO;
TimeClockUiGlobals g_timeClockUi = SHEN_ZERO;

void TIME_SetupGVars() {
    int32_t index;
    TimeClockUiGlobals *clock;
    g_disableClockAndActionSelector = 0;
    for (index = 0; index < 3; ++index) {
        ScreenSpaceParams *sprite = &(g_clockSprites[index]);
        sprite->pvrSurfaceIndex = index ? 0x131 : 0x130;
        sprite->alignmentType = kClockSpriteAlignments[index];
        sprite->halfScreenX = 592.0f;
        sprite->halfScreenY = 418.0f;
        sprite->scaledWidth = kClockSpriteSizes[index];
        sprite->scaledHeight = kClockSpriteSizes[index];
        sprite->positionScaleX = kClockSpriteScaleX[index];
        sprite->positionScaleY = kClockSpriteScaleY[index];
        sprite->flags14 = 0;
        sprite->depthOrScale = kClockSpriteDepth[index];
        sprite->angle = 0;
    }
    clock = &(g_timeClockUi);
    clock->compass.pvrSurfaceIndex = 0x136;
    clock->compass.alignmentType = 5;
    clock->compass.halfScreenX = 592.0f;
    clock->compass.halfScreenY = 418.0f;
    clock->compass.scaledWidth = 64;
    clock->compass.scaledHeight = 64;
    clock->compass.positionScaleX = 1.19999995f;
    clock->compass.positionScaleY = 1.19999995f;
    clock->compass.flags14 = 0;
    clock->compass.depthOrScale = 7.0f;
    clock->compass.angle = 0;
    clock->transform.yaw = 0;
    clock->transform.turning = 0;
    clock->transform.enabled = 0;
    clock->transform.holdFrames = 45;
    clock->transform.position.x = 0.0f;
    clock->transform.position.y = 0.0f;
    clock->transform.position.z = 0.0f;
    clock->transform.previousCameraTime = 0;
    clock->transform.playerOwnsFrame = 0;
    clock->transition = 0;
}

void TIME_UpdateClockUI() {
    g_clockSprites[2].angle = 0U - ((uint16_t)(-((uint16_t)((int8_t)(g_currentDateTime.minutes)) * 1092) - ((int8_t)(g_currentDateTime.seconds)) * 18));
    g_clockSprites[1].angle = 0U - ((uint16_t)(-((uint16_t)((int8_t)(g_currentDateTime.hours)) * 5461) -
        ((uint16_t)((int8_t)(g_currentDateTime.minutes))) * 91 - ((int8_t)(g_currentDateTime.seconds))));
#if SHENMUE_DC_MODS
    if (MOD_CLOCK_HIDDEN() || MOD_ENABLED(HideHud))
        return;
#endif
    SubmitRenderCallback(TIME_DrawClock, nullptr);
}

void HUD_SetDefaultPromptsSuppressed(uint8_t suppressed) {
    g_disableClockAndActionSelector = suppressed;
}

bool shenGetCanUpdate() {
    bool result = false;
    if ((uint8_t)(GetInventoryItemCount(3)) && !g_disableClockAndActionSelector) {
        if ((uint8_t)(GetNotebookHelpOverrideActive()) || (uint8_t)(UI_ICLISharedItemMenuIsActive()))
            result = true;
        else if ((FILM_IsUncovered(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask) ||
                     FILM_IsColourFadeActive(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask)) &&
                 SCNC_GetCurrentActionType() == 0 && g_wzogTransitionFlags == 0)
            result = true;
    }
    return result;
}

int32_t UpdateWatchEligibility(TimeWatchTransform *watch) {
    int32_t frame;
    int32_t hold;
    int32_t playerOwnsFrame;
    int32_t authorState;
    int32_t cycleTimeActive;
    float held;
    Vector3 eye;
    CAME_GetEyePosition(&eye);
    frame = g_eventCameraFrame;
    hold = watch->holdFrames;
    playerOwnsFrame = ShouldRun() || ((int16_t)(FLMW_IsWatchInteractionActive())) != 0;
    authorState = CAME_GetAuthorGameState();
    if (g_pCycleManagerTimeFlag && *g_pCycleManagerTimeFlag != -1)
        cycleTimeActive = 1;
    else
        cycleTimeActive = 0;
    held = ((float)(hold));
    if ((playerOwnsFrame && authorState != 14) || (authorState == 0 && cycleTimeActive)) {
        if (45.0f > held)
            hold = ((int32_t)(((uint32_t)(hold)) + 1U));
        else
            watch->enabled = 1;
    } else if (hold > 0) {
        Vector3 previous;
        if (!watch->playerOwnsFrame) {
            if ((frame - watch->previousCameraTime < 0 ? -frame + watch->previousCameraTime : frame - watch->previousCameraTime) > 2 && held > 22.5f)
                hold = 22;
        }
        previous = watch->position;
        if (eye.x < 1.1920929e-07f)
            eye.x = 0.0f;
        if (eye.y < 1.1920929e-07f)
            eye.y = 0.0f;
        if (eye.z < 1.1920929e-07f)
            eye.z = 0.0f;
        if (authorState == 9 || authorState == 14 || SCNC_GetCurrentActionType() != 0 ||
            (eye.x - previous.x < 0.0f ? -eye.x + previous.x : eye.x - previous.x) > 1.1920929e-07f ||
            (eye.y - previous.y < 0.0f ? -eye.y + previous.y : eye.y - previous.y) > 1.1920929e-07f ||
            (eye.z - previous.z < 0.0f ? -eye.z + previous.z : eye.z - previous.z) > 1.1920929e-07f)
            hold = ((int32_t)(((uint32_t)(hold)) - 1U));
    } else {
        watch->enabled = 0;
    }
    watch->position = eye;
    watch->holdFrames = hold;
    watch->previousCameraTime = frame;
    watch->playerOwnsFrame = playerOwnsFrame;
    return watch->enabled;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t TIME_ReturnZero_0() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void TIME_NoOp_0() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void TIME_NoOp_1() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t TIME_ReturnZero_1() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void TIME_NoOp_2() {
}
#endif

void TIME_DrawClock(void *param) {
    int32_t difference;
    int32_t update;
    int32_t yaw;
    int32_t target;
    int32_t direction;
    int32_t turning;
    TimeClockUiGlobals *ui;
    if (!g_framePresentationPermission)
        return;
    if (((uint8_t)(shenGetCanUpdate()))) {
        AdjustScreenSpaceWithAlpha(&g_clockSprites[0], 0xccffffffU);
        AdjustScreenSpaceWithAlpha(&g_clockSprites[1], 0x7fffffffU);
        AdjustScreenSpaceWithAlpha(&g_clockSprites[2], 0x7fffffffU);
        ui = &g_timeClockUi;
        update = UpdateWatchEligibility(&ui->transform);
        if (update) {
            if (ui->transition < 100)
                ui->transition += 8;
        } else if (ui->transition > 0) {
            ui->transition -= 8;
            update = 1;
        }
        yaw = ui->transform.yaw;
        target = ((int16_t)(ReturnCurrentFixed16Angle())) + ((int16_t)(MAPCTRL_GetDirection()));
        turning = ui->transform.turning;
        difference = ((int16_t)(((uint16_t)(((uint32_t)(target)) - ((uint32_t)(yaw))))));
        if (!update || (!turning && (difference < 0 ? -difference : difference) < 2184)) {
            yaw = target;
        } else {
            const int32_t still = 0;
            if (difference < 0) {
                yaw = ((int16_t)(((uint16_t)(((uint32_t)(yaw)) - 364U))));
                direction = -1;
            } else if (difference > 0) {
                yaw = ((int16_t)(((uint16_t)(((uint32_t)(yaw)) + 364U))));
                direction = 1;
            } else {
                direction = still;
            }
            if (turning && turning != direction && (difference < 0 ? -difference : difference) < 2184) {
                direction = still;
                yaw = target;
            }
            ui->transform.turning = direction;
        }
        if (update) {
            ui->compass.angle = 0U - ((uint32_t)(yaw));
            AdjustScreenSpaceWithAlpha(&ui->compass, ((uint32_t)(ui->transition * 175 / 100)) << 24U | 0x00ffffffU);
        }
        ui->transform.yaw = yaw;
    } else {
        g_timeClockUi.transform.yaw = ((int16_t)(ReturnCurrentFixed16Angle())) + ((int16_t)(MAPCTRL_GetDirection()));
    }
}

void EnqueueTIME() {
    HLib_EnqueueTaskWithoutParameter(TIME_Callback, 7, 0);
    g_freezeTime = 0;
    g_timeDisabled = 0;
    g_unusedTimeFlag2 = 30;
    g_timeBlockedUpdate = 0;
    g_timeValue = 1;
    if (g_sceneId == 0)
        g_timeValue = 0;
    else if (g_sceneId == 80) {
        g_timeValue = 0;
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

void TIME_Callback(TaskData *taskData) {
    HLib_SetCurrentTaskMainCallback(TIME_Callback_0);
}

void TIME_Callback_0(TaskData *taskData) {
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
            if (CompareDates(&g_currentDateTime, &g_maximumDateTime) != DATE_COMPARE_LESS)
                g_shouldTimeAdvance = 2;
        }
    }
    g_shouldUpdateClockUi = GetInventoryItemCount(3);
    if (!g_timeDisabled && g_shouldUpdateClockUi)
        TIME_UpdateClockUI();
}

#endif
