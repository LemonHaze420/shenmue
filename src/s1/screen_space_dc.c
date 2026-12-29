#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/screen_space_dc.h"
#include "common/math_dc.h"
#include "s1/ui_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#endif

#if defined(SHENMUE_S1_SHC)
#pragma inline(DrawScreenSpaceSpriteInternal)
static void DrawScreenSpaceSpriteInternal(const ScreenSpaceParams *params, int32_t screenMode, bool coloured) {
#else
void AdjustScreenSpaceWithParams_0(const ScreenSpaceParams *params, int32_t screenMode) {
#endif
    OriginalStrip strip;
#if SHENMUE_IS_S1 && !(defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP))
    if (!g_framePresentationPermission)
        return;
#endif

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
#if defined(SHENMUE_S1_SHC)
    (&strip)->vertexCount = 0;
    (&strip)->normalizedY1 = (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY2 = (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    if (coloured)
        (&strip)->vertexCount = (uint32_t)screenMode;
#else
#if SHENMUE_IS_S1
    strip.vertexCount = (uint32_t)screenMode;
#else
    strip.vertexCount = 0;
#endif
    strip.normalizedY1 = strip.normalizedX2 = strip.normalizedY3 = 0.0f;
    strip.normalizedY2 = strip.normalizedX3 = 1.0f;
#endif
    UILayout_BuildQuad(&strip, params->alignmentType, ((int32_t)(params->halfScreenX)), ((int32_t)(params->halfScreenY)), params->scaledWidth,
        params->scaledHeight, params->positionScaleX, params->positionScaleY, params->angle);
    (&strip)->flags |= params->flags14 | 0x400U;
    SetRenderFlags_UnmapAndDraw_0(&strip, params->pvrSurfaceIndex, params->depthOrScale);
}

#if defined(SHENMUE_S1_SHC)
void DrawScreenSpaceSprite(const ScreenSpaceParams *params) {
    DrawScreenSpaceSpriteInternal(params, 0, false);
}

void AdjustScreenSpaceWithParams_0(const ScreenSpaceParams *params, int32_t screenMode) {
    DrawScreenSpaceSpriteInternal(params, screenMode, true);
}
#endif

#if SHENMUE_IS_DEMO

void AdjustScreenSpaceWithParams(const ScreenSpaceParams *params, uint32_t colour, int32_t screenMode) {
    IconSpriteFrame *frame;
    int32_t texture;
    OriginalStrip strip;
    strip.flags = 0;
    strip.corner0 = (colour & 0xff000000U) | 0x00ffffffU;
    strip.vertexCount = colour & 0x00ffffffU;
    strip.normalizedY1 = strip.normalizedX2 = strip.normalizedY3 = 0.0f;
    strip.normalizedY2 = strip.normalizedX3 = 1.0f;
    UILayout_BuildQuad(&strip, params->alignmentType, ((int32_t)(params->halfScreenX)), ((int32_t)(params->halfScreenY)), params->scaledWidth,
        params->scaledHeight, params->positionScaleX, params->positionScaleY, params->angle);
    frame = &(kIconSpriteFrames[params->pvrSurfaceIndex]);
    strip.normalizedY1 = frame->u0;
    strip.normalizedX2 = frame->v0;
    strip.normalizedY2 = frame->u1;
    strip.normalizedX3 = frame->v1;
    strip.flags |= params->flags14 | 0x400U;
    texture = frame->bank > 14 ? 0 : g_commonIconTextures[frame->bank];
    SetRenderFlags_UnmapAndDraw_0(&strip, texture, params->depthOrScale);
}

void AdjustDefaultScreenSpace(const ScreenSpaceParams *params) {
    AdjustScreenSpaceWithParams(params, 0xff000000U, 0);
}
#endif

void DrawMiddleOfScreenStretchedAdjusted(uint32_t colour, float extent) {
    OriginalStrip strip;
#if SHENMUE_IS_S1 && !(defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP))
    if (!g_framePresentationPermission)
        return;
#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedY1 = (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY2 = (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    (&strip)->corner0 = colour;
    AdjustAspectRatioMatrix(&strip, 5, 320, 240, 640, 480);
    (&strip)->flags |= 0x400U;
#else
    strip.flags = 0;
    strip.corner0 = colour;
    strip.vertexCount = 0;
    strip.normalizedY1 = strip.normalizedX2 = strip.normalizedY3 = 0.0f;
    strip.normalizedY2 = strip.normalizedX3 = 1.0f;
    AdjustAspectRatioMatrix(&strip, 5, 320, 240, 640, 480, 0);
    strip.flags |= 0x400U;
#endif
    DrawOriginalStrip(&strip, extent);
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void DrawScreenSpaceFill(const ScreenSpaceFillParams *params) {
#else
void AdjustScreenSpaceWithRenderFlags(const ScreenSpaceFillParams *params, int32_t screenMode) {
#endif
    OriginalStrip strip;
#if SHENMUE_IS_S1 && !(defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP))
    if (!g_framePresentationPermission)
        return;
#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedY1 = (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY2 = (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    (&strip)->corner0 = params->colour;
    AdjustAspectRatioMatrix(&strip, 5, ((int32_t)(params->halfScreenX)), ((int32_t)(params->halfScreenY)), params->scaledWidth, params->scaledHeight);
    (&strip)->flags |= 0x400U;
#else
    strip.flags = 0;
    strip.corner0 = params->colour;
    strip.vertexCount = 0;
    strip.normalizedY1 = strip.normalizedX2 = strip.normalizedY3 = 0.0f;
    strip.normalizedY2 = strip.normalizedX3 = 1.0f;
    AdjustAspectRatioMatrix(&strip, 5, ((int32_t)(params->halfScreenX)), ((int32_t)(params->halfScreenY)), params->scaledWidth, params->scaledHeight, 0);
    strip.flags |= 0x400U;
#endif
    DrawOriginalStrip(&strip, params->maxExtent);
}

#endif
