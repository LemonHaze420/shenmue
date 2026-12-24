#include "s1/task/effe_tables_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
#include "s1/task/effe_tables_retail_dc.h"
#endif

#if SHENMUE_IS_S1
WeatherTableDescriptor g_defaultWeatherTables[4] = SHEN_ZERO;
#endif

void EFFE_InitializeWeatherTables() {
    uint32_t index;
    for (index = 0; index < 4; ++index)
        g_defaultWeatherTables[index] = kDefaultWeatherTables[index];
}

#endif
