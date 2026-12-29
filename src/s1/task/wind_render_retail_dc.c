#include "s1/task/wind_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/font_dc.h"
#include "s1/initialization_dc.h"
#include "s1/screen_space_dc.h"

Task *g_defaultTextWindowTask = nullptr;

static void WindowTaskCallback(TaskData *data);

Task *EnqueueWNDT(int16_t queue) {
    WindTaskData *work;
    int32_t index;
    g_defaultTextWindowTask = HLib_EnqueueTaskWithParameter(WindowTaskCallback, queue, 2, sizeof(WindTaskData));
    work = ((WindTaskData *)(HLib_GetTaskDataForTask(g_defaultTextWindowTask)));
    work->identifier = SHEN_NAME_VALUE(TASK_WNDT);
    for (index = 0; index < 5; ++index)
        work->entries[index].flags = 0;
    work->tailWord = 1;
    return g_defaultTextWindowTask;
}

static void WindowTaskCallback(TaskData *data) {
    WindTaskData *const work = ((WindTaskData *)(data));
    int32_t index;
    for (index = 0; index < 5; ++index) {
        if (work->entries[index].flags & 1U)
            WIND_UpdateEntry_WindEntry_WindTaskData(&work->entries[index], work);
    }
}

void WIND_UpdateEntry_WindEntry_WindTaskData(WindEntry *window, WindTaskData *work) {
    bool swapped = false;
    if (window->callback)
        window->callback(window, 0, window->callbackContext);
    if (!*window->surfaceHandleSlot)
        return;
    if (window->flags & 4U) {
        int32_t index;
        int32_t row;
#if !defined(SHENMUE_TARGET_S1_DC_JP) || !defined(SHENMUE_S1_SHC)
        window->rowEndColumns[window->cursorRow] = ((uint8_t)(window->cursorColumn));
#endif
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
    if ((window->flags & 0x10U) && (window->flags & 8U)) {
        int32_t row;
        window->flags = (window->flags ^ 0x18U) | 2U;
        for (row = 0; row < window->cellHeightPixels; ++row) {
            uint8_t *flags = &window->rowDirtyFlags[row];
            if (*flags & 4U) {
                if (!swapped) {
                    SurfaceSwap(((ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot)));
                    swapped = true;
                }
#if defined(SHENMUE_S1_SHC)
                window->rowDirtyFlags[row] ^= 4U;
                window->rowDirtyFlags[row] |= 1U;
#else
                *flags = (*flags ^ 4U) | 1U;
#endif
            } else if (*flags & 8U) {
                *flags &= 0xf6U;
            }
        }
        if (window->callback)
            window->callback(window, 7, window->callbackContext);
    }
    if ((window->flags & 2U) && (window->flags & 0x20U))
        WIND_DrawEntry(window);
}

void WIND_DrawEntry(WindEntry *window) {
    int32_t columns;
    int32_t left;
    int32_t top;
    int32_t index;
    int32_t row;
#if !defined(SHENMUE_TARGET_S1_DC_JP) || !defined(SHENMUE_S1_SHC)
    if (!g_framePresentationPermission)
        return;
#endif
    window->rowEndColumns[window->cursorRow] = ((uint8_t)(window->cursorColumn));
    columns = window->rowEndColumns[0] > window->rowEndColumns[1] ? window->rowEndColumns[0] : window->rowEndColumns[1];
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    if (columns < 30)
        left = 124;
    else if (columns < 38)
        left = 72;
    else
        left = 32;
#else
    left = 320 - columns * 27 / 4;
#endif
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

void WIND_DrawGlyphs_WindEntry_WindTaskData(WindEntry *window, WindTaskData *task, int32_t row, int32_t physicalIndex) {
    uint8_t *control;
    uint8_t *characters;
    int16_t physicalRow;
    int32_t column;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    (void)task;
#else
    register int32_t padding = 0;
    const uint32_t first = ((uint32_t)(((int32_t)(((int8_t)(window->rowEndColumns[0]))))));
    const uint32_t second = ((uint32_t)(((int32_t)(((int8_t)(window->rowEndColumns[1]))))));
    (void)task;
    if (!row && first < second)
        padding = window->rowEndColumns[1] - window->rowEndColumns[0];
    if (row && first > second)
        padding = window->rowEndColumns[0] - window->rowEndColumns[1];
#endif
    control = window->cellBufferA + row * window->cellWidthPixels;
    characters = window->cellBufferB + row * window->cellWidthPixels;
    physicalRow = ((int16_t)(physicalIndex % 2));
    for (column = 0; column < window->cellWidthPixels;) {
        int32_t length = 1;
        if (*control & 0x80U) {
            uint16_t glyph;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
            int32_t rightHalf = 0;
#endif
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
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
                rightHalf = column % 2 != 0;
#endif
            }
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
            WIND_StampGlyph(window, ((SHEN_CONST WindFontStorage *)(g_pFont)), glyph, (int16_t)((column / 2) % 23), physicalRow, rightHalf);
#else
            WIND_StampGlyph(window, ((SHEN_CONST WindFontStorage *)(g_pFont)), glyph, ((int16_t)((2 * column + padding) % 92)), physicalRow);
#endif
        }
        column += length;
        control += length;
        characters += length;
    }
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    switch (window->waitFlag) {
    case 0:
    case 2:
        WIND_ResolveGlyphPixels(window, ((ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot)), 0xffff, 0x631);
        break;
    case 1:
        WIND_ResolveGlyphPixels(window, ((ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot)), 0xffff, 7);
        break;
    }
#else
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
#endif
}

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
#pragma inline(StampWindGlyph)
static void StampWindGlyph(uint8_t *target) {
    int32_t y;
    for (y = 0; y < 7; ++y) {
        int32_t x;
        for (x = 0; x < 13; ++x)
            target[y * 608 + x] |= kWindGlyphStamp[y][x];
    }
}

void WIND_StampGlyph(WindEntry *window, SHEN_CONST WindFontStorage *font, uint16_t glyph, int16_t column, int16_t row, int32_t rightHalf) {
    static const uint8_t glyphBits[8] = {1, 2, 4, 8, 16, 32, 64, 128};
    int32_t horizontal;
    int32_t vertical;
    int32_t bit;
    const uint8_t *source = WIND_GetGlyphSource(font, glyph);
    horizontal = column * 26;
    vertical = row * 17;
    if (glyph >= 0x2100) {
        for (bit = 0; bit < 360; ++bit) {
            if (source[bit >> 3] & glyphBits[bit & 7]) {
                const int16_t rowOffset = (int16_t)((vertical + bit / 24) * 608);
                uint8_t *target = window->workBuffer + rowOffset + horizontal + bit % 24;
                StampWindGlyph(target);
            }
        }
    } else {
        if (rightHalf)
            horizontal += 13;
        for (bit = 0; bit < 240; ++bit) {
            if (source[bit >> 3] & glyphBits[bit & 7]) {

                const int16_t rowOffset = (int16_t)((bit >> (4 + vertical)) * 608);
                uint8_t *target = window->workBuffer + rowOffset + (bit & (15 + horizontal));
                StampWindGlyph(target);
            }
        }
    }
}
#else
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
#endif

void WIND_ResolveGlyphPixels(WindEntry *window, ShenmueSurfaceBuffer *surface, uint16_t foreground, uint16_t background) {
    int32_t index;
    uint8_t *source;
    uint16_t *target;
    int32_t y;
#if defined(SHENMUE_S1_SHC)

    uint16_t alphaBands[8];
    uint16_t colours[256];
    alphaBands[1] = 0x8000;
    alphaBands[2] = alphaBands[3] = 0xc000;
    alphaBands[4] = alphaBands[5] = alphaBands[6] = alphaBands[7] = 0xf000;
    background &= 0x0fffU;
    index = 0;
    colours[index++] = 0;
    for (; index < 16; ++index)
        colours[index] = (uint16_t)(((index << 11) & 0x7000U) | background);
    for (; index < 128; ++index)
        colours[index] = alphaBands[index >> 4] | background;
    for (; index < 256; ++index)
        colours[index] = foreground;
#else
    uint16_t colours[256];
    background &= 0x0fffU;
    colours[0] = 0;
    for (index = 1; index < 16; ++index)
        colours[index] = ((uint16_t)(((index << 11) & 0x7000U) | background));
    for (index = 16; index < 128; ++index)
        colours[index] = kWindGlyphAlphaBands[index >> 4] | background;
    for (index = 128; index < 256; ++index)
        colours[index] = foreground;
#endif
    source = window->workBuffer;
    target = SurfaceLock(surface);
#if defined(SHENMUE_S1_SHC)
    for (y = 38; y != 0; --y) {
        int32_t x;
        for (x = 0; x < 608; ++x)
            *target++ = colours[*source++];
        target += 1024 - 608;
    }
#else
    for (y = 0; y < 38; ++y) {
        int32_t x;
        for (x = 0; x < 608; ++x)
            target[x] = colours[*source++];
        target += 1024;
    }
#endif
    SurfaceUnlock(surface);
}

#endif

#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
const uint16_t kWindGlyphAlphaBands[8] = {0, 0x8000, 0xc000, 0xc000, 0xf000, 0xf000, 0xf000, 0xf000};
#endif
