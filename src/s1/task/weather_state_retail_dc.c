#include "s1/task/weather_utils_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/effe_owner_dc.h"
#include "s1/task/time_dc.h"

int32_t g_isWeatherSystemAvailable = 0;

void Weather_SetSystemAvailable(int32_t available) {
    g_isWeatherSystemAvailable = available;
}

int32_t Weather_GetSystemAvailable() {
    return g_isWeatherSystemAvailable;
}

void Weather_FreeColourInterpolation(void *value) {
    HLib_FreeTaskDataDefault(((TaskData *)(value)));
}

void Weather_FreeInterpolation(void *value) {
    HLib_FreeTaskDataDefault(((TaskData *)(value)));
}

void Weather_ApplyCurrentSchedule() {
    GameDateTime time;
    g_shouldReadWeatherForDateTime = 0;
    shenGetCurrentDateTime(&time);
    Weather_ReadScheduleDateTime(
        g_weatherDateSchedule, ((int8_t)(time.year)), ((int8_t)(time.month)), ((int8_t)(time.day)), ((int8_t)(time.hours)), ((int8_t)(time.minutes)));
    Weather_ResetInterpolation(g_cloudGameData, Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule));
    Weather_ResetInterpolation(g_fcasGameData, Weather_ReadScheduleForecastIntensity(g_weatherDateSchedule));
    Weather_SetForcedRainValue(Weather_ReadScheduleRainIntensity(g_weatherDateSchedule));
    Weather_SetForcedSnowValue(Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule));
    if (g_weatherWindData) {
        WIND_SetAngle(g_weatherWindData, Weather_ReadScheduleWindAngle(g_weatherDateSchedule));
        WIND_SetStrength(g_weatherWindData, Weather_ReadScheduleWindStrength(g_weatherDateSchedule) / 30.0f);
    }
    g_weatherLastYear = ((int8_t)(time.year));
    g_weatherLastMonth = ((int8_t)(time.month));
    g_weatherLastDay = ((int8_t)(time.day));
    g_weatherLastHour = ((int8_t)(time.hours));
    g_weatherLastMinute = ((int8_t)(time.minutes));
}

void Weather_ApplyScheduleSteps(int32_t steps) {
    GameDateTime time;
    int32_t minutes;
    int32_t hours;
    g_shouldReadWeatherForDateTime = 0;
    shenGetCurrentDateTime(&time);
    minutes = steps / 240;
    time.minutes = ((uint8_t)(time.minutes + minutes % 60));
    hours = minutes / 60;
    time.hours = ((uint8_t)(time.hours + hours % 24));
    time.day = ((uint8_t)(time.day + hours / 24));
    Weather_ReadScheduleDateTime(
        g_weatherDateSchedule, ((int8_t)(time.year)), ((int8_t)(time.month)), ((int8_t)(time.day)), ((int8_t)(time.hours)), ((int8_t)(time.minutes)));
    Weather_ApplyWeatherEntry(g_cloudGameData, Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule), steps);
    Weather_ApplyWeatherEntry(g_fcasGameData, Weather_ReadScheduleForecastIntensity(g_weatherDateSchedule), steps);
    WEXE_ApplyRainGameData(Weather_ReadScheduleRainIntensity(g_weatherDateSchedule), steps);
    WEXE_ApplySnowGameData(Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule), steps);
    if (g_weatherWindData) {
        WIND_SetAngle(g_weatherWindData, Weather_ReadScheduleWindAngle(g_weatherDateSchedule));
        WIND_SetStrength(g_weatherWindData, Weather_ReadScheduleWindStrength(g_weatherDateSchedule) / 30.0f);
    }
    g_weatherLastYear = ((int8_t)(time.year));
    g_weatherLastMonth = ((int8_t)(time.month));
    g_weatherLastDay = ((int8_t)(time.day));
    g_weatherLastHour = ((int8_t)(time.hours));
    g_weatherLastMinute = ((int8_t)(time.minutes));
}

void Weather_RequestScheduleRead() {
    g_shouldReadWeatherForDateTime = 1;
}

int32_t Weather_GetScheduleReadRequested() {
    return g_shouldReadWeatherForDateTime;
}

#endif
