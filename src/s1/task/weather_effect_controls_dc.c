#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/dlst_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/weather_utils_dc.h"
#include "s1/task/effe_weather_dc.h"

#if SHENMUE_IS_S1
uint32_t g_rainEffectOffset = 0, g_rainUpdateOffset = 0;
float g_rainParticleWidth = 0.0f, g_rainParticleHeight = 0.0f, g_snowParticleSize = 0.0f, g_rippleParticleSize = 0.0f;
Vector3 g_rainEffectVector0 = SHEN_ZERO, g_rainEffectVector1 = SHEN_ZERO, g_snowEffectVector0 = SHEN_ZERO, g_snowEffectVector1 = SHEN_ZERO;
uint32_t g_weatherColourRampValue = 0;
#endif

void WEXE_ApplyCloudGameData(float intensity, int32_t steps) {
    Weather_ApplyWeatherEntry(g_cloudGameData, intensity, steps);
}

float WEXE_GetCloudIntensity() {
    return Weather_GetInterpolationValue(g_cloudGameData);
}

void WEXE_ApplyFcasGameData(float intensity, int32_t steps) {
    Weather_ApplyWeatherEntry(g_fcasGameData, intensity, steps);
}

float WEXE_GetFcasIntensity() {
    return Weather_GetInterpolationValue(g_fcasGameData);
}

void EFFE_UpdateWeatherWindLinks() {
    WeatherWindLink *node;
    for (node = g_weatherWindLinks; node; node = DLST_GetNext(node))
        Weather_Wind_UpdateFromWDAT(DLST_GetValue(node));
}

static int32_t IsWeatherActive(WeatherFixc *weather) {
    if (DLST_FindValue(g_activeWeatherNodes, weather))
        return 1;
    return 0;
}

void EFFE_RestoreWeather(WeatherFixc *weather) {
    void *added;
    void *head;
    if (IsWeatherActive(weather))
        return;
    added = DLST_Create(GetWeatherType(weather), weather);
    head = g_activeWeatherNodes;
    if (head)
        DLST_Link(DLST_GetTail(head), added);
    else
        g_activeWeatherNodes = ((ActiveWeatherNode *)(added));
    if (WeatherHasRain(weather)) {
        EFFE_SetWeatherRainCount(weather, Weather_GetInterpolationValue(g_activeRainEntry));
        if (IsWeatherEntryInterpolating(g_activeRainEntry))
            EFFE_ApplyWeatherRainIntensity(weather, Weather_GetInterpolationTarget(g_activeRainEntry), Weather_GetInterpolationStepsRemaining(g_activeRainEntry));
        EFFE_SetWeatherRainSeed(weather, g_rainEffectOffset);
        EFFE_SetWeatherRainDimensions(weather, g_rainParticleWidth, g_rainParticleHeight);
        EFFE_SetWeatherRainVectors(weather, &g_rainEffectVector0, &g_rainEffectVector1);
    }
    if (WeatherHasSnow(weather)) {
        EFFE_SetWeatherSnowCount(weather, Weather_GetInterpolationValue(g_activeSnowEntry));
        if (IsWeatherEntryInterpolating(g_activeSnowEntry))
            EFFE_ApplyWeatherSnowIntensity(weather, Weather_GetInterpolationTarget(g_activeSnowEntry), Weather_GetInterpolationStepsRemaining(g_activeSnowEntry));
        EFFE_SetWeatherSnowSeed(weather, g_rainUpdateOffset);
        EFFE_SetWeatherSnowSize(weather, g_snowParticleSize);
        EFFE_SetWeatherSnowVectors(weather, &g_snowEffectVector0, &g_snowEffectVector1);
    }
    if (WeatherHasRipple(weather)) {
        EFFE_SetWeatherRippleCount(weather, Weather_GetInterpolationValue(g_activeWindEntry));
        if (IsWeatherEntryInterpolating(g_activeWindEntry))
            EFFE_ApplyWeatherRippleIntensity(weather, Weather_GetInterpolationTarget(g_activeWindEntry), Weather_GetInterpolationStepsRemaining(g_activeWindEntry));
        EFFE_SetWeatherRippleColour(weather, g_weatherColourRampValue);
        EFFE_SetWeatherRippleSize(weather, g_rippleParticleSize);
    }
    if (g_weatherWindData)
        AttachWind(weather, g_weatherWindData);
}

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
    Weather_ResetInterpolation(g_activeRainEntry, intensity);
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

float WEXE_GetRainIntensity() {
    return Weather_GetInterpolationValue(g_activeRainEntry);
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
    Weather_ResetInterpolation(g_activeSnowEntry, intensity);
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

float WEXE_GetSnowIntensity() {
    return Weather_GetInterpolationValue(g_activeSnowEntry);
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

#if SHENMUE_IS_DEMO
void Weather_SetForcedWindValue(float intensity) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_SetWeatherRippleCount(DLST_GetValue(node), intensity);
    Weather_ResetInterpolation(g_activeWindEntry, intensity);
}
#endif

void WEXE_ApplyWindGameData(float intensity, int32_t steps) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_ApplyWeatherRippleIntensity(weather, intensity, steps);
    }
    Weather_ApplyWeatherEntry(g_activeWindEntry, intensity, steps);
}

float WEXE_GetWindIntensity() {
    return Weather_GetInterpolationValue(g_activeWindEntry);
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

#if SHENMUE_IS_DEMO
uint32_t Weather_GetColourRampValue() {
    return g_weatherColourRampValue;
}
#endif

void EFFE_SetRippleParticleSize(float size) {
    ActiveWeatherNode *node;
    WeatherFixc *weather;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node)) {
        weather = DLST_GetValue(node);
        EFFE_SetWeatherRippleSize(weather, size);
    }
    g_rippleParticleSize = size;
}

#if SHENMUE_IS_DEMO
void EFFE_AttachWeatherWindData() {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        AttachWind(DLST_GetValue(node), g_weatherWindData);
}
#endif

void EFFE_DetachWeatherWindData() {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        EFFE_DetachWeatherWind(DLST_GetValue(node), g_weatherWindData);
}

#endif
