#include "s1/task/wind_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scnt_dialogue_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/font_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

void WIND_SelectTextFont(Task *task, int32_t mode) {
    WindTaskData *const work = ((WindTaskData *)(HLib_GetTaskDataForTask(task)));
    work->tailWord = mode;
}

static void StampGlyph(WindEntry *window, uint16_t glyph, int16_t column, int16_t row, int32_t half) {
    bool kana;
    int32_t horizontal;
    int32_t sourceWidth;
    int32_t bit;
    const uint8_t *const source = WIND_GetGlyphSource(((const TrialFontStorage *)(g_pFont)), glyph);
    kana = glyph < 0x2100U;
    horizontal = column * 26 + (kana && half ? 13 : 0);
    sourceWidth = kana ? 16 : 24;
    for (bit = 0; bit < (kana ? 240 : 360); ++bit) {
        int32_t y;
        if (!(source[bit >> 3] & (1U << (bit & 7))))
            continue;
        for (y = 0; y < 7; ++y) {
            int32_t x;
            const int16_t rowOffset = ((int16_t)((row * 17 + bit / sourceWidth + y) * 608));
            uint8_t *const target = window->workBuffer + rowOffset + horizontal + bit % sourceWidth;
            for (x = 0; x < 13; ++x)
                target[x] |= kWindGlyphStamp[y][x];
        }
    }
}

static void DrawGlyphs(WindEntry *window, int32_t row, int32_t index) {
    int32_t column;
    uint16_t colour;
    uint16_t *target;
    int32_t y;
    uint8_t *control = window->cellBufferA + row * window->cellWidthPixels;
    const uint8_t *glyph = window->cellBufferB + row * window->cellWidthPixels;
    for (column = 0; column < window->cellWidthPixels;) {
        int32_t step = 1;
        if (*control & 0x80U) {
            uint16_t code;
            int32_t half;
            *control &= 0x7fU;

            half = 0;
            if (*control & 1U) {
                if (control[1] & 2U) {
                    control[1] &= 0x7fU;
                    code = ((uint16_t)((glyph[0] << 8) | glyph[1]));
                    step = 2;
                } else {
                    code = 0x120;
                }
            } else {
                code = ((uint16_t)(*glyph | 0x100U));
                half = column % 2 != 0;
            }
            StampGlyph(window, code, ((int16_t)((column / 2) % 23)), ((int16_t)(index % 2)), half);
        }
        column += step;
        control += step;
        glyph += step;
    }

    if (window->waitFlag == 0 || window->waitFlag == 2)
        colour = 0x631;
    else if (window->waitFlag == 1)
        colour = 7;
    else
        return;
    {
ShenmueSurfaceBuffer *const surface = ((ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot));
    target = SurfaceLock(surface);
    for (y = 0; y < 38; ++y) {
        int32_t x;
        for (x = 0; x < 608; ++x) {
            const uint8_t value = window->workBuffer[((int16_t)(y * 608)) + x];
            const uint16_t alpha = value >= 64 ? 0xf000 :
                value >= 32                    ? 0xc000 :
                value >= 16                    ? 0x8000 :
                value >= 8                     ? 0x6000 :
                value >= 4                     ? 0x4000 :
                value >= 2                     ? 0x2000 :
                value                          ? 0x1000 :
                                                 0;
            target[x] = value >= 128 ? 0xffff : alpha ? alpha | colour : 0;
        }
        target += 1024;
    }
    SurfaceUnlock(surface);

}
}

static void DrawWindow(WindEntry *window) {
    uint8_t columns;
    int32_t left;
    int32_t top;
    int32_t index;
    int32_t row;
    window->rowEndColumns[window->cursorRow] = ((uint8_t)(window->cursorColumn));
    columns = window->rowEndColumns[0] > window->rowEndColumns[1] ? window->rowEndColumns[0] : window->rowEndColumns[1];
    left = columns < 30 ? 124 : columns < 38 ? 72 : 32;
    top = window->rowEndColumns[1] ? 376 : 410;
    index = window->rowScrollOrigin;
    for (row = 0; row < window->cellHeightPixels; ++row) {
        if (window->rowDirtyFlags[index] & 1U) {
            OriginalStrip strip;
            strip.flags = 0;
            strip.corner0 = 0xffffffff;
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
            SetRenderFlags_UnmapAndDraw_0(&strip, SurfaceDisplayedTexture(((const ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot))), 9.0f);
        }
        if (++index >= window->cellHeightPixels)
            index = 0;
    }
}

static void UpdateWindow(WindEntry *window) {
    if (window->callback)
        window->callback(window, 0, window->callbackContext);
    if (!*window->surfaceHandleSlot)
        return;
    if (window->flags & 4U) {
        int32_t index = window->rowScrollOrigin;
        int32_t row = 0;
        while (row < window->cellHeightPixels) {
            if (window->rowDirtyFlags[index] & 2U) {
                DrawGlyphs(window, row, index);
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
        DrawWindow(window);
}

static void WindowTaskCallback(TaskData *data) {
    WindTaskData *const work = ((WindTaskData *)(data));
    WindEntry *window;
    for (window = work->entries; window != work->entries + sizeof(work->entries) / sizeof(work->entries[0]); ++window) {
        if (window->flags & 1U)
            UpdateWindow(window);
    }
}

Task *EnqueueWNDT(int16_t queue) {
    Task *const task = HLib_EnqueueTaskWithParameter(WindowTaskCallback, queue, 2, sizeof(WindTaskData));
    WindTaskData *const work = ((WindTaskData *)(HLib_GetTaskDataForTask(task)));
    WindEntry *window;
    work->identifier = TASK_WNDT;
    for (window = work->entries; window != work->entries + sizeof(work->entries) / sizeof(work->entries[0]); ++window)
        window->flags = 0;
    work->tailWord = 1;
    return task;
}

void WIND_ClearAdvanceRequest(WindEntry *window) {
    window->flags &= ~0x20U;
}

#endif

const uint8_t kWindGlyphStamp[7][13] = {{0, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 0}, {1, 2, 2, 4, 4, 4, 4, 4, 4, 4, 2, 2, 1},
    {1, 2, 4, 8, 8, 16, 16, 16, 8, 8, 4, 2, 1}, {1, 2, 4, 8, 16, 32, 128, 64, 16, 8, 4, 2, 1}, {1, 2, 4, 8, 8, 16, 16, 64, 64, 8, 4, 2, 1},
    {1, 2, 2, 4, 4, 4, 4, 4, 4, 4, 2, 2, 1}, {0, 1, 2, 2, 2, 2, 2, 2, 2, 4, 2, 1, 0}};
