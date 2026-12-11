#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_weather_dc.h"
#include "s1/task/time_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/effe_air_dc.h"
#include "s1/task/came_dc.h"
#include "s1/game_display_dc.h"
#endif

void EFFE_UpdateWeatherTask(TaskData *taskData) {
    if (!g_isWeatherSystemAvailable)
        return;
#if SHENMUE_IS_S1
    g_rainVisualBlend = 1.0f;
    g_rainSpawnScale = 0.049999997f;
#endif
    if (!g_shouldReadWeatherForDateTime) {
#if SHENMUE_IS_S1
        int32_t year;
        int32_t month;
        int32_t day;
#endif
        GameDateTime time;
        shenGetCurrentDateTime(&time);
#if SHENMUE_IS_S1
        year = ((int8_t)(time.year));
        month = ((int8_t)(time.month));
        day = ((int8_t)(time.day));

        if (g_weatherLastYear != year || g_weatherLastMonth != month || g_weatherLastDay != day) {
#else
        if (g_weatherLastYear != time.year || g_weatherLastMonth != time.month || g_weatherLastDay != time.day) {
#endif
            if (g_weatherWindData) {
#if SHENMUE_IS_S1
                Weather_ReadScheduleDateTime(g_weatherDateSchedule, year, month, day, ((int8_t)(time.hours)), ((int8_t)(time.minutes)));
#else
                Weather_ReadScheduleDateTime(g_weatherDateSchedule, time.year, time.month, time.day, time.hours, time.minutes);
#endif
                WIND_SetAngle(g_weatherWindData, ((int32_t)(Weather_ReadScheduleWindAngle(g_weatherDateSchedule))));
                WIND_SetStrength(g_weatherWindData, Weather_ReadScheduleWindStrength(g_weatherDateSchedule) / 30.0f);
            }
#if SHENMUE_IS_S1
            g_weatherLastYear = year;
            g_weatherLastMonth = month;
            g_weatherLastDay = day;
#else
            g_weatherLastYear = time.year;
            g_weatherLastMonth = time.month;
            g_weatherLastDay = time.day;
#endif
        }
#if SHENMUE_IS_S1
        if (g_pendingWeatherOverrides & kWeatherOverrideCloud) {
            WEXE_InterpolateWeatherOverride(0);
            WEXE_ApplyCloudGameData(g_cloudOverrideInterpolation.curr, 0);
        }
        if (!(g_pendingWeatherOverrides & kWeatherOverrideDual)) {
            if (g_pendingWeatherOverrides & kWeatherOverrideRain) {
                WEXE_InterpolateWeatherOverride(1);
                WEXE_ApplyRainGameData(g_rainOverrideInterpolation.curr, 0);
                WEXE_ApplyWindGameData(g_rainOverrideInterpolation.curr, 0);
            }
            if (g_pendingWeatherOverrides & kWeatherOverrideSnow) {
                WEXE_InterpolateWeatherOverride(2);
                WEXE_ApplySnowGameData(g_snowOverrideInterpolation.curr, 0);
            }
        } else {
            WEXE_InterpolateWeatherOverride(3);
            WEXE_ApplyRainGameData(g_rainOverrideInterpolation.curr, 0);
            WEXE_ApplyWindGameData(g_rainOverrideInterpolation.curr, 0);
            WEXE_ApplySnowGameData(g_snowOverrideInterpolation.curr, 0);
        }
#endif
#if SHENMUE_IS_S1
        if (g_weatherLastHour != ((int8_t)(time.hours)) || g_weatherLastMinute != ((int8_t)(time.minutes))) {
#else
        if (g_weatherLastHour != time.hours || g_weatherLastMinute != time.minutes) {
#endif
            GameDateTime increment;
            increment.year = 0;
            increment.month = 0;
            increment.day = 0;
            increment.hours = 0;
            increment.minutes = 1;
            increment.seconds = 0;
            IncrementCurrentDateTime(&(time), &increment);
#if SHENMUE_IS_S1
            Weather_ReadScheduleDateTime(
                g_weatherDateSchedule, ((int8_t)(time.year)), ((int8_t)(time.month)), ((int8_t)(time.day)), ((int8_t)(time.hours)), ((int8_t)(time.minutes)));
#else
            Weather_ReadScheduleDateTime(g_weatherDateSchedule, time.year, time.month, time.day, time.hours, time.minutes);
#endif
#if SHENMUE_IS_S1
            if (!(g_pendingWeatherOverrides & kWeatherOverrideCloud))
                WEXE_ApplyCloudGameData(Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule), 120);
            if (!(g_pendingWeatherOverrides & kWeatherOverrideDual)) {
                if (!(g_pendingWeatherOverrides & kWeatherOverrideRain)) {
                    WEXE_ApplyRainGameData(Weather_ReadScheduleRainIntensity(g_weatherDateSchedule), 120);
                    WEXE_ApplyWindGameData(Weather_ReadScheduleRainIntensity(g_weatherDateSchedule), 120);
                }
                if (!(g_pendingWeatherOverrides & kWeatherOverrideSnow))
                    WEXE_ApplySnowGameData(Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule), 120);
            }
            WEXE_ApplyFcasGameData(Weather_ReadScheduleForecastIntensity(g_weatherDateSchedule), 120);
#else
            Weather_ApplyWeatherEntry(g_cloudGameData, g_weatherDateSchedule->cloud->intensity, 70);
            Weather_ApplyWeatherEntry(g_fcasGameData, g_weatherDateSchedule->forecast->intensity, 70);
            WEXE_ApplyRainGameData(g_weatherDateSchedule->rain->intensity, 70);
            WEXE_ApplyWindGameData(g_weatherDateSchedule->rain->intensity, 70);
            WEXE_ApplySnowGameData(g_weatherDateSchedule->snow->intensity, 70);
#endif
#if SHENMUE_IS_S1
            g_weatherLastHour = ((int8_t)(time.hours));
            g_weatherLastMinute = ((int8_t)(time.minutes));
#else
            g_weatherLastHour = time.hours;
            g_weatherLastMinute = time.minutes;
#endif
        }
    }
    if (g_weatherWindData)
        Weather_Wind_UpdateFromWDAT(g_weatherWindData);
    EFFE_UpdateWeatherWindLinks();
    EFFE_UpdateWeatherAir();
#if SHENMUE_IS_S1
    CAME_GetEyePosition(&g_weatherEffectScratch);
    Weather_UpdateWCCPClipSet0();
    Weather_UpdateWCCPClipSet1();
#endif
    WEXE_UpdateWeatherCameraPosition();
    EFFE_UpdateWeatherNodes();
#if SHENMUE_IS_S1
    EFFE_UpdateWeatherDrawBits(g_bShouldDraw);
#else
    EFFE_UpdateWeatherClipSelection();
#endif
}

