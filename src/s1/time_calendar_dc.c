#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/time_dc.h"
#include "enhancements/misc_mods_dc.h"

GameDateTime g_currentDateTime = SHEN_ZERO;
GameDateTime g_maximumDateTime = SHEN_ZERO;
GameDateTime g_temporaryDateTime = SHEN_ZERO;
float g_newCycleTime = 0.0f;
float g_timeMultiplier = 0.0f;
float g_cycleTimeMultiplier = 0.0f;
extern int32_t g_sceneId;

#if SHENMUE_DC_MODS
static void AdvanceTime(float increment) {
#else
void UpdateTime() {
#endif
#if SHENMUE_IS_S1
    int32_t month;
#endif
    uint8_t days;
#if SHENMUE_DC_MODS
    g_newCycleTime += increment;
#else
    g_newCycleTime += g_cycleTimeMultiplier;
#endif
    if (g_newCycleTime < 60.0f) {
        g_currentDateTime.seconds = ((uint8_t)(((int32_t)(g_newCycleTime))));
        return;
    }
    g_newCycleTime -= 60.0f;
    g_currentDateTime.seconds = 0;
    g_hasIncrementedSeconds = 1;
    if (((int8_t)(++g_currentDateTime.minutes)) <= 59)
        return;
    g_currentDateTime.minutes = 0;
    g_hasIncrementedMinutes = 1;
    if (((int8_t)(++g_currentDateTime.hours)) <= 23)
        return;
    g_currentDateTime.hours = 0;
    g_hasIncrementedDay = 1;
#if SHENMUE_IS_S1
    month = ((int8_t)(g_currentDateTime.month));
#else
    {
const int32_t month = g_currentDateTime.month;
#endif
    days = !(g_currentDateTime.year & 3U) && g_currentDateTime.month == 2 ? 29 : kDaysInMonth[month];
    if (((int8_t)(++g_currentDateTime.day)) <= days)
        return;
    g_currentDateTime.day = 1;
    g_hasIncrementedMonth = 1;
    if (((int8_t)(++g_currentDateTime.month)) > 12) {
        g_currentDateTime.month = 1;
        g_hasIncrementedYear = 1;
        if (((int8_t)(++g_currentDateTime.year)) > 99)
            g_currentDateTime.year = 0;
    }
    RecalculateDayInTheWeek(&g_currentDateTime);

#if SHENMUE_IS_S1
#else
}
#endif
}

#if SHENMUE_DC_MODS
static void RewindMinute(void) {
    g_hasIncrementedSeconds = 1;
    if ((int8_t)g_currentDateTime.minutes > 0) {
        --g_currentDateTime.minutes;
        return;
    }
    g_currentDateTime.minutes = 59;
    g_hasIncrementedMinutes = 1;
    if ((int8_t)g_currentDateTime.hours > 0) {
        --g_currentDateTime.hours;
        return;
    }
    g_currentDateTime.hours = 23;
    g_hasIncrementedDay = 1;
    if ((int8_t)g_currentDateTime.day > 1) {
        --g_currentDateTime.day;
    } else {
        g_hasIncrementedMonth = 1;
        if ((int8_t)g_currentDateTime.month > 1) {
            --g_currentDateTime.month;
        } else {
            g_currentDateTime.month = 12;
            g_hasIncrementedYear = 1;
            g_currentDateTime.year = (int8_t)g_currentDateTime.year > 0 ? g_currentDateTime.year - 1 : 99;
        }
        g_currentDateTime.day = !(g_currentDateTime.year & 3U) && g_currentDateTime.month == 2 ? 29 : kDaysInMonth[(int8_t)g_currentDateTime.month];
    }
    RecalculateDayInTheWeek(&g_currentDateTime);
}

void UpdateTime() {
    float increment = ModsMenu_TimeStep(g_cycleTimeMultiplier);
    while (increment >= 60.0f) {
        AdvanceTime(60.0f);
        increment -= 60.0f;
    }
    if (increment >= 0.0f) {
        AdvanceTime(increment);
        return;
    }
    g_newCycleTime += increment;
    while (g_newCycleTime < 0.0f) {
        RewindMinute();
        g_newCycleTime += 60.0f;
    }
    g_currentDateTime.seconds = (uint8_t)(int32_t)g_newCycleTime;
}
#endif

#if SHENMUE_IS_S1

void DecrementDateByDay(SHEN_CREF(GameDateTime) source, GameDateTime *destination) {
    destination->day = source.day;
    destination->month = source.month;
    destination->year = source.year;
    --destination->day;
    if (((int8_t)(destination->day)) < 1) {
        --destination->month;
        if (((int8_t)(destination->month)) < 1) {
            destination->month = 12;
            --destination->year;
            if (((int8_t)(destination->year)) < 0)
                destination->year = 99;
        }
        destination->day = ((destination->year & 3U) == 0 && ((int8_t)(destination->month)) == 2) ? 29 : kDaysInMonth[((int8_t)(destination->month))];
    }
}

#endif

void shenGetCurrentDateTime(GameDateTime *dateTime) {
    dateTime->year = g_currentDateTime.year;
    dateTime->month = g_currentDateTime.month;
    dateTime->day = g_currentDateTime.day;
    dateTime->dayOfWeek = g_currentDateTime.dayOfWeek;
    dateTime->hours = g_currentDateTime.hours;
    dateTime->minutes = g_currentDateTime.minutes;
    dateTime->seconds = g_currentDateTime.seconds;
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

#endif
