#include "platform/dc/particle_effects.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

namespace shenmue {
namespace dc {
namespace sdk {

TerrainChannel g_terrainChannels[4] = {};

std::uint32_t GetTerrainTextureSize(std::uint32_t size) {
    std::uint32_t result = 0;
    if (size != 8) {
        if (size == 16)
            result = 1;
        else if (size == 32)
            result = 2;
        else if (size == 64)
            result = 3;
        else if (size == 128)
            result = 4;
        else if (size == 256)
            result = 5;
        else if (size == 512)
            result = 6;
        else if (size == 1024)
            result = 7;
    }
    return result;
}

std::uint32_t *SetTerrainChannelTexture(std::int32_t index, std::uint32_t format, std::int32_t width, std::int32_t height,
    std::uint32_t *pixels, std::uint32_t flags) {
    std::int32_t mode = static_cast<std::int32_t>(flags);
    std::uint32_t texture = 0;
    TerrainChannel *const channel = &g_terrainChannels[index];
    KMSURFACEDESC *const surface = &channel->surface;
    std::uint32_t *const context = channel->context;
    if (kmCreateTextureSurface(surface, width, height, static_cast<KMTEXTURETYPE>(format)))
        return 0;
    if (kmLoadTexture(surface, pixels, 0, 0))
        return 0;
    std::uint32_t size = GetTerrainTextureSize(surface->Width) << 3;
    size |= GetTerrainTextureSize(surface->Height);
    texture = (texture & 0x7fffffffU) | (surface->fSurfaceFlags << 31);
    texture = (texture & 0xbfffffffU) | ((surface->fSurfaceFlags & 8U) << 27);
    texture = (texture & 0xc7ffffffU) | (surface->PixelFormat & 0x38000000U);
    texture = (texture & 0xfbffffffU) | ((~(surface->fSurfaceFlags & 4U) & 4U) << 24);
    texture = (texture & 0xfdffffffU) | ((surface->fSurfaceFlags & 0x10U) << 21);
    texture = (texture & 0xfeffffffU) | ((surface->fSurfaceFlags & 2U) << 23);
    texture = (texture & 0xff800000U) | (reinterpret_cast<std::uintptr_t>(surface->pSurface) >> 3);
    channel->flags = mode;
    if (mode & 1) {
        context[0] = 0x808c000eU;
        context[1] = 0xca800000U;
        context[2] = size | 0x20002440U;
    } else {
        context[0] = 0x8200000eU;
        context[1] = 0xcb800000U;
        context[2] = size | 0x94002440U;
    }
    context[3] = texture;
    mode >>= 1;
    if (mode & 1)
        context[2] &= 0xff3fffffU;
    else
        context[2] |= 0x00800000U;
    mode >>= 1;
    if (mode & 1)
        context[2] |= 0x001000c0U;
    else
        context[2] = (context[2] & 0xffefffffU) | 0x40U;
    return context;
}

} // namespace sdk
} // namespace dc
} // namespace shenmue

#endif
