#include "shenmue_dc.h"
#include "s1/motion_evaluation_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/initialization_dc.h"
#include "s1/motion_adjust_dc.h"
#include "s1/motion_clock_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_rigs_dc.h"
#include "s1/motion_update_dc.h"
#include <mathf.h>

const Vector3i *g_motnEntityEuler = nullptr;
const Vector3i *g_motnNextEntityEuler = nullptr;
float g_motnTimerRef = 0.0f;
float g_motnFrameEnd = 0.0f;
float g_motnFrameStart = 0.0f;
float g_motnResidualTime = 0.0f;
uint32_t g_motnMirror = 0;
uint32_t g_motnReverse = 0;
uint32_t g_motnArmBlendMode = 0;


static inline bool AcceptPoseEvaluation(MotionInformationWork *motion);
static inline void RunMotionCallbacks(MotionInformationWork *motion);
static inline float PresentationFrameDelta(float delta);
static inline void AlignBlendNodes(MotionInformationWork *motion, MotionNodeRuntime *reference, MotionNodeRuntime *nodes);
static inline void StepBlendRamp(MotionInformationWork *motion);

void MOTN_EvaluatePose(MotionInformationWork *motion, int32_t previous, int32_t publishResult) {
    g_motnReverse = motion->motionFlags & 0x20U;
    g_motnHoldShortIntervals = 0;
    if (g_framePresentationPermission >= 0 && motion->playbackRate > 0.98999995f && 1.01f > motion->playbackRate)
        g_motnHoldShortIntervals = 1;

    if (previous == 1) {
        g_motnEntityEuler = &motion->nextEntityEuler;
        g_motnFrameCount = MOTN_GetFrameCountFromAnimId(motion->requestedAnimId);
        g_motnFrameStart = motion->previousFrameStart;
        g_motnTimerRef = motion->previousFrameTimerRef;
        g_motnResidualTime = motion->previousResidualFrameTime;
        g_motnFrameEnd = motion->previousFrameEnd;
        g_motnMirror = (motion->motionFlags & 0x40000U) ? 1 : 0;
        if (publishResult == 1) {
            motion->poseEvaluationSucceeded = ((uint8_t)(MOTN_EvaluatePrimaryFCVPose(motion->previousFrameTimer,
                ((MotionNodeRuntime *)(motion->blendTargetNodes)), &motion->rootPreTranslate, ((int8_t)(motion->poseEvaluationStage)),
                &motion->previousRootOffsetPosition)));
        } else {
            MOTN_EvaluatePrimaryFCVPose(motion->previousFrameTimer, ((MotionNodeRuntime *)(motion->blendTargetNodes)), &motion->rootPreTranslate, 0,
                &motion->previousRootOffsetPosition);
        }
    } else if (previous == 0) {
        g_motnEntityEuler = &motion->entityEuler;
        g_motnFrameCount = MOTN_GetFrameCountFromAnimId(motion->currentAnimId);
        g_motnFrameStart = motion->frameStart;
        g_motnTimerRef = motion->frameTimerRef;
        g_motnResidualTime = motion->residualFrameTime;
        g_motnFrameEnd = motion->frameEnd;
        g_motnMirror = (motion->motionFlags & 0x20000U) ? 1 : 0;
        if (publishResult == 1) {
            motion->poseEvaluationSucceeded = ((uint8_t)(MOTN_EvaluatePrimaryFCVPose(motion->frameTimer, ((MotionNodeRuntime *)(motion->activeNodes)),
                &motion->rootPreTranslate, ((int8_t)(motion->poseEvaluationStage)), &motion->rootOffsetPosition)));
        } else {
            MOTN_EvaluatePrimaryFCVPose(motion->frameTimer, ((MotionNodeRuntime *)(motion->activeNodes)), &motion->rootPreTranslate, 0,
                &motion->rootOffsetPosition);
        }
    }
    g_motnHoldShortIntervals = 0;
}

