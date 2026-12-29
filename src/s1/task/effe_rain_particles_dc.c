#include "shenmue_dc.h"
#include "s1/task/effe_weather_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <mathf.h>

void EFFE_SpawnCameraRain(WeatherSnowParticle *, WeatherNodeData *);
void EFFE_SpawnClippedCameraRain(WeatherSnowParticle *, WeatherNodeData *);
void EFFE_SpawnVolumeRain(WeatherSnowParticle *, WeatherNodeData *);
void EFFE_SpawnPrismRain(WeatherSnowParticle *, WeatherNodeData *);

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "s1/task/effe_material_dc.h"

void EFFE_InitializeRainMaterial(WeatherNodeData *node, void (*spawn)(WeatherSnowParticle *, WeatherNodeData *));

void EFFE_SetRainDrawEnabled(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled)
            node->rain.flags |= 0x80000000U;
        else
            node->rain.flags &= 0x7fffffffU;
    }
}

void EFFE_SetRainCallbacksEnabled(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled)
            node->rain.flags &= ~kWeatherCallbacksSuppressed;
        else
            node->rain.flags |= kWeatherCallbacksSuppressed;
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

int32_t EFFE_GetRainCountMode(const WeatherNodeData *node) {
    if (!node)
        return 0;
    return node->rain.flags & 1U;
}

void EFFE_SetRainBlending(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled) {
            EnableWeatherBlend(&node->rain.material);
            EnableWeatherAlpha(&node->rain.material);
            SetWeatherBlendMode(&node->rain.material, 0x94000000U);
            node->rain.flags |= 0x40000000U;
        } else {
            DisableWeatherBlend(&node->rain.material);
            DisableWeatherAlpha(&node->rain.material);
            SetWeatherBlendMode(&node->rain.material, 0x20000000U);
            node->rain.flags &= ~0x40000000U;
        }
    }
}

void EFFE_InitializeVolumeRainMaterial(WeatherNodeData *node) {
    EFFE_InitializeRainMaterial(node, EFFE_SpawnVolumeRain);
}

void EFFE_InitializeCameraRainMaterial(WeatherNodeData *node) {
    EFFE_InitializeRainMaterial(node, EFFE_SpawnCameraRain);
}

void EFFE_InitializeClippedCameraRainMaterial(WeatherNodeData *node) {
    EFFE_InitializeRainMaterial(node, EFFE_SpawnClippedCameraRain);
}

void EFFE_InitializeRainMaterial(WeatherNodeData *node, void (*spawn)(WeatherSnowParticle *, WeatherNodeData *)) {
    int32_t index;
    WeatherSnowParticle *particles;
    node->rain.material.flags = 0x80000002U;
    node->rain.material.isp = 0x8a000000U;
    node->rain.material.isp = (node->rain.material.isp & 0xfc3fffffU) | ((node->rain.material.flags & 15U) << 22);
    node->rain.material.tsp = 0x208000c0U;
    node->rain.material.texture = 0;
    node->rain.flags = 0x82000000U;
    EFFE_SetRainBlending(node, 1);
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

static void UpdateVolumeRain(WeatherSnowParticle *particle, WeatherNodeData *node);
static void UpdateCameraRainCallback(WeatherSnowParticle *particle, WeatherNodeData *node);
static void UpdateClippedCameraRainCallback(WeatherSnowParticle *particle, WeatherNodeData *node);
void EFFE_ResetClippedCameraRain(WeatherSnowParticle *particle);

void EFFE_SpawnVolumeRain(WeatherSnowParticle *particle, WeatherNodeData *node) {
    if (node->rain.pool.availableCount <= 0)
        return;
    --node->rain.pool.availableCount;
    ++node->rain.pool.activeCount;
    particle->flags = 0x80000000U;
    particle->update = UpdateVolumeRain;
    particle->position.x = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionX, node->u.bounds.minimumX);
    particle->position.y = node->u.bounds.maximumY - (node->rain.fallHeight * RandomFloat()) * 8.0f;
    particle->position.z = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionZ, node->u.bounds.minimumZ);
    particle->velocity.x = node->rain.velocityRange.x * RandomFloat() - node->rain.velocityRange.x * 0.5f + node->rain.velocity.x;
    particle->velocity.z = node->rain.velocityRange.z * RandomFloat() - node->rain.velocityRange.z * 0.5f + node->rain.velocity.z;
}

