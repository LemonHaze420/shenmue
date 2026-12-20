#include "s2/palette_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/ninja.hpp"
#include "platform/dc/sdk.hpp"
#include "platform/dc/mt7.hpp"
#include "platform/dc/screen.hpp"
#include "s2/texture_cache_dc.hpp"
#include "common/math.hpp"
#include <km2strct.h>

namespace shenmue {
namespace s2 {

std::uint16_t g_paletteBlockMasks[4];
std::int32_t g_paletteDisabled = 0;
std::int32_t g_selectedPalette = 0;

// @verified - d
void InitializePaletteSlots(PaletteSlot *slots, std::int32_t count) {
    dc::sdk::g_graphicsState.paletteSlots = slots;
    dc::sdk::g_graphicsState.paletteSlotCount = static_cast<std::int16_t>(count);
    std::uint32_t i = count;
    while (i-- > 0) {
        slots->mode = slots->firstBlock = slots->index = -1;
        slots->blockCount = slots->references = 0;
        slots++;
    }
    for (i = 0; static_cast<std::int32_t>(i) < 4; i++)
        g_paletteBlockMasks[i] = 0;
}

// @verified - d
void ResetPaletteSlots() {
    InitializePaletteSlots(dc::sdk::g_graphicsState.paletteSlots, dc::sdk::g_graphicsState.paletteSlotCount);
}

// @verified - d
std::int32_t FindFreePaletteBlocks(std::int32_t mode, std::int32_t colourCount) {
    const std::int32_t blocks = (colourCount + 15) >> 4;
    std::int32_t available;
    std::int32_t first;
    if (mode == 16) {
        available = 0;
        first = -1;
        for (std::int32_t word = 0; word < 4; ++word) {
            std::int32_t bit = 1;
            for (std::int32_t position = 0; position < 16; bit += bit, ++position) {
                if ((static_cast<std::int16_t>(g_paletteBlockMasks[word]) & bit) == 0) {
                    if (available == 0)
                        first = word * 16 + position;
                    ++available;
                    if (available >= blocks)
                        break;
                } else {
                    available = 0;
                }
            }
        }
    } else {
        available = 0;
        first = -1;
        std::int32_t mask = 1 << blocks;
        mask--;
        for (std::int32_t word = 0; word < 4; ++word) {
            if ((static_cast<std::int16_t>(g_paletteBlockMasks[word]) & mask) == 0) {
                first = word * 16;
                available = blocks;
                break;
            }
        }
    }
    if (available < blocks)
        first = -1;
    return first;
}

// @verified - d
void ReservePaletteBlocks(std::int32_t firstBlock, std::int32_t colourCount) {
    std::int32_t word = firstBlock >> 4;
    std::int32_t bit = 1 << (firstBlock & 15);
    colourCount = (colourCount + 15) >> 4;
    while (colourCount-- > 0) {
        g_paletteBlockMasks[word] |= bit;
        bit += bit;
        if (bit > 0xffff) {
            ++word;
            bit = 1;
        }
    }
}

// @verified - d
void ReleasePaletteSlot(std::int32_t index) {
    PaletteSlot *slot = dc::sdk::g_graphicsState.paletteSlots;
    slot += index;
    if (slot->references >= 2) {
        --slot->references;
        return;
    }
    index = slot->firstBlock;
    std::int32_t blocks = slot->blockCount;
    slot->mode = slot->firstBlock = slot->index = -1;
    slot->references = 0;
    std::uint32_t bit = 1U << (index & 15);
    index >>= 4;
    while (blocks-- > 0) {
        g_paletteBlockMasks[index] &= static_cast<std::uint16_t>(~bit);
        bit += bit;
        if (bit == 0x10000U) {
            bit = 1;
            ++index;
        }
    }
}

// @verified - d
std::int32_t GetPaletteFirstBlock(std::int32_t index) {
    return dc::sdk::g_graphicsState.paletteSlots[index].firstBlock;
}

// @verified - d
void UpdatePaletteColours(std::int32_t index, const void *colours) {
    const PaletteSlot *slot = dc::sdk::g_graphicsState.paletteSlots;
    slot += index;
    if (slot->references != 0)
        dc::sdk::SetPaletteData(slot->firstBlock * 16, colours, slot->blockCount * 16);
}

// @verified - d
void SetPaletteColours(std::int32_t index, const void *colours) {
    UpdatePaletteColours(index, colours);
}

// @verified - d
void SetPaletteDisabled(std::int32_t disabled) {
    g_paletteDisabled = disabled;
}

std::int32_t LoadPaletteReference(std::int32_t index, const PaletteData &palette) {
    if (g_paletteDisabled != 0)
        return 0;
    if (index >= dc::sdk::g_graphicsState.paletteSlotCount)
        return 1;
    PaletteSlot &slot = dc::sdk::g_graphicsState.paletteSlots[index];
    if (slot.references != 0) {
        slot.references = static_cast<std::int16_t>(static_cast<std::uint16_t>(slot.references) + 1U);
        return 0;
    }
    const std::int32_t firstBlock = FindFreePaletteBlocks(palette.mode, palette.colourCount);
    if (firstBlock < 0)
        return 1;
    slot.mode = static_cast<std::uint8_t>(palette.mode);
    slot.blockCount = static_cast<std::uint8_t>((static_cast<std::uint32_t>(palette.colourCount) + 15U) >> 4U);
    slot.references = 1;
    slot.index = static_cast<std::int16_t>(index);
    slot.firstBlock = static_cast<std::int16_t>(firstBlock);
    ReservePaletteBlocks(firstBlock, palette.colourCount);
    dc::sdk::SetPaletteData(firstBlock * 16, palette.colours, palette.colourCount);
    return 0;
}

// @verified - d
void ReleasePaletteReference(std::int32_t index) {
    if (g_paletteDisabled == 0 && index < dc::sdk::g_graphicsState.paletteSlotCount)
        ReleasePaletteSlot(index);
}

// @verified - d
void SetSelectedPalette(std::int32_t index) {
    g_selectedPalette = index;
}


extern "C" KMVERTEXBUFFDESC _nj_vertex_buffer_;

PolygonContextPreset polygonContextPresets[8] = {
    {SHEN_FIELD(listType) 0, SHEN_FIELD(colourType) 0, SHEN_FIELD(shadingMode) 1, SHEN_FIELD(useAlpha) 0, SHEN_FIELD(useSpecular) 0},
    {SHEN_FIELD(listType) 0, SHEN_FIELD(colourType) 0, SHEN_FIELD(shadingMode) 1, SHEN_FIELD(useAlpha) 0, SHEN_FIELD(useSpecular) 0},
    {SHEN_FIELD(listType) 2, SHEN_FIELD(colourType) 0, SHEN_FIELD(shadingMode) 1, SHEN_FIELD(useAlpha) 1, SHEN_FIELD(useSpecular) 0},
    {SHEN_FIELD(listType) 2, SHEN_FIELD(colourType) 0, SHEN_FIELD(shadingMode) 1, SHEN_FIELD(useAlpha) 1, SHEN_FIELD(useSpecular) 0},
    {SHEN_FIELD(listType) 0, SHEN_FIELD(colourType) 0, SHEN_FIELD(shadingMode) 3, SHEN_FIELD(useAlpha) 1, SHEN_FIELD(useSpecular) 0},
    {SHEN_FIELD(listType) 2, SHEN_FIELD(colourType) 0, SHEN_FIELD(shadingMode) 3, SHEN_FIELD(useAlpha) 1, SHEN_FIELD(useSpecular) 0},
    {SHEN_FIELD(listType) 0, SHEN_FIELD(colourType) 0, SHEN_FIELD(shadingMode) 3, SHEN_FIELD(useAlpha) 1, SHEN_FIELD(useSpecular) 1},
    {SHEN_FIELD(listType) 2, SHEN_FIELD(colourType) 0, SHEN_FIELD(shadingMode) 3, SHEN_FIELD(useAlpha) 1, SHEN_FIELD(useSpecular) 1},
};

void DrawOpaquePolygon(std::int32_t count, const NJS_POLYGON_VTX *vertices) {
    SetPolygonContext(&polygonContextPresets[0].listType);
    DrawPolygonVertices(count, 0, vertices);
}

void DrawOpaquePolygonFormat(std::int32_t count, std::int32_t format, const void *vertices) {
    SetPolygonContext(&polygonContextPresets[1].listType);
    DrawPolygonVertices(count, format, vertices);
}

void DrawTranslucentPolygon(std::int32_t count, const NJS_POLYGON_VTX *vertices) {
    SetPolygonContext(&polygonContextPresets[2].listType);
    DrawPolygonVertices(count, 0, vertices);
}

void DrawTranslucentPolygonFormat(std::int32_t count, std::int32_t format, const void *vertices) {
    SetPolygonContext(&polygonContextPresets[3].listType);
    DrawPolygonVertices(count, format, vertices);
}

void DrawOpaqueTexture(std::int32_t count, const NJS_TEXTUREH_VTX *vertices, std::uint32_t texture) {
    if (SetTexturedPolygonContext(&polygonContextPresets[4].listType, texture) == 0)
        DrawTextureVertices(count, vertices);
}

void DrawTranslucentTexture(std::int32_t count, const NJS_TEXTUREH_VTX *vertices, std::uint32_t texture) {
    if (SetTexturedPolygonContext(&polygonContextPresets[5].listType, texture) == 0)
        DrawTextureVertices(count, vertices);
}

void DrawOpaqueTextureH(std::int32_t count, const NJS_TEXTUREH_VTX *vertices, std::uint32_t texture) {
    if (SetTexturedPolygonContext(&polygonContextPresets[6].listType, texture) == 0)
        DrawTextureHVertices(count, vertices);
}

void DrawTranslucentTextureH(std::int32_t count, const NJS_TEXTUREH_VTX *vertices, std::uint32_t texture) {
    if (SetTexturedPolygonContext(&polygonContextPresets[7].listType, texture) == 0)
        DrawTextureHVertices(count, vertices);
}

void SetPolygonContext(const std::int32_t *value) {
    g_ninjaCurrentContext->RenderState = 0x600608U;
    g_ninjaCurrentContext->ListType = static_cast<KMLISTTYPE>(*value++);
    g_ninjaCurrentContext->ColorType = static_cast<KMCOLORTYPE>(*value++);
    g_ninjaCurrentContext->ShadingMode = static_cast<KMSHADINGMODE>(*value++);
    g_ninjaCurrentContext->bUseAlpha = static_cast<KMBOOLEAN>(*value++);
    g_ninjaCurrentContext->bUseSpecular = static_cast<KMBOOLEAN>(*value);
    kmProcessVertexRenderState(g_ninjaCurrentContext);
    g_ninjaCurrentContext->GLOBALPARAMBUFFER &= 0xfffcff3fU;
    g_ninjaCurrentContext->GLOBALPARAMBUFFER |= dc::sdk::g_mt7DrawControls.flags;
    g_ninjaCurrentContext->TSPPARAMBUFFER &= 0x031ff0ffU;
    g_ninjaCurrentContext->TSPPARAMBUFFER |= ((dc::sdk::g_mt7AlphaBlendMask ^ 0xfcU) << 24) | dc::sdk::g_mt7DrawControls.tsp;
    kmSetVertexRenderState(g_ninjaCurrentContext);
}

std::int32_t SetTexturedPolygonContext(const std::int32_t *value, std::int32_t texture) {
    if (g_textureIndexMap[texture].references == 0)
        return 1;
    texture = g_textureIndexMap[texture].surface;
    TextureCacheSurface *surface;
    g_ninjaCurrentContext->pTextureSurfaceDesc = &(surface = &g_textureCacheSurfaces[texture])->surface;
    g_ninjaCurrentContext->RenderState = 0x600608U;
    g_ninjaCurrentContext->ListType = static_cast<KMLISTTYPE>(*value++);
    g_ninjaCurrentContext->ColorType = static_cast<KMCOLORTYPE>(*value++);
    g_ninjaCurrentContext->ShadingMode = static_cast<KMSHADINGMODE>(*value++);
    g_ninjaCurrentContext->bUseAlpha = static_cast<KMBOOLEAN>(*value++);
    g_ninjaCurrentContext->bUseSpecular = static_cast<KMBOOLEAN>(*value);
    switch ((static_cast<std::int32_t>(surface->tcw) >> 27) & 7) {
    case 5:
    case 6:
        g_ninjaCurrentContext->RenderState |= 0x80000U;
        if (g_paletteDisabled)
            g_ninjaCurrentContext->PaletteBank = g_selectedPalette;
        else if (g_selectedPalette < dc::sdk::g_graphicsState.paletteSlotCount && dc::sdk::g_graphicsState.paletteSlots[g_selectedPalette].references)
            g_ninjaCurrentContext->PaletteBank = dc::sdk::g_graphicsState.paletteSlots[g_selectedPalette].firstBlock;
        break;
    }
    kmProcessVertexRenderState(g_ninjaCurrentContext);
    g_ninjaCurrentContext->GLOBALPARAMBUFFER &= 0xfffcff3fU;
    g_ninjaCurrentContext->GLOBALPARAMBUFFER |= dc::sdk::g_mt7DrawControls.flags;
    g_ninjaCurrentContext->TSPPARAMBUFFER &= 0x031ff0ffU;
    g_ninjaCurrentContext->TSPPARAMBUFFER |= ((dc::sdk::g_mt7AlphaBlendMask ^ 0xfcU) << 24) | dc::sdk::g_mt7DrawControls.tsp;
    kmSetVertexRenderState(g_ninjaCurrentContext);
    return 0;
}

const PolygonVertexFormat polygonVertexFormats[18] = {
    {SHEN_FIELD(words) 4, SHEN_FIELD(colour) 3},
    {SHEN_FIELD(words) 7, SHEN_FIELD(colour) 0},
    {SHEN_FIELD(words) 0, SHEN_FIELD(colour) 0},
    {SHEN_FIELD(words) 7, SHEN_FIELD(colour) 5},
    {SHEN_FIELD(words) 0, SHEN_FIELD(colour) 0},
    {SHEN_FIELD(words) 13, SHEN_FIELD(colour) 0},
    {SHEN_FIELD(words) 0, SHEN_FIELD(colour) 0},
    {SHEN_FIELD(words) 0, SHEN_FIELD(colour) 0},
    {SHEN_FIELD(words) 0, SHEN_FIELD(colour) 0},
    {SHEN_FIELD(words) 5, SHEN_FIELD(colour) 3},
    {SHEN_FIELD(words) 0, SHEN_FIELD(colour) 0},
    {SHEN_FIELD(words) 11, SHEN_FIELD(colour) 5},
    {SHEN_FIELD(words) 0, SHEN_FIELD(colour) 0},
    {SHEN_FIELD(words) 0, SHEN_FIELD(colour) 0},
    {SHEN_FIELD(words) 0, SHEN_FIELD(colour) 0},
    {SHEN_FIELD(words) 0, SHEN_FIELD(colour) 0},
    {SHEN_FIELD(words) 0, SHEN_FIELD(colour) 0},
    {SHEN_FIELD(words) 9, SHEN_FIELD(colour) 0},
};

inline void SubmitPolygonGlobalParam() {
    std::uint32_t list = _nj_vertex_buffer_.pCurrentListState->ListType;
    std::uint32_t address = reinterpret_cast<std::uint32_t>(_nj_vertex_buffer_.pCurrentPtr[list]);
    const std::uint32_t size = _nj_vertex_buffer_.pCurrentListState->GlobalParamSize;
    reinterpret_cast<volatile std::uint32_t *>(0xff000038U)[0] = address >> 24;
    reinterpret_cast<volatile std::uint32_t *>(0xff000038U)[1] = address >> 24;
    address = (address & 0x03ffffffU) | 0xe0000000U;
    kmyMemCopy(reinterpret_cast<void *>(address), _nj_vertex_buffer_.pGlobalParam, size);
    asm volatile("pref @%0" : : "r"(address));
    if (size == 64)
        asm volatile("pref @%0" : : "r"(address + 32));
    _nj_vertex_buffer_.pCurrentPtr[list] += size / 4;
}

inline void SubmitPolygonVertex(const void *vertex) {
    std::uint32_t list = _nj_vertex_buffer_.pCurrentListState->ListType;
    std::uint32_t address = reinterpret_cast<std::uint32_t>(_nj_vertex_buffer_.pCurrentPtr[list]);
    reinterpret_cast<volatile std::uint32_t *>(0xff000038U)[0] = address >> 24;
    reinterpret_cast<volatile std::uint32_t *>(0xff000038U)[1] = address >> 24;
    address = (address & 0x03ffffffU) | 0xe0000000U;
    kmyMemCopy(reinterpret_cast<void *>(address), vertex, 32);
    asm volatile("pref @%0" : : "r"(address));
    _nj_vertex_buffer_.pCurrentPtr[list] += 32 / 4;
}

void DrawPolygonVertices(std::int32_t count, std::int32_t format, const void *vertices) {
    const float *vertex = static_cast<const float *>(vertices);
    const PolygonVertexFormat *const layout = &polygonVertexFormats[format];
    SubmitPolygonGlobalParam();
    KMVERTEX0 packet;
    packet.ParamControlWord = KM_VERTEXPARAM_NORMAL;
    for (; count > 0; --count) {
        if (count == 1)
            packet.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
        if (dc::sdk::g_screenTextureTransformEnabled) {
            Matrix4x4::TransformPoint(*reinterpret_cast<const Vector3 *>(vertex), *reinterpret_cast<Vector3 *>(&packet.fX));
            packet.fInvW = 1.0f / packet.fZ;
        } else {
            packet.fX = vertex[0];
            packet.fY = vertex[1];
            packet.fInvW = 1.0f / vertex[2];
        }
        packet.uBaseRGB.dwPacked = reinterpret_cast<const std::uint32_t *>(vertex)[layout->colour];
        SubmitPolygonVertex(&packet);
        vertex += layout->words;
    }
}

void DrawTextureVertices(std::int32_t count, const NJS_TEXTUREH_VTX *vertices) {
    SubmitPolygonGlobalParam();
    KMVERTEX3 packet;
    packet.ParamControlWord = KM_VERTEXPARAM_NORMAL;
    for (; count > 0; --count, ++vertices) {
        if (count == 1)
            packet.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
        if (dc::sdk::g_screenTextureTransformEnabled) {
            Matrix4x4::TransformPoint(*reinterpret_cast<const Vector3 *>(&vertices->x), *reinterpret_cast<Vector3 *>(&packet.fX));
            packet.fInvW = 1.0f / packet.fZ;
        } else {
            packet.fX = vertices->x;
            packet.fY = vertices->y;
            packet.fInvW = 1.0f / vertices->z;
        }
        packet.fU = vertices->u;
        packet.fV = vertices->v;
        packet.uBaseRGB.dwPacked = vertices->bcol;
        SubmitPolygonVertex(&packet);
    }
}

void DrawTextureHVertices(std::int32_t count, const NJS_TEXTUREH_VTX *vertices) {
    SubmitPolygonGlobalParam();
    KMVERTEX3 packet;
    packet.ParamControlWord = KM_VERTEXPARAM_NORMAL;
    for (; count > 0; --count, ++vertices) {
        if (count == 1)
            packet.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
        if (dc::sdk::g_screenTextureTransformEnabled) {
            Matrix4x4::TransformPoint(*reinterpret_cast<const Vector3 *>(&vertices->x), *reinterpret_cast<Vector3 *>(&packet.fX));
            packet.fInvW = 1.0f / packet.fZ;
        } else {
            packet.fX = vertices->x;
            packet.fY = vertices->y;
            packet.fInvW = 1.0f / vertices->z;
        }
        packet.fU = vertices->u;
        packet.fV = vertices->v;
        packet.uBaseRGB.dwPacked = vertices->bcol;
        packet.uOffsetRGB.dwPacked = vertices->ocol;
        SubmitPolygonVertex(&packet);
    }
}
} // namespace s2
} // namespace shenmue

#endif