int32_t MOTN_EvaluatePreviousPoseBlend(MotionInformationWork *motion) {
    float delta;
    MOTN_EvaluatePose(motion, 0, 0);
    MOTN_EvaluatePose(motion, 1, 1);
    if (!motion->poseEvaluationSucceeded) {
        if (((int8_t)(motion->poseEvaluationStage)) >= 2) {
            motion->updateMode = 2;
            return 0;
        }
        if (((int8_t)(motion->poseEvaluationStage)) == 1)
            motion->updateMode = 1;
    }
    if (motion->interpolationMode != 6 && motion->interpolationMode != 9) {
        MOTN_AlignNodesToTrackedNode(motion, ((MotionNodeRuntime *)(motion->blendTargetNodes)));
        if (motion->motionFlags & 0x40000000U)
            MOTN_AlignBlendNodesXZ(((MotionNodeRuntime *)(motion->blendTargetNodes)), ((MotionNodeRuntime *)(motion->activeNodes)),
                ((uint32_t)(motion->trackedNodeIndex)));
        else
            MOTN_AlignBlendNodes(((MotionNodeRuntime *)(motion->blendTargetNodes)), ((MotionNodeRuntime *)(motion->activeNodes)),
                ((uint32_t)(motion->trackedNodeIndex)));
    }
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
    if (motion->blendFramesRemaining)
        --motion->blendFramesRemaining;
    MOTN_SetNodeInterpolation(MOTN_CalculateBlendRatio(motion->blendFramesTotal - motion->blendFramesRemaining, motion->blendFramesTotal),
        ((MotionNodeRuntime *)(motion->blendTargetNodes)));
    g_motnEntityEuler = &motion->entityEuler;
    g_motnNextEntityEuler = &motion->nextEntityEuler;
    if (motion->mobjCallback)
        ((void (*)(MotionInformationWork *, void *))(motion->mobjCallback))(motion, motion->mobjCallbackUser);
    if (motion->motionCallback)
        ((void (*)(MotionInformationWork *, void *))(motion->motionCallback))(motion, motion->motionCallbackUser);
    MOTN_ApplyArmTargetsAndLengthClamp(((MotionNodeRuntime *)(motion->blendTargetNodes)), ((MotionNodeRuntime *)(motion->activeNodes)));
    MOTN_ApplyBlendedHierarchyTransform(((MotionNodeRuntime *)(motion->activeNodes)), ((MotionNodeRuntime *)(motion->blendTargetNodes)));
    MOTN_RestoreAnklePositions(((MotionNodeRuntime *)(motion->blendTargetNodes)));
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
    if (motion->interpolationMode == 2) {
        delta = motion->smoothedFrameDelta;
        if (g_framePresentationPermission > 0)
            delta *= 1.1875f;
        else if (g_framePresentationPermission == 0)
            delta *= 0.0625f;
        MOTN_AdvanceFrameTimer(&motion->previousFrameTimer, &motion->previousFrameTimerRef, &motion->previousResidualFrameTime, 0, motion->motionFlags & 0x20U,
            motnGetRootMotionEndMarker(motion->requestedAnimId), motion->previousFrameStart, motion->previousFrameEnd, delta);
    } else if (motion->interpolationMode == 5 || motion->interpolationMode == 9) {
        delta = motion->smoothedFrameDelta;
        if (g_framePresentationPermission > 0)
            delta *= 1.1875f;
        else if (g_framePresentationPermission == 0)
            delta *= 0.0625f;
        MOTN_AdvanceFrameTimer(&motion->previousFrameTimer, &motion->previousFrameTimerRef, &motion->previousResidualFrameTime,
            motion->rootAngleFlags & 0x1000U, motion->motionFlags & 0x20U, motnGetRootMotionEndMarker(motion->requestedAnimId), motion->previousFrameStart,
            motion->previousFrameEnd, delta);
    } else if (motion->interpolationMode == 6) {
        delta = motion->smoothedFrameDelta;
        if (g_framePresentationPermission > 0)
            delta *= 1.1875f;
        else if (g_framePresentationPermission == 0)
            delta *= 0.0625f;
        if (MOTN_AdvanceFrameTimer(&motion->previousFrameTimer, &motion->previousFrameTimerRef, &motion->previousResidualFrameTime,
                motion->rootAngleFlags & 0x1000U, motion->motionFlags & 0x20U, motnGetRootMotionEndMarker(motion->requestedAnimId), motion->previousFrameStart,
                motion->previousFrameEnd, delta)) {
            motion->rootBlendScratch[0] = ((MotionNodeRuntime *)(motion->blendTargetNodes))->effectorPosition.x;
            motion->rootBlendScratch[2] = ((MotionNodeRuntime *)(motion->blendTargetNodes))->effectorPosition.z;
        }
    }
    return 1;
}

