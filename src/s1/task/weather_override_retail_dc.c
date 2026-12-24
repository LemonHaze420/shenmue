#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/time_dc.h"

void WEXE_InterpolateWeatherOverride(int32_t channel) {
    WeatherOverrideInterpolation *entry;
    int32_t mask;
    switch (channel) {
    case 0:
        entry = &g_cloudOverrideInterpolation;
        mask = kWeatherOverrideCloud;
        break;
    case 1:
        entry = &g_rainOverrideInterpolation;
        mask = kWeatherOverrideRain;
        break;
    case 2:
        entry = &g_snowOverrideInterpolation;
        mask = kWeatherOverrideSnow;
        break;
    case 3:
        g_rainOverrideInterpolation.stepsRemain = ((int32_t)(((uint32_t)(g_rainOverrideInterpolation.stepsRemain)) - 1U));
        g_snowOverrideInterpolation.stepsRemain = ((int32_t)(((uint32_t)(g_snowOverrideInterpolation.stepsRemain)) - 1U));
        if (g_rainOverrideInterpolation.stepsRemain < 1) {
            g_rainOverrideInterpolation.stepsRemain = 0;
            g_snowOverrideInterpolation.stepsRemain = 0;
            g_snowOverrideInterpolation.curr = g_snowOverrideInterpolation.target;
            g_rainOverrideInterpolation.curr = g_rainOverrideInterpolation.target;
            if (g_pendingWeatherClearOverrides & kWeatherOverrideDual) {
                g_pendingWeatherClearOverrides &= ~kWeatherOverrideDual;
                g_pendingWeatherOverrides &= ~kWeatherOverrideDual;
                Weather_SetScheduleOverride(1, 0, 0.0f);
                Weather_SetScheduleOverride(2, 0, 0.0f);
                return;
            }
        } else {
            g_rainOverrideInterpolation.curr += g_rainOverrideInterpolation.step;
            g_snowOverrideInterpolation.curr += g_snowOverrideInterpolation.step;
        }
        Weather_SetScheduleOverride(1, 1, g_rainOverrideInterpolation.curr);
        Weather_SetScheduleOverride(2, 1, g_snowOverrideInterpolation.curr);
        return;
    default:
        return;
    }
    entry->stepsRemain = ((int32_t)(((uint32_t)(entry->stepsRemain)) - 1U));
    if (entry->stepsRemain < 1) {
        entry->stepsRemain = 0;
        entry->curr = entry->target;
        if (g_pendingWeatherClearOverrides & mask) {
            g_pendingWeatherClearOverrides &= ~mask;
            g_pendingWeatherOverrides &= ~mask;
            Weather_SetScheduleOverride(channel, 0, 0.0f);
            return;
        }
    } else {
        entry->curr += entry->step;
    }
    Weather_SetScheduleOverride(channel, 1, entry->curr);
}

