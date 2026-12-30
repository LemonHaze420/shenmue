#include "s2/easy_option_data_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#define EASY_OPTION_SKIP_TEXT "スキップ時、字幕が表示されます。"

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/easy_option_data_dc_gamejam.inl"
const int easyOptionCaptionCount = 10;
#elif defined(SHENMUE_TARGET_S2_DC_JP_1001)
#include "s2/easy_option_data_dc_jp.inl"
const int easyOptionCaptionCount = 10;
#elif defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
#include "s2/easy_option_data_dc_us.inl"
const int easyOptionCaptionCount = 10;
const char easyOptionSkipText[] = EASY_OPTION_SKIP_TEXT;
#endif
#endif
