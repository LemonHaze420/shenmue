#include "shenmue_dc.h"
#include "s1/task/effe_weather_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <mathf.h>

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#pragma inline(SpawnSphereSnow)
static void SpawnSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node, int32_t clipped) {
    float radius;
    float first, second;
    int32_t yaw;
    float random, radial, horizontal;
    float factor;
    int32_t pitch;
    if (((WeatherSnowSphere *)node)->burstCount > 0) {
        --((WeatherSnowSphere *)node)->burstCount;
        radius = ((WeatherSnowSphere *)node)->radius;
        factor = (radius - ((WeatherSnowSphere *)node)->previousRadius) / radius;
        random = factor * RandomFloat();
        random *= RandomFloat();
        random *= RandomFloat();
        radial = (((WeatherSnowSphere *)node)->radius - 0.04f) * (1.0f - random);
    } else {
        if (node->snow.pool.availableCount <= node->snow.pool.activeCount)
            return;
        radial = ((WeatherSnowSphere *)node)->radius - 0.04f;
        random = RandomFloat();
        random *= RandomFloat();
        random *= RandomFloat();
        radial *= 1.0f - random;
    }
    ++node->snow.pool.activeCount;
    if (!clipped) {
        particle->flags = 0x40000000U;
        particle->update = EFFE_UpdateSphereSnow;
    }
    first = RandomFloat();
    second = RandomFloat();
    yaw = (int32_t)SHEN_FMA(32767.0f, first * (second - 0.5f), 16384.0f);
    if (clipped)
        particle->position.y = CosFixed(yaw) * radial * 1.09999991f;
    else
        particle->position.y = CosFixed(yaw) * radial;
    horizontal = SinFixed(yaw) * radial;
    pitch = RandomInt() * 2;
    particle->position.x = SinFixed(pitch) * horizontal;
    particle->position.z = CosFixed(pitch) * horizontal;
    particle->position.x += node->u.snowCenters.current.x;
    particle->position.y += node->u.snowCenters.current.y;
    particle->position.z += node->u.snowCenters.current.z;
    if (clipped) {
        particle->velocity.x = SHEN_FMA(RandomFloat(), node->snow.velocityRange.x, ((const WeatherClippedSnowSphere *)node)->velocityMinimum.x);
        particle->velocity.y = SHEN_FMA(RandomFloat(), node->snow.velocityRange.y, ((const WeatherClippedSnowSphere *)node)->velocityMinimum.y);
        particle->velocity.z = SHEN_FMA(RandomFloat(), node->snow.velocityRange.z, ((const WeatherClippedSnowSphere *)node)->velocityMinimum.z);
        particle->flags = 0x40000000U;
        particle->update = EFFE_UpdateClippedSphereSnow;
    } else {
        particle->velocity.x = node->snow.velocityRange.x * RandomFloat() - node->snow.velocityRange.x * 0.5f + node->snow.velocity.x;
        particle->velocity.y = node->snow.velocityRange.y * RandomFloat() - node->snow.velocityRange.y * 0.5f + node->snow.velocity.y;
        particle->velocity.z = node->snow.velocityRange.z * RandomFloat() - node->snow.velocityRange.z * 0.5f + node->snow.velocity.z;
    }
}

void EFFE_SpawnSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    SpawnSphereSnow(particle, node, false);
}

void EFFE_SpawnClippedSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    SpawnSphereSnow(particle, node, true);
}

