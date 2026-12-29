#include "shenmue_dc.h"
#include "s1/task/weather_utils_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/task/effe_weather_dc.h"
#include "s1/collision_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include "platform/dc/weather_texture_dc.h"
#include <mathf.h>
#include <string.h>
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include <stdlib.h>
#endif

typedef void (*RippleCallback)(WeatherRippleParticle *, WeatherNodeData *);
static void SpawnPrismRipple(WeatherRippleParticle *, WeatherNodeData *);
static void SpawnVolumeRipple(WeatherRippleParticle *, WeatherNodeData *);
static void SpawnCameraRipple(WeatherRippleParticle *, WeatherNodeData *);
static void SpawnClippedCameraRipple(WeatherRippleParticle *, WeatherNodeData *);
static void UpdateVolumeRipple(WeatherRippleParticle *, WeatherNodeData *);
static void UpdatePrismRipple(WeatherRippleParticle *, WeatherNodeData *);
static void UpdateCameraRipple(WeatherRippleParticle *, WeatherNodeData *);
static void UpdateClippedCameraRipple(WeatherRippleParticle *, WeatherNodeData *);
static void ReprobeCameraRipple(WeatherRippleParticle *, WeatherNodeData *);
static void ReprobeClippedCameraRipple(WeatherRippleParticle *, WeatherNodeData *);

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
static void AcceptRippleImpact(WeatherRippleParticle *particle, WeatherNodeData *node, RippleCallback update);
static void RestartRippleCycle(WeatherRippleParticle *particle, WeatherNodeData *node, RippleCallback spawn);

#define PROBE_RIPPLE_IMPACT(p, weather, reject) \
    do { \
        float front, back, right, left; \
        (weather)->ripple.collisionProbe.node.position.x = (p)->position.x; \
        (weather)->ripple.collisionProbe.node.position.z = (p)->position.z; \
        COLS_SelectCharacterMapQuery(&(weather)->ripple.collisionProbe.node); \
        (weather)->ripple.collisionProbe.node.position.z = (p)->position.z + 0.45f; \
        COLS_FindHighestLocalHeight(&(weather)->ripple.collisionProbe.node.position, 0.0f, 0.0f, &front); \
        (weather)->ripple.collisionProbe.node.position.z = (p)->position.z - 0.45f; \
        COLS_FindHighestLocalHeight(&(weather)->ripple.collisionProbe.node.position, 0.0f, 0.0f, &back); \
        front -= back; \
        (p)->angleX = ArcTan2Fixed(-front, 0.5f); \
        if (abs((int16_t)(p)->angleX) > 0x1000) \
            reject; \
        (weather)->ripple.collisionProbe.node.position.x = (p)->position.x + 0.45f; \
        (weather)->ripple.collisionProbe.node.position.z = (p)->position.z; \
        COLS_FindHighestLocalHeight(&(weather)->ripple.collisionProbe.node.position, 0.0f, 0.0f, &right); \
        (weather)->ripple.collisionProbe.node.position.x = (p)->position.x - 0.45f; \
        COLS_FindHighestLocalHeight(&(weather)->ripple.collisionProbe.node.position, 0.0f, 0.0f, &left); \
        right -= left; \
        (p)->angleY = -ArcTan2Fixed(right, 0.5f); \
        if (abs((int16_t)(p)->angleY) > 0x1000) \
            reject; \
        (weather)->ripple.collisionProbe.node.position.x = (p)->position.x; \
        COLS_FindHighestLocalHeight(&(weather)->ripple.collisionProbe.node.position, 0.0f, 0.0f, &(p)->position.y); \
        (p)->position.y += 0.02f; \
        (p)->angleX -= 0x4000; \
    } while (0)

#define START_RIPPLE_CYCLE(p, weather) \
    do { \
        int32_t index; \
        (p)->scale = 0.5f; \
        (p)->maximumScale = RandomFloat() + 1.0f; \
        index = (int32_t)((p)->maximumScale * 16.0f); \
        (p)->scale *= g_rainVisualBlend; \
        (p)->maximumScale *= g_rainVisualBlend; \
        (p)->colour = (weather)->ripple.colourRamp + index; \
    } while (0)

