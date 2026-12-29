static const uint8_t kNotebookGlyphBits[8] = {1, 2, 4, 8, 16, 32, 64, 128};

void Notebook_RasterGlyph(
    SHEN_CONST WindFontStorage *font, uint16_t glyph, SHEN_BYTE *destination, int32_t pitch, uint16_t foreground, uint16_t background, uint16_t transparent) {
    uint8_t work[16][25];
    uint16_t colours[4];
    const uint8_t *source;
    SHEN_BYTE *row;
    int32_t bit;
    int32_t x;
    int32_t y;
#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
    const int32_t wide = GetLoadedSubtitleLanguage_Wrapper();
#elif defined(SHENMUE_TARGET_S1_DC_JP)
    enum { wide = 1 };
#else
    enum { wide = 0 };
#endif
    for (y = 0; y < 16; ++y) {
        for (x = 0; x < 25; ++x)
            work[y][x] = 0;
    }
    colours[0] = transparent;
    colours[1] = background;
    colours[2] = foreground;
    colours[3] = foreground;
#if defined(SHENMUE_TARGET_S1_DC_JP)
    source = WIND_GetGlyphSource(font, glyph);
    if (glyph < 0x2100U || (glyph & 0x8080U) == 0x8080U)
        return;
#elif defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
    if (wide)
        source = (const uint8_t *)font->japaneseRyo + (((glyph >> 8) - 0x21) * 94 + (uint8_t)glyph - 0x21) * 45;
    else
        source = (const uint8_t *)font->ryo + (uint8_t)glyph * 30;
#else
    source = (const uint8_t *)(font->ryo ? font->ryo : font->kana) + (uint8_t)glyph * 30;
#endif
    for (bit = 0; bit < (wide ? 360 : 240); ++bit) {
        int32_t filter;
        if (source[bit >> 3] & kNotebookGlyphBits[bit & 7]) {
            int32_t top = wide ? bit / 24 : bit >> 4;
            int32_t left = wide ? bit % 24 : bit & 15;
            for (filter = 0; filter < 4; ++filter)
                work[top + (filter >> 1)][left + (filter & 1)] |= kTextGlyphKernel[(filter >> 1) * 2 + (filter & 1)];
        }
    }
    row = destination + 15 * pitch;
    for (y = 0; y < 16; ++y) {
        uint16_t *target = (uint16_t *)row;
        for (x = 0; x < (wide ? 25 : 13); ++x)
            target[x] = colours[work[y][x]];
        row -= pitch;
    }
}

#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
void Notebook_DrawTextLine(SHEN_BYTE *destination, const char *text, int16_t width, uint16_t colour, int32_t language) {
#else
void Notebook_DrawTextLine(SHEN_BYTE *destination, const char *text, int16_t width, uint16_t colour) {
#endif
    SHEN_CONST WindFontStorage *font;
    register const uint8_t *cursor;
    HLib_GetTaskDataForTask(g_defaultTextWindowTask);
    font = (SHEN_CONST WindFontStorage *)g_pFont;
    cursor = (const uint8_t *)text;
    while (*cursor) {
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
        if (IsEucJpLeadByte(*cursor)) {
            uint16_t glyph = (cursor[0] << 8) | cursor[1];
            cursor += 2;
#if defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
            if (!language) {
                glyph = ConvertJisGlyphToKana(glyph);
                if (glyph < 0x100U)
                    glyph |= 0x100U;
                Notebook_RasterGlyph(font, glyph, destination, (int32_t)width * 2, colour, 0, 0);
                destination += 28;
            } else
#endif
            {
                Notebook_RasterGlyph(font, glyph & 0x7f7fU, destination, (int32_t)width * 2, colour, 0, 0);
                destination += 52;
            }
        } else
#endif
        {
#if defined(SHENMUE_TARGET_S1_DC_JP)
            WIND_RasterTextGlyph(font, *cursor++ | 0x100U, destination, (int32_t)width * 2, colour, 0, 0);
#else
            Notebook_RasterGlyph(font, *cursor++ | 0x100U, destination, (int32_t)width * 2, colour, 0, 0);
#endif
            destination += 28;
        }
    }
}
