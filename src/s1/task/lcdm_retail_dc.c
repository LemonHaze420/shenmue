#include "shenmue_dc.h"
#include "s1/task/lcdm_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/paus_dc.h"

#include <sg_lcd.h>
#include <string.h>

    const uint8_t *
    kdGetDevice(int32_t port);

static const uint8_t lcdmVibrationStop[1] = {0xff};
static const uint8_t lcdmVibrationPulse[10] = {0xf0, 0xe0, 0x20, 0, 0, 0x20, 0xf0, 0xe0, 0x20, 0xff};
static const uint8_t lcdmVibrationRamp[25] = {
    0xf0, 0xe0, 8, 0xf2, 0xe4, 8, 0xf4, 0xe8, 8, 0xf6, 0xec, 8, 0xf8, 0xf0, 8, 0xfa, 0xf4, 8, 0xfc, 0xf8, 8, 0xfe, 0xfc, 8, 0xff};
static char lcdmSmallDigitResourceName[8] = "BT_S?   ";
static char lcdmLargeDigitResourceName[8] = "BT_L?   ";
const uint8_t *lcdmPackedBitmapTable[3] = {lcdmVibrationStop, lcdmVibrationPulse, lcdmVibrationRamp};

extern void *g_LCDM[2];
Task *g_lcdmTask = nullptr;
LcdmTaskData *g_lcdmTaskData = nullptr;
uint8_t g_lcdmBlankBitmap[194] = SHEN_ZERO;

const uint8_t *lcdmFindArchiveEntry(const LcdmArchiveHeader *archive, const char *name) {
    const LcdmArchiveEntry *entry;
    shen_name first;
    shen_name second;
    int32_t count;
    const SHEN_BYTE *const bytes = ((const SHEN_BYTE *)(archive));
    entry = ((const LcdmArchiveEntry *)(bytes + archive->tableOffset));

    memcpy(&first, name, 4);
    memcpy(&second, name + 4, 4);
    for (count = archive->count; count != 0; --count, ++entry) {
        if (entry->name[0] == first && entry->name[1] == second)
            return ((const uint8_t *)(bytes + entry->dataOffset));
    }
    return nullptr;
}

