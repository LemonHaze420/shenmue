#include "shenmue_dc.h"
#include "s1/name_dc.h"
#include "s1/task/time_dc.h"
#include "enhancements/misc_mods_dc.h"
#include "s1/calendar_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/ui_help_dc.h"

extern int32_t g_sceneId;

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/cdtt_dc.h"

extern uint32_t g_areaId;
int strcasecmp(const char *left, const char *right);
void ResetScenarioProgress();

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
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/cdtt_retail_dc.h"

void ResetScenarioProgress();
void ResetFrontendPublishedState();

void InternalInit() {
    CDTT_SetMode(TitleOrIntroDateSetup);
    ResetSceneClock();
}

void ResetSceneClock() {
    CDTT_SetMode(GameplayDateSetup);
    TIME_ResetDateTime(0);
    TIME_ResetDateTime(1);
    TIME_ResetDateTime(2);
    g_timeMultiplier = 2.0f;
    g_newCycleTime = 0.0f;
    g_cycleTimeMultiplier = 0.5f;
    ResetScenarioProgress();
    ResetFrontendPublishedState();
}
#endif

#if SHENMUE_IS_DEMO || (SHENMUE_IS_DC && SHENMUE_IS_S1)
void TIME_ResetDateTime(uint8_t index) {
    g_clockDates[index].year = 86;
    g_clockDates[index].month = 12;
    g_clockDates[index].day = 3;
    if (g_sceneId == 80) {
        g_clockDates[index].hours = 12;
        g_clockDates[index].minutes = 0;
        g_clockDates[index].seconds = 0;
    } else {
        g_clockDates[index].hours = 8;
        g_clockDates[index].minutes = 30;
        g_clockDates[index].seconds = 0;
    }
    g_clockDates[index].ticks = 0;
    RecalculateDayInTheWeek(&g_clockDates[index]);
}
#endif

void EnqueueTIME() {
    HLib_EnqueueTaskWithoutParameter(TIME_Callback, 7, 0);
    g_freezeTime = 0;
    g_timeDisabled = 0;
    g_unusedTimeFlag2 = 30;
    g_timeBlockedUpdate = 0;
    g_timeValue = 1;
    switch (g_sceneId) {
    case 0:
        g_timeValue = 0;
        break;
    case 80:
#if SHENMUE_IS_DEMO
        {
            union ShenNameBytes id;
            char area[5];
            id.value = g_areaId;
            area[0] = id.bytes[0];
            area[1] = id.bytes[1];
            area[2] = id.bytes[2];
            area[3] = id.bytes[3];
            area[4] = 0;
            if (!strcasecmp(area, "SYPF"))
                g_timeValue = 0;
            else if (!strcasecmp(area, "CHAF"))
                g_timeValue = 0;
            else if (!strcasecmp(area, "KOTF"))
                g_timeValue = 0;
            else if (!strcasecmp(area, "GICF"))
                g_timeValue = 0;
            else if (!strcasecmp(area, "HGRF"))
                g_timeValue = 0;
            else if (!strcasecmp(area, "HGYF"))
                g_timeValue = 0;
            else if (!strcasecmp(area, "HGMF"))
                g_timeValue = 0;
            else if (!strcasecmp(area, "HGSF"))
                g_timeValue = 0;
            if (!g_timeValue)
                g_timeBlockedUpdate = 1;
        }
#else
        g_timeValue = 0;
        g_timeBlockedUpdate = 1;
#endif
        break;
    }
    g_shouldTimeAdvance = g_timeValue;
    g_maximumDateTime.year = 99;
    g_maximumDateTime.month = 12;
    g_maximumDateTime.day = 31;
    g_maximumDateTime.hours = 23;
    g_maximumDateTime.minutes = 59;
    g_maximumDateTime.seconds = 59;
    g_dateTimeIncrements.year = 0;
    g_dateTimeIncrements.month = 0;
    g_dateTimeIncrements.day = 0;
    g_dateTimeIncrements.hours = 0;
    g_dateTimeIncrements.minutes = 0;
    g_dateTimeIncrements.seconds = 0;
    TIME_SetupGVars();
}

