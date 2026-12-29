#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/time_dc.h"

const uint8_t kDaysInMonth[13] = {31, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

float g_newCycleTime = 0.0f;
float g_timeMultiplier = 0.0f;
float g_cycleTimeMultiplier = 0.0f;

#endif