#define RIPPLE_EDGE_INSIDE(p, edges, xs, zs, i) \
    ((edges)[i].x * ((p)->position.x - (xs)[i]) - (edges)[i].y * ((p)->position.z - (zs)[i]) < 0.0f)
#define RIPPLE_INSIDE(p, edges, xs, zs) \
    (RIPPLE_EDGE_INSIDE(p, edges, xs, zs, 0) && RIPPLE_EDGE_INSIDE(p, edges, xs, zs, 1) && \
     RIPPLE_EDGE_INSIDE(p, edges, xs, zs, 2) && RIPPLE_EDGE_INSIDE(p, edges, xs, zs, 3))

static void SpawnVolumeRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    Vector3 *position;
    if (node->ripple.pool.activeCount >= node->ripple.pool.availableCount)
        return;
    position = &particle->position;
    position->x = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionX, node->u.bounds.minimumX);
    position->z = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionZ, node->u.bounds.minimumZ);
    AcceptRippleImpact(particle, node, UpdateVolumeRipple);
}

static void UpdateVolumeRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    Vector3 *position = &particle->position;
    if (!(particle->scale > particle->maximumScale)) {
        if (!(node->ripple.cameraEyeY > position->y)) {
            particle->flags = 0x40000000U;
            return;
        }
        particle->scale += g_rainSpawnScale;
        --particle->colour;
        particle->flags = 0x80000000U;
    } else {
        RestartRippleCycle(particle, node, SpawnVolumeRipple);
    }
}

static void SpawnCameraRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    Vector3 *position;
    if (node->ripple.pool.activeCount >= node->ripple.pool.availableCount)
        return;
    position = &particle->position;
    position->x = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionY, node->u.bounds.minimumX);
    position->z = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionY, node->u.bounds.minimumZ);
    AcceptRippleImpact(particle, node, UpdateCameraRipple);
}

static void ReprobeCameraRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    if (node->ripple.pool.activeCount < node->ripple.pool.availableCount) {
        PROBE_RIPPLE_IMPACT(particle, node, goto retry);
        particle->update = UpdateCameraRipple;
        return;
    }
retry:
    --node->ripple.pool.activeCount;
    particle->update = SpawnCameraRipple;
}

static void UpdateCameraRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    Vector3 *position = &particle->position;
    if (particle->scale < particle->maximumScale) {
        particle->scale += g_rainSpawnScale;
        --particle->colour;
        particle->flags = 0x40000000U;
        if (position->x > node->u.bounds.maximumX)
            position->x -= node->u.bounds.dimensionY;
        else if (position->x < node->u.bounds.minimumX)
            position->x += node->u.bounds.dimensionY;
        else if (position->z > node->u.bounds.maximumZ)
            position->z -= node->u.bounds.dimensionY;
        else if (position->z < node->u.bounds.minimumZ)
            position->z += node->u.bounds.dimensionY;
        else {
            if (node->ripple.cameraEyeY > position->y)
                particle->flags = 0x80000000U;
            return;
        }
        particle->update = ReprobeCameraRipple;
    } else {
        RestartRippleCycle(particle, node, SpawnCameraRipple);
    }
}

static void SpawnClippedCameraRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    Vector3 *position;
    if (node->ripple.pool.activeCount >= node->ripple.pool.availableCount)
        return;
    position = &particle->position;
    position->x = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionY, node->u.bounds.minimumX);
    position->z = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionY, node->u.bounds.minimumZ);
    AcceptRippleImpact(particle, node, UpdateClippedCameraRipple);
}

static void ReprobeClippedCameraRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    if (node->ripple.pool.activeCount < node->ripple.pool.availableCount) {
        PROBE_RIPPLE_IMPACT(particle, node, goto retry);
        particle->update = UpdateClippedCameraRipple;
        return;
    }
