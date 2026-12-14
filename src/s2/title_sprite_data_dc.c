#include "s2/title_sprite_data_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/title_sprite_data_dc_gamejam.inl"
#else
#include "s2/title_sprite_data_dc_retail.inl"
#endif
#endif
