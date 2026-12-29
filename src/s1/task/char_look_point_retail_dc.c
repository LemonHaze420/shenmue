#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <mathf.h>

void MOTI_NormalizeHeadLookCommand(MotionInformationWork *motion) {
    const int16_t command = ((int16_t)(motion->headLookAngleCommand));
    int32_t kind;
    int16_t normalized;
    if (!(command & 0x8000)) {
        if (command >= 0x500 && command < 0x900)
            normalized = (int16_t)0x8068;
        else if (command >= 0x900)
            normalized = (int16_t)0x8066;
        else
            normalized = (int16_t)0x806a;
    } else {
        kind = command & 0x7fff;
#if MATCHING
        (void)&kind;
#endif
        if (kind < 101 || kind > 106) {
            const int32_t folded = ((int16_t)(command & 0x7fff));
            if (folded <= 4)
                normalized = (int16_t)0x8066;
            else if (folded <= 10)
                normalized = (int16_t)0x8068;
            else
                normalized = (int16_t)0x806a;
        } else {
            normalized = command;
            if ((command & 0x7fff) == 100)
                normalized = (int16_t)0x8068;
        }
    }
    if (motion->motionControlLock)
        normalized = (int16_t)0x8066;
    motion->headLookAngleCommand = normalized;
}

void MOTI_ResetHeadLookTransition(MotionInformationWork *motion) {
    motion->motionFlags |= 0x4000U;
    motion->rootAngleFlags &= ~0x40U;
    motion->headLookAngleBase = motion->headLookCurrentYaw;
    motion->lookAtMode = motion->lookAtState;
    motion->currentTurnAngle = ((int16_t)(motion->lookAtFlags));
#if defined(SHENMUE_S1_SHC)
    motion->u.headLookBlendState.acceleration = 0;
    motion->u1.headLookHoldState.acceleration = 0;
    motion->turnCurveState.acceleration = 0;
    motion->headLookPreviousTimer = 0;
    motion->lookAtModeBackup = 0;
    motion->turnCurveState.velocity = 0;
    motion->u.headLookBlendState.decelerationOrigin = 0;
    motion->u1.headLookHoldState.decelerationOrigin = 0;
    motion->turnCurveState.decelerationOrigin = 0;
#else
    motion->u.headLookBlendState[0] = 0;
    motion->u1.headLookHoldState[0] = 0;
    motion->turnCurveState[1] = 0;
    motion->headLookPreviousTimer = 0;
    motion->lookAtModeBackup = 0;
    motion->turnCurveState[0] = 0;
    motion->u.headLookBlendState[1] = 0;
    motion->u1.headLookHoldState[1] = 0;
    motion->turnCurveState[2] = 0;
#endif
    motion->rootAngleFlags &= ~0x200U;
    motion->rootAngleFlags &= ~0x400U;
    motion->rootAngleFlags &= ~0x8000U;
    motion->rootAngleFlags &= ~0x40000U;
    motion->rootAngleFlags &= ~0x80000U;
    motion->rootAngleFlags &= ~0x100000U;
    motion->rootAngleFlags &= ~1U;
    motion->rootAngleFlags &= ~2U;
    motion->rootAngleFlags &= ~0x2000U;
}

void MOTI_SetHeadLookMode(MotionInformationWork *motion, int32_t mode) {
    switch (mode) {
    case 1:
        motion->motionFlags |= 0x400000U;
        motion->motionFlags &= ~0x800000U;
        motion->rootAngleFlags &= ~0x20000U;
        break;
    case 2:
        motion->motionFlags |= 0x800000U;
        motion->motionFlags |= 0x400000U;
        motion->rootAngleFlags &= ~0x20000U;
        break;
    case 3:
        motion->motionFlags |= 0x800000U;
        motion->motionFlags |= 0x400000U;
        motion->rootAngleFlags |= 0x20000U;
        break;
    default:
        motion->motionFlags &= ~0x800000U;
        motion->motionFlags &= ~0x400000U;
        motion->rootAngleFlags &= ~0x20000U;
        break;
    }
}

#endif