void EFFE_UpdateSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    float dx, dy, dz;
    float distance;
    particle->flags = 0xc0000000U;
    particle->position.x += particle->velocity.x + node->snow.cameraPush.x;
    particle->position.y += particle->velocity.y;
    particle->position.z += particle->velocity.z + node->snow.cameraPush.z;
    dx = particle->position.x - node->u.snowCenters.current.x;
    dy = particle->position.y - node->u.snowCenters.current.y;
    dz = particle->position.z - node->u.snowCenters.current.z;
    distance = dx * dx + dy * dy + dz * dz;
    if (distance > ((WeatherSnowSphere *)node)->previousRadiusSquared) {
        particle->position.x = node->u.snowCenters.reflection.x - particle->position.x + particle->velocity.x + node->snow.cameraPush.x;
        particle->position.y = node->u.snowCenters.reflection.y - particle->position.y + particle->velocity.y;
        particle->position.z = node->u.snowCenters.reflection.z - particle->position.z + particle->velocity.z + node->snow.cameraPush.z;
        dx = particle->position.x - node->u.snowCenters.current.x;
        dy = particle->position.y - node->u.snowCenters.current.y;
        dz = particle->position.z - node->u.snowCenters.current.z;
        distance = dx * dx + dy * dy + dz * dz;
        if (!(((WeatherSnowSphere *)node)->radiusSquared > distance)) {
            particle->flags = 0x40000000U;
            particle->update = EFFE_SpawnSphereSnow;
            --node->snow.pool.activeCount;
        }
    } else if (((WeatherSnowSphere *)node)->previousRadiusSquared > ((WeatherSnowSphere *)node)->radiusSquared) {
        if (!(((WeatherSnowSphere *)node)->radiusSquared > distance)) {
            particle->flags = 0x40000000U;
            particle->update = EFFE_SpawnSphereSnow;
            --node->snow.pool.activeCount;
        }
    }
}

#define SNOW_EDGE_INSIDE(p, clip, i) \
    ((clip).edgePerpendicular[i].x * ((p)->position.x - (clip).cornerX[i]) - (clip).edgePerpendicular[i].y * ((p)->position.z - (clip).cornerZ[i]) < 0.0f)
#define SNOW_INSIDE(p, clip) \
    (!((p)->position.y > (clip).maximumY || (p)->position.y < (clip).minimumY) && \
     SNOW_EDGE_INSIDE(p, clip, 0) && SNOW_EDGE_INSIDE(p, clip, 1) && SNOW_EDGE_INSIDE(p, clip, 2) && SNOW_EDGE_INSIDE(p, clip, 3))

void EFFE_UpdateClippedSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    float dx, dy, dz;
    float distance;
    particle->position.x += particle->velocity.x + node->snow.cameraPush.x;
    particle->position.y += particle->velocity.y;
    particle->position.z += particle->velocity.z + node->snow.cameraPush.z;
    dx = particle->position.x - node->u.snowCenters.current.x;
    dy = particle->position.y - node->u.snowCenters.current.y;
    dz = particle->position.z - node->u.snowCenters.current.z;
    distance = dx * dx + dy * dy + dz * dz;
    if (distance > ((WeatherSnowSphere *)node)->previousRadiusSquared) {
        particle->position.x = node->u.snowCenters.reflection.x - particle->position.x + particle->velocity.x + node->snow.cameraPush.x;
        particle->position.y = node->u.snowCenters.reflection.y - particle->position.y + particle->velocity.y;
        particle->position.z = node->u.snowCenters.reflection.z - particle->position.z + particle->velocity.z + node->snow.cameraPush.z;
        dx = particle->position.x - node->u.snowCenters.current.x;
        dy = particle->position.y - node->u.snowCenters.current.y;
        dz = particle->position.z - node->u.snowCenters.current.z;
        distance = dx * dx + dy * dy + dz * dz;
        if (!(((WeatherSnowSphere *)node)->radiusSquared > distance)) {
            particle->flags = 0x40000000U;
            particle->update = EFFE_SpawnClippedSphereSnow;
            --node->snow.pool.activeCount;
            return;
        }
    } else if (((WeatherSnowSphere *)node)->previousRadiusSquared > ((WeatherSnowSphere *)node)->radiusSquared) {
        if (!(((WeatherSnowSphere *)node)->radiusSquared > distance)) {
            particle->flags = 0x40000000U;
            particle->update = EFFE_SpawnClippedSphereSnow;
            --node->snow.pool.activeCount;
            return;
        }
    }
    if (SNOW_INSIDE(particle, ((const WeatherClippedSnowSphere *)node)->clips[0])) {
        particle->flags = 0x40000000U;
        particle->update = EFFE_UpdateClippedSphereSnow;
        return;
    }
    if (SNOW_INSIDE(particle, ((const WeatherClippedSnowSphere *)node)->clips[1])) {
        particle->flags = 0x40000000U;
        particle->update = EFFE_UpdateClippedSphereSnow;
        return;
    }
    particle->flags = 0xc0000000U;
}

