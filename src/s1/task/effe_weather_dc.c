#include "shenmue_dc.h"
#include "s1/task/wexe_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_weather_dc.h"
#include "s1/task/effe_owner_dc.h"
#include <string.h>
#include <mathf.h>

#if SHENMUE_IS_DEMO
WeatherDataEntry *g_cloudGameData = nullptr;
WeatherDataEntry *g_fcasGameData = nullptr;
WeatherDataEntry *g_activeRainEntry = nullptr;
WeatherDataEntry *g_activeSnowEntry = nullptr;
WeatherDataEntry *g_activeWindEntry = nullptr;
WeatherNodeData *g_weatherNodeHead = nullptr;
int32_t g_effePauseState = 0;
#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float NodeGetRainCount(WeatherNodeData *node);
void NodeSetRainDamping(WeatherNodeData *node, float damping);
float NodeGetRainDamping(WeatherNodeData *node);
float NodeGetSnowCount(WeatherNodeData *node);
void NodeSetSnowDamping(WeatherNodeData *node, float damping);
float NodeGetSnowDamping(WeatherNodeData *node);
float NodeGetRippleCount(WeatherNodeData *node);
#else
void EFFE_SetRainCallbacksEnabled(WeatherNodeData *node, int32_t enabled) {
    if (node != (WeatherNodeData *)0x0) {
        if (enabled != 0) {
            (node->rain).flags = (node->rain).flags & 0xefffffff;
        }
        else {
            (node->rain).flags = (node->rain).flags | 0x10000000;
        }
    }
}

void EFFE_SetRainCountMode(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled)
            node->rain.flags |= 1U;
        else
            node->rain.flags &= ~1U;
    }
}

void EFFE_SetSnowCallbacksEnabled(WeatherNodeData *node, int32_t enabled) {
    if (node)
        node->snow.flags = enabled ? node->snow.flags & ~kWeatherCallbacksSuppressed : node->snow.flags | kWeatherCallbacksSuppressed;
}

void EFFE_SetSnowCountMode(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled)
            node->snow.flags |= 1U;
        else
            node->snow.flags &= ~1U;
    }
}

void EFFE_SetRippleCallbacksEnabled(WeatherNodeData *node, int32_t enabled) {
    if (node)
        node->ripple.flags = enabled ? node->ripple.flags & ~kWeatherCallbacksSuppressed : node->ripple.flags | kWeatherCallbacksSuppressed;
}

void EFFE_SetPaused(int32_t paused) {
    WeatherNodeData *node;
    g_effePauseState = paused ? 1 : 0;
    for (node = g_weatherNodeHead; node; node = node->next) {
        const int32_t enabled = paused ? 0 : 1;
        EFFE_SetRainCallbacksEnabled(node, enabled);
        EFFE_SetSnowCallbacksEnabled(node, enabled);
        EFFE_SetRippleCallbacksEnabled(node, enabled);
    }
}

#if SHENMUE_IS_S1

void EFFE_UpdateWeatherDrawBits(int32_t enabled) {
    WeatherNodeData *node;
    for (node = g_weatherNodeHead; node; node = node->next) {
        node->rain.flags = enabled ? node->rain.flags | 0x80000000U : node->rain.flags & 0x7fffffffU;
        node->snow.flags = enabled ? node->snow.flags | 0x80000000U : node->snow.flags & 0x7fffffffU;
        node->ripple.flags = enabled ? node->ripple.flags | 0x80000000U : node->ripple.flags & 0x7fffffffU;
    }
}
#endif
#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float WeatherCameraExtent(float depth, int32_t fieldOfView);
WeatherNodeData *AllocateCameraVolume(const Vector3 *center, float extent, float volumeFactor, float depth);
void InitializeCameraRipplePool(WeatherNodeData *node, float intensity);
void SetCameraVolumeDepth(WeatherNodeData *node, float depth);
void FreeCameraVolume(WeatherNodeData *node);
void FreeClippedCameraVolume(WeatherNodeData *node);

void EFFE_InitializeCameraRipple(WeatherCaraData *camera, float intensity) {
    Vector3 center;
    float extent;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    extent = WeatherCameraExtent(4.0f, camera->fieldOfView);
    if (!camera->windSystem)
        camera->windSystem = AllocateCameraVolume(&center, extent, 1.0f, extent);
    InitializeCameraRipplePool(camera->windSystem, intensity);
    SetCameraVolumeDepth(camera->windSystem, 4.0f);
}

void EFFE_FreeCaraRipple(WeatherCaraData *camera) {
    EFFE_FreeRipplePool(camera->windSystem);
    camera->windSystem = nullptr;
}

void ReleaseCaraRipple(WeatherCaraData *camera) {
    FreeCameraVolume(camera->windSystem);
}

#endif

int32_t CaraHasRain(WeatherCaraData *cara) {
    return NodeHasRain(cara->rainPrimary);
}

void CaraSetRainCount(WeatherCaraData *cara, float intensity) {
    SetRainCount(cara->rainPrimary, intensity);
    SetRainCount(cara->rainSecondary, intensity);
}

