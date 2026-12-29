#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "s1/task/effe_weather_dc.h"
#include "s1/task/came_dc.h"
#include "s1/initialization_dc.h"
#include "common/matrix_stack_dc.h"
#include <mathf.h>

#define EFFE_SIM_MATRIX(name) Matrix4x4_##name

#if SHENMUE_IS_DEMO
int32_t g_weatherBudgetEnabled = 0;
#endif
float g_weatherBudgetRemaining = 0.0f;
extern uint32_t g_previousTimerCount;

void EFFE_SpawnCameraRain(WeatherSnowParticle *, WeatherNodeData *);
void EFFE_SpawnClippedCameraRain(WeatherSnowParticle *, WeatherNodeData *);
void EFFE_SpawnPrismRain(WeatherSnowParticle *, WeatherNodeData *);
void EFFE_SpawnVolumeRain(WeatherSnowParticle *, WeatherNodeData *);

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "s1/dlst_dc.h"
#include "s1/task/effe_simulation_dc.h"

float WeatherCameraExtent(float depth, int32_t fieldOfView);
void SetCameraVolumeCenter(WeatherNodeData *node, const Vector3 *center, float extent);
void SetSnowSphereCenter(WeatherSnowSphere *sphere, const Vector3 *center);
void WIND_GetGustVector(WeatherWindData *wind, Vector3 *vector);
void EFFE_ResetVolumeRain(WeatherSnowParticle *particle);
void EFFE_ResetVolumeSnow(WeatherSnowParticle *particle);
float GetSnowSphereDepth(const WeatherSnowSphere *sphere);
float SnowSphereRadius(int32_t fieldOfView, float depth);

static void UpdateSnowDrift(WeatherNodeData *node, const Vector3 *forces);
static void ClampSnowBudget(WeatherNodeData *node, bool clipped, int32_t layer);
void EFFE_UpdateVolumeWeather(WeatherNodeData *node, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *forces);
void EFFE_UpdateCameraWeather(WeatherCaraData *camera, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *direction, const Vector3 *forces);
void EFFE_UpdateClippedCameraWeather(WeatherCaraData *camera, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *direction, const Vector3 *forces);

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
int32_t EFFE_GetSnowCountMode(const WeatherNodeData *node);
#else
int32_t EFFE_GetRainCountMode(const WeatherNodeData *node) {
    if (!node)
        return 0;
    return node->rain.flags & 1U;
}

int32_t EFFE_GetSnowCountMode(const WeatherNodeData *node) {
    if (!node)
        return 0;
    return node->snow.flags & 1U;
}
#endif

void CalculateCameraVolumeCenter(const WeatherNodeData *node, const Vector3 *eye, const Vector3 *direction, Vector3 *center) {
    center->x = SHEN_FMA(direction->x, node->u.bounds.dimensionX, eye->x);
    center->y = SHEN_FMA(direction->y, node->u.bounds.dimensionX, eye->y);
    center->z = SHEN_FMA(direction->z, node->u.bounds.dimensionX, eye->z);
}

void CalculateSnowSphereCenter(const Vector3 *eye, const Vector3 *direction, float depth, Vector3 *center) {
    center->x = SHEN_FMA(direction->x, depth, eye->x);
    center->y = SHEN_FMA(direction->y, depth, eye->y);
    center->z = SHEN_FMA(direction->z, depth, eye->z);
}

void UpdateSnowSphereReflection(WeatherNodeData *node, const Vector3 *center) {
    node->u.snowCenters.reflection.x = center->x + node->u.snowCenters.previous.x;
    node->u.snowCenters.reflection.y = center->y + node->u.snowCenters.previous.y;
    node->u.snowCenters.reflection.z = center->z + node->u.snowCenters.previous.z;
    node->u.snowCenters.previous = *center;
}
#endif

#if SHENMUE_IS_S1
#if !defined(SHENMUE_S1_SHC)
static float ClampWeatherZero(float value) {
    return SHEN_FABS(value) < kWeatherInterpolationEpsilon ? 0.0f : value;
}
#endif

#if defined(SHENMUE_S1_SHC)
static void UpdateClippedSnowParameters(WeatherNodeData *node, float intensity);
#else
static void UpdateClippedSnowParameters(WeatherNodeData *node, float intensity) {
    Vector3 *minimum;
    const WeatherSnowPreset *first = &(kWeatherSnowPresets[0]);
    const WeatherSnowPreset *second = &(kWeatherSnowPresets[1]);
    WeatherSnowGroup *snow = &(node->snow);
    snow->size = first->size;
    snow->velocity = first->velocity;
    snow->velocityRange = first->velocityRange;
    snow->damping = first->damping;
    if (!(intensity < 0.5f)) {
        const float amount = (intensity - 0.5f) * 2.0f;
        snow->size = SHEN_FMA(amount, second->size - first->size, first->size);
        snow->velocity.x = SHEN_FMA(amount, second->velocity.x - first->velocity.x, first->velocity.x);
        snow->velocity.y = SHEN_FMA(amount, second->velocity.y - first->velocity.y, first->velocity.y);
        snow->velocity.z = SHEN_FMA(amount, second->velocity.z - first->velocity.z, first->velocity.z);
        snow->velocityRange.x = SHEN_FMA(amount, second->velocityRange.x - first->velocityRange.x, first->velocityRange.x);
        snow->velocityRange.y = SHEN_FMA(amount, second->velocityRange.y - first->velocityRange.y, first->velocityRange.y);
        snow->velocityRange.z = SHEN_FMA(amount, second->velocityRange.z - first->velocityRange.z, first->velocityRange.z);
        snow->damping = SHEN_FMA(amount, second->damping - first->damping, first->damping);
    }
    minimum = &(((WeatherClippedSnowSphere *)(node))->velocityMinimum);
    minimum->x = snow->velocity.x - snow->velocityRange.x * 0.5f;
    minimum->y = snow->velocity.y - snow->velocityRange.y * 0.5f;
    minimum->z = snow->velocity.z - snow->velocityRange.z * 0.5f;
}

static void UpdateClippedRainParameters(WeatherNodeData *node, float intensity, int32_t layer) {
    const WeatherRainPreset *first = &(kWeatherRainPresets[1]);
    const WeatherRainPreset *second = &(kWeatherRainPresets[0]);
    WeatherRainGroup *rain = &(node->rain);
    rain->width = first->width;
    rain->height = first->height;
    rain->velocity = first->velocity;
    if (!(intensity < 0.5f)) {
        const float amount = (intensity - 0.5f) * 2.0f;
        rain->width = SHEN_FMA(amount, second->width - first->width, first->width);
        rain->height = SHEN_FMA(amount, second->height - first->height, first->height);
        rain->velocity.x = SHEN_FMA(amount, second->velocity.x - first->velocity.x, first->velocity.x);
        rain->velocity.y = SHEN_FMA(amount, second->velocity.y - first->velocity.y, first->velocity.y);
        rain->velocity.z = SHEN_FMA(amount, second->velocity.z - first->velocity.z, first->velocity.z);
    }
    if (layer == 1) {
        rain->width *= 1.5f;
        rain->height *= 2.0f;
    }
}

static void UpdateClippedRippleParameters(float intensity);
#endif
#endif

static int32_t *ParticleBudgetCount(WeatherParticlePool *pool) {
#if SHENMUE_IS_S1
    return &pool->renderCount;
#else
    return &pool->availableCount;
#endif
}

static void PublishRenderCount(WeatherParticlePool *pool) {
    pool->renderCount = pool->activeCount || pool->availableCount ? pool->capacity : 0;
}

