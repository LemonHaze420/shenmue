#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/dlst_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/weather_utils_dc.h"

#if SHENMUE_IS_S1
uint32_t g_rainEffectOffset = 0, g_rainUpdateOffset = 0;
float g_rainParticleWidth = 0.0f, g_rainParticleHeight = 0.0f, g_snowParticleSize = 0.0f, g_rippleParticleSize = 0.0f;
Vector3 g_rainEffectVector0 = SHEN_ZERO, g_rainEffectVector1 = SHEN_ZERO, g_snowEffectVector0 = SHEN_ZERO, g_snowEffectVector1 = SHEN_ZERO;
uint32_t g_weatherColourRampValue = 0;
#endif

void WEXE_ApplyCloudGameData(float intensity, int32_t steps) {
    Weather_ApplyWeatherEntry(g_cloudGameData, intensity, steps);
}

void WEXE_ApplyFcasGameData(float intensity, int32_t steps) {
    Weather_ApplyWeatherEntry(g_fcasGameData, intensity, steps);
}

void EFFE_UpdateWeatherWindLinks() {
    WeatherWindData *wind;
    uint8_t *node;
    for (node = g_weatherWindLinks; node != (uint8_t *)0x0;
            node = (uint8_t *)DLST_GetNext(node)) {
        wind = DLST_GetValue(node);
        Weather_Wind_UpdateFromWDAT(wind);
    }
}

void EFFE_UpdateWeatherNodes() {
    ActiveWeatherNode *node;
    Weather_AdvanceInterpolation(g_activeRainEntry);
    Weather_AdvanceInterpolation(g_activeSnowEntry);
    Weather_AdvanceInterpolation(g_activeWindEntry);
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_UpdateWeatherOwner(DLST_GetValue(node));
}

void EFFE_ProcessWeather(float intensity) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_InitializeRainSystems(DLST_GetValue(node), intensity);
}

void EFFE_FreeRainRenderData() {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_FreeRainSystems(DLST_GetValue(node));
}

void Weather_SetForcedRainValue(float intensity) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherRainCount(weather, intensity);
    }
#if SHENMUE_IS_S1
    Weather_ResetInterpolation(g_activeRainEntry, intensity);
#else
    Weather_ApplyWeatherEntry(g_activeRainEntry, intensity, -1);
#endif
}

void WEXE_ApplyRainGameData(float intensity, int32_t steps) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_ApplyWeatherRainIntensity(weather, intensity, steps);
    }
    Weather_ApplyWeatherEntry(g_activeRainEntry, intensity, steps);
}

void SetRainEffectOffset(uint32_t colour) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherRainSeed(weather, colour);
    }
    g_rainEffectOffset = colour;
}

void EFFE_SetRainParticleSize(float width, float height) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_SetWeatherRainDimensions(DLST_GetValue(node), width, height);
    g_rainParticleWidth = width;
    g_rainParticleHeight = height;
}

void EFFE_SetRainEffectVectors(const Vector3 *velocity, const Vector3 *range) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherRainVectors(weather, velocity, range);
    }
    g_rainEffectVector0.x = velocity->x;
    g_rainEffectVector0.y = velocity->y;
    g_rainEffectVector0.z = velocity->z;
    g_rainEffectVector1.x = range->x;
    g_rainEffectVector1.y = range->y;
    g_rainEffectVector1.z = range->z;
}

void EFFE_InitializeSnowWeatherSystems(float intensity) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_InitializeSnowSystems(DLST_GetValue(node), intensity);
}

void EFFE_FreeSnowRenderData() {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_FreeSnowSystems(DLST_GetValue(node));
}

void Weather_SetForcedSnowValue(float intensity) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherSnowCount(weather, intensity);
    }
#if SHENMUE_IS_S1
    Weather_ResetInterpolation(g_activeSnowEntry, intensity);
#else
    Weather_ApplyWeatherEntry(g_activeSnowEntry, intensity, -1);
#endif
}

void WEXE_ApplySnowGameData(float intensity, int32_t steps) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_ApplyWeatherSnowIntensity(weather, intensity, steps);
    }
    Weather_ApplyWeatherEntry(g_activeSnowEntry, intensity, steps);
}

void Weather_UpdateRainOffset(uint32_t colour) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherSnowSeed(weather, colour);
    }
    g_rainUpdateOffset = colour;
}

void EFFE_SetSnowSize(float size) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherSnowSize(weather, size);
    }
    g_snowParticleSize = size;
}

void EFFE_SetSnowVectors(const Vector3 *velocity, const Vector3 *range) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherSnowVectors(weather, velocity, range);
    }
    g_snowEffectVector0.x = velocity->x;
    g_snowEffectVector0.y = velocity->y;
    g_snowEffectVector0.z = velocity->z;
    g_snowEffectVector1.x = range->x;
    g_snowEffectVector1.y = range->y;
    g_snowEffectVector1.z = range->z;
}

void Weather_TickPerSystemValues(float intensity) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_InitializeRippleSystems(DLST_GetValue(node), intensity);
}

void EFFE_FreeRippleRenderData() {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_FreeRippleSystems(DLST_GetValue(node));
}

void WEXE_ApplyWindGameData(float intensity, int32_t steps) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_ApplyWeatherRippleIntensity(weather, intensity, steps);
    }
    Weather_ApplyWeatherEntry(g_activeWindEntry, intensity, steps);
}

void Weather_UpdateColourRamp(uint32_t colour) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherRippleColour(weather, colour);
    }
    g_weatherColourRampValue = colour;
}

void EFFE_SetRippleParticleSize(float size) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherRippleSize(weather, size);
    }
    g_rippleParticleSize = size;
}

void EFFE_DetachWeatherWindData() {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_DetachWeatherWind(DLST_GetValue(node), g_weatherWindData);
}

#if SHENMUE_IS_S1
void EFFE_DetachWeather(WeatherFixc *weather) {
    void *node = DLST_FindValue(g_activeWeatherNodes, weather);
    if (node) {
        if (g_activeWeatherNodes == node)
            g_activeWeatherNodes = DLST_GetNext(node);
        DLST_Unlink(node);
        DLST_Destroy(node);
    }
    EFFE_DetachWeatherWind(weather, g_weatherWindData);
}
#else
void EFFE_DetachWeather(WeatherFixc *weather) {
    ActiveWeatherNode *link = g_activeWeatherNodes;
    while (link && link->weather != weather)
        link = link->next;
    if (link) {
        if (link->previous)
            link->previous->next = link->next;
        else
            g_activeWeatherNodes = link->next;
        if (link->next)
            link->next->previous = link->previous;
        HLib_FreeTaskDataDefault(((TaskData *)(link)));
    }
    EFFE_DetachWeatherWind(weather, g_weatherWindData);
}
#endif

#endif
