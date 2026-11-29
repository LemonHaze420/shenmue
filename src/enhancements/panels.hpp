#pragma once
#include "enhancements/misc_mods.hpp"
#if SHENMUE_MODS_ENABLED && (SHENMUE_ENHANCEMENT_MISC_MODS_CAMERA || SHENMUE_ENHANCEMENT_MISC_MODS_VMU)
namespace shenmue::mods {
void DrawPanels(nk_context &context);
bool PanelsUseMouse();
bool PanelsCaptureMouse();
}
#endif
