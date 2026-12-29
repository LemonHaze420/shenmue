#pragma once

#include "common/math_dc.h"

struct WeatherState {
    int32_t available;
    int32_t readDateTime;
    Task *executeTask;
    WeatherDateSchedule *dateSchedule;
    int32_t lastYear, lastMonth, lastDay, lastHour, lastMinute;
    WeatherAirData *air;
    int32_t fogEnabled, cloudEnabled, lightingEnabled;
    WeatherDataEntry *cloudGameData;
    WeatherDataEntry *fcasGameData;
    WeatherWindData *windData;
    WeatherWindLink *windLinks;
    ActiveWeatherNode *activeWeatherNodes;
    WeatherDataEntry *activeRainEntry;
    uint32_t rainEffectOffset;
    float rainParticleWidth, rainParticleHeight;
    Vector3 rainEffectVector0, rainEffectVector1;
    WeatherDataEntry *activeSnowEntry;
    uint32_t rainUpdateOffset;
    float snowParticleSize;
    Vector3 snowEffectVector0, snowEffectVector1;
    WeatherDataEntry *activeWindEntry;
    uint32_t colourRampValue;
    float rippleParticleSize;
};
typedef char WeatherStateLayoutCheck[(sizeof(struct WeatherState) == 0xa0) ? 1 : -1];
extern struct WeatherState g_weatherState;

#define g_isWeatherSystemAvailable g_weatherState.available
#define g_shouldReadWeatherForDateTime g_weatherState.readDateTime
#define g_weatherExecuteTask g_weatherState.executeTask
#define g_weatherDateSchedule g_weatherState.dateSchedule
#define g_weatherLastYear g_weatherState.lastYear
#define g_weatherLastMonth g_weatherState.lastMonth
#define g_weatherLastDay g_weatherState.lastDay
#define g_weatherLastHour g_weatherState.lastHour
#define g_weatherLastMinute g_weatherState.lastMinute
#define g_weatherAir g_weatherState.air
#define g_weatherFogEnabled g_weatherState.fogEnabled
#define g_weatherCloudEnabled g_weatherState.cloudEnabled
#define g_weatherLightingEnabled g_weatherState.lightingEnabled
#define g_cloudGameData g_weatherState.cloudGameData
#define g_fcasGameData g_weatherState.fcasGameData
#define g_weatherWindData g_weatherState.windData
#define g_weatherWindLinks g_weatherState.windLinks
#define g_activeWeatherNodes g_weatherState.activeWeatherNodes
#define g_activeRainEntry g_weatherState.activeRainEntry
#define g_rainEffectOffset g_weatherState.rainEffectOffset
#define g_rainParticleWidth g_weatherState.rainParticleWidth
#define g_rainParticleHeight g_weatherState.rainParticleHeight
#define g_rainEffectVector0 g_weatherState.rainEffectVector0
#define g_rainEffectVector1 g_weatherState.rainEffectVector1
#define g_activeSnowEntry g_weatherState.activeSnowEntry
#define g_rainUpdateOffset g_weatherState.rainUpdateOffset
#define g_snowParticleSize g_weatherState.snowParticleSize
#define g_snowEffectVector0 g_weatherState.snowEffectVector0
#define g_snowEffectVector1 g_weatherState.snowEffectVector1
#define g_activeWindEntry g_weatherState.activeWindEntry
#define g_weatherColourRampValue g_weatherState.colourRampValue
#define g_rippleParticleSize g_weatherState.rippleParticleSize