void TIME_Callback(TaskData *taskData) {
    HLib_SetCurrentTaskMainCallback(TIME_Callback_0);
}

void TIME_Callback_0(TaskData *taskData) {
    if (UI_HELPGetActiveFlag() || g_timeBlockedUpdate)
        return;
    if ((int8_t)g_freezeTime != 1) {
        g_dateTimeIncrements.year = 0;
        g_dateTimeIncrements.month = 0;
        g_dateTimeIncrements.day = 0;
        g_dateTimeIncrements.hours = 0;
        g_dateTimeIncrements.minutes = 0;
        g_dateTimeIncrements.seconds = 0;
        if ((int8_t)g_shouldTimeAdvance == 1) {
            UpdateTime(&g_currentDateTime);
            if (CompareDates(&g_currentDateTime, &g_maximumDateTime) != lessThan)
                g_shouldTimeAdvance = 2;
        }
    }
#if SHENMUE_IS_S1
    g_shouldUpdateClockUi = GetInventoryItemCount(3);
#else
    g_shouldUpdateClockUi = (uint8_t)GetTrialInventoryItemCount(14);
#endif
    if (!g_timeDisabled && (int8_t)g_shouldUpdateClockUi)
        TIME_UpdateClockUI();
}

void IncrementCurrentDateTime(GameDateTime *now, const GameDateTime *request) {
    int8_t lastDay;
    now->seconds += request->seconds;
    if (((int8_t)(now->seconds)) > 59) {
        now->seconds = 0;
        ++now->minutes;
    }
    now->minutes += request->minutes;
    if (((int8_t)(now->minutes)) > 59) {
        now->minutes = 0;
        ++now->hours;
    }
    now->hours += request->hours;
    if (((int8_t)(now->hours)) > 23) {
        now->hours = 0;
        ++now->day;
    }
    now->day += request->day;
    if ((now->year & 3) == 0 && now->month == 2)
        lastDay = 29;
    else
        lastDay = kDaysInMonth[((int8_t)(now->month))];
    if (((int8_t)(now->day)) > lastDay) {
        now->day = 1;
        ++now->month;
    }
    now->month += request->month;
    if (((int8_t)(now->month)) > 12) {
        now->month = 1;
        ++now->year;
    }
    now->year += request->year;
    if (((int8_t)(now->year)) > 99)
        now->year = 0;
    RecalculateDayInTheWeek(now);
}

void IncrementDateTimeByDays(GameDateTime *dateTime, int16_t days) {
    int16_t index;
    int16_t lastDay;
    for (index = 0; index < days; ++index) {
        if ((dateTime->year & 3) == 0 && dateTime->month == 2)
            lastDay = 29;
        else
            lastDay = ((int8_t)(kDaysInMonth[((int8_t)(dateTime->month))]));
        if (((int8_t)(++dateTime->day)) > lastDay) {
            dateTime->day = 1;
            if (((int8_t)(++dateTime->month)) > 12) {
                dateTime->month = 1;
                if (((int8_t)(++dateTime->year)) > 99)
                    dateTime->year = 0;
            }
        }
    }
    RecalculateDayInTheWeek(dateTime);
}

void CALE_GetPreviousDate(const GameDateTime *source, GameDateTime *destination) {
    destination->day = source->day;
    destination->month = source->month;
    destination->year = source->year;
    if ((--destination->day) < 1) {
        if ((--destination->month) < 1) {
            destination->month = 12;
            if ((--destination->year) < 0)
                destination->year = 99;
        }
        destination->day = !(destination->year & 3U) && destination->month == 2 ? 29 : (int8_t)kDaysInMonth[destination->month];
    }
}

