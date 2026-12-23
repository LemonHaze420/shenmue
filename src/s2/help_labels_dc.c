#include "s2/help_data_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
const HelpLocationLabel helpLocationLabels[] = {
#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
#include "s2/help_labels_dc_jp.inl"
#elif defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
#include "s2/help_labels_dc_us.inl"
#else
#include "s2/help_labels_dc_gamejam.inl"
#endif
};
#endif
