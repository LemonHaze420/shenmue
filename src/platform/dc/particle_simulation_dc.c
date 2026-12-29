#include "platform/dc/particle_simulation_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
#include "platform/dc/ninja_dc.h"
#include "common/types_dc.h"

#include <math.h>
#include <mathf.h>

uint32_t g_particleSpawnSeed = 1;
#if SHENMUE_IS_S1 || SHENMUE_IS_S2
ParticleTextureSurface g_particleTextureSurfaces[16] = {0};
#else
KMSURFACEDESC g_particleTextureSurfaces[16] = {0};
#endif

static void SpawnParticle(Particle *particle, ParticleChannel *channel, uint32_t *seed, int32_t between) {
    float offsets[6];
    *seed *= 0x41c64e6dU;
    if (channel->spawnProbabilityQ15 <= (int32_t)((*seed >> 16) & 0x7fffU))
        return;
    particle->update = (ParticleUpdate)(channel->callback);

    {
        int32_t axis;
        for (axis = 0; axis < 6; ++axis) {
            uint32_t sum;
            *seed *= 0x41c64e6dU;
            sum = (*seed >> 16) & 0x7fffU;
            {
                int32_t shift;
                for (shift = 1; shift <= 5; ++shift)
                    sum += (*seed >> shift) & 0x7fffU;
            }
            offsets[axis] = (float)(sum)*
                            u32AsFloat(0x37fffffcU)
                            - 3.0f;
        }
    }
    if (between) {
        particle->position.x = channel->position.x + (channel->range.x - channel->position.x) * offsets[0];
        particle->position.y = channel->position.y + (channel->range.y - channel->position.y) * offsets[1];
        particle->position.z = channel->position.z + (channel->range.z - channel->position.z) * offsets[2];
    } else {
        particle->position.x = SHEN_FMA(channel->range.x, offsets[0], channel->position.x);
        particle->position.y = SHEN_FMA(channel->range.y, offsets[1], channel->position.y);
        particle->position.z = SHEN_FMA(channel->range.z, offsets[2], channel->position.z);
    }
    particle->velocity.x = SHEN_FMA(channel->velocityRange.x, offsets[3], channel->velocity.x);
    particle->velocity.y = SHEN_FMA(channel->velocityRange.y, offsets[4], channel->velocity.y);
    particle->velocity.z = SHEN_FMA(channel->velocityRange.z, offsets[5], channel->velocity.z);
    if (!(channel->flags & 0x20000000U))
        particle->colour = channel->colour;
}

void SpawnInactiveParticle(Particle *particle, ParticleChannel *channel) {
    SpawnParticle(particle, channel, &g_particleSpawnSeed, 0);
}

#if defined(SHENMUE_S1_SHC)
static void SpawnParticleBetweenEndpoints(Particle *particle, ParticleChannel *channel) {
    static uint32_t seed = 1;
    SpawnParticle(particle, channel, &seed, 1);
}
#endif

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))

void InitializeParticleChannelParticles(int32_t index, int32_t count, int32_t compact, void *particles) {
#if SHENMUE_IS_S1
    ParticleChannel *channel = (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)));
    ModelPolygonContext *context;
    int32_t particle;
    channel->count = count;
    channel->particles = particles;
    if (compact == 1) {
        CompactParticle *compactParticle = ((CompactParticle *)(particles));
        channel->flags |= 0x20000000U;
        channel->context.flags = 0xa0000002U;
        for (particle = 0; particle < count; ++particle)
            *compactParticle++ = kDefaultCompactParticle;
    } else {
        Particle *fullParticle = ((Particle *)(particles));
        channel->flags &= ~0x20000000U;
        channel->context.flags = 0x80000002U;
        for (particle = 0; particle < count; ++particle)
            *fullParticle++ = kDefaultParticle;
    }
    channel = (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)));
    channel->context.isp = 0x8a000000U;
    context = &channel->context;
    context->isp = (context->isp & 0xfc3fffffU) | ((context->flags & 15U) << 22);
#else
    ParticleChannel *channel = &g_particleChannels[index];
    channel->count = count;
    channel->particles = particles;
    if (compact == 1) {
        channel->flags |= 0x20000000U;
        channel->context.flags = 0xa0000002U;
        {
            int32_t particle;
            for (particle = 0; particle < count; ++particle)
                ((CompactParticle *)(particles))[particle] = kDefaultCompactParticle;
        }
    } else {
        channel->flags &= ~0x20000000U;
        channel->context.flags = 0x80000002U;
        {
            int32_t particle;
            for (particle = 0; particle < count; ++particle)
                ((Particle *)(particles))[particle] = kDefaultParticle;
        }
    }
    channel->context.isp = 0x8a000000U;
    channel->context.isp = (channel->context.isp & 0xfc3fffffU) | ((channel->context.flags & 15U) << 22);
#endif
}