retry:
    --node->ripple.pool.activeCount;
    particle->update = SpawnClippedCameraRipple;
}

static void UpdateClippedCameraRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    Vector3 *position = &particle->position;
    const WeatherClippedVolume *clip = (const WeatherClippedVolume *)node;
    if (particle->scale < particle->maximumScale) {
        particle->scale += g_rainSpawnScale;
        --particle->colour;
        particle->flags = 0x40000000U;
        if (position->x > node->u.bounds.maximumX)
            position->x -= node->u.bounds.dimensionY;
        else if (position->x < node->u.bounds.minimumX)
            position->x += node->u.bounds.dimensionY;
        else if (position->z > node->u.bounds.maximumZ)
            position->z -= node->u.bounds.dimensionY;
        else if (position->z < node->u.bounds.minimumZ)
            position->z += node->u.bounds.dimensionY;
        else {
            if (!(node->ripple.cameraEyeY > position->y))
                return;
            particle->flags = 0x80000000U;
            if (RIPPLE_INSIDE(particle, clip->clipEdgePerpendicular, clip->clipCornerX, clip->clipCornerZ) ||
                RIPPLE_INSIDE(particle, clip->secondaryClip.edgePerpendicular, clip->secondaryClip.cornerX, clip->secondaryClip.cornerZ))
                particle->flags = 0x40000000U;
            return;
        }
        particle->update = ReprobeClippedCameraRipple;
    } else {
        RestartRippleCycle(particle, node, SpawnClippedCameraRipple);
    }
}

static void AcceptRippleImpact(WeatherRippleParticle *particle, WeatherNodeData *node, RippleCallback update) {
    PROBE_RIPPLE_IMPACT(particle, node, return);
    ++node->ripple.pool.activeCount;
    particle->update = update;
    START_RIPPLE_CYCLE(particle, node);
}

static void RestartRippleCycle(WeatherRippleParticle *particle, WeatherNodeData *node, RippleCallback spawn) {
    if (node->ripple.pool.activeCount >= node->ripple.pool.availableCount) {
        --node->ripple.pool.activeCount;
        particle->update = spawn;
        particle->flags = 0x40000000U;
    } else {
        START_RIPPLE_CYCLE(particle, node);
    }
}

#undef RIPPLE_INSIDE
#undef RIPPLE_EDGE_INSIDE
#undef START_RIPPLE_CYCLE
#undef PROBE_RIPPLE_IMPACT
#else
static void BeginRippleCycle(WeatherRippleParticle *particle, const WeatherNodeData *node) {
    particle->scale = 0.5f;
    particle->maximumScale = SHEN_FMA(1.0f, RandomFloat(), 1.0f);
    particle->colour = node->ripple.colourRamp + ((int32_t)((particle->maximumScale * 32.0f) / 2.0f));
#if SHENMUE_IS_S1
    particle->scale *= g_rainVisualBlend;
    particle->maximumScale *= g_rainVisualBlend;
#endif
}

static void RestartRippleCycle(WeatherRippleParticle *particle, WeatherNodeData *node, RippleCallback spawn) {
    if (node->ripple.pool.activeCount >= node->ripple.pool.availableCount) {
        --node->ripple.pool.activeCount;
        particle->update = spawn;
        particle->flags = 0x40000000U;
    } else {
        BeginRippleCycle(particle, node);
    }
}

