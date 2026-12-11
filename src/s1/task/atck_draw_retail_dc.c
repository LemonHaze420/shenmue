#include "shenmue_dc.h"
#include "s1/task/atck_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"

#include <mathf.h>
#include <stddef.h>

Task *g_pATCK = nullptr;
SHEN_ARRAY(int32_t, 5, g_LAPTIME_sprites) = SHEN_ZERO;
ScreenSpaceParams g_atckSpriteParameters = SHEN_ZERO;

void ATCK_DrawSprite(int32_t index, int32_t width, int32_t height, uint32_t angle, int32_t alignment, float x, float y) {
    uint8_t offset;
    const IconSpriteFrame *frame;
    OriginalStrip strip;
    float depth;
    if (!g_framePresentationPermission)
        return;
    offset = ((uint8_t)(((uint32_t)(index)) * 5U));
    frame = ((const IconSpriteFrame *)(((const SHEN_BYTE *)(kAtckSpriteFrames)) + offset));

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY2 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    (&strip)->normalizedY1 = ((float)(frame->u0)) * 0.125f;
    (&strip)->normalizedX2 = ((float)(frame->v0)) * 0.125f;
    (&strip)->normalizedY2 = ((float)(frame->u1)) * 0.125f;
    (&strip)->normalizedX3 = ((float)(frame->v1)) * 0.125f;
    (&strip)->flags |= 0x400U;
    UILayout_BuildQuad(&strip, alignment, ((int32_t)(x)), ((int32_t)(y)), width, height, 1.0f, 1.0f, angle);
    depth = 2.0f;
    if (index == 6)
        depth += 1.0f;
    SetRenderFlags_UnmapAndDraw_0(&strip, g_LAPTIME_sprites[frame->bank], depth);
}

void ATCK_DrawDigit(int32_t digit, int32_t mode, float x, float y, float scale) {
    uint32_t index;
    uint8_t offset;
    const IconSpriteFrame *frame;
    OriginalStrip strip;
    if (!g_framePresentationPermission)
        return;
    index = ((uint32_t)(mode)) * 10U + ((uint32_t)(digit)) + 9U;
    offset = ((uint8_t)(index * 5U));
    frame = ((const IconSpriteFrame *)(((const SHEN_BYTE *)(kAtckSpriteFrames)) + offset));

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY2 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    (&strip)->normalizedY1 = ((float)(frame->u0)) * 0.125f;
    (&strip)->normalizedX2 = ((float)(frame->v0)) * 0.125f;
    (&strip)->normalizedY2 = ((float)(frame->u1)) * 0.125f;
    (&strip)->normalizedX3 = ((float)(frame->v1)) * 0.125f;
    (&strip)->flags |= 0x400U;
    UILayout_BuildQuad(&strip, 0, ((int32_t)(x)), ((int32_t)(y)), 16, 16, scale, scale, 0);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_LAPTIME_sprites[frame->bank], 2.0f);
}

void ATCK_DrawTimeLimit(int32_t seconds, float x, float y) {
    int32_t divisors[6] = {1000, 100, -1, 10, 1, -2};
    int32_t minutes;
    int32_t value;
    int32_t i;
    x = 222.0f;
    y = 68.0f;
    if (!g_pATCK)
        return;
    minutes = seconds / 60;
    seconds -= minutes * 60;
    value = minutes * 100 + seconds;
    ATCK_DrawSprite(5, 128, 32, 0, 9, x, y);
    for (i = 0; i < 6; ++i) {
        ScreenSpaceParams params;
        int32_t digit;
        if (divisors[i] >= 0) {
            digit = value / divisors[i];
            value -= digit * divisors[i];
        } else
            digit = divisors[i];
        params = g_atckSpriteParameters;
        params.positionScaleX = 1.5f;
        params.positionScaleY = 1.5f;
        params.halfScreenX = SHEN_FMA(16.0f, params.positionScaleX * ((float)(i)), x) + 64.0f;
        params.halfScreenY = 44.0f;
        if (digit >= 0) {
            ATCK_DrawDigit(digit, 1, params.halfScreenX, params.halfScreenY, 1.5f);
            continue;
        }
        params.pvrSurfaceIndex = digit == -1 ? kAtckTimeSeparatorGlyph : kAtckTimeUnitGlyph;
        DrawIconSprite(&params, 0xff656565U);
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const IconSpriteFrame kAtckSpriteFrames[] = {{0, 5, 6, 6, 8}, {0, 0, 4, 4, 6}, {0, 4, 5, 8, 6}, {0, 4, 4, 8, 5}, {0, 0, 2, 8, 4},
    {0, 0, 0, 8, 2}, {0, 6, 7, 7, 8}, {3, 0, 0, 8, 8}, {4, 0, 0, 8, 8}, {1, 0, 6, 2, 8}, {1, 2, 6, 4, 8}, {1, 4, 6, 6, 8}, {1, 6, 6, 8, 8}, {1, 0, 4, 2, 6},
    {1, 2, 4, 4, 6}, {1, 4, 4, 6, 6}, {1, 6, 4, 8, 6}, {1, 0, 2, 2, 4}, {1, 2, 2, 4, 4}, {2, 0, 6, 2, 8}, {2, 2, 6, 4, 8}, {2, 4, 6, 6, 8}, {2, 0, 4, 2, 6},
    {2, 2, 4, 4, 6}, {2, 4, 4, 6, 6}, {2, 0, 2, 2, 4}, {2, 2, 2, 4, 4}, {2, 4, 2, 6, 4}, {2, 0, 0, 2, 2}, {1, 4, 2, 6, 4}, {1, 6, 2, 8, 4}, {1, 0, 0, 8, 2}};
#endif

