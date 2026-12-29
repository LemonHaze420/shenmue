#include "shenmue_dc.h"
#include "s1/motion_evaluation_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_adjust_dc.h"
#include "s1/motion_clock_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_rig_pose_dc.h"
#include "s1/motion_rigs_dc.h"
#include "s1/motion_update_dc.h"
#include <mathf.h>

const Vector3i *g_motnNextEntityEuler;

static void PublishActiveClock(MotionInformationPrefix *motion) {
    g_motnEntityEuler = &motion->rootRotation;
    g_motnFrameCount = MOTN_GetFrameCountFromAnimId(motion->currentAnimationId);
    g_motnFrameStart = motion->primaryStartFrame;
    g_motnTimerRef = motion->previousMotionRate;
    g_motnResidualTime = motion->primaryTimeOffset;
    g_motnFrameEnd = motion->primaryEndFrame;
    g_motnMirror = (motion->motionFlags & 0x20000U) != 0;
    g_motnReverse = motion->motionFlags & 0x20U;
}

static void PublishPreviousClock(MotionInformationPrefix *motion) {
    g_motnEntityEuler = &motion->nextRootRotation;
    g_motnFrameCount = MOTN_GetFrameCountFromAnimId(motion->requestedAnimationId);
    g_motnFrameStart = motion->previousStartFrame;
    g_motnTimerRef = motion->previousFrameReference;
    g_motnResidualTime = motion->previousFrameOffset;
    g_motnFrameEnd = motion->previousEndFrame;
    g_motnMirror = (motion->motionFlags & 0x40000U) != 0;
}

static bool StoreEvaluationResult(MotionInformationPrefix *motion, int32_t result) {
    int8_t stage;
    motion->poseEvaluationSucceeded = ((uint8_t)(result));
    if (motion->poseEvaluationSucceeded)
        return true;
    stage = ((int8_t)(motion->poseEvaluationStage));
    if (stage >= 2) {
        motion->updateMode = 2;
        return false;
    }
    if (stage == 1)
        motion->updateMode = 1;
    return true;
}

static void RunMotionCallbacks(MotionInformationPrefix *motion) {
    if (motion->motionCallback)
        motion->motionCallback(motion, motion->motionCallbackUser);
    if (motion->footPlantingCallback)
        motion->footPlantingCallback(motion);
}

static void StepBlendRamp(MotionInformationPrefix *motion) {
    if (motion->blendFramesRemaining)
        --motion->blendFramesRemaining;
    MOTN_SetNodeInterpolation(
        MOTN_CalculateBlendRatio(motion->blendFramesTotal - motion->blendFramesRemaining, motion->blendFramesTotal), motion->blendTargetNodes);
}

static void AlignBlendNodes(MotionInformationPrefix *motion, MotionNodeRuntime *reference, MotionNodeRuntime *nodes) {
    if (motion->motionFlags & 0x40000000U)
        MOTN_AlignBlendNodesXZ(reference, nodes, ((uint32_t)(motion->trackedNodeIndex)));
    else
        MOTN_AlignBlendNodes(reference, nodes, ((uint32_t)(motion->trackedNodeIndex)));
}

static void AdvanceActiveClock(MotionInformationPrefix *motion, float delta) {
    if (MOTN_AdvanceFrameTimer(&motion->cameraPresetMetric, &motion->previousMotionRate, &motion->primaryTimeOffset, motion->previousAnimationId == 0xffffU,
            motion->motionFlags & 0x20U, MOTN_FindAnimationExtraRecord(motion->currentAnimationId, 24) != nullptr, motion->primaryStartFrame,
            motion->primaryEndFrame, delta))
        motion->motionFlags |= 2U;
}

static void AdvancePreviousClock(MotionInformationPrefix *motion) {
    MOTN_AdvanceFrameTimer(&motion->previousFrameTimer, &motion->previousFrameReference, &motion->previousFrameOffset, 0, motion->motionFlags & 0x20U,
        MOTN_FindAnimationExtraRecord(motion->requestedAnimationId, 24) != nullptr, motion->previousStartFrame, motion->previousEndFrame,
        motion->secondaryPlaybackRate);
}