static inline bool AcceptPoseEvaluation(MotionInformationWork *motion) {
    int8_t stage;
    if (motion->poseEvaluationSucceeded)
        return true;
    stage = ((int8_t)(motion->poseEvaluationStage));
    if (stage > 1) {
        motion->updateMode = 2;
        return false;
    }
    if (stage == 1)
        motion->updateMode = 1;
    return true;
}

static inline void RunMotionCallbacks(MotionInformationWork *motion) {
    if (motion->mobjCallback)
        ((void (*)(MotionInformationWork *, void *))(motion->mobjCallback))(motion, motion->mobjCallbackUser);
    if (motion->motionCallback)
        ((void (*)(MotionInformationWork *, void *))(motion->motionCallback))(motion, motion->motionCallbackUser);
}

static inline float PresentationFrameDelta(float delta) {
    if (g_framePresentationPermission > 0)
        delta *= 1.1875f;
    else if (g_framePresentationPermission == 0)
        delta *= 0.0625f;
    return delta;
}

static inline void AdvanceActiveClock(MotionInformationWork *motion) {
    const float delta = PresentationFrameDelta(motion->playbackRate);
    if (MOTN_AdvanceFrameTimer(&motion->frameTimer, &motion->frameTimerRef, &motion->residualFrameTime, motion->previousAnimId == 0xffffU,
            motion->motionFlags & 0x20U, motnGetRootMotionEndMarker(motion->currentAnimId), motion->frameStart, motion->frameEnd, delta))
        motion->motionFlags |= 2U;
}

static inline void AlignBlendNodes(MotionInformationWork *motion, MotionNodeRuntime *reference, MotionNodeRuntime *nodes) {
    if (motion->motionFlags & 0x40000000U)
        MOTN_AlignBlendNodesXZ(reference, nodes, ((uint32_t)(motion->trackedNodeIndex)));
    else
        MOTN_AlignBlendNodes(reference, nodes, ((uint32_t)(motion->trackedNodeIndex)));
}

static inline void StepBlendRamp(MotionInformationWork *motion) {
    if (motion->blendFramesRemaining)
        --motion->blendFramesRemaining;
    MOTN_SetNodeInterpolation(MOTN_CalculateBlendRatio(motion->blendFramesTotal - motion->blendFramesRemaining, motion->blendFramesTotal),
        ((MotionNodeRuntime *)(motion->blendTargetNodes)));
}

