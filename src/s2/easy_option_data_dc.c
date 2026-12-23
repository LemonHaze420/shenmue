#include "s2/easy_option_data_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#define EASY_OPTION_SKIP_TEXT "\245\271\245\255\245\303\245\327\273\376\241\242\273\372\313\353\244\254\311\275\274\250\244\265" \
    "\244\354\244\336\244\271\241\243"

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/easy_option_data_dc_gamejam.inl"
#elif defined(SHENMUE_TARGET_S2_DC_JP_1001)
#include "s2/easy_option_data_dc_jp.inl"
#elif defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
#include "s2/easy_option_data_dc_us.inl"
#if SHENMUE_S2_GCC295
const char easyOptionSkipText[] __attribute__((section(".rodata.skip"))) = EASY_OPTION_SKIP_TEXT;
#else
const char easyOptionSkipText[] = EASY_OPTION_SKIP_TEXT;
#endif
#endif
#endif
