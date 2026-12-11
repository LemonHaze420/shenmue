#include "shenmue_dc.h"
#include "s1/motion_dc.h"
#include "common/math_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/boot_dc.h"
#include <stddef.h>
#include <string.h>



void UNFO_Init(MotionInformationWork *motion) {
    float initialRate;
    memset(motion, 0, offsetof(MotionInformationWork, targetPositions));
    motion->motionFlags = 0x10004141U;
    motion->blendMode = 1;
    motion->requestedInterpolationMode = 1;
    motion->interpolationMode = 0;
    motion->poseEvaluationStage = 1;
    motion->blendFrameCount = 5;
    motion->walkBlendAnimId = 724;
    motion->secondaryBlendFrames = 8;
    motion->secondaryBlendFramesPrevious = 8;
    motion->forcedFrameTime = -1.0f;
    motion->trackedNodeIndex = 10;
    motion->nextBasePoseAnimIndex = 2;
    motion->headLookAngleCommand = 2048;
    initialRate = ((float)(((int32_t)(g_frameVblankInterval)))) * 0.5f;
    motion->playbackRate = initialRate;
    motion->previousPlaybackRate = initialRate;
    motion->smoothedFrameDelta = initialRate;
    motion->secondaryPlaybackRate = initialRate;
    motion->handRotationBlend = g_maxHandRotationBlend;
    motion->previousFootContactTargetIndex[0] = -1;
    motion->previousFootContactTargetIndex[1] = -1;
    motion->contactTargetRadiusBias = 0.02f;
    motion->updateMode = 4;
    motion->currentMotionScale = 1.0f;
    motion->targetMotionScale = 1.0f;
    motion->baseMotionScale = 1.0f;
    motion->motionScaleFrames = 10;
    motion->contactIKEnabled = 1;
    motion->rootTransformBlend = 0.5f;
    motion->pendingAnimId = 89;
}

void MOTI_InitAndAllocPrimaryBuffers(MotionInformationWork *motion) {
    UNFO_Init(&((*motion)));
    AllocateMotionNodes_void_intptr_t_void(&(motion->activeNodes), &(motion->activeNodesCookie), &motion->nodeMatrixPool);
    ((MotionNodeRuntime *)(motion->activeNodes))->nodeId = 0xff;
    AllocateMotionNodes_void_intptr_t_void(&(motion->blendTargetNodes), &(motion->blendTargetNodesCookie), nullptr);
    ((MotionNodeRuntime *)(motion->blendTargetNodes))->nodeId = 0xff;
    motion->secondaryNodes = nullptr;
    motion->secondaryNodesCookie = 0;
    motion->transitionNodesCookie = 0;
    motion->transitionNodes = nullptr;
    motion->previousNodes = nullptr;
    motion->sourceNodes = nullptr;
}

void MOTI_Cleanup(MotionInformationWork *motion) {
    MOTN_FreeNodesAndMatrixPool(&(motion->activeNodes), &(motion->activeNodesCookie), &motion->nodeMatrixPool);
    MOTN_FreeNodesAndMatrixPool(&(motion->blendTargetNodes), &(motion->blendTargetNodesCookie), nullptr);
    MOTN_FreeNodesAndMatrixPool(&(motion->transitionNodes), &(motion->transitionNodesCookie), nullptr);
    MOTN_FreeNodesAndMatrixPool(&(motion->secondaryNodes), &(motion->secondaryNodesCookie), nullptr);
}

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

void MOTI_SetPendingAnimation(MotionInformationState *motion, uint16_t animationId) {
#if SHENMUE_IS_DEMO
    motion->pendingAnimationId = animationId;
#else
    motion->pendingAnimId = animationId;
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

int32_t MOTN_GetSignedCurrentAnimationId(MotionInformationState *motion) {
#if SHENMUE_IS_DEMO
    return motion ? ((int16_t)(motion->currentAnimationId)) : 0;
#else
    if (!motion)
        return 0;
    return ((int16_t)(motion->currentAnimId));
#endif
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