#if SHENMUE_DC_MODS
static void AdvanceTime(GameDateTime *dateTime, float increment) {
#else
void UpdateTime(GameDateTime *dateTime) {
#endif
    int8_t days;
#if SHENMUE_DC_MODS
    g_newCycleTime += increment;
#else
    g_newCycleTime += g_cycleTimeMultiplier;
#endif
    if (!(g_newCycleTime < 60.0f)) {
        g_newCycleTime -= 60.0f;
        dateTime->seconds = 0;
        g_dateTimeIncrements.minutes = 1;
        if (++dateTime->minutes > 59) {
            dateTime->minutes = 0;
            g_dateTimeIncrements.hours = 1;
            if (++dateTime->hours > 23) {
                dateTime->hours = 0;
                g_dateTimeIncrements.day = 1;
                if (!(dateTime->year & 3) && dateTime->month == 2)
                    days = 29;
                else
                    days = kDaysInMonth[dateTime->month];
                if (++dateTime->day > days) {
                    dateTime->day = 1;
                    g_dateTimeIncrements.month = 1;
                    if (++dateTime->month > 12) {
                        dateTime->month = 1;
                        g_dateTimeIncrements.year = 1;
                        if (++dateTime->year > 99)
                            dateTime->year = 0;
                    }
                }
#if SHENMUE_IS_DEMO

                else {
                    return;
                }
#endif
                RecalculateDayInTheWeek(dateTime);
            }
        }
    } else {
        dateTime->seconds = (uint8_t)(int32_t)g_newCycleTime;
    }
}

#if SHENMUE_DC_MODS
static void RewindMinute(GameDateTime *dateTime) {
    g_dateTimeIncrements.minutes = 1;
    if ((int8_t)dateTime->minutes > 0) {
        --dateTime->minutes;
        return;
    }
    dateTime->minutes = 59;
    g_dateTimeIncrements.hours = 1;
    if ((int8_t)dateTime->hours > 0) {
        --dateTime->hours;
        return;
    }
    dateTime->hours = 23;
    g_dateTimeIncrements.day = 1;
    if ((int8_t)dateTime->day > 1) {
        --dateTime->day;
    } else {
        g_dateTimeIncrements.month = 1;
        if ((int8_t)dateTime->month > 1) {
            --dateTime->month;
        } else {
            dateTime->month = 12;
            g_dateTimeIncrements.year = 1;
            dateTime->year = (int8_t)dateTime->year > 0 ? dateTime->year - 1 : 99;
        }
        dateTime->day = !(dateTime->year & 3U) && dateTime->month == 2 ? 29 : kDaysInMonth[(int8_t)dateTime->month];
    }
    RecalculateDayInTheWeek(dateTime);
}

void UpdateTime(GameDateTime *dateTime) {
    float increment = ModsMenu_TimeStep(g_cycleTimeMultiplier);
    while (increment >= 60.0f) {
        AdvanceTime(dateTime, 60.0f);
        increment -= 60.0f;
    }
    if (increment >= 0.0f) {
        AdvanceTime(dateTime, increment);
        return;
    }
    g_newCycleTime += increment;
    while (g_newCycleTime < 0.0f) {
        RewindMinute(dateTime);
        g_newCycleTime += 60.0f;
    }
    dateTime->seconds = (uint8_t)(int32_t)g_newCycleTime;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

DateComparisonResult CompareDates(SHEN_CONST GameDateTime *first, SHEN_CONST GameDateTime *second) {
    DateComparisonResult result = lessThan;
    if (((int8_t)(first->year)) >= ((int8_t)(second->year)) && ((int8_t)(first->month)) >= ((int8_t)(second->month)) &&
        ((int8_t)(first->day)) >= ((int8_t)(second->day)) && ((int8_t)(first->hours)) >= ((int8_t)(second->hours)) &&
        ((int8_t)(first->minutes)) >= ((int8_t)(second->minutes))) {
        if (first->seconds == second->seconds)
            result = equal;
        else if (((int8_t)(first->seconds)) > ((int8_t)(second->seconds)))
            result = greaterThan;
    }
    return result;
}

#else

DateComparisonResult CompareDates(SHEN_CONST GameDateTime *first, SHEN_CONST GameDateTime *second) {
    int32_t firstDate;
    int32_t secondDate;
    int32_t firstTime;
    int32_t secondTime;
    DateComparisonResult result;
    firstDate = (((int8_t)(first->year)) * 64 + ((int8_t)(first->month))) * 64 + ((int8_t)(first->day));
    secondDate = (((int8_t)(second->year)) * 64 + ((int8_t)(second->month))) * 64 + ((int8_t)(second->day));
    if (firstDate < secondDate) {
        result = lessThan;
    } else if (firstDate > secondDate) {
        result = greaterThan;
    } else {
        firstTime = (((int8_t)(first->hours)) * 64 + ((int8_t)(first->minutes))) * 64 + ((int8_t)(first->seconds));
        secondTime = (((int8_t)(second->hours)) * 64 + ((int8_t)(second->minutes))) * 64 + ((int8_t)(second->seconds));
        if (firstTime < secondTime)
            result = lessThan;
        else if (firstTime > secondTime)
            result = greaterThan;
        else
            result = equal;
    }
    return result;
}

#endif

void RecalculateDayInTheWeek(GameDateTime *dateTime) {
    int16_t year = dateTime->year + 1900;
    int8_t month = dateTime->month;
    int8_t day = dateTime->day;
    if (month < 3) {
        --year;
        month += 12;
    }
    dateTime->dayOfWeek = ((13 * month + 8) / 5 + year / 4 - year / 100 + year / 400 + year + day) % 7;
}

void SetNewDateTime(GameDateTime *dateTime) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    GameDateTime request;
    request.year = 0;
    request.month = 0;
    request.day = 0;
    request.hours = 0;
    request.minutes = 0;
    request.seconds = 0;
    IncrementCurrentDateTime(dateTime, &request);
#endif
    g_currentDateTime.year = dateTime->year;
    g_currentDateTime.month = dateTime->month;
    g_currentDateTime.day = dateTime->day;
    g_currentDateTime.hours = dateTime->hours;
    g_currentDateTime.minutes = dateTime->minutes;
    g_currentDateTime.seconds = dateTime->seconds;
    RecalculateDayInTheWeek(&g_currentDateTime);
}

void shenGetCurrentDateTime(GameDateTime *dateTime) {
    dateTime->year = g_currentDateTime.year;
    dateTime->month = g_currentDateTime.month;
    dateTime->day = g_currentDateTime.day;
    dateTime->dayOfWeek = g_currentDateTime.dayOfWeek;
    dateTime->hours = g_currentDateTime.hours;
    dateTime->minutes = g_currentDateTime.minutes;
    dateTime->seconds = g_currentDateTime.seconds;
}

void TIME_ApplyDateRange(GameDateTime *current, const GameDateTime *maximum, uint32_t unused) {
    SetNewDateTime(current);
    g_maximumDateTime.year = maximum->year;
    g_maximumDateTime.month = maximum->month;
    g_maximumDateTime.day = maximum->day;
    g_maximumDateTime.hours = maximum->hours;
    g_maximumDateTime.minutes = maximum->minutes;
    g_maximumDateTime.seconds = maximum->seconds;
    RecalculateDayInTheWeek(&g_maximumDateTime);
    if (g_timeValue != 0)
        g_shouldTimeAdvance = 1;
}

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

DateComparisonResult TIME_CompareWithCurrentDate(const GameDateTime *date) {
    GameDateTime *const temporary = &g_temporaryDateTime;
    temporary->year = date->year;
    temporary->month = date->month;
    temporary->day = date->day;
    temporary->hours = date->hours;
    temporary->minutes = date->minutes;
    temporary->seconds = date->seconds;
    RecalculateDayInTheWeek(temporary);
    return CompareDates(&g_currentDateTime, temporary);
}

#endif

void SetDateAndTime(int8_t currentHours, int8_t currentMinutes, int8_t maximumHours, int8_t maximumMinutes, uint32_t unused) {
    g_maximumDateTime.year = g_currentDateTime.year;
    g_maximumDateTime.month = g_currentDateTime.month;
    g_maximumDateTime.day = g_currentDateTime.day;
    g_currentDateTime.hours = currentHours;
    g_currentDateTime.minutes = currentMinutes;
    g_currentDateTime.seconds = 0;
    RecalculateDayInTheWeek(&g_currentDateTime);
    if (currentHours > maximumHours)
        IncrementDateTimeByDays(&g_maximumDateTime, 1);
    else if (currentHours == maximumHours && currentMinutes > maximumMinutes)
        IncrementDateTimeByDays(&g_maximumDateTime, 1);
    g_maximumDateTime.hours = maximumHours;
    g_maximumDateTime.minutes = maximumMinutes;
    g_maximumDateTime.seconds = 0;
    RecalculateDayInTheWeek(&g_maximumDateTime);
    if (g_timeValue)
        g_shouldTimeAdvance = 1;
}

bool TIME_TrialReservedQuery() {
    return false;
}

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || (SHENMUE_IS_DEMO && defined(SHENMUE_S1_SHC)))
void TIME_IncrementCurrentDateByDays(int16_t days) {
    IncrementDateTimeByDays(&g_currentDateTime, days);
}
#endif

