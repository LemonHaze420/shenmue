#include "shenmue_dc.h"
#include "s1/task/scnt_dialogue_dc.h"

#include <string.h>
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/wind_dc.h"
#include "s1/screen_space_dc.h"
#endif

uint32_t S1SettingsFlags_Get() noexcept;
void WIND_ClearWorkBuffer(WindEntry *window);

uint16_t DecodeShiftJisGlyph(uint16_t token) {
    int32_t row = token >> 8;
    uint8_t column = ((uint8_t)(token));
    if (((uint8_t)(row)) >= 0xe0)
        row -= 0x40;
    row = ((row + 0x7f) << 1) + 0x21;
    if (column >= 0x80)
        --column;
    column -= 0x1f;
    if (column >= 0x7f) {
        column -= 0x5e;
        ++row;
    }
    return ((uint16_t)((((uint8_t)(row)) << 8U) | column));
}

uint16_t DecodeEucJpGlyph(uint16_t token) {
    return token & 0x7f7fU;
}

bool IsShiftJisLeadByte(uint8_t value) {
    const int32_t c = value;
    if ((c >= 0x81 && c <= 0x9f) || (c >= 0xe0 && c <= 0xfc))
        return true;
    return false;
}

bool IsShiftJisTrailByte(uint8_t value) {
    const int32_t c = value;
    if (c >= 0x40 && c <= 0xfc && c != 0x7f)
        return true;
    return false;
}

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

bool IsEucJpLeadByte(uint8_t value) {
    const int32_t c = value;
    if (c >= 0xa1 && c < 0xff)
        return true;
    return false;
}

bool IsEucJpTrailByte(uint8_t value) {
    return IsEucJpLeadByte(value);
}

#endif

