#pragma once
#include "enhancements/misc_mods.hpp"
#if SHENMUE_MODS_ENABLED && SHENMUE_ENHANCEMENT_MISC_MODS_ENDING_HANDOFF
namespace shenmue::mods {
void ResetEndingHandoff();
bool AskNextGame();
}
#endif