void LCDM_APICode() {
    const uint8_t *small[10];
    const uint8_t *large[10];
    const uint8_t *ordinals[4];
    const LcdmArchiveHeader *archive;
    int32_t index;
    int32_t row;
    const uint8_t *source;
    uint8_t *high;
    uint8_t *low;
    uint16_t bits;
    uint16_t value;
    if (!g_lcdmTaskData)
        return;
    memset(g_lcdmTaskData, 0, sizeof(LcdmTaskData));
    g_lcdmTaskData->archive = g_LCDM[1];
    archive = ((const LcdmArchiveHeader *)((((uintptr_t)(g_lcdmTaskData->archive)) + 31U) & ~31U));
    g_lcdmTaskData->scoreBitmapHeader[0] = 0x30;
    g_lcdmTaskData->scoreBitmapHeader[1] = 0x20;
    g_lcdmTaskData->packedEntries[0] = lcdmFindArchiveEntry(archive, "SHENMUE ");
    g_lcdmTaskData->packedEntries[1] = lcdmFindArchiveEntry(archive, "PK      ");
    g_lcdmTaskData->packedEntries[2] = lcdmFindArchiveEntry(archive, "LOAD_JP ");
    g_lcdmTaskData->packedEntries[3] = lcdmFindArchiveEntry(archive, "LOAD_US ");
    g_lcdmTaskData->packedEntries[4] = lcdmFindArchiveEntry(archive, "SAVE_JP ");
    g_lcdmTaskData->packedEntries[5] = lcdmFindArchiveEntry(archive, "SAVE_US ");
    g_lcdmTaskData->packedEntries[6] = lcdmFindArchiveEntry(archive, "OK_JP   ");
    g_lcdmTaskData->packedEntries[7] = lcdmFindArchiveEntry(archive, "OK_US   ");
    g_lcdmTaskData->packedEntries[8] = lcdmFindArchiveEntry(archive, "NG_JP   ");
    g_lcdmTaskData->packedEntries[9] = lcdmFindArchiveEntry(archive, "NG_US   ");
    g_lcdmTaskData->packedEntries[10] = lcdmFindArchiveEntry(archive, "RSM_JP  ");
    g_lcdmTaskData->packedEntries[11] = lcdmFindArchiveEntry(archive, "RSM_US  ");
    g_lcdmTaskData->packedEntries[12] = lcdmFindArchiveEntry(archive, "RSM_OK  ");
    g_lcdmTaskData->packedEntries[13] = lcdmFindArchiveEntry(archive, "RSM_NG  ");
    g_lcdmTaskData->startText = lcdmFindArchiveEntry(archive, "BT_START");
    g_lcdmTaskData->countText = lcdmFindArchiveEntry(archive, "BT_COUNT");
    g_lcdmTaskData->endText = lcdmFindArchiveEntry(archive, "BT_END  ");
    g_lcdmTaskData->buttonGlyphs[0] = lcdmFindArchiveEntry(archive, "WAZA_KB ");
    g_lcdmTaskData->buttonGlyphs[1] = lcdmFindArchiveEntry(archive, "WAZA_KF ");
    g_lcdmTaskData->buttonGlyphs[2] = lcdmFindArchiveEntry(archive, "WAZA_BA ");
    g_lcdmTaskData->buttonGlyphs[3] = lcdmFindArchiveEntry(archive, "WAZA_BB ");
    g_lcdmTaskData->buttonGlyphs[4] = lcdmFindArchiveEntry(archive, "WAZA_BX ");
    g_lcdmTaskData->buttonGlyphs[5] = lcdmFindArchiveEntry(archive, "WAZA_BY ");
    g_lcdmTaskData->buttonGlyphs[6] = lcdmFindArchiveEntry(archive, "WAZA_BL ");
    g_lcdmTaskData->buttonGlyphs[7] = lcdmFindArchiveEntry(archive, "WAZA_BR ");
    g_lcdmTaskData->buttonGlyphs[8] = lcdmFindArchiveEntry(archive, "WAZA_BP ");
    g_lcdmTaskData->glyphTable[0] = g_lcdmTaskData->buttonGlyphs[4];
    g_lcdmTaskData->glyphTable[1] = g_lcdmTaskData->buttonGlyphs[2];
    g_lcdmTaskData->glyphTable[2] = g_lcdmTaskData->buttonGlyphs[1];
    g_lcdmTaskData->glyphTable[3] = g_lcdmTaskData->buttonGlyphs[0];
    g_lcdmTaskData->glyphTable[4] = g_lcdmTaskData->buttonGlyphs[6];
    g_lcdmTaskData->glyphTable[5] = g_lcdmTaskData->buttonGlyphs[3];
    g_lcdmTaskData->glyphTable[6] = g_lcdmTaskData->buttonGlyphs[5];
    g_lcdmTaskData->glyphTable[7] = g_lcdmTaskData->buttonGlyphs[8];
    g_lcdmTaskData->buttonLookup[0] = 0;
    g_lcdmTaskData->buttonLookup[1] = 1;
    g_lcdmTaskData->buttonLookup[2] = 2;
    g_lcdmTaskData->buttonLookup[3] = 3;
    g_lcdmTaskData->buttonLookup[4] = 4;
    g_lcdmTaskData->buttonLookup[5] = 5;
    g_lcdmTaskData->buttonLookup[6] = 6;
    g_lcdmTaskData->buttonLookup[7] = 7;
    for (index = 0; index < 10; ++index) {
        lcdmSmallDigitResourceName[4] = lcdmLargeDigitResourceName[4] = index + 48;
        small[index] = lcdmFindArchiveEntry(archive, lcdmSmallDigitResourceName);
        large[index] = lcdmFindArchiveEntry(archive, lcdmLargeDigitResourceName);
    }
    ordinals[0] = lcdmFindArchiveEntry(archive, "ST_E    ");
    ordinals[1] = lcdmFindArchiveEntry(archive, "ND_E    ");
    ordinals[2] = lcdmFindArchiveEntry(archive, "RD_E    ");
    ordinals[3] = lcdmFindArchiveEntry(archive, "TH_E    ");
    for (index = 0; index < 10; ++index) {
        source = large[index] + 2;
        high = g_lcdmTaskData->largeDigitsHigh[index];
        low = g_lcdmTaskData->largeDigitsLow[index];
        for (row = 0; row < 22; ++row) {
            bits = (source[0] << 8) | source[1];
            value = (uint32_t)bits >> 4;
            *high++ = value >> 8;
            *high++ = value;
            value = (uint32_t)bits >> 6;
            *low++ = value >> 8;
            *low++ = value;
            source += 2;
        }
    }
    for (index = 0; index < 10; ++index) {
        source = small[index] + 2;
        high = g_lcdmTaskData->smallDigitsHigh[index];
        low = g_lcdmTaskData->smallDigitsLow[index];
        for (row = 0; row < 10; ++row) {
            bits = *source++ << 8;
            value = (uint32_t)bits >> 3;
            *high++ = value >> 8;
            *high++ = value;
            value = (uint32_t)bits >> 1;
            *low++ = value >> 8;
            *low++ = value;
        }
    }
    for (index = 0; index < 4; ++index) {
        source = ordinals[index] + 2;
        high = g_lcdmTaskData->ordinalSuffixes[index];
        for (row = 0; row < 10; ++row) {
            bits = *source++ << 8;
            value = (uint32_t)bits >> 7;
            *high++ = value >> 8;
            *high++ = value;
        }
    }
    memset(g_lcdmTaskData->largeDigitsHigh[0], 0, 44);
    memset(g_lcdmTaskData->smallDigitsHigh[0], 0, 20);
}