void EFFE_ResetVolumeRain(WeatherSnowParticle *particle) {
    particle->flags = 0x40000000U;
    particle->update = EFFE_SpawnVolumeRain;
}

static void UpdateVolumeRain(WeatherSnowParticle *particle, WeatherNodeData *node) {
    if (!(particle->position.y < node->u.bounds.minimumY)) {
        particle->position.x += particle->velocity.x + node->rain.frameVelocity.x;
        particle->position.y += node->rain.velocity.y;
        particle->position.z += particle->velocity.z + node->rain.frameVelocity.z;
        if (particle->position.x > node->u.bounds.maximumX)
            particle->position.x -= node->u.bounds.dimensionX;
        else if (particle->position.x < node->u.bounds.minimumX)
            particle->position.x += node->u.bounds.dimensionX;
        else if (particle->position.z > node->u.bounds.maximumZ)
            particle->position.z -= node->u.bounds.dimensionZ;
        else if (particle->position.z < node->u.bounds.minimumZ)
            particle->position.z += node->u.bounds.dimensionZ;
    } else {
        EFFE_ResetVolumeRain(particle);
        --node->rain.pool.activeCount;
    }
}

void EFFE_SpawnCameraRain(WeatherSnowParticle *particle, WeatherNodeData *node) {
    if (node->rain.pool.availableCount <= 0)
        return;
    --node->rain.pool.availableCount;
    ++node->rain.pool.activeCount;
    particle->flags = 0x80000000U;
    particle->update = UpdateCameraRainCallback;
    particle->position.x = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionY, node->u.bounds.minimumX);
    particle->position.y = node->u.bounds.maximumY - (node->rain.fallHeight * RandomFloat()) * 8.0f;
    particle->position.z = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionY, node->u.bounds.minimumZ);
    particle->velocity.x = node->rain.velocityRange.x * RandomFloat() - node->rain.velocityRange.x * 0.5f + node->rain.velocity.x;
    particle->velocity.z = node->rain.velocityRange.z * RandomFloat() - node->rain.velocityRange.z * 0.5f + node->rain.velocity.z;
}

void EFFE_ResetCameraRain(WeatherSnowParticle *particle) {
    particle->flags = 0x40000000U;
    particle->update = EFFE_SpawnCameraRain;
}

static void UpdateCameraRainCallback(WeatherSnowParticle *particle, WeatherNodeData *node) {
    if (!(particle->position.y < node->u.bounds.minimumY)) {
        particle->position.x += particle->velocity.x + node->rain.frameVelocity.x;
        particle->position.y += node->rain.frameVelocity.y;
        particle->position.z += particle->velocity.z + node->rain.frameVelocity.z;
        if (particle->position.x > node->u.bounds.maximumX)
            particle->position.x -= node->u.bounds.dimensionY;
        else if (particle->position.x < node->u.bounds.minimumX)
            particle->position.x += node->u.bounds.dimensionY;
        else if (particle->position.z > node->u.bounds.maximumZ)
            particle->position.z -= node->u.bounds.dimensionY;
        else if (particle->position.z < node->u.bounds.minimumZ)
            particle->position.z += node->u.bounds.dimensionY;
    } else {
        EFFE_ResetCameraRain(particle);
        --node->rain.pool.activeCount;
    }
}

#define RAIN_EDGE_INSIDE(p, edges, xs, zs, i) \
    ((edges)[i].x * ((p)->position.x - (xs)[i]) - (edges)[i].y * ((p)->position.z - (zs)[i]) < 0.0f)
