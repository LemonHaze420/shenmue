#include "shenmue_dc.h"
#include "s1/ui_help_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/player_stats_dc.h"
#include <mathf.h>
#include <string.h>
#include "common/float_bits_dc.h"

void UI_HELPDrawRetry(void *unused) {
    uint8_t button;
    OriginalStrip strip;
    strip.flags = 0;
    strip.corner0 = 0xffffffffU;
    strip.vertexCount = 0;
    strip.normalizedX2 = 0.0f;
    strip.normalizedY1 = 0.0f;
    strip.normalizedY2 = 1.0f;
    strip.normalizedX3 = 1.0f;
    strip.normalizedY3 = 0.0f;
    strip.flags |= 0x400U;
    button = g_helpButtonId;
    switch (button) {
    case 0:
        if (g_helpRetryId == 14)
            return;
        if (g_helpRetryId != 8) {
            int32_t y;
            int32_t x;
            AdjustAspectRatioMatrix(&strip, 5, 320, 336, 512, 512, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[0], 13.0f);
            y = ((int32_t)(SHEN_DC_BITS_FLOAT(kHelpLayoutWords[62 + g_helpRetryId])));
            x = ((int32_t)(SHEN_DC_BITS_FLOAT(kHelpLayoutWords[47 + g_helpRetryId])));
            AdjustAspectRatioMatrix(&strip, 5, x, y, 512, 512, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[1], 12.0f);
        }
        if (!(g_helpAnimationFrame & 0x10U)) {
            const int32_t y = ((int32_t)(SHEN_DC_BITS_FLOAT(kHelpLayoutWords[31 + g_helpRetryId])));
            AdjustAspectRatioMatrix(&strip, 5, 336, y, 512, 96, 0);
            strip.normalizedY1 = 0.0f;
            strip.normalizedX2 = 0.39999998f;
            strip.normalizedY2 = 1.0f;
            strip.normalizedX3 = 0.59999996f;
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[5], 14.0f);
        }
        DrawMiddleOfScreenStretchedAdjusted(0xbf000000U, 11.0f);
        break;
    case 1:
        strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
        if (g_helpRetryId == 14 && GetAreaJumpEnabled()) {
            AdjustAspectRatioMatrix(&strip, 5, 320, 240, 512, 512, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[8], 12.0f);
        } else {
            AdjustAspectRatioMatrix(&strip, 5, 240, 240, 256, 256, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[g_helpRetryId == 14 ? 8 : 3], 12.0f);
            AdjustAspectRatioMatrix(&strip, 5, 416, 240, 256, 256, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[g_helpRetryId == 14 ? 9 : 4], 12.0f);
        }
        break;
    case 2:
        strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
        if (g_helpRetryId == 14 && GetAreaJumpEnabled()) {
            AdjustAspectRatioMatrix(&strip, 5, 320, 240, 512, 512, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[8], 12.0f);
        } else {
            AdjustAspectRatioMatrix(&strip, 5, 240, 240, 128, 128, 0);
            strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[g_helpRetryId == 14 ? 8 : 6], 12.0f);
            AdjustAspectRatioMatrix(&strip, 5, 416, 240, 256, 256, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[g_helpRetryId == 14 ? 9 : 4], 12.0f);
        }
        break;
    case 3:
        AdjustAspectRatioMatrix(&strip, 5, 328, 240, 512, 512, 0);
        strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[g_helpRetryId == 14 ? 8 : 7], 12.0f);
        break;
    case 4:
    case 5:
        strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
        if (g_helpRetryId == 14) {
            int32_t size;
            const int32_t x = GetAreaJumpEnabled() ? 260 : 288;
            AdjustAspectRatioMatrix(&strip, 5, x, 240, 64, 64, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[button == 4 ? 3 : 4], 12.0f);
            size = GetAreaJumpEnabled() ? 256 : 128;
            AdjustAspectRatioMatrix(&strip, 5, 360, 240, size, size, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[5], 12.0f);
        } else {
            AdjustAspectRatioMatrix(&strip, 5, 256, 240, 64, 64, 0);
            strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[button == 4 ? 14 : 15], 12.0f);
            AdjustAspectRatioMatrix(&strip, 5, 352, 240, 128, 128, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[13], 12.0f);
        }
        break;
    case 6:
        AdjustAspectRatioMatrix(&strip, 5, 256, 240, 64, 64, 0);
        strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[16], 12.0f);
        AdjustAspectRatioMatrix(&strip, 5, 352, 240, 128, 128, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[13], 12.0f);
        break;
    case 7:
        AdjustAspectRatioMatrix(&strip, 5, 336, 240, 256, 256, 0);
        strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[17], 12.0f);
        break;
    case 8:
        AdjustAspectRatioMatrix(&strip, 5, 320, 240, 512, 512, 0);
        strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[11], 12.0f);
        break;
    case 9:
    case 10:
        DrawMiddleOfScreenStretchedAdjusted(0xff000000U, 11.0f);
        AdjustAspectRatioMatrix(&strip, 5, 388, 220, 128, 128, 0);
        strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[0], 13.0f);
        AdjustAspectRatioMatrix(&strip, 5, 260, 220, 128, 128, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[1], 12.0f);
        break;
    case 11:
    case 12:
        DrawMiddleOfScreenStretchedAdjusted(0xff000000U, 11.0f);
        AdjustAspectRatioMatrix(&strip, 5, 328, 240, 512, 512, 0);
        strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpSpriteSurfaces[button == 11 ? 1 : 0], 12.0f);
        break;
    }
}

