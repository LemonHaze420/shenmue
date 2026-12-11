#include "shenmue_dc.h"
#include "s1/task/save_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/startup_assets_dc.h"
#include <mathf.h>
#include <stdio.h>
#if MATCHING
#define SAVE_PLACE_STRIP(s, l, t, r, b) ((void (*)(OriginalStrip *, int32_t, int32_t, int32_t, int32_t))aspect_ratio_2)(s, l, t, r, b)
#else
#define SAVE_PLACE_STRIP(s, l, t, r, b) aspect_ratio_2(s, l, t, r, b, 0)
#endif

void SAVE_DrawGlyph(int32_t x, int32_t y, SHEN_CONST SaveSpriteGlyph *glyph, int32_t texture) {
    OriginalStrip strip;
    int32_t bottom;
    const float textureX = ((float)(glyph->textureX));
    const float textureY = ((float)(glyph->textureY));
    const float height = ((float)(glyph->height));
    const float width = ((float)(glyph->width));
    if (!g_framePresentationPermission)
        return;

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY2 = 1.0f;
    *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
    (&strip)->normalizedY1 = textureX * 0.00390625f;
    (&strip)->normalizedX2 = 1.0f - (textureY + height) * 0.00390625f;
    (&strip)->normalizedY2 = (textureX + width) * 0.00390625f;
    (&strip)->normalizedX3 = 1.0f - textureY * 0.00390625f;
    bottom = ((int32_t)(SHEN_FMA(g_saveDisplayInitScale, height, ((float)(y)))));
    SAVE_PLACE_STRIP(&strip, x, y,
        ((int32_t)(SHEN_FMA(g_saveDisplayInitScale, width, ((float)(x))))), bottom);
    (&strip)->flags |= 0x400U;
    SetRenderFlags_UnmapAndDraw_0(&strip, g_saveTaskData->surfaceSlots[texture], 8.0f);
}