#if SHENMUE_IS_DEMO
uint16_t ConvertJisGlyphToKana(uint16_t token) {
    size_t index;
    if (token < 0x100)
        return token;
    token &= 0x7f7f;
    if (token >= 0x2330 && token <= 0x2339)
        return token - 0x2300;
    if (token >= 0x2341 && token <= 0x235a)
        return token - 0x2300;
    if (token >= 0x2361 && token <= 0x237a)
        return token - 0x2300;
    if (token >= 0x2521 && token <= 0x2576)
        return kWindJisKatakana[token - 0x2521] | 0x8080;
    for (index = 0; index < sizeof(kWindJisPunctuation) / sizeof(kWindJisPunctuation[0]); ++index) {
        const WindKanaMapping *entry = &kWindJisPunctuation[index];
        if (token == entry->glyph)
            return entry->kana;
    }
    return token | 0x8080;
}
#else
SHEN_INLINE constexpr SHEN_ARRAY(uint8_t, 86, kJisPunctuationToKana) = {SHEN_ARRAY_BEGIN 0x21, 0x20, 0x2a, 0x21, 0x48, 0x22, 0x49, 0x22, 0x74, 0x23, 0x70, 0x24,
    0x73, 0x25, 0x75, 0x26, 0x47, 0x27, 0x4a, 0x28, 0x4b, 0x29, 0x76, 0x2a, 0x5c, 0x2b, 0x24, 0x2c, 0x5d, 0x2d, 0x3d, 0x2d, 0x25, 0x2e, 0x3f, 0x2f, 0x27, 0x3a,
    0x28, 0x3b, 0x63, 0x3c, 0x61, 0x3d, 0x64, 0x3e, 0x29, 0x3f, 0x77, 0x40, 0x4e, 0x5b, 0x6f, 0x5c, 0x4f, 0x5d, 0x30, 0x5e, 0x32, 0x5f, 0x46, 0x60, 0x50, 0x7b,
    0x43, 0x7c, 0x51, 0x7d, 0x31, 0x7e, 0x23, 0xa1, 0x56, 0xa2, 0x57, 0xa3, 0x22, 0xa4, 0x26, 0xa5, 0x3c, 0xb0, 0x2b, 0xde, 0x2c, 0xdf SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(uint8_t, 86, kJisKatakanaToKana) = {SHEN_ARRAY_BEGIN 0xa7, 0xb1, 0xa8, 0xb2, 0xa9, 0xb3, 0xaa, 0xb4, 0xab, 0xb5, 0xb6, 0x81,
    0xb7, 0x82, 0xb8, 0x83, 0xb9, 0x84, 0xba, 0x85, 0xbb, 0x86, 0xbc, 0x87, 0xbd, 0x88, 0xbe, 0x89, 0xbf, 0x8a, 0xc0, 0x8b, 0xc1, 0x8c, 0xaf, 0xc2, 0x8d, 0xc3,
    0x8e, 0xc4, 0x8f, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0x90, 0x91, 0xcb, 0x92, 0x93, 0xcc, 0x94, 0x95, 0xcd, 0x96, 0x97, 0xce, 0x98, 0x99, 0xcf, 0xd0, 0xd1,
    0xd2, 0xd3, 0xac, 0xd4, 0xad, 0xd5, 0xae, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xdb, 0x6e, 0xdc, 0x70, 0x71, 0xa6, 0xdd, 0x9a, 0x9b, 0x9c SHEN_ARRAY_END};

uint16_t ConvertJisGlyphToKana(uint16_t token) {
    uint16_t glyph;
    size_t index;
    if (token < 0x100)
        return token;
    glyph = token & 0x7f7f;
    if ((glyph >= 0x2330 && glyph <= 0x2339) || (glyph >= 0x2341 && glyph <= 0x235a) || (glyph >= 0x2361 && glyph <= 0x237a))
        return glyph - 0x2300;
    if (glyph >= 0x2521 && glyph <= 0x2576) {
        if (kJisKatakanaToKana[glyph - 0x2521] == 0x6e || kJisKatakanaToKana[glyph - 0x2521] == 0x70 || kJisKatakanaToKana[glyph - 0x2521] == 0x71)
            return kJisKatakanaToKana[glyph - 0x2521] | 0xa580;
        return kJisKatakanaToKana[glyph - 0x2521] | 0x8080;
    }
    for (index = 0; index < 86; index += 2) {
        if (glyph == (kJisPunctuationToKana[index] | 0x2100))
            return kJisPunctuationToKana[index + 1];
    }
    return glyph | 0x8080;
}
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void InitializeDialogueTokenReader(int32_t encoding, const char *text, ScntDialogueTokenReader *reader) {
    reader->cursor = ((const uint8_t *)(text));
    reader->encodingMode = encoding;
    if (!encoding) {
        reader->isLeadByte = IsShiftJisLeadByte;
        reader->isTrailByte = IsShiftJisTrailByte;
    } else {
        reader->isLeadByte = IsEucJpLeadByte;
        reader->isTrailByte = IsEucJpTrailByte;
    }
    reader->pendingLead = 0;
}

#endif

bool AdvanceDialogueToken(ScntDialogueTokenReader *reader) {
    int32_t leadThreshold;
retry:
    reader->token = *reader->cursor;
    if (reader->token == 0) {
        reader->tokenKind = 0;
        return false;
    }
    leadThreshold = 0xfd;
    if (reader->pendingLead) {
        if (reader->token == 0x7f) {
            ++reader->cursor;
            reader->pendingLead = 0;
            goto retry;
        }
        if (reader->token < leadThreshold) {
            reader->token |= reader->pendingLead;
            reader->tokenKind = 2;
            ++reader->cursor;
            return true;
        }
    }
    if (!reader->encodingMode && reader->token >= leadThreshold) {
        reader->pendingLead = (reader->token - 0x7c) << 8;
        ++reader->cursor;
        goto retry;
    }
    if (reader->isLeadByte((uint8_t)reader->token) && reader->isTrailByte(reader->cursor[1])) {
        reader->token <<= 8;
        reader->token |= reader->cursor[1];
        reader->tokenKind = 2;
        reader->cursor += 2;
    } else {
        if (reader->token == '\n')
            reader->tokenKind = 0;
        else
            reader->tokenKind = 1;
        ++reader->cursor;
    }
    return true;
}

WindEntry *WIND_CreateWindow(Task *task, const WindWindowParameters *parameters) {
    WindEntry *window;
    int32_t index;
    int32_t contentWidth;
    uint32_t size;
    int32_t width;
#if SHENMUE_IS_S1
    if (!task)
        task = g_defaultTextWindowTask;
#endif
    window = ((WindTaskData *)(HLib_GetTaskDataForTask(task)))->entries;
    for (index = 0; index < 5; ++index) {
        if (!window->flags)
            break;
        ++window;
    }
    window->flags = 1;
    window->rowScrollOrigin = 0;
    window->contentColumns = parameters->columnSpacing;
    if (window->contentColumns == -1)
        window->contentColumns = 1;
    window->contentRows = parameters->rowSpacing;
    if (window->contentRows == -1)
        window->contentRows = 1;
    window->field24 = ((float)(parameters->offsetX));
    window->field28 = ((float)(parameters->offsetY));
    window->cellWidthPixels = parameters->columns;
    window->cellHeightPixels = parameters->rows;
    window->field40 = parameters->left;
    window->field42 = parameters->top;
    contentWidth = window->cellWidthPixels * (window->contentColumns + 12);
    window->drawWidth = parameters->drawWidth;
    if (window->drawWidth == -1)
        window->drawWidth = ((int16_t)(contentWidth));
    window->drawHeight = parameters->drawHeight;
    if (window->drawHeight == -1)
        window->drawHeight = ((int16_t)(window->cellHeightPixels * (window->contentRows + 15)));
    window->sourceWidth = parameters->sourceWidth;
    if (window->sourceWidth == -1)
        window->sourceWidth = ((int16_t)(contentWidth));
    window->sourceHeight = parameters->sourceHeight;
    if (window->sourceHeight == -1)
        window->sourceHeight = 15;
    width = 8;
    while (width < contentWidth)
        width <<= 1;
    window->uScale = parameters->flags & 1 ? 1.0f : ((float)(contentWidth)) / ((float)(width));
    window->texturePitchBytes = width * 2;
    window->textureHeight = 16;
    window->vScale = 0.9375f;
    size = 0x5a44 + window->cellWidthPixels * window->cellHeightPixels * 2 + window->cellHeightPixels;
    window->heapBase = HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(TASK_WNDB));
    window->surfaceHandleSlot = ((uint8_t **)(window->heapBase));
    window->workBuffer = ((uint8_t *)(window->surfaceHandleSlot)) + 4;
    window->cellBufferA = window->workBuffer + 0x5a40;
    window->cellBufferB = window->cellBufferA + window->cellWidthPixels * window->cellHeightPixels;
    window->rowDirtyFlags = window->cellBufferB + window->cellWidthPixels * window->cellHeightPixels;
    window->callbackContext = nullptr;
    window->callback = nullptr;
    window->waitFlag = 0;
    *window->surfaceHandleSlot = ((uint8_t *)(SurfaceAllocation(1024, 64, 0, 2)));
#if SHENMUE_IS_S1
    if (*window->surfaceHandleSlot)
#endif
        SurfaceAllocateBackBuffer(((ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot)));
    WIND_ClearEntry(window);
    return window;
}

