#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include <mathf.h>

#if defined(SHENMUE_S1_SHC)
static struct WeatherScheduleOverrides {
    int32_t active, allowed;
    float cloud, rain, snow;
} g_scheduleOverrides = SHEN_ZERO;
#define g_activeWeatherOverrides g_scheduleOverrides.active
#define g_allowWeatherOverrideValues g_scheduleOverrides.allowed
#define g_overrideCloudIntensity g_scheduleOverrides.cloud
#define g_overrideRainIntensity g_scheduleOverrides.rain
#define g_overrideSnowIntensity g_scheduleOverrides.snow
#else
int32_t g_activeWeatherOverrides = 0;
int32_t g_allowWeatherOverrideValues = 0;
float g_overrideCloudIntensity = 0.0f, g_overrideRainIntensity = 0.0f, g_overrideSnowIntensity = 0.0f;
#endif

void Weather_ResetScheduleOverrides() {
    g_activeWeatherOverrides = 0;
    g_allowWeatherOverrideValues = 1;
#if defined(SHENMUE_S1_SHC)
    g_overrideCloudIntensity = 0.0f;
    g_overrideRainIntensity = 0.0f;
    g_overrideSnowIntensity = 0.0f;
#else
    g_overrideSnowIntensity = 0.0f;
    g_overrideCloudIntensity = 0.0f;
    g_overrideRainIntensity = 0.0f;
#endif
}

#if defined(SHENMUE_S1_SHC)
void Weather_AllowScheduleOverrides(int32_t allow) {
    g_allowWeatherOverrideValues = allow;
}
#endif

float Weather_ReadScheduleCloudIntensity(SHEN_CONST WeatherDateSchedule *schedule) {
    float value;
    if ((g_activeWeatherOverrides & kWeatherOverrideCloud) && g_allowWeatherOverrideValues)
        return g_overrideCloudIntensity;
    value = schedule->cloud->intensity;
    if (SHEN_FABS(value) < 1.1920929e-07f)
        value = 0.0f;
    return value;
}

float Weather_ReadScheduleRainIntensity(SHEN_CONST WeatherDateSchedule *schedule) {
    float value;
    if ((g_activeWeatherOverrides & kWeatherOverrideRain) && g_allowWeatherOverrideValues)
        return g_overrideRainIntensity;
    value = schedule->rain->intensity;
    if (SHEN_FABS(value) < 1.1920929e-07f)
        value = 0.0f;
    return value;
}

float Weather_ReadScheduleSnowIntensity(SHEN_CONST WeatherDateSchedule *schedule) {
    if ((g_activeWeatherOverrides & kWeatherOverrideSnow) && g_allowWeatherOverrideValues)
        return g_overrideSnowIntensity;
    return schedule->snow->intensity;
}

float Weather_ReadScheduleForecastIntensity(SHEN_CONST WeatherDateSchedule *schedule) {
    float value;
    schedule = (SHEN_CONST WeatherDateSchedule *)schedule->forecast;
    value = ((WeatherScheduleCursor *)schedule)->intensity;
    if (SHEN_FABS(value) < 1.1920929e-07f)
        value = 0.0f;
    return value;
}

void Weather_SetScheduleOverride(int32_t channel, int32_t enabled, float value) {
    if (value > 1.0f)
        value = 1.0f;
    if (value < 0.0f)
        value = 0.0f;

    switch (channel) {
    case 0:
        if (enabled) {
            g_activeWeatherOverrides |= kWeatherOverrideCloud;
            g_overrideCloudIntensity = value;
        } else {
            g_activeWeatherOverrides &= ~kWeatherOverrideCloud;
            g_overrideCloudIntensity = 0.0f;
        }
        break;
    case 1:
        if (enabled) {
            g_activeWeatherOverrides |= kWeatherOverrideRain;
            g_overrideRainIntensity = value;
        } else {
            g_activeWeatherOverrides &= ~kWeatherOverrideRain;
            g_overrideRainIntensity = 0.0f;
        }
        break;
    case 2:
        if (enabled) {
            g_activeWeatherOverrides |= kWeatherOverrideSnow;
            g_overrideSnowIntensity = value;
        } else {
            g_activeWeatherOverrides &= ~kWeatherOverrideSnow;
            g_overrideSnowIntensity = 0.0f;
        }
        break;
    }
}

uint32_t Weather_GetForecastForDate(int32_t year, int32_t month, int32_t day) {
    const uint32_t *records = ((const uint32_t *)(g_forecastNode));
    int32_t count = g_forecastCount;
    int32_t index;
    uint32_t date;
    year -= 86;
    if (year >= 0) {
        date = (year << 26) | (month << 21) | (day << 16);
        for (index = 0; index < count; ++index, ++records) {
            if ((*records & 0xbfff0000U) == date)
                return *records & 0xffU;
        }
    }
    return 0;
}

#endif