void WEXE_SetInterpolatedWeatherOverride(int32_t weatherType, int32_t allowOverrides, int32_t stepsRemain, float targetIntensity) {
    int32_t futureMinutes;
    int32_t pending;
    float rainTarget;
    float snowTarget;
    float rainStep;
    float snowStep;
    float steps;
    GameDateTime now;
    shenGetCurrentDateTime(&now);
    Weather_ReadScheduleDateTime(g_weatherDateSchedule, now.year, now.month, now.day, now.hours, now.minutes);
    if (targetIntensity < 0.0f)
        targetIntensity = 0.0f;
    else if (targetIntensity > 1.0f)
        targetIntensity = 1.0f;
    futureMinutes = stepsRemain / 120 + 1;
    steps = ((float)(stepsRemain));
    pending = g_pendingWeatherOverrides;
    switch (weatherType) {
    case 0:
        g_pendingWeatherOverrides |= kWeatherOverrideCloud;
        g_cloudOverrideInterpolation.stepsRemain = stepsRemain;
        g_cloudOverrideInterpolation.curr = Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule);
        if (allowOverrides) {
            g_pendingWeatherClearOverrides |= kWeatherOverrideCloud;
            g_allowWeatherOverrideValues = 0;
            Weather_ReadScheduleDateTime(g_weatherDateSchedule, now.year, now.month, now.day, now.hours, now.minutes + futureMinutes);
            targetIntensity = Weather_ReadScheduleCloudIntensity(g_weatherDateSchedule);
            g_allowWeatherOverrideValues = 1;
        } else {
            g_pendingWeatherClearOverrides &= ~kWeatherOverrideCloud;
        }
        g_cloudOverrideInterpolation.target = targetIntensity;
        g_cloudOverrideInterpolation.step = stepsRemain ? (g_cloudOverrideInterpolation.target - g_cloudOverrideInterpolation.curr) / steps : 0.0f;
        WEXE_InterpolateWeatherOverride(0);
        Weather_ApplyWeatherEntry(g_cloudGameData, g_cloudOverrideInterpolation.curr, 0);
        break;
    case 1:
        if (pending & kWeatherOverrideDual)
            break;
        g_pendingWeatherOverrides |= kWeatherOverrideRain;
        g_rainOverrideInterpolation.stepsRemain = stepsRemain;
        g_rainOverrideInterpolation.curr = Weather_ReadScheduleRainIntensity(g_weatherDateSchedule);
        if (allowOverrides) {
            g_pendingWeatherClearOverrides |= kWeatherOverrideRain;
            g_allowWeatherOverrideValues = 0;
            Weather_ReadScheduleDateTime(g_weatherDateSchedule, now.year, now.month, now.day, now.hours, now.minutes + futureMinutes);
            targetIntensity = Weather_ReadScheduleRainIntensity(g_weatherDateSchedule);
            g_allowWeatherOverrideValues = 1;
        } else {
            g_pendingWeatherClearOverrides &= ~kWeatherOverrideRain;
        }
        g_rainOverrideInterpolation.target = targetIntensity;
        g_rainOverrideInterpolation.step = stepsRemain ? (g_rainOverrideInterpolation.target - g_rainOverrideInterpolation.curr) / steps : 0.0f;
        WEXE_InterpolateWeatherOverride(1);
        WEXE_ApplyRainGameData(g_rainOverrideInterpolation.curr, 0);
        WEXE_ApplyWindGameData(g_rainOverrideInterpolation.curr, 0);
        break;
    case 2:
        if (pending & kWeatherOverrideDual)
            break;
        g_pendingWeatherOverrides |= kWeatherOverrideSnow;
        g_snowOverrideInterpolation.stepsRemain = stepsRemain;
        g_snowOverrideInterpolation.curr = Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule);
        if (allowOverrides) {
            g_pendingWeatherClearOverrides |= kWeatherOverrideSnow;
            g_allowWeatherOverrideValues = 0;
            Weather_ReadScheduleDateTime(g_weatherDateSchedule, now.year, now.month, now.day, now.hours, now.minutes + futureMinutes);
            targetIntensity = Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule);
            g_allowWeatherOverrideValues = 1;
        } else {
            g_pendingWeatherClearOverrides &= ~kWeatherOverrideSnow;
        }
        g_snowOverrideInterpolation.target = targetIntensity;
        g_snowOverrideInterpolation.step = stepsRemain ? (g_snowOverrideInterpolation.target - g_snowOverrideInterpolation.curr) / steps : 0.0f;
        WEXE_InterpolateWeatherOverride(2);
        WEXE_ApplySnowGameData(g_snowOverrideInterpolation.curr, 0);
        break;
    case 3:
        if (pending & kWeatherOverrideRain)
            break;
        if (pending & kWeatherOverrideSnow)
            break;
        g_pendingWeatherOverrides |= kWeatherOverrideDual;
        g_rainOverrideInterpolation.stepsRemain = stepsRemain;
        g_rainOverrideInterpolation.curr = Weather_ReadScheduleRainIntensity(g_weatherDateSchedule);
        g_snowOverrideInterpolation.stepsRemain = stepsRemain;
        g_snowOverrideInterpolation.curr = Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule);
        Weather_ReadScheduleDateTime(g_weatherDateSchedule, now.year, now.month, now.day, now.hours, now.minutes + futureMinutes);
        g_allowWeatherOverrideValues = 0;
        rainTarget = Weather_ReadScheduleRainIntensity(g_weatherDateSchedule);
        snowTarget = Weather_ReadScheduleSnowIntensity(g_weatherDateSchedule);
        g_allowWeatherOverrideValues = 1;
        if (allowOverrides) {
            g_pendingWeatherClearOverrides |= kWeatherOverrideDual;
            g_rainOverrideInterpolation.target = rainTarget;
            g_snowOverrideInterpolation.target = snowTarget;
        } else {
            g_pendingWeatherClearOverrides &= ~kWeatherOverrideDual;
            if (snowTarget > rainTarget)
                rainTarget = snowTarget;
            if (rainTarget > 0.0f && rainTarget < 0.29999998f)
                rainTarget = 0.7f;
            g_rainOverrideInterpolation.target = 0.0f;
            g_snowOverrideInterpolation.target = rainTarget;
        }
        if (stepsRemain) {
            rainStep = (g_rainOverrideInterpolation.target - g_rainOverrideInterpolation.curr) / steps;
            snowStep = (g_snowOverrideInterpolation.target - g_snowOverrideInterpolation.curr) / steps;
        } else {
            snowStep = 0.0f;
            rainStep = 0.0f;
        }
        g_rainOverrideInterpolation.step = rainStep;
        g_snowOverrideInterpolation.step = snowStep;
        WEXE_InterpolateWeatherOverride(3);
        WEXE_ApplyRainGameData(g_rainOverrideInterpolation.curr, 0);
        WEXE_ApplyWindGameData(g_rainOverrideInterpolation.curr, 0);
        WEXE_ApplySnowGameData(g_snowOverrideInterpolation.curr, 0);
        break;
    }
}

#endif