#define RAIN_INSIDE(p, upper, lower, edges, xs, zs) \
    (!((p)->position.y > (upper) || (p)->position.y < (lower)) && \
     RAIN_EDGE_INSIDE(p, edges, xs, zs, 0) && RAIN_EDGE_INSIDE(p, edges, xs, zs, 1) && \
     RAIN_EDGE_INSIDE(p, edges, xs, zs, 2) && RAIN_EDGE_INSIDE(p, edges, xs, zs, 3))
#define RAIN_CLIPPED(p, upper, volume) \
    (RAIN_INSIDE(p, upper, (volume)->clipMinimumY, (volume)->clipEdgePerpendicular, (volume)->clipCornerX, (volume)->clipCornerZ) || \
     RAIN_INSIDE(p, (volume)->secondaryClip.maximumY, (volume)->secondaryClip.minimumY, \
                 (volume)->secondaryClip.edgePerpendicular, (volume)->secondaryClip.cornerX, (volume)->secondaryClip.cornerZ))

void EFFE_SpawnClippedCameraRain(WeatherSnowParticle *particle, WeatherNodeData *node) {
    WeatherClippedVolume *volume = (WeatherClippedVolume *)node;
    if (volume->node.rain.pool.availableCount <= 0)
        return;
    --volume->node.rain.pool.availableCount;
    ++volume->node.rain.pool.activeCount;
    particle->update = UpdateClippedCameraRainCallback;
    particle->position.x = SHEN_FMA(RandomFloat(), volume->node.u.bounds.dimensionY, volume->node.u.bounds.minimumX);
    particle->position.y = volume->node.u.bounds.maximumY - (volume->node.rain.fallHeight * RandomFloat()) * 8.0f;
    particle->position.z = SHEN_FMA(RandomFloat(), volume->node.u.bounds.dimensionY, volume->node.u.bounds.minimumZ);
    particle->velocity.x = 0.0f;
    particle->velocity.z = 0.0f;
    if (RAIN_CLIPPED(particle, node->u.bounds.dimensionZ, volume)) {
        particle->flags = 0x40000000U;
        particle->update = EFFE_SpawnClippedCameraRain;
    } else {
        particle->flags = 0x80000000U;
    }
}

void EFFE_ResetClippedCameraRain(WeatherSnowParticle *particle) {
    particle->flags = 0x40000000U;
    particle->update = EFFE_SpawnClippedCameraRain;
}

static void UpdateClippedCameraRainCallback(WeatherSnowParticle *particle, WeatherNodeData *node) {
    const WeatherClippedVolume *volume = (const WeatherClippedVolume *)node;
    if (!(particle->position.y < node->u.bounds.minimumY)) {
        particle->position.x += node->rain.frameVelocity.x;
        particle->position.y += node->rain.frameVelocity.y;
        particle->position.z += node->rain.frameVelocity.z;
        if (particle->position.x > node->u.bounds.maximumX)
            particle->position.x -= node->u.bounds.dimensionY;
        else if (particle->position.x < node->u.bounds.minimumX)
            particle->position.x += node->u.bounds.dimensionY;
        else if (particle->position.z > node->u.bounds.maximumZ)
            particle->position.z -= node->u.bounds.dimensionY;
        else if (particle->position.z < node->u.bounds.minimumZ)
            particle->position.z += node->u.bounds.dimensionY;
        particle->flags = RAIN_CLIPPED(particle, node->u.bounds.dimensionZ, volume) ? 0x40000000U : 0x80000000U;
    } else {
        EFFE_ResetClippedCameraRain(particle);
        --node->rain.pool.activeCount;
    }
}

