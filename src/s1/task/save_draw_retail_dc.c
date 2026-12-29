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
