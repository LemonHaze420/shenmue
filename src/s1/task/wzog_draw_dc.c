#include "shenmue_dc.h"
#include "s1/task/moves_state_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"
#include "platform/dc/sdk_dc.h"
#include <stdbool.h>
#include <stdint.h>

static void DrawMovesPacket(const ScreenSpaceParams *packet, uint32_t alpha, int32_t filtered);

static void DrawMovesProgress(const ScreenSpaceFillParams *packet) {
    OriginalStrip strip;
    (&strip)->flags = 0;
    (&strip)->corner0 = packet->colour;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0;
    (&strip)->normalizedY1 = 0;
    (&strip)->normalizedX3 = 1;
    (&strip)->normalizedY2 = 1;
    (&strip)->normalizedY3 = 0;
    UILayout_BuildQuad(&strip, packet->alignmentType, ((int32_t)(packet->halfScreenX)), ((int32_t)(packet->halfScreenY)), packet->scaledWidth, packet->scaledHeight,
        packet->positionScaleX, packet->positionScaleY, packet->angle);
    (&strip)->flags |= 0x400U;
    DrawOriginalStrip(&strip, packet->maxExtent);
}

static const uint16_t kMovesGlyphIds[8] = {268, 264, 272, 0x8110, 296, 265, 269, 303};
static const uint32_t kMovesGlyphColours[8] = {0xffbfac00U, 0xffe04343U, 0xff9f9f9fU, 0xff9f9f9fU, 0xff333333U, 0xff3a6aadU, 0xff48cd1fU, 0xff333333U};
static const int16_t kMovesBarSprites[2][2][3] = {{{5, 6, 5}, {8, 7, 8}}, {{11, 12, 11}, {14, 13, 14}}};
static const int16_t kMovesBarFlags[3][3] = {{0, 0, 0x100}, {0, 0, 0x100}, {0x200, 0, 0x100}};
static const int16_t kMovesBarX[3] = {56, 320, 584};
static const int16_t kMovesBarUnused[4] = {0x80, 0x140, 0x200, 0};
static const float kMovesBarScale[3] = {1.0f, 32.0f, 1.0f};

