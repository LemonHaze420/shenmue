#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/weather_utils_dc.h"
#include "s1/task/time_dc.h"

void Weather_RequestScheduleRead() {
    g_shouldReadWeatherForDateTime = 1;
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
static void ReadSchedule(const GameDateTime *time) {
    Weather_ReadScheduleDateTime(
        g_weatherDateSchedule, ((int8_t)(time->year)), ((int8_t)(time->month)), ((int8_t)(time->day)), ((int8_t)(time->hours)), ((int8_t)(time->minutes)));
}
#endif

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

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
static void ApplyCloudSchedule(int32_t steps) {
    Weather_ApplyWeatherEntry(g_cloudGameData, Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule), steps);
}

static void ApplyForecastSchedule(int32_t steps) {
    Weather_ApplyWeatherEntry(g_fcasGameData, Weather_ReadScheduleForecastIntensity(g_weatherDateSchedule), steps);
}
#endif

void Weather_ApplyScheduleSteps(int32_t steps) {
    GameDateTime time;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    int32_t offset;
#else
    int32_t minutes;
    int32_t hours;
#endif
    g_shouldReadWeatherForDateTime = 0;
    shenGetCurrentDateTime(&time);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    offset = steps / 240;
    time.minutes = ((uint8_t)(time.minutes + offset % 60));
    offset /= 60;
    time.hours = ((uint8_t)(time.hours + offset % 24));
    offset /= 24;
    time.day = ((uint8_t)(time.day + offset));
#else
    minutes = steps / 240;
    time.minutes = ((uint8_t)(time.minutes + minutes % 60));
    hours = minutes / 60;
    time.hours = ((uint8_t)(time.hours + hours % 24));
    time.day = ((uint8_t)(time.day + hours / 24));
#endif
    Weather_ReadScheduleDateTime(
        g_weatherDateSchedule, ((int8_t)(time.year)), ((int8_t)(time.month)), ((int8_t)(time.day)), ((int8_t)(time.hours)), ((int8_t)(time.minutes)));
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    ApplyCloudSchedule(steps);
    ApplyForecastSchedule(steps);
#else
    Weather_ApplyWeatherEntry(g_cloudGameData, Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule), steps);
    Weather_ApplyWeatherEntry(g_fcasGameData, Weather_ReadScheduleForecastIntensity(g_weatherDateSchedule), steps);
#endif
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

int32_t Weather_GetScheduleReadRequested() {
    return g_shouldReadWeatherForDateTime;
}

#if SHENMUE_IS_S1

int32_t Weather_GetCurrentWeatherEffectMode() {
#if defined(SHENMUE_S1_SHC)
    GameDateTime time;
    WeatherDateSchedule *schedule;
    int32_t mode;

    shenGetCurrentDateTime(&time);
    schedule = g_weatherDateSchedule;
    Weather_ReadScheduleDateTime(
        schedule, ((int8_t)(time.year)), ((int8_t)(time.month)), ((int8_t)(time.day)), ((int8_t)(time.hours)), ((int8_t)(time.minutes)));
    if (Weather_ReadScheduleSnowIntensity(schedule) > 0.0f)
        mode = 3;
    else if (Weather_ReadScheduleRainIntensity(schedule) > 0.0f)
        mode = 2;
    else if (Weather_ReadScheduleCloudIntensity(schedule) > 0.0f)
        mode = 1;
    else
        mode = 0;
    return mode;
#else
    GameDateTime time;
    shenGetCurrentDateTime(&time);
    ReadSchedule(&time);
    if (Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule) > 0.0f)
        return 3;
    if (Weather_ReadScheduleRainIntensity(g_weatherDateSchedule) > 0.0f)
        return 2;
    return Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule) > 0.0f;
#endif
}
#endif

#if SHENMUE_IS_DEMO

int32_t Weather_GetCurrentWeatherEffectMode() {
    GameDateTime time;
    shenGetCurrentDateTime(&time);
    ReadSchedule(&time);
    if (Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule) != 0.0f)
        return 3;
    if (Weather_ReadScheduleRainIntensity(g_weatherDateSchedule) != 0.0f)
        return 2;
    if (Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule) != 0.0f)
        return 1;
    return 0;
}

#endif

#endif