#if defined(SHENMUE_S1_SHC)
static const Particle kEndpointParticle = {0, {0, 0, 0}, {0, 0, 0}, SpawnParticleBetweenEndpoints, 0, 0, 0, 0, 0, 0, 0xffffffffU, 1.0f};
static const CompactParticle kEndpointCompactParticle = {0xffffffU, {0, 0, 0}, {0, 0, 0}, SpawnParticleBetweenEndpoints};

void InitializeParticleChannelWithSpawnMode(int32_t index, int32_t count, int32_t compact, void *particles, int32_t mode) {
    ParticleChannel *channel = (ParticleChannel *)((SHEN_BYTE *)g_particleChannels + (int16_t)((uint32_t)index * sizeof(ParticleChannel)));
    ModelPolygonContext *context;
    int32_t particle = 0;
    channel->count = count;
    channel->particles = particles;
    if (compact == 1) {
        CompactParticle *target = (CompactParticle *)particles;
        channel->flags |= 0x20000000U;
        channel->context.flags = 0xa0000002U;
        if (mode == 0) {
            for (; particle < count; ++particle)
                *target++ = kDefaultCompactParticle;
        } else if (mode == 1) {
            for (; particle < count; ++particle)
                *target++ = kEndpointCompactParticle;
        }
    } else {
        Particle *target = (Particle *)particles;
        channel->flags &= ~0x20000000U;
        channel->context.flags = 0x80000002U;
        if (mode == 0) {
            for (; particle < count; ++particle)
                *target++ = kDefaultParticle;
        } else if (mode == 1) {
            for (; particle < count; ++particle)
                *target++ = kEndpointParticle;
        }
    }
    channel = (ParticleChannel *)((SHEN_BYTE *)g_particleChannels + (int16_t)((uint32_t)index * sizeof(ParticleChannel)));
    channel->context.isp = 0x8a000000U;
    context = &channel->context;
    context->isp = (context->isp & 0xfc3fffffU) | ((context->flags & 15U) << 22);
}
#endif

int32_t SetParticleChannelTexture(int32_t index, int32_t width, int32_t height, uint32_t format, uint32_t *pixels) {
    uint32_t texture;

#if SHENMUE_IS_S1
    uint32_t size;
    uint32_t heightBits;
    uint32_t widthBits;
    KMSURFACEDESC *surface;
    ParticleChannel *channel;
    if (((ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel))))->textureSurface)
        kmFreeTexture(((KMSURFACEDESC *)(((ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel))))->textureSurface)));
    else
        ((ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel))))->textureSurface =
            &((ParticleTextureSurface *)((SHEN_BYTE *)(g_particleTextureSurfaces) + (int16_t)((uint32_t)(index) * sizeof(ParticleTextureSurface))))->surface;
    if (kmCreateTextureSurface(((KMSURFACEDESC *)(((ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel))))->textureSurface)),
                               width, height, (KMTEXTURETYPE)(format)))
        return 0;
    if (kmLoadTexture(((KMSURFACEDESC *)(((ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel))))->textureSurface)),
                      (Uint32 *)pixels, 0, 0))
        return 0;
    channel = (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)));
    if (channel->flags & 0x20000000U)
        channel->context.flags = 0xa0000002U;
    else
        channel->context.flags = 0x80000002U;
    for (widthBits = 0; width; width >>= 1)
        ++widthBits;
    size = (widthBits - 4U) << 3;
    for (heightBits = 0; height; height >>= 1)
        ++heightBits;
    size = (size & ~7U) | (heightBits - 4U);
    surface = &((ParticleTextureSurface *)((SHEN_BYTE *)(g_particleTextureSurfaces) + (int16_t)((uint32_t)(index) * sizeof(ParticleTextureSurface))))->surface;
    texture = (surface->fSurfaceFlags & 1U) << 31;
    texture = (texture & 0xbfffffffU) | ((surface->fSurfaceFlags & 8U) << 27);
    texture = (texture & 0xc7ffffffU) | (surface->PixelFormat & 0x38000000U);
    texture = (texture & 0xfbffffffU) | ((~(surface->fSurfaceFlags & 4U) & 4U) << 24);
    texture = (texture & 0xfdffffffU) | ((surface->fSurfaceFlags & 0x10U) << 21);
    texture = (texture & 0xfeffffffU) | ((surface->fSurfaceFlags & 2U) << 23);
    texture = (texture & 0xff800000U) | ((uintptr_t)(surface->pSurface) >> 3);
    channel = (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)));
