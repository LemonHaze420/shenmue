#include "shenmue_dc.h"

#define ENUM_VALUE(type, name) name
#include "s1/task/scen/sleep_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/tmex_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/disp_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/boot_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/calendar_dc.h"
#include <string.h>

void InitFlags() {
    InitializeHomeSleepSchedule();
    SCEN_ResetTimedTransitions();
}

#endif
