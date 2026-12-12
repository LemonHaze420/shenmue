#include "shenmue_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scrl_dc.h"
#include <string.h>

void SetFogMode(int32_t mode) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    if (mode == 1) {
        g_bFogEnabled = 1;
        HLib_QueueWeatherCallback(Fog_DoFogEffectsTask, nullptr);
    } else {
        g_bFogEnabled = 0;
        HLib_QueueWeatherCallback(TaskUtil_InitStaticSize, nullptr);
    }
#endif
}
