#include "platform/dc/mt7.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/model_dc.hpp"
#include "s2/texture_dc.hpp"
#include "s2/texture_cache_dc.hpp"
#include "s2/palette_dc.hpp"
#include "platform/dc/ninja.hpp"

namespace shenmue { namespace dc { namespace sdk {

std::uint32_t g_polygonContextMode = 0;
std::uint32_t g_modelTextureIdBase = 0;

std::uint32_t PrepareMT7MeshMaterial(void *mesh, const void *textures, std::uint32_t *material, std::uint32_t **next, std::int32_t remap) {
    std::int32_t loadedTexture = 0;
    std::uint32_t result = 0;
    *next = 0;
    std::uint32_t *cursor;
    if (!material) {
        if (reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->state < 0 || !static_cast<std::uint32_t *>(mesh)[6])
            return result;
        cursor = static_cast<std::uint32_t *>(mesh) + 6;
    } else {
        cursor = material;
    }
    do {
        material = cursor;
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
        material[0] = word | (g_polygonContextMode << 16U);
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
                            njSetPaletteData(firstBlock * 16, count, const_cast<void *>(palette.colours));
                        } else {
                            firstBlock = 0;
                        }
                    }
                    material[3] = (material[3] & 0xf81fffffU) | (static_cast<std::uint32_t>(firstBlock) << 21U);
                }
            }
        } else if (((material[3] >> 27U) & 7U) - 5U < 2U) {
            material[3] = (material[3] & 0xf81fffffU) | (material[15] << 21U);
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

} } } // namespace shenmue::dc::sdk

namespace shenmue { namespace s2 {

std::uint32_t ReleaseMT7MeshMaterials(void *mesh, const void *textures, std::int32_t remap) {
    std::uint32_t result = 0;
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
    return result;
}

} } // namespace shenmue::s2

namespace shenmue { namespace dc { namespace sdk {

// @verified - d
void MT7TexturePreparationNullsub(std::uint32_t *) {
}

// @verified - d
void InitializeMT7Materials() {
    g_mt7LightingParameters.ambient = g_mt7AmbientIntensity;
    g_mt7PaletteData = 0;
    for (std::int32_t row = 0; row < static_cast<std::int32_t>(kMT7SpecularRows); ++row) {
        for (std::int32_t sample = 0; sample < static_cast<std::int32_t>(kMT7SpecularSamples); ++sample) {
            float value = static_cast<float>(sample) * 0.29289299249649048f;
            value /= 127.0f;
            value += 0.70710700750350952f;
            float result = 1.0f;
            g_mt7SpecularLookup[row][sample] = 0.0f;
            value *= value;
            value += value;
            value -= result;
            value *= value;
            if (row < 2) {
                g_mt7SpecularLookup[row][sample] = value;
            } else {
                for (std::int32_t exponent = 0; exponent < row; ++exponent)
                    result *= value;
                g_mt7SpecularLookup[row][sample] = result;
            }
        }
    }
}

} } } // namespace shenmue::dc::sdk

#endif