void CaraApplyRainIntensity(WeatherCaraData *cara, float intensity, int32_t steps) {
    ApplyRainIntensity(cara->rainPrimary, intensity, steps);
    ApplyRainIntensity(cara->rainSecondary, intensity, steps);
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float CaraGetRainCount(WeatherCaraData *cara) {
    return NodeGetRainCount(cara->rainPrimary);
}
#endif

void CaraSetRainSeed(WeatherCaraData *cara, uint32_t seed) {
    NodeSetRainSeed(cara->rainPrimary, seed);
    NodeSetRainSeed(cara->rainSecondary, seed);
}

void CaraSetRainVectors(WeatherCaraData *cara, const Vector3 *velocity, const Vector3 *range) {
    NodeSetRainVectors(cara->rainPrimary, velocity, range);
    NodeSetRainVectors(cara->rainSecondary, velocity, range);
}

void CaraSetRainDimensions(WeatherCaraData *cara, float width, float height) {
    NodeSetRainDimensions(cara->rainPrimary, width, height);
    NodeSetRainDimensions(cara->rainSecondary, width, (height * 0.17f) / 0.152f);
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void CaraSetRainDamping(WeatherCaraData *cara, float damping) {
    NodeSetRainDamping(cara->rainPrimary, damping);
    NodeSetRainDamping(cara->rainSecondary, damping);
}

float CaraGetRainDamping(WeatherCaraData *cara) {
    return NodeGetRainDamping(cara->rainPrimary);
}
#endif

int32_t CaraHasSnow(WeatherCaraData *cara) {
    return NodeHasSnow(cara->snowPrimary);
}

void CaraSetSnowCount(WeatherCaraData *cara, float intensity) {
    SetSphereSnowCount(cara->snowPrimary, intensity);
    SetSphereSnowCount(cara->snowSecondary, intensity);
}

void CaraApplySnowIntensity(WeatherCaraData *cara, float intensity, int32_t steps) {
    ApplySphereSnowIntensity(cara->snowPrimary, intensity, steps);
    ApplySphereSnowIntensity(cara->snowSecondary, intensity, steps);
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float CaraGetSnowCount(WeatherCaraData *cara) {
    return NodeGetSnowCount(cara->snowPrimary);
}
#endif

void CaraSetSnowSeed(WeatherCaraData *cara, uint32_t seed) {
    NodeSetSnowSeed(cara->snowPrimary, seed);
    NodeSetSnowSeed(cara->snowSecondary, seed);
}

void CaraSetSnowVectors(WeatherCaraData *cara, const Vector3 *velocity, const Vector3 *range) {
    NodeSetSnowVectors(cara->snowPrimary, velocity, range);
    NodeSetSnowVectors(cara->snowSecondary, velocity, range);
}

void CaraSetSnowSize(WeatherCaraData *cara, float size) {
    NodeSetSnowSize(cara->snowPrimary, size);
    NodeSetSnowSize(cara->snowSecondary, size);
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void CaraSetSnowDamping(WeatherCaraData *cara, float damping) {
    NodeSetSnowDamping(cara->snowPrimary, damping);
    NodeSetSnowDamping(cara->snowSecondary, damping);
}

float CaraGetSnowDamping(WeatherCaraData *cara) {
    return NodeGetSnowDamping(cara->snowPrimary);
}
#endif

int32_t CaraHasRipple(WeatherCaraData *cara) {
    return NodeHasRipple(cara->windSystem);
}

void CaraSetRippleCount(WeatherCaraData *cara, float intensity) {
    NodeSetRippleCount(cara->windSystem, intensity);
}

void CaraApplyRippleIntensity(WeatherCaraData *cara, float intensity, int32_t steps) {
    NodeApplyRippleIntensity(cara->windSystem, intensity, steps);
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float CaraGetRippleCount(WeatherCaraData *cara) {
    return NodeGetRippleCount(cara->windSystem);
}
#endif

void CaraSetRippleColour(WeatherCaraData *cara, uint32_t colour) {
    EFFE_SetRippleColour(cara->windSystem, colour);
}

void CaraSetRippleSize(WeatherCaraData *cara, float size) {
    NodeSetRippleSize(cara->windSystem, size);
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
static void ReleaseClippedCameraRipples(WeatherCaraData *camera) {
    FreeClippedCameraVolume(camera->windSystem);
}

static void ReleaseClippedCameraRain(WeatherCaraData *camera) {
    FreeClippedCameraVolume(camera->rainPrimary);
    FreeClippedCameraVolume(camera->rainSecondary);
}

static void ReleaseClippedCameraSnow(WeatherCaraData *camera) {
    EFFE_FreeWeatherNode(camera->snowPrimary);
    EFFE_FreeWeatherNode(camera->snowSecondary);
}

void EFFE_FreeWeatherCara(WeatherCaraData *camera) {
    ReleaseClippedCameraRain(camera);
    ReleaseClippedCameraSnow(camera);
    ReleaseClippedCameraRipples(camera);
    HLib_FreeTaskDataDefault(((TaskData *)(camera)));
}
#endif

void EFFE_InitializeRainSystems(WeatherFixc *weather, float intensity) {
    switch (weather->type) {
    case 0:
        EFFE_InitializeCameraRain(weather->data, intensity);
        break;
    case 1:
        EFFE_InitializeClippedCameraRain(weather->data, intensity);
        break;
#if SHENMUE_IS_DEMO
    case 3:
        EFFE_InitializePrismRain(weather->data, intensity);
        break;
#endif
    case 6:
        EFFE_InitializeVolumeRain(weather->data, intensity);
        break;
    case 2:
#if SHENMUE_IS_S1
    case 3:
#endif
    case 4:
    case 5:
        break;
    }
}

void EFFE_FreeRainSystems(WeatherFixc *weather) {
    switch (weather->type) {
    case 0:
    case 1:
        EFFE_FreeCaraRain(weather->data);
        break;
#if SHENMUE_IS_DEMO
    case 2:
        break;
    case 3:
#endif
    case 6:
        EFFE_FreeRainPool(weather->data);
        break;
#if SHENMUE_IS_S1
    case 2:
    case 3:
#endif
    case 4:
    case 5:
        break;
    }
}

#endif
