#include "platform/dc/particle_effects_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/effe_terrain_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#endif
#ifdef _STRICT_UNION_
#define KMS_U0 u0.
#define KMS_U1 u1.
#else
#define KMS_U0
#define KMS_U1
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_S1
float *EFFE_ScaleTerrainSpectrum(float scale, float *amplitudes) {
    int32_t row;
    int32_t column;
    float *amplitude = amplitudes;
    *amplitude++ = 0.0f;
    for (row = 0, column = 1; row < 8; ++row, column = 0) {
        for (; column < 8; ++column) {
            float value;
            *amplitude *= scale;
            value = *amplitude;
            if (value < 1.1920929e-07f && value > -1.1920929e-07f)
                *amplitude = 1.1920929e-07f;
            ++amplitude;
        }
    }
    return amplitudes;
}
#else
float *EFFE_ScaleTerrainSpectrum(float scale, float *amplitudes) {
    int32_t row;
    float *amplitude = amplitudes;
    for (row = 0; row < 8; ++row) {
        int32_t column;
        for (column = 0; column < 8; ++column) {
            *amplitude *= scale;
            ++amplitude;
        }
    }
    return amplitudes;
}
#endif

void EFFE_SetTerrainSpectrum(int16_t index, const float *amplitudes) {
    int32_t row;
    TerrainPhase *phase = g_terrainEffects[index].phases[0];
    for (row = 0; row < 8; ++row) {
        int32_t column;
        for (column = 0; column < 8; ++column) {
            phase->amplitude = *amplitudes++;
            ++phase;
        }
    }
}

void EFFE_SetTerrainPhaseSteps(int16_t index, const float *steps) {
    int32_t row;
    TerrainPhase *phase = g_terrainEffects[index].phases[0];
    for (row = 0; row < 8; ++row) {
        int32_t column;
        for (column = 0; column < 8; ++column) {
            phase->firstStep = *steps++;
            phase->secondStep = *steps++;
            ++phase;
        }
    }
}

uint32_t GetTerrainTextureSize(uint32_t size) {
    if (size == 8)
        size = 0;
    else if (size == 16)
        size = 1;
    else if (size == 32)
        size = 2;
    else if (size == 64)
        size = 3;
    else if (size == 128)
        size = 4;
    else if (size == 256)
        size = 5;
    else if (size == 512)
        size = 6;
    else if (size == 1024)
        size = 7;
    return size;
}

uint32_t *SetTerrainChannelTexture(int8_t index, uint32_t format, int32_t width, int32_t height,
    uint32_t *pixels, uint32_t flags) {
#if SHENMUE_IS_S1
    const int32_t offset = (uint8_t)(index * 0x3c);
#else
    const int32_t offset = (int8_t)(index * 0x3c);
#endif
    uint32_t widthBits, heightBits, surfaceFlags;
    TerrainChannel *channel = (TerrainChannel *)((SHEN_BYTE *)(g_terrainChannels) + offset);
#if SHENMUE_IS_S1
    if (kmCreateTextureSurface(&channel->surface, width, height, (KMTEXTURETYPE)(format)) || kmLoadTexture(&channel->surface, (Uint32 *)pixels, 0, 0))
        return 0;
#else
    kmCreateTextureSurface(&channel->surface, width, height, (KMTEXTURETYPE)(format));
    kmLoadTexture(&channel->surface, (Uint32 *)pixels, 0, 0);
#endif
    widthBits = GetTerrainTextureSize(channel->surface.KMS_U0 Width);
    heightBits = GetTerrainTextureSize(channel->surface.KMS_U1 Height);
    channel->flags = flags;
    if (flags & 1U) {
        channel->context[0] = 0x808c000eU;
        channel->context[1] = 0xca800000U;
        channel->context[2] = (widthBits << 3) | heightBits | 0x20002440U;
    } else {
        channel->context[0] = 0x8200000eU;
        channel->context[1] = 0xcb800000U;
        channel->context[2] = (widthBits << 3) | heightBits | 0x94002440U;
    }
    surfaceFlags = channel->surface.fSurfaceFlags;
    channel->context[3] = ((surfaceFlags & 1U) << 31) | ((surfaceFlags & 8U) << 27) | (channel->surface.PixelFormat & 0x38000000U) |
        ((~surfaceFlags & 4U) << 24) | ((surfaceFlags & 0x10U) << 21) | ((surfaceFlags & 2U) << 23) |
        ((uintptr_t)(channel->surface.pSurface) >> 3);
    if (flags & 2U)
        channel->context[2] &= 0xff3fffffU;
    else
        channel->context[2] |= 0x00800000U;
    if (flags & 4U)
        channel->context[2] |= 0x001000c0U;
    else
        channel->context[2] = (channel->context[2] & 0xffefffffU) | 0x40U;
    return channel->context;
}

#endif
