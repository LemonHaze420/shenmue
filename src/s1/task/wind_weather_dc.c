#include "shenmue_dc.h"
#include "s1/task/wind_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

Task *g_windTask = nullptr;
float g_windPulseTimer = 0.0f;
float g_fWINDIntensity = 0.0f;
int32_t g_WINDAngle = 0;

void WIND_Callback_1(TaskData *taskData) {
#if SHENMUE_IS_S1
    float random;
#endif
    if (g_windPulseTimer > 0.0f) {
        g_windPulseTimer -= 0.033333335f;
        if (g_windPulseTimer < 0.0f) {
#if SHENMUE_IS_S1
            random = RandomFloat();
            g_fWINDIntensity = 5.0f * random + 0.5f;
            random = RandomFloat();
            g_windPulseTimer = 1.0f * random + -1.5f;
#else
            g_fWINDIntensity = RandomFloat() * 5.0f + 0.5f;
            g_windPulseTimer = RandomFloat() - 1.5f;
#endif
        }
    } else {
        g_windPulseTimer += 0.033333335f;
        if (g_windPulseTimer > 0.0f) {
            g_fWINDIntensity = 0.5f;
#if SHENMUE_IS_S1
            random = RandomFloat();
            g_windPulseTimer = 4.0f * random + 1.0f;
#else
            g_windPulseTimer = RandomFloat() * 4.0f + 1.0f;
#endif
        }
    }
}

void WIND_Callback(TaskData *taskData) {
    g_windPulseTimer = 0.0f;
    g_fWINDIntensity = 0.0f;
    g_WINDAngle = 0;
    HLib_SetCurrentTaskMainCallback(WIND_Callback_1);
}

Task *WIND_InitializeWeatherTask() {
    g_windTask = HLib_EnqueueTaskWithoutParameter(WIND_Callback, 8, 2);
    return g_windTask;
}

#endif
