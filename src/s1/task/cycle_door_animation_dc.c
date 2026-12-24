#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/cycle_chair_retail_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/cycle_file_retail_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

void FreeIfDoorOpeningAnim_MobjCycle(MobjCycle *cycle) {
    if (cycle->mot) {
        if (cycle->mot->secondaryAnimId == 0x60b)
            MOTN_ClearSecondaryMotion(cycle->mot);
        if (cycle->mot->mobjCallback == ((void *)(cyclUmbrellaHandCallback)))
            cycle->mot->mobjCallback = nullptr;
        if (cycle->mot->mobjCallbackUser == cycle)
            cycle->mot->mobjCallbackUser = nullptr;
    }
    cycle->motnSteeringActive = 0;
    RecomputeSteeringExtents(cycle);
}

#endif
