#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/sdk_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/effe_tables_dc.h"
#include "s1/task/effe_weather_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/texture_loader_dc.h"

#include <string.h>

WeatherDateSchedule *g_weatherDateSchedule = nullptr;
int32_t g_isWeatherSystemAvailable = 0;
int32_t g_weatherLastYear = 0, g_weatherLastMonth = 0, g_weatherLastDay = 0, g_weatherLastHour = 0, g_weatherLastMinute = 0;
WeatherAirData *g_weatherAir = nullptr;
int32_t g_weatherFogEnabled = 0, g_weatherCloudEnabled = 0, g_weatherLightingEnabled = 0;
WeatherWindLink *g_weatherWindLinks = nullptr;
ActiveWeatherNode *g_activeWeatherNodes = nullptr;
WeatherFixc *g_tmpWeatherData = nullptr;
int32_t g_effeWeatherFlag = 0;
Task *g_effeTask = nullptr;
Task *g_weatherExecuteTask = nullptr;
WeatherCameraState *g_weatherCameraState = nullptr;
int32_t g_effectsTaskState = 0;
float g_weatherNearRange = 0.0f, g_weatherFarRange = 0.0f, g_weatherCameraHeight = 0.0f, g_weatherFrameStep = 0.0f;
uint32_t g_rainEffectOffset = 0, g_rainUpdateOffset = 0;
float g_rainParticleWidth = 0.0f, g_rainParticleHeight = 0.0f, g_snowParticleSize = 0.0f, g_rippleParticleSize = 0.0f;
Vector3 g_rainEffectVector0 = {0}, g_rainEffectVector1 = {0}, g_snowEffectVector0 = {0}, g_snowEffectVector1 = {0};
uint32_t g_weatherColourRampValue = 0;
WeatherTableDescriptor g_defaultWeatherTables[4] = SHEN_ZERO;
int32_t g_weatherDebugCameraArea = 0, g_weatherDebugMenuState = 0;
Vector3 g_weatherEffectScratch = SHEN_ZERO;

Task *EFFE_Init() {
    Vector3 velocity;
    Vector3 range;
    InitializeCachedTextureSurfaces();
    EFFE_InitializeWeatherCamera(1.25f, 2.0f, 2.0f, 0.29999998f);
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
    g_rainParticleWidth = 0.005087f;
    g_rainParticleHeight = 0.235279f;
    g_rainEffectVector0.x = 0.0f;
    g_rainEffectVector0.y = -0.16999999f;
    g_rainEffectVector0.z = 0.0f;
    g_rainEffectVector1.x = 0.0f;
    g_rainEffectVector1.y = 0.0f;
    g_rainEffectVector1.z = 0.0f;
    g_activeSnowEntry = Weather_AllocateInterpolation();
    g_rainUpdateOffset = 0xe8cdc8d1U;
    g_snowParticleSize = 0.16999999f;
    g_snowEffectVector0.x = 0.0f;
    g_snowEffectVector0.y = -0.144f;
    g_snowEffectVector0.z = 0.0f;
    g_snowEffectVector1.x = 0.03f;
    g_snowEffectVector1.y = 0.03f;
    g_snowEffectVector1.z = 0.03f;
    g_activeWindEntry = Weather_AllocateInterpolation();
    g_weatherColourRampValue = 0xa0ffffffU;
    g_rippleParticleSize = 0.19999999f;
    g_weatherEffectScratch.x = 0.0f;
    g_weatherEffectScratch.y = 0.0f;
    g_weatherEffectScratch.z = 0.0f;
    WIND_InitializeSakuraWindState();
    if (!g_weatherWindData)
        g_weatherWindData = EFFE_AllocateWind();
    g_weatherDebugCameraArea = 0;
    g_weatherDebugMenuState = 0;
    g_tmpWeatherData = EFFE_AllocateWeatherCara(0x38e3);
    EFFE_RestoreWeather(g_tmpWeatherData);
    g_effeWeatherFlag = 1;
    EFFE_InitializeSnowWeatherSystems(1.5f);
    EFFE_SetSnowSize(0.065f);
    velocity.x = 0.0f;
    velocity.y = -0.077f;
    velocity.z = 0.0f;
    range.x = 0.02f;
    range.y = 0.02f;
    range.z = 0.02f;
    EFFE_SetSnowVectors(&velocity, &range);
    return g_effeTask;
}

#endif
