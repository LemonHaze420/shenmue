#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/common/et_maze.h"
void AreaMain(unsigned int startParameters);
void AreaCleanup(int afternoon);
#else

#include "s2/area_event.hpp"
#include <cstdint>

namespace shenmue::s2::areas {

inline constexpr shen_name KMZ2_NEXT_MAP{SHEN_NAME(KRK4)};
void AreaKMZ2Init();
void AreaKMZ2Main(std::uint32_t startParameters);
void AreaKMZ2Cleanup(std::int32_t afternoon, std::uint32_t areaIndex);
extern const GameplayAreaDefinition areaKMZ2GameplayDefinition;

} // namespace shenmue::s2::areas

#endif
