#include "platform/dc/mt7.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/model_dc.hpp"
#include "s2/texture_dc.hpp"
#include "s2/texture_cache_dc.hpp"
#include "s2/palette_dc.hpp"
#include "platform/dc/ninja.hpp"

namespace shenmue { namespace dc { namespace sdk {

std::uint32_t g_userClipMode = 0;
std::uint32_t g_modelTextureIdBase = 0;

// @verified - d
void ResetMT7TextureBases() {
    g_modelTextureIdBase = 0;
    g_mt7PaletteData = 0;
}

// @verified - d
void WaitMT7Spin() {
    volatile std::int32_t count = 0;
    do {
    } while (count++ < 5000);
}

// @verified - d
std::uint32_t PrepareMT7MeshMaterial(void *mesh, const void *textures, std::uint32_t *start, std::uint32_t **next, std::int32_t remap) {
    std::int32_t loadedTexture = 0;
    std::uint32_t result = 0;
    *next = 0;
    std::uint32_t *cursor;
    if (!start) {
        if (reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->state < 0 || !static_cast<std::uint32_t *>(mesh)[6])
            return result;
        cursor = static_cast<std::uint32_t *>(mesh) + 6;
    } else {
        cursor = start;
    }
    do {
        std::uint32_t *material = cursor;
        cursor += 20;
        const std::int32_t index = static_cast<std::int32_t>(material[8]);
        std::int32_t texture = index;
        if (texture >= 0) {
            if (remap == 1)
                texture = reinterpret_cast<const s2::MT7TextureBinding *>(textures)[texture].texture;
            texture += static_cast<std::int32_t>(g_modelTextureIdBase);
            if (!s2::g_textureIndexMap[texture].references)
                s2::g_textureIndexMap[texture].surface = s2::AllocateTextureCacheSurface();
            ++s2::g_textureIndexMap[texture].references;
            texture = s2::g_textureIndexMap[texture].surface;
            s2::TextureCacheSurface *const surface = &s2::g_textureCacheSurfaces[texture];
            if (!surface->references) {
                const s2::TextureImage *const image =
                    reinterpret_cast<const s2::TextureImage *>(reinterpret_cast<const s2::MT7TextureBinding *>(textures) + index);
                result |= s2::CreateTextureCacheSurface(image, texture, image->pixels);
                s2::UpdateTextureSurfacePacketState(texture);
                surface->index = texture;
                loadedTexture = 1;
            }
            ++surface->references;
        }
        if (index < 0) {
            material[0] |= 1U;
            material[1] |= 0x400000U;
        }
        const std::uint32_t word = (material[0] & 0xfffcffffU) | 0x8c0000U;
        material[0] = word | (g_userClipMode << 16U);
        if (texture >= 0)
            s2::BindTextureSurfacePacketState(material, texture);
        else
            s2::ClearTextureSurfacePacketState(material);
        if (!s2::g_paletteDisabled) {
            const std::uint32_t format = (material[3] >> 27U) & 7U;
            if (g_mt7PaletteData && format - 5U < 2U) {
                const std::int32_t slotIndex = static_cast<std::int32_t>(material[15]);
                if (slotIndex < g_graphicsState.paletteSlotCount) {
                    s2::PaletteSlot *slot = g_graphicsState.paletteSlots;
                    const s2::PaletteData &palette = reinterpret_cast<const s2::PaletteData *>(g_mt7PaletteData)[slotIndex];
                    slot += slotIndex;
                    std::int32_t firstBlock;
                    if (slot->references) {
                        slot->references = static_cast<std::int16_t>(static_cast<std::uint16_t>(slot->references) + 1U);
                        firstBlock = slot->firstBlock;
                    } else {
                        slot->mode = static_cast<std::uint8_t>(palette.mode);
                        slot->blockCount = static_cast<std::uint8_t>((static_cast<std::uint32_t>(palette.colourCount) + 15U) >> 4U);
                        slot->references = 1;
                        slot->index = static_cast<std::int16_t>(slotIndex);
                        const std::int32_t count = palette.colourCount;
                        firstBlock = s2::FindFreePaletteBlocks(palette.mode, count);
                        if (firstBlock >= 0) {
                            slot->firstBlock = static_cast<std::int16_t>(firstBlock);
                            s2::ReservePaletteBlocks(firstBlock, count);
                            SetPaletteData(firstBlock * 16, palette.colours, count);
                        } else {
                            firstBlock = 0;
                        }
                    }
                    do {
                        std::uint32_t tsp = material[3];
                        tsp &= 0xf81fffffU;
                        tsp |= static_cast<std::uint32_t>(firstBlock) << 21U;
                        material[3] = tsp;
                    } while (0);
                }
            }
        } else if (((material[3] >> 27U) & 7U) - 5U < 2U) {
            std::uint32_t bank = material[15];
            std::uint32_t tsp = material[3];
            tsp &= 0xf81fffffU;
            bank <<= 21U;
            do {
                tsp |= bank;
                material[3] = tsp;
            } while (0);
        }
        MT7TexturePreparationNullsub(material);
        cursor = reinterpret_cast<std::uint32_t *>(reinterpret_cast<std::byte *>(cursor) + material[19]);
        if (!*cursor) {
            *next = 0;
            return result;
        }
        if (loadedTexture) {
            *next = cursor;
            return result;
        }
    } while (true);
}

// @verified - d
std::uint32_t PrepareMT7MeshMaterialUnmapped(void *mesh, const void *textures, std::uint32_t *material, std::uint32_t **next) {
    return PrepareMT7MeshMaterial(mesh, textures, material, next, 0);
}

// @verified - d
std::uint32_t PrepareMT7MeshUnmapped(void *mesh, const void *textures) {
    std::uint32_t *material = 0;
    std::uint32_t result = 0;
    do {
        result |= PrepareMT7MeshMaterial(mesh, textures, material, &material, 0);
    } while (material);
    return result;
}

// @verified - d
std::uint32_t PrepareMT7MeshMaterialMapped(void *mesh, const void *textures, std::uint32_t *material, std::uint32_t **next) {
    return PrepareMT7MeshMaterial(mesh, textures, material, next, 1);
}

// @verified - d
std::uint32_t PrepareMT7Mesh(void *mesh, const void *textures) {
    std::uint32_t *material = 0;
    std::uint32_t result = 0;
    do {
        result |= PrepareMT7MeshMaterial(mesh, textures, material, &material, 1);
    } while (material);
    return result;
}

} } } // namespace shenmue::dc::sdk