static bool ProbeRippleImpact(WeatherRippleParticle *particle, WeatherNodeData *node) {
    float offset;
    float front, back, right, left;
    int32_t xAngle;
    int32_t yAngle;
#if SHENMUE_IS_S1
    CharacterIdTransform *probe = &(node->ripple.collisionProbe);
    Vector3 *position = &(probe->node.position);
#else
    CharacterNodePrefix *probe = &(node->ripple.collisionProbe);
    Vector3 *position = &(probe->localPosition);
#endif
    position->x = particle->position.x;
    position->z = particle->position.z;
#if SHENMUE_IS_S1
    COLS_SelectCharacterMapQuery(&probe->node);
#else
    COLS_SelectCharacterMapQuery(&(*probe));
#endif
    offset = 0.45f;
    position->z = particle->position.z + offset;
    FindHighestPointBelow100ForIKMotion(position, 0.0f, 0.0f, &(front));
    position->z = particle->position.z - offset;
    FindHighestPointBelow100ForIKMotion(position, 0.0f, 0.0f, &(back));
    particle->angleX = ((int32_t)(ArcTan2Fixed(-(front - back), 0.5f)));
    xAngle = ((int16_t)(particle->angleX));
    if ((xAngle < 0 ? -xAngle : xAngle) > 0x1000)
        return false;
    position->x = particle->position.x + offset;
    position->z = particle->position.z;
    FindHighestPointBelow100ForIKMotion(position, 0.0f, 0.0f, &(right));
    position->x = particle->position.x - offset;
    FindHighestPointBelow100ForIKMotion(position, 0.0f, 0.0f, &(left));
    particle->angleY = -((int32_t)(ArcTan2Fixed(right - left, 0.5f)));
    yAngle = ((int16_t)(particle->angleY));
    if ((yAngle < 0 ? -yAngle : yAngle) > 0x1000)
        return false;
    position->x = particle->position.x;
    FindHighestPointBelow100ForIKMotion(position, 0.0f, 0.0f, &(particle->position.y));
    particle->position.y += 0.01f;
    particle->angleX -= 0x4000;
    return true;
}

static void AcceptRippleImpact(WeatherRippleParticle *particle, WeatherNodeData *node, RippleCallback update) {
    if (!ProbeRippleImpact(particle, node))
        return;
    ++node->ripple.pool.activeCount;
    particle->update = update;
    BeginRippleCycle(particle, node);
}

static void SpawnVolumeRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    if (node->ripple.pool.activeCount >= node->ripple.pool.availableCount)
        return;
    particle->position.x = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionX, node->u.bounds.minimumX);
    particle->position.z = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionZ, node->u.bounds.minimumZ);
    AcceptRippleImpact(particle, node, UpdateVolumeRipple);
}

#if SHENMUE_IS_DEMO
static void SpawnPrismRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    WeatherSnowPrism *prism;
    float firstArea;
    WeatherSnowTriangle *triangle;
    float x;
    float z;
     float firstCross;

    if (node->ripple.pool.activeCount >= node->ripple.pool.availableCount)
        return;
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
    particle->position.z = (triangle->sine * z - x * triangle->cosine) + triangle->originZ;
    AcceptRippleImpact(particle, node, UpdatePrismRipple);
}

#endif

static void SpawnCameraRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    if (node->ripple.pool.activeCount >= node->ripple.pool.availableCount)
        return;
    particle->position.x = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionY, node->u.bounds.minimumX);
    particle->position.z = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionY, node->u.bounds.minimumZ);
    AcceptRippleImpact(particle, node, UpdateCameraRipple);
}

static void SpawnClippedCameraRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    if (node->ripple.pool.activeCount >= node->ripple.pool.availableCount)
        return;
    particle->position.x = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionY, node->u.bounds.minimumX);
    particle->position.z = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionY, node->u.bounds.minimumZ);
    AcceptRippleImpact(particle, node, UpdateClippedCameraRipple);
}

static void ReprobeRipple(WeatherRippleParticle *particle, WeatherNodeData *node, RippleCallback spawn, RippleCallback update) {
    if (node->ripple.pool.activeCount >= node->ripple.pool.availableCount || !ProbeRippleImpact(particle, node)) {
        --node->ripple.pool.activeCount;
        particle->update = spawn;
    } else {
        particle->update = update;
    }
}

static void ReprobeCameraRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    ReprobeRipple(particle, node, SpawnCameraRipple, UpdateCameraRipple);
}

static void ReprobeClippedCameraRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    ReprobeRipple(particle, node, SpawnClippedCameraRipple, UpdateClippedCameraRipple);
}

