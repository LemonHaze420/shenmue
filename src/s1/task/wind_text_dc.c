#include "shenmue_dc.h"
#include "s1/task/wind_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/font_dc.h"
#if SHENMUE_IS_S1
#include "s1/cold_storage_dc.h"
#endif
#include <string.h>

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/task/scnt_dialogue_dc.h"
uint16_t ConvertJisGlyphToKana(uint16_t token);
#else
int32_t WIND_IsMultibyteLead(uint8_t value) {
    return value > 0xa0U && value != 0xffU ? 1 : 0;
}

uint32_t WIND_ConvertJisGlyph(uint32_t glyph) {
    if ((glyph & 0xffffU) < 0x100U)
        return glyph;
    glyph &= 0x7f7fU;
    if ((glyph >= 0x2330U && glyph <= 0x2339U) || (glyph >= 0x2341U && glyph <= 0x235aU) || (glyph >= 0x2361U && glyph <= 0x237aU))
        return glyph + 0xdd00U;
    if (glyph > 0x2520U && glyph < 0x2577U)
        return ((uint32_t)(((int32_t)(kWindJisKatakana[glyph - 0x2521U])))) | 0x8080U;
    {
        const WindKanaMapping *entry;
        for (entry = &kWindJisPunctuation[0]; entry != &kWindJisPunctuation[0] + sizeof(kWindJisPunctuation) / sizeof(kWindJisPunctuation[0]); ++entry) {
            if (glyph == (*entry).glyph)
                return ((uint32_t)(((int32_t)(((int16_t)((*entry).kana))))));
        }
    }
    return glyph | 0x8080U;
}
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
#if defined(SHENMUE_TARGET_S1_DC_US) || defined(SHENMUE_TARGET_S1_DC_EU) || defined(SHENMUE_TARGET_S1_DC_JP)
static const uint8_t kNotebookGlyphBits[8];
#else
static const uint8_t kNotebookGlyphBits[8] = {1, 2, 4, 8, 16, 32, 64, 128};
#endif
#endif

void WIND_RasterTextGlyph(
    SHEN_CONST WindFontStorage *font, uint16_t glyph, SHEN_BYTE *destination, int32_t pitch, uint16_t foreground, uint16_t background, uint16_t transparent) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
    uint16_t colours[4];
    uint8_t work[16][25];
    const uint8_t *source;
    SHEN_BYTE *row;
    int32_t bit;
    int32_t x;
    int32_t y;

    memset(work, 0, sizeof(work));
    colours[0] = transparent;
    colours[1] = background;
    colours[2] = foreground;
    colours[3] = foreground;
    source = WIND_GetGlyphSource(font, glyph);
    if (glyph >= 0x2100 && (glyph & 0x8080) != 0x8080) {
        const int32_t width = 24;
        for (bit = 0; bit < 360; ++bit) {
            if (source[bit >> 3] & kNotebookGlyphBits[bit & 7]) {
                int32_t top = bit / width;
                int32_t left = bit % width;
                int32_t filter;
                for (filter = 0; filter < 4; ++filter)
                    work[top + (filter >> 1)][left + (filter & 1)] |= kTextGlyphKernel[(filter >> 1) * 2 + (filter & 1)];
            }
        }
        row = destination + 15 * pitch;
        for (y = 0; y < 16; ++y) {
            uint16_t *target = (uint16_t *)row;
            for (x = 0; x < 25; ++x)
                target[x] = colours[work[y][x]];
            row -= pitch;
        }
    } else {
        for (bit = 0; bit < 240; ++bit) {
            if (source[bit >> 3] & kNotebookGlyphBits[bit & 7]) {
                int32_t top = bit >> 4;
                int32_t left = bit & 15;
                int32_t filter;
                for (filter = 0; filter < 4; ++filter)
                    work[top + (filter >> 1)][left + (filter & 1)] |= kTextGlyphKernel[(filter >> 1) * 2 + (filter & 1)];
            }
        }
        row = destination + 15 * pitch;
        for (y = 0; y < 16; ++y) {
            uint16_t *target = (uint16_t *)row;
            for (x = 0; x < 13; ++x)
                target[x] = colours[work[y][x]];
            row -= pitch;
        }
    }