void UI_HELPDrawColouredIcon(const ScreenSpaceParams *, uint32_t);

static float HelpLayoutFloat(size_t index) {
    return SHEN_DC_BITS_FLOAT(kHelpLayoutWords[index]);
}

static int16_t HelpLayoutHalfword(size_t byteOffset) {
    return ((int16_t)(kHelpLayoutWords[byteOffset / 4] >> ((byteOffset & 2U) * 8U)));
}

static void DrawHelpFrame(int8_t side, int8_t colour, int8_t column, int8_t line, int8_t width, int8_t height) {
    ScreenSpaceFillParams edge;
    const float x = HelpLayoutFloat(96 + column);
    const float y = HelpLayoutFloat((side ? 87 : 77) + line);
    const int16_t frameWidth = HelpLayoutHalfword(414 + width * 2);
    const int16_t frameHeight = HelpLayoutHalfword(396 + height * 2);
    const bool shifted = g_defaultHelpTokenId == 98;
    ScreenSpaceFillParams panel;
    panel.halfScreenX = shifted ? x + 4.0f : x;
    panel.halfScreenY = y;
    panel.scaledWidth = frameWidth;
    panel.scaledHeight = frameHeight;
    panel.positionScaleX = panel.positionScaleY = 1.0f;
    panel.angle = 0;
    panel.colour = kHelpLayoutWords[105 + colour];
    panel.maxExtent = 11.0f;
    AdjustScreenSpaceWithRenderFlags(&panel, 0);

    edge.halfScreenX = shifted ? x + 4.0f : x;
    edge.halfScreenY = (y - ((float)(frameHeight)) * 0.5f) - 1.0f;
    edge.scaledWidth = ((int16_t)(frameWidth + 2));
    edge.scaledHeight = 2;
    edge.positionScaleX = edge.positionScaleY = 1.0f;
    edge.angle = 0;
    edge.colour = kHelpLayoutWords[109 + colour];
    edge.maxExtent = 11.0f;
    AdjustScreenSpaceWithRenderFlags(&edge, 0);
    edge.halfScreenY = SHEN_FMA(0.5f, ((float)(frameHeight)), y) + 1.0f;
    AdjustScreenSpaceWithRenderFlags(&edge, 0);
    edge.halfScreenX = (x - ((float)(frameWidth)) * 0.5f) + (shifted ? 3.0f : -1.0f);
    edge.halfScreenY = y;
    edge.scaledWidth = 2;
    edge.scaledHeight = ((int16_t)(frameHeight + 2));
    edge.colour = kHelpLayoutWords[109 + colour];
    AdjustScreenSpaceWithRenderFlags(&edge, 0);
    edge.halfScreenX = SHEN_FMA(0.5f, ((float)(frameWidth)), x) + (shifted ? 5.0f : 1.0f);
    AdjustScreenSpaceWithRenderFlags(&edge, 0);
}

