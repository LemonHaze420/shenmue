#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_WEATHER_PACKETS_HPP)
#define SHENMUE_PLATFORM_DC_WEATHER_PACKETS_HPP
#include "platform/dc/model_packets_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

extern uint32_t g_weatherClipScratch[7];
void ExecuteWeatherPacketStream(const uint32_t *packets, uint32_t unclipped);

#endif

#endif