#else
    const uint8_t *source;
    SHEN_BYTE *row;
    register bool kana;
    register int32_t sourceWidth;
    register int32_t bit;
    register int32_t y;
    uint8_t work[16][25] = SHEN_ZERO;
    uint16_t colours[4];
    colours[0] = transparent;
    colours[1] = background;
    colours[2] = foreground;
    colours[3] = foreground;
    source = WIND_GetGlyphSource(font, glyph);
    kana = glyph < 0x2100U || (glyph & 0x8080U) == 0x8080U;
    sourceWidth = kana ? 16 : 24;
    for (bit = 0; bit < (kana ? 240 : 360); ++bit) {
        int32_t row;
        int32_t column;
        int32_t filter;
        if (!(source[bit >> 3] & (1U << (bit & 7))))
            continue;
        row = bit / sourceWidth;
        column = bit % sourceWidth;
        for (filter = 0; filter < 4; ++filter)
            work[row + filter / 2][column + filter % 2] |= kTextGlyphKernel[filter];
    }
    row = destination + 15 * pitch;
    for (y = 0; y < 16; ++y) {
        int32_t x;
        uint16_t *target = ((uint16_t *)(row));
        for (x = 0; x < (kana ? 13 : 25); ++x)
            target[x] = colours[work[y][x]];
        row -= pitch;
    }
#endif
}

const uint8_t *WIND_GetGlyphSource(SHEN_CONST WindFontStorage *font, uint16_t glyph) {
#if SHENMUE_IS_S1
    const WindTaskData *const wind = ((const WindTaskData *)(HLib_GetTaskDataForTask(g_defaultTextWindowTask)));
    volatile uint32_t code = glyph;
    const int32_t high = ((int32_t)(glyph)) >> 8;
    int32_t index;
    if ((code & 0x8080U) == 0x8080U)
        return ((const uint8_t *)(font->kana)) + ((uint16_t)((uint8_t)(glyph))) * ((uint16_t)(30));
    if ((code & 0xff00U) == 0x100U)
        return ((const uint8_t *)(font->kana)) + ((uint16_t)((uint8_t)(glyph))) * ((uint16_t)(30));
    index = (((uint8_t)(high)) - 0x21) * 94 + ((uint8_t)(glyph)) - 0x21;
    if (wind->tailWord)
        return ((const uint8_t *)(font->kanji)) + index * 45;
    if (!strlen(((const WindFontStorage *)(g_pFont))->ryoName))
        return ((const uint8_t *)(font->kanji)) + index * 45;
    return ((const uint8_t *)(font->ryo)) + index * 45;
#else
    const WindFontStorage *currentFont;
    const void *bank;
    int32_t index;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    const WindTaskData *const wind = ((const WindTaskData *)(HLib_GetTaskDataForTask(control->windTask)));
    if ((glyph & 0x8080U) == 0x8080U || (glyph & 0xff00U) == 0x100U)
        return ((const uint8_t *)(font->kana)) + ((uint8_t)(glyph)) * 30;
    currentFont = ((const WindFontStorage *)(g_pFont));
    bank = wind->tailWord || !strlen(currentFont->ryoName) ? font->kanji : font->ryo;
    index = (((uint8_t)(glyph >> 8)) - 0x21) * 94 + ((uint8_t)(glyph)) - 0x21;
    return ((const uint8_t *)(bank)) + index * 45;
#endif
}

void WIND_ClearTextSurface(uint16_t *destination, int32_t width, int32_t height, uint16_t colour) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    uint16_t *output = destination;
#endif
    while (height-- != 0) {
        int32_t column;
        for (column = 0; column < width; ++column)
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
            *output++ = colour;
#else
            *destination++ = colour;
#endif
    }
}

#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_EU) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
int32_t WIND_CountTextGlyphs(const char *text) {
    const uint8_t *cursor = (const uint8_t *)text;
    int32_t count = 0;
    while (*cursor) {
        if (IsEucJpLeadByte(*cursor++))
            ++cursor;
        ++count;
    }
    return count;
}
#endif