static void ClampAvailableCount(WeatherParticlePool *pool, int32_t count) {
    pool->availableCount = count >= pool->capacity ? pool->capacity - 1 : count;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void ReduceCameraSnow(WeatherNodeData *node) {
    WeatherSnowParticle *particle = (WeatherSnowParticle *)node->snow.pool.records;
    while (node->snow.pool.availableCount < node->snow.pool.activeCount) {
        if (particle->update == EFFE_UpdateSphereSnow) {
            particle->flags = 0x40000000U;
            particle->update = EFFE_SpawnSphereSnow;
            --node->snow.pool.activeCount;
        }
        ++particle;
    }
}

void UpdateCameraSnow(WeatherNodeData *node, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *forces, int32_t layer) {
    if (!node)
        return;
    UpdateSnowSphereReflection(node, &node->u.snowCenters.current);
    if (!node->snow.pool.records)
        return;
    UpdateSnowDrift(node, forces);
    Weather_AdvanceInterpolation(node->snow.pool.fade);
    node->snow.pool.availableCount = (int32_t)(node->volume * Weather_GetInterpolationValue(node->snow.pool.fade));
    if (node->snow.pool.availableCount >= node->snow.pool.capacity)
        node->snow.pool.availableCount = node->snow.pool.capacity - 1;
    ClampSnowBudget(node, false, layer);
    ReduceCameraSnow(node);
    if (!node->snow.pool.activeCount && !node->snow.pool.availableCount)
        node->snow.pool.renderCount = 0;
    else
        node->snow.pool.renderCount = node->snow.pool.capacity;
}

void ReduceClippedCameraSnow(WeatherNodeData *node) {
    WeatherSnowParticle *particle = (WeatherSnowParticle *)node->snow.pool.records;
    while (node->snow.pool.availableCount < node->snow.pool.activeCount) {
        if (particle->update == EFFE_UpdateClippedSphereSnow) {
            particle->flags = 0x40000000U;
            particle->update = EFFE_SpawnClippedSphereSnow;
            --node->snow.pool.activeCount;
        }
        ++particle;
    }
}

void UpdateClippedCameraSnow(WeatherNodeData *node, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *forces, int32_t layer) {
    if (!node)
        return;
    UpdateSnowSphereReflection(node, &node->u.snowCenters.current);
    if (!node->snow.pool.records)
        return;
    {
        float intensity;
        Weather_AdvanceInterpolation(node->snow.pool.fade);
        intensity = WEXE_GetSnowIntensity();
        if (intensity > 1.0f)
            intensity = 1.0f;
        UpdateClippedSnowParameters(node, intensity);
    }
    UpdateSnowDrift(node, forces);
    node->snow.pool.availableCount = (int32_t)(node->volume * Weather_GetInterpolationValue(node->snow.pool.fade));
    if (node->snow.pool.availableCount >= node->snow.pool.capacity)
        node->snow.pool.availableCount = node->snow.pool.capacity - 1;
    ClampSnowBudget(node, true, layer);
    ReduceClippedCameraSnow(node);
    if (!node->snow.pool.activeCount && !node->snow.pool.availableCount)
        node->snow.pool.renderCount = 0;
    else
        node->snow.pool.renderCount = node->snow.pool.capacity;
}
#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#define CLAMP_WEATHER_ZERO(value) \
    do { \
        if (SHEN_FABS(value) < 1.1920929e-07f) \
            (value) = 0.0f; \
    } while (0)

static void UpdateSnowDrift(WeatherNodeData *node, const Vector3 *forces) {
    register float x;
    register float z;
    if (!node)
        return;
    x = node->snow.cameraPush.x;
    z = node->snow.cameraPush.z;
    CLAMP_WEATHER_ZERO(x);
    CLAMP_WEATHER_ZERO(z);
    x -= x * node->snow.damping;
    z -= z * node->snow.damping;
    node->snow.cameraPush.x = SHEN_FMA(2.0f, forces->x, x);
    node->snow.cameraPush.z = SHEN_FMA(2.0f, forces->z, z);
}

void UpdateRainDrift(WeatherNodeData *node, const Vector3 *forces) {
    register float x;
    register float z;
    float damping;
    float dragX;
    float dragZ;
    float pushX;
    float pushZ;
    if (!node)
        return;
    x = node->rain.frameVelocity.x;
    z = node->rain.frameVelocity.z;
    damping = node->rain.damping;
    CLAMP_WEATHER_ZERO(x);
    CLAMP_WEATHER_ZERO(z);
    CLAMP_WEATHER_ZERO(damping);
    dragX = x * damping;
    CLAMP_WEATHER_ZERO(dragX);
    x -= dragX;
    CLAMP_WEATHER_ZERO(x);
    dragZ = z * damping;
    CLAMP_WEATHER_ZERO(dragZ);
    z -= dragZ;
    CLAMP_WEATHER_ZERO(z);
    pushX = forces->x * 2.0f;
    CLAMP_WEATHER_ZERO(pushX);
    pushZ = forces->z * 2.0f;
    CLAMP_WEATHER_ZERO(pushZ);
    x += pushX;
    z += pushZ;
    CLAMP_WEATHER_ZERO(x);
    CLAMP_WEATHER_ZERO(z);
    node->rain.frameVelocity.x = x;
    node->rain.frameVelocity.z = z;
}

#undef CLAMP_WEATHER_ZERO
#else
static void UpdateSnowDrift(WeatherNodeData *node, const Vector3 *forces) {
#if SHENMUE_IS_S1
    node->snow.cameraPush.x = ClampWeatherZero(node->snow.cameraPush.x);
    node->snow.cameraPush.z = ClampWeatherZero(node->snow.cameraPush.z);
#endif
    node->snow.cameraPush.x -= node->snow.cameraPush.x * node->snow.damping;
    node->snow.cameraPush.z -= node->snow.cameraPush.z * node->snow.damping;
    node->snow.cameraPush.x = SHEN_FMA(2.0f, forces->x, node->snow.cameraPush.x);
    node->snow.cameraPush.z = SHEN_FMA(2.0f, forces->z, node->snow.cameraPush.z);
}

static void UpdateRainDrift(WeatherNodeData *node, const Vector3 *forces) {
#if SHENMUE_IS_S1
    float pushX;
    float pushZ;
    float x = ClampWeatherZero(node->rain.frameVelocity.x);
    float z = ClampWeatherZero(node->rain.frameVelocity.z);
    const float damping = ClampWeatherZero(node->rain.damping);
    x = ClampWeatherZero(x - ClampWeatherZero(x * damping));
    z = ClampWeatherZero(z - ClampWeatherZero(z * damping));
    pushX = ClampWeatherZero(forces->x * 2.0f);
    pushZ = ClampWeatherZero(forces->z * 2.0f);
    node->rain.frameVelocity.x = ClampWeatherZero(x + pushX);
    node->rain.frameVelocity.z = ClampWeatherZero(z + pushZ);
#else
    node->rain.frameVelocity.x -= node->rain.frameVelocity.x * node->rain.damping;
    node->rain.frameVelocity.z -= node->rain.frameVelocity.z * node->rain.damping;
    node->rain.frameVelocity.x = SHEN_FMA(2.0f, forces->x, node->rain.frameVelocity.x);
    node->rain.frameVelocity.z = SHEN_FMA(2.0f, forces->z, node->rain.frameVelocity.z);
#endif
}
#endif

void EFFE_SetRippleColour(WeatherNodeData *node, uint32_t colour) {
    uint32_t *ramp;
    uint32_t rgb;
    int32_t count;
    uint8_t alpha;
    float phase;
    if (!node)
        return;
    if (!node->ripple.colourRamp) {
        node->ripple.colourRamp = ((uint32_t *)(HLib_AllocHeapMemBlock(0x80, SHEN_NAME4('R', 'C', 'O', 'L'))));
        EFFE_ClearWords(((int32_t *)(node->ripple.colourRamp)), ((int32_t *)(node->ripple.colourRamp)) + 31);
    }
    if (node->ripple.colour == colour)
        return;
    ramp = node->ripple.colourRamp;
    rgb = colour & 0xffffffU;
    if ((node->ripple.colour & 0xff000000U) == (colour & 0xff000000U)) {
        node->ripple.colour = colour;
        for (count = 0; count < 32; count++) {
            *ramp = (*ramp & 0xff000000U) | rgb;
            ramp++;
        }
        return;
    }
    node->ripple.colour = colour;
    phase = 0.5f;
    alpha = ((int8_t)(colour >> 24));
    for (count = 0; count < 32; count++) {
        const float sine = SinFixed(((int32_t)((phase * 16384.0f) / 2.0f)));
        *ramp++ = (((uint32_t)(((float)(alpha)) * sine * sine * sine)) << 24) | rgb;
        phase += 0.049999997f;
    }
}

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
static void UpdateRainOrientation(WeatherNodeData *node, const Vector3 *previousTarget, const Vector3 *target);

static void UpdateRainBucket(WeatherNodeData *node, const Vector3 *forces, bool camera, bool clipped, bool prism, int32_t layer) {
#if SHENMUE_IS_S1
    int32_t status;
#endif
    WeatherRainGroup *rain = &(node->rain);
#if SHENMUE_IS_S1
    if (!camera && !rain->pool.records)
#else
    if (!rain->pool.records)
#endif
        return;
#if SHENMUE_IS_S1
    status = 0;
    if (camera) {
        status = Weather_AdvanceInterpolation(rain->pool.fade);
        if (clipped) {
            float intensity = WEXE_GetRainIntensity();
            if (intensity > 1.0f)
                intensity = 1.0f;
            UpdateClippedRainParameters(node, intensity, layer);
        }
    }
#endif
    UpdateRainDrift(node, forces);
    UpdateRainOrientation(node, &g_weatherCameraState->previousTarget, &g_weatherCameraState->target);
#if SHENMUE_IS_S1
    if (!camera)
        status = Weather_AdvanceInterpolation(rain->pool.fade);
#else
    {
const int32_t status = Weather_AdvanceInterpolation(rain->pool.fade);
#endif
    ClampAvailableCount(&(rain->pool), ((int32_t)(Weather_GetInterpolationValue(rain->pool.fade))));
    if (!status && (rain->flags & 1U)) {
        WeatherSnowParticle *particles;
        int32_t index;
        float height;
        float count;
        const int32_t available = rain->pool.availableCount;
        void (*spawn)(WeatherSnowParticle *, WeatherNodeData *);
        rain->flags &= ~1U;
        rain->pool.activeCount = 0;
        particles = ((WeatherSnowParticle *)(rain->pool.records));
#if SHENMUE_IS_S1
        spawn = EFFE_SpawnVolumeRain;
#else
        spawn = prism ? EFFE_SpawnPrismRain : EFFE_SpawnVolumeRain;
#endif
        if (camera)
            spawn = clipped ? EFFE_SpawnClippedCameraRain : EFFE_SpawnCameraRain;
        index = 0;
        while (rain->pool.availableCount > 0)
            spawn(&particles[index++], node);
        for (; index < rain->pool.capacity; ++index) {
            particles[index].flags = 0x40000000U;
            particles[index].update = spawn;
        }
        rain->fallHeight = -rain->velocity.y;
        height = camera ? node->u.bounds.dimensionY : node->u.bounds.maximumY - node->u.bounds.minimumY;
        count = camera ? (((float)(available)) * rain->fallHeight) / height : -(((float)(available)) * rain->velocity.y) / height;
        ClampAvailableCount(&(rain->pool), ((int32_t)(count)));
        Weather_ApplyWeatherEntry(rain->pool.fade, ((float)(rain->pool.availableCount)), -1);
    }
    PublishRenderCount(&(rain->pool));

#if SHENMUE_IS_S1
#else
}
#endif
}

static void UpdateRippleBucket(WeatherNodeData *node, bool clipped, bool camera) {
#if SHENMUE_IS_S1
    if (!camera && !node->ripple.pool.records)
#else
    if (!node->ripple.pool.records)
#endif
        return;
#if SHENMUE_IS_S1
    if (clipped)
        UpdateClippedRippleParameters(WEXE_GetRainIntensity());
#endif
    node->ripple.cameraEyeY = g_weatherCameraState->previousEye.y;
    Weather_AdvanceInterpolation(node->ripple.pool.fade);
    ClampAvailableCount(&(node->ripple.pool), ((int32_t)(Weather_GetInterpolationValue(node->ripple.pool.fade))));
    node->ripple.pool.renderCount = node->ripple.pool.availableCount ? node->ripple.pool.capacity : 0;
}

static void UpdateCameraVolume(WeatherNodeData *node, const Vector3 *direction) {
    Vector3 *eye;
    float depth;
    Vector3 center;
    float half;
    const float diameter = (TanFixed(CAME_GetFieldOfView() / 2) * node->u.bounds.dimensionX) * 2.0f;
    node->u.bounds.dimensionY = diameter;
    eye = &(g_weatherCameraState->previousEye);
    depth = node->u.bounds.dimensionX;
    center.x = SHEN_FMA(depth, direction->x, eye->x);
    center.y = SHEN_FMA(depth, direction->y, eye->y);
    center.z = SHEN_FMA(depth, direction->z, eye->z);
    half = diameter / 2.0f;
    node->u.bounds.maximumX = center.x + half;
    node->u.bounds.minimumX = center.x - half;
    node->u.bounds.maximumY = center.y + half;
    node->u.bounds.minimumY = center.y - half;
    node->u.bounds.maximumZ = center.z + half;
    node->u.bounds.minimumZ = center.z - half;
}
#else
void EFFE_UpdateWeatherOwner(WeatherFixc *weather) {
    Vector3 forces;
    Vector3 gust;
    WeatherWindLink *link;
    WeatherCameraState *camera;
    forces.x = forces.y = forces.z = 0.0f;
    for (link = weather->windLinks; link; link = DLST_GetNext(link)) {
        WIND_GetGustVector(DLST_GetValue(link), &gust);
        forces.x += gust.x;
        forces.z += gust.z;
    }
    camera = g_weatherCameraState;
    switch (weather->type) {
    case 0:
        EFFE_UpdateCameraWeather(weather->data, &camera->previousEye, &camera->previousTarget,
            &camera->target, &camera->direction, &forces);
        break;
    case 1:
        EFFE_UpdateClippedCameraWeather(weather->data, &camera->previousEye, &camera->previousTarget,
            &camera->target, &camera->direction, &forces);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        EFFE_UpdateVolumeWeather(weather->data, &camera->previousEye, &camera->previousTarget,
            &camera->target, &forces);
        break;
    }
}
#endif

static void ClampSnowBudget(WeatherNodeData *node, bool clipped, int32_t layer) {
    WeatherParticlePool *pool;
    float cost;
    const int32_t limits[2] = {10, 200};
    const float costs[2] = {1.6981132f, 0.53f};
    const float rates[2] = {0.5888889f, 1.8867924f};
    if (!g_weatherBudgetEnabled)
        return;
    pool = &(node->snow.pool);
#if SHENMUE_IS_S1
    if (layer == 0) {
        g_weatherBudgetRemaining -= ((float)(pool->availableCount)) * costs[clipped ? 1 : 0];
        if (pool->availableCount > pool->capacity)
            pool->availableCount = pool->capacity - 1;
        return;
    }
#endif
    if (g_weatherBudgetRemaining < 0.0f) {
        if (pool->availableCount > limits[layer])
            pool->availableCount = limits[layer];
        return;
    }
    cost = ((float)(pool->availableCount)) * costs[clipped ? 1 : 0];
    if (cost > 0.0f) {
        if (g_weatherBudgetRemaining > 0.0f) {
            if (g_weatherBudgetRemaining > cost) {
                g_weatherBudgetRemaining -= cost;
            } else {
                int32_t count = ((int32_t)(g_weatherBudgetRemaining * rates[clipped ? 1 : 0]));
                if (count >= pool->capacity)
                    count = pool->capacity - 1;
                if (pool->availableCount > count)
                    pool->availableCount = count;
                g_weatherBudgetRemaining = 0.0f;
            }
        } else if (pool->availableCount > limits[layer]) {
            pool->availableCount = limits[layer];
        }
    }
}

#if SHENMUE_IS_S1
void Vector3_OuterProduct(const Vector3 *first, const Vector3 *second, Vector3 *out);
#endif

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
static
#endif
void UpdateRainOrientation(WeatherNodeData *node, const Vector3 *previousTarget, const Vector3 *target) {
#if SHENMUE_IS_S1
    Vector3 direction;
    Matrix4x4 view;
    Vector3 smoothed;
    Vector3 axis;
    Vector3 transformed;
#else
    Matrix4x4 view;
    Vector3 transformed;
    Vector3 axis;
    Vector3 world;
    Vector3 pitchedWorld;
    Vector3 pitchedDirection;
    Vector3 yawed;
    Vector3 direction;
    Vector3 cross;
#endif
    node->rain.frameVelocity.y = (node->rain.velocity.y + target->y) - previousTarget->y;
    direction.x = -node->rain.velocity.x - node->rain.frameVelocity.x;
    direction.y = (target->y - previousTarget->y) - node->rain.frameVelocity.y;
    direction.z = -node->rain.velocity.z - node->rain.frameVelocity.z;
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#define RAIN_ORIENTATION_EPSILON 1.1920929e-07f
#else
#define RAIN_ORIENTATION_EPSILON kWeatherInterpolationEpsilon
#endif
    if (SHEN_FABS(direction.x) < RAIN_ORIENTATION_EPSILON)
        direction.x = 0.0f;
    if (SHEN_FABS(direction.z) < RAIN_ORIENTATION_EPSILON)
        direction.z = 0.0f;
#endif
    if (!(1.0f > SHEN_SQRT(SHEN_FMA(direction.x, direction.x, direction.z * direction.z))))
        return;
#if SHENMUE_IS_S1
    if (SHEN_FABS(node->rain.smoothedVelocity.x) < RAIN_ORIENTATION_EPSILON)
        node->rain.smoothedVelocity.x = 0.0f;
    if (SHEN_FABS(node->rain.smoothedVelocity.z) < RAIN_ORIENTATION_EPSILON)
        node->rain.smoothedVelocity.z = 0.0f;
#undef RAIN_ORIENTATION_EPSILON
#endif
    node->rain.smoothedVelocity.x += (direction.x - node->rain.smoothedVelocity.x) / 4.0f;
    node->rain.smoothedVelocity.y = direction.y;
    node->rain.smoothedVelocity.z += (direction.z - node->rain.smoothedVelocity.z) / 4.0f;
#if SHENMUE_IS_S1
    smoothed = node->rain.smoothedVelocity;
    CAME_CopyViewMatrix(&view);
    Matrix4x4_Push(&view);
    TransformCurrentVector(&smoothed, &transformed);
    EFFE_SIM_MATRIX(Pop)(1);
    axis.x = 1.0f;
    axis.y = 0.0f;
    axis.z = 0.0f;
    Vector3_OuterProduct(&axis, &transformed, &axis);
    Matrix4x4_Invert(&view);
    Matrix4x4_Push(&view);
    TransformCurrentVector(&axis, &axis);
    EFFE_SIM_MATRIX(Pop)(1);
    node->rain.rotation.x = -((int32_t)(ArcTan2Fixed(axis.y, axis.z)));
    PushUnitMatrix();
    RotateCurrentX(-node->rain.rotation.x);
    TransformCurrentVector(&axis, &axis);
    TransformCurrentVector(&smoothed, &smoothed);
    EFFE_SIM_MATRIX(Pop)(1);
    node->rain.rotation.y = ArcTan2Fixed(axis.x, axis.z);
    PushUnitMatrix();
    RotateCurrentY(-node->rain.rotation.y);
    TransformCurrentVector(&smoothed, &smoothed);
    EFFE_SIM_MATRIX(Pop)(1);
    node->rain.rotation.z = ((int32_t)(ArcTan2Fixed(smoothed.y, smoothed.x))) - 0x4000;
#else
    direction = node->rain.smoothedVelocity;

    CAME_CopyViewMatrix(&view);
    Matrix4x4_Push(&view);

    TransformCurrentVector(&direction, &transformed);
    EFFE_SIM_MATRIX(Pop)(1);
    axis.x = 1.0f;
    axis.y = 0.0f;
    axis.z = 0.0f;
    cross.x = axis.y * transformed.z - axis.z * transformed.y;
    cross.y = axis.z * transformed.x - axis.x * transformed.z;
    cross.z = axis.x * transformed.y - axis.y * transformed.x;
    Matrix4x4_Invert(&view);
    Matrix4x4_Push(&view);

    TransformCurrentVector(((Vector3 *)(&cross)), &world);

    EFFE_SIM_MATRIX(Pop)(1);
    node->rain.rotation.x = -((int32_t)(ArcTan2Fixed(world.y, world.z)));
    PushUnitMatrix();
    RotateCurrentX(-node->rain.rotation.x);

    TransformCurrentVector(&world, &pitchedWorld);

    TransformCurrentVector(&direction, &pitchedDirection);
    EFFE_SIM_MATRIX(Pop)(1);
    node->rain.rotation.y = ArcTan2Fixed(pitchedWorld.x, pitchedWorld.z);
    PushUnitMatrix();
    RotateCurrentY(-node->rain.rotation.y);

    TransformCurrentVector(&pitchedDirection, &yawed);
    EFFE_SIM_MATRIX(Pop)(1);
    node->rain.rotation.z = ((int32_t)(ArcTan2Fixed(yawed.y, yawed.x))) - 0x4000;
#endif
}

#if SHENMUE_IS_S1

#if !defined(SHENMUE_S1_SHC)
static
#endif
void UpdateClippedRippleParameters(float intensity) {
    if (intensity < 0.5f) {
        g_rainSpawnScale = 0.024999999f;
        g_rainVisualBlend = 0.5f;
    } else {
        const float amount = (intensity - 0.5f) * 2.0f;
        g_rainSpawnScale = SHEN_FMA(amount, 0.5f, 0.5f) * 0.049999998f;
        g_rainVisualBlend = SHEN_FMA(amount, 0.16659999f, 0.5f);
    }
}

#endif

#if SHENMUE_IS_S1
static void UpdateCameraBudget(WeatherCaraData *camera, bool clipped) {
    uint32_t ticks;
    float budget;
    float cost;
    int32_t count;
    const float *rates;
    const float *costs;
    WeatherNodeData *node;
    if (!g_weatherBudgetEnabled)
        return;
    ticks = g_previousTimerCount - *((volatile const uint32_t *)(kTimerCounterRegister));
#if defined(SHENMUE_S1_SHC)
    budget = (float)ticks / 12.5f;
    budget = 32583.328f - budget;
#else
    budget = 32583.328f - ((float)(ticks)) / 12.5f;
#endif
    if (budget < 0.0f) {
        if (camera->rainPrimary) {
            node = camera->rainPrimary;
            if (node->rain.pool.renderCount > 90)
                node->rain.pool.renderCount = 90;
            if (node->rain.pool.renderCount > node->rain.pool.capacity)
                node->rain.pool.renderCount = node->rain.pool.capacity;
        }
        if (camera->rainSecondary) {
            node = camera->rainSecondary;
            if (node->rain.pool.renderCount > 200)
                node->rain.pool.renderCount = 200;
            if (node->rain.pool.renderCount > node->rain.pool.capacity)
                node->rain.pool.renderCount = node->rain.pool.capacity;
        }
        if (camera->windSystem)
            camera->windSystem->ripple.pool.renderCount = 0;
    } else {
        rates = (const float *)kWeatherParticleRates[clipped];
        costs = (const float *)kWeatherParticleCosts[clipped];
        if (camera->rainPrimary) {
            node = camera->rainPrimary;
            cost = (float)node->rain.pool.renderCount;
            if (cost > 0.0f) {
                cost *= *costs;
                if (budget > cost) {
                    budget -= cost;
                } else {
                    count = (int32_t)(*rates * budget);
                    if (count > 90)
                        count = 90;
                    if (node->rain.pool.capacity <= count)
                        count = node->rain.pool.capacity - 1;
                    if (node->rain.pool.renderCount > count)
                        node->rain.pool.renderCount = count;
                    budget = 0.0f;
                }
            }
            if (node->rain.pool.renderCount > node->rain.pool.capacity)
                node->rain.pool.renderCount = node->rain.pool.capacity;
        }
        if (camera->rainSecondary) {
            node = camera->rainSecondary;
            cost = (float)node->rain.pool.renderCount * *costs;
            if (cost > 0.0f) {
                if (!(budget > 0.0f)) {
                    if (node->rain.pool.renderCount > 200)
                        node->rain.pool.renderCount = 200;
                } else if (budget > cost) {
                    budget -= cost;
                } else {
                    count = (int32_t)(*rates * budget);
                    if (count > 200)
                        count = 200;
                    if (node->rain.pool.capacity <= count)
                        count = node->rain.pool.capacity - 1;
                    if (node->rain.pool.renderCount > count)
                        node->rain.pool.renderCount = count;
                    budget = 0.0f;
                }
            }
            if (node->rain.pool.renderCount > node->rain.pool.capacity)
                node->rain.pool.renderCount = node->rain.pool.capacity;
        }
        ++costs;
        ++rates;
        if (camera->windSystem) {
            node = camera->windSystem;
            cost = (float)node->ripple.pool.renderCount * *costs;
            if (cost > 0.0f) {
                if (!(budget > 0.0f)) {
                    node->ripple.pool.renderCount = 0;
                } else if (budget > cost) {
                    budget -= cost;
                } else {
                    count = (int32_t)(*rates * budget);
                    if (node->ripple.pool.capacity <= count)
                        count = node->ripple.pool.capacity - 1;
                    if (node->ripple.pool.renderCount > count)
                        node->ripple.pool.renderCount = count;
                    budget = 0.0f;
                }
            }
            if (node->ripple.pool.renderCount > node->ripple.pool.capacity)
                node->ripple.pool.renderCount = node->ripple.pool.capacity;
        }
    }
    g_weatherBudgetRemaining = budget;
}
#else
static void UpdateCameraBudget(WeatherCaraData *camera, bool clipped) {
    uint32_t ticks;
    float budget;
    float rainCost;
    float rainRate;
    if (!g_weatherBudgetEnabled)
        return;
    ticks = g_previousTimerCount - *((volatile const uint32_t *)(kTimerCounterRegister));
    budget = 32583.328f - ((float)(ticks)) / 12.5f;
    if (budget < 0.0f) {
        if (camera->rainPrimary && (*ParticleBudgetCount(&camera->rainPrimary->rain.pool)) > 90)
            (*ParticleBudgetCount(&camera->rainPrimary->rain.pool)) = 90;
        if (camera->rainSecondary && (*ParticleBudgetCount(&camera->rainSecondary->rain.pool)) > 200)
            (*ParticleBudgetCount(&camera->rainSecondary->rain.pool)) = 200;
        if (camera->windSystem)
            (*ParticleBudgetCount(&camera->windSystem->ripple.pool)) = 0;
        g_weatherBudgetRemaining = budget;
        return;
    }
    rainCost = u32AsFloat(kWeatherParticleCosts[clipped ? 1 : 0][0]);
    rainRate = u32AsFloat(kWeatherParticleRates[clipped ? 1 : 0][0]);
    if (camera->rainPrimary) {
        WeatherParticlePool *pool = &(camera->rainPrimary->rain.pool);
        const float cost = ((float)((*ParticleBudgetCount(pool)))) * rainCost;
        if ((*ParticleBudgetCount(pool)) > 0) {
            if (budget > cost) {
                budget -= cost;
            } else {
                int32_t count = ((int32_t)(budget * rainRate));
                if (count > 90)
                    count = 90;
                if (count >= pool->capacity)
                    count = pool->capacity - 1;
                if ((*ParticleBudgetCount(pool)) > count)
                    (*ParticleBudgetCount(pool)) = count;
                budget = 0.0f;
            }
        }
    }
    if (camera->rainSecondary) {
        WeatherParticlePool *pool = &(camera->rainSecondary->rain.pool);
        const float cost = ((float)((*ParticleBudgetCount(pool)))) * rainCost;
        if (cost != 0.0f) {
            if (!(budget > 0.0f)) {
                if ((*ParticleBudgetCount(pool)) > 200)
                    (*ParticleBudgetCount(pool)) = 200;
            } else if (budget > cost) {
                budget -= cost;
            } else {
                int32_t count = ((int32_t)(budget * rainRate));
                if (count > 200)
                    count = 200;
                if (count >= pool->capacity)
                    count = pool->capacity - 1;
                if ((*ParticleBudgetCount(pool)) > count)
                    (*ParticleBudgetCount(pool)) = count;
                budget = 0.0f;
            }
        }
    }
    if (camera->windSystem) {
        WeatherParticlePool *pool = &(camera->windSystem->ripple.pool);
        const float cost = ((float)((*ParticleBudgetCount(pool)))) * u32AsFloat(kWeatherParticleCosts[clipped ? 1 : 0][1]);

        if (cost > 0.0f) {
            if (!(budget > 0.0f)) {
                (*ParticleBudgetCount(pool)) = 0;
            } else if (budget > cost) {
                budget -= cost;
            } else {
                int32_t count = ((int32_t)(budget * u32AsFloat(kWeatherParticleRates[clipped ? 1 : 0][1])));
                if (count >= pool->capacity)
                    count = pool->capacity - 1;
                if ((*ParticleBudgetCount(pool)) > count)
                    (*ParticleBudgetCount(pool)) = count;
                budget = 0.0f;
            }
        }
    }
    g_weatherBudgetRemaining = budget;
}
#endif

static void UpdateSnowSphereSize(WeatherSnowSphere *sphere, int32_t layer) {
    float squared;
#if SHENMUE_IS_S1
    float volume;
#endif
    float increase;
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    float radius = SnowSphereRadius(CAME_GetFieldOfView(), sphere->depth);
    squared = radius * radius;
    volume = layer == 0 ? (squared * radius) * 8.482299f : (squared * radius) * 3.4557514f;
#else
    float radius = SinFixed(CAME_GetFieldOfView() / 2) * sphere->depth;
    radius *= 5.0f;
    radius /= 4.0f;
    radius *= 1.1999999f;
    squared = radius * radius;
#if SHENMUE_IS_S1
    if (layer == 0)
        volume = (squared * radius) * 8.482299f;
    else
        volume = (squared * radius) * 3.4557514f;
#else
    {
const float volume = (squared * radius) * 3.1415925f;
#endif
#endif
    increase = volume - sphere->node.volume;
    if (!(sphere->node.volume > 0.0f))
        sphere->node.volume = 1.0f;
    sphere->burstCount = ((int32_t)(increase * Weather_GetInterpolationValue(sphere->node.snow.pool.fade)));
#if SHENMUE_IS_S1
    if (sphere->burstCount > sphere->node.snow.pool.capacity)
        sphere->burstCount = sphere->node.snow.pool.capacity;
#endif
    sphere->previousRadius = sphere->radius;
    sphere->previousRadiusSquared = sphere->radiusSquared;
    sphere->radius = radius;
    sphere->radiusSquared = squared;
    sphere->node.volume = volume;

#if SHENMUE_IS_S1
#else
}
#endif
}

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
void UpdateSnowSphere(WeatherNodeData *node, const Vector3 *forces, bool clipped, int32_t layer) {
    Vector3 *eye;
    Vector3 *direction;
    WeatherParticlePool *pool;
    WeatherSnowParticle *particle;
    WeatherSnowSphere *sphere;
    void (*live)(WeatherSnowParticle *, WeatherNodeData *);
    if (!node)
        return;
    sphere = ((WeatherSnowSphere *)(node));
    eye = &(g_weatherCameraState->previousEye);
    direction = &(g_weatherCameraState->direction);
    node->u.snowCenters.current.x = SHEN_FMA(sphere->depth, direction->x, eye->x);
    node->u.snowCenters.current.y = SHEN_FMA(sphere->depth, direction->y, eye->y);
    node->u.snowCenters.current.z = SHEN_FMA(sphere->depth, direction->z, eye->z);
    UpdateSnowSphereSize(sphere, layer);
    node->u.snowCenters.reflection.x = node->u.snowCenters.previous.x + node->u.snowCenters.current.x;
    node->u.snowCenters.reflection.y = node->u.snowCenters.previous.y + node->u.snowCenters.current.y;
    node->u.snowCenters.reflection.z = node->u.snowCenters.previous.z + node->u.snowCenters.current.z;
    node->u.snowCenters.previous = node->u.snowCenters.current;
    pool = &(node->snow.pool);
    if (!pool->records)
        return;
#if SHENMUE_IS_S1
    if (clipped) {
        float intensity;
        Weather_AdvanceInterpolation(pool->fade);
        intensity = WEXE_GetSnowIntensity();
        if (intensity > 1.0f)
            intensity = 1.0f;
        UpdateClippedSnowParameters(node, intensity);
    }
#endif
    UpdateSnowDrift(node, forces);
#if SHENMUE_IS_S1
    if (!clipped)
#endif
        Weather_AdvanceInterpolation(pool->fade);
    ClampAvailableCount(&((*pool)), ((int32_t)(node->volume * Weather_GetInterpolationValue(pool->fade))));
    ClampSnowBudget(node, clipped, layer);
    particle = ((WeatherSnowParticle *)(pool->records));
    live = clipped ? EFFE_UpdateClippedSphereSnow : EFFE_UpdateSphereSnow;
    while (pool->availableCount < pool->activeCount) {
        if (particle->update == live) {
            particle->flags = 0x40000000U;
            particle->update = clipped ? EFFE_SpawnClippedSphereSnow : EFFE_SpawnSphereSnow;
            --pool->activeCount;
        }
        ++particle;
    }
    PublishRenderCount(&((*pool)));
}

void UpdateVolumeSnow(WeatherNodeData *node, const Vector3 *forces, bool prism) {
    int32_t status;
    WeatherSnowGroup *snow = &(node->snow);
    if (!snow->pool.records)
        return;
    UpdateSnowDrift(node, forces);
    status = Weather_AdvanceInterpolation(snow->pool.fade);
    ClampAvailableCount(&(snow->pool), ((int32_t)(Weather_GetInterpolationValue(snow->pool.fade))));
    if (!status && (snow->flags & 1U)) {
        int32_t previousCount;
        WeatherSnowParticle *particles;
        int32_t index;
        float count;
        void (*spawn)(WeatherSnowParticle *, WeatherNodeData *);
        snow->flags &= ~1U;
        previousCount = snow->pool.availableCount;
        snow->pool.activeCount = 0;
        particles = ((WeatherSnowParticle *)(snow->pool.records));
#if SHENMUE_IS_S1
        spawn = EFFE_SpawnVolumeSnow;
#else
        spawn = prism ? EFFE_SpawnPrismSnow : EFFE_SpawnVolumeSnow;
#endif
        index = 0;
        while (snow->pool.availableCount > 0)
            spawn(&particles[index++], node);
        for (; index < snow->pool.capacity; ++index) {
            particles[index].flags = 0x40000000U;
            particles[index].update = spawn;
        }
        count = -(((float)(previousCount)) * snow->velocity.y) / (node->u.bounds.maximumY - node->u.bounds.minimumY);
        ClampAvailableCount(&(snow->pool), ((int32_t)(count)));
        snow->fallHeight = -snow->velocity.y;
        Weather_ApplyWeatherEntry(snow->pool.fade, ((float)(snow->pool.availableCount)), -1);
    }
    PublishRenderCount(&(snow->pool));
}

void EFFE_UpdateWeatherOwner(WeatherFixc *weather) {
    WeatherWindLink *link;
    Vector3 forces = SHEN_ZERO;
    for (link = ((WeatherWindLink *)(weather->windLinks)); link; link = link->next) {
        forces.x += link->wind->gustVector.x;
        forces.z += link->wind->gustVector.z;
    }
    if (weather->type == 0 || weather->type == 1) {
        bool clipped;
        WeatherCaraData *const camera = ((WeatherCaraData *)(weather->data));
        clipped = weather->type == 1;
        if (camera->rainPrimary) {
            UpdateCameraVolume(camera->rainPrimary, &g_weatherCameraState->direction);
            UpdateRainBucket(camera->rainPrimary, &forces, true, clipped, false, 0);
        }
        if (camera->rainSecondary) {
            UpdateCameraVolume(camera->rainSecondary, &g_weatherCameraState->direction);
            UpdateRainBucket(camera->rainSecondary, &forces, true, clipped, false, 1);
        }
        if (camera->windSystem) {
            UpdateCameraVolume(camera->windSystem, &g_weatherCameraState->direction);
            UpdateRippleBucket(camera->windSystem, clipped, true);
        }
        UpdateCameraBudget(camera, clipped);
        UpdateSnowSphere(camera->snowPrimary, &forces, clipped, 0);
        UpdateSnowSphere(camera->snowSecondary, &forces, clipped, 1);
    } else if (weather->type == 6
#if SHENMUE_IS_DEMO
        || weather->type == 3
#endif
    ) {
        WeatherNodeData *const node = ((WeatherNodeData *)(weather->data));
        UpdateRainBucket(node, &forces, false, false, weather->type == 3, 0);
        UpdateVolumeSnow(node, &forces, weather->type == 3);
        UpdateRippleBucket(node, false, false);
    }
}
#endif

void EFFE_SetSnowSphereClip(WeatherNodeData *node, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (!node)
        return;
#if SHENMUE_IS_DEMO
    ((WeatherClippedSnowSphere *)(node))->clip.cornerX[0] = c0->x;
    ((WeatherClippedSnowSphere *)(node))->clip.cornerZ[0] = c0->y;
    ((WeatherClippedSnowSphere *)(node))->clip.cornerX[1] = c1->x;
    ((WeatherClippedSnowSphere *)(node))->clip.cornerZ[1] = c1->y;
    ((WeatherClippedSnowSphere *)(node))->clip.cornerX[2] = c2->x;
    ((WeatherClippedSnowSphere *)(node))->clip.cornerZ[2] = c2->y;
    ((WeatherClippedSnowSphere *)(node))->clip.cornerX[3] = c3->x;
    ((WeatherClippedSnowSphere *)(node))->clip.cornerZ[3] = c3->y;
    ((WeatherClippedSnowSphere *)(node))->clip.minimumY = minimumY;
    ((WeatherClippedSnowSphere *)(node))->clip.maximumY = maximumY;
#else
    ((WeatherClippedSnowSphere *)(node))->clips[0].cornerX[0] = c0->x;
    ((WeatherClippedSnowSphere *)(node))->clips[0].cornerZ[0] = c0->y;
    ((WeatherClippedSnowSphere *)(node))->clips[0].cornerX[1] = c1->x;
    ((WeatherClippedSnowSphere *)(node))->clips[0].cornerZ[1] = c1->y;
    ((WeatherClippedSnowSphere *)(node))->clips[0].cornerX[2] = c2->x;
    ((WeatherClippedSnowSphere *)(node))->clips[0].cornerZ[2] = c2->y;
    ((WeatherClippedSnowSphere *)(node))->clips[0].cornerX[3] = c3->x;
    ((WeatherClippedSnowSphere *)(node))->clips[0].cornerZ[3] = c3->y;
    ((WeatherClippedSnowSphere *)(node))->clips[0].minimumY = minimumY;
    ((WeatherClippedSnowSphere *)(node))->clips[0].maximumY = maximumY;
    ((WeatherClippedSnowSphere *)(node))->clips[0].edgePerpendicular[0].y = c1->x - c0->x;
    ((WeatherClippedSnowSphere *)(node))->clips[0].edgePerpendicular[1].y = c2->x - c1->x;
    ((WeatherClippedSnowSphere *)(node))->clips[0].edgePerpendicular[2].y = c3->x - c2->x;
    ((WeatherClippedSnowSphere *)(node))->clips[0].edgePerpendicular[3].y = c0->x - c3->x;
    ((WeatherClippedSnowSphere *)(node))->clips[0].edgePerpendicular[0].x = c1->y - c0->y;
    ((WeatherClippedSnowSphere *)(node))->clips[0].edgePerpendicular[1].x = c2->y - c1->y;
    ((WeatherClippedSnowSphere *)(node))->clips[0].edgePerpendicular[2].x = c3->y - c2->y;
    ((WeatherClippedSnowSphere *)(node))->clips[0].edgePerpendicular[3].x = c0->y - c3->y;
#endif
}

#if SHENMUE_IS_S1
void EFFE_SetSnowSphereSecondaryClip(WeatherNodeData *node, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (!node)
        return;
    ((WeatherClippedSnowSphere *)(node))->clips[1].cornerX[0] = c0->x;
    ((WeatherClippedSnowSphere *)(node))->clips[1].cornerZ[0] = c0->y;
    ((WeatherClippedSnowSphere *)(node))->clips[1].cornerX[1] = c1->x;
    ((WeatherClippedSnowSphere *)(node))->clips[1].cornerZ[1] = c1->y;
    ((WeatherClippedSnowSphere *)(node))->clips[1].cornerX[2] = c2->x;
    ((WeatherClippedSnowSphere *)(node))->clips[1].cornerZ[2] = c2->y;
    ((WeatherClippedSnowSphere *)(node))->clips[1].cornerX[3] = c3->x;
    ((WeatherClippedSnowSphere *)(node))->clips[1].cornerZ[3] = c3->y;
    ((WeatherClippedSnowSphere *)(node))->clips[1].minimumY = minimumY;
    ((WeatherClippedSnowSphere *)(node))->clips[1].maximumY = maximumY;
    ((WeatherClippedSnowSphere *)(node))->clips[1].edgePerpendicular[0].y = c1->x - c0->x;
    ((WeatherClippedSnowSphere *)(node))->clips[1].edgePerpendicular[1].y = c2->x - c1->x;
    ((WeatherClippedSnowSphere *)(node))->clips[1].edgePerpendicular[2].y = c3->x - c2->x;
    ((WeatherClippedSnowSphere *)(node))->clips[1].edgePerpendicular[3].y = c0->x - c3->x;
    ((WeatherClippedSnowSphere *)(node))->clips[1].edgePerpendicular[0].x = c1->y - c0->y;
    ((WeatherClippedSnowSphere *)(node))->clips[1].edgePerpendicular[1].x = c2->y - c1->y;
    ((WeatherClippedSnowSphere *)(node))->clips[1].edgePerpendicular[2].x = c3->y - c2->y;
    ((WeatherClippedSnowSphere *)(node))->clips[1].edgePerpendicular[3].x = c0->y - c3->y;
}
#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
static void UpdateClippedSnowParameters(WeatherNodeData *node, float intensity) {
    const WeatherSnowPreset *first = &kWeatherSnowPresets[0];
    const WeatherSnowPreset *second = &kWeatherSnowPresets[1];
    float size;
    float damping;
    Vector3 velocity;
    Vector3 velocityRange;
    const float baseSize = first->size;
    const float baseVelocityX = first->velocity.x;
    if (intensity < 0.5f) {
        size = baseSize;
        velocity.x = baseVelocityX;
        velocity.y = first->velocity.y;
        velocity.z = first->velocity.z;
        velocityRange.x = first->velocityRange.x;
        velocityRange.y = first->velocityRange.y;
        velocityRange.z = first->velocityRange.z;
        damping = first->damping;
    } else {
        const float amount = (intensity - 0.5f) * 2.0f;
        size = SHEN_FMA(amount, second->size - baseSize, baseSize);
        velocity.x = SHEN_FMA(amount, second->velocity.x - baseVelocityX, baseVelocityX);
        velocity.y = SHEN_FMA(amount, second->velocity.y - first->velocity.y, first->velocity.y);
        velocity.z = SHEN_FMA(amount, second->velocity.z - first->velocity.z, first->velocity.z);
        velocityRange.x = SHEN_FMA(amount, second->velocityRange.x - first->velocityRange.x, first->velocityRange.x);
        velocityRange.y = SHEN_FMA(amount, second->velocityRange.y - first->velocityRange.y, first->velocityRange.y);
        velocityRange.z = SHEN_FMA(amount, second->velocityRange.z - first->velocityRange.z, first->velocityRange.z);
        damping = SHEN_FMA(amount, second->damping - first->damping, first->damping);
    }
    node->snow.size = size;
    node->snow.velocity.x = velocity.x;
    node->snow.velocity.y = velocity.y;
    node->snow.velocity.z = velocity.z;
    node->snow.velocityRange.x = velocityRange.x;
    node->snow.velocityRange.y = velocityRange.y;
    node->snow.velocityRange.z = velocityRange.z;
    node->snow.damping = damping;
    ((WeatherClippedSnowSphere *)node)->velocityMinimum.x = velocity.x - velocityRange.x * 0.5f;
    ((WeatherClippedSnowSphere *)node)->velocityMinimum.y = velocity.y - velocityRange.y * 0.5f;
    ((WeatherClippedSnowSphere *)node)->velocityMinimum.z = velocity.z - velocityRange.z * 0.5f;
}

void UpdateClippedRainParameters(WeatherNodeData *node, float intensity, int32_t layer) {
    const WeatherRainPreset *first = &kWeatherRainPresets[1];
    const WeatherRainPreset *second = &kWeatherRainPresets[0];
    float width;
    float height;
    Vector3 velocity;
    const float baseWidth = first->width;
    const float baseHeight = first->height;
    const float baseVelocityX = first->velocity.x;
    if (intensity < 0.5f) {
        width = baseWidth;
        height = baseHeight;
        velocity.x = baseVelocityX;
        velocity.y = first->velocity.y;
        velocity.z = first->velocity.z;
    } else {
        const float amount = (intensity - 0.5f) * 2.0f;
        width = SHEN_FMA(amount, second->width - baseWidth, baseWidth);
        height = SHEN_FMA(amount, second->height - baseHeight, baseHeight);
        velocity.x = SHEN_FMA(amount, second->velocity.x - baseVelocityX, baseVelocityX);
        velocity.y = SHEN_FMA(amount, second->velocity.y - first->velocity.y, first->velocity.y);
        velocity.z = SHEN_FMA(amount, second->velocity.z - first->velocity.z, first->velocity.z);
    }
    node->rain.width = width;
    node->rain.height = height;
    if (layer == 1) {
        node->rain.width *= 1.5f;
        node->rain.height *= 2.0f;
    }
    node->rain.velocity.x = velocity.x;
    node->rain.velocity.y = velocity.y;
    node->rain.velocity.z = velocity.z;
}

void EFFE_UpdateCameraWeather(WeatherCaraData *camera, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *direction, const Vector3 *forces) {
    Vector3 center;
    WeatherNodeData *node;
    float extent;
    if (camera->rainPrimary) {
        node = camera->rainPrimary;
        extent = WeatherCameraExtent(node->u.bounds.dimensionX, CAME_GetFieldOfView());
        node->u.bounds.dimensionY = extent;
        CalculateCameraVolumeCenter(node, eye, direction, &center);
        SetCameraVolumeCenter(node, &center, extent);
        UpdateCameraRain(node, eye, previousTarget, target, forces);
    }
    if (camera->rainSecondary) {
        node = camera->rainSecondary;
        extent = WeatherCameraExtent(node->u.bounds.dimensionX, CAME_GetFieldOfView());
        node->u.bounds.dimensionY = extent;
        CalculateCameraVolumeCenter(node, eye, direction, &center);
        SetCameraVolumeCenter(node, &center, extent);
        UpdateCameraRain(node, eye, previousTarget, target, forces);
    }
    if (camera->windSystem) {
        node = camera->windSystem;
        extent = WeatherCameraExtent(node->u.bounds.dimensionX, CAME_GetFieldOfView());
        node->u.bounds.dimensionY = extent;
        CalculateCameraVolumeCenter(node, eye, direction, &center);
        SetCameraVolumeCenter(node, &center, extent);
        UpdateCameraRippleBudget(node, eye, previousTarget, target, forces);
    }
    UpdateCameraBudget(camera, false);
    if (camera->snowPrimary) {
        node = camera->snowPrimary;
        CalculateSnowSphereCenter(eye, direction, GetSnowSphereDepth((WeatherSnowSphere *)node), &center);
        SetSnowSphereCenter((WeatherSnowSphere *)node, &center);
        UpdateSnowSphereSize((WeatherSnowSphere *)node, 0);
        UpdateCameraSnow(node, eye, previousTarget, target, forces, 0);
    }
    if (camera->snowSecondary) {
        node = camera->snowSecondary;
        CalculateSnowSphereCenter(eye, direction, GetSnowSphereDepth((WeatherSnowSphere *)node), &center);
        SetSnowSphereCenter((WeatherSnowSphere *)node, &center);
        UpdateSnowSphereSize((WeatherSnowSphere *)node, 1);
        UpdateCameraSnow(node, eye, previousTarget, target, forces, 1);
    }
}

void EFFE_UpdateClippedCameraWeather(WeatherCaraData *camera, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *direction, const Vector3 *forces) {
    Vector3 center;
    WeatherNodeData *node;
    float extent;
    if (camera->rainPrimary) {
        node = camera->rainPrimary;
        extent = WeatherCameraExtent(node->u.bounds.dimensionX, CAME_GetFieldOfView());
        node->u.bounds.dimensionY = extent;
        CalculateCameraVolumeCenter(node, eye, direction, &center);
        SetCameraVolumeCenter(node, &center, extent);
        UpdateClippedCameraRain(node, eye, previousTarget, target, forces, 0);
    }
    if (camera->rainSecondary) {
        node = camera->rainSecondary;
        extent = WeatherCameraExtent(node->u.bounds.dimensionX, CAME_GetFieldOfView());
        node->u.bounds.dimensionY = extent;
        CalculateCameraVolumeCenter(node, eye, direction, &center);
        SetCameraVolumeCenter(node, &center, extent);
        UpdateClippedCameraRain(node, eye, previousTarget, target, forces, 1);
    }
    if (camera->windSystem) {
        node = camera->windSystem;
        extent = WeatherCameraExtent(node->u.bounds.dimensionX, CAME_GetFieldOfView());
        node->u.bounds.dimensionY = extent;
        CalculateCameraVolumeCenter(node, eye, direction, &center);
        SetCameraVolumeCenter(node, &center, extent);
        UpdateRippleBucket(node, eye, previousTarget, target, forces);
    }
    UpdateCameraBudget(camera, true);
    if (camera->snowPrimary) {
        node = camera->snowPrimary;
        CalculateSnowSphereCenter(eye, direction, GetSnowSphereDepth((WeatherSnowSphere *)node), &center);
        SetSnowSphereCenter((WeatherSnowSphere *)node, &center);
        UpdateSnowSphereSize((WeatherSnowSphere *)node, 0);
        UpdateClippedCameraSnow(node, eye, previousTarget, target, forces, 0);
    }
    if (camera->snowSecondary) {
        node = camera->snowSecondary;
        CalculateSnowSphereCenter(eye, direction, GetSnowSphereDepth((WeatherSnowSphere *)node), &center);
        SetSnowSphereCenter((WeatherSnowSphere *)node, &center);
        UpdateSnowSphereSize((WeatherSnowSphere *)node, 1);
        UpdateClippedCameraSnow(node, eye, previousTarget, target, forces, 1);
    }
}

void EFFE_UpdateVolumeWeather(WeatherNodeData *node, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *forces) {
    int32_t status;
    int32_t index;
    WeatherSnowParticle *particle;
    int32_t available;
    if (node->rain.pool.records) {
        UpdateRainDrift(node, forces);
        UpdateRainOrientation(node, previousTarget, target);
        status = Weather_AdvanceInterpolation(node->rain.pool.fade);
        node->rain.pool.availableCount = (int32_t)Weather_GetInterpolationValue(node->rain.pool.fade);
        if (node->rain.pool.availableCount >= node->rain.pool.capacity)
            node->rain.pool.availableCount = node->rain.pool.capacity - 1;
        if (!status && EFFE_GetRainCountMode(node)) {
            particle = (WeatherSnowParticle *)node->rain.pool.records;
            available = node->rain.pool.availableCount;
            EFFE_SetRainCountMode(node, 0);
            node->rain.pool.activeCount = 0;
            index = 0;
            while (node->rain.pool.availableCount > 0) {
                EFFE_SpawnVolumeRain(particle, node);
                ++particle;
                ++index;
            }
            for (; index < node->rain.pool.capacity; ++index) {
                EFFE_ResetVolumeRain(particle);
                ++particle;
            }
            node->rain.pool.availableCount = (int32_t)(-((float)available * node->rain.velocity.y) /
                (node->u.bounds.maximumY - node->u.bounds.minimumY));
            if (node->rain.pool.availableCount >= node->rain.pool.capacity)
                node->rain.pool.availableCount = node->rain.pool.capacity - 1;
            node->rain.fallHeight = -node->rain.velocity.y;
            Weather_ResetInterpolation(node->rain.pool.fade, (float)node->rain.pool.availableCount);
        }
        if (!node->rain.pool.activeCount && !node->rain.pool.availableCount)
            node->rain.pool.renderCount = 0;
        else
            node->rain.pool.renderCount = node->rain.pool.capacity;
    }
    if (node->snow.pool.records) {
        UpdateSnowDrift(node, forces);
        status = Weather_AdvanceInterpolation(node->snow.pool.fade);
        node->snow.pool.availableCount = (int32_t)Weather_GetInterpolationValue(node->snow.pool.fade);
        if (node->snow.pool.availableCount >= node->snow.pool.capacity)
            node->snow.pool.availableCount = node->snow.pool.capacity - 1;
        if (!status && EFFE_GetSnowCountMode(node)) {
            particle = (WeatherSnowParticle *)node->snow.pool.records;
            available = node->snow.pool.availableCount;
            EFFE_SetSnowCountMode(node, 0);
            node->snow.pool.activeCount = 0;
            index = 0;
            while (node->snow.pool.availableCount > 0) {
                EFFE_SpawnVolumeSnow(particle, node);
                ++particle;
                ++index;
            }
            for (; index < node->snow.pool.capacity; ++index) {
                EFFE_ResetVolumeSnow(particle);
                ++particle;
            }
            node->snow.pool.availableCount = (int32_t)(-((float)available * node->snow.velocity.y) /
                (node->u.bounds.maximumY - node->u.bounds.minimumY));
            if (node->snow.pool.availableCount >= node->snow.pool.capacity)
                node->snow.pool.availableCount = node->snow.pool.capacity - 1;
            node->snow.fallHeight = -node->snow.velocity.y;
            Weather_ResetInterpolation(node->snow.pool.fade, (float)node->snow.pool.availableCount);
        }
        if (!node->snow.pool.activeCount && !node->snow.pool.availableCount)
            node->snow.pool.renderCount = 0;
        else
            node->snow.pool.renderCount = node->snow.pool.capacity;
    }
    if (node->ripple.pool.records) {
        SetRippleCameraHeight(node, eye->y);
        Weather_AdvanceInterpolation(node->ripple.pool.fade);
        node->ripple.pool.availableCount = (int32_t)Weather_GetInterpolationValue(node->ripple.pool.fade);
        if (node->ripple.pool.availableCount >= node->ripple.pool.capacity)
            node->ripple.pool.availableCount = node->ripple.pool.capacity - 1;
        if (!node->ripple.pool.availableCount)
            node->ripple.pool.renderCount = 0;
        else
            node->ripple.pool.renderCount = node->ripple.pool.capacity;
    }
}
#endif

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const uint32_t kWeatherParticleCosts[2][2] = {{0x3fde9bd3U, 0x40555555U}, {0x4005d174U, 0x4078e38eU}};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const uint32_t kWeatherParticleRates[2][2] = {{0x3f133333U, 0x3e999999U}, {0x3ef4de9bU, 0x3e83a83aU}};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_S1)
#if defined(SHENMUE_S1_SHC)
const struct WeatherRipplePreset kWeatherRipplePreset = {0.15f, 0xa0ffffffU};
#endif
const WeatherSnowPreset kWeatherSnowPresets[2] = {
#if defined(SHENMUE_S1_SHC)
    {0.05f, {0.0f, -0.05f, 0.0f}, {0.032f, 0.02f, 0.032f}, 0xe8cdc8d1U, 0.037f},
    {0.08f, {0.0f, -0.095f, 0.0f}, {0.013f, 0.02f, 0.013f}, 0xe8cdc8d1U, 0.037f}};
#else
    {0.049999997f, {0.0f, -0.049999997f, 0.0f}, {0.031999998f, 0.02f, 0.031999998f}, 0xe8cdc8d1U, 0.036999997f},
    {0.08f, {0.0f, -0.095f, 0.0f}, {0.012999999f, 0.02f, 0.012999999f}, 0xe8cdc8d1U, 0.036999997f}};
#endif
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
const WeatherRainPreset kWeatherRainPresets[] = {
#if SHENMUE_IS_S1
    {0.0035f, 0.15f, {0.0f, -0.28f, 0.0f}, SHEN_ZERO, 0x15b7b9bbU, 0.06f},
    {0.002f, 0.2f, {0.0f, -0.18f, 0.0f}, SHEN_ZERO, 0x15b7b9bbU, 0.06f}
#else
    {0.005087f, 0.235279f, {0.0f, -0.17f, 0.0f}, SHEN_ZERO, 0x15b7b9bbU, 0.06f}
#endif
};
#endif
