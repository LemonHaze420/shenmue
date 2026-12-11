#include "shenmue_dc.h"
#include "s1/task/weather_utils_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_weather_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/texture_loader_dc.h"
#include <string.h>

void EFFE_SpawnCameraRain(WeatherSnowParticle *, WeatherNodeData *);
void EFFE_SpawnClippedCameraRain(WeatherSnowParticle *, WeatherNodeData *);
void EFFE_SpawnVolumeRain(WeatherSnowParticle *, WeatherNodeData *);
void EFFE_SpawnPrismRain(WeatherSnowParticle *, WeatherNodeData *);

static void InitializeRainPool(WeatherNodeData *node, float intensity, void (*spawn)(WeatherSnowParticle *, WeatherNodeData *)) {
    int32_t index;
    WeatherSnowParticle *particles;
    if (!node || node->rain.pool.records)
        return;
    if (intensity > g_weatherNearRange)
        intensity = g_weatherNearRange;
    node->rain.pool.capacity = ((int32_t)(node->volume * intensity));
    if (!node->rain.pool.capacity)
        return;
    if (node->rain.pool.capacity > 1100)
        node->rain.pool.capacity = 1100;
    node->rain.pool.records = HLib_AllocHeapMemBlock(node->rain.pool.capacity * sizeof(WeatherSnowParticle), SHEN_NAME4('R', 'I', 'N', 'P'));
    node->rain.pool.activeCount = 0;
    node->rain.pool.renderCount = 0;
    node->rain.pool.fade = Weather_AllocateInterpolation();
    node->rain.pool.availableCount = 0;
    node->rain.colour = 0x15b7b9bbU;
#if SHENMUE_IS_S1
    node->rain.width = 0.0034999999f;
    node->rain.height = 0.14999999f;
    node->rain.velocity.x = 0.0f;
    node->rain.velocity.y = -0.27999997f;
    node->rain.velocity.z = 0.0f;
#else
    node->rain.width = 0.005087f;
    node->rain.height = 0.235279f;
    node->rain.velocity.x = 0.0f;
    node->rain.velocity.y = -0.16999999f;
    node->rain.velocity.z = 0.0f;
#endif
    node->rain.velocityRange.x = 0.0f;
    node->rain.velocityRange.y = 0.0f;
    node->rain.velocityRange.z = 0.0f;
    node->rain.fallHeight = node->u.bounds.maximumY - node->u.bounds.minimumY;
    Weather_ApplyWeatherEntry(node->rain.pool.fade, 0.0f, -1);
    node->rain.damping = 0.06f;
    node->rain.material.flags = 0x82000002U;
    node->rain.material.isp = 0x8a800000U;
    node->rain.material.tsp = 0x949000c0U;
    node->rain.material.texture = 0;
    node->rain.flags = 0xc2000000U;
    particles = ((WeatherSnowParticle *)(node->rain.pool.records));
    for (index = 0; index < node->rain.pool.capacity; ++index) {
        particles[index].flags = 0x40000000U;
        particles[index].update = spawn;
        particles[index].position.x = 0.0f;
        particles[index].position.y = 0.0f;
        particles[index].position.z = 0.0f;
        particles[index].velocity.x = 0.0f;
        particles[index].velocity.y = 0.0f;
        particles[index].velocity.z = 0.0f;
    }
}

static void InitializeCameraRain(WeatherCaraData *camera, float intensity, bool clipped) {
    int32_t index;
    const Vector3 center = SHEN_ZERO;
    const float depths[2] = {2.8f, 6.0f};
    WeatherNodeData **layers[2];
    layers[0] = &camera->rainPrimary;
    layers[1] = &camera->rainSecondary;
    for (index = 0; index < 2; ++index) {
        const float extent = (depths[index] * TanFixed(camera->fieldOfView / 2)) * 2.0f;
        if (!*layers[index])
            *layers[index] = EFFE_AllocateCameraVolume(&center, extent, extent, clipped);
        InitializeRainPool(*layers[index], index ? intensity * 0.47265625f : intensity, clipped ? EFFE_SpawnClippedCameraRain : EFFE_SpawnCameraRain);
        (*layers[index])->u.bounds.dimensionX = depths[index];
    }
}

