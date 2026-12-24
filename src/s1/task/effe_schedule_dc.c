#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/trial_weather_data_dc.h"
#include <mathf.h>

void Weather_ReadScheduleDateTime(WeatherDateSchedule *schedule, int32_t year, int32_t month, int32_t day, int32_t hour, int32_t minute) {
    year -= schedule->baseYear;
    if (year < 0) {
        year = 0;
        month = -1;
    } else if (year > 15) {
        year = 15;
        month = 13;
    }
    if (month < 1) {
        month = 1;
        day = -1;
    } else if (month > 12) {
        month = 12;
        day = 32;
    }
    if (day < 1) {
        day = 1;
        hour = -1;
    } else if (day > 31) {
        day = 31;
        hour = 24;
    }
    if (hour < 0) {
        hour = 0;
        minute = -1;
    } else if (hour > 23) {
        hour = 23;
        minute = 60;
    }
    if (minute < 0)
        minute = 0;
    else if (minute > 59)
        minute = 59;
    {
    const uint32_t packed =
        ((((uint32_t)(year)) << 20) | (((uint32_t)(month)) << 16) | (((uint32_t)(day)) << 11) | (((uint32_t)(hour)) << 6) | ((uint32_t)(minute))) & 0xffffffU;
    schedule->year = year;
    schedule->month = month;
    schedule->day = day;
    Weather_ReadScheduleCursor(schedule->cloud, packed);
    Weather_ReadScheduleCursor(schedule->rain, packed);
    Weather_ReadScheduleCursor(schedule->snow, packed);
    Weather_ReadScheduleCursor(schedule->forecast, packed);
}
}

void Weather_ReadScheduleCursor(WeatherScheduleCursor *cursor, uint32_t dateTime) {
    const uint32_t *current = cursor->current;
    const uint32_t *next = current + 1;
    uint32_t firstDate, secondDate;
    for (;;) {
        firstDate = *current & 0xffffffU;
        secondDate = *next & 0xffffffU;
        if (secondDate <= dateTime) {
            ++current;
            ++next;
        } else if (dateTime < firstDate) {
            --current;
            --next;
        } else {
            break;
        }
    }
    cursor->current = current;
    cursor->fraction = ((float)(dateTime - firstDate)) / ((float)(secondDate - firstDate));
    cursor->intensity = Weather_InterpolateFloat(((float)(*current >> 24)) / 255.0f, ((float)(*next >> 24)) / 255.0f, cursor->fraction);
}

#if SHENMUE_IS_DEMO
float Weather_ReadScheduleCloudIntensity(SHEN_CONST WeatherDateSchedule *schedule) {
    return schedule->cloud->intensity;
}

float Weather_ReadScheduleRainIntensity(SHEN_CONST WeatherDateSchedule *schedule) {
    return schedule->rain->intensity;
}

float Weather_ReadScheduleSnowIntensity(SHEN_CONST WeatherDateSchedule *schedule) {
    return schedule->snow->intensity;
}

float Weather_ReadScheduleForecastIntensity(SHEN_CONST WeatherDateSchedule *schedule) {
    return schedule->forecast->intensity;
}
#endif

uint32_t Weather_ReadScheduleWindAngle(SHEN_CONST WeatherDateSchedule *schedule) {
    const WeatherWindYear *yearData;
    int32_t month;
    const WeatherWindMonth *monthData;
    int32_t day;
    int32_t year = schedule->year;
    if (year < 0)
        year = 0;
    else if (year >= 3)
        year = 2;
    yearData = &(schedule->wind[year]);
    month = schedule->month - 1;
    if (month < 0)
        month = 0;
    else if (((uint32_t)(month)) >= yearData->count)
        month = ((int32_t)(yearData->count - 1));
    monthData = &(yearData->months[month]);
    day = schedule->day - 1;
    if (day < 0)
        day = 0;
    else if (((uint32_t)(day)) >= monthData->count)
        day = ((int32_t)(monthData->count - 1));
    {
        const uint8_t wind = monthData->days[day];
        return ((uint32_t)((wind >> 4) & 15)) << 12;
    }
}

float Weather_ReadScheduleWindStrength(SHEN_CONST WeatherDateSchedule *schedule) {
    const WeatherWindYear *yearData;
    int32_t month;
    const WeatherWindMonth *monthData;
    int32_t day;
    int32_t year = schedule->year;
    if (year < 0)
        year = 0;
    else if (year >= 3)
        year = 2;
    yearData = &(schedule->wind[year]);
    month = schedule->month - 1;
    if (month < 0)
        month = 0;
    else if (((uint32_t)(month)) >= yearData->count)
        month = ((int32_t)(yearData->count - 1));
    monthData = &(yearData->months[month]);
    day = schedule->day - 1;
    if (day < 0)
        day = 0;
    else if (((uint32_t)(day)) >= monthData->count)
        day = ((int32_t)(monthData->count - 1));
    {
        const uint8_t strength = (uint8_t)(monthData->days[day] & 15);
#if SHENMUE_IS_S1
        return ((float)(strength)) / 8.0f;
#else
        return ((float)(strength)) / 4.0f;
#endif
    }
}

#endif