int32_t MOTN_EvaluateActiveMotion(MotionInformationWork *motion) {
    MotionNodeRuntime *nodes;
    MOTN_EvaluatePose(motion, 0, 1);
    if (!AcceptPoseEvaluation(motion))
        return 0;
    nodes = ((MotionNodeRuntime *)(motion->activeNodes));
    MOTN_AlignNodesToTrackedNode(motion, nodes);
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
    RunMotionCallbacks(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(nullptr, nodes);
    if (!motion->secondaryAnimId && !motion->updateMode)
        kMotionRigData[motion->basePoseTemplateIndex].applyPose(nodes);
    else
        MOTN_ApplyBoneHierarchyTransform(nodes, nodes);
    MOTN_RestoreAnklePositions(nullptr);
    AdvanceActiveClock(motion);
    return 1;
}

int32_t MOTN_EvaluateStandardBlend(MotionInformationWork *motion) {
    MotionNodeRuntime *nodes;
    MotionNodeRuntime *blend;
    MOTN_EvaluatePose(motion, 0, 1);
    if (!AcceptPoseEvaluation(motion))
        return 0;
    nodes = ((MotionNodeRuntime *)(motion->activeNodes));
    blend = ((MotionNodeRuntime *)(motion->blendTargetNodes));
    MOTN_AlignNodesToTrackedNode(motion, nodes);
    AlignBlendNodes(motion, nodes, blend);
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
    StepBlendRamp(motion);
    g_motnNextEntityEuler = &motion->nextEntityEuler;
    RunMotionCallbacks(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(blend, nodes);
    MOTN_ApplyBlendedHierarchyTransform(nodes, blend);
    MOTN_RestoreAnklePositions(blend);
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
    AdvanceActiveClock(motion);
    return 1;
}

int32_t MOTN_EvaluateFrameCarryBlend(MotionInformationWork *motion) {
    MotionNodeRuntime *nodes;
    MotionNodeRuntime *blend;
    float delta;
    MOTN_EvaluatePose(motion, 0, 1);
    if (!AcceptPoseEvaluation(motion))
        return 0;
    MOTN_EvaluatePose(motion, 1, 0);
    nodes = ((MotionNodeRuntime *)(motion->activeNodes));
    blend = ((MotionNodeRuntime *)(motion->blendTargetNodes));
    MOTN_AlignNodesToTrackedNode(motion, nodes);
    AlignBlendNodes(motion, nodes, blend);
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
    StepBlendRamp(motion);
    g_motnEntityEuler = &motion->entityEuler;
    g_motnNextEntityEuler = &motion->nextEntityEuler;
    RunMotionCallbacks(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(blend, nodes);
    MOTN_ApplyBlendedHierarchyTransform(nodes, blend);
    MOTN_RestoreAnklePositions(blend);
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
    delta = PresentationFrameDelta(motion->smoothedFrameDelta);
    MOTN_AdvanceFrameTimer(&motion->previousFrameTimer, &motion->previousFrameTimerRef, &motion->previousResidualFrameTime, 0, motion->motionFlags & 0x20U,
        motnGetRootMotionEndMarker(motion->requestedAnimId), motion->previousFrameStart, motion->previousFrameEnd, delta);
    AdvanceActiveClock(motion);
    return 1;
}

int32_t MOTN_EvaluateTransitionNodesBlend(MotionInformationWork *motion) {
    float ratio;
    float lookupLength;
    float scale;
    float delta;
    volatile float timerDelta;
    MOTN_EvaluatePose(motion, 0, 1);
    if (!motion->poseEvaluationSucceeded) {
        if (((int8_t)(motion->poseEvaluationStage)) >= 2) {
            motion->updateMode = 2;
            return 0;
        }
        if (((int8_t)(motion->poseEvaluationStage)) == 1)
            motion->updateMode = 1;
    }
    MOTN_SetNodeInterpolation(1.0f - motion->interpolationAmount, ((MotionNodeRuntime *)(motion->transitionNodes)));
    lookupLength = ((float)(MOTN_GetFrameCountFromAnimId(motion->lookupAnimId) - motnGetRootMotionEndMarker(motion->lookupAnimId)));
    scale = lookupLength / ((float)(MOTN_GetFrameCountFromAnimId(motion->currentAnimId) - motnGetRootMotionEndMarker(motion->currentAnimId)));
    g_motnFrameCount = MOTN_GetFrameCountFromAnimId(motion->lookupAnimId);
    g_motnFrameStart = motion->frameStart * scale;
    g_motnTimerRef = motion->frameTimerRef * scale;
    g_motnResidualTime = motion->residualFrameTime * scale;
    g_motnFrameEnd = motion->frameEnd * scale;
    g_motnMirror = (motion->motionFlags & 0x80000U) ? 1 : 0;
    g_motnReverse = motion->motionFlags & 0x20U;
    g_motnHoldShortIntervals = 0;
    if (g_framePresentationPermission >= 0 && motion->playbackRate > 0.98999995f && 1.01f > motion->playbackRate)
        g_motnHoldShortIntervals = 1;
    MOTN_EvaluatePrimaryFCVPose(motion->frameTimer * scale, ((MotionNodeRuntime *)(motion->transitionNodes)), &motion->rootPreTranslate, 0, &motion->previousRootOffsetPosition);
    g_motnHoldShortIntervals = 0;
    MOTN_AlignNodesToTrackedNode(motion, ((MotionNodeRuntime *)(motion->activeNodes)));
    if ((((uint32_t)(motion->trackedNodeIndex)) & 0x7fffffffU) < 10U) {
        if (motion->motionFlags & 0x40000000U)
            MOTN_AlignBlendNodesXZ(((MotionNodeRuntime *)(motion->activeNodes)), ((MotionNodeRuntime *)(motion->transitionNodes)), ((uint32_t)(motion->trackedNodeIndex)));
        else
            MOTN_AlignBlendNodes(((MotionNodeRuntime *)(motion->activeNodes)), ((MotionNodeRuntime *)(motion->transitionNodes)), ((uint32_t)(motion->trackedNodeIndex)));
    }
    g_motnNextEntityEuler = &motion->entityEuler;
    if (motion->mobjCallback)
        ((void (*)(MotionInformationWork *, void *))(motion->mobjCallback))(motion, motion->mobjCallbackUser);
    if (motion->motionCallback)
        ((void (*)(MotionInformationWork *, void *))(motion->motionCallback))(motion, motion->motionCallbackUser);
    MOTN_ApplyArmTargetsAndLengthClamp(((MotionNodeRuntime *)(motion->transitionNodes)), ((MotionNodeRuntime *)(motion->activeNodes)));
    MOTN_ApplyBlendedHierarchyTransform(((MotionNodeRuntime *)(motion->activeNodes)), ((MotionNodeRuntime *)(motion->transitionNodes)));
    MOTN_RestoreAnklePositions(((MotionNodeRuntime *)(motion->transitionNodes)));
    ratio = ((float)(MOTN_GetFrameCountFromAnimId(motion->currentAnimId))) / ((float)(MOTN_GetFrameCountFromAnimId(motion->lookupAnimId)));
    delta = SHEN_FMA(ratio - 1.0f, motion->interpolationAmount, motion->playbackRate);
    if (g_framePresentationPermission > 0)
        delta *= 1.1875f;
    else if (g_framePresentationPermission == 0)
        delta *= 0.0625f;
    timerDelta = delta;
    if (MOTN_AdvanceFrameTimer(&motion->frameTimer, &motion->frameTimerRef, &motion->residualFrameTime, motion->previousAnimId == 0xffffU ? 1 : 0,
            motion->motionFlags & 0x20U, motnGetRootMotionEndMarker(motion->currentAnimId), motion->frameStart, motion->frameEnd, timerDelta))
        motion->motionFlags |= 2U;
    return 1;
}

int32_t MOTN_EvaluateRawMotion(MotionInformationWork *motion) {
    int32_t result;
    float delta;

    if ((motion->motionFlags & 0x10000U) && ((MotionNodeRuntime *)(motion->blendTargetNodes))->nodeId != -1) {
        if (motion->blendFramesRemaining)
            --motion->blendFramesRemaining;
        MOTN_SetNodeInterpolation(MOTN_CalculateBlendRatio(motion->blendFramesTotal - motion->blendFramesRemaining, motion->blendFramesTotal),
            ((MotionNodeRuntime *)(motion->blendTargetNodes)));
        if (!motion->blendFramesRemaining)
            motion->motionFlags &= ~0x10000U;
        g_motnNextEntityEuler = &motion->nextEntityEuler;
        g_motnEntityEuler = &motion->entityEuler;
        result = MOTN_EvaluateRawBlendedPose(motion, ((MotionNodeRuntime *)(motion->blendTargetNodes)), ((MotionNodeRuntime *)(motion->activeNodes)),
            ((int8_t)(motion->poseEvaluationStage)));
        motion->interpolationMode = 1;
    } else {
        motion->motionFlags &= ~0x10000U;
        MOTN_SetNodeInterpolation(0.0f, ((MotionNodeRuntime *)(motion->blendTargetNodes)));
        g_motnEntityEuler = &motion->entityEuler;
        result = MOTN_EvaluateRawPrimaryPose(motion, ((MotionNodeRuntime *)(motion->activeNodes)), ((int8_t)(motion->poseEvaluationStage)));
        motion->interpolationMode = 0;
    }
    delta = motion->playbackRate;
    if (g_framePresentationPermission > 0)
        delta *= 1.1875f;
    else if (g_framePresentationPermission == 0)
        delta *= 0.0625f;
    if (MOTN_AdvanceFrameTimer(&motion->frameTimer, &motion->frameTimerRef, &motion->residualFrameTime, motion->previousAnimId == 0xffffU ? 1 : 0,
            motion->motionFlags & 0x20U, 0, motion->frameStart, motion->frameEnd, delta))
        motion->motionFlags |= 2U;
    return result;
}

int32_t MOTN_EvaluateCubicSequenceBlend(MotionInformationWork *motion) {
    if (g_initializeCubicSequence) {
        MOTN_EvaluatePose(motion, 0, 1);
        if (!motion->poseEvaluationSucceeded) {
            if (((int8_t)(motion->poseEvaluationStage)) >= 2) {
                motion->updateMode = 2;
                return 0;
            }
            if (((int8_t)(motion->poseEvaluationStage)) == 1)
                motion->updateMode = 1;
        }
    } else {
        g_motnEntityEuler = &motion->entityEuler;
        g_motnFrameCount = MOTN_GetFrameCountFromAnimId(motion->currentAnimId);
        g_motnFrameStart = motion->frameStart;
        g_motnTimerRef = motion->frameTimerRef;
        g_motnResidualTime = motion->residualFrameTime;
        g_motnFrameEnd = motion->frameEnd;
        g_motnMirror = (motion->motionFlags & 0x20000U) ? 1 : 0;
    }
    if (motion->blendFramesRemaining)
        --motion->blendFramesRemaining;
    MOTN_ProcessSequenceInterpolation(motion);
    g_motnNextEntityEuler = &motion->nextEntityEuler;
    if (motion->mobjCallback)
        ((void (*)(MotionInformationWork *, void *))(motion->mobjCallback))(motion, motion->mobjCallbackUser);
    if (motion->motionCallback)
        ((void (*)(MotionInformationWork *, void *))(motion->motionCallback))(motion, motion->motionCallbackUser);
    if (g_initializeCubicSequence) {
        Matrix4x4_Push(nullptr);
        MOTN_UpdateCubicSequenceNodes(((MotionNodeRuntime *)(motion->blendTargetNodes)), ((MotionNodeRuntime *)(motion->activeNodes)));
        Matrix4x4_Pop(1);
    }
    g_motnArmBlendMode = 0;
    MOTN_ApplyArmTargetsAndLengthClamp(((MotionNodeRuntime *)(motion->blendTargetNodes)), ((MotionNodeRuntime *)(motion->activeNodes)));
    if (motion->interpolationMode == 11 || motion->interpolationMode == 7)
        MOTN_RecursiveCubicBlend(((MotionNodeRuntime *)(motion->activeNodes)), ((MotionNodeRuntime *)(motion->blendTargetNodes)));
    else
        MOTN_ApplyBlendedHierarchyTransform(((MotionNodeRuntime *)(motion->activeNodes)), ((MotionNodeRuntime *)(motion->blendTargetNodes)));
    MOTN_RestoreAnklePositions(((MotionNodeRuntime *)(motion->blendTargetNodes)));
    if (!(motion->blendFramesRemaining - 1))
        motion->motionFlags &= ~0x10000U;
    return 1;
}

#endif