#undef SNOW_INSIDE
#undef SNOW_EDGE_INSIDE
#else
static void RandomSnowVelocity(WeatherSnowParticle *particle, const WeatherSnowGroup *snow) {
    particle->velocity.x = snow->velocityRange.x * RandomFloat() - snow->velocityRange.x * 0.5f + snow->velocity.x;
    particle->velocity.y = snow->velocityRange.y * RandomFloat() - snow->velocityRange.y * 0.5f + snow->velocity.y;
    particle->velocity.z = snow->velocityRange.z * RandomFloat() - snow->velocityRange.z * 0.5f + snow->velocity.z;
}

static bool InsideSnowClip(const WeatherClipBounds *clip, const Vector3 *position) {
    int32_t i;
    if (position->y > clip->maximumY || position->y < clip->minimumY)
        return false;
    for (i = 0; i < 4; ++i) {
#if SHENMUE_IS_S1
        const float cross = clip->edgePerpendicular[i].x * (position->x - clip->cornerX[i]) - clip->edgePerpendicular[i].y * (position->z - clip->cornerZ[i]);
#else
        const int32_t next = (i + 1) & 3;
        const float cross =
            (clip->cornerZ[next] - clip->cornerZ[i]) * (position->x - clip->cornerX[i]) - (clip->cornerX[next] - clip->cornerX[i]) * (position->z - clip->cornerZ[i]);
#endif
        if (!(cross < 0.0f))
            return false;
    }
    return true;
}

static void SpawnSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node, bool clipped) {
    float first;
    float second;
    int32_t yaw;
    bool burst;
    float random;
    float radial;
    float horizontal;
    int32_t pitch;
    WeatherSnowSphere *const sphere = ((WeatherSnowSphere *)(node));
    burst = sphere->burstCount > 0;
    if (!burst && node->snow.pool.availableCount <= node->snow.pool.activeCount)
        return;
    ++node->snow.pool.activeCount;
    if (burst)
        --sphere->burstCount;
    particle->flags = 0xc0000000U;
    particle->update = clipped ? EFFE_UpdateClippedSphereSnow : EFFE_UpdateSphereSnow;
#if SHENMUE_IS_DEMO
    first = RandomFloat();
    second = RandomFloat();
    yaw = ((int32_t)(SHEN_FMA(32767.0f, first * (second - 0.5f), 16384.0f)));
#endif
    random = burst ? (sphere->radius - sphere->previousRadius) / sphere->radius : 1.0f;
    random *= RandomFloat();
    random *= RandomFloat();
    random *= RandomFloat();
    radial = (sphere->radius + -0.04f) * (1.0f - random);
#if SHENMUE_IS_S1
    first = RandomFloat();
    second = RandomFloat();
    yaw = ((int32_t)(SHEN_FMA(32767.0f, first * (second - 0.5f), 16384.0f)));
    particle->position.y = CosFixed(yaw) * radial;
    if (clipped)
        particle->position.y *= 1.0999999f;
#else
    particle->position.y = CosFixed(yaw) * radial;
#endif
    horizontal = SinFixed(yaw) * radial;
    pitch = RandomInt() * 2;
    particle->position.x = SinFixed(pitch) * horizontal;
    particle->position.z = CosFixed(pitch) * horizontal;
    particle->position.x += node->u.snowCenters.current.x;
    particle->position.y += node->u.snowCenters.current.y;
    particle->position.z += node->u.snowCenters.current.z;
#if SHENMUE_IS_S1
    if (clipped) {
        const Vector3 *minimum = &(((WeatherClippedSnowSphere *)(node))->velocityMinimum);
        particle->velocity.x = SHEN_FMA(RandomFloat(), node->snow.velocityRange.x, minimum->x);
        particle->velocity.y = SHEN_FMA(RandomFloat(), node->snow.velocityRange.y, minimum->y);
        particle->velocity.z = SHEN_FMA(RandomFloat(), node->snow.velocityRange.z, minimum->z);
        particle->flags = 0x40000000U;
    } else {
        RandomSnowVelocity(particle, &node->snow);
    }
#else
    RandomSnowVelocity(particle, &node->snow);
    if (clipped && InsideSnowClip(&((WeatherClippedSnowSphere *)(node))->clip, &particle->position)) {
        particle->flags = 0x40000000U;
        particle->update = EFFE_SpawnClippedSphereSnow;
        --node->snow.pool.activeCount;
    }
#endif
}