WeatherNodeData *EFFE_AllocateCameraVolume(const Vector3 *center, float extent, float volumeFactor, bool clipped) {
    float half;
    const size_t bytes = clipped ? sizeof(WeatherClippedVolume) : 0x170;
    WeatherNodeData *const node = ((WeatherNodeData *)(HLib_AllocHeapMemBlock(bytes, SHEN_NAME4('G', 'B', 'L', 'S'))));
#if SHENMUE_IS_DEMO
    if (!node)
        return nullptr;
#endif
    memset(node, 0, bytes);
#if SHENMUE_IS_S1
    if (clipped) {
        node->u.bounds.dimensionZ = -100000.0f;
        ((WeatherClippedVolume *)(node))->secondaryClip.maximumY = -100000.0f;
    }
#endif
    node->volume = (extent * extent) * volumeFactor;
    half = extent / 2.0f;
    node->u.bounds.maximumX = center->x + half;
    node->u.bounds.minimumX = center->x - half;
    node->u.bounds.maximumY = center->y + half;
    node->u.bounds.minimumY = center->y - half;
    node->u.bounds.maximumZ = center->z + half;
    node->u.bounds.minimumZ = center->z - half;
    EFFE_LinkWeatherNode(node);
    return node;
}

#if SHENMUE_IS_DEMO
WeatherSnowPrism *EFFE_AllocateWeatherPrism(const Vector2 *corners, float minimumY, float maximumY) {
    WeatherSnowPrism *const prism = ((WeatherSnowPrism *)(HLib_AllocHeapMemBlock(sizeof(WeatherSnowPrism), WEATHER_FV4)));
    if (!prism)
        return nullptr;
    memset(prism, 0, 0x14c);
    EFFE_BuildPrismBounds(prism, corners, corners + 1, corners + 2, corners + 3, minimumY, maximumY);
    EFFE_LinkWeatherNode(&prism->node);
    return prism;
}
#endif

void EFFE_InitializeRainSystems(WeatherFixc *weather, float intensity) {
    if (weather->type == 0 || weather->type == 1)
        InitializeCameraRain(((WeatherCaraData *)(weather->data)), intensity, weather->type == 1);
#if SHENMUE_IS_DEMO
    else if (weather->type == 3 || weather->type == 6)
        InitializeRainPool(((WeatherNodeData *)(weather->data)), intensity, weather->type == 3 ? EFFE_SpawnPrismRain : EFFE_SpawnVolumeRain);
#else
    else if (weather->type == 6)
        InitializeRainPool(((WeatherNodeData *)(weather->data)), intensity, EFFE_SpawnVolumeRain);
#endif
}

#if SHENMUE_IS_S1
void EFFE_FreeRainSystems(WeatherFixc *weather) {
    switch (weather->type) {
    case 0:
    case 1:
        EFFE_FreeCaraRain(weather->data);
        break;
    case 6:
        EFFE_FreeRainPool(weather->data);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
}

void EFFE_SetWeatherRainClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (weather->type == 1)
        EFFE_SetCaraRainClip(weather->data, c0, c1, c2, c3, minimumY, maximumY);
}

void EFFE_SetWeatherRainSecondaryClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (weather->type == 1)
        EFFE_SetCaraRainSecondaryClip(weather->data, c0, c1, c2, c3, minimumY, maximumY);
}

void EFFE_SetWeatherSnowClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (weather->type == 1)
        EFFE_SetCaraSnowClip(weather->data, c0, c1, c2, c3, minimumY, maximumY);
}

void EFFE_SetWeatherSnowSecondaryClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (weather->type == 1)
        EFFE_SetCaraSnowSecondaryClip(weather->data, c0, c1, c2, c3, minimumY, maximumY);
}

void EFFE_FreeRippleSystems(WeatherFixc *weather) {
    switch (weather->type) {
    case 0:
    case 1:
        EFFE_FreeCaraRipple(weather->data);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 6:
        EFFE_FreeRipplePool(weather->data);
        break;
    }
}

void EFFE_SetWeatherWindClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (weather->type == 1)
        EFFE_SetCaraWindClip(weather->data, c0, c1, c2, c3, minimumY, maximumY);
}

void EFFE_SetWeatherWindSecondaryClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (weather->type == 1)
        EFFE_SetCaraWindSecondaryClip(weather->data, c0, c1, c2, c3, minimumY, maximumY);
}
#endif

#endif