void LCDM_ReleaseArchive() {
    if (g_lcdmTaskData && g_lcdmTaskData->archive) {
        HLib_FreeTaskDataDefault(((TaskData *)(g_lcdmTaskData->archive)));
        g_lcdmTaskData->archive = nullptr;
    }
}

void LCDM_Callback(TaskData *task) {
    LcdmTaskData *work = g_lcdmTaskData;
#if defined(SHENMUE_S1_SHC)
    if (PAUS_GetMenuPauseState() || IsDiscTrayExitPending()) {
#else
    if (PAUS_GetMenuPauseState() || g_discTrayExitFrames > 0) {
#endif
        if (work->vibrationState > 0)
            work->vibrationState = -work->vibrationState;
    } else if (work->vibrationState < 0) {
        if (work->vibrationState < -10)
            work->vibrationState += 10;
        work->vibrationState = -work->vibrationState;
        if (work->vibrationState == 3)
            work->vibrationState = 2;
    }
    switch (work->vibrationState) {
    case 1:
        if (*work->vibrationCursor == 0xffU) {
            const uint8_t packet[4] = SHEN_ZERO;
            if (!StartVibration(1, packet))
                work->vibrationState = 0;
            break;
        }
        work->vibrationPacket[0] = work->vibrationPacket[2] = *work->vibrationCursor++;
        work->vibrationPacket[1] = work->vibrationPacket[3] = *work->vibrationCursor++;
        work->vibrationFrames = *work->vibrationCursor++;
        ++work->vibrationState;
        SHEN_ATTR(fallthrough);
    case 2:
        if (StartVibration(1, work->vibrationPacket)) {
            --work->vibrationFrames;
            if (work->vibrationFrames > 1)
                break;
        }
        ++work->vibrationState;
        break;
    case 3:
        if (--work->vibrationFrames <= 0)
            work->vibrationState = 1;
        break;
    default:
        if (work->vibrationState > 0) {
            work->vibrationState = 0;
        } else if (work->vibrationState > -10) {
            const uint8_t packet[4] = SHEN_ZERO;
            if (!StartVibration(1, packet))
                work->vibrationState -= 10;
        }
        break;
    }
    if (work->displayPending) {
        const uint32_t flags = pdLcdGetDirection(1) == PDD_LCD_DIRECTION_FLIP ? PDD_LCD_FLAG_HVFLIP : PDD_LCD_FLAG_NOFLIP;
        if (!pdVmsLcdWrite(1, work->pixels, flags))
            work->displayPending = 0;
    } else if (*kdGetDevice(1) == 0) {
        lcdmInit(0);
    }
}

int32_t LCDM_Init() {
    g_lcdmTaskData = nullptr;
    g_lcdmTask = HLib_EnqueueTaskWithParameter(LCDM_Callback, 2, 2, sizeof(LcdmTaskData));
    if (g_lcdmTask) {
        g_lcdmTaskData = ((LcdmTaskData *)(HLib_GetTaskDataForTask(g_lcdmTask)));
        LCDM_APICode();
        if (!g_lcdmTaskData->archive) {
            LCDM_ReleaseArchive();
            HLib_DestroyTask(g_lcdmTask);
            g_lcdmTaskData = nullptr;
            g_lcdmTask = nullptr;
        } else {
            lcdmInit(0);
            return 1;
        }
    }
    return 0;
}

void LCDM_Shutdown() {
    LCDM_ReleaseArchive();
    HLib_DestroyTask(g_lcdmTask);
    g_lcdmTaskData = nullptr;
    g_lcdmTask = nullptr;
}

void LCDM_SetVibrationPattern(uintptr_t pattern) {
    if (!g_lcdmTaskData)
        return;
    if (pattern < 0x10000U)
        g_lcdmTaskData->vibrationCursor = lcdmPackedBitmapTable[pattern];
    else
        g_lcdmTaskData->vibrationCursor = ((const uint8_t *)(pattern));
    g_lcdmTaskData->vibrationState = 1;
}

void lcdmInit(uintptr_t bitmap) {
    const uint8_t *source;
    uint8_t *destination;
    int32_t index;
    if (!g_lcdmTaskData)
        return;
    source = (bitmap < 0x10000U ? g_lcdmTaskData->packedEntries[bitmap] : ((const uint8_t *)(bitmap))) + 2;
    destination = g_lcdmTaskData->pixels;
    for (index = 0; index < 192; ++index, ++source) {
        int32_t bit;
        for (bit = 0; bit < 8; ++bit)
            *destination++ = (*source & (0x80U >> bit)) ? 8 : 0;
    }
    g_lcdmTaskData->displayPending = 1;
}

#if defined(SHENMUE_S1_SHC)
void LCDM_ClearFightText() {
    LcdmTaskData *const work = g_lcdmTaskData;
    if (work)
        lcdmInit(((uintptr_t)(work->startText)));
}
#endif

void LCDM_ShowFightEndText() {
    LcdmTaskData *const work = g_lcdmTaskData;
    if (work)
        lcdmInit(((uintptr_t)(work->endText)));
}

static void lcdmShiftScoreLeft(uint8_t *rows) {
    uint8_t *destination = rows;
    int32_t row;
    for (row = 23; row != 0; --row) {
        int32_t column;
        for (column = 0; column < 3; ++column, ++rows)
            *destination++ = ((uint8_t)((rows[0] << 3U) | ((rows[1] >> 5U) & 7U)));
        rows += 3;
        destination += 3;
    }
}

static void lcdmShiftScoreRight(uint8_t *rows) {
    uint8_t *destination;
    int32_t count;
    rows += 190;
    destination = rows + 1;
    count = 191;
    do {
        *destination-- = ((uint8_t)(((rows[-1] << 6U) & 0xc0U) | (*rows-- >> 2U)));
    } while (--count != 0);
}

void lcdmSetValues(int32_t round, int32_t defeatedEnemies) {
    uint8_t *rows;
    uint8_t *destination;
    const uint8_t *high;
    const uint8_t *low;
    int32_t row;
    if (!g_lcdmTaskData)
        return;
    rows = g_lcdmTaskData->scoreBitmapHeader + 2;
    memcpy(rows, g_lcdmTaskData->countText + 2, 192);
    if (round) {
        int32_t suffix;
        const int32_t ones = round % 10;
        const uint8_t *ordinal;
        int32_t tens;
        destination = rows + 15;
        tens = round / 10;
        high = ((const uint8_t *)(g_lcdmTaskData->smallDigitsHigh)) + (((uint32_t)(tens * 20)) & 0xffU);
        low = ((const uint8_t *)(g_lcdmTaskData->smallDigitsLow)) + (((uint32_t)(ones * 20)) & 0xffU);
        for (row = 0; row < 10; ++row) {
            *destination++ = *high++;
            *destination = *high++;
            *destination++ |= *low++;
            *destination |= *low++;
            destination += 4;
        }
        if (round >= 11 && round < 20) {
            suffix = 3;
        } else {
            switch (ones) {
            case 1:
                suffix = 0;
                break;
            case 2:
                suffix = 1;
                break;
            case 3:
                suffix = 2;
                break;
            default:
                suffix = 3;
                break;
            }
        }
        destination = rows + 28;
        ordinal = g_lcdmTaskData->ordinalSuffixes[suffix];
        for (row = 0; row < 8; ++row) {
            *destination++ |= *ordinal++;
            *destination |= *ordinal++;
            destination += 5;
        }
    } else {
        destination = rows + 34;
        for (row = 0; row < 7; ++row) {
            *destination++ = 0;
            *destination = 0;
            destination += 5;
        }
    }
    destination = rows + 6;
    high = ((const uint8_t *)(g_lcdmTaskData->largeDigitsHigh)) + ((int16_t)((defeatedEnemies / 10) * 44));
    low = ((const uint8_t *)(g_lcdmTaskData->largeDigitsLow)) + ((int16_t)((defeatedEnemies % 10) * 44));
    for (row = 0; row < 22; ++row) {
        *destination++ = *high++;
        *destination = *high++;
        *destination++ |= *low++;
        *destination |= *low++;
        destination += 4;
    }
    if (defeatedEnemies < 10)
        lcdmShiftScoreLeft(g_lcdmTaskData->scoreBitmapHeader + 2);
    if (!round)
        lcdmShiftScoreRight(g_lcdmTaskData->scoreBitmapHeader + 2);
    lcdmInit(((uintptr_t)(g_lcdmTaskData->scoreBitmapHeader)));
}

void lcdmDrawButtonGlyph(int32_t x, int32_t y, const uint8_t *glyph) {
    int32_t row;
    int32_t packedByte;
    int32_t remaining;
    int32_t bit;
    const int32_t width = *glyph++;
    const int32_t height = *glyph++;
    const int32_t packedBytes = ((width + 7) & ~7) / 8;
    uint8_t *destination = g_lcdmTaskData->pixels + 48 * y + x;
    for (row = height; row != 0; --row) {
        remaining = width;
        for (packedByte = packedBytes; packedByte != 0; --packedByte) {
            for (bit = 0; remaining && bit < 8; ++bit, --remaining)
                *destination++ = (*glyph & (0x80 >> bit)) ? 8 : 0;
            ++glyph;
        }
        destination += 48 - width;
    }
}

void lcdmRenderButtonGlyphs(const uint8_t *glyphList) {
    const uint8_t *glyphs[6];
    const uint8_t **glyph;
    const uint8_t *source;
    uint32_t *pixels;
    int32_t remaining;
    int32_t x;
    int32_t y;
    if (!g_lcdmTaskData)
        return;
    glyph = glyphs;
    source = glyphList + 1;
    for (remaining = ((int8_t)(glyphList[0])); remaining != 0; --remaining)
        *glyph++ = g_lcdmTaskData->glyphTable[*source++];
    pixels = ((uint32_t *)(g_lcdmTaskData->pixels));
    for (remaining = 384; remaining != 0; --remaining)
        *pixels++ = 0;
    glyph = glyphs;
    if (((int8_t)(glyphList[0])) < 5) {
        y = kLcdmTextRowY[1];
        x = kLcdmTextStartOffsets[((int8_t)(glyphList[0]))];
        for (remaining = ((int8_t)(glyphList[0])); remaining != 0; --remaining, x += 11)
            lcdmDrawButtonGlyph(x, y, *glyph++);
    } else {
        y = kLcdmTextRowY[2];
        x = kLcdmTextStartOffsets[3];
        for (remaining = 2; remaining != 0; --remaining, x += 11)
            lcdmDrawButtonGlyph(x, y, *glyph++);
        y += 15;
        x = kLcdmTextStartOffsets[((int8_t)(glyphList[0])) - 2];
        for (remaining = ((int8_t)(glyphList[0])) - 2; remaining != 0; --remaining, x += 11)
            lcdmDrawButtonGlyph(x, y, *glyph++);
    }
    g_lcdmTaskData->displayPending = 1;
}

void lcdmRenderButtonCommands(const int32_t *commands) {
    uint8_t glyphList[8];
    glyphList[0] = 0;
    while (*commands != 8) {
        const int32_t index = ((int8_t)(glyphList[0]));
        ++glyphList[0];
        glyphList[index + 1] = g_lcdmTaskData->buttonLookup[*commands++];
    }
    lcdmRenderButtonGlyphs(glyphList);
}

#endif



#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int32_t kLcdmTextStartOffsets[] = {0, 19, 13, 8, 2};
const int32_t kLcdmTextRowY[] = {0, 9, 1};
#endif