#if SHENMUE_IS_S1
WeatherDateSchedule *Weather_GetDateSchedule() {
    return g_weatherDateSchedule;
}

void Weather_FreeActiveAir() {
    if (g_weatherAir) {
        Weather_FreeAir(g_weatherAir);
        g_weatherAir = nullptr;
        g_weatherLightingEnabled = 0;
    }
}

WeatherAirData *Weather_GetActiveAir() {
    return g_weatherAir;
}

void Weather_SetFogEnabled(int32_t enabled) {
    g_weatherFogEnabled = enabled;
}

int32_t Weather_GetFogEnabled() {
    return g_weatherFogEnabled;
}

void Weather_SetCloudEnabled(int32_t enabled) {
    g_weatherCloudEnabled = enabled;
}

int32_t Weather_GetCloudEnabled() {
    return g_weatherCloudEnabled;
}

void Weather_SetLightingEnabled(int32_t enabled) {
    g_weatherLightingEnabled = enabled;
}

int32_t Weather_GetLightingEnabled() {
    return g_weatherLightingEnabled;
}

void Weather_SetCloudValue(float intensity) {
    Weather_ResetInterpolation(g_cloudGameData, intensity);
}

void Weather_SetFcasValue(float intensity) {
    Weather_ResetInterpolation(g_fcasGameData, intensity);
}

float WEXE_GetFcasIntensity() {
    return Weather_GetInterpolationValue(g_fcasGameData);
}

void Weather_SetAirTableEntry(WeatherAirData *air, int32_t index, const WeatherSample *samples, int32_t count);

void Weather_SetAirTable(int32_t index, const WeatherSample *samples, int32_t count) {
    if (g_weatherAir)
        Weather_SetAirTableEntry(g_weatherAir, index, samples, count);
}
#endif

#endif
