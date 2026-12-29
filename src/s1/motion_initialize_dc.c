#include "shenmue_dc.h"
#include "s1/motion_dc.h"
#include "common/math_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_DEMO
typedef MotionInformationPrefix MotionInformationState;
typedef int32_t MotionCompletionFlag;
#else
typedef MotionInformationWork MotionInformationState;
typedef uint32_t MotionCompletionFlag;
#endif

void MOTI_ClearFlags(MotionInformationState *motion, uint32_t flags) {
    motion->motionFlags &= ~flags;
}

void MOTI_SetInterpolationAmount(MotionInformationState *motion, float amount) {
    motion->interpolationAmount = amount;
}

float MOTI_GetInterpolationAmount(MotionInformationState *motion) {
    return motion->interpolationAmount;
}

void MOTI_SetPlaybackRate(MotionInformationState *motion, float playbackRate) {
    motion->playbackRate = playbackRate;
}

int32_t MOTI_GetAnimationProperties(MotionInformationState *motion, uint8_t *properties) {
    const int32_t animationId = MOTN_GetSignedCurrentAnimationId(motion);
    return MOTN_GetAnimationProperties(((uint16_t)(animationId)), properties);
}

#if SHENMUE_IS_DEMO
void MOTI_SetPendingAnimation(MotionInformationState *motion, uint16_t animationId) {
    motion->pendingAnimationId = animationId;
#else
void MOTI_SetPendingAnimation(MotionInformationState *motion, int32_t animationId) {
    motion->pendingAnimId = (uint16_t)animationId;
#endif
    motion->motionFlags &= ~2U;
}

#if SHENMUE_IS_S1
int32_t MOTI_GetCurrentAnimationId(MotionInformationState *motion) {
#else
uint16_t MOTI_GetCurrentAnimationId(MotionInformationState *motion) {
#endif
#if SHENMUE_IS_DEMO
    return motion->currentAnimationId;
#else
    return motion->currentAnimId;
#endif
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
int32_t MOTI_GetPendingAnimationId(MotionInformationState *motion) {
    return motion->pendingAnimId;
}
#endif

int32_t MOTN_GetSignedCurrentAnimationId(MotionInformationState *motion) {
#if SHENMUE_IS_DEMO
    return motion ? ((int16_t)(motion->currentAnimationId)) : 0;
#else
    if (!motion)
        return 0;
    return ((int16_t)(motion->currentAnimId));
#endif
}

void MOTN_NoOp_2(void) {
}

MotionCompletionFlag MOTI_IsAnimationComplete(MotionInformationState *motion) {
    return motion->motionFlags & 2U;
}

uint32_t MOTI_IsSteeringBlocked(MotionInformationState *motion) {
    return motion->motionFlags & 0x200U;
}

void MOTI_SetFlags(MotionInformationState *motion, uint32_t flags) {
    motion->motionFlags |= flags;
}

#endif



int32_t MOTN_AdvanceFrameTimer(float *timer, float *timerReference, float *residualTime, int32_t resetMode, int32_t reverse, int32_t compensateWrap,
    float frameStart, float frameEnd, float frameDelta) {
    const float wholeEnd = ceil_float(frameEnd);
    (*timerReference) = (*timer);
    (*residualTime) = 0.0f;
    if (reverse) {
        (*timer) -= frameDelta;
        if (frameStart > (*timer)) {
            if (resetMode) {
                (*timer) = frameEnd;
                (*timerReference) = frameEnd;
            } else {
                (*timer) = frameStart;
            }
            return true;
        }
        return false;
    }

    (*timer) += frameDelta;
    if (!((*timer) > frameEnd))
        return false;
    if (compensateWrap) {
        float wrapped;
        (*residualTime) = wholeEnd - (*timerReference);
        wrapped = (*timer) - wholeEnd;
        (*timer) = (0.0f > wrapped ? 0.0f : wrapped) + frameStart;
        (*timerReference) = -1.0f;
    } else if (resetMode) {
        (*timer) = frameStart;
        (*timerReference) = -1.0f;
    } else {
        (*timer) = frameEnd;
    }
    return true;
}