#else
    uint32_t flags;
    uint32_t size;
    uint32_t heightBits;
    uint32_t widthBits;
    ParticleChannel *channel =
        &g_particleChannels[index];
    KMSURFACEDESC *surface = (KMSURFACEDESC *)(channel->textureSurface);
    if (surface)
        kmFreeTexture(surface);
    else {
        surface = &g_particleTextureSurfaces[index];
        channel->textureSurface = surface;
    }
    if (kmCreateTextureSurface(surface, width, height, (KMTEXTURETYPE)(format)))
        return 0;
    if (kmLoadTexture(surface, (Uint32 *)pixels, 0, 0))
        return 0;
    channel->context.flags = (channel->flags & 0x20000000U) ? 0xa0000002U : 0x80000002U;
    widthBits = 0;
    heightBits = 0;
    for (; width; width >>= 1)
        ++widthBits;
    for (; height; height >>= 1)
        ++heightBits;
    size = ((widthBits - 4U) << 3) | (heightBits - 4U);
    flags = surface->fSurfaceFlags;
    texture = ((flags & 1U) << 31) | ((flags & 8U) << 27);
    texture = (texture & 0xc7ffffffU) | (surface->PixelFormat & 0x38000000U);
    texture = (texture & 0xfbffffffU) | ((~flags & 4U) << 24);
    texture = (texture & 0xfdffffffU) | ((flags & 0x10U) << 21);
    texture = (texture & 0xfeffffffU) | ((flags & 2U) << 23);
    texture = (texture & 0xff800000U) | ((uintptr_t)(surface->pSurface) >> 3);
#endif

    channel->context.flags |= 8U;
    channel->context.isp = 0x8a800000U;
    channel->context.tsp = size | 0x940242c0U;
    channel->context.texture = texture;
    SetParticleChannelBlendMode(index, channel->flags & 0x40000000U);
    channel->u.texturePixels = pixels;
    channel->flags |= 0x10000000U;
    return 1;
}

void UpdateParticleChannel(int32_t index) {
    typedef char ParticleSurfaceLayout66[(sizeof(KMSURFACEDESC) == 0x20) ? 1 : -1];
    const int16_t offset = (int16_t)((int16_t)(index)*0x68);
    const ParticleChannel *channel = (const ParticleChannel *)((const SHEN_BYTE *)(g_particleChannels) + offset);
    kmLoadTexture((KMSURFACEDESC *)(channel->textureSurface), (Uint32 *)channel->u.texturePixels, 0, 0);
}

void SetParticleChannelCallback(int32_t index, ParticleUpdate callback) {
#if SHENMUE_IS_S1
    ParticleChannel *channel = (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)));
    channel->callback = (Callback)(callback);
#else
    g_particleChannels[index].callback = (Callback)(callback);
#endif
}

#if SHENMUE_IS_S1
typedef struct {
    uint32_t blendFactors : 8;
    uint32_t : 3;
    uint32_t blendFlag : 1;
    uint32_t : 20;
} ParticleTspBits;

typedef struct {
    uint32_t : 6;
    uint32_t blend : 1;
    uint32_t : 25;
} ParticleContextFlagBits;

typedef struct {
    uint32_t : 1;
    uint32_t blend : 1;
    uint32_t : 30;
} ParticleChannelFlagBits;
#endif

void SetParticleChannelBlendMode(int32_t index, int32_t mode) {
    ParticleChannel *channel =
#if SHENMUE_IS_S1
        (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)));
#else
        &g_particleChannels[index];
#endif
#if SHENMUE_IS_S1
    if (mode) {
        ((ParticleContextFlagBits *)(&channel->context.flags))->blend = 1;
        ((ParticleTspBits *)(&channel->context.tsp))->blendFlag = 1;
        ((ParticleTspBits *)(&channel->context.tsp))->blendFactors = 0x94;
        ((ParticleChannelFlagBits *)(&channel->flags))->blend = 1;
    } else {
        ((ParticleContextFlagBits *)(&channel->context.flags))->blend = 0;
        ((ParticleTspBits *)(&channel->context.tsp))->blendFlag = 0;
        ((ParticleTspBits *)(&channel->context.tsp))->blendFactors = 0x20;
        ((ParticleChannelFlagBits *)(&channel->flags))->blend = 0;
    }
#else
    if (mode) {
        channel->context.flags |= 0x02000000U;
        channel->context.tsp = ((channel->context.tsp | 0x00100000U) & 0x00ffffffU) | 0x94000000U;
        channel->flags |= 0x40000000U;
    } else {
        channel->context.flags &= ~0x02000000U;
        channel->context.tsp = (channel->context.tsp & 0x00efffffU) | 0x20000000U;
        channel->flags &= ~0x40000000U;
    }
#endif
}

void SetParticleChannelDepthMode(int32_t index, int32_t enabled) {
#if SHENMUE_IS_S1
    ParticleChannel *channel = (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)));
    uint32_t *tsp = &channel->context.tsp;
    (*tsp) = ((*tsp) & 0xffff9fffU) | (enabled ? 0x2000U : 0U);
#else
    if (enabled)
        g_particleChannels[index].context.tsp = (g_particleChannels[index].context.tsp & 0xffff9fffU) | 0x2000U;
    else
        g_particleChannels[index].context.tsp &= 0xffff9fffU;
#endif
}

#endif


#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)))
const Particle kDefaultParticle = {0, {0, 0, 0}, {0, 0, 0}, SpawnInactiveParticle, 0, 0, 0, 0, 0, 0, 0xffffffffU, 1.0f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)))
const CompactParticle kDefaultCompactParticle = {0xffffffU, {0, 0, 0}, {0, 0, 0}, SpawnInactiveParticle};
#endif