static void UpdateVolumeRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    if (particle->scale > particle->maximumScale) {
        RestartRippleCycle(particle, node, SpawnVolumeRipple);
    } else if (!(node->ripple.cameraEyeY > particle->position.y)) {
        particle->flags = 0x40000000U;
    } else {
#if SHENMUE_IS_S1
        particle->scale += g_rainSpawnScale;
#else
        particle->scale += 0.049999997f;
#endif
        --particle->colour;
        particle->flags = 0x80000000U;
    }
}

#if SHENMUE_IS_DEMO
static void UpdatePrismRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    if (particle->scale > particle->maximumScale) {
        RestartRippleCycle(particle, node, SpawnPrismRipple);
    } else if (!(node->ripple.cameraEyeY > particle->position.y)) {
        particle->flags = 0x40000000U;
    } else {
        particle->scale += 0.049999997f;
        --particle->colour;
        particle->flags = 0x80000000U;
    }
}

#endif

static bool AdvanceCameraRipple(WeatherRippleParticle *particle, WeatherNodeData *node, RippleCallback reprobe) {
    float span;
#if SHENMUE_IS_S1
    particle->scale += g_rainSpawnScale;
#else
    particle->scale += 0.049999997f;
#endif
    --particle->colour;
    particle->flags = 0x40000000U;
    span = node->u.bounds.dimensionY;
    if (particle->position.x > node->u.bounds.maximumX)
        particle->position.x -= span;
    else if (particle->position.x < node->u.bounds.minimumX)
        particle->position.x += span;
    else if (particle->position.z > node->u.bounds.maximumZ)
        particle->position.z -= span;
    else if (particle->position.z < node->u.bounds.minimumZ)
        particle->position.z += span;
    else
        return false;
    particle->update = reprobe;
    return true;
}

static void UpdateCameraRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
    if (!(particle->maximumScale > particle->scale)) {
        RestartRippleCycle(particle, node, SpawnCameraRipple);
    } else if (!AdvanceCameraRipple(particle, node, ReprobeCameraRipple) && node->ripple.cameraEyeY > particle->position.y) {
        particle->flags = 0x80000000U;
    }
}

static void UpdateClippedCameraRipple(WeatherRippleParticle *particle, WeatherNodeData *node) {
int32_t index;
#if SHENMUE_IS_S1
    const WeatherClippedVolume *clip;
#endif
#if SHENMUE_IS_S1
    bool primary;
    bool secondary;
#endif
    if (!(particle->maximumScale > particle->scale)) {
        RestartRippleCycle(particle, node, SpawnClippedCameraRipple);
        return;
    }
    if (AdvanceCameraRipple(particle, node, ReprobeClippedCameraRipple) || !(node->ripple.cameraEyeY > particle->position.y))
        return;
    particle->flags = 0x80000000U;
#if SHENMUE_IS_S1
    clip = ((const WeatherClippedVolume *)(node));
    primary = true;
    secondary = true;
    for (index = 0; index < 4; ++index) {
        const float cross = clip->clipEdgePerpendicular[index].x * (particle->position.x - clip->clipCornerX[index]) -
            clip->clipEdgePerpendicular[index].y * (particle->position.z - clip->clipCornerZ[index]);
        if (!(cross < 0.0f)) {
            primary = false;
            break;
        }
    }
    if (!primary) {
        int32_t index;
        for (index = 0; index < 4; ++index) {
            const float cross = clip->secondaryClip.edgePerpendicular[index].x * (particle->position.x - clip->secondaryClip.cornerX[index]) -
                clip->secondaryClip.edgePerpendicular[index].y * (particle->position.z - clip->secondaryClip.cornerZ[index]);
            if (!(cross < 0.0f)) {
                secondary = false;
                break;
            }
        }
    }
    if (primary || secondary)
        particle->flags = 0x40000000U;
#else
    {
const WeatherClippedVolume *clip = ((const WeatherClippedVolume *)(node));
    { int32_t index = 0;
for (; index < 4; ++index) {
        const int32_t next = (index + 1) & 3;
        const float cross = (clip->clipCornerZ[next] - clip->clipCornerZ[index]) * (particle->position.x - clip->clipCornerX[index]) -
            (clip->clipCornerX[next] - clip->clipCornerX[index]) * (particle->position.z - clip->clipCornerZ[index]);
        if (!(cross < 0.0f))
            return;
    }
}
    particle->flags = 0x40000000U;
#endif

#if SHENMUE_IS_S1
#else
}
#endif
}
#endif

