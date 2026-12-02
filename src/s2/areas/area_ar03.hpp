#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
void AreaMain(unsigned int parameters);
void AreaCleanup(int night);
void AR03LoadAudio(int night);
void AR03WaveCallback(void *data);
void InitPati(void);
#else
#include "s2/area_event.hpp"

namespace shenmue::s2::areas {

void AreaAR03Init();
void AreaAR03Main(std::uint32_t startParameters);
void AreaAR03Cleanup(std::int32_t afternoon, std::uint32_t areaIndex);
extern const GameplayAreaDefinition areaAR03GameplayDefinition;

} // namespace shenmue::s2::areas

#endif