#undef RAIN_CLIPPED
#undef RAIN_INSIDE
#undef RAIN_EDGE_INSIDE
#else
static bool RainInsideClip(WeatherNodeData *node, const Vector3 *position) {
    const WeatherClippedVolume *volume = ((WeatherClippedVolume *)(node));
#if SHENMUE_IS_S1
    uint32_t setIndex;
    for (setIndex = 0; setIndex < 2; ++setIndex) {
        const float *cornerX;
        const float *cornerZ;
        const Vector2 *edges;
        bool inside;
        int32_t index;
        const float maximumY = setIndex ? volume->secondaryClip.maximumY : node->u.bounds.dimensionZ;
        const float minimumY = setIndex ? volume->secondaryClip.minimumY : volume->clipMinimumY;
        if (position->y > maximumY || position->y < minimumY)
            continue;
        cornerX = setIndex ? volume->secondaryClip.cornerX : volume->clipCornerX;
        cornerZ = setIndex ? volume->secondaryClip.cornerZ : volume->clipCornerZ;
        edges = setIndex ? volume->secondaryClip.edgePerpendicular : volume->clipEdgePerpendicular;
        inside = true;
        for (index = 0; index < 4; ++index) {
            const float cross = edges[index].x * (position->x - cornerX[index]) - edges[index].y * (position->z - cornerZ[index]);
            if (!(cross < 0.0f)) {
                inside = false;
                break;
            }
        }
        if (inside)
            return true;
    }
    return false;
#else
    if (position->y > node->u.bounds.dimensionZ || position->y < volume->clipMinimumY)
        return false;
    { int32_t index = 0;
for (; index < 4; ++index) {
        const int32_t next = (index + 1) & 3;
        const float cross = (volume->clipCornerZ[next] - volume->clipCornerZ[index]) * (position->x - volume->clipCornerX[index]) -
            (volume->clipCornerX[next] - volume->clipCornerX[index]) * (position->z - volume->clipCornerZ[index]);
        if (!(cross < 0.0f))
            return false;
    }
}
    return true;
#endif
}

static void UpdateCameraRain(WeatherSnowParticle *particle, WeatherNodeData *node, bool clipped) {
    float diameter;
    if (particle->position.y < node->u.bounds.minimumY) {
        particle->flags = 0x40000000U;
        particle->update = clipped ? EFFE_SpawnClippedCameraRain : EFFE_SpawnCameraRain;
        --node->rain.pool.activeCount;
        return;
    }
#if SHENMUE_IS_S1
    particle->position.x += clipped ? node->rain.frameVelocity.x : particle->velocity.x + node->rain.frameVelocity.x;
    particle->position.y += node->rain.frameVelocity.y;
    particle->position.z += clipped ? node->rain.frameVelocity.z : particle->velocity.z + node->rain.frameVelocity.z;
#else
    particle->position.x += particle->velocity.x + node->rain.frameVelocity.x;
    particle->position.y += node->rain.frameVelocity.y;
    particle->position.z += particle->velocity.z + node->rain.frameVelocity.z;
#endif
    diameter = node->u.bounds.dimensionY;
    if (particle->position.x > node->u.bounds.maximumX)
        particle->position.x -= diameter;
    else if (particle->position.x < node->u.bounds.minimumX)
        particle->position.x += diameter;
    else if (particle->position.z > node->u.bounds.maximumZ)
        particle->position.z -= diameter;
    else if (particle->position.z < node->u.bounds.minimumZ)
        particle->position.z += diameter;
    if (clipped)
        particle->flags = RainInsideClip(node, &particle->position) ? 0x40000000U : 0x80000000U;
}

static void UpdateCameraRainCallback(WeatherSnowParticle *particle, WeatherNodeData *node) {
    UpdateCameraRain(particle, node, false);
}

static void UpdateClippedCameraRainCallback(WeatherSnowParticle *particle, WeatherNodeData *node) {
    UpdateCameraRain(particle, node, true);
}

static void SpawnCameraRain(WeatherSnowParticle *particle, WeatherNodeData *node, bool clipped) {
    if (node->rain.pool.availableCount <= 0)
        return;
    --node->rain.pool.availableCount;
    ++node->rain.pool.activeCount;
    if (!clipped)
        particle->flags = 0x80000000U;
    particle->update = clipped ? UpdateClippedCameraRainCallback : UpdateCameraRainCallback;
    particle->position.x = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionY, node->u.bounds.minimumX);
    particle->position.y = node->u.bounds.maximumY - (node->rain.fallHeight * RandomFloat()) * (SHENMUE_IS_S1 ? 8.0f : 1.0f);
    particle->position.z = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionY, node->u.bounds.minimumZ);
