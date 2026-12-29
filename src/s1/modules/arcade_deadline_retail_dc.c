#include "s1/modules/arcade_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/calendar_dc.h"
#include "s1/task/scen/sleep_retail_dc.h"
#include "s1/task/time_dc.h"

GameDateTime *CalculateElapsedTime() {
    int32_t hours;
    GameDateTime *boundary;
    int32_t minutes = g_forcedSleepWindowStartMinutes;
    if (minutes > 1440)
        minutes -= 1440;
    hours = minutes / 60;
    minutes -= hours * 60;
    boundary = &(g_temporaryDateTime);
    shenGetCurrentDateTime(&(*boundary));
    if (hours < 8) {
        if (((int8_t)(boundary->hours)) >= 8)
            IncrementDateTimeByDays(&((*boundary)), 1);
    } else if (((int8_t)(boundary->hours)) < 8) {
        CALE_GetPreviousDate(boundary, boundary);
    }
    boundary->hours = ((uint8_t)(hours));
    boundary->minutes = ((uint8_t)(minutes));
    boundary->seconds = 0;
    boundary->ticks = 0;
    return &(*boundary);
}

const GameDateTime *GetArcadeDeadline() {
    const GameDateTime *const sleepBoundary = CalculateElapsedTime();
    const GameDateTime *const scenarioBoundary = GetUpcomingTimedTransitionTime();
    if (scenarioBoundary && CompareDates(sleepBoundary, scenarioBoundary) != lessThan)

        return scenarioBoundary;
    return sleepBoundary;
}

#endif
