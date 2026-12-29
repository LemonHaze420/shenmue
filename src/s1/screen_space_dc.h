#if !defined(__cplusplus) && !defined(SHENMUE_S1_SCREEN_SPACE_HPP)
#define SHENMUE_S1_SCREEN_SPACE_HPP

#include "shenmue_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/types_dc.h"
#endif

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#pragma pack(push, 1)
struct OriginalStrip {
    uint32_t flags;
    float x0;
    float y0;
    float x1;
    float y1;
    float x2;
    float y2;
    float x3;
    float y3;
    uint32_t corner0;
    uint32_t corner1;
    uint32_t corner2;
    uint32_t corner3;
    uint32_t vertexCount;
    float normalizedX0;
    float normalizedY0;
    float normalizedX1;
    float normalizedY1;
    float normalizedX2;
    float normalizedY2;
    float normalizedX3;
    float normalizedY3;
};

struct ScreenSpaceParams {
    float halfScreenX;
    float halfScreenY;
    float positionScaleX;
    float positionScaleY;
    float depthOrScale;
    uint16_t flags14;
    uint16_t flags16;
    uint32_t angle;
    int16_t pvrSurfaceIndex;
    int16_t scaledWidth;
    int16_t scaledHeight;
    uint8_t alignmentType;
    uint8_t reserved23;
};

struct ScreenSpaceFillParams {
    float halfScreenX;
    float halfScreenY;
    float positionScaleX;
    float positionScaleY;
    float maxExtent;
    uint32_t colour;
    int16_t scaledWidth;
    int16_t scaledHeight;
    uint32_t angle;
    uint8_t alignmentType;
};

struct ShenmueSurfaceBuffer {
    uint16_t width;
    uint16_t height;
    uint8_t layout;
    uint8_t format;
    int16_t updateDepth;
    int16_t surfaces[2];
    uint16_t *pixels;
    uint8_t selectedSurface;
    uint8_t reserved11[3];
};
#pragma pack(pop)










#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
extern const uint32_t kSurfaceLayouts[2];
extern const uint32_t kSurfaceFormats[4];
#define TASK_SHAD ((shen_name)(SHEN_NAME4('S', 'H', 'A', 'D')))
#define TASK_SURF ((shen_name)(SHEN_NAME4('S', 'U', 'R', 'F')))
void SetRenderFlags_UnmapAndDraw_0(OriginalStrip *strip, int32_t texture2D, float maxExtent);
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void DrawOriginalStrip(SHEN_CONST OriginalStrip *strip, float maxExtent);
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void AdjustScaledScreenSpaceWithRenderFlags(const ScreenSpaceFillParams *params);
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void DrawBorderedRectangle(float x, float y, float depth, uint32_t fillColour, uint32_t borderColour, int32_t width, int32_t height);
#endif
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void AdjustAspectRatioMatrix(
    OriginalStrip *strip, int32_t alignmentType, int32_t horizontalPosition, int32_t verticalPosition, int32_t width, int32_t height);
#define PlaceScreenQuad AdjustAspectRatioMatrix
#else
void AdjustAspectRatioMatrix(
    OriginalStrip *strip, int32_t alignmentType, int32_t horizontalPosition, int32_t verticalPosition, int32_t width, int32_t height, int32_t screenMode);
#define PlaceScreenQuad(strip, alignment, x, y, width, height) AdjustAspectRatioMatrix(strip, alignment, x, y, width, height, 0)
#endif
void aspect_ratio_2(OriginalStrip *strip, int32_t left, int32_t top, int32_t right, int32_t bottom, int32_t screenMode);
void UILayout_BuildQuad(OriginalStrip *strip, int32_t alignmentType, int32_t halfWidth, int32_t halfHeight, int32_t scaledWidth, int32_t scaledHeight,
    float positionScaleX, float positionScaleY, uint32_t angle);
void AdjustScreenSpaceWithParams_0(const ScreenSpaceParams *params, int32_t screenMode);
#if defined(SHENMUE_S1_SHC)
void DrawScreenSpaceSprite(const ScreenSpaceParams *params);
#else
#define DrawScreenSpaceSprite(params) AdjustScreenSpaceWithParams_0(params, 0)
#endif
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void DrawScreenSpaceFill(const ScreenSpaceFillParams *params);
void DrawScaledScreenSpaceFill(const ScreenSpaceFillParams *packet);
#else
void AdjustScreenSpaceWithRenderFlags(const ScreenSpaceFillParams *params, int32_t screenMode);
#define DrawScreenSpaceFill(params) AdjustScreenSpaceWithRenderFlags(params, 0)
#define DrawScaledScreenSpaceFill(params) AdjustScreenSpaceWithRenderFlags(params, 1)
#endif
void AdjustDefaultScreenSpace(const ScreenSpaceParams *params);
void AdjustScreenSpaceWithParams(const ScreenSpaceParams *params, uint32_t flags, int32_t screenMode);
void AdjustScreenSpaceWithAlpha(const ScreenSpaceParams *params, uint32_t colour);
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void DrawMiddleOfScreenStretchedAdjusted(uint32_t colour, float maxExtent);
#endif
int32_t CreateDXPVRTextureBuffer(uint32_t width, uint32_t height, uint16_t format);
ShenmueSurfaceBuffer *SurfaceAllocation(int32_t width, int32_t height, int32_t layout, int32_t format);
void SurfaceAllocateBackBuffer(ShenmueSurfaceBuffer *surface);
uint16_t *SurfaceLock(ShenmueSurfaceBuffer *surface);
void SurfaceUnlock(ShenmueSurfaceBuffer *surface);
void SurfaceSwap(ShenmueSurfaceBuffer *surface);
int32_t SurfaceDisplayedTexture(const ShenmueSurfaceBuffer *surface);
void SurfaceRelease(ShenmueSurfaceBuffer *surface);
int32_t SurfaceDetachTexture(ShenmueSurfaceBuffer *surface);

extern int32_t (*g_getAspectRatioModeFunction)();

#endif