#if SHENMUE_IS_S1
    if (clipped) {
        particle->velocity.x = 0.0f;
        particle->velocity.z = 0.0f;
    } else
#endif
    {
        particle->velocity.x = node->rain.velocityRange.x * RandomFloat() - node->rain.velocityRange.x * 0.5f + node->rain.velocity.x;
        particle->velocity.z = node->rain.velocityRange.z * RandomFloat() - node->rain.velocityRange.z * 0.5f + node->rain.velocity.z;
    }
    if (clipped) {
        if (RainInsideClip(node, &particle->position)) {
            particle->flags = 0x40000000U;
            particle->update = EFFE_SpawnClippedCameraRain;
        } else {
            particle->flags = 0x80000000U;
        }
    }
}

static void UpdateVolumeRain(WeatherSnowParticle *particle, WeatherNodeData *node) {
    if (particle->position.y < node->u.bounds.minimumY) {
        particle->flags = 0x40000000U;
        particle->update = EFFE_SpawnVolumeRain;
        --node->rain.pool.activeCount;
        return;
    }
    particle->position.x += particle->velocity.x + node->rain.frameVelocity.x;
    particle->position.y += node->rain.velocity.y;
    particle->position.z += particle->velocity.z + node->rain.frameVelocity.z;
    if (particle->position.x > node->u.bounds.maximumX) {
        particle->position.x -= node->u.bounds.dimensionX;
        return;
    }
    if (particle->position.x < node->u.bounds.minimumX) {
        particle->position.x += node->u.bounds.dimensionX;
        return;
    }
    if (particle->position.z > node->u.bounds.maximumZ)
        particle->position.z -= node->u.bounds.dimensionZ;
    else if (particle->position.z < node->u.bounds.minimumZ)
        particle->position.z += node->u.bounds.dimensionZ;
}

#if SHENMUE_IS_DEMO
static void UpdatePrismRain(WeatherSnowParticle *particle, WeatherNodeData *node);

static void RespawnPrismRain(WeatherSnowParticle *particle, WeatherNodeData *node) {
    if (node->rain.pool.availableCount <= 0)
        return;
    --node->rain.pool.availableCount;
    ++node->rain.pool.activeCount;
    particle->flags = 0x80000000U;
    particle->update = UpdatePrismRain;
    particle->position.y += node->u.bounds.maximumY - node->u.bounds.minimumY;
}

static void UpdatePrismRain(WeatherSnowParticle *particle, WeatherNodeData *node) {
    WeatherSnowPrism *prism;
    int32_t index;
    particle->position.x += particle->velocity.x + node->rain.frameVelocity.x;
    particle->position.z += particle->velocity.z + node->rain.frameVelocity.z;
    prism = ((WeatherSnowPrism *)(node));
    for (index = 0; index < 4; ++index) {
        const int32_t next = (index + 1) & 3;
        const float z = index == 3 ? prism->lastCornerZ : node->u.prismBounds.cornerZ[index];
        const float nextZ = next == 3 ? prism->lastCornerZ : node->u.prismBounds.cornerZ[next];
        const float cross = (nextZ - z) * (particle->position.x - node->u.prismBounds.cornerX[index]) -
            (node->u.prismBounds.cornerX[next] - node->u.prismBounds.cornerX[index]) * (particle->position.z - z);
        if (cross > 0.0f) {
            particle->flags = 0x40000000U;
            particle->update = EFFE_SpawnPrismRain;
            --node->rain.pool.activeCount;
            return;
        }
    }
    particle->position.y += node->rain.velocity.y;
    if (particle->position.y > node->u.bounds.maximumY) {
        particle->position.y -= node->u.bounds.maximumY - node->u.bounds.minimumY;
    } else if (particle->position.y < node->u.bounds.minimumY) {
        particle->flags = 0x40000000U;
        particle->update = RespawnPrismRain;
        --node->rain.pool.activeCount;
    }
}

