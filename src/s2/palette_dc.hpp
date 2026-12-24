#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "common/legacy_types.hpp"
#include "platform/dc/ninja.hpp"

#define PAL_LAYOUT_NAME_(line) PALLayoutCheck##line
#define PAL_LAYOUT_NAME(line) PAL_LAYOUT_NAME_(line)
#define PAL_LAYOUT(condition) typedef char PAL_LAYOUT_NAME(__LINE__)[(condition) ? 1 : -1]
namespace shenmue {
namespace s2 {

struct PaletteSlot {
    std::int16_t firstBlock;
    std::uint8_t mode;
    std::uint8_t blockCount;
    std::int16_t references;
    std::int16_t index;
};

struct PaletteData {
    std::int16_t index;
    std::int16_t mode;
    const void * SHENMUE_DC_PTR32 colours;
    std::int32_t colourCount;
};

struct PolygonContextPreset {
    std::int32_t listType, colourType, shadingMode, useAlpha, useSpecular;
};

struct PolygonVertexFormat {
    std::int32_t words, colour;
};

PAL_LAYOUT(sizeof(PaletteSlot) == 8);
PAL_LAYOUT(offsetof(PaletteSlot, references) == 4);
PAL_LAYOUT(sizeof(PaletteData) == 0x0c);
PAL_LAYOUT(offsetof(PaletteData, colours) == 4);
PAL_LAYOUT(sizeof(PolygonContextPreset) == 0x14);
PAL_LAYOUT(sizeof(PolygonVertexFormat) == 8);

extern "C" void *kmyMemCopy(void *destination, const void *source, std::uint32_t bytes);

extern std::uint16_t g_paletteBlockMasks[4];
extern std::int32_t g_paletteDisabled;
extern std::int32_t g_selectedPalette;
extern PolygonContextPreset polygonContextPresets[8];
extern const PolygonVertexFormat polygonVertexFormats[18];

void InitializePaletteSlots(PaletteSlot *slots, std::int32_t count);
void ResetPaletteSlots();
std::int32_t FindFreePaletteBlocks(std::int32_t mode, std::int32_t colourCount);
void ReservePaletteBlocks(std::int32_t firstBlock, std::int32_t colourCount);
void ReleasePaletteSlot(std::int32_t index);
std::int32_t GetPaletteFirstBlock(std::int32_t index);
void UpdatePaletteColours(std::int32_t index, const void *colours);
void SetPaletteColours(std::int32_t index, const void *colours);
void SetPaletteDisabled(std::int32_t disabled);
std::int32_t LoadPaletteReference(std::int32_t index, const PaletteData &palette);
void ReleasePaletteReference(std::int32_t index);
void SetSelectedPalette(std::int32_t index);
void DrawOpaquePolygon(std::int32_t count, const NJS_POLYGON_VTX *vertices);
void DrawOpaquePolygonFormat(std::int32_t count, std::int32_t format, const void *vertices);
void DrawTranslucentPolygon(std::int32_t count, const NJS_POLYGON_VTX *vertices);
void DrawTranslucentPolygonFormat(std::int32_t count, std::int32_t format, const void *vertices);
void DrawOpaqueTexture(std::int32_t count, const NJS_TEXTUREH_VTX *vertices, std::uint32_t texture);
void DrawTranslucentTexture(std::int32_t count, const NJS_TEXTUREH_VTX *vertices, std::uint32_t texture);
void DrawOpaqueTextureH(std::int32_t count, const NJS_TEXTUREH_VTX *vertices, std::uint32_t texture);
void DrawTranslucentTextureH(std::int32_t count, const NJS_TEXTUREH_VTX *vertices, std::uint32_t texture);
void SetPolygonContext(const std::int32_t *preset);
std::int32_t SetTexturedPolygonContext(const std::int32_t *preset, std::int32_t texture);
void DrawPolygonVertices(std::int32_t count, std::int32_t format, const void *vertices);
void DrawTextureVertices(std::int32_t count, const NJS_TEXTUREH_VTX *vertices);
void DrawTextureHVertices(std::int32_t count, const NJS_TEXTUREH_VTX *vertices);

}
}
#undef PAL_LAYOUT_NAME
#undef PAL_LAYOUT_NAME_
#undef PAL_DATA
#undef PAL_INIT
#undef PAL_LAYOUT

#endif
