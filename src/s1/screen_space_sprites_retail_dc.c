#include "s1/screen_space_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#define SHENMUE_ICON_SPRITE_FRAMES_OWNER
#include "s1/ui_sprite_data_retail_dc.h"
#undef SHENMUE_ICON_SPRITE_FRAMES_OWNER

int32_t GetCommonIconTexture(uint16_t bank) {
    if (bank >= 12)
        return g_commonIconTextures[0];
    return g_commonIconTextures[bank];
}

void DrawIconSprite(SHEN_CONST ScreenSpaceParams *params, uint32_t colour) {
    OriginalStrip strip;
#if !defined(SHENMUE_S1_SHC)
    uint16_t texture;
#endif
    const IconSpriteFrame *frame = &(kIconSpriteFrames[params->pvrSurfaceIndex]);
    if (!g_framePresentationPermission)
        return;

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedY1 = (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedX3 = (&strip)->normalizedY2 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    (&strip)->vertexCount = colour & 0x00ffffffU;
    (&strip)->corner0 = (colour & 0xff000000U) | 0x00ffffffU;
    UILayout_BuildQuad(&strip, params->alignmentType, ((int32_t)(params->halfScreenX)), ((int32_t)(params->halfScreenY)), params->scaledWidth,
        params->scaledHeight, params->positionScaleX, params->positionScaleY, params->angle);
    (&strip)->normalizedY1 = ((float)(frame->u0)) * 0.125f;
    (&strip)->normalizedX2 = ((float)(frame->v0)) * 0.125f;
    (&strip)->normalizedY2 = ((float)(frame->u1)) * 0.125f;
    (&strip)->normalizedX3 = ((float)(frame->v1)) * 0.125f;
    (&strip)->flags |= params->flags14 | 0x400U;
#if defined(SHENMUE_S1_SHC)
    SetRenderFlags_UnmapAndDraw_0(&strip, (uint16_t)GetCommonIconTexture(frame->bank), params->depthOrScale);
#else
    texture = (uint16_t)GetCommonIconTexture(frame->bank);
    SetRenderFlags_UnmapAndDraw_0(&strip, texture, params->depthOrScale);
#endif
}

void AdjustDefaultScreenSpace(const ScreenSpaceParams *params) {
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (g_framePresentationPermission)
#endif
        DrawIconSprite(params, 0xff000000U);
}

void AdjustScreenSpaceWithParams(const ScreenSpaceParams *params, uint32_t colour, int32_t unused0) {
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (g_framePresentationPermission)
#endif
        DrawIconSprite(params, (colour & 0x00ffffffU) | 0xff000000U);
}

void AdjustScreenSpaceWithAlpha(const ScreenSpaceParams *params, uint32_t colour) {
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (g_framePresentationPermission)
#endif
        DrawIconSprite(params, colour & 0xff000000U);
}

#if defined(SHENMUE_S1_SHC)
static int16_t cashDigits[10] = {277, 278, 279, 280, 281, 282, 283, 284, 285, 286};

void SetCashDigits(ScreenSpaceParams *sprites, int32_t value) {
    extern const int32_t cashDenominations[8];
    ScreenSpaceParams *digits = sprites;
    const int32_t *denomination = cashDenominations;
    int32_t index;
    for (index = 0; index < 8; ++index) {
        int16_t *digit = cashDigits;
        while (value >= *denomination) {
            value -= *denomination;
            ++digit;
        }
        digits->pvrSurfaceIndex = *digit;
        ++digits;
        ++denomination;
    }
}

void DrawCashDigits(ScreenSpaceParams *digits, uint32_t colour) {
    int8_t first = 0;
    for (; first < 7; ++first, ++digits) {
        if (digits->pvrSurfaceIndex != 277)
            break;
    }
    for (; first < 8; ++first, ++digits)
        DrawIconSprite(digits, colour);
}
#endif

#endif
