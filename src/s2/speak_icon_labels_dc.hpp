#pragma once

#include "s2/speak_icon_setup_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

namespace shenmue { namespace s2 {

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#include "s2/speak_icon_labels_dc_gamejam.inl"
#elif SHENMUE_TARGET_S2_DC_JP_1001
#include "s2/speak_icon_labels_dc_jp.inl"
#elif SHENMUE_TARGET_S2_DC_US
#include "s2/speak_icon_labels_dc_us.inl"
#else
#include "s2/speak_icon_labels_dc_eu.inl"
#endif

} } // namespace shenmue::s2

#endif