int32_t WIND_CreateTextSurface(register Task *task, register const char *text, int32_t width, uint16_t foreground, WindTextBackground background, int32_t encoding, int32_t centered) {
    const WindFontStorage *font;
    ShenmueSurfaceBuffer *surface;
    uint16_t *pixels;
    SHEN_BYTE *destination;
#if SHENMUE_IS_S1
    int32_t textWidth;
#endif
    const uint8_t *cursor;
#if SHENMUE_IS_S1
    if (!task)
        task = g_defaultTextWindowTask;
#endif
    HLib_GetTaskDataForTask(task);
    font = ((const WindFontStorage *)(g_pFont));
#if SHENMUE_IS_S1
    if (!text)
        textWidth = 0;
    else if (encoding)
        textWidth = ((int32_t)(strlen(text))) * 13 - 1;
    else
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_EU) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
        textWidth = WIND_CountTextGlyphs(text) * 14 - 2;
#else
        textWidth = ((int32_t)(strlen(text))) * 14 - 2;
#endif
    if (!textWidth || textWidth > width)
        return -1;
#else
    {
const int32_t length = ((int32_t)(strlen(text)));
    const int32_t textWidth = encoding ? length * 13 - 1 : (length / 2) * 14 - 2;
#endif
    surface = SurfaceAllocation(width, 16, 0, 2);
#if SHENMUE_IS_S1
    if (!surface)
        return -1;
#endif
    pixels = SurfaceLock(surface);
    WIND_ClearTextSurface(pixels, width, 16, 0);
    destination = ((SHEN_BYTE *)(pixels));
    if (centered)
        destination += ((width - textWidth) / 2) * 2;
    cursor = ((const uint8_t *)(text));
    while (*cursor) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        if (IsEucJpLeadByte(*cursor)) {
            uint32_t token = *cursor++ << 8;
            token |= *cursor++;
#else
        if (WIND_IsMultibyteLead(*cursor)) {
            const uint32_t token = (((uint32_t)(cursor[0])) << 8) | cursor[1];
            cursor += 2;
#endif
            if (encoding) {
                WIND_RasterTextGlyph(font, ((uint16_t)(token & 0x7f7fU)), destination, width * 2, foreground, background, 0);
                destination += 52;
            } else {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
                uint16_t glyph = ConvertJisGlyphToKana((uint16_t)token);
                if (glyph < 0x100)
#else
                uint32_t glyph = WIND_ConvertJisGlyph(token);
                if ((glyph & 0xffffU) < 0x100U)
#endif
                    glyph |= 0x100U;
                WIND_RasterTextGlyph(font, ((uint16_t)(glyph)), destination, width * 2, foreground, background, 0);
                destination += 28;
            }
        } else {
            WIND_RasterTextGlyph(font, ((uint16_t)(*cursor++ | 0x100U)), destination, width * 2, foreground, background, 0);
            destination += 28;
        }
    }
    SurfaceUnlock(surface);
    return SurfaceDetachTexture(surface);

#if SHENMUE_IS_DEMO
}
#endif
}

int32_t WIND_CreateCenteredTextSurface(Task *task, const char *text, int32_t width, uint16_t foreground, WindTextBackground background, int32_t encoding) {
    return WIND_CreateTextSurface(task, text, width, foreground, background, encoding, 1);
}

#if defined(SHENMUE_S1_SHC)
int32_t WIND_CreateLeftAlignedTextSurface(Task *task, const char *text, int32_t width, uint16_t foreground, WindTextBackground background, int32_t encoding) {
    return WIND_CreateTextSurface(task, text, width, foreground, background, encoding, 0);
}
#endif

