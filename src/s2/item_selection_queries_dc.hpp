#pragma once

#include "s2/ui_state_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

namespace shenmue { namespace s2 {

std::int32_t IsAnyItemSelectActive();
std::int32_t CloseItemLookInputSlot(std::int32_t force);

} } // namespace shenmue::s2

#endif
