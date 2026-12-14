#include "s2/moves_scroll_data_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/moves_scroll_data_dc_gamejam.inl"
#elif defined(SHENMUE_TARGET_S2_DC_JP_1001)
#include "s2/moves_scroll_data_dc_jp.inl"
#endif
#endif
