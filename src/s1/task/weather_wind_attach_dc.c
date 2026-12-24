#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/task/weather_utils_dc.h"
#include "s1/dlst_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include <string.h>

void EFFE_AttachWindData(void *wind) {
    ActiveWeatherNode *node;
    for (node = g_activeWeatherNodes; node; node = DLST_GetNext(node))
        AttachWind(DLST_GetValue(node), ((WeatherWindData *)(wind)));
}

void EFFE_DetachWeatherWind(WeatherFixc *weather, WeatherWindData *wind) {
    void *node = DLST_FindValue(weather->windLinks, wind);
    if (node) {
        if (weather->windLinks == node)
            weather->windLinks = DLST_GetNext(node);
        DLST_Unlink(node);
        DLST_Destroy(node);
    }
}

#if SHENMUE_IS_S1
WeatherWindData *EFFE_AllocateWind() {
    WeatherWindData *const wind = ((WeatherWindData *)(HLib_AllocHeapMemBlock(0x3c, SHEN_NAME_VALUE(WEATHER_WIND))));
    if (!wind)
        return nullptr;
    EFFE_ClearWords(((int32_t *)(wind)), &wind->gustFramesRemaining);
    WIND_SetStrengthDivisor(wind, 55.651398f);
    return wind;
}
#endif

#endif