static float SnowDistanceSquared(const Vector3 *position, const Vector3 *center) {
    const float dx = position->x - center->x;
    const float dy = position->y - center->y;
    const float dz = position->z - center->z;
    return SHEN_FMA(dz, dz, SHEN_FMA(dx, dx, dy * dy));
}

static void UpdateSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node, bool clipped) {
    float distance;
    bool retire;
    WeatherSnowSphere *const sphere = ((WeatherSnowSphere *)(node));
#if SHENMUE_IS_S1
    if (!clipped)
        particle->flags = 0xc0000000U;
#endif
    particle->position.x += particle->velocity.x + node->snow.cameraPush.x;
    particle->position.y += particle->velocity.y;
    particle->position.z += particle->velocity.z + node->snow.cameraPush.z;
    distance = SnowDistanceSquared(&particle->position, &node->u.snowCenters.current);
    retire = false;
    if (distance > sphere->previousRadiusSquared) {
        particle->position.x = node->u.snowCenters.reflection.x - particle->position.x + particle->velocity.x + node->snow.cameraPush.x;
        particle->position.y = node->u.snowCenters.reflection.y - particle->position.y + particle->velocity.y;
        particle->position.z = node->u.snowCenters.reflection.z - particle->position.z + particle->velocity.z + node->snow.cameraPush.z;
#if SHENMUE_IS_DEMO
        if (sphere->previousRadiusSquared > sphere->radiusSquared)
#endif
        {
            distance = SnowDistanceSquared(&particle->position, &node->u.snowCenters.current);
            retire = !(sphere->radiusSquared > distance);
        }
    } else if (sphere->previousRadiusSquared > sphere->radiusSquared) {
        retire = !(sphere->radiusSquared > distance);
    }
    if (retire) {
        particle->flags = 0x40000000U;
        particle->update = clipped ? EFFE_SpawnClippedSphereSnow : EFFE_SpawnSphereSnow;
        --node->snow.pool.activeCount;
        return;
    }
    if (clipped) {
#if SHENMUE_IS_S1
        const WeatherClippedSnowSphere *const bucket = ((WeatherClippedSnowSphere *)(node));
        particle->flags =
            InsideSnowClip(&bucket->clips[0], &particle->position) || InsideSnowClip(&bucket->clips[1], &particle->position) ? 0x40000000U : 0xc0000000U;
#else
        particle->flags = InsideSnowClip(&((WeatherClippedSnowSphere *)(node))->clip, &particle->position) ? 0x40000000U : 0x80000000U;
#endif
    }
}

void EFFE_SpawnSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    SpawnSphereSnow(particle, node, false);
}

void EFFE_SpawnClippedSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    SpawnSphereSnow(particle, node, true);
}

void EFFE_UpdateSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    UpdateSphereSnow(particle, node, false);
}

void EFFE_UpdateClippedSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    UpdateSphereSnow(particle, node, true);
}
#endif

void EFFE_SpawnVolumeSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    if (node->snow.pool.availableCount <= 0)
        return;
    --node->snow.pool.availableCount;
    ++node->snow.pool.activeCount;
    particle->flags = 0x80000000U;
    particle->update = EFFE_UpdateVolumeSnow;
    particle->position.x = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionX, node->u.bounds.minimumX);
    particle->position.y = node->u.bounds.maximumY - node->snow.fallHeight * RandomFloat();
    particle->position.z = SHEN_FMA(RandomFloat(), node->u.bounds.dimensionZ, node->u.bounds.minimumZ);
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    particle->velocity.x = node->snow.velocityRange.x * RandomFloat() - node->snow.velocityRange.x * 0.5f + node->snow.velocity.x;
    particle->velocity.y = node->snow.velocityRange.y * RandomFloat() - node->snow.velocityRange.y * 0.5f + node->snow.velocity.y;
    particle->velocity.z = node->snow.velocityRange.z * RandomFloat() - node->snow.velocityRange.z * 0.5f + node->snow.velocity.z;
#else
    RandomSnowVelocity(particle, &node->snow);
#endif
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void EFFE_ResetVolumeSnow(WeatherSnowParticle *particle) {
    particle->flags = 0x40000000U;
    particle->update = EFFE_SpawnVolumeSnow;
}

