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

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float Weather_GetInterpolationValue(WeatherDataEntry *entry);

float NodeGetRainCount(WeatherNodeData *node) {
    if (!node || !node->rain.pool.records)
        return 0.0f;
    return Weather_GetInterpolationValue(node->rain.pool.fade);
}
#endif

void SetRainCount(WeatherNodeData *node, float intensity) {
    int32_t count;
    if (!node || !node->rain.pool.records)
        return;
    count = ((int32_t)(((float)(node->rain.pool.capacity)) * intensity));
    node->rain.fallHeight = node->u.bounds.maximumY - node->u.bounds.minimumY;
    Weather_ResetInterpolation(node->rain.pool.fade, ((float)(count)));
    EFFE_SetRainCountMode(node, 1);
}

void ApplyRainIntensity(WeatherNodeData *node, float intensity, int32_t steps) {
    int32_t target;
    if (!node || !node->rain.pool.records)
        return;
    target = ((int32_t)(-(((float)(node->rain.pool.capacity)) * intensity / (node->u.bounds.maximumY - node->u.bounds.minimumY) * node->rain.velocity.y)));
    node->rain.fallHeight = -node->rain.velocity.y;
    Weather_ApplyWeatherEntry(node->rain.pool.fade, ((float)(target)), steps);
    EFFE_SetRainCountMode(node, 0);
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float NodeGetSnowCount(WeatherNodeData *node) {
    if (!node || !node->snow.pool.records)
        return 0.0f;
    return Weather_GetInterpolationValue(node->snow.pool.fade);
}
#endif

void SetSnowCount(WeatherNodeData *node, float intensity) {
    int32_t count;
    if (!node || !node->snow.pool.records)
        return;
    count = ((int32_t)(((float)(node->snow.pool.capacity)) * intensity));
    node->snow.fallHeight = node->u.bounds.maximumY - node->u.bounds.minimumY;
    Weather_ResetInterpolation(node->snow.pool.fade, ((float)(count)));
    EFFE_SetSnowCountMode(node, 1);
}

void ApplySnowIntensity(WeatherNodeData *node, float intensity, int32_t steps) {
    int32_t target;
    if (!node || !node->snow.pool.records)
        return;
    target = ((int32_t)(-(((float)(node->snow.pool.capacity)) * intensity / (node->u.bounds.maximumY - node->u.bounds.minimumY) * node->snow.velocity.y)));
    node->snow.fallHeight = -node->snow.velocity.y;
    Weather_ApplyWeatherEntry(node->snow.pool.fade, ((float)(target)), steps);
    EFFE_SetSnowCountMode(node, 0);
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float NodeGetRippleCount(WeatherNodeData *node) {
    if (!node || !node->ripple.pool.records)
        return 0.0f;
    return Weather_GetInterpolationValue(node->ripple.pool.fade);
}
#endif

void SetSphereSnowCount(WeatherNodeData *node, float intensity) {
    if (node)
        Weather_ResetInterpolation(node->snow.pool.fade, ((WeatherSnowSphere *)(node))->density * intensity);
}

void ApplySphereSnowIntensity(WeatherNodeData *node, float intensity, int32_t steps) {
    if (node)
        Weather_ApplyWeatherEntry(node->snow.pool.fade, ((WeatherSnowSphere *)(node))->density * intensity, steps);
}

int32_t NodeHasRain(WeatherNodeData *node) {
    if (!node)
        return 0;
    return node->rain.flags;
}

void NodeSetRainSeed(WeatherNodeData *node, uint32_t seed) {
    if (node)
        node->rain.colour = seed;
}

void NodeSetRainVectors(WeatherNodeData *node, const Vector3 *velocity, const Vector3 *range) {
    if (node) {
        node->rain.velocity = *velocity;
        node->rain.velocityRange = *range;
    }
}

void NodeSetRainDimensions(WeatherNodeData *node, float width, float height) {
    if (node) {
        node->rain.width = width;
        node->rain.height = height;
    }
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void NodeSetRainDamping(WeatherNodeData *node, float damping) {
    node->rain.damping = damping;
}

float NodeGetRainDamping(WeatherNodeData *node) {
    return node->rain.damping;
}
#endif

int32_t NodeHasSnow(WeatherNodeData *node) {
    if (!node)
        return 0;
    return node->snow.flags;
}

void NodeSetSnowSeed(WeatherNodeData *node, uint32_t seed) {
    if (node)
        node->snow.colour = seed;
}

void NodeSetSnowVectors(WeatherNodeData *node, const Vector3 *velocity, const Vector3 *range) {
    if (node) {
        node->snow.velocity = *velocity;
        node->snow.velocityRange = *range;
    }
}

void NodeSetSnowSize(WeatherNodeData *node, float size) {
    if (node)
        node->snow.size = size;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void NodeSetSnowDamping(WeatherNodeData *node, float damping) {
    node->snow.damping = damping;
}

float NodeGetSnowDamping(WeatherNodeData *node) {
    return node->snow.damping;
}
#endif

int32_t NodeHasRipple(WeatherNodeData *node) {
    if (!node)
        return 0;
    return node->ripple.flags;
}

void NodeSetRippleCount(WeatherNodeData *node, float intensity) {
    if (node && node->ripple.pool.records) {
        const int32_t count = ((int32_t)(((float)(node->ripple.pool.capacity)) * intensity));
        Weather_ResetInterpolation(node->ripple.pool.fade, ((float)(count)));
    }
}

void NodeApplyRippleIntensity(WeatherNodeData *node, float intensity, int32_t steps) {
    if (node && node->ripple.pool.records) {
        const int32_t count = ((int32_t)(((float)(node->ripple.pool.capacity)) * intensity));
        Weather_ApplyWeatherEntry(node->ripple.pool.fade, ((float)(count)), steps);
    }
}

void EFFE_NoOp_0(void) {
}

void NodeSetRippleSize(WeatherNodeData *node, float size) {
    if (node)
        node->ripple.size = size;
}

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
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
    node->rain.colour = kWeatherRainPresets[0].colour;
    node->rain.width = kWeatherRainPresets[0].width;
    node->rain.height = kWeatherRainPresets[0].height;
    NodeSetRainVectors(node, &kWeatherRainPresets[0].velocity, &kWeatherRainPresets[0].velocityRange);
    SetRainCount(node, 0.0f);
    node->rain.damping = kWeatherRainPresets[0].damping;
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
#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float WeatherCameraExtent(float depth, int32_t fieldOfView);
WeatherNodeData *AllocateCameraVolume(const Vector3 *center, float extent, float volumeFactor, float depth);
WeatherNodeData *AllocateClippedCameraVolume(const Vector3 *center, float extent, float volumeFactor, float depth);
void SetCameraVolumeDepth(WeatherNodeData *node, float depth);

void InitializeCameraRainPool(WeatherNodeData *node, float intensity);
void InitializeClippedCameraRainPool(WeatherNodeData *node, float intensity);

void EFFE_InitializeCameraRain(WeatherCaraData *camera, float intensity) {
    Vector3 center;
    float extent;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    extent = WeatherCameraExtent(2.8f, camera->fieldOfView);
    if (!camera->rainPrimary)
        camera->rainPrimary = AllocateCameraVolume(&center, extent, extent, extent);
    InitializeCameraRainPool(camera->rainPrimary, intensity);
    SetCameraVolumeDepth(camera->rainPrimary, 2.8f);
    extent = WeatherCameraExtent(6.0f, camera->fieldOfView);
    if (!camera->rainSecondary)
        camera->rainSecondary = AllocateCameraVolume(&center, extent, extent, extent);
    InitializeCameraRainPool(camera->rainSecondary, intensity * 0.47265625f);
    SetCameraVolumeDepth(camera->rainSecondary, 6.0f);
}

void EFFE_InitializeClippedCameraRain(WeatherCaraData *camera, float intensity) {
    Vector3 center;
    float extent;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    extent = WeatherCameraExtent(2.8f, camera->fieldOfView);
    if (!camera->rainPrimary)
        camera->rainPrimary = AllocateClippedCameraVolume(&center, extent, extent, extent);
    InitializeClippedCameraRainPool(camera->rainPrimary, intensity);
    SetCameraVolumeDepth(camera->rainPrimary, 2.8f);
    extent = WeatherCameraExtent(6.0f, camera->fieldOfView);
    if (!camera->rainSecondary)
        camera->rainSecondary = AllocateClippedCameraVolume(&center, extent, extent, extent);
    InitializeClippedCameraRainPool(camera->rainSecondary, intensity * 0.47265625f);
    SetCameraVolumeDepth(camera->rainSecondary, 6.0f);
}

void EFFE_InitializeCameraRipple(WeatherCaraData *camera, float intensity);
void InitializeVolumeRipplePool(WeatherNodeData *node, float intensity);
void InitializeClippedCameraRipplePool(WeatherNodeData *node, float intensity);

void EFFE_InitializeClippedCameraRipple(WeatherCaraData *camera, float intensity) {
    Vector3 center;
    float extent;
    center.x = center.y = center.z = 0.0f;
    extent = WeatherCameraExtent(4.0f, camera->fieldOfView);
    if (!camera->windSystem)
        camera->windSystem = AllocateClippedCameraVolume(&center, extent, 1.0f, extent);
    InitializeClippedCameraRipplePool(camera->windSystem, intensity);
    SetCameraVolumeDepth(camera->windSystem, 4.0f);
}
#else
void EFFE_InitializeCameraRain(WeatherCaraData *camera, float intensity) {
    InitializeCameraRain(camera, intensity, false);
}

void EFFE_InitializeClippedCameraRain(WeatherCaraData *camera, float intensity) {
    InitializeCameraRain(camera, intensity, true);
}

#if SHENMUE_IS_DEMO
void EFFE_InitializePrismRain(WeatherNodeData *node, float intensity) {
    InitializeRainPool(node, intensity, EFFE_SpawnPrismRain);
}
#endif

void EFFE_InitializeVolumeRain(WeatherNodeData *node, float intensity) {
    InitializeRainPool(node, intensity, EFFE_SpawnVolumeRain);
}
#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void EFFE_InitializeSnowSystems(WeatherFixc *weather, float intensity) {
    switch (weather->type) {
    case 0:
        EFFE_InitializeCameraSnow(weather->data, intensity);
        break;
    case 1:
        EFFE_InitializeClippedCameraSnow(weather->data, intensity);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        InitializeVolumeSnowPool(weather->data, intensity);
        break;
    }
}
#endif

void EFFE_FreeSnowSystems(WeatherFixc *weather) {
    switch (weather->type) {
    case 0:
    case 1:
        EFFE_FreeCaraSnow(weather->data);
        break;
#if SHENMUE_IS_DEMO
    case 2:
        break;
    case 3:
#endif
    case 6:
        EFFE_FreeSnowPool(weather->data);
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

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void EFFE_InitializeRippleSystems(WeatherFixc *weather, float intensity) {
    switch (weather->type) {
    case 0:
        EFFE_InitializeCameraRipple(weather->data, intensity);
        break;
    case 1:
        EFFE_InitializeClippedCameraRipple(weather->data, intensity);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case 6:
        InitializeVolumeRipplePool(weather->data, intensity);
        break;
    }
}
#endif

void EFFE_FreeRippleSystems(WeatherFixc *weather) {
    switch (weather->type) {
    case 0:
    case 1:
        EFFE_FreeCaraRipple(weather->data);
        break;
    case 2:
#if SHENMUE_IS_DEMO
        break;
    case 3:
        EFFE_FreeRipplePool(weather->data);
        break;
#else
    case 3:
#endif
    case 4:
        break;
    case 6:
        EFFE_FreeRipplePool(weather->data);
        break;
    }
}

void EFFE_SetWeatherRainClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (weather->type == 1)
        EFFE_SetCaraRainClip(weather->data, c0, c1, c2, c3, minimumY, maximumY);
}

#if SHENMUE_IS_S1
void EFFE_SetWeatherRainSecondaryClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (weather->type == 1)
        EFFE_SetCaraRainSecondaryClip(weather->data, c0, c1, c2, c3, minimumY, maximumY);
}
#endif

void EFFE_SetWeatherSnowClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (weather->type == 1)
        EFFE_SetCaraSnowClip(weather->data, c0, c1, c2, c3, minimumY, maximumY);
}

#if SHENMUE_IS_S1
void EFFE_SetWeatherSnowSecondaryClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (weather->type == 1)
        EFFE_SetCaraSnowSecondaryClip(weather->data, c0, c1, c2, c3, minimumY, maximumY);
}
#endif

void EFFE_SetWeatherWindClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (weather->type == 1)
        EFFE_SetCaraWindClip(weather->data, c0, c1, c2, c3, minimumY, maximumY);
}

#if SHENMUE_IS_S1
void EFFE_SetWeatherWindSecondaryClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (weather->type == 1)
        EFFE_SetCaraWindSecondaryClip(weather->data, c0, c1, c2, c3, minimumY, maximumY);
}
#endif

#endif
