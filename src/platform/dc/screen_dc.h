#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_SCREEN_HPP)
#define SHENMUE_PLATFORM_DC_SCREEN_HPP
#include "shenmue_dc.h"
#include "platform/dc/ninja_dc.h"
#if !SHENMUE_S2_GCC295
#include <stdbool.h>
#include <stdint.h>
#endif
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "common/math_dc.h"
enum {
    kStripTranslucent = 1,
    kStripPackedColour = 2,
    kStripAlpha = 4,
    kStripSpecular = 8,
    kStripTextured = 16
};

void SetScreenStripMode(int16_t index);
void GetSpriteBlend(KMBLENDINGMODE *source, KMBLENDINGMODE *destination);
void SetSpriteBlend(KMBLENDINGMODE source, KMBLENDINGMODE destination);
void DrawOpaqueScreenPolygon(int32_t count, const NJS_POLYGON_VTX *vertices);
void DrawTranslucentScreenPolygon(int32_t count, const NJS_POLYGON_VTX *vertices);
void DrawOpaqueScreenTexture(int32_t count, const NJS_TEXTUREH_VTX *vertices, int32_t texture);
void DrawTranslucentScreenTexture(int32_t count, const NJS_TEXTUREH_VTX *vertices, int32_t texture);
#else
void SubmitScreenTextureStrip(const float *vertices, int32_t texture, uint32_t flags, int32_t blendMode);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
typedef struct {
    KMLISTTYPE list;
    KMCOLORTYPE colour;
    KMSHADINGMODE shading;
    KMBOOLEAN alpha;
    KMBOOLEAN specular;
} ScreenStripMode;

typedef struct {
    float x, y, z;
    uint32_t baseColour;
    uint32_t modifiedColour;
} ScreenModifierVertex;

typedef struct {
    Vector3 a, b, c;
} ScreenModifierTriangle;

enum { kLeadingTriangle, kTrailingTriangle, kInteriorTriangle };
#endif

#endif