void WZOG_DrawMovesList(void *parameter) {
    const int16_t training = ((int16_t)((uintptr_t)(parameter)));
    int16_t labels[6] = {2, 3, 0, 1, 9, 10};
    int16_t trainingLabels[6] = {4, 5, 2, 3, 15, 16};
    int32_t first;
    int32_t end;
    const int16_t *bank;
    float barWidth;
    float markerScale;
    float halfMarker;
    float footerY;
    int32_t index;
    int32_t row;
    float selectedX;
    float shortcutX;
    float focusX;
    int32_t flags;
    int8_t shortcutSet;
    int8_t shortcutMove;
    int8_t focusSet;
    int8_t focusMove;
    int8_t category;
    int8_t focusFlags;
    int32_t count0;
    int32_t base;
    if (!g_framePresentationPermission)
        return;
    g_wzogBackgroundSprite.depthOrScale = g_wzogTraining.transitionOffset;
    DrawMovesPacket(&g_wzogBackgroundSprite, 0, true);
    if (!(g_wzogTransitionFlags & 0xf0U) && (int8_t)g_wzogTraining.menuState != 8)
        return;
    first = ((int32_t)((g_wzogList.listX + -320.0f) / 40.0f + ((float)(!training))));
    if (g_wzogList.listScrollDirection)
        ++first;
    end = first + 14;
    if (training) {
        if (end >= (int8_t)g_wzogTraining.trainingMoveCounts[(int8_t)g_wzogTraining.category])
            end = (int8_t)g_wzogTraining.trainingMoveCounts[(int8_t)g_wzogTraining.category];
        bank = &trainingLabels[4];
    } else {
        if (end >= (int8_t)g_wzogTraining.trainingMoveCounts[0])
            end = (int8_t)g_wzogTraining.trainingMoveCounts[0];
        bank = &labels[4];
    }
    g_wzogFooter.maxExtent = g_wzogTraining.transitionOffset + 4.0f;
    g_wzogFooter.halfScreenY = 403.0f;
    g_wzogFooter.colour = 0x7f0000ff;
    AdjustScreenSpaceWithRenderFlags(&g_wzogFooter, 0);
    g_wzogFooter.halfScreenY = 365.0f;
    g_wzogFooter.colour = 0x7f0000ff;
    AdjustScreenSpaceWithRenderFlags(&g_wzogFooter, 0);
    g_wzogMarker.depthOrScale = g_wzogTraining.transitionOffset + 5.0f;
    g_wzogMarker.halfScreenX = 616.0f;
    g_wzogMarker.halfScreenY = g_wzogFooter.halfScreenY;
    g_wzogMarker.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[(uint16_t)(bank[g_wzogAnimationSet])]));
    bank -= 2;
    AdjustScreenSpaceWithParams_0(&g_wzogMarker, 0);
    footerY = g_wzogFooter.halfScreenY;
    g_wzogFooter.halfScreenY = footerY - (footerY + -99.0f) / 2.0f;
    g_wzogFooter.colour = 0x7fff0000;
    AdjustScreenSpaceWithRenderFlags(&g_wzogFooter, 0);
    g_wzogMarker.halfScreenY = g_wzogFooter.halfScreenY;
    g_wzogMarker.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[(uint16_t)(bank[g_wzogAnimationSet])]));
    bank -= 2;
    AdjustScreenSpaceWithParams_0(&g_wzogMarker, 0);
    g_wzogFooter.halfScreenY = 99.0f;
    g_wzogFooter.colour = 0x7fff0000;
    AdjustScreenSpaceWithRenderFlags(&g_wzogFooter, 0);
    g_wzogMarker.halfScreenY = g_wzogFooter.halfScreenY;
    g_wzogMarker.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[(uint16_t)(bank[g_wzogAnimationSet])]));
    AdjustScreenSpaceWithParams_0(&g_wzogMarker, 0);
    barWidth = (float)(kMovesBarX[2] - kMovesBarX[0]) / 16.0f;
    markerScale = barWidth / (float)((int16_t)g_wzogList.listPageCount + 1);
    halfMarker = markerScale * 16.0f / 2.0f;
    for (index = 0; index < 3; ++index) {
        if (training)
            g_wzogListArrow.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[kMovesBarSprites[1][0][index]]));
        else
            g_wzogListArrow.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[kMovesBarSprites[0][0][index]]));
        g_wzogListArrow.flags14 = kMovesBarFlags[0][index];
        g_wzogListArrow.halfScreenX = kMovesBarX[index];
        if (index == 1)
            g_wzogListArrow.positionScaleX = barWidth;
        else
            g_wzogListArrow.positionScaleX = 1.0f;
        g_wzogListArrow.positionScaleX = kMovesBarScale[index];
        g_wzogListArrow.depthOrScale = g_wzogTraining.transitionOffset + 2.0f;
        AdjustScreenSpaceWithParams_0(&g_wzogListArrow, 0);
        if (training)
            g_wzogListArrow.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[kMovesBarSprites[1][1][index]]));
        else
            g_wzogListArrow.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[kMovesBarSprites[0][1][index]]));
        g_wzogListArrow.flags14 = kMovesBarFlags[1][index];
        g_wzogListArrow.depthOrScale = g_wzogTraining.transitionOffset + 4.0f;
        if (index == 0) {
            g_wzogListArrow.halfScreenX = g_wzogList.listMarkerX - halfMarker;
        } else if (index == 2) {
            g_wzogListArrow.halfScreenX = g_wzogList.listMarkerX + halfMarker;
        } else {
            g_wzogListArrow.halfScreenX = g_wzogList.listMarkerX;
            g_wzogListArrow.positionScaleX = markerScale;
            g_wzogListArrow.depthOrScale = g_wzogTraining.transitionOffset + 3.0f;
        }
        AdjustScreenSpaceWithParams_0(&g_wzogListArrow, 0);
    }
    for (row = first; row < end; ++row) {
        const float step = ((float)(row)) * 40.0f;
        float underlineX;
        if (training) {
            g_wzogListText.halfScreenX = (g_wzogList.listX - step) + 256.0f;
            underlineX = 252.0f;
        } else {
            g_wzogListText.halfScreenX = (g_wzogList.listX - step) + 296.0f;
            underlineX = 292.0f;
        }
        g_wzogUnderline.halfScreenX = (g_wzogList.listX - step) + underlineX;
        if (g_wzogMoveIds[row] != -1) {
            g_wzogListText.pvrSurfaceIndex = g_wzogMoveIds[row];
            g_wzogListText.depthOrScale = g_wzogTraining.transitionOffset + 4.0f;
            if (g_wzogAnimationSet) {
                g_wzogListText.angle = 0x4000;
                g_wzogListText.scaledWidth = 256;
                g_wzogListText.scaledHeight = 32;
                g_wzogListText.halfScreenY = 162.0f;
            }
            AdjustScreenSpaceWithParams_0(&g_wzogListText, 0);
            if (g_wzogAnimationSet) {
                g_wzogListText.angle = 0;
                g_wzogListText.scaledWidth = 32;
                g_wzogListText.scaledHeight = 512;
                g_wzogListText.halfScreenY = 152.0f;
            }
        }
        if (g_wzogMoveIndices[row] != -1) {
            g_wzogListCommand.depthOrScale = g_wzogTraining.transitionOffset + 4.0f;
            g_wzogListCommand.angle = 0;
            if (g_wzogAnimationSet && g_wzogMoveState[row]) {
                float y = 0.0f;
                int32_t glyph;
                g_wzogListCommand.halfScreenX = g_wzogListText.halfScreenX + -4.0f;
                for (glyph = 0; glyph < ((int8_t)(g_wzogMoveState[row][0])); ++glyph) {
                    const uint8_t code = g_wzogMoveState[row][glyph + 1];
                    g_wzogListCommand.pvrSurfaceIndex = kMovesGlyphIds[code] & 0x7fffU;
                    g_wzogListCommand.halfScreenY = y + 280.0f;
                    if (code == 2)
                        g_wzogListCommand.angle = 0x4000;
                    else if (code == 3)
                        g_wzogListCommand.angle = 0xc000;
                    g_wzogListCommand.scaledWidth = 32;
                    g_wzogListCommand.scaledHeight = 32;
                    if (code == 4) {
                        g_wzogListCommand.positionScaleX = 1.0f;
                        g_wzogListCommand.positionScaleY = 1.0f;
                    } else {
                        g_wzogListCommand.positionScaleX = 0.8f;
                        g_wzogListCommand.positionScaleY = 0.8f;
                    }
                    AdjustScreenSpaceWithParams(&g_wzogListCommand, kMovesGlyphColours[code], 0);
                    g_wzogListCommand.flags14 = 0;
                    g_wzogListCommand.angle = 0;
                    if (kMovesGlyphIds[code] == 303)
                        y += 26.0f;
                    else if (glyph + 1 < ((int8_t)(g_wzogMoveState[row][0])))
                        y += kMovesGlyphIds[g_wzogMoveState[row][glyph + 2]] == 303 ? 25.0f : 32.0f;
                    else
                        y += 32.0f;
                }
            } else {
                g_wzogListCommand.pvrSurfaceIndex = g_wzogMoveIndices[row];
                g_wzogListCommand.halfScreenX = g_wzogListText.halfScreenX;
                g_wzogListCommand.halfScreenY = 360.0f;
                g_wzogListCommand.scaledWidth = 32;
                g_wzogListCommand.scaledHeight = 512;
                g_wzogListCommand.angle = 0;
                if (!g_wzogMoveState[row] && g_wzogAnimationSet) {
                    g_wzogListCommand.angle = 0x4000;
                    g_wzogListCommand.scaledWidth = 256;
                    g_wzogListCommand.scaledHeight = 32;
                    g_wzogListCommand.halfScreenY = 320.0f;
                }
                g_wzogListCommand.positionScaleX = 1.0f;
                g_wzogListCommand.positionScaleY = 1.0f;
                if (((uint16_t)(g_wzogListCommand.pvrSurfaceIndex)) != 0xffff)
                    AdjustScreenSpaceWithParams_0(&g_wzogListCommand, 0);
            }
            if (g_wzogMoveIndices[row] != -1) {
                g_wzogUnderline.maxExtent = g_wzogTraining.transitionOffset + 2.0f;
                g_wzogUnderline.scaledHeight = 1;
                g_wzogUnderline.halfScreenY = 404.0f;
                g_wzogUnderline.positionScaleY = -(((float)(((int16_t)(g_wzogMoveList[row])))) / 100.0f * 304.0f);
                if (((int16_t)(g_wzogMoveList[row])) >= 12)
                    g_wzogUnderline.colour = 0x7fffaa54U;
                else
                    g_wzogUnderline.colour = 0x7f507daeU;
                DrawMovesProgress(&g_wzogUnderline);
                g_wzogUnderline.maxExtent = g_wzogTraining.transitionOffset + 3.0f;
                g_wzogUnderline.halfScreenY += g_wzogUnderline.positionScaleY;
                g_wzogUnderline.positionScaleY = -(((float)(g_wzogMoveUsageDelta[row])) / 100.0f * 304.0f);
                g_wzogUnderline.colour = 0x7f7777ffU;
                if (g_wzogMoveUsageDelta[row] < 0)
                    g_wzogUnderline.colour = 0x7f333377U;
                DrawMovesProgress(&g_wzogUnderline);
            }
        }
    }
    selectedX = (g_wzogList.listX - ((float)(((int8_t)(g_wzogTraining.u.trainingSelections[training ? g_wzogTraining.category : 0])))) * 40.0f) +
                252.0f;
    shortcutX = selectedX;
    focusX = selectedX;
    g_wzogSelectionBar.maxExtent = g_wzogTraining.transitionOffset + 1.0f;
    g_wzogSelectionBar.halfScreenX = shortcutX;
    g_wzogSelectionBar.scaledWidth = 48;
    g_wzogSelectionBar.colour = g_wzogPackedStyle;
    DrawBorderedRectangle(g_wzogSelectionBar.halfScreenX, g_wzogSelectionBar.halfScreenY, g_wzogSelectionBar.maxExtent, g_wzogSelectionBar.colour,
        0xbf0000ffU, g_wzogSelectionBar.scaledWidth, g_wzogSelectionBar.scaledHeight);
    shortcutSet = (int8_t)g_wzogTraining.shortcutSet;
    flags = 0;
    shortcutMove = (int8_t)g_wzogTraining.shortcutMove;
    focusSet = (int8_t)g_wzogTraining.selectedTrainingSet;
    focusMove = (int8_t)g_wzogTraining.trainingFocusMoveIndex;
    if (training) {
        category = (int8_t)g_wzogTraining.category;
        if (shortcutSet == category && first <= shortcutMove && shortcutMove < end) {
            flags = 1;
            shortcutX = (g_wzogList.listX - ((float)(shortcutMove)) * 40.0f) + 252.0f;
        }
        if (focusSet == category) {
            focusFlags = (int8_t)g_wzogTraining.trainingFocusFlags[focusSet];
            if ((focusFlags & 0x80) && first <= focusMove && focusMove < end) {
                focusX = (g_wzogList.listX - ((float)(focusMove)) * 40.0f) + 252.0f;
                flags |= 2;
            }
        }
    } else {
        count0 = (int8_t)g_playerStats.moveSets[0].count;
        base = 0;
        if (shortcutSet == 2)
            base = count0;
        else if (shortcutSet == 3)
            base = (int8_t)g_playerStats.moveSets[1].count + count0;
        if (first <= shortcutMove + base + 1 && shortcutMove + base + 1 < end) {
            flags = 1;
            shortcutX = (g_wzogList.listX - ((float)(shortcutMove + base)) * 40.0f) + 252.0f;
        }
        focusFlags = (int8_t)g_wzogTraining.trainingFocusFlags[focusSet];
        if (focusFlags & 0x80) {
            base = 0;
            if (focusSet == 2)
                base = count0;
            else if (focusSet == 3)
                base = (int8_t)g_playerStats.moveSets[1].count + count0;
            if (first <= focusMove + base + 1 && focusMove + base + 1 < end) {
                flags |= 2;
                focusX = (g_wzogList.listX - ((float)(focusMove + base)) * 40.0f) + 252.0f;
            }
        }
    }
    if (flags & 1) {
        if (selectedX != shortcutX) {
            g_wzogSelectionBar.halfScreenX = shortcutX;
            g_wzogSelectionBar.scaledWidth = 32;
            g_wzogSelectionBar.colour = 0x1f00ff00U;
            DrawBorderedRectangle(g_wzogSelectionBar.halfScreenX, g_wzogSelectionBar.halfScreenY, g_wzogSelectionBar.maxExtent,
                g_wzogSelectionBar.colour, 0xbf00ff00U, g_wzogSelectionBar.scaledWidth, g_wzogSelectionBar.scaledHeight);
        }
        g_wzogMarker.halfScreenX = shortcutX;
        g_wzogMarker.halfScreenY = g_wzogSelectionBar.halfScreenY + 18.0f;
        g_wzogMarker.scaledHeight = 32;
        if (training)
            g_wzogMarker.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[20]));
        else
            g_wzogMarker.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[12]));
        DrawMovesPacket(&g_wzogMarker, ((uint32_t)(g_wzogPopupSelection)) << 24, false);
        g_wzogMarker.scaledHeight = 64;
    }
    if ((flags & 2) && selectedX != focusX && focusFlags) {
        g_wzogSelectionBar.halfScreenX = focusX;
        g_wzogSelectionBar.scaledWidth = 32;
        g_wzogSelectionBar.colour = 0x1fff0000U;
        DrawBorderedRectangle(g_wzogSelectionBar.halfScreenX, g_wzogSelectionBar.halfScreenY, g_wzogSelectionBar.maxExtent,
            g_wzogSelectionBar.colour, 0xbfff0000U, g_wzogSelectionBar.scaledWidth, g_wzogSelectionBar.scaledHeight);
    }
}

static void DrawMovesPacket(const ScreenSpaceParams *packet, uint32_t alpha, int32_t mode) {
    OriginalStrip strip;
    uint16_t filtered;
    if (!g_framePresentationPermission)
        return;
    filtered = ((uint16_t)(mode));
    if (filtered == 1)
        njTextureFilterMode(1);
    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0;
    (&strip)->normalizedY1 = 0;
    (&strip)->normalizedX3 = 1;
    (&strip)->normalizedY2 = 1;
    (&strip)->normalizedY3 = 0;
    if (!filtered)
        (&strip)->corner0 = alpha | 0xffffffU;
    UILayout_BuildQuad(&strip, packet->alignmentType, ((int32_t)(packet->halfScreenX)), ((int32_t)(packet->halfScreenY)), packet->scaledWidth, packet->scaledHeight,
        packet->positionScaleX, packet->positionScaleY, packet->angle);
    (&strip)->flags |= packet->flags14 | 0x400U;
    SetRenderFlags_UnmapAndDraw_0(&strip, packet->pvrSurfaceIndex, packet->depthOrScale);
    if (filtered == 1)
        njTextureFilterMode(0);
}

#endif
