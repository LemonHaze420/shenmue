#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_TIME_HPP)
#define SHENMUE_S1_TASK_TIME_HPP
#include "shenmue_dc.h"
#include "s1/date_time_dc.h"
#include "s1/hlib_dc.h"
#include "common/math_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/screen_space_dc.h"
#endif

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void shenGetCurrentDateTime(GameDateTime *dateTime);
extern ScreenSpaceParams g_clockSprites[3];
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void TIME_UpdateDateTime(SHEN_CONST GameDateTime *dateTime, int8_t mode);
#endif

enum SHEN_ENUM_CLASS DateComparisonResult SHEN_ENUM_BASE(uint8_t) { lessThan = 0, equal = 1, greaterThan = 2 };

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void TIME_UpdateDateTime(SHEN_CONST GameDateTime *dateTime, int8_t mode);
struct TimeWatchTransform {
    int32_t enabled;
    int32_t yaw;
    int32_t turning;
    int32_t holdFrames;
    Vector3 position;
    int32_t previousCameraTime;
    int32_t playerOwnsFrame;
};
struct TimeClockUiGlobals {
    TimeWatchTransform transform;
    int32_t transition;
    ScreenSpaceParams compass;
};





void TIME_DrawClock(void *parameter);
int32_t UpdateWatchEligibility(TimeWatchTransform *watch);
#else
#pragma pack(push, 1)
struct TimeWatchTransform {
    uint32_t field_00;
    uint16_t field_04;
    int16_t field_06;
    int32_t field_08;
    uint32_t field_0c;
    Vector3 position;
    uint32_t field_1c;
    uint32_t field_20;
};

struct TimeClockUiGlobals {
    TimeWatchTransform transform;
    int32_t transition;
    float field_28;
    float field_2c;
    float field_30;
    float field_34;
    float field_38;
    uint16_t field_3c;
    uint16_t reserved_3e;
    int32_t cameraYaw;
    int32_t clockFaceFlags;
    uint16_t clockFaceMode;
    uint8_t clockFaceLayer;
    uint8_t reserved_4b;
    int32_t skipCycles;
    float clockFaceX;
    float clockFaceY;
    float clockFaceScaleX;
    float clockFaceScaleY;
    float clockFaceDepth;
    uint16_t field_64;
    uint16_t reserved_66;
    int32_t field_68;
    int32_t hourHandFlags;
    uint16_t hourHandMode;
    uint8_t hourHandLayer;
    uint8_t reserved_73;
    float hourHandX;
    float hourHandY;
    float hourHandStep;
    float hourHandScale;
    float hourHandDepth;
    uint16_t field_88;
    uint16_t reserved_8a;
    uint32_t hourHand;
    int32_t minuteHandFlags;
    uint16_t minuteHandMode;
    uint8_t minuteHandLayer;
    uint8_t reserved_97;
    float minuteHandX;
    float minuteHandY;
    float minuteHandStep;
    float minuteHandScale;
    float minuteHandDepth;
    uint16_t field_ac;
    uint16_t reserved_ae;
    uint32_t minuteHand;
    int32_t secondHandFlags;
    uint16_t secondHandMode;
    uint8_t secondHandLayer;
};
#pragma pack(pop)







#endif

extern const uint8_t kDaysInMonth[13];

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#define g_temporaryDateTimeWord (g_temporaryDateTime.ticks)
#endif
extern uint8_t g_shouldUpdateClockUi;
extern uint8_t g_timeValue;
extern uint8_t g_freezeTime;
extern uint8_t g_timeDisabled;
extern uint8_t g_timeBlockedUpdate;
extern uint8_t g_shouldTimeAdvance;
extern float g_newCycleTime;
extern float g_secondHandAngle;
extern float g_minuteHandRadians;
extern float g_hourHandRadians;
extern TimeClockUiGlobals g_timeClockUi;
extern uint8_t g_unusedTimeBypass;
extern float g_currentDeltaTimeSim;
extern float g_timeMultiplier;
extern float g_cycleTimeMultiplier;

DateComparisonResult CompareDates(SHEN_CONST GameDateTime *first, SHEN_CONST GameDateTime *second);
bool shenGetCanUpdate();
void IncrementDateTimeByDays(GameDateTime *dateTime, int16_t days);
void IncrementCurrentDateTime(GameDateTime *now, const GameDateTime *request);
void SetNewDateTime(GameDateTime *dateTime);
void SetDateAndTime(int8_t currentHours, int8_t currentMinutes, int8_t maximumHours, int8_t maximumMinutes, uint32_t unused);
bool TIME_IsActive();
void TIME_EnableAdvance();
void TIME_ResetCycleTime();
#if SHENMUE_IS_DEMO || (SHENMUE_IS_DC && SHENMUE_IS_S1)
#define g_currentDateTimeTicks (g_currentDateTime.ticks)
#define g_maximumDateTimeTicks (g_maximumDateTime.ticks)
void TIME_ResetDateTime(uint8_t index);
#if SHENMUE_IS_DEMO
void TIME_ResetTrialClock();
void TIME_InitializeTrialClock();
#endif
#if SHENMUE_IS_DEMO || (SHENMUE_IS_DC && SHENMUE_IS_S1)
bool TIME_TrialReservedQuery();
#endif
#endif
void TIME_SetBlocked(bool blocked);
void TIME_SetDisabled(bool disabled);
void TIME_SetUpdateEnabled(uint8_t state);
void TIME_ApplyDateRange(GameDateTime *current, const GameDateTime *maximum, uint32_t unused);
#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
DateComparisonResult TIME_CompareWithCurrentDate(const GameDateTime *date);
void TIME_IncrementCurrentDateByDays(int16_t days);
#endif
void TIME_WriteUpdateHistory(uint8_t *output);
void TIME_ToggleDisabled();
void TIME_AdjustMinutes(int8_t minutes);
void TIME_Callback(TaskData *taskData);
void TIME_Callback_0(TaskData *taskData);
void TIME_UpdateClockUI();
void TIME_SetupGVars();
void RecalculateDayInTheWeek(GameDateTime *dateTime);
void UpdateTime(GameDateTime *dateTime);
void EnqueueTIME();

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
extern uint8_t g_disableClockAndActionSelector;
extern uint8_t g_unusedTimeFlag2;
void HUD_SetDefaultPromptsSuppressed(uint8_t suppressed);
#endif

#endif