#endif

void EFFE_SpawnCameraRain(WeatherSnowParticle *particle, WeatherNodeData *node) {
    SpawnCameraRain(particle, node, false);
}

void EFFE_SpawnVolumeRain(WeatherSnowParticle *particle, WeatherNodeData *node) {
    if (node->rain.pool.availableCount <= 0)
        return;
    --node->rain.pool.availableCount;
    ++node->rain.pool.activeCount;
    particle->flags = 0x80000000U;
    particle->update = UpdateVolumeRain;
    particle->position.x = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionX, node->u.bounds.minimumX);
    particle->position.y = node->u.bounds.maximumY - (node->rain.fallHeight * RandomFloat()) * (SHENMUE_IS_S1 ? 8.0f : 1.0f);
    particle->position.z = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionZ, node->u.bounds.minimumZ);
    particle->velocity.x = node->rain.velocityRange.x * RandomFloat() - node->rain.velocityRange.x * 0.5f + node->rain.velocity.x;
    particle->velocity.z = node->rain.velocityRange.z * RandomFloat() - node->rain.velocityRange.z * 0.5f + node->rain.velocity.z;
}

void EFFE_SpawnClippedCameraRain(WeatherSnowParticle *particle, WeatherNodeData *node) {
    SpawnCameraRain(particle, node, true);
}
#endif

void EFFE_FreeCaraRain(WeatherCaraData *camera) {
    EFFE_FreeRainPool(camera->rainPrimary);
#if SHENMUE_IS_S1
    camera->rainPrimary = nullptr;
#endif
    EFFE_FreeRainPool(camera->rainSecondary);
#if SHENMUE_IS_S1
    camera->rainSecondary = nullptr;
#endif
}

void EFFE_FreeCaraSnow(WeatherCaraData *camera) {
    EFFE_FreeSnowPool(camera->snowPrimary);
#if SHENMUE_IS_S1
    camera->snowPrimary = nullptr;
#endif
    EFFE_FreeSnowPool(camera->snowSecondary);
#if SHENMUE_IS_S1
    camera->snowSecondary = nullptr;
#endif
}

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
void EFFE_FreeCaraRipple(camera)
WeatherCaraData *camera;
{
    EFFE_FreeRipplePool(camera->windSystem);
    camera->windSystem = nullptr;
}
#endif

void EFFE_SetCaraRainClip(camera, c0, c1, c2, c3, minimumY, maximumY)
WeatherCaraData *camera; const Vector2 *c0; const Vector2 *c1; const Vector2 *c2; const Vector2 *c3; float minimumY; float maximumY;
{
    EFFE_SetVolumeClip(camera->rainPrimary, c0, c1, c2, c3, minimumY, maximumY);
    EFFE_SetVolumeClip(camera->rainSecondary, c0, c1, c2, c3, minimumY, maximumY);
}

#if SHENMUE_IS_S1
void EFFE_SetCaraRainSecondaryClip(camera, c0, c1, c2, c3, minimumY, maximumY)
WeatherCaraData *camera; const Vector2 *c0; const Vector2 *c1; const Vector2 *c2; const Vector2 *c3; float minimumY; float maximumY;
{
    EFFE_SetVolumeSecondaryClip(camera->rainPrimary, c0, c1, c2, c3, minimumY, maximumY);
    EFFE_SetVolumeSecondaryClip(camera->rainSecondary, c0, c1, c2, c3, minimumY, maximumY);
}
#endif

void EFFE_SetCaraSnowClip(camera, c0, c1, c2, c3, minimumY, maximumY)
WeatherCaraData *camera; const Vector2 *c0; const Vector2 *c1; const Vector2 *c2; const Vector2 *c3; float minimumY; float maximumY;
{
    EFFE_SetSnowSphereClip(camera->snowPrimary, c0, c1, c2, c3, minimumY, maximumY);
    EFFE_SetSnowSphereClip(camera->snowSecondary, c0, c1, c2, c3, minimumY, maximumY);
}