void SAVE_DrawPromptArtwork(int32_t kind) {
    bool languageZero;
    float savedScale;
    if (!g_framePresentationPermission)
        return;
    languageZero = GetLanguage() == 0;
    if (kind >= 6) {
        OriginalStrip strip;
        (&strip)->flags = 0;
        (&strip)->corner0 = 0xffffffffU;
        (&strip)->vertexCount = 0;
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY1 = 0.0f;
        (&strip)->normalizedX3 = 1.0f;
        (&strip)->normalizedY2 = 1.0f;
        *((uint32_t *)(&strip.normalizedY3)) = 0;
        (&strip)->flags |= 0x400U;
        aspect_ratio_2(&strip, 64, 323, 576, 451, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_saveTaskData->surfaceSlots[0], 7.0f);
        aspect_ratio_2(&strip, 64, 371, 576, 403, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_saveTaskData->surfaceSlots[kind == 6 ? (languageZero ? 5 : 6) : 7], 7.0f);
        return;
    }
    if (kind < 3) {
        DrawBorderedRectangle(320.0f, 330.0f, 6.9f, 0x3b00008cU, 0xff4040c0U, 548, 104);
        g_saveDisplayInitScale = 1.3f;
        switch (kind) {
        case 0:
            SAVE_DrawGlyph(125, 287, &kSaveSpriteGlyphs[0], 0);
            SAVE_DrawGlyph(449, 287, &kSaveSpriteGlyphs[1], 0);
            SAVE_DrawGlyph(125, 315, &kSaveSpriteGlyphs[2], 0);
            SAVE_DrawGlyph(366, 315, &kSaveSpriteGlyphs[3], 0);
            SAVE_DrawGlyph(125, 344, &kSaveSpriteGlyphs[4], 0);
            SAVE_DrawGlyph(297, 344, &kSaveSpriteGlyphs[5], 0);
            break;
        case 1:
            SAVE_DrawGlyph(117, 287, &kSaveSpriteGlyphs[6], 0);
            SAVE_DrawGlyph(261, 287, &kSaveSpriteGlyphs[7], 0);
            SAVE_DrawGlyph(117, 315, &kSaveSpriteGlyphs[8], 0);
            SAVE_DrawGlyph(243, 315, &kSaveSpriteGlyphs[9], 0);
            SAVE_DrawGlyph(117, 344, &kSaveSpriteGlyphs[10], 0);
            break;
        case 2:
            SAVE_DrawGlyph(154, 300, &kSaveSpriteGlyphs[11], 0);
            SAVE_DrawGlyph(154, 328, &kSaveSpriteGlyphs[13], 0);
            break;
        }
        g_saveDisplayInitScale = 1.0f;
        return;
    }
    DrawBorderedRectangle(320.0f, 380.0f, 6.9f, 0x3b00008cU, 0xff4040c0U, 437, 76);
    savedScale = g_saveDisplayInitScale;
    g_saveDisplayInitScale = 1.19999995f;
    if (kind == 3) {
        float firstScaleDifference;
        int32_t firstY;
        int32_t firstX;
        float secondScaleDifference;
        int32_t secondY;
        int32_t secondX;
        SAVE_DrawGlyph(139, 348, &kSaveSpriteGlyphs[15], 1);
        firstScaleDifference = 1.0f - g_saveDisplayInitScale;
        firstY = ((int32_t)(SHEN_FMA(0.0f, g_saveDisplayInitScale, (firstScaleDifference * 50.0f) / 2.0f) + 353.0f));
        firstX = ((int32_t)(SHEN_FMA(253.0f, g_saveDisplayInitScale, (firstScaleDifference * 300.0f) / 2.0f) + 169.0f));
        SAVE_DrawGlyph(firstX, firstY, &kSaveSpriteGlyphs[16], 1);
        secondScaleDifference = 1.0f - g_saveDisplayInitScale;
        secondY = ((int32_t)(SHEN_FMA(25.0f, g_saveDisplayInitScale, (secondScaleDifference * 50.0f) / 2.0f) + 353.0f));
        secondX = ((int32_t)(SHEN_FMA(0.0f, g_saveDisplayInitScale, (secondScaleDifference * 300.0f) / 2.0f) + 169.0f));
        SAVE_DrawGlyph(secondX, secondY, &kSaveSpriteGlyphs[17], 1);
    } else {
        float scaleDifference;
        int32_t y;
        int32_t x;
        SAVE_DrawGlyph(112, 365, &kSaveSpriteGlyphs[18], 1);
        scaleDifference = 1.0f - g_saveDisplayInitScale;
        y = ((int32_t)(SHEN_FMA(0.0f, g_saveDisplayInitScale, (scaleDifference * 25.0f) / 2.0f) + 368.0f));
        x = ((int32_t)(SHEN_FMA(232.0f, g_saveDisplayInitScale, (scaleDifference * 375.0f) / 2.0f) + 150.0f));
        SAVE_DrawGlyph(x, y, &kSaveSpriteGlyphs[19], 1);
    }
    g_saveDisplayInitScale = savedScale;
}

void SAVE_DrawEncodedText(int32_t x, int32_t y, const uint8_t *text, int32_t texture) {
    uint8_t first;
    while ((first = *text++) != 0) {
        const SaveSpriteGlyph *glyph;
        uint8_t second;
        int32_t code = first << 8;
        int32_t advance = 14;
        second = *text++;
        code += second;
        for (glyph = (&kSaveSpriteGlyphs[0]); glyph->code; ++glyph) {
            if (glyph->code == code) {
                SAVE_DrawGlyph(x, y, glyph, first == 'M' || second == 0x60 || second == ',' || second == '.' || second == '-' ? texture + 1 : texture);
                advance = ((int32_t)(((float)(glyph->width)) * g_saveDisplayInitScale));
                break;
            }
        }
        x += advance;
    }
}

