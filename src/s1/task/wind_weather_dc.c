#include "shenmue_dc.h"
#include "s1/task/wind_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

Task *g_windTask = nullptr;
float g_windPulseTimer = 0.0f;
float g_fWINDIntensity = 0.0f;
int32_t g_WINDAngle = 0;
#endif
