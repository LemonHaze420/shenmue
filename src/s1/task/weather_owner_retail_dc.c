#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/effe_weather_dc.h"
#include "s1/task/weather_utils_dc.h"

int32_t g_shouldReadWeatherForDateTime = 0;
Task *g_weatherExecuteTask = nullptr;
int32_t g_weatherLastYear = 0, g_weatherLastMonth = 0, g_weatherLastDay = 0, g_weatherLastHour = 0, g_weatherLastMinute = 0;
WeatherAirData *g_weatherAir = nullptr;
int32_t g_weatherFogEnabled = 0, g_weatherCloudEnabled = 0, g_weatherLightingEnabled = 0;
WeatherFixc *g_tmpWeatherData = nullptr;
int32_t g_effeWeatherFlag = 0;
uint32_t g_weatherInstructionFlags = 0;
int32_t g_weatherBudgetEnabled = 0;
int32_t g_pendingWeatherOverrides = 0, g_pendingWeatherClearOverrides = 0;
WeatherOverrideInterpolation g_cloudOverrideInterpolation = SHEN_ZERO, g_rainOverrideInterpolation = SHEN_ZERO, g_snowOverrideInterpolation = SHEN_ZERO;
Vector3 g_weatherEffectScratch = SHEN_ZERO;
float g_weatherPublishedAmbient = 0.0f, g_weatherPublishedIntensity = 0.0f;
float g_rainSpawnScale = 0.0f, g_rainVisualBlend = 0.0f;

void Weather_ResetInterpolatedOverrides() {
    g_pendingWeatherOverrides = 0;
    g_pendingWeatherClearOverrides = 0;
    g_cloudOverrideInterpolation.stepsRemain = 0;
    g_cloudOverrideInterpolation.target = 0.0f;
    g_rainOverrideInterpolation.stepsRemain = 0;
    g_rainOverrideInterpolation.target = 0.0f;
    g_snowOverrideInterpolation.stepsRemain = 0;
    g_snowOverrideInterpolation.target = 0.0f;
    g_cloudOverrideInterpolation.curr = g_cloudOverrideInterpolation.target;
    g_cloudOverrideInterpolation.step = g_cloudOverrideInterpolation.target;
    g_rainOverrideInterpolation.curr = g_rainOverrideInterpolation.target;
    g_rainOverrideInterpolation.step = g_rainOverrideInterpolation.target;
    g_snowOverrideInterpolation.curr = g_snowOverrideInterpolation.target;
    g_snowOverrideInterpolation.step = g_snowOverrideInterpolation.target;
}

void EFFE_RestoreTemporaryWeather() {
    EFFE_RestoreWeather(g_tmpWeatherData);
    g_effeWeatherFlag = 1;
    EFFE_ProcessWeather(1.5f);
    EFFE_InitializeSnowWeatherSystems(1.15f);
    Weather_TickPerSystemValues(0.95f);
}

void EFFE_Init() {
    uint32_t index;
    g_rainSpawnScale = 0.049999997f;
    g_rainVisualBlend = 1.0f;
    EFFE_InitializeWeatherCamera(2.5f, 4.0f, 4.0f, 0.29999998f);
    Weather_ResetScheduleOverrides();
    Weather_ResetInterpolatedOverrides();
    g_weatherPublishedIntensity = 0.0f;
    g_weatherPublishedAmbient = g_weatherPublishedIntensity;
    EFFE_InitializeWeatherTables();
    g_isWeatherSystemAvailable = 0;
    g_shouldReadWeatherForDateTime = 1;
    g_weatherExecuteTask = HLib_EnqueueTaskWithoutParameter(EFFE_UpdateWeatherTask, 13, 8);
    g_weatherDateSchedule = Weather_CreateDateSchedule(86);
    g_weatherLastMinute = 0;
    g_weatherLastHour = 0;
    g_weatherLastDay = 0;
    g_weatherLastMonth = 0;
    g_weatherLastYear = 0;
    g_weatherAir = nullptr;
    g_weatherFogEnabled = 1;
    g_weatherCloudEnabled = 1;
    g_weatherLightingEnabled = 1;
    g_cloudGameData = Weather_AllocateInterpolation();
    g_fcasGameData = Weather_AllocateInterpolation();
    g_weatherWindData = nullptr;
    g_weatherWindLinks = nullptr;
    g_activeWeatherNodes = nullptr;
    g_activeRainEntry = Weather_AllocateInterpolation();
    g_rainEffectOffset = 0x15b7b9bbU;
    g_rainParticleWidth = 0.0034999999f;
    g_rainParticleHeight = 0.14999999f;
    g_rainEffectVector0.x = 0.0f;
    g_rainEffectVector0.y = -0.27999997f;
    g_rainEffectVector0.z = 0.0f;
    g_rainEffectVector1.x = 0.0f;
    g_rainEffectVector1.y = 0.0f;
    g_rainEffectVector1.z = 0.0f;
    g_activeSnowEntry = Weather_AllocateInterpolation();
    g_rainUpdateOffset = 0xe8cdc8d1U;
    g_snowParticleSize = 0.08f;
    g_snowEffectVector0.x = 0.0f;
    g_snowEffectVector0.y = -0.095f;
    g_snowEffectVector0.z = 0.0f;
    g_snowEffectVector1.x = 0.012999999f;
    g_snowEffectVector1.y = 0.02f;
    g_snowEffectVector1.z = 0.012999999f;
    g_activeWindEntry = Weather_AllocateInterpolation();
    g_weatherColourRampValue = 0xa0ffffffU;
    g_rippleParticleSize = 0.14999999f;
    g_weatherInstructionFlags = 0x1fff;
    for (index = 0; index < 2; ++index) {
        WeatherClipSet *set = &g_weatherClipSets[index];
        set->enabled = 0;
        set->count = 0;
        set->records = nullptr;
    }
    WIND_InitializeSakuraWindState();
    if (!g_weatherWindData)
        g_weatherWindData = EFFE_AllocateWind();
    g_tmpWeatherData = nullptr;
    g_effeWeatherFlag = 0;
    EFFE_EnsureTemporaryWeather();
    EFFE_DetachTemporaryWeather();
}

void EFFE_FreeWeatherFixc(WeatherFixc *weather);

void EFFE_ReleaseTemporaryWeather() {
    if (g_tmpWeatherData) {
        EFFE_DetachWeather(g_tmpWeatherData);
        EFFE_FreeWeatherFixc(g_tmpWeatherData);
        g_tmpWeatherData = nullptr;
        g_effeWeatherFlag = 0;
    }
}

void EFFE_EnsureTemporaryWeather() {
    if (!g_tmpWeatherData) {
        if (g_effeWeatherFlag)
            return;
        g_tmpWeatherData = EFFE_AllocateWeatherCara(0x38e3);
    } else if (g_effeWeatherFlag) {
        return;
    }
    EFFE_RestoreTemporaryWeather();
}

void EFFE_DetachTemporaryWeather() {
    if (g_tmpWeatherData && g_effeWeatherFlag) {
        EFFE_DetachWeather(g_tmpWeatherData);
        g_effeWeatherFlag = 0;
    }
}

#endif
