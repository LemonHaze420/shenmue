#include "shenmue_dc.h"
#include "s1/task/wexe_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_weather_dc.h"
#include <string.h>
#include <mathf.h>

#if SHENMUE_IS_DEMO
WeatherDataEntry *g_cloudGameData = nullptr;
WeatherDataEntry *g_fcasGameData = nullptr;
WeatherDataEntry *g_activeRainEntry = nullptr;
WeatherDataEntry *g_activeSnowEntry = nullptr;
WeatherDataEntry *g_activeWindEntry = nullptr;
WeatherNodeData *g_weatherNodeHead = nullptr;
int32_t g_effePauseState = 0;
#endif

float WEXE_GetCloudIntensity() {
#if SHENMUE_IS_S1
    return Weather_GetInterpolationValue(g_cloudGameData);
#else
    return g_cloudGameData->intensity;
#endif
}

void EFFE_SetRainCallbacksEnabled(WeatherNodeData *node, int32_t enabled) {
    if (node != (WeatherNodeData *)0x0) {
        if (enabled != 0) {
            (node->rain).flags = (node->rain).flags & 0xefffffff;
        }
        else {
            (node->rain).flags = (node->rain).flags | 0x10000000;
        }
    }
}

void EFFE_SetSnowCallbacksEnabled(WeatherNodeData *node, int32_t enabled) {
    if (node)
        node->snow.flags = enabled ? node->snow.flags & ~kWeatherCallbacksSuppressed : node->snow.flags | kWeatherCallbacksSuppressed;
}

void EFFE_SetRippleCallbacksEnabled(WeatherNodeData *node, int32_t enabled) {
    if (node)
        node->ripple.flags = enabled ? node->ripple.flags & ~kWeatherCallbacksSuppressed : node->ripple.flags | kWeatherCallbacksSuppressed;
}

void EFFE_SetPaused(int32_t paused) {
    WeatherNodeData *node;
    g_effePauseState = paused ? 1 : 0;
    for (node = g_weatherNodeHead; node; node = node->next) {
        const int32_t enabled = paused ? 0 : 1;
        EFFE_SetRainCallbacksEnabled(node, enabled);
        EFFE_SetSnowCallbacksEnabled(node, enabled);
        EFFE_SetRippleCallbacksEnabled(node, enabled);
    }
}

#if SHENMUE_IS_S1

void EFFE_UpdateWeatherDrawBits(int32_t enabled) {
    WeatherNodeData *node;
    for (node = g_weatherNodeHead; node; node = node->next) {
        node->rain.flags = enabled ? node->rain.flags | 0x80000000U : node->rain.flags & 0x7fffffffU;
        node->snow.flags = enabled ? node->snow.flags | 0x80000000U : node->snow.flags & 0x7fffffffU;
        node->ripple.flags = enabled ? node->ripple.flags | 0x80000000U : node->ripple.flags & 0x7fffffffU;
    }
}
#endif

#endif
