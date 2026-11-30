#pragma once
#include "shenmue.h"

#if SHENMUE_IS_PC && SHENMUE_IS_S2 && SHENMUE_ENHANCEMENT_S2_SITTING
#include "common/types.hpp"

namespace shenmue::s2 {
inline constexpr shen_name BUTTON_SITTING{SHEN_NAME(BTSI)};
struct Character;
void UpdateSitting(Character *player);
bool SittingHintActive();
bool IsSitting();
void ResetSitting();
}
#endif