namespace shenmue { namespace s2 {

std::uint32_t RebindMT7MeshMaterials(void *mesh, const void *textures, std::int32_t remap) {
    std::uint32_t result = 0;
    do {
        if (reinterpret_cast<const MT7MeshHeader *>(mesh)->state >= 0 && static_cast<std::uint32_t *>(mesh)[6]) {
            std::uint32_t *material;
            std::uint32_t *cursor = static_cast<std::uint32_t *>(mesh) + 6;
        next:
            material = cursor;
            cursor += 20;
            std::int32_t index = static_cast<std::int32_t>(material[8]);
            if (index >= 0) {
                if (remap && textures)
                    index = reinterpret_cast<const MT7TextureBinding *>(textures)[index].texture;
                index += static_cast<std::int32_t>(dc::sdk::g_modelTextureIdBase);
                if (!g_textureIndexMap[index].references) {
                    result = 1;
                    index = -1;
                } else {
                    index = g_textureIndexMap[index].surface;
                }
            }
            std::uint32_t mask = 0x7e00000U;
            const std::uint32_t preserved = material[3] & mask;
            if (index >= 0)
                BindTextureSurfacePacketState(material, index);
            else
                ClearTextureSurfacePacketState(material);
            material[3] |= preserved;
            cursor = reinterpret_cast<std::uint32_t *>(reinterpret_cast<std::byte *>(cursor) + material[19]);
            if (*cursor)
                goto next;
        }
    } while (0);
    return result;
}

} } // namespace shenmue::s2