int32_t WIND_CreateVerticalTextSurface(Task *task, const char *text, int32_t height, uint16_t foreground, WindTextBackground background) {
    const WindFontStorage *font;
    ShenmueSurfaceBuffer *surface;
    uint16_t *pixels;
    SHEN_BYTE *destination;
    int32_t count;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    int32_t textHeight;
#endif
    const uint8_t *cursor;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    register int32_t index;
#else
    int32_t index;
#endif
#if SHENMUE_IS_S1
    if (!task)
        task = g_defaultTextWindowTask;
#endif
    HLib_GetTaskDataForTask(task);
    font = ((const WindFontStorage *)(g_pFont));
    count = 0;
#if SHENMUE_IS_S1
    if (text) {
#endif
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        for (index = 0; text[index]; ++count) {
            if (IsEucJpLeadByte((uint8_t)text[index]))
                index += 2;
            else
                ++index;
        }
#else
        for (index = 0; text[index]; ++count)
            index += WIND_IsMultibyteLead(((uint8_t)(text[index]))) ? 2 : 1;
#endif
#if SHENMUE_IS_S1
    }
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    textHeight = count * 16 - 1;
    if (!textHeight || textHeight > height)
#else
    if (!(count * 16 - 1) || count * 16 - 1 > height)
#endif
        return -1;
#endif
    surface = SurfaceAllocation(32, height, 0, 2);
#if SHENMUE_IS_S1
    if (!surface)
        return -1;
#endif
    pixels = SurfaceLock(surface);
    WIND_ClearTextSurface(pixels, 32, height, 0);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    destination = ((SHEN_BYTE *)(pixels)) + ((height - textHeight) / 2) * 64 + count * 1024;
#else
    destination = ((SHEN_BYTE *)(pixels)) + ((height - (count * 16 - 1)) / 2) * 64 + count * 1024;
#endif
    cursor = ((const uint8_t *)(text));
    while (*cursor) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        destination -= 1024;

        if (IsEucJpLeadByte(*cursor)) {
            uint16_t glyph = *cursor++ << 8;
            glyph |= *cursor++;
            glyph &= 0x7f7f;
            WIND_RasterTextGlyph(font, glyph, destination, 64, foreground, background, 0);
        } else {
            uint16_t glyph = ((uint16_t)(*cursor++ | 0x100U));
            WIND_RasterTextGlyph(font, glyph, destination, 64, foreground, background, 0);
        }
#else
        uint16_t glyph;
        destination -= 1024;

        if (WIND_IsMultibyteLead(*cursor)) {
            glyph = ((uint16_t)(((((uint16_t)(cursor[0])) << 8) | cursor[1]) & 0x7f7fU));
            cursor += 2;
        } else {
            glyph = ((uint16_t)(*cursor++ | 0x100U));
        }
        WIND_RasterTextGlyph(font, glyph, destination, 64, foreground, background, 0);
#endif
    }
    SurfaceUnlock(surface);
    return SurfaceDetachTexture(surface);
}

#if defined(SHENMUE_S1_SHC) && (SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_JP))
#include "s1/task/wind_notebook_text_dc.inc"
#endif

#endif

const uint8_t kTextGlyphKernel[4] = {2, 1, 1, 1};

const int16_t kWindJisKatakana[86] = {167, 177, 168, 178, 169, 179, 170, 180, 171, 181, 182, 129, 183, 130, 184, 131, 185, 132, 186, 133, 187,
    134, 188, 135, 189, 136, 190, 137, 191, 138, 192, 139, 193, 140, 175, 194, 141, 195, 142, 196, 143, 197, 198, 199, 200, 201, 202, 144, 145, 203, 146, 147,
    204, 148, 149, 205, 150, 151, 206, 152, 153, 207, 208, 209, 210, 211, 172, 212, 173, 213, 174, 214, 215, 216, 217, 218, 219, 9582, 220, 9584, 9585, 166,
    221, 154, 155, 156};

const WindKanaMapping kWindJisPunctuation[43] = {{0x2121, 0x0020}, {0x212a, 0x0021}, {0x2148, 0x0022}, {0x2149, 0x0022}, {0x2174, 0x0023},
    {0x2170, 0x0024}, {0x2173, 0x0025}, {0x2175, 0x0026}, {0x2147, 0x0027}, {0x214a, 0x0028}, {0x214b, 0x0029}, {0x2176, 0x002a}, {0x215c, 0x002b},
    {0x2124, 0x002c}, {0x215d, 0x002d}, {0x213d, 0x002d}, {0x2125, 0x002e}, {0x213f, 0x002f}, {0x2127, 0x003a}, {0x2128, 0x003b}, {0x2163, 0x003c},
    {0x2161, 0x003d}, {0x2164, 0x003e}, {0x2129, 0x003f}, {0x2177, 0x0040}, {0x214e, 0x005b}, {0x216f, 0x005c}, {0x214f, 0x005d}, {0x2130, 0x005e},
    {0x2132, 0x005f}, {0x2146, 0x0060}, {0x2150, 0x007b}, {0x2143, 0x007c}, {0x2151, 0x007d}, {0x2131, 0x007e}, {0x2123, 0x00a1}, {0x2156, 0x00a2},
    {0x2157, 0x00a3}, {0x2122, 0x00a4}, {0x2126, 0x00a5}, {0x213c, 0x00b0}, {0x212b, 0x00de}, {0x212c, 0x00df}};