static void DrawHelpRowIcon(int8_t row, int8_t icon, int8_t side) {
    ScreenSpaceParams *button = &(g_helpButtonSprite);
    button->halfScreenX = 96.0f;
    button->halfScreenY = 232.0f;
    button->scaledWidth = button->scaledHeight = 32;
    button->positionScaleX = button->positionScaleY = 1.1999999f;
    button->pvrSurfaceIndex = HelpLayoutHalfword(96 + icon * 2);
    button->halfScreenY = HelpLayoutFloat(row) + 232.0f;
    if (icon == 10)
        button->scaledWidth = 64;
    if (icon == 8) {
        button->scaledWidth = button->scaledHeight = 64;
        button->positionScaleX = 1.0f;
        button->positionScaleY = 0.79999995f;
        button->halfScreenY += 5.0f;
    }
    button->angle = icon == 12 ? 0xffffc001U : icon == 13 ? 0x3fffU : 0;
    if (side == 1)
        button->halfScreenX += 279.5f;
    else
        button->halfScreenX -= 32.0f;
    UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[10 + icon]);
}

void UI_HELPDrawPage(void *unused) {
    int32_t pageToken;
    ScreenSpaceParams *page;
    int16_t row;
    ScreenSpaceParams *button;
    int32_t token;
    DrawMiddleOfScreenStretchedAdjusted(0x76000000U, 10.0f);
    pageToken = ((int8_t)(g_defaultHelpTokenId));
    page = &(g_helpPageSprite);
    for (row = 0; row < 20; ++row) {
        const int16_t length = ((int16_t)(((int32_t)(((float)(strlen(kHelpPages[pageToken][row]))) / 2.0f - 1.0f))));
        if (length <= 0)
            continue;
        page->scaledWidth = kHelpTextWidths[length];
        if (!row) {
            int32_t index;
            page->halfScreenY = HelpLayoutFloat(row / 2) + 232.0f;
            for (index = 0; index < 5; ++index) {
                if (kHelpTextWidths[23 + index] == page->scaledWidth)
                    page->halfScreenX = HelpLayoutFloat(113 + index);
            }
        } else {
            int32_t index;
            const uint8_t flags = kHelpLineFlags[pageToken][row];
            for (index = 0; index < 5; ++index) {
                if (kHelpTextWidths[23 + index] != page->scaledWidth)
                    continue;
                if (row % 2) {
                    if (flags == 1)
                        page->halfScreenX = HelpLayoutFloat(118 + index) + 450.0f;
                    else if (flags == 2)
                        page->halfScreenX = HelpLayoutFloat(118 + index) + 564.0f;
                    else if (flags == 3)
                        page->halfScreenX = HelpLayoutFloat(118 + index) + 560.0f;
                    else
                        page->halfScreenX = HelpLayoutFloat(113 + index);
                } else if (flags == 1) {
                    page->halfScreenX = HelpLayoutFloat(118 + index) + 135.0f;
                } else {
                    page->halfScreenX = HelpLayoutFloat(113 + index);
                }
            }
            page->halfScreenY = HelpLayoutFloat(row / 2) + 232.0f;
        }
        page->pvrSurfaceIndex = g_helpPageSurfaces[row];
        if (page->pvrSurfaceIndex != -1)
            AdjustScreenSpaceWithParams_0(&(*page), 0);
    }
    button = &(g_helpButtonSprite);
    button->halfScreenX = 96.0f;
    button->halfScreenY = 232.0f;
    button->depthOrScale = 13.0f;
    button->scaledWidth = button->scaledHeight = 32;
    button->positionScaleX = button->positionScaleY = 1.1999999f;
    button->angle = 0;
    token = ((int8_t)(g_defaultHelpTokenId));
    switch (token) {
    case 0:
    case 56:
        DrawHelpFrame(1, 3, 1, 3, 1, 1);
        DrawHelpFrame(1, 1, 2, 3, 1, 1);
        DrawHelpFrame(1, 0, 1, 7, 1, 3);
        DrawHelpFrame(1, 2, 2, 6, 1, 1);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        DrawHelpRowIcon(3, 10, 0);
        DrawHelpRowIcon(3, 7, 1);
        DrawHelpRowIcon(4, 5, 0);
        DrawHelpRowIcon(4, 1, 1);
        DrawHelpRowIcon(6, 6, 0);
        DrawHelpRowIcon(6, 2, 1);
        DrawHelpRowIcon(7, 0, 0);
        DrawHelpRowIcon(7, 3, 1);
        DrawHelpRowIcon(8, 3, 0);
        DrawHelpRowIcon(9, 4, 0);
        DrawHelpRowIcon(9, 8, 1);
        button->halfScreenX = 96.0f;
        button->depthOrScale = 13.0f;
        button->scaledWidth = button->scaledHeight = 32;
        button->positionScaleX = button->positionScaleY = 1.1999999f;
        button->halfScreenX += g_defaultHelpTokenId == 0 ? 247.0f : 300.0f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(100);
        button->halfScreenY = HelpLayoutFloat(1) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[12]);
        break;
    case 1:
    case 57:
        DrawHelpFrame(0, 2, 1, 4, 1, 2);
        DrawHelpFrame(1, 1, 2, 3, 1, 1);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        DrawHelpRowIcon(3, 2, 0);
        DrawHelpRowIcon(3, 0, 1);
        DrawHelpRowIcon(4, 1, 1);
        DrawHelpRowIcon(5, 3, 0);
        DrawHelpRowIcon(9, 8, 1);
        break;
    case 2:
    case 58:
        DrawHelpFrame(0, 2, 1, 4, 1, 2);
        DrawHelpFrame(0, 1, 2, 4, 1, 2);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        DrawHelpRowIcon(3, 2, 0);
        DrawHelpRowIcon(3, 6, 1);
        DrawHelpRowIcon(4, 7, 1);
        DrawHelpRowIcon(5, 3, 0);
        DrawHelpRowIcon(5, 1, 1);
        DrawHelpRowIcon(9, 8, 1);
        break;
    case 3:
    case 17:
    case 39:
    case 44:
    case 60:
    case 76:
    case 90:
    case 91: {
        const int8_t row = token == 3 || token == 60 ? 6 : token == 17 || token == 76 || token == 44 || token == 90 ? 4 : 5;
        DrawHelpFrame(0, 2, 1, row, 1, 0);
        DrawHelpRowIcon(row, 2, 0);
        if (g_defaultHelpTokenId == 39 || g_defaultHelpTokenId == 44 || g_defaultHelpTokenId == 91 || g_defaultHelpTokenId == 90) {
            button->pvrSurfaceIndex = HelpLayoutHalfword(100);
            button->halfScreenY = HelpLayoutFloat(1) + 232.0f;
            button->halfScreenX += g_defaultHelpTokenId == 39 || g_defaultHelpTokenId == 44 ? 176.29999f : 202.09999f;
            UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[12]);
        }
        if (g_defaultHelpTokenId == 3 || g_defaultHelpTokenId == 60) {
            DrawHelpFrame(0, 3, 2, 6, 1, 0);
            DrawHelpRowIcon(6, 8, 1);
        } else if (g_defaultHelpTokenId == 44 || g_defaultHelpTokenId == 90) {
            DrawHelpFrame(0, 3, 2, 4, 1, 0);
            DrawHelpRowIcon(4, 8, 1);
        }
        break;
    }
    case 4:
    case 22:
    case 37:
    case 61:
    case 81: {
        int32_t icon;
        const int8_t row = token == 4 || token == 61 ? 6 : 4;
        DrawHelpFrame(0, 2, 0, row, 0, 0);
        button->pvrSurfaceIndex = HelpLayoutHalfword(96);
        button->halfScreenY = HelpLayoutFloat(row) + 232.0f;
        button->halfScreenX += g_defaultHelpTokenId == 61 || g_defaultHelpTokenId == 81 ? 168.0f : 200.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[10]);
        for (icon = 2; icon < 6; ++icon) {
            button->pvrSurfaceIndex = HelpLayoutHalfword(96 + icon * 2);
            button->halfScreenY = HelpLayoutFloat(row) + 232.0f;
            button->halfScreenX += 49.0f;
            UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[10 + icon]);
        }
        break;
    }
    case 5:
    case 62:
        DrawHelpFrame(0, 1, 2, 5, 1, 0);
        DrawHelpRowIcon(5, 0, 0);
        DrawHelpRowIcon(5, 4, 1);
        if (g_defaultHelpTokenId == 5) {
            DrawHelpFrame(0, 0, 1, 5, 1, 0);
            DrawHelpFrame(0, 2, 2, 7, 1, 0);
            DrawHelpRowIcon(7, 2, 1);
        } else {
            DrawHelpFrame(1, 0, 1, 5, 1, 1);
            DrawHelpFrame(0, 2, 2, 8, 1, 0);
            DrawHelpRowIcon(8, 2, 1);
        }
        break;
    case 6:
    case 63:
        DrawHelpFrame(1, 1, 0, 6, 0, 1);
        DrawHelpRowIcon(6, 1, 0);
        DrawHelpRowIcon(6, 6, 1);
        DrawHelpRowIcon(7, 7, 1);
        break;
    case 7:
    case 64:
        DrawHelpFrame(0, 0, 1, 5, 1, 0);
        DrawHelpFrame(0, 1, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 2, 7, 1, 0);
        DrawHelpRowIcon(5, 0, 0);
        DrawHelpRowIcon(5, 1, 1);
        DrawHelpRowIcon(7, 2, 1);
        break;
    case 8:
    case 9:
    case 67:
    case 68: {
        const int8_t row = token == 8 || token == 67 ? 5 : 6;
        DrawHelpFrame(1, 0, 1, row + 1, 1, 3);
        DrawHelpFrame(1, 2, 2, row, 1, 1);
        DrawHelpRowIcon(row, 0, 0);
        DrawHelpRowIcon(row, 2, 1);
        DrawHelpRowIcon(row + 1, 3, 1);
        break;
    }
    case 10:
    case 69:
        if (token == 10)
            DrawHelpFrame(1, 2, 0, 6, 0, 3);
        else
            DrawHelpFrame(0, 2, 0, 7, 0, 4);
        break;
    case 11:
    case 12:
    case 13:
        break;
    case 14:
    case 33:
    case 34:
    case 35:
    case 36:
    case 70:
    case 71:
    case 72:
    case 73: {
        const int8_t row = token == 14 ? 5 : 3;
        DrawHelpFrame(0, 0, 1, row, 1, 0);
        DrawHelpFrame(1, 2, 2, row, 1, 1);
        DrawHelpRowIcon(row, 0, 0);
        DrawHelpRowIcon(row, 2, 1);
        DrawHelpRowIcon(row + 1, 3, 1);
        break;
    }
    case 15:
    case 74:
        DrawHelpFrame(1, 0, 1, 5, 1, 1);
        DrawHelpFrame(0, 1, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 2, 8, 1, 2);
        DrawHelpFrame(0, 3, 1, 9, 1, 0);
        DrawHelpRowIcon(5, 0, 0);
        DrawHelpRowIcon(5, 1, 1);
        DrawHelpRowIcon(6, 3, 0);
        DrawHelpRowIcon(7, 2, 1);
        DrawHelpRowIcon(8, 4, 1);
        DrawHelpRowIcon(9, 5, 1);
        DrawHelpRowIcon(9, 9, 0);
        break;
    case 16:
    case 21:
    case 75:
    case 80: {
        const int8_t row = token == 16 || token == 75 ? 3 : 2;
        DrawHelpFrame(1, 0, 1, row + 1, 1, 3);
        DrawHelpFrame(0, 1, 2, row, 1, 0);
        DrawHelpFrame(0, 2, 2, row + 4, 1, 2);
        DrawHelpFrame(0, 3, 1, row + 5, 1, 0);
        DrawHelpRowIcon(row, 6, 0);
        DrawHelpRowIcon(row, 1, 1);
        DrawHelpRowIcon(row + 1, 0, 0);
        DrawHelpRowIcon(row + 3, 3, 0);
        DrawHelpRowIcon(row + 3, 2, 1);
        DrawHelpRowIcon(row + 4, 4, 1);
        DrawHelpRowIcon(row + 5, 5, 1);
        DrawHelpRowIcon(row + 5, 7, 0);
        break;
    }
    case 18:
    case 77: {
        const int8_t row = token == 18 ? 3 : 4;
        DrawHelpFrame(0, 0, 1, row, 1, 0);
        DrawHelpFrame(0, 2, 2, row + 1, 1, 2);
        DrawHelpRowIcon(row, 0, 0);
        DrawHelpRowIcon(row, 2, 1);
        DrawHelpRowIcon(row + 1, 3, 1);
        DrawHelpRowIcon(row + 2, 5, 1);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        DrawHelpRowIcon(9, 8, 1);
        break;
    }
    case 19:
    case 78:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(1, 1, 2, 4, 1, 1);
        DrawHelpFrame(0, 2, 2, 7, 1, 0);
        DrawHelpRowIcon(4, 0, 0);
        DrawHelpRowIcon(4, 6, 1);
        DrawHelpRowIcon(5, 7, 1);
        DrawHelpRowIcon(7, 3, 1);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        DrawHelpRowIcon(9, 8, 1);
        break;
    case 20:
    case 79: {
        const int8_t row = token == 20 ? 4 : 5;
        DrawHelpFrame(0, 0, 1, row, 1, 0);
        DrawHelpFrame(0, 2, 2, row, 1, 0);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        DrawHelpRowIcon(row, 0, 0);
        DrawHelpRowIcon(row, 3, 1);
        DrawHelpRowIcon(9, 8, 1);
        break;
    }
    case 23:
    case 82:
        DrawHelpFrame(0, 0, 1, 3, 1, 2);
        DrawHelpFrame(0, 1, 2, 2, 1, 0);
        DrawHelpFrame(1, 2, 2, 4, 1, 1);
        DrawHelpFrame(0, 3, 1, 7, 1, 0);
        DrawHelpFrame(0, 3, 2, 7, 1, 0);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        DrawHelpRowIcon(2, 6, 0);
        DrawHelpRowIcon(2, 1, 1);
        DrawHelpRowIcon(3, 7, 0);
        DrawHelpRowIcon(4, 0, 0);
        DrawHelpRowIcon(4, 2, 1);
        DrawHelpRowIcon(5, 3, 1);
        DrawHelpRowIcon(7, 9, 0);
        DrawHelpRowIcon(7, 5, 1);
        DrawHelpRowIcon(9, 8, 1);
        break;
    case 24:
    case 83:
        DrawHelpFrame(1, 0, 1, 3, 1, 3);
        DrawHelpFrame(0, 1, 2, 2, 1, 0);
        DrawHelpFrame(1, 2, 2, 4, 1, 1);
        DrawHelpFrame(0, 3, 1, 7, 1, 0);
        DrawHelpFrame(0, 3, 2, 7, 1, 0);
        DrawHelpRowIcon(2, 6, 0);
        DrawHelpRowIcon(2, 1, 1);
        DrawHelpRowIcon(3, 7, 0);
        DrawHelpRowIcon(4, 0, 0);
        DrawHelpRowIcon(4, 2, 1);
        DrawHelpRowIcon(5, 2, 0);
        DrawHelpRowIcon(5, 3, 1);
        DrawHelpRowIcon(7, 9, 0);
        DrawHelpRowIcon(7, 5, 1);
        break;
    case 25:
    case 84:
        DrawHelpFrame(0, 0, 1, 3, 1, 2);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(1, 2, 2, 5, 1, 1);
        DrawHelpFrame(0, 3, 1, 6, 1, 0);
        DrawHelpRowIcon(2, 6, 0);
        DrawHelpRowIcon(2, 1, 1);
        DrawHelpRowIcon(3, 7, 0);
        DrawHelpRowIcon(3, 4, 1);
        DrawHelpRowIcon(4, 0, 0);
        DrawHelpRowIcon(5, 2, 1);
        DrawHelpRowIcon(6, 3, 1);
        DrawHelpRowIcon(6, 5, 0);
        break;
    case 26:
    case 85: {
        const int8_t row = token == 26 ? 3 : 4;
        DrawHelpFrame(0, 3, 1, row, 1, 0);
        DrawHelpFrame(0, 2, 2, row, 1, 0);
        DrawHelpRowIcon(row, 2, 0);
        DrawHelpRowIcon(row, 3, 1);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        DrawHelpRowIcon(9, 8, 1);
        button->pvrSurfaceIndex = HelpLayoutHalfword(118);
        button->scaledWidth = 128;
        button->scaledHeight = 64;
        button->positionScaleX = button->positionScaleY = 0.59999996f;
        button->halfScreenX = 96.0f;
        if (g_defaultHelpTokenId == 26) {
            button->halfScreenY = HelpLayoutFloat(1) + 232.0f;
            button->halfScreenX += 155.09998f;
        } else {
            button->halfScreenY = HelpLayoutFloat(2) + 232.0f;
            button->halfScreenX -= 28.5f;
        }
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[21]);
        break;
    }
    case 27:
    case 86:
        DrawHelpFrame(0, 0, 2, 4, 1, 0);
        DrawHelpFrame(1, 2, 1, 4, 1, 1);
        DrawHelpRowIcon(4, 0, 1);
        DrawHelpRowIcon(4, 2, 0);
        DrawHelpRowIcon(5, 3, 0);
        DrawHelpFrame(0, 3, 2, 6, 1, 0);
        DrawHelpRowIcon(6, 8, 1);
        break;
    case 28:
    case 87:
        button->halfScreenX = 96.0f;
        button->halfScreenX += g_defaultHelpTokenId == 28 ? 141.9f : 195.5f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(100);
        button->halfScreenY = HelpLayoutFloat(g_defaultHelpTokenId == 28 ? 3 : 4) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[12]);
        break;
    case 29:
    case 65:
        DrawHelpFrame(0, 2, 0, 6, 0, 0);
        button->halfScreenX += g_defaultHelpTokenId == 29 ? 150.0f : 120.0f;
        { int32_t icon = 2;
for (; icon < 5; ++icon) {
            button->pvrSurfaceIndex = HelpLayoutHalfword(96 + icon * 2);
            button->halfScreenY = HelpLayoutFloat(6) + 232.0f;
            button->halfScreenX += 49.0f;
            UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[10 + icon]);
        }
}
        break;
    case 30:
    case 66:
        DrawHelpFrame(1, 2, 1, 8, 1, 1);
        DrawHelpFrame(1, 3, 2, 8, 1, 1);
        DrawHelpRowIcon(8, 2, 0);
        DrawHelpRowIcon(8, 0, 1);
        DrawHelpRowIcon(9, 3, 0);
        button->halfScreenX = g_defaultHelpTokenId == 30 ? 319.5f : 343.5f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(96);
        button->halfScreenY = HelpLayoutFloat(6) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[10]);
        UI_HELPDrawMarkers();
        DrawHelpRowIcon(9, 8, 1);
        break;
    case 31:
    case 59:
        DrawHelpFrame(0, 2, 1, 4, 1, 2);
        DrawHelpFrame(0, 1, 2, 3, 1, 0);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        DrawHelpRowIcon(3, 2, 0);
        DrawHelpRowIcon(3, 1, 1);
        DrawHelpRowIcon(5, 3, 0);
        DrawHelpRowIcon(9, 8, 1);
        break;
    case 32:
    case 88:
        if (token == 32)
            button->halfScreenX += 133.0f;
        else
            button->halfScreenX -= 40.0f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(106);
        button->halfScreenY = HelpLayoutFloat(token == 32 ? 4 : 5) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[15]);
        if (g_defaultHelpTokenId == 32)
            button->halfScreenX += 140.0f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(104);
        button->halfScreenY = HelpLayoutFloat(g_defaultHelpTokenId == 32 ? 6 : 8) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[14]);
        break;
    case 38:
    case 89: {
        bool first;
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(0, 3, 2, 4, 1, 0);
        DrawHelpRowIcon(4, 0, 0);
        button->halfScreenX += 266.59998f;
        first = g_defaultHelpTokenId == 38;
        { int32_t icon = 6;
for (; icon < 8; ++icon) {
            button->pvrSurfaceIndex = HelpLayoutHalfword(96 + icon * 2);
            button->halfScreenY = HelpLayoutFloat(4) + 232.0f;
            button->halfScreenX += first ? 40.0f : 33.0f;
            UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[10 + icon]);
        }
}
        if (first) {
            button->halfScreenX = 2.0f;
            { int32_t icon = 6;
for (; icon < 8; ++icon) {
                button->pvrSurfaceIndex = HelpLayoutHalfword(96 + icon * 2);
                button->halfScreenY = HelpLayoutFloat(6) + 232.0f;
                button->halfScreenX += 45.0f;
                UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[10 + icon]);
            }
}
        }
        button->halfScreenX = 4.0f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(108);
        button->halfScreenY = HelpLayoutFloat(first ? 8 : 7) + 232.0f;
        button->halfScreenX += 40.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[16]);
        button->pvrSurfaceIndex = HelpLayoutHalfword(110);
        button->halfScreenY = HelpLayoutFloat(first ? 8 : 7) + 232.0f;
        button->halfScreenX += 55.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[17]);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        DrawHelpRowIcon(9, 8, 1);
        break;
    }
    case 40:
    case 92:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpRowIcon(4, 0, 0);
        break;
    case 41:
    case 93: {
        const int8_t row = token == 41 ? 4 : 5;
        button->halfScreenX = token == 41 ? 186.29999f : 319.59998f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(106);
        button->halfScreenY = HelpLayoutFloat(row) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[15]);
        button->halfScreenX = 56.0f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(110);
        button->halfScreenY = HelpLayoutFloat(row + 1) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[17]);
        button->pvrSurfaceIndex = HelpLayoutHalfword(98);
        button->halfScreenY = HelpLayoutFloat(row + 1) + 232.0f;
        button->halfScreenX += 80.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[11]);
        button->halfScreenX = 56.0f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(100);
        button->halfScreenY = HelpLayoutFloat(row + 2) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[12]);
        break;
    }
    case 42:
    case 94:
        button->halfScreenX = 56.0f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(104);
        button->halfScreenY = HelpLayoutFloat(1) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[14]);
        break;
    case 43:
    case 50:
    case 95:
    case 96: {
        const int8_t row = token == 43 || token == 50 ? 4 : 5;
        if (token == 43 || token == 95)
            DrawHelpFrame(1, 2, 0, row, 0, 1);
        else
            DrawHelpFrame(0, 2, 0, row, 0, 0);
        DrawHelpRowIcon(row, 2, 0);
        DrawHelpRowIcon(row, 3, 1);
        button->halfScreenX = g_defaultHelpTokenId == 43 || g_defaultHelpTokenId == 50 ? 136.0f : 187.0f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(100);
        button->halfScreenY = HelpLayoutFloat(2) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[12]);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        DrawHelpRowIcon(9, 8, 1);
        break;
    }
    case 45:
    case 46:
    case 47:
    case 48:
    case 52:
    case 53:
    case 54:
    case 55:
        DrawHelpFrame(1, 0, 1, 2, 1, 1);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(0, 3, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        DrawHelpRowIcon(2, 0, 0);
        DrawHelpRowIcon(2, 6, 1);
        DrawHelpRowIcon(3, 1, 0);
        DrawHelpRowIcon(3, 7, 1);
        DrawHelpRowIcon(5, 3, 0);
        DrawHelpRowIcon(5, 8, 1);
        break;
    case 49:
    case 97:
        DrawHelpFrame(0, 0, 1, 3, 1, 0);
        DrawHelpFrame(0, 3, 2, 3, 1, 0);
        DrawHelpRowIcon(3, 0, 0);
        DrawHelpRowIcon(3, 8, 1);
        button->scaledWidth = button->scaledHeight = 32;
        button->positionScaleX = button->positionScaleY = 1.1999999f;
        button->halfScreenX = 56.0f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(106);
        button->halfScreenY = HelpLayoutFloat(1) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[15]);
        break;
    case 51:
    case 98:
        DrawHelpFrame(1, 2, 1, 7, 1, 3);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        DrawHelpRowIcon(6, 12, 0);
        DrawHelpRowIcon(7, 13, 0);
        DrawHelpRowIcon(8, 2, 0);
        DrawHelpRowIcon(9, 3, 0);
        DrawHelpRowIcon(9, 8, 1);
        button->halfScreenY = 232.0f;
        button->scaledWidth = button->scaledHeight = 32;
        button->positionScaleX = button->positionScaleY = 1.1999999f;
        button->angle = 0;
        button->halfScreenX = 152.0f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(100);
        button->halfScreenY = HelpLayoutFloat(8) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[12]);
        button->pvrSurfaceIndex = HelpLayoutHalfword(102);
        button->halfScreenY = HelpLayoutFloat(9) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[13]);
        button->halfScreenX = g_defaultHelpTokenId == 51 ? 181.0f : 226.0f;
        button->pvrSurfaceIndex = HelpLayoutHalfword(96);
        button->halfScreenY = HelpLayoutFloat(6) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[10]);
        button->halfScreenY = HelpLayoutFloat(7) + 232.0f;
        UI_HELPDrawColouredIcon(&(*button), kHelpLayoutWords[10]);
        UI_HELPDrawMarkers();
        break;
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint8_t kHelpLineFlags[99][20] = {{0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 0, 1, 1},
    {0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 1, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 1, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 2, 0, 3, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0, 1, 1, 1}, {0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1, 1, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1, 1, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 1, 1, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 0, 1}, {0, 0, 0, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 1, 1, 1, 1},
    {0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 2, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1}, {0, 0, 0, 2, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 1}, {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 2}, {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 3, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 0, 1, 1},
    {0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1},
    {0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 1, 1, 1, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 1, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0, 1, 1, 1},
    {0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1, 1, 1, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1, 1, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 1, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 0, 1},
    {0, 0, 0, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 2, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 3, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1},
    {0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 1}};
#endif
