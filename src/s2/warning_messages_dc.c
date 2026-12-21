#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/warning_messages_dc_gamejam.inl"
#elif defined(SHENMUE_TARGET_S2_DC_JP_1001)
#include "s2/warning_messages_dc_jp.inl"
#elif defined(SHENMUE_TARGET_S2_DC_US)
#include "s2/warning_messages_dc_us.inl"
#elif defined(SHENMUE_TARGET_S2_DC_EU)
#include "s2/warning_messages_dc_eu.inl"
#endif
#endif
