#include "shenmue_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/task/weather_utils_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include "s1/task/effe_air_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/task/effe_weather_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/time_dc.h"
#include <mathf.h>
#include <string.h>

#if SHENMUE_IS_DEMO
int32_t g_shouldReadWeatherForDateTime = 0;
#endif

#if SHENMUE_IS_S1
typedef struct WeatherInstructionState {
    uint32_t flags;
} WeatherInstructionState;

void Weather_SetInstructionFlags(uint32_t flags) {
    ((WeatherInstructionState *)(&g_weatherInstructionFlags))->flags |= flags;
}

void Weather_ClearInstructionFlags(uint32_t flags) {
    ((WeatherInstructionState *)(&g_weatherInstructionFlags))->flags &= ~flags;
}

uint32_t Weather_GetInstructionFlags() {
    return (&g_weatherInstructionFlags)[0];
}
#else
void Weather_SetAirInstructionFlags(WeatherAirData *air, uint32_t flags) {
    if (air)
        air->instructionFlags |= flags;
}

void Weather_ClearAirInstructionFlags(WeatherAirData *air, uint32_t flags) {
    if (air)
        air->instructionFlags &= ~flags;
}

uint32_t Weather_GetAirInstructionFlags(WeatherAirData *air) {
    if (!air)
        return 0;
    return air->instructionFlags;
}
#endif

#endif