void TIME_SetUpdateEnabled(uint8_t state) {
    if (g_timeValue != 0)
        g_shouldTimeAdvance = state;
}

void TIME_UpdateDateTime(SHEN_CONST GameDateTime *dateTime, int8_t mode) {
    if (((uint8_t)(mode)) == 2) {
        g_currentDateTime.hours = dateTime->hours;
        g_currentDateTime.minutes = dateTime->minutes;
        g_currentDateTime.seconds = dateTime->seconds;
    } else {
        uint8_t later = 0;
        if (((int8_t)(dateTime->year)) > ((int8_t)(g_currentDateTime.year)))
            later = 1;
        else if (((int8_t)(dateTime->month)) > ((int8_t)(g_currentDateTime.month)))
            later = 1;
        else if (((int8_t)(dateTime->day)) > ((int8_t)(g_currentDateTime.day)))
            later = 1;
        if (later) {
            g_currentDateTime.year = dateTime->year;
            g_currentDateTime.month = dateTime->month;
            g_currentDateTime.day = dateTime->day;
            if (((uint8_t)(mode))) {
                g_currentDateTime.hours = dateTime->hours;
                g_currentDateTime.minutes = dateTime->minutes;
                g_currentDateTime.seconds = dateTime->seconds;
            }
        }
    }
}

void TIME_WriteUpdateHistory(uint8_t *output) {
    output[0] = g_dateTimeIncrements.year;
    output[1] = g_dateTimeIncrements.month;
    output[2] = g_dateTimeIncrements.day;
    output[4] = g_dateTimeIncrements.hours;
    output[5] = g_dateTimeIncrements.minutes;
}

void TIME_ToggleDisabled() {
    g_timeDisabled = (g_timeDisabled + 1) & 1;
}

void TIME_AdjustMinutes(int8_t minutes) {
    g_currentDateTime.minutes += minutes;
    if (g_currentDateTime.minutes > 59) {
        g_currentDateTime.minutes -= 60;
        ++g_currentDateTime.hours;
    }
    if (g_currentDateTime.minutes < 0) {
        g_currentDateTime.minutes += 60;
        --g_currentDateTime.hours;
    }
    if (g_currentDateTime.hours > 23) {
        g_currentDateTime.hours = 0;
#if SHENMUE_IS_S1
        IncrementDateTimeByDays(&g_currentDateTime, 1);
#endif
    }
    if (g_currentDateTime.hours < 0)
        g_currentDateTime.hours = 23;
}

#if !defined(SHENMUE_S1_SHC)
#include "s1/task/time_free_dc.inc"
#endif