#if SHENMUE_IS_S1
void EFFE_SetCaraSnowSecondaryClip(camera, c0, c1, c2, c3, minimumY, maximumY)
WeatherCaraData *camera; const Vector2 *c0; const Vector2 *c1; const Vector2 *c2; const Vector2 *c3; float minimumY; float maximumY;
{
    EFFE_SetSnowSphereSecondaryClip(camera->snowPrimary, c0, c1, c2, c3, minimumY, maximumY);
    EFFE_SetSnowSphereSecondaryClip(camera->snowSecondary, c0, c1, c2, c3, minimumY, maximumY);
}
#endif

void EFFE_SetCaraWindClip(camera, c0, c1, c2, c3, minimumY, maximumY)
WeatherCaraData *camera; const Vector2 *c0; const Vector2 *c1; const Vector2 *c2; const Vector2 *c3; float minimumY; float maximumY;
{
    EFFE_SetVolumeClip(camera->windSystem, c0, c1, c2, c3, minimumY, maximumY);
    EFFE_SetVolumeClip(camera->windSecondary, c0, c1, c2, c3, minimumY, maximumY);
}

#if SHENMUE_IS_S1
void EFFE_SetCaraWindSecondaryClip(camera, c0, c1, c2, c3, minimumY, maximumY)
WeatherCaraData *camera; const Vector2 *c0; const Vector2 *c1; const Vector2 *c2; const Vector2 *c3; float minimumY; float maximumY;
{
    EFFE_SetVolumeSecondaryClip(camera->windSystem, c0, c1, c2, c3, minimumY, maximumY);
    EFFE_SetVolumeSecondaryClip(camera->windSecondary, c0, c1, c2, c3, minimumY, maximumY);
}
#endif

#if SHENMUE_IS_DEMO

void EFFE_SpawnPrismRain(WeatherSnowParticle *particle, WeatherNodeData *node) {
    float firstArea;
    WeatherSnowTriangle *triangle;
    float x;
    float z;
    WeatherSnowPrism * prism;
     float firstCross;

    if (node->rain.pool.availableCount <= 0)
        return;
    --node->rain.pool.availableCount;
    ++node->rain.pool.activeCount;
    prism = ((WeatherSnowPrism *)(node));
    firstArea = prism->triangles[0].area / node->volume;
    triangle = &(prism->triangles[firstArea > RandomFloat() ? 0 : 1]);
    x = triangle->extentX * RandomFloat();
    z = triangle->extentZ * RandomFloat();
    firstCross = ((triangle->extentZ - triangle->cornerZ) * (x - triangle->extentX) - (triangle->cornerX - triangle->extentX) * (z - triangle->cornerZ)) *
        triangle->extentZ;
    if (firstCross > 0.0f) {
        x = triangle->extentX - x + triangle->cornerX;
        z = triangle->cornerZ - z + triangle->extentZ;
    } else {
        const float cross = SHEN_FMA(triangle->extentX, z - triangle->extentZ, -triangle->extentZ * (x - triangle->extentX));
        if (cross * triangle->extentZ > 0.0f) {
            x = triangle->cornerX - x;
            z = triangle->extentZ - z;
        }
    }
    particle->position.x = SHEN_FMA(x, triangle->sine, triangle->cosine * z) + triangle->originX;
    particle->position.y = node->u.bounds.maximumY - (node->rain.fallHeight * RandomFloat()) * (SHENMUE_IS_S1 ? 8.0f : 1.0f);
    particle->position.z = (triangle->sine * z - x * triangle->cosine) + triangle->originZ;
    particle->flags = 0x80000000U;
    particle->update = UpdatePrismRain;
    particle->velocity.x = node->rain.velocityRange.x * RandomFloat() - node->rain.velocityRange.x * 0.5f + node->rain.velocity.x;
    particle->velocity.z = node->rain.velocityRange.z * RandomFloat() - node->rain.velocityRange.z * 0.5f + node->rain.velocity.z;
}

#endif

#endif
