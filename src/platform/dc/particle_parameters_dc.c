#include "platform/dc/particle_simulation_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
#include "platform/dc/ninja_dc.h"

float g_particleClipDepthThreshold = 0.0f;

#if SHENMUE_IS_S1 || SHENMUE_IS_S2
ParticleChannel g_particleChannels[16] = {0};
#endif

void SetParticleChannelSpawnProbability(int32_t index, float probability) {
    ParticleChannel *channel =
#if SHENMUE_IS_S1
        (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)));
#else
        &g_particleChannels[index];
#endif
    channel->spawnProbabilityQ15 = (int32_t)(probability * 32767.0f);
}

#if SHENMUE_IS_S1 || SHENMUE_IS_S2

void ReleaseParticleChannelTexture(int32_t index) {
    ParticleChannel *channel = (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)));
    if (channel->textureSurface) {
        kmFreeTexture((KMSURFACEDESC *)(channel->textureSurface));
        channel->textureSurface = 0;
        channel->context.flags = channel->flags & 1U ? 0xa0000002U : 0x80000002U;
        channel->context.isp = 0x8a000000U;
        channel->context.isp = (channel->context.flags & 15U) << 22 | (channel->context.isp & 0xfc3fffffU);
        channel->context.tsp = 0x208000c0U;
        channel->context.texture = 0;
    }
}
#endif

void SetParticleChannelActive(int32_t index, int32_t active) {
    ParticleChannel *channel =
#if SHENMUE_IS_S1
        (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)))
#else
        &g_particleChannels[index]
#endif
        ;
    uint32_t *flags = &channel->flags;
    if (active)
        (*flags) |= 0x80000000U;
    else
        (*flags) &= ~0x80000000U;
}

void SetParticleChannelSize(int32_t index, float width, float height) {
    ParticleChannel *channel =
#if SHENMUE_IS_S1
        (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)))
#else
        &g_particleChannels[index]
#endif
        ;
    if (!(channel->flags & 0x20000000U)) {
        width /= 2.0f;
        height /= 2.0f;
    }
    channel->scaleX = width;
    channel->scaleY = height;
}

#if !(defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))

void ReleaseParticleChannelTextures() {
    {
        size_t index;
        for (index = 0; index < 16; ++index) {
            ParticleChannel *channel = &g_particleChannels[index];
            if (!channel->textureSurface)
                continue;
            kmFreeTexture((KMSURFACEDESC *)(channel->textureSurface));
            channel->textureSurface = 0;
            channel->context.flags = channel->flags & 1U ? 0xa0000002U : 0x80000002U;
            channel->context.isp = 0x8a000000U;
            channel->context.isp = (channel->context.flags & 15U) << 22 | (channel->context.isp & 0xfc3fffffU);
            channel->context.tsp = 0x208000c0U;
            channel->context.texture = 0;
        }
    }
}

#endif

void SetParticleChannelPositionRange(int32_t index, float x, float y, float z, float rangeX, float rangeY, float rangeZ) {

    ParticleChannel *channel =
#if SHENMUE_IS_S1
        (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)))
#else
        &g_particleChannels[index]
#endif
        ;
    channel->position.x = x;
    channel->position.y = y;
    channel->position.z = z;
    channel->range.x = rangeX;
    channel->range.y = rangeY;
    channel->range.z = rangeZ;
}

void SetParticleChannelVelocityRange(int32_t index, float x, float y, float z, float rangeX, float rangeY, float rangeZ) {

    ParticleChannel *channel =
#if SHENMUE_IS_S1
        (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)))
#else
        &g_particleChannels[index]
#endif
        ;
    channel->velocity.x = x;
    channel->velocity.y = y;
    channel->velocity.z = z;
    channel->velocityRange.x = rangeX;
    channel->velocityRange.y = rangeY;
    channel->velocityRange.z = rangeZ;
}

void ParticleChannelCallbackNullsub() {}

void InitializeParticleChannels() {
    {
        int32_t index;
        for (index = 0; index < 16; ++index) {
            ParticleChannel *channels = g_particleChannels;
            channels[index] = kDefaultParticleChannel;
        }
    }
    g_particleClipDepthThreshold = 0.0f;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)))
const ParticleChannel kDefaultParticleChannel = {
    0, 0, 0, {0, 0x8a000000U, 0x208000c0U, 0}, ParticleChannelCallbackNullsub, 0, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, 1.0f, 1.0f, 0xffffffffU, 0};
#endif