namespace shenmue { namespace dc { namespace sdk {

// @verified - d
std::uint32_t RebindMT7Mesh(void *mesh) {
    return s2::RebindMT7MeshMaterials(mesh, 0, 0);
}

// @verified - d
std::uint32_t RebindMT7MeshTextures(void *mesh, const void *textures) {
    return s2::RebindMT7MeshMaterials(mesh, textures, 1);
}

} } } // namespace shenmue::dc::sdk

namespace shenmue { namespace s2 {

std::uint32_t ReleaseMT7MeshMaterials(void *mesh, const void *textures, std::int32_t remap) {
    std::uint32_t result = 0;
    do {
        if (reinterpret_cast<const MT7MeshHeader *>(mesh)->state >= 0 && static_cast<std::uint32_t *>(mesh)[6]) {
            std::uint32_t *material;
            std::uint32_t *cursor = static_cast<std::uint32_t *>(mesh) + 6;
        next:
            material = cursor;
            cursor += 20;
            std::int32_t index = static_cast<std::int32_t>(material[8]);
            if (index >= 0) {
                if (remap && textures)
                    index = reinterpret_cast<const MT7TextureBinding *>(textures)[index].texture;
                index += static_cast<std::int32_t>(dc::sdk::g_modelTextureIdBase);
                if (g_textureIndexMap[index].references && --g_textureIndexMap[index].references == 0) {
                    const std::int32_t slot = g_textureIndexMap[index].surface;
                    if (!g_textureCacheSurfaces[slot].creationStatus && kmFreeTexture(&g_textureCacheSurfaces[slot].surface))
                        result = 1;
                    g_textureCacheSurfaces[slot].references = 0;
                    g_textureCacheSurfaces[slot].index = -1;
                    FreeTextureCacheSurface(slot);
                    g_textureIndexMap[index].surface = -1;
                }
            }
            if (!g_paletteDisabled) {
                const std::uint32_t format = (material[3] >> 27U) & 7U;
                if (dc::sdk::g_mt7PaletteData && format - 5U < 2U)
                    ReleasePaletteSlot(static_cast<std::int32_t>(material[15]));
            }
            cursor = reinterpret_cast<std::uint32_t *>(reinterpret_cast<std::byte *>(cursor) + material[19]);
            if (*cursor)
                goto next;
        }
    } while (0);
    return result;
}

} } // namespace shenmue::s2

namespace shenmue { namespace dc { namespace sdk {

// @verified - d
std::uint32_t ReleaseMT7Mesh(void *mesh) {
    return s2::ReleaseMT7MeshMaterials(mesh, 0, 0);
}

// @verified - d
std::uint32_t ReleaseMT7MeshTextures(void *mesh, const void *textures) {
    return s2::ReleaseMT7MeshMaterials(mesh, textures, 1);
}

// @verified - d
void SetMT7PaletteData(const void *palette) {
    g_mt7PaletteData = palette;
}

// @verified - d
void OffsetMT7MeshPaletteBlocks(void *mesh, std::int32_t offset) {
    if (s2::g_paletteDisabled == 1 && reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->state >= 0 && static_cast<std::uint32_t *>(mesh)[6]) {
        std::uint32_t *cursor = static_cast<std::uint32_t *>(mesh) + 6;
        do {
            std::uint32_t *material = cursor;
            cursor += 20;
            if (((material[3] >> 27U) & 7U) - 5U < 2U) {
                const std::uint32_t block = material[15] + offset;
                material[3] = (material[3] & 0xf81fffffU) | (block << 21U);
            }
            cursor = reinterpret_cast<std::uint32_t *>(reinterpret_cast<std::byte *>(cursor) + material[19]);
        } while (*cursor);
    }
}

} } } // namespace shenmue::dc::sdk

#endif
