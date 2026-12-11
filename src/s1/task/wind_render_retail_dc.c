#include "s1/task/wind_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/font_dc.h"
#include "s1/initialization_dc.h"
#include "s1/screen_space_dc.h"

void WIND_StampGlyph(WindEntry *window, SHEN_CONST WindFontStorage *font, uint16_t glyph, int16_t column, int16_t row) {
    int32_t horizontal;
    int32_t vertical;
    bool kana;
    int32_t width;
    int32_t bit;
    const uint8_t *const source = WIND_GetGlyphSource(font, glyph);
    horizontal = (column / 2) * 13 + (column % 2) * 6;
    vertical = row * 17;
    kana = glyph < 0x2100U;
    width = kana ? 16 : 24;
    for (bit = 0; bit < (kana ? 240 : 360); ++bit) {
        int16_t rowOffset;
        uint8_t *target;
        int32_t y;
        if (!(source[bit / 8] & (1U << (bit & 7))))
            continue;
        rowOffset = ((int16_t)((vertical + bit / width) * 608));
        target = window->workBuffer + rowOffset + horizontal + bit % width;
        for (y = 0; y < 7; ++y) {
            int32_t x;
            for (x = 0; x < 13; ++x)
                target[x] |= kWindGlyphStamp[y][x];
            target += 608;
        }
    }
}

void WIND_ResolveGlyphPixels(WindEntry *window, ShenmueSurfaceBuffer *surface, uint16_t foreground, uint16_t background) {
    int32_t index;
    uint8_t *source;
    uint16_t *target;
    int32_t y;
    uint16_t colours[256];
    background &= 0x0fffU;
    colours[0] = 0;
    for (index = 1; index < 16; ++index)
        colours[index] = ((uint16_t)(((index << 11) & 0x7000U) | background));
    for (index = 16; index < 128; ++index)
        colours[index] = kWindGlyphAlphaBands[index >> 4] | background;
    for (index = 128; index < 256; ++index)
        colours[index] = foreground;
    source = window->workBuffer;
    target = SurfaceLock(surface);
    for (y = 0; y < 38; ++y) {
        int32_t x;
        for (x = 0; x < 608; ++x)
            target[x] = colours[*source++];
        target += 1024;
    }
    SurfaceUnlock(surface);
}

void WIND_DrawGlyphs_WindEntry_WindTaskData(WindEntry *window, WindTaskData *task, int32_t row, int32_t physicalIndex) {
    uint8_t *control;
    uint8_t *characters;
    int16_t physicalRow;
    int32_t column;
    int32_t padding = 0;
    const uint32_t first = ((uint32_t)(((int32_t)(((int8_t)(window->rowEndColumns[0]))))));
    const uint32_t second = ((uint32_t)(((int32_t)(((int8_t)(window->rowEndColumns[1]))))));
    (void)task;
    if (!row && first < second)
        padding = window->rowEndColumns[1] - window->rowEndColumns[0];
    if (row && first > second)
        padding = window->rowEndColumns[0] - window->rowEndColumns[1];
    control = window->cellBufferA + row * window->cellWidthPixels;
    characters = window->cellBufferB + row * window->cellWidthPixels;
    physicalRow = ((int16_t)(physicalIndex % 2));
    for (column = 0; column < window->cellWidthPixels;) {
        int32_t length = 1;
        if (*control & 0x80U) {
            uint16_t glyph;
            *control &= 0x7fU;

            if (*control & 1U) {
                if (control[1] & 2U) {
                    control[1] &= 0x7fU;
                    glyph = ((uint16_t)((((uint16_t)(characters[0])) << 8) | characters[1]));
                    length = 2;
                } else {
                    glyph = 0x120;
                }
            } else {
                glyph = *characters | 0x100U;
            }
            WIND_StampGlyph(window, ((SHEN_CONST WindFontStorage *)(g_pFont)), glyph, ((int16_t)((2 * column + padding) % 92)), physicalRow);
        }
        column += length;
        control += length;
        characters += length;
    }
    switch (window->waitFlag) {
    case 0:
    case 2:
        WIND_ResolveGlyphPixels(window, ((ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot)), 0xfddd, 0x631);
        break;
    case 1:
        WIND_ResolveGlyphPixels(window, ((ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot)), 0xfddd, 7);
        break;
    case 3:
        WIND_ResolveGlyphPixels(window, ((ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot)), 0xfff6, 0);
        break;
    }
}