void SAVE_DrawDisplayModule(SaveTaskData *data, int32_t message) {
    char text[80];
    OriginalStrip strip;
    const float *discCoordinates;
    const SaveSlotHeader *slot = g_activeSaveFile->slots;
    if (!g_framePresentationPermission)
        return;
    discCoordinates = &kSaveDiscTextureCoordinates[g_actNumber];
    switch (message) {
    case 0:
        SAVE_DrawPromptArtwork(0);
        break;
    case 1:
        SAVE_ShowWarning(1, 0);
        break;
    case 2:
        g_saveDisplayInitScale = 1.3f;
        DrawBorderedRectangle(320.0f, 330.0f, 6.9f, 0x3b00008cU, 0xff4040c0U, 548, 104);
        SAVE_DrawGlyph(115, 316, &kSaveSpriteGlyphs[14], 0);
        SAVE_DrawGlyph(452, 316, &kSaveSpriteGlyphs[12], 0);
        g_saveDisplayInitScale = 1.0f;
        break;
    case 3:
        SAVE_ShowWarning(0, 0);
        SAVE_DrawPromptArtwork(1);
        break;
    case 10:
        SAVE_ShowWarning(6, 0);
        break;
    case 4:
        SAVE_ShowWarning(18, 0);
        break;
    case 5:
        SAVE_ShowWarning(15, 0);
        break;
    case 6:
        SAVE_ShowWarning(0, 0);
        SAVE_DrawPromptArtwork(2);
        break;
    case 7:
        SAVE_ShowWarning(0, 0);
        SAVE_DrawPromptArtwork(6);
        break;
    case 8:
        SAVE_ShowWarning(0, 0);
        SAVE_DrawPromptArtwork(7);
        break;
    case 9: {
        int32_t y;
        int32_t index;
        SAVE_ShowWarning(0, 0);
        SAVE_DrawPromptArtwork(3);
        y = 48;
        ++slot;
        for (index = 1; index < 4; ++index, ++slot) {
            float baseY;
            int32_t iconY;
            const uint32_t fill = index == data->flowActive ? 0x3b8c0000U : 0x3b00008cU;
            const uint32_t border = index == data->flowActive ? 0xffc04040U : 0xff4040c0U;
            DrawBorderedRectangle(320.0f, ((float)(y + 43)), 6.9f, fill, border, 484, 86);

            sprintf(text, "bfb%1d", ((int)(index)));
            baseY = ((float)(y));
            SAVE_DrawEncodedText(107, ((int32_t)(baseY + 3.199997f)), ((const uint8_t *)("IC")), 2);
            iconY = ((int32_t)(baseY + 21.199997f));
            SAVE_DrawEncodedText(94, iconY, ((const uint8_t *)("bf")), 1);
            SAVE_DrawEncodedText(168, iconY, ((const uint8_t *)(text + 2)), 1);
            if (slot->saveCount) {
                const SaveSlotDateTime *game;
                const SaveSlotDateTime *system;
                int year;
                SAVE_DrawGlyph(220, ((int32_t)(baseY + 7.199997f)), &kSaveSpriteGlyphs[20], 1);
                SAVE_DrawGlyph(292, ((int32_t)(baseY + 8.199997f)), &kSaveSpriteGlyphs[26 + slot->actNumber], 1);
                game = &(slot->gameTime);
                sprintf(text, "  M%X . %c%2d , 1 9%2d%2d   %c%2d :%2d%2d", ((unsigned)(game->month)), game->day < 10 ? 'a' : game->day / 10 + '0',
                    game->day % 10, game->year / 10, game->year % 10, game->hours / 10 ? game->hours / 10 + '0' : 'a', game->hours % 10, game->minutes / 10,
                    game->minutes % 10);
                SAVE_DrawEncodedText(320, ((int32_t)(((float)(y + 24)) + 10.199997f)), ((const uint8_t *)(text)), 1);
                system = &(slot->systemTime);
                year = system->year;
                sprintf(text, "  M%X . %c%2d ,%2d%2d%2d%2d   %c%2d :%2d%2d", ((unsigned)(system->month)), system->day < 10 ? 'a' : system->day / 10 + '0',
                    system->day % 10, year / 1000, (year - (year / 1000) * 1000) / 100, (year - (year / 100) * 100) / 10, year % 10,
                    system->hours / 10 ? system->hours / 10 + '0' : 'a', system->hours % 10, system->minutes / 10, system->minutes % 10);
                SAVE_DrawEncodedText(320, ((int32_t)(((float)(y + 48)) + 10.199997f)), ((const uint8_t *)(text)), 1);
                if (slot->saveState == 6) {
                    SAVE_DrawEncodedText(440, ((int32_t)(baseY + 7.199997f)), ((const uint8_t *)("CL")), 1);
                } else if (slot->saveState == 4) {
                    SAVE_DrawEncodedText(439, ((int32_t)(baseY + 7.199997f)), ((const uint8_t *)("ST")), 1);
                }
            } else {
                int32_t emptyY;
                const float savedScale = g_saveDisplayInitScale;
                g_saveDisplayInitScale = 1.19999995f;
                emptyY = ((int32_t)(SHEN_FMA(g_saveDisplayInitScale, (baseY - baseY) + 0.0f, baseY) + 29.199997f));
                SAVE_DrawEncodedText(227, emptyY, ((const uint8_t *)("EY")), 1);
                g_saveDisplayInitScale = savedScale;
            }
            y = ((int32_t)(((float)(y)) + 94.399994f));
        }
        break;
    }
    case 12:
        SAVE_DrawPromptArtwork(5);
        break;
    case 11:
        SAVE_DrawPromptArtwork(4);
        break;
    case 13:
        SAVE_ShowWarning(23, data->transitionByte == 0);
        break;
    case 15:
        SAVE_ShowWarning(2, 0);
        break;
    case 16:
        SAVE_ShowWarning(9, 0);
        break;
    case 17:
        SAVE_ShowWarning(14, 0);
        break;
    case 18:
        SAVE_ShowWarning(3, 0);
        break;
    case 19:
        SAVE_ShowWarning(13, data->transitionByte == 0);
        break;
    case 21:
        SAVE_ShowWarning(8, 0);
        break;
    case 20:
        break;
    case 22:
        SAVE_ShowWarning(27, 0);
        break;
    case 14:
        SAVE_ShowWarning(7, 0);
        break;
    case 23:
        SAVE_ShowWarning(19, data->transitionByte == 0);
        break;
    case 26:
        SAVE_ShowWarning(25, 0);
        break;
    case 27:
        SAVE_ShowWarning(26, 0);
        break;
    case 28:
        SAVE_ShowWarning(28, 0);
        break;
    case 24: {
        const uint32_t language = GetLanguage();
        SAVE_ShowWarning(0, 0);

        (&strip)->flags = 0;
        (&strip)->corner0 = 0xffffffffU;
        (&strip)->vertexCount = 0;
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY1 = 0.0f;
        (&strip)->normalizedX3 = 1.0f;
        (&strip)->normalizedY2 = 1.0f;
        *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
        UILayout_BuildQuad(&strip, 5, 320, 240, 512, 512, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, data->discSurfaceSlots[0], 7.95f);
        (&strip)->flags = 0;
        (&strip)->corner0 = 0xffffffffU;
        (&strip)->vertexCount = 0;
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY1 = 0.0f;
        (&strip)->normalizedX3 = 1.0f;
        (&strip)->normalizedY2 = 1.0f;
        *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
        (&strip)->normalizedY1 = discCoordinates[0];
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY2 = discCoordinates[1];
        (&strip)->normalizedX3 = 1.0f;
        UILayout_BuildQuad(&strip, 0, kSaveDiscFirstX[language], kSaveDiscFirstY[language], 21, 32, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, data->discSurfaceSlots[2], 21.0f);
        (&strip)->normalizedY1 = discCoordinates[1];
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY2 = discCoordinates[2];
        (&strip)->normalizedX3 = 1.0f;
        UILayout_BuildQuad(&strip, 0, kSaveDiscSecondX[language], kSaveDiscSecondY[language], 21, 32, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, data->discSurfaceSlots[2], 21.0f);
        break;
    }
    case 25: {
        SAVE_ShowWarning(0, 0);

        (&strip)->flags = 0;
        (&strip)->corner0 = 0xffffffffU;
        (&strip)->vertexCount = 0;
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY1 = 0.0f;
        (&strip)->normalizedX3 = 1.0f;
        (&strip)->normalizedY2 = 1.0f;
        *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
        UILayout_BuildQuad(&strip, 5, 320, 240, 512, 512, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, data->discSurfaceSlots[1], 7.95f);
        (&strip)->flags = 0;
        (&strip)->corner0 = 0xffffffffU;
        (&strip)->vertexCount = 0;
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY1 = 0.0f;
        (&strip)->normalizedX3 = 1.0f;
        (&strip)->normalizedY2 = 1.0f;
        *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
        (&strip)->normalizedY1 = discCoordinates[1];
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY2 = discCoordinates[2];
        (&strip)->normalizedX3 = 1.0f;
        UILayout_BuildQuad(&strip, 0, 517, 153, 21, 32, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, data->discSurfaceSlots[2], 21.0f);
        UILayout_BuildQuad(&strip, 0, 358, 326, 21, 32, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, data->discSurfaceSlots[2], 21.0f);
        break;
    }
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const SHEN_ARRAY(SaveSpriteGlyph, 59, kSaveSpriteGlyphs) = {SHEN_ARRAY_BEGIN{1, 0, 0, 250, 25}, {1, 0, 25, 50, 25}, {1, 50, 25, 200, 25},
    {1, 0, 50, 100, 25}, {1, 100, 50, 150, 25}, {1, 0, 75, 150, 25}, {1, 150, 75, 106, 25}, {1, 0, 100, 150, 25}, {1, 150, 100, 100, 25}, {1, 0, 125, 225, 25},
    {1, 0, 150, 225, 25}, {1, 0, 175, 200, 25}, {1, 200, 175, 50, 25}, {1, 0, 200, 250, 25}, {1, 0, 225, 255, 25}, {1, 0, 0, 250, 25}, {1, 0, 25, 50, 25},
    {1, 50, 25, 150, 25}, {1, 0, 50, 250, 25}, {1, 0, 75, 125, 25}, {('D' << 8U) | 'K', 150, 75, 100, 75}, {(' ' << 8U) | '/', 4, 100, 14, 22},
    {(' ' << 8U) | ':', 29, 100, 14, 22}, {('S' << 8U) | 'T', 50, 100, 100, 25}, {('C' << 8U) | 'L', 0, 125, 150, 25}, {('E' << 8U) | 'Y', 0, 150, 250, 25},
    {(' ' << 8U) | '0', 4, 176, 14, 22}, {(' ' << 8U) | '1', 29, 176, 14, 22}, {(' ' << 8U) | '2', 54, 176, 14, 22}, {(' ' << 8U) | '3', 79, 176, 14, 22},
    {(' ' << 8U) | '4', 104, 176, 14, 22}, {(' ' << 8U) | '5', 129, 176, 14, 22}, {(' ' << 8U) | '6', 154, 176, 14, 22}, {(' ' << 8U) | '7', 179, 176, 14, 22},
    {(' ' << 8U) | '8', 204, 176, 14, 22}, {(' ' << 8U) | '9', 229, 176, 14, 22}, {('b' << 8U) | '1', 10, 198, 34, 44}, {('b' << 8U) | '2', 60, 198, 34, 44},
    {('b' << 8U) | '3', 110, 198, 34, 44}, {('b' << 8U) | 'f', 160, 198, 86, 44}, {(' ' << 8U) | ' ', 200, 25, 6, 22}, {('I' << 8U) | 'C', 0, 0, 80, 80},
    {('M' << 8U) | '1', 100, 100, 48, 25}, {('M' << 8U) | '2', 100, 125, 48, 25}, {('M' << 8U) | '3', 100, 150, 48, 25}, {('M' << 8U) | '4', 100, 175, 48, 25},
    {('M' << 8U) | '5', 150, 100, 48, 25}, {('M' << 8U) | '6', 150, 125, 48, 25}, {('M' << 8U) | '7', 150, 150, 48, 25}, {('M' << 8U) | '8', 150, 175, 48, 25},
    {('M' << 8U) | '9', 200, 100, 48, 25}, {('M' << 8U) | 'A', 200, 125, 48, 25}, {('M' << 8U) | 'B', 200, 150, 48, 25}, {('M' << 8U) | 'C', 200, 175, 48, 25},
    {(' ' << 8U) | '`', 104, 200, 14, 22}, {(' ' << 8U) | ',', 128, 200, 9, 22}, {(' ' << 8U) | '.', 154, 200, 9, 22}, {(' ' << 8U) | '-', 179, 200, 14, 22},
    {0, 0, 0, 1, 1} SHEN_ARRAY_END};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const float kSaveDiscTextureCoordinates[5] = {0.0f, 0.0f, 0.328125f, 0.65625f, 0.984375f};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int32_t kSaveDiscFirstX[2] = {269, 320};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int32_t kSaveDiscFirstY[2] = {91, 240};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int32_t kSaveDiscSecondX[2] = {462, 320};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int32_t kSaveDiscSecondY[2] = {335, 240};
#endif
