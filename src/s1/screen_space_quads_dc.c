#include "s1/screen_space_dc.h"
#include "common/math_dc.h"
#if SHENMUE_IS_DEMO
#include "platform/dc/ninja_dc.h"
#include "platform/dc/screen_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>
#endif
#if SHENMUE_IS_S1
#include "platform/dc/ninja_dc.h"
#include "platform/dc/screen_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void DrawOriginalStrip(SHEN_CONST OriginalStrip *strip, float maxExtent) {
    NJS_POLYGON_VTX vertices[4];
    float depth;
    if (0.0f > maxExtent) {
        maxExtent *= -1.0f;
        depth = 1.0f;
        if (1.0f > maxExtent)
            maxExtent = 1.0f;
        depth /= maxExtent;
    } else {
        depth = maxExtent + 100.0f;
    }
    vertices[0].z = vertices[1].z = vertices[2].z = vertices[3].z = depth;
    vertices[0].x = strip->x0;
    vertices[0].y = strip->y0;
    vertices[1].x = strip->x1;
    vertices[1].y = strip->y1;
    vertices[2].x = strip->x2;
    vertices[2].y = strip->y2;
    vertices[3].x = strip->x3;
    vertices[3].y = strip->y3;
    if (strip->flags & 8U) {
        vertices[0].col = strip->corner0;
        vertices[1].col = strip->corner1;
        vertices[2].col = strip->corner2;
        vertices[3].col = strip->corner3;
    } else {
        vertices[0].col = strip->corner0;
        vertices[1].col = strip->corner0;
        vertices[2].col = strip->corner0;
        vertices[3].col = strip->corner0;
    }
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    if (strip->flags & 0x400U)
        DrawTranslucentScreenPolygon(4, vertices);
    else
        DrawOpaqueScreenPolygon(4, vertices);
#else
    if (strip->flags & 0x400U)
        njDrawPolygon(vertices, 4, 1);
    else
        njDrawPolygon(vertices, 4, 0);
#endif
}

void SetRenderFlags_UnmapAndDraw_0(OriginalStrip *strip, int32_t texture2D, float maxExtent) {
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    static KMBLENDINGMODE blendModes[][2] = {{KM_SRCALPHA, KM_INVSRCALPHA}, {KM_SRCALPHA, KM_ONE}};
    KMBLENDINGMODE source, destination;
    KMBLENDINGMODE *mode;
    int32_t texture;
#endif
    NJS_TEXTUREH_VTX vertices[4];
    float depth;
    float u0;
    float u1;
    float v0;
    float v1;
    if (0.0f > maxExtent) {
        maxExtent *= -1.0f;
        depth = 1.0f;
        if (1.0f > maxExtent)
            maxExtent = 1.0f;
        depth /= maxExtent;
    } else {
        depth = maxExtent + 100.0f;
    }
    vertices[0].z = vertices[1].z = vertices[2].z = vertices[3].z = depth;
    vertices[0].x = strip->x0;
    vertices[0].y = strip->y0;
    vertices[1].x = strip->x1;
    vertices[1].y = strip->y1;
    vertices[2].x = strip->x2;
    vertices[2].y = strip->y2;
    vertices[3].x = strip->x3;
    vertices[3].y = strip->y3;
    if (strip->flags & 0x100U) {
        u0 = strip->normalizedY2;
        u1 = strip->normalizedY1;
    } else {
        u1 = strip->normalizedY2;
        u0 = strip->normalizedY1;
    }
    if (strip->flags & 0x200U) {
        v0 = strip->normalizedX2;
        v1 = strip->normalizedX3;
    } else {
        v0 = strip->normalizedX3;
        v1 = strip->normalizedX2;
    }
    vertices[0].u = u0;
    vertices[0].v = v0;
    vertices[1].u = u1;
    vertices[1].v = v0;
    vertices[2].u = u0;
    vertices[2].v = v1;
    vertices[3].u = u1;
    vertices[3].v = v1;
    if (strip->flags & 8U) {
        vertices[0].bcol = strip->corner0;
        vertices[1].bcol = strip->corner1;
        vertices[2].bcol = strip->corner2;
        vertices[3].bcol = strip->corner3;
    } else {
        vertices[0].bcol = strip->corner0;
        vertices[1].bcol = strip->corner0;
        vertices[2].bcol = strip->corner0;
        vertices[3].bcol = strip->corner0;
    }
    if (strip->flags & 0x20U) {
        vertices[0].ocol = strip->vertexCount;
        vertices[1].ocol = floatAsU32(strip->normalizedX0);
        vertices[2].ocol = floatAsU32(strip->normalizedY0);
        vertices[3].ocol = floatAsU32(strip->normalizedX1);
    } else {
        vertices[0].ocol = strip->vertexCount;
        vertices[1].ocol = strip->vertexCount;
        vertices[2].ocol = strip->vertexCount;
        vertices[3].ocol = strip->vertexCount;
    }
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    texture = texture2D;
    if (strip->flags & 0x800U) {
        GetSpriteBlend(&source, &destination);
        mode = blendModes[floatAsU32(strip->normalizedY3)];
        SetSpriteBlend(mode[0], mode[1]);
    }
    if (strip->flags & 0x400U)
        DrawTranslucentScreenTexture(4, vertices, texture);
    else
        DrawOpaqueScreenTexture(4, vertices, texture);
    if (strip->flags & 0x800U)
        SetSpriteBlend(source, destination);
#else
    SubmitScreenTextureStrip(((const float *)(vertices)), texture2D, strip->flags, ((int32_t)(floatAsU32(strip->normalizedY3))));
#endif
}