static void BindRippleTexture(WeatherNodeData *node, const void *pixels) {
    const NJS_TEXSURFACE *surface;
    const uint32_t *dimensions;
    int32_t widthBits;
    int32_t heightBits;
    uint32_t value;
    uint32_t size;
    uint32_t flags;
    uint32_t texture;
    uint32_t materialFlags;
#if SHENMUE_IS_S1
    node->ripple.textureReference = GetWeatherTextureSurface(1);
#else
    node->ripple.textureReference = CreateCachedTextureSurface(128, 128, 258, pixels, 1);
#endif
    if (!node->ripple.textureReference)
        return;
    surface = ((const NJS_TEXSURFACE *)(node->ripple.textureReference));
#if SHENMUE_IS_S1
    dimensions = GetWeatherTextureDimensions(1);
#else
    dimensions = GetCachedTextureDimensions(1);
#endif
    widthBits = 0;
    heightBits = 0;
    for (value = dimensions[0]; value; value >>= 1)
        ++widthBits;
    for (value = dimensions[1]; value; value >>= 1)
        ++heightBits;
    widthBits -= 4;
    heightBits -= 4;
    size = (((uint32_t)(widthBits * 8)) & ~7U) | ((uint32_t)(heightBits));
    flags = surface->fSurfaceFlags;
    texture = (((flags & 1U) << 31) & 0xbfffffffU) | ((flags & 8U) << 27);
    texture = (texture & 0xc7ffffffU) | (surface->PixelFormat & 0x38000000U);
    texture = (texture & 0xfbffffffU) | ((~flags & 4U) << 24);
    texture = (texture & 0xfdffffffU) | ((flags & 16U) << 21);
    texture = (texture & 0xfeffffffU) | ((flags & 2U) << 23);
#if SHENMUE_IS_S1
    texture = (texture & 0xff800000U) | ((uint32_t)(((int32_t)(surface->pSurface)) >> 3));
    materialFlags = 0x8000000aU;
#else
    texture = (texture & 0xff800000U) | (((uint32_t)(surface->pSurface)) >> 3);
    materialFlags = 0x80000002U | ((uint32_t)(widthBits * 8));
#endif
    node->ripple.material.flags = materialFlags;
    node->ripple.material.isp = 0x8a800000U;
    node->ripple.material.tsp = 0x940242c0U | size;
    node->ripple.material.texture = texture;
    node->ripple.flags |= 0x04000000U;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
static void InitializeRippleMaterial(WeatherNodeData *node, RippleCallback spawn);

void EFFE_InitializeVolumeRippleMaterial(WeatherNodeData *node) {
    InitializeRippleMaterial(node, SpawnVolumeRipple);
}

void EFFE_InitializeCameraRippleMaterial(WeatherNodeData *node) {
    InitializeRippleMaterial(node, SpawnCameraRipple);
}

void EFFE_InitializeClippedCameraRippleMaterial(WeatherNodeData *node) {
    InitializeRippleMaterial(node, SpawnClippedCameraRipple);
}
#endif

static void InitializeRippleMaterial(WeatherNodeData *node, RippleCallback spawn) {
    WeatherRippleParticle *particles;
    const MapControlData *control;
    int32_t index;
    node->ripple.material.flags = 0x80000002U;
    node->ripple.material.isp = 0x8a800000U;
    node->ripple.material.tsp = 0x208000c0U;
    node->ripple.material.texture = 0;
    node->ripple.flags = 0x82000000U;
    particles = ((WeatherRippleParticle *)(node->ripple.pool.records));
    for (index = 0; index < node->ripple.pool.capacity; ++index)
        {
            particles[index].flags = 0x40000000U;
            particles[index].update = spawn;
        }
#if SHENMUE_IS_S1
    BindRippleTexture(node, nullptr);
#else
    if (GetCachedTextureSurface(1)) {
        BindRippleTexture(node, nullptr);
    } else {
        void *const file = ReadFile("weather", "myhamon9.pvr", SHEN_NAME4('R', 'I', 'P', 'L'));
        BindRippleTexture(node, ((const SHEN_BYTE *)(file)) + 0x1c);
        HLib_FreeTaskDataDefault(((TaskData *)(file)));
    }
#endif
    node->ripple.material.flags |= 0x02000000U;
    node->ripple.material.tsp |= 0x100000U;
    node->ripple.material.tsp = (node->ripple.material.tsp & 0xffffffU) | 0x94000000U;
    node->ripple.flags |= 0x40000000U;
    memset(&node->ripple.collisionProbe, 0, sizeof(node->ripple.collisionProbe));
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    node->ripple.collisionProbe.layer = CHAR_GetLayer(control->ryo);
#if SHENMUE_IS_S1
    node->ripple.collisionProbe.node.position.y = 100.0f;
#else
    node->ripple.collisionProbe.localPosition.y = 100.0f;
#endif
}

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
static void InitializeRipplePool(WeatherNodeData *node, float intensity, RippleCallback spawn) {
    WeatherFixc temporary;
    if (!node || node->ripple.pool.records)
        return;
    if (intensity > g_weatherCameraHeight)
        intensity = g_weatherCameraHeight;
    node->ripple.pool.capacity = ((int32_t)(node->volume * intensity));
    if (!node->ripple.pool.capacity)
        return;
    if (node->ripple.pool.capacity > 600)
        node->ripple.pool.capacity = 600;
    node->ripple.pool.records = HLib_AllocHeapMemBlock(node->ripple.pool.capacity * sizeof(WeatherRippleParticle), SHEN_NAME4('R', 'P', 'L', 'P'));
    node->ripple.pool.activeCount = 0;
    node->ripple.pool.renderCount = 0;
    node->ripple.pool.fade = Weather_AllocateInterpolation();
    node->ripple.pool.availableCount = 0;
    temporary.type = 6;
    temporary.data = node;
    temporary.windLinks = nullptr;
    EFFE_SetWeatherRippleColour(&temporary, 0xa0ffffffU);
#if SHENMUE_IS_S1
    node->ripple.size = 0.14999999f;
#else
    node->ripple.size = 0.19999999f;
#endif
    EFFE_SetWeatherRippleCount(&temporary, 0.0f);
    InitializeRippleMaterial(node, spawn);
}

void EFFE_InitializeRippleSystems(WeatherFixc *weather, float intensity) {
    if (weather->type == 0 || weather->type == 1) {
        WeatherCaraData *const camera = ((WeatherCaraData *)(weather->data));
        if (!camera->windSystem) {
            const Vector3 center = SHEN_ZERO;
            const float extent = (4.0f * TanFixed(camera->fieldOfView / 2)) * 2.0f;
            camera->windSystem = EFFE_AllocateCameraVolume(&center, extent, 1.0f, weather->type == 1);
        }
        InitializeRipplePool(camera->windSystem, intensity, weather->type == 1 ? SpawnClippedCameraRipple : SpawnCameraRipple);
        camera->windSystem->u.bounds.dimensionX = 4.0f;
    } else if (weather->type == 6) {
        InitializeRipplePool(((WeatherNodeData *)(weather->data)), intensity, SpawnVolumeRipple);
#if SHENMUE_IS_DEMO
    } else if (weather->type == 3) {
        InitializeRipplePool(((WeatherNodeData *)(weather->data)), intensity, SpawnPrismRipple);
#endif
    }
}

#endif

#endif
