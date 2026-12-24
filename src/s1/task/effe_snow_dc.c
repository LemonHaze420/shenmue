#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_weather_dc.h"
#include "s1/task/came_dc.h"
#include "s1/hlib_dc.h"
#include <string.h>

static const shen_name WEATHER_SPHR = SHEN_NAME4('S', 'P', 'H', 'R');
static const shen_name WEATHER_SNWP = SHEN_NAME4('S', 'N', 'W', 'P');

static float SnowSphereRadius(int32_t fieldOfView, float depth) {
    float radius = SinFixed(fieldOfView / 2) * depth;
    radius *= 5.0f;
    radius /= 4.0f;
    return radius * 1.1999999f;
}

static void SetSnowSphereRadius(WeatherSnowSphere *sphere, float radius, int32_t layer) {
    if (!sphere)
        return;
    sphere->radius = radius;
    sphere->radiusSquared = radius * radius;
#if SHENMUE_IS_S1
    if (layer == 0)
        sphere->node.volume = (sphere->radiusSquared * radius) * 8.482299f;
    else
        sphere->node.volume = (sphere->radiusSquared * radius) * 3.4557515f;
#else
    sphere->node.volume = (sphere->radiusSquared * radius) * 3.1415926f;
#endif
}

static WeatherSnowSphere *AllocateSnowSphere(const Vector3 *center, float radius, bool clipped, int32_t layer) {
    const size_t bytes = clipped ? sizeof(WeatherClippedSnowSphere) : sizeof(WeatherSnowSphere);
    WeatherSnowSphere *const sphere = ((WeatherSnowSphere *)(HLib_AllocHeapMemBlock(bytes, SHEN_NAME_VALUE(WEATHER_SPHR))));
#if SHENMUE_IS_S1
    memset(sphere, 0, clipped ? 0x224 : sizeof(WeatherSnowSphere));
    if (clipped) {
        WeatherClippedSnowSphere *const clippedSphere = ((WeatherClippedSnowSphere *)(sphere));
        clippedSphere->clips[0].maximumY = -100000.0f;
        clippedSphere->clips[1].maximumY = -100000.0f;
    }
#else
    if (!sphere)
        return nullptr;
    memset(sphere, 0, bytes);
#endif
    SetSnowSphereRadius(sphere, radius, layer);
    sphere->node.u.snowCenters.current = *center;
    EFFE_LinkWeatherNode(&sphere->node);
    return sphere;
}

static void InitializeSnowPool(WeatherNodeData *node, float intensity, bool sphere, bool clipped, bool volume) {
    void (*spawn)(WeatherSnowParticle *, WeatherNodeData *);
    if (!node || node->snow.pool.records)
        return;
    if (intensity > g_weatherFarRange)
        intensity = g_weatherFarRange;
    node->snow.pool.capacity = ((int32_t)(node->volume * intensity));
    if (!node->snow.pool.capacity)
        return;
    if (node->snow.pool.capacity > 3000)
        node->snow.pool.capacity = 3000;
    node->snow.pool.records = HLib_AllocHeapMemBlock(node->snow.pool.capacity * sizeof(WeatherSnowParticle), SHEN_NAME_VALUE(WEATHER_SNWP));
    node->snow.pool.activeCount = 0;
    node->snow.pool.renderCount = 0;
    node->snow.pool.fade = Weather_AllocateInterpolation();
    node->snow.pool.availableCount = 0;
    if (sphere) {
        WeatherSnowSphere *const bucket = ((WeatherSnowSphere *)(node));
        bucket->density = intensity;
        bucket->burstCount = 0;
    }
    node->snow.colour = 0xe8cdc8d1U;
#if SHENMUE_IS_S1
    node->snow.size = 0.08f;
    node->snow.velocity.x = 0.0f;
    node->snow.velocity.y = -0.095f;
    node->snow.velocity.z = 0.0f;
    node->snow.velocityRange.x = 0.012999999f;
    node->snow.velocityRange.y = 0.02f;
    node->snow.velocityRange.z = 0.012999999f;
#else
    node->snow.size = 0.16999999f;
    {
    struct Vector3 initialValue0 = {0};
    initialValue0.x = 0.0f;
    initialValue0.y = -0.144f;
    initialValue0.z = 0.0f;
    node->snow.velocity = initialValue0;
}
    {
const float range = 0.03f;
    {
    struct Vector3 initialValue1 = {0};
    initialValue1.x = range;
    initialValue1.y = range;
    initialValue1.z = range;
    node->snow.velocityRange = initialValue1;
}
#endif
    if (!sphere) {
        node->snow.fallHeight = node->u.bounds.maximumY - node->u.bounds.minimumY;
        node->snow.flags |= 1U;
    }
    Weather_ApplyWeatherEntry(node->snow.pool.fade, 0.0f, -1);
    node->snow.damping = 0.036999997f;
#if SHENMUE_IS_S1
    spawn = EFFE_SpawnVolumeSnow;
#else
    spawn = EFFE_SpawnPrismSnow;
#endif
    if (sphere)
        spawn = clipped ? EFFE_SpawnClippedSphereSnow : EFFE_SpawnSphereSnow;
    else if (volume)
        spawn = EFFE_SpawnVolumeSnow;
    EFFE_InitializeSnowMaterial(node, spawn);

#if SHENMUE_IS_S1
#else
}
#endif
}

static void InitializeCameraSnowLayer(WeatherNodeData **node, int32_t fieldOfView, float depth, float intensity, bool clipped, int32_t layer) {
    WeatherSnowSphere *sphere;
    const Vector3 center = SHEN_ZERO;
    const float radius = SnowSphereRadius(fieldOfView, depth);
    if (!(*node))
        (*node) = ((WeatherNodeData *)(AllocateSnowSphere(&center, radius, clipped, layer)));
    sphere = ((WeatherSnowSphere *)((*node)));
    InitializeSnowPool((*node), intensity, true, clipped, false);
    sphere->depth = depth;
    SetSnowSphereRadius(sphere, SnowSphereRadius(CAME_GetFieldOfView(), sphere->depth), layer);
#if SHENMUE_IS_S1
    (*node)->snow.pool.availableCount = 0;
#else
    (*node)->snow.pool.availableCount = ((int32_t)((*node)->volume * (*node)->snow.pool.fade->intensity));
#endif
    sphere->previousRadius = sphere->radius;
    sphere->previousRadiusSquared = sphere->radiusSquared;
}

void EFFE_InitializeSnowSystems(WeatherFixc *weather, float intensity) {
    if (weather->type == 0 || weather->type == 1) {
        bool clipped;
        WeatherCaraData *const camera = ((WeatherCaraData *)(weather->data));
        clipped = weather->type == 1;
        InitializeCameraSnowLayer(&(camera->snowPrimary), camera->fieldOfView, 2.8f, intensity, clipped, 0);
#if SHENMUE_IS_S1
        InitializeCameraSnowLayer(&(camera->snowSecondary), camera->fieldOfView, 7.7999997f, intensity, clipped, 1);
#else
        InitializeCameraSnowLayer(&(camera->snowSecondary), camera->fieldOfView, 8.0f, intensity, clipped, 1);
#endif
    } else if (weather->type == 6
#if SHENMUE_IS_DEMO
        || weather->type == 3
#endif
    ) {
        InitializeSnowPool(((WeatherNodeData *)(weather->data)), intensity, false, false, weather->type == 6);
    }
}

#endif