void EFFE_UpdateVolumeSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    if (!(node->u.bounds.minimumY > particle->position.y)) {
        particle->position.x += particle->velocity.x + node->snow.cameraPush.x;
        particle->position.y += particle->velocity.y;
        particle->position.z += particle->velocity.z + node->snow.cameraPush.z;
        if (particle->position.x > node->u.bounds.maximumX) {
            particle->position.x -= node->u.bounds.dimensionX;
        } else if (particle->position.x < node->u.bounds.minimumX) {
            particle->position.x += node->u.bounds.dimensionX;
        } else if (particle->position.z > node->u.bounds.maximumZ) {
            particle->position.z -= node->u.bounds.dimensionZ;
        } else if (particle->position.z < node->u.bounds.minimumZ) {
            particle->position.z += node->u.bounds.dimensionZ;
        }
    } else {
        particle->flags = 0x40000000U;
        particle->update = EFFE_SpawnVolumeSnow;
        --node->snow.pool.activeCount;
    }
}
#else
void EFFE_UpdateVolumeSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    if (particle->position.y < node->u.bounds.minimumY) {
        particle->flags = 0x40000000U;
        particle->update = EFFE_SpawnVolumeSnow;
        --node->snow.pool.activeCount;
        return;
    }
    particle->position.x += particle->velocity.x + node->snow.cameraPush.x;
    particle->position.y += particle->velocity.y;
    particle->position.z += particle->velocity.z + node->snow.cameraPush.z;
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
#endif

#if SHENMUE_IS_DEMO

void EFFE_SpawnPrismSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    WeatherSnowPrism *prism;
    float firstCross;
    float firstArea;
    WeatherSnowTriangle *triangle;
    float x;
    float z;
    if (node->snow.pool.availableCount <= 0)
        return;
    --node->snow.pool.availableCount;
    ++node->snow.pool.activeCount;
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
    particle->position.y = node->u.bounds.maximumY - node->snow.fallHeight * RandomFloat();
    particle->position.z = (triangle->sine * z - x * triangle->cosine) + triangle->originZ;
    particle->flags = 0x80000000U;
    particle->update = EFFE_UpdatePrismSnow;
    RandomSnowVelocity(particle, &node->snow);
}

void RespawnPrismSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    if (node->snow.pool.availableCount <= 0)
        return;
    --node->snow.pool.availableCount;
    ++node->snow.pool.activeCount;
    particle->flags = 0x80000000U;
    particle->update = EFFE_UpdatePrismSnow;
    particle->position.y += node->u.bounds.maximumY - node->u.bounds.minimumY;
}

void EFFE_UpdatePrismSnow(WeatherSnowParticle *particle, WeatherNodeData *node) {
    const float *cornersX;
    const float *cornersZ;
    int32_t i;
    particle->position.x += particle->velocity.x + node->snow.cameraPush.x;
    particle->position.z += particle->velocity.z + node->snow.cameraPush.z;
    cornersX = node->u.prismBounds.cornerX;
    cornersZ = node->u.prismBounds.cornerZ;
    for (i = 0; i < 4; ++i) {
        const int32_t next = (i + 1) & 3;
        const float z = i == 3 ? ((WeatherSnowPrism *)(node))->lastCornerZ : cornersZ[i];
        const float nextZ = next == 3 ? ((WeatherSnowPrism *)(node))->lastCornerZ : cornersZ[next];
        const float cross = (nextZ - z) * (particle->position.x - cornersX[i]) - (cornersX[next] - cornersX[i]) * (particle->position.z - z);
        if (cross > 0.0f) {
            particle->flags = 0x40000000U;
            particle->update = EFFE_SpawnPrismSnow;
            --node->snow.pool.activeCount;
            return;
        }
    }
    particle->position.y += particle->velocity.y;
    if (particle->position.y > node->u.bounds.maximumY) {
        particle->position.y -= node->u.bounds.maximumY - node->u.bounds.minimumY;
    } else if (particle->position.y < node->u.bounds.minimumY) {
        particle->flags = 0x40000000U;
        particle->update = RespawnPrismSnow;
        --node->snow.pool.activeCount;
    }
}

#endif

#endif
