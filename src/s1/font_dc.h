#include "shenmue_dc.h"

#pragma once

#define SHENMUE_S1_FONT_HPP

#include "shenmue_dc.h"

#include <stddef.h>

#if SHENMUE_IS_DC && SHENMUE_IS_S1
extern void *g_pFont;

void AllocFONTs();

void LoadFont(const char *filename);
#else
#include <stdbool.h>
#include <stdint.h>

extern void *g_pFont;

void AllocFONTs();

void LoadFont(const char *filename);

uint16_t ConvertJisGlyphToKana(uint16_t token);
struct TrialFontStorage {
    void *kana;
    void *kanji;
    void *ryo;
    char kanjiName[16];
    char kanaName[16];
    char ryoName[16];
};

void LoadRyoFont(const char *filename);

void LoadKanaFont(const char *filename);
#endif