int32_t MOTI_EvaluateActivePose(MotionInformationPrefix *motion) {
    PublishActiveClock(motion);
    if (!StoreEvaluationResult(motion,
            MOTN_EvaluatePrimaryFCVPose(motion->cameraPresetMetric, motion->cachedNodes, &motion->rootReferencePosition,
                ((int8_t)(motion->poseEvaluationStage)), &motion->rootOffsetPosition)))
        return 0;
    MOTN_AlignNodesToTrackedNode(motion, motion->cachedNodes);
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
    RunMotionCallbacks(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(nullptr, motion->cachedNodes);
    if (!motion->secondaryAnimationId && !motion->updateMode)
        kMotionRigData[motion->basePoseTemplateIndex].applyPose(motion->cachedNodes);
    else
        MOTN_ApplyBoneHierarchyTransform(motion->cachedNodes, motion->cachedNodes);
    MOTN_RestoreAnklePositions(nullptr, motion->cachedNodes);
    AdvanceActiveClock(motion, motion->playbackRate);
    return 1;
}

int32_t MOTI_EvaluateStandardBlend(MotionInformationPrefix *motion) {
    PublishActiveClock(motion);
    if (!StoreEvaluationResult(motion,
            MOTN_EvaluatePrimaryFCVPose(motion->cameraPresetMetric, motion->cachedNodes, &motion->rootReferencePosition,
                ((int8_t)(motion->poseEvaluationStage)), &motion->rootOffsetPosition)))
        return 0;
    MOTN_AlignNodesToTrackedNode(motion, motion->cachedNodes);
    AlignBlendNodes(motion, motion->cachedNodes, motion->blendTargetNodes);
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
    StepBlendRamp(motion);
    g_motnNextEntityEuler = &motion->nextRootRotation;
    RunMotionCallbacks(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(motion->blendTargetNodes, motion->cachedNodes);
    MOTN_ApplyBlendedHierarchyTransform(motion->cachedNodes, motion->blendTargetNodes, motion->cachedNodes);
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
    MOTN_RestoreAnklePositions(motion->blendTargetNodes, motion->cachedNodes);
    AdvanceActiveClock(motion, motion->playbackRate);
    return 1;
}

int32_t MOTI_EvaluatePreviousPoseBlend(MotionInformationPrefix *motion) {
    g_motnReverse = motion->motionFlags & 0x20U;
    PublishPreviousClock(motion);
    if (!StoreEvaluationResult(motion,
            MOTN_EvaluatePrimaryFCVPose(motion->previousFrameTimer, motion->blendTargetNodes, &motion->rootReferencePosition,
                ((int8_t)(motion->poseEvaluationStage)), &motion->previousRootOffsetPosition)))
        return 0;
    PublishActiveClock(motion);
    MOTN_EvaluatePrimaryFCVPose(motion->cameraPresetMetric, motion->cachedNodes, &motion->rootReferencePosition, 0, &motion->rootOffsetPosition);
    MOTN_AlignNodesToTrackedNode(motion, motion->blendTargetNodes);
    AlignBlendNodes(motion, motion->blendTargetNodes, motion->cachedNodes);
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
    StepBlendRamp(motion);
    g_motnNextEntityEuler = &motion->nextRootRotation;
    RunMotionCallbacks(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(motion->blendTargetNodes, motion->cachedNodes);
    MOTN_ApplyBlendedHierarchyTransform(motion->cachedNodes, motion->blendTargetNodes, motion->cachedNodes);
    MOTN_RestoreAnklePositions(motion->blendTargetNodes, motion->cachedNodes);
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
    AdvancePreviousClock(motion);
    return 1;
}

int32_t MOTI_EvaluateFrameCarryBlend(MotionInformationPrefix *motion) {
    PublishActiveClock(motion);
    if (!StoreEvaluationResult(motion,
            MOTN_EvaluatePrimaryFCVPose(motion->cameraPresetMetric, motion->cachedNodes, &motion->rootReferencePosition,
                ((int8_t)(motion->poseEvaluationStage)), &motion->rootOffsetPosition)))
        return 0;
    PublishPreviousClock(motion);
    MOTN_EvaluatePrimaryFCVPose(motion->previousFrameTimer, motion->blendTargetNodes, &motion->rootReferencePosition, 0, &motion->previousRootOffsetPosition);
    MOTN_AlignNodesToTrackedNode(motion, motion->cachedNodes);
    AlignBlendNodes(motion, motion->cachedNodes, motion->blendTargetNodes);
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
    StepBlendRamp(motion);
    g_motnEntityEuler = &motion->rootRotation;
    g_motnNextEntityEuler = &motion->nextRootRotation;
    RunMotionCallbacks(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(motion->blendTargetNodes, motion->cachedNodes);
    MOTN_ApplyBlendedHierarchyTransform(motion->cachedNodes, motion->blendTargetNodes, motion->cachedNodes);
    MOTN_RestoreAnklePositions(motion->blendTargetNodes, motion->cachedNodes);
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
    AdvancePreviousClock(motion);
    AdvanceActiveClock(motion, motion->playbackRate);
    return 1;
}

int32_t MOTI_EvaluateHeldFrameBlend(MotionInformationPrefix *motion) {
    PublishActiveClock(motion);
    MOTN_EvaluatePrimaryFCVPose(motion->cameraPresetMetric, motion->cachedNodes, &motion->rootReferencePosition, 0, &motion->rootOffsetPosition);
    PublishPreviousClock(motion);
    if (!StoreEvaluationResult(motion,
            MOTN_EvaluatePrimaryFCVPose(motion->previousFrameTimer, motion->blendTargetNodes, &motion->rootReferencePosition,
                ((int8_t)(motion->poseEvaluationStage)), &motion->previousRootOffsetPosition)))
        return 0;
    MOTN_AlignNodesToTrackedNode(motion, motion->blendTargetNodes);
    AlignBlendNodes(motion, motion->blendTargetNodes, motion->cachedNodes);
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
    StepBlendRamp(motion);
    g_motnEntityEuler = &motion->rootRotation;
    g_motnNextEntityEuler = &motion->nextRootRotation;
    RunMotionCallbacks(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(motion->blendTargetNodes, motion->cachedNodes);
    MOTN_ApplyBlendedHierarchyTransform(motion->cachedNodes, motion->blendTargetNodes, motion->cachedNodes);
    MOTN_RestoreAnklePositions(motion->blendTargetNodes, motion->cachedNodes);
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
    MOTN_AdvanceFrameTimer(&motion->previousFrameTimer, &motion->previousFrameReference, &motion->previousFrameOffset, motion->motionStateFlags & 0x1000U,
        motion->motionFlags & 0x20U, MOTN_FindAnimationExtraRecord(motion->requestedAnimationId, 24) != nullptr, motion->previousStartFrame,
        motion->previousEndFrame, motion->secondaryPlaybackRate);
    return 1;
}

int32_t MOTI_EvaluateHeldRootBlend(MotionInformationPrefix *motion) {
    g_motnEntityEuler = &motion->nextRootRotation;
    g_motnFrameCount = MOTN_GetFrameCountFromAnimId(motion->requestedAnimationId);
    g_motnFrameStart = motion->previousStartFrame;
    g_motnTimerRef = motion->previousFrameReference;
    g_motnFrameEnd = motion->previousEndFrame;
    g_motnMirror = (motion->motionFlags & 0x40000U) != 0;
    g_motnReverse = motion->motionFlags & 0x20U;
    if (!StoreEvaluationResult(motion,
            MOTN_EvaluatePrimaryFCVPose(motion->previousFrameTimer, motion->blendTargetNodes, &motion->rootBlendScratch,
                ((int8_t)(motion->poseEvaluationStage)), &motion->previousRootOffsetPosition)))
        return 0;
    PublishActiveClock(motion);
    MOTN_EvaluatePrimaryFCVPose(motion->cameraPresetMetric, motion->cachedNodes, &motion->rootReferencePosition, 0, &motion->rootOffsetPosition);
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
    StepBlendRamp(motion);
    g_motnNextEntityEuler = &motion->nextRootRotation;
    RunMotionCallbacks(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(motion->blendTargetNodes, motion->cachedNodes);
    MOTN_ApplyBlendedHierarchyTransform(motion->cachedNodes, motion->blendTargetNodes, motion->cachedNodes);
    MOTN_RestoreAnklePositions(motion->blendTargetNodes, motion->cachedNodes);
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
    if (MOTN_AdvanceFrameTimer(&motion->previousFrameTimer, &motion->previousFrameReference, &motion->previousFrameOffset, motion->motionStateFlags & 0x1000U,
            motion->motionFlags & 0x20U, MOTN_FindAnimationExtraRecord(motion->requestedAnimationId, 24) != nullptr, motion->previousStartFrame,
            motion->previousEndFrame, motion->secondaryPlaybackRate)) {
        motion->rootBlendScratch.x = motion->blendTargetNodes->effectorPosition.x;
        motion->rootBlendScratch.z = motion->blendTargetNodes->effectorPosition.z;
    }
    return 1;
}

int32_t MOTI_EvaluateCubicPositionBlend(MotionInformationPrefix *motion) {
    PublishActiveClock(motion);
    MOTN_EvaluatePrimaryFCVPose(motion->cameraPresetMetric, motion->cachedNodes, &motion->rootReferencePosition, 0, &motion->rootOffsetPosition);
    PublishPreviousClock(motion);
    if (!StoreEvaluationResult(motion,
            MOTN_EvaluatePrimaryFCVPose(motion->previousFrameTimer, motion->blendTargetNodes, &motion->rootReferencePosition,
                ((int8_t)(motion->poseEvaluationStage)), &motion->previousRootOffsetPosition)))
        return 0;
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
    StepBlendRamp(motion);
    g_motnEntityEuler = &motion->rootRotation;
    g_motnNextEntityEuler = &motion->nextRootRotation;
    RunMotionCallbacks(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(motion->blendTargetNodes, motion->cachedNodes);
    MOTN_ApplyBlendedHierarchyTransform(motion->cachedNodes, motion->blendTargetNodes, motion->cachedNodes);
    MOTN_RestoreAnklePositions(motion->blendTargetNodes, motion->cachedNodes);
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
    MOTN_AdvanceFrameTimer(&motion->previousFrameTimer, &motion->previousFrameReference, &motion->previousFrameOffset, motion->motionStateFlags & 0x1000U,
        motion->motionFlags & 0x20U, MOTN_FindAnimationExtraRecord(motion->requestedAnimationId, 24) != nullptr, motion->previousStartFrame,
        motion->previousEndFrame, motion->secondaryPlaybackRate);
    return 1;
}

int32_t MOTI_EvaluateTransitionBlend(MotionInformationPrefix *motion) {
    uint16_t animation;
    int32_t previousWrap;
    int32_t currentWrap;
     float ratio;
     float clockRatio;

    PublishActiveClock(motion);
    if (!StoreEvaluationResult(motion,
            MOTN_EvaluatePrimaryFCVPose(motion->cameraPresetMetric, motion->cachedNodes, &motion->rootReferencePosition,
                ((int8_t)(motion->poseEvaluationStage)), &motion->rootOffsetPosition)))
        return 0;
    MOTN_SetNodeInterpolation(1.0f - motion->interpolationAmount, motion->transitionNodes);
    animation = motion->currentAnimationId;
    if (animation == 735 || animation == 1374 || animation == 102 || animation == 653 || animation == 655 || animation == 1194 || animation == 1195) {
        float amount = -1.0f;
        if (motion->interpolationAmount > 0.35f && motion->interpolationAmount <= 0.59999996f)
            amount = 0.65f;
        if (motion->interpolationAmount > 0.59999996f && motion->interpolationAmount <= 0.86999995f)
            amount = 0.13000005f;
        if (amount >= 0.0f) {
            MOTN_SetBranchInterpolation(amount, MOTN_FindNode(8, motion->transitionNodes));
            MOTN_SetBranchInterpolation(amount, MOTN_FindNode(14, motion->transitionNodes));
        }
    }
    previousWrap = MOTN_FindAnimationExtraRecord(motion->lookupAnimationId, 24) != nullptr;
    currentWrap = MOTN_FindAnimationExtraRecord(motion->currentAnimationId, 24) != nullptr;
    ratio = ((float)(MOTN_GetFrameCountFromAnimId(motion->lookupAnimationId) - previousWrap)) /
        ((float)(MOTN_GetFrameCountFromAnimId(motion->currentAnimationId) - currentWrap));
    g_motnFrameCount = MOTN_GetFrameCountFromAnimId(motion->lookupAnimationId);
    g_motnFrameStart = motion->primaryStartFrame * ratio;
    g_motnTimerRef = motion->previousMotionRate * ratio;
    g_motnResidualTime = motion->primaryTimeOffset * ratio;
    g_motnFrameEnd = motion->primaryEndFrame * ratio;
    g_motnMirror = (motion->motionFlags & 0x80000U) != 0;
    g_motnReverse = motion->motionFlags & 0x20U;
    MOTN_EvaluatePrimaryFCVPose(
        motion->cameraPresetMetric * ratio, motion->transitionNodes, &motion->rootReferencePosition, 0, &motion->previousRootOffsetPosition);
    MOTN_AlignNodesToTrackedNode(motion, motion->cachedNodes);
    if ((((uint32_t)(motion->trackedNodeIndex)) & 0x7fffffffU) < 10U)
        AlignBlendNodes(motion, motion->cachedNodes, motion->transitionNodes);
    g_motnNextEntityEuler = &motion->rootRotation;
    RunMotionCallbacks(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(motion->transitionNodes, motion->cachedNodes);
    MOTN_ApplyBlendedHierarchyTransform(motion->cachedNodes, motion->transitionNodes, motion->cachedNodes);
    MOTN_RestoreAnklePositions(motion->transitionNodes, motion->cachedNodes);
    clockRatio = ((float)(MOTN_GetFrameCountFromAnimId(motion->currentAnimationId))) / ((float)(MOTN_GetFrameCountFromAnimId(motion->lookupAnimationId)));
    AdvanceActiveClock(motion, SHEN_FMA(clockRatio + -1.0f, motion->interpolationAmount, motion->playbackRate));
    return 1;
}

int32_t MOTI_EvaluateCubicRotationBlend(MotionInformationPrefix *motion) {
    float body;
    bool mirror;
    float upper;
    float lower;
     float amount;
    MotionNodeRuntime * head;
    MotionNodeRuntime * firstArm;
    MotionNodeRuntime * secondArm;
    MotionNodeRuntime * firstLeg;
    MotionNodeRuntime * secondLeg;

    g_motnNextEntityEuler = &motion->nextRootRotation;
    PublishActiveClock(motion);
    if (!StoreEvaluationResult(motion,
            MOTN_EvaluatePrimaryFCVPose(motion->cameraPresetMetric, motion->cachedNodes, &motion->rootReferencePosition,
                ((int8_t)(motion->poseEvaluationStage)), &motion->rootOffsetPosition)))
        return 0;
    if (motion->blendFramesRemaining)
        --motion->blendFramesRemaining;
    amount = (((float)(motion->blendFramesTotal)) - ((float)(motion->blendFramesRemaining))) / ((float)(motion->blendFramesTotal));
    body = amount * 0.59999996f;
    MOTN_SetNodeInterpolation(body > 1.0f ? 1.0f : body, motion->blendTargetNodes);
    mirror = (motion->motionFlags & 0x40000U) != 0;
    head = MOTN_FindNode(4, motion->blendTargetNodes);
    firstArm = MOTN_FindNode(mirror ? 8 : 14, motion->blendTargetNodes);
    secondArm = MOTN_FindNode(mirror ? 14 : 8, motion->blendTargetNodes);
    firstLeg = MOTN_FindNode(mirror ? 23 : 30, motion->blendTargetNodes);
    secondLeg = MOTN_FindNode(mirror ? 30 : 23, motion->blendTargetNodes);
    upper = amount * 0.7f;
    MOTN_SetBranchInterpolation(upper > 1.0f ? 1.0f : upper, head);
    MOTN_SetBranchInterpolation(upper > 1.0f ? 1.0f : upper, firstArm);
    lower = amount + -1.0f;
    MOTN_SetBranchInterpolation(lower < 0.0f ? 0.0f : lower, secondArm);
    MOTN_SetBranchInterpolation(lower < 0.0f ? 0.0f : lower, firstLeg);
    MOTN_SetBranchInterpolation(amount > 1.0f ? 1.0f : amount, secondLeg);
    RunMotionCallbacks(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(motion->blendTargetNodes, motion->cachedNodes);
    MOTN_ApplyBlendedHierarchyTransform(motion->cachedNodes, motion->blendTargetNodes, motion->cachedNodes);
    MOTN_RestoreAnklePositions(motion->blendTargetNodes, motion->cachedNodes);
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
    return 1;
}

#endif
