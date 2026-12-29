#include "s1/task/weather_utils_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/effe_owner_dc.h"
#include "s1/task/time_dc.h"

#if !defined(SHENMUE_S1_SHC)
int32_t g_isWeatherSystemAvailable = 0;
#endif

void Weather_SetSystemAvailable(int32_t available) {
    g_isWeatherSystemAvailable = available;
}

int32_t Weather_GetSystemAvailable() {
    return g_isWeatherSystemAvailable;
}

#endif
