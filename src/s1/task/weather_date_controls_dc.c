#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/weather_utils_dc.h"
#include "s1/task/time_dc.h"

static void ReadSchedule(const GameDateTime *time) {
    Weather_ReadScheduleDateTime(
        g_weatherDateSchedule, ((int8_t)(time->year)), ((int8_t)(time->month)), ((int8_t)(time->day)), ((int8_t)(time->hours)), ((int8_t)(time->minutes)));
}

#if SHENMUE_IS_DEMO
static void CacheScheduleTime(const GameDateTime *time) {
    g_weatherLastYear = ((int8_t)(time->year));
    g_weatherLastMonth = ((int8_t)(time->month));
    g_weatherLastDay = ((int8_t)(time->day));
    g_weatherLastHour = ((int8_t)(time->hours));
    g_weatherLastMinute = ((int8_t)(time->minutes));
}

static void ApplyScheduleWind() {
    if (g_weatherWindData) {
        WIND_SetAngle(g_weatherWindData, Weather_ReadScheduleWindAngle(g_weatherDateSchedule));
        WIND_SetStrength(g_weatherWindData, Weather_ReadScheduleWindStrength(g_weatherDateSchedule) / 30.0f);
    }
}

bool WEXE_WeatherDataUtil(uint32_t mode, uint32_t year, uint32_t month, uint32_t day, uint32_t hour, uint32_t minute, int32_t output, uint32_t *result) {
    if (mode == 1) {
        if (year) {
            g_shouldReadWeatherForDateTime = 1;
        } else {
            GameDateTime time;
            g_shouldReadWeatherForDateTime = 0;

            shenGetCurrentDateTime(&time);
            ReadSchedule(&time);
            Weather_ApplyWeatherEntry(g_cloudGameData, g_weatherDateSchedule->cloud->intensity, -1);
            Weather_ApplyWeatherEntry(g_fcasGameData, g_weatherDateSchedule->forecast->intensity, -1);
            Weather_SetForcedRainValue(g_weatherDateSchedule->rain->intensity);
            Weather_SetForcedSnowValue(g_weatherDateSchedule->snow->intensity);
            ApplyScheduleWind();
            CacheScheduleTime(&time);
        }
    } else if (mode == 2 && !year) {
        GameDateTime time;
        int32_t steps;
        int32_t hours;
        g_shouldReadWeatherForDateTime = 0;

        shenGetCurrentDateTime(&time);
        steps = ((int32_t)(month));
        hours = steps / 240 / 60;
        time.minutes = ((uint8_t)(time.minutes + steps / 240 % 60));
        time.hours = ((uint8_t)(time.hours + hours % 24));
        time.day = ((uint8_t)(time.day + hours / 24));
        ReadSchedule(&time);
        WEXE_ApplyCloudGameData(g_weatherDateSchedule->cloud->intensity, steps);
        WEXE_ApplyFcasGameData(g_weatherDateSchedule->forecast->intensity, steps);
        WEXE_ApplyRainGameData(g_weatherDateSchedule->rain->intensity, steps);
        Weather_SetForcedSnowValue(g_weatherDateSchedule->snow->intensity);
        ApplyScheduleWind();
        CacheScheduleTime(&time);
    } else if (mode == 3) {
        *((int32_t *)(year)) = g_shouldReadWeatherForDateTime;
    } else if (mode >= 4 && (mode <= 9 || (SHENMUE_IS_DEMO && mode == 10))) {
        Weather_ReadScheduleDateTime(g_weatherDateSchedule, year, month, day, hour, minute);
        if (mode == 4)
            *((float *)(output)) = g_weatherDateSchedule->rain->intensity;
        else if (mode == 5)
            *((float *)(output)) = g_weatherDateSchedule->snow->intensity;
        else if (mode == 6)
            *((float *)(output)) = g_weatherDateSchedule->cloud->intensity;
        else if (mode == 7)
            *((float *)(output)) = g_weatherDateSchedule->forecast->intensity;
        else if (mode == 8)
            *((uint32_t *)(output)) = Weather_ReadScheduleWindAngle(g_weatherDateSchedule);
        else if (mode == 9)
            *((float *)(output)) = Weather_ReadScheduleWindStrength(g_weatherDateSchedule);
        else {
            (*result) = g_weatherDateSchedule->snow->intensity != 0.0f ? 3U :
                g_weatherDateSchedule->rain->intensity != 0.0f         ? 2U :
                g_weatherDateSchedule->cloud->intensity != 0.0f        ? 1U :
                                                                         0U;
            return true;
        }
    }
    return false;
}
#endif

#if SHENMUE_IS_S1

int32_t Weather_GetCurrentWeatherEffectMode() {
    GameDateTime time;
    shenGetCurrentDateTime(&time);
    ReadSchedule(&time);
    if (Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule) > 0.0f)
        return 3;
    if (Weather_ReadScheduleRainIntensity(g_weatherDateSchedule) > 0.0f)
        return 2;
    return Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule) > 0.0f;
}
#endif

#if SHENMUE_IS_DEMO

int32_t Weather_GetCurrentWeatherEffectMode() {
    GameDateTime time;
    shenGetCurrentDateTime(&time);
    ReadSchedule(&time);
    if (g_weatherDateSchedule->snow->intensity != 0.0f)
        return 3;
    if (g_weatherDateSchedule->rain->intensity != 0.0f)
        return 2;
    if (g_weatherDateSchedule->cloud->intensity != 0.0f)
        return 1;
    return 0;
}

#endif

#endif