void WIND_DestroyWindow(WindEntry *window) {
    if (window->callback)
        window->callback(window, 2, window->callbackContext);
    if (*window->surfaceHandleSlot)
        SurfaceRelease(((ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot)));
    HLib_FreeTaskDataDefault(((TaskData *)(window->heapBase)));
    window->flags = 0;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void WIND_ReleaseSurface(WindEntry *window) {
    if (*window->surfaceHandleSlot) {
        WIND_ClearEntry(window);
        SurfaceRelease(((ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot)));
        *window->surfaceHandleSlot = nullptr;
    }
}

void WIND_AllocateSurface(WindEntry *window) {
    if (!*window->surfaceHandleSlot) {
        *window->surfaceHandleSlot = ((uint8_t *)(SurfaceAllocation(1024, 64, 0, 2)));
        if (*window->surfaceHandleSlot)
            SurfaceAllocateBackBuffer(((ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot)));
    }
}

#endif

void ResetDialogueWindow(WindEntry *window) {
    int32_t row;
    const size_t cellBytes = ((size_t)(window->cellWidthPixels * window->cellHeightPixels));
    memset(window->cellBufferA, 0x80, cellBytes);
    memset(window->cellBufferB, 0x20, cellBytes);
    window->cursorRow = 0;
    window->cursorColumn = 0;
    for (row = 0; row < window->cellHeightPixels; ++row)
        window->rowDirtyFlags[row] |= 8U;
    WIND_ClearWorkBuffer(window);
    if (window->callback)
        window->callback(window, 4, window->callbackContext);
    window->rowEndColumns[0] = 0;
    window->rowEndColumns[1] = 0;
    if ((window->flags & 4U) != 0 && window->callback)
        window->callback(window, 6, window->callbackContext);
    window->flags &= ~4U;
#if SHENMUE_IS_S1
    window->flags &= ~8U;
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void WIND_ClearEntry(WindEntry *window) {
    int32_t row;
    window->rowScrollOrigin = 0;
    for (row = 0; row < window->cellHeightPixels; ++row)
        window->rowDirtyFlags[row] = 0;
    ResetDialogueWindow(window);
}

#endif

void AdvanceWindowRow(WindEntry *window) {
    window->rowEndColumns[window->cursorRow] = ((uint8_t)(window->cursorColumn));
    window->cursorColumn = 0;
    if (++window->cursorRow > window->cellHeightPixels)
        window->cursorRow = window->cellHeightPixels;
    if (window->callback)
        window->callback(window, 3, window->callbackContext);
}

void WIND_SetCursor(WindEntry *window, int32_t column, int32_t row) {
    if (column < 0)
        column = 0;
    else if (column >= window->cellWidthPixels)
        column = window->cellWidthPixels - 1;
    if (row < 0)
        row = 0;
    else if (row >= window->cellHeightPixels)
        row = window->cellHeightPixels - 1;
    window->cursorColumn = ((int16_t)(column));
    window->cursorRow = ((int16_t)(row));
}

bool WIND_GetCursor(WindEntry *window, int32_t *column, int32_t *row) {
    *column = window->cursorColumn;
    *row = window->cursorRow;
    if (window->cursorColumn < 0 || window->cursorColumn >= window->cellWidthPixels)
        return false;
    if (window->cursorRow < 0 || window->cursorRow >= window->cellHeightPixels)
        return false;
    return true;
}

uint32_t WriteWindowCell(WindEntry *window, uint8_t attribute, uint8_t glyph) {
    int32_t index;
    int32_t dirtyRow;
    if ((window->flags & 0x0cU) != 0)
        return 0x8001U;
retry:
    if (window->cursorRow >= window->cellHeightPixels)
        return 0x8000U;
    if ((attribute & 1U) != 0 && window->cursorColumn > window->cellWidthPixels - 2) {
        AdvanceWindowRow(window);
        goto retry;
    }
    index = window->cursorRow * window->cellWidthPixels + window->cursorColumn;
    window->cellBufferA[index] = attribute | 0x80U;
    window->cellBufferB[index] = glyph;
    dirtyRow = window->cursorRow + window->rowScrollOrigin;
    if (dirtyRow >= window->cellHeightPixels)
        dirtyRow -= window->cellHeightPixels;
    window->rowDirtyFlags[dirtyRow] &= ~8U;
    window->rowDirtyFlags[dirtyRow] |= 2U;
    if (++window->cursorColumn >= window->cellWidthPixels)
        AdvanceWindowRow(window);
    return 0;
}

uint32_t WriteDialogueGlyph(WindEntry *window, uint16_t glyph, int32_t encodingMode) {
    uint32_t result;
    uint16_t code;
    if (encodingMode == 2) {
        glyph = ConvertJisGlyphToKana(glyph);
        encodingMode = 1;
    }
    if (glyph < 0x100) {
        if (glyph == '\n') {
#if !SHENMUE_IS_DC || SHENMUE_IS_S1
            if (window->cursorRow == 0 || window->cursorColumn != 0)
#endif
                AdvanceWindowRow(window);
            result = 1;
        } else
            result = WriteWindowCell(window, 0, ((uint8_t)(glyph)));
    } else {
        if (encodingMode == 1)
            code = glyph & 0x7f7f;
        else
            code = DecodeShiftJisGlyph(glyph);
        result = WriteWindowCell(window, 1, ((uint8_t)(code >> 8U)));
        if (result == 0)
            result = WriteWindowCell(window, 2, ((uint8_t)(code)));
    }
    return result;
}

uint32_t WriteDialogueTokens(WindEntry *window, ScntDialogueTokenReader *reader) {
    uint32_t result = 0;
    while (AdvanceDialogueToken(reader)) {
        result = WriteDialogueGlyph(window, reader->token, reader->encodingMode);
        if ((result & 0x8000U) != 0)
            break;
    }
    return result;
}

void WIND_SetCallback(WindEntry *window, void (*callback)(WindEntry *, int32_t, void *), void *context) {
    window->callback = callback;
    window->callbackContext = context;
    if (window->callback)
        window->callback(window, 5, context);
}

uint16_t DecodeDialogueGlyph(const ScntDialogueTokenReader *reader) {
    return reader->encodingMode != 0 ? ((uint16_t)(reader->token & 0x7f7fU)) : DecodeShiftJisGlyph(reader->token);
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/task/scnt_tokens_dc.inc"
#endif

void WIND_ClearWorkBuffer(WindEntry *window) {
    memset(window->workBuffer, 0, 0x5a40);
}
