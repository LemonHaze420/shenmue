#include "shenmue_dc.h"
#include "s1/motion_head_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/motion_manager_dc.h"
#include <mathf.h>

uint32_t MOTN_ProcessHeadStopFlag(MotionInformationWork *motion, int32_t type, int32_t action) {
    uint32_t mask;
    switch (type) {
    case 0:
        mask = 0x2000U;
        break;
    case 1:
        mask = 1U;
        break;
    case 2:
        mask = 2U;
        break;
    default:
        return 0;
    }
    if (!action)
        motion->rootAngleFlags &= ~mask;
    else if (action == 1)
        motion->rootAngleFlags |= mask;
    else
        return motion->rootAngleFlags & mask;
    return 0;
}

uint32_t MOTN_ProcessHeadAccelerationFlag(MotionInformationWork *motion, int32_t type, int32_t action) {
    uint32_t mask;
    switch (type) {
    case 0:
        mask = 0x8000U;
        break;
    case 1:
        mask = 0x200U;
        break;
    case 2:
        mask = 0x400U;
        break;
    default:
        return 0;
    }
    if (!action)
        motion->rootAngleFlags &= ~mask;
    else if (action == 1)
        motion->rootAngleFlags |= mask;
    else
        return motion->rootAngleFlags & mask;
    return 0;
}

uint32_t MOTN_ProcessHeadDecelerationFlag(MotionInformationWork *motion, int32_t type, int32_t action) {
    uint32_t mask;
    switch (type) {
    case 0:
        mask = 0x100000U;
        break;
    case 1:
        mask = 0x40000U;
        break;
    case 2:
        mask = 0x80000U;
        break;
    default:
        return 0;
    }
    if (!action)
        motion->rootAngleFlags &= ~mask;
    else if (action == 1)
        motion->rootAngleFlags |= mask;
    else
        return motion->rootAngleFlags & mask;
    return 0;
}

#endif