void WIND_DrawEntry(WindEntry *window) {
    int32_t columns;
    int32_t left;
    int32_t top;
    int32_t index;
    int32_t row;
    if (!g_framePresentationPermission)
        return;
    window->rowEndColumns[window->cursorRow] = ((uint8_t)(window->cursorColumn));
    columns = window->rowEndColumns[0] > window->rowEndColumns[1] ? window->rowEndColumns[0] : window->rowEndColumns[1];
    left = 320 - columns * 27 / 4;
    top = window->rowEndColumns[1] ? 376 : 410;
    index = window->rowScrollOrigin;
    for (row = 0; row < window->cellHeightPixels; ++row) {
        if (window->rowDirtyFlags[index] & 1U) {
            int32_t texture;
            OriginalStrip strip;
            strip.flags = 0;
            strip.corner0 = 0xffffffffU;
            strip.vertexCount = 0;
            strip.normalizedY1 = 0.0f;
            strip.normalizedX2 = 0.0f;
            strip.normalizedY2 = 1.0f;
            strip.normalizedX3 = 1.0f;
            strip.normalizedY3 = 0.0f;
            aspect_ratio_2(&strip, left, top + 128, left + 1024, top, 1);
            strip.normalizedY2 = 1.0f;
            strip.normalizedX3 = 1.0f;
            strip.flags |= 0x400U;
            texture = SurfaceDisplayedTexture(((const ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot)));
            SetRenderFlags_UnmapAndDraw_0(&strip, texture, 9.0f);
        }
        if (++index >= window->cellHeightPixels)
            index = 0;
    }
}

void WIND_UpdateEntry_WindEntry_WindTaskData(WindEntry *window, WindTaskData *work) {
    if (window->callback)
        window->callback(window, 0, window->callbackContext);
    if (!*window->surfaceHandleSlot)
        return;
    if (window->flags & 4U) {
        int32_t index;
        int32_t row;
        window->rowEndColumns[window->cursorRow] = ((uint8_t)(window->cursorColumn));
        index = window->rowScrollOrigin;
        row = 0;
        while (row < window->cellHeightPixels) {
            if (window->rowDirtyFlags[index] & 2U) {
                WIND_DrawGlyphs_WindEntry_WindTaskData(window, work, row, index);
                window->rowDirtyFlags[index] ^= 6U;
                break;
            }
            if (++index >= window->cellHeightPixels)
                index = 0;
            ++row;
        }
        if (row == window->cellHeightPixels) {
            window->flags ^= 0xcU;
            if (window->callback)
                window->callback(window, 6, window->callbackContext);
        }
    }
    if ((window->flags & 0x18U) == 0x18U) {
        bool swapped;
        int32_t row;
        window->flags = (window->flags ^ 0x18U) | 2U;
        swapped = false;
        for (row = 0; row < window->cellHeightPixels; ++row) {
            uint8_t *flags = &(window->rowDirtyFlags[row]);
            if ((*flags) & 4U) {
                if (!swapped) {
                    SurfaceSwap(((ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot)));
                    swapped = true;
                }
                (*flags) = ((*flags) ^ 4U) | 1U;
            } else if ((*flags) & 8U) {
                (*flags) &= 0xf6U;
            }
        }
        if (window->callback)
            window->callback(window, 7, window->callbackContext);
    }
    if ((window->flags & 0x22U) == 0x22U)
        WIND_DrawEntry(window);
}

#endif

#if (SHENMUE_IS_S1)
const uint16_t kWindGlyphAlphaBands[8] = {0, 0x8000, 0xc000, 0xc000, 0xf000, 0xf000, 0xf000, 0xf000};
#endif
