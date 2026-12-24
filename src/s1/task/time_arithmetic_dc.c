#include "shenmue_dc.h"
#include "s1/task/time_dc.h"

extern int32_t g_sceneId;

#if SHENMUE_IS_DC && SHENMUE_IS_S1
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
void TIME_ResetDateTime(int8_t index) {
    (*(GameDateTime (*)[3])(&g_currentDateTime))[index].year = 86;
    (*(GameDateTime (*)[3])(&g_currentDateTime))[index].month = 12;
    (*(GameDateTime (*)[3])(&g_currentDateTime))[index].day = 3;
    if (g_sceneId == 80) {
        (*(GameDateTime (*)[3])(&g_currentDateTime))[index].hours = 12;
        (*(GameDateTime (*)[3])(&g_currentDateTime))[index].minutes = 0;
    } else {
        (*(GameDateTime (*)[3])(&g_currentDateTime))[index].hours = 8;
        (*(GameDateTime (*)[3])(&g_currentDateTime))[index].minutes = 30;
    }
    (*(GameDateTime (*)[3])(&g_currentDateTime))[index].seconds = 0;
    (*(GameDateTime (*)[3])(&g_currentDateTime))[index].ticks = 0;
    RecalculateDayInTheWeek(&(*(GameDateTime (*)[3])(&g_currentDateTime))[index]);
}
#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
#define DATE_COMPARISON(name) name

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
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
#else
void IncrementCurrentDateTime(GameDateTime *now, const GameDateTime *request) {
    uint8_t year;
    uint8_t month;
    uint8_t lastDay;
    now->seconds += request->seconds;
    if (((int8_t)(now->seconds)) > 59) {
        ++now->minutes;
        now->seconds = 0;
    }
    now->minutes += request->minutes;
    if (((int8_t)(now->minutes)) > 59) {
        ++now->hours;
        now->minutes = 0;
    }
    now->hours += request->hours;
    if (((int8_t)(now->hours)) > 23) {
        ++now->day;
        now->hours = 0;
    }
    now->day += request->day;
    year = now->year;
    month = now->month;
    lastDay = 29;
    if ((year & 3U) != 0 || month != 2) {
        lastDay = kClockDaysInMonth[((int8_t)(month))];
    }
    if (((int8_t)(now->day)) > ((int8_t)(lastDay))) {
        now->day = 1;
        now->month = ((uint8_t)(month + 1));
    }
    now->month += request->month;
    if (((int8_t)(now->month)) > 12) {
        now->month = 1;
        now->year = ((uint8_t)(year + 1));
    }
    now->year += request->year;
    if (((int8_t)(now->year)) > 99)
        now->year = 0;
    RecalculateDayInTheWeek(now);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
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
#else
void IncrementDateTimeByDays(GameDateTime *dateTime, int16_t days) {
    while (days-- > 0) {
        const uint8_t lastDay = ((dateTime->year & 3) == 0 && dateTime->month == 2) ? 29 : kDaysInMonth[((int8_t)(dateTime->month))];
        ++dateTime->day;
        if (((int8_t)(dateTime->day)) > ((int8_t)(lastDay))) {
            dateTime->day = 1;
            ++dateTime->month;
            if (((int8_t)(dateTime->month)) > 12) {
                dateTime->month = 1;
                ++dateTime->year;
                if (((int8_t)(dateTime->year)) > 99)
                    dateTime->year = 0;
            }
        }
    }
    RecalculateDayInTheWeek(dateTime);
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
        result = DATE_COMPARISON(lessThan);
    } else if (firstDate > secondDate) {
        result = DATE_COMPARISON(greaterThan);
    } else {
        firstTime = (((int8_t)(first->hours)) * 64 + ((int8_t)(first->minutes))) * 64 + ((int8_t)(first->seconds));
        secondTime = (((int8_t)(second->hours)) * 64 + ((int8_t)(second->minutes))) * 64 + ((int8_t)(second->seconds));
        if (firstTime < secondTime)
            result = DATE_COMPARISON(lessThan);
        else if (firstTime > secondTime)
            result = DATE_COMPARISON(greaterThan);
        else
            result = DATE_COMPARISON(equal);
    }
    return result;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void RecalculateDayInTheWeek(GameDateTime *dateTime) {
    int8_t month = ((int8_t)(dateTime->month));
    int8_t day = ((int8_t)(dateTime->day));
    int16_t year = ((int16_t)(((int8_t)(dateTime->year)) + 1900));
    if (month < 3) {
        month = ((int8_t)(month + 12));
        year = ((int16_t)(year - 1));
    }
    dateTime->dayOfWeek = ((uint8_t)(((13 * month + 8) / 5 + year / 4 - year / 100 + year / 400 + year + day) % 7));
}
#else
void RecalculateDayInTheWeek(GameDateTime *dateTime) {
    int16_t year = ((int16_t)(dateTime->year + 1900));
    int8_t month = ((int8_t)(dateTime->month));
    if (month < 3) {
        year = ((int16_t)(dateTime->year + 1899));
        month = ((int8_t)(month + 12));
    }
    dateTime->dayOfWeek = ((uint8_t)((year / 400 + (13 * month + 8) / 5 - year / 100 + year + year / 4 + ((int8_t)(dateTime->day))) % 7));
}
#endif

void SetNewDateTime(GameDateTime *dateTime) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    GameDateTime request;
    request.year = 0;
    request.month = 0;
    request.day = 0;
    request.hours = 0;
    request.minutes = 0;
    request.seconds = 0;
    IncrementCurrentDateTime(&((*dateTime)), &request);
#endif
    g_currentDateTime.year = dateTime->year;
    g_currentDateTime.month = dateTime->month;
    g_currentDateTime.day = dateTime->day;
    g_currentDateTime.hours = dateTime->hours;
    g_currentDateTime.minutes = dateTime->minutes;
    g_currentDateTime.seconds = dateTime->seconds;
    RecalculateDayInTheWeek(&g_currentDateTime);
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
        IncrementDateTimeByDays(&(g_maximumDateTime), 1);
    else if (currentHours == maximumHours && currentMinutes > maximumMinutes)
        IncrementDateTimeByDays(&(g_maximumDateTime), 1);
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

#if SHENMUE_IS_DC && SHENMUE_IS_S1

void TIME_IncrementCurrentDateByDays(int32_t days) {
    IncrementDateTimeByDays(&g_currentDateTime, days);
}

#endif

void TIME_WriteUpdateHistory(uint8_t *output) {
    output[0] = g_hasIncrementedYear;
    output[1] = g_hasIncrementedMonth;
    output[2] = g_hasIncrementedDay;
    output[4] = g_hasIncrementedMinutes;
    output[5] = g_hasIncrementedSeconds;
}

uint32_t TIME_FreeTaskDataDefault(TaskData *taskData) {
    return HLib_FreeTaskDataDefault(taskData);
}

