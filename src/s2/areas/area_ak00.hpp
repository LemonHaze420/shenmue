#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
void AreaMain(unsigned int parameters);
void AreaCleanup(int afternoon);
void AK00LoadAudio(int afternoon);
void UpdateAK00Wave(void);
void SetBikeEnabledForStoryFlag(void);
void InitPati(void);
#else
#include "s2/area_event.hpp"

namespace shenmue::s2::areas {

void AreaAK00Init();
void AreaAK00Main(std::uint32_t startParameters);
void AreaAK00Cleanup(std::int32_t afternoon, std::uint32_t areaIndex);
extern const GameplayAreaDefinition areaAK00GameplayDefinition;

} // namespace shenmue::s2::areas

#endif