typedef struct StripPoint {
    float x;
    float y;
} StripPoint;

typedef struct StripQuad {
    uint32_t flags;
    StripPoint points[4];
} StripQuad;

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void AdjustAspectRatioMatrix(
    OriginalStrip *strip, int32_t alignment, int32_t horizontalPosition, int32_t verticalPosition, int32_t width, int32_t height) {
#else
void AdjustAspectRatioMatrix(
    OriginalStrip *strip, int32_t alignment, int32_t horizontalPosition, int32_t verticalPosition, int32_t width, int32_t height, int32_t screenMode) {
#endif
    StripQuad *quad = (StripQuad *)strip;
    int32_t left;
    int32_t top;
    switch (alignment / 4) {
    case 0:
        quad->points[0].y = quad->points[1].y = ((float)(verticalPosition));
        quad->points[2].y = quad->points[3].y = ((float)(verticalPosition + height));
        break;
    case 1:
        quad->points[0].y = quad->points[1].y = (float)(top = verticalPosition - height / 2);
        height += top;
        quad->points[2].y = quad->points[3].y = ((float)(height));
        break;
    default:
        quad->points[0].y = quad->points[1].y = ((float)(verticalPosition - height + 1));
        quad->points[2].y = quad->points[3].y = ((float)(verticalPosition + 1));
        break;
    }
    switch (alignment & 3) {
    case 0:
        quad->points[0].x = quad->points[2].x = ((float)(horizontalPosition));
        quad->points[1].x = quad->points[3].x = ((float)(horizontalPosition + width));
        break;
    case 1:
        quad->points[0].x = quad->points[2].x = (float)(left = horizontalPosition - width / 2);
        quad->points[1].x = quad->points[3].x = ((float)(left + width));
        break;
    default:
        quad->points[0].x = quad->points[2].x = ((float)(horizontalPosition - width + 1));
        quad->points[1].x = quad->points[3].x = ((float)(horizontalPosition + 1));
        break;
    }
}

void aspect_ratio_2(OriginalStrip *strip, int32_t left, int32_t top, int32_t right, int32_t bottom, int32_t unused) {
    strip->x0 = ((float)(left));
    strip->y0 = ((float)(top));
    strip->x1 = ((float)(right));
    strip->y1 = ((float)(top));
    strip->x2 = ((float)(left));
    strip->y2 = ((float)(bottom));
    strip->x3 = ((float)(right));
    strip->y3 = ((float)(bottom));
}

void UILayout_BuildQuad(OriginalStrip *strip, int32_t alignmentType, int32_t halfWidth, int32_t halfHeight, int32_t scaledWidth, int32_t scaledHeight,
    float positionScaleX, float positionScaleY, uint32_t angle) {
    Vector2i corners[4];
    float rotation[2][2];
    uint32_t index;
    float x;
    float y;
    switch (alignmentType / 4) {
    case 0:
        corners[0].y = corners[1].y = 0;
        corners[2].y = corners[3].y = scaledHeight;
        break;
    case 1:
        corners[2].y = corners[3].y = scaledHeight / 2;
        corners[0].y = corners[1].y = corners[2].y - scaledHeight;
        break;
    default:
        corners[0].y = corners[1].y = 1 - scaledHeight;
        corners[2].y = corners[3].y = 1;
        break;
    }
    switch (alignmentType & 3) {
    case 0:
        corners[0].x = corners[2].x = 0;
        corners[1].x = corners[3].x = scaledWidth;
        break;
    case 1:
        corners[1].x = corners[3].x = scaledWidth / 2;
        corners[0].x = corners[2].x = corners[1].x - scaledWidth;
        break;
    default:
        corners[0].x = corners[2].x = 1 - scaledWidth;
        corners[1].x = corners[3].x = 1;
        break;
    }
    x = ((float)(halfWidth));
    y = ((float)(halfHeight));
    if (angle) {
        rotation[0][0] = rotation[1][1] = CosFixed(angle);
        rotation[0][1] = SinFixed(angle);
        rotation[1][0] = -rotation[0][1];
        rotation[0][0] *= positionScaleX;
        rotation[0][1] *= positionScaleX;
        rotation[1][0] *= positionScaleY;
        rotation[1][1] *= positionScaleY;
        for (index = 0; index < 4; ++index) {
            (&strip->x0)[index * 2] = ((float)(corners[index].x)) * rotation[0][0] + ((float)(corners[index].y)) * rotation[1][0] + x;
            (&strip->x0)[index * 2 + 1] = ((float)(corners[index].x)) * rotation[0][1] + ((float)(corners[index].y)) * rotation[1][1] + y;
        }
    } else {
        for (index = 0; index < 4; ++index) {
            (&strip->x0)[index * 2] = positionScaleX * ((float)(corners[index].x)) + x;
            (&strip->x0)[index * 2 + 1] = positionScaleY * ((float)(corners[index].y)) + y;
        }
    }
}

#if SHENMUE_IS_DEMO
void UILayout_NoOp_0(void) {
}
#endif

#endif
