#include "platform/dc/particles_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/ninja_dc.h"

#if SHENMUE_IS_DEMO
ParticleChannel g_particleChannels[16] = {0};
#endif

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void SetParticleChannelEnabled(int32_t index, int32_t enabled) {
    ParticleChannel *channel =
#if SHENMUE_IS_S1
        (ParticleChannel *)((SHEN_BYTE *)(g_particleChannels) + (int16_t)((uint32_t)(index) * sizeof(ParticleChannel)));
#else
        &g_particleChannels[index];
#endif
    uint32_t *flags = &channel->flags;
    if (enabled)
        (*flags) &= ~0x02000000U;
    else
        (*flags) |= 0x02000000U;
}

#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))

void DrawParticleChannel(int32_t index) {
    if (index == -1) {
        DrawParticleChannels();
        return;
    }
    {
        int32_t channel;
        for (channel = 0; channel < 16; ++channel) {
            uint32_t flags;
            if (channel == index)
                continue;
            flags = g_particleChannels[channel].flags & 0xfe7fffffU;
            flags |= (flags >> 2U) & 0x01800000U;
            g_particleChannels[channel].flags = flags | 0x06000000U;
        }
    }
    DrawParticleChannels();
    {
        int32_t channel;
        for (channel = 0; channel < 16; ++channel) {
            uint32_t flags;
            if (channel == index)
                continue;
            flags = g_particleChannels[channel].flags & 0xf9ffffffU;
            flags |= (flags << 2U) & 0x06000000U;
            g_particleChannels[channel].flags = flags;
        }
    }
}

#endif
