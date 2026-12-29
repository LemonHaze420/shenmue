#define MOTN_CHECK_POSE_OR_RETURN(work) \
    do { \
        if (!(work)->poseEvaluationSucceeded) { \
            if ((int8_t)(work)->poseEvaluationStage >= 2) { \
                (work)->updateMode = 2; \
                return 0; \
            } \
            if ((int8_t)(work)->poseEvaluationStage == 1) \
                (work)->updateMode = 1; \
        } \
    } while (0)

#define MOTN_RUN_MOTION_CALLBACKS(work) \
    do { \
        if ((work)->mobjCallback) \
            ((void (*)(MotionInformationWork *, void *))((work)->mobjCallback))((work), (work)->mobjCallbackUser); \
        if ((work)->motionCallback) \
            ((void (*)(MotionInformationWork *, void *))((work)->motionCallback))((work), (work)->motionCallbackUser); \
    } while (0)

#if !defined(MOTN_UPDATE_EVALUATORS)
static inline bool AcceptPoseEvaluation(MotionInformationWork *motion);
static inline void RunMotionCallbacks(MotionInformationWork *motion);
static inline float PresentationFrameDelta(float delta);
static inline void AlignBlendNodes(MotionInformationWork *motion, MotionNodeRuntime *reference, MotionNodeRuntime *nodes);
static inline void StepBlendRamp(MotionInformationWork *motion);
#endif

void MOTN_EvaluatePose(MotionInformationWork *motion, int32_t previous, int32_t publishResult) {
    g_motnReverse = motion->motionFlags & 0x20U;
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
    g_motnHoldShortIntervals = 0;
    if (g_framePresentationPermission >= 0 && motion->playbackRate > 0.98999995f && motion->playbackRate < 1.01f)
        g_motnHoldShortIntervals = 1;
#endif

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
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
    g_motnHoldShortIntervals = 0;
#endif
}

#if defined(MOTN_UPDATE_EVALUATORS)
#include "s1/motion_sequence_interpolation_dc.inc"

#define MOTN_ADVANCE_PREVIOUS_CLOCK(work, loop) \
    MOTN_AdvanceFrameTimer(&(work)->previousFrameTimer, &(work)->previousFrameTimerRef, &(work)->previousResidualFrameTime, (loop), \
        (work)->motionFlags & 0x20U, motnGetRootMotionEndMarker((work)->requestedAnimId), (work)->previousFrameStart, (work)->previousFrameEnd, \
        MOTN_FRAME_DELTA((work)->smoothedFrameDelta))

#define MOTN_ADVANCE_ACTIVE_CLOCK(work) \
    MOTN_AdvanceFrameTimer(&(work)->frameTimer, &(work)->frameTimerRef, &(work)->residualFrameTime, (work)->previousAnimId == 0xffffU ? 1 : 0, \
        (work)->motionFlags & 0x20U, motnGetRootMotionEndMarker((work)->currentAnimId), (work)->frameStart, (work)->frameEnd, \
        MOTN_FRAME_DELTA((work)->playbackRate))
#else
#include "s1/motion_previous_pose_dc.inc"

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
    MOTN_RUN_MOTION_CALLBACKS(motion);
}

static inline float PresentationFrameDelta(float delta) {
    MOTN_SCALE_FRAME_DELTA(delta);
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
#if defined(SHENMUE_S1_SHC)
    MOTN_SetNodeInterpolation(motion->blendTargetNodes,
        MOTN_CalculateBlendRatio(motion->blendFramesTotal - motion->blendFramesRemaining, motion->blendFramesTotal));
#else
    MOTN_SetNodeInterpolation(MOTN_CalculateBlendRatio(motion->blendFramesTotal - motion->blendFramesRemaining, motion->blendFramesTotal),
        ((MotionNodeRuntime *)(motion->blendTargetNodes)));
#endif
}
#endif

int32_t MOTN_EvaluateActiveMotion(MotionInformationWork *motion) {
#if !defined(SHENMUE_S1_SHC)
    MotionNodeRuntime *nodes;
#endif
    MOTN_EvaluatePose(motion, 0, 1);
#if defined(SHENMUE_S1_SHC)
    MOTN_CHECK_POSE_OR_RETURN(motion);
    MOTN_AlignNodesToTrackedNode(motion, motion->activeNodes);
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
    MOTN_RUN_MOTION_CALLBACKS(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(nullptr, motion->activeNodes);
#if defined(MOTN_UPDATE_EVALUATORS)
    if (motion->secondaryAnimId == 0 && motion->updateMode == 0)
        kMotionRigData[motion->basePoseTemplateIndex].applyPose(motion->activeNodes);
#else
    if (!motion->secondaryAnimId && !motion->updateMode)
        ((const MotionRigData *)kMotionRigData)[motion->basePoseTemplateIndex].applyPose(motion->activeNodes);
#endif
    else
        MOTN_ApplyBoneHierarchyTransform(motion->activeNodes, motion->activeNodes);
#else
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
#endif
#if defined(SHENMUE_S1_SHC)
    MOTN_RestoreAnklePositions(nullptr, motion->activeNodes);
#else
    MOTN_RestoreAnklePositions(nullptr);
#endif
#if defined(MOTN_UPDATE_EVALUATORS)
    if (MOTN_ADVANCE_ACTIVE_CLOCK(motion))
        motion->motionFlags |= 2U;
#else
    AdvanceActiveClock(motion);
#endif
    return 1;
}

int32_t MOTN_EvaluateStandardBlend(MotionInformationWork *motion) {
#if !defined(SHENMUE_S1_SHC)
    MotionNodeRuntime *nodes;
    MotionNodeRuntime *blend;
#endif
    MOTN_EvaluatePose(motion, 0, 1);
#if defined(SHENMUE_S1_SHC)
    MOTN_CHECK_POSE_OR_RETURN(motion);
    MOTN_AlignNodesToTrackedNode(motion, motion->activeNodes);
    if (motion->motionFlags & 0x40000000U)
        MOTN_AlignBlendNodesXZ(motion->activeNodes, motion->blendTargetNodes, ((uint32_t)(motion->trackedNodeIndex)));
    else
        MOTN_AlignBlendNodes(motion->activeNodes, motion->blendTargetNodes, ((uint32_t)(motion->trackedNodeIndex)));
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
    if (motion->blendFramesRemaining)
        --motion->blendFramesRemaining;
    MOTN_SetNodeInterpolation(motion->blendTargetNodes,
        MOTN_CalculateBlendRatio(motion->blendFramesTotal - motion->blendFramesRemaining, motion->blendFramesTotal));
    g_motnNextEntityEuler = &motion->nextEntityEuler;
    MOTN_RUN_MOTION_CALLBACKS(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(motion->blendTargetNodes, motion->activeNodes);
    MOTN_ApplyBlendedHierarchyTransform(motion->activeNodes, motion->blendTargetNodes);
    MOTN_RestoreAnklePositions(motion->blendTargetNodes, motion->activeNodes);
#else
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
#endif
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
#if defined(MOTN_UPDATE_EVALUATORS)
    if (MOTN_ADVANCE_ACTIVE_CLOCK(motion))
        motion->motionFlags |= 2U;
#else
    AdvanceActiveClock(motion);
#endif
    return 1;
}

#if defined(MOTN_UPDATE_EVALUATORS)
#include "s1/motion_previous_pose_dc.inc"
#endif

int32_t MOTN_EvaluateFrameCarryBlend(MotionInformationWork *motion) {
#if !defined(SHENMUE_S1_SHC)
    MotionNodeRuntime *nodes;
    MotionNodeRuntime *blend;
#endif
#if !defined(MOTN_UPDATE_EVALUATORS)
    float delta;
#endif
    MOTN_EvaluatePose(motion, 0, 1);
#if defined(SHENMUE_S1_SHC)
    MOTN_CHECK_POSE_OR_RETURN(motion);
    MOTN_EvaluatePose(motion, 1, 0);
    MOTN_AlignNodesToTrackedNode(motion, motion->activeNodes);
    if (motion->motionFlags & 0x40000000U)
        MOTN_AlignBlendNodesXZ(motion->activeNodes, motion->blendTargetNodes, ((uint32_t)(motion->trackedNodeIndex)));
    else
        MOTN_AlignBlendNodes(motion->activeNodes, motion->blendTargetNodes, ((uint32_t)(motion->trackedNodeIndex)));
#else
    if (!AcceptPoseEvaluation(motion))
        return 0;
    MOTN_EvaluatePose(motion, 1, 0);
    nodes = ((MotionNodeRuntime *)(motion->activeNodes));
    blend = ((MotionNodeRuntime *)(motion->blendTargetNodes));
    MOTN_AlignNodesToTrackedNode(motion, nodes);
    AlignBlendNodes(motion, nodes, blend);
#endif
    MOTN_ApplyNodeOffsetPairs(motion);
    MOTN_ApplyNodeConstraints(motion);
#if defined(MOTN_UPDATE_EVALUATORS)
    if (motion->blendFramesRemaining)
        --motion->blendFramesRemaining;
    MOTN_SetNodeInterpolation(motion->blendTargetNodes,
        MOTN_CalculateBlendRatio(motion->blendFramesTotal - motion->blendFramesRemaining, motion->blendFramesTotal));
#else
    StepBlendRamp(motion);
#endif
    g_motnEntityEuler = &motion->entityEuler;
    g_motnNextEntityEuler = &motion->nextEntityEuler;
#if defined(SHENMUE_S1_SHC)
    MOTN_RUN_MOTION_CALLBACKS(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(motion->blendTargetNodes, motion->activeNodes);
    MOTN_ApplyBlendedHierarchyTransform(motion->activeNodes, motion->blendTargetNodes);
    MOTN_RestoreAnklePositions(motion->blendTargetNodes, motion->activeNodes);
#else
    RunMotionCallbacks(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(blend, nodes);
    MOTN_ApplyBlendedHierarchyTransform(nodes, blend);
    MOTN_RestoreAnklePositions(blend);
#endif
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
#if defined(MOTN_UPDATE_EVALUATORS)
    MOTN_ADVANCE_PREVIOUS_CLOCK(motion, 0);
    if (MOTN_ADVANCE_ACTIVE_CLOCK(motion))
        motion->motionFlags |= 2U;
#else
#if defined(SHENMUE_S1_SHC)
    delta = motion->smoothedFrameDelta;
    MOTN_SCALE_FRAME_DELTA(delta);
#else
    delta = PresentationFrameDelta(motion->smoothedFrameDelta);
#endif
    MOTN_AdvanceFrameTimer(&motion->previousFrameTimer, &motion->previousFrameTimerRef, &motion->previousResidualFrameTime, 0, motion->motionFlags & 0x20U,
        motnGetRootMotionEndMarker(motion->requestedAnimId), motion->previousFrameStart, motion->previousFrameEnd, delta);
    AdvanceActiveClock(motion);
#endif
    return 1;
}

int32_t MOTN_EvaluateTransitionNodesBlend(MotionInformationWork *motion) {
    float ratio;
#if !defined(MOTN_UPDATE_EVALUATORS)
    float lookupLength;
#elif !defined(SHENMUE_TARGET_S1_DC_JP)
    float frameCount;
#endif
    float scale;
    float delta;
#if !defined(MOTN_UPDATE_EVALUATORS)
    volatile float timerDelta;
#endif
    MOTN_EvaluatePose(motion, 0, 1);
    MOTN_CHECK_POSE_OR_RETURN(motion);
#if defined(SHENMUE_S1_SHC)
    MOTN_SetNodeInterpolation(motion->transitionNodes, 1.0f - motion->interpolationAmount);
#else
    MOTN_SetNodeInterpolation(1.0f - motion->interpolationAmount, ((MotionNodeRuntime *)(motion->transitionNodes)));
#endif
#if defined(MOTN_UPDATE_EVALUATORS)
    scale = ((float)(MOTN_GetFrameCountFromAnimId(motion->lookupAnimId) - motnGetRootMotionEndMarker(motion->lookupAnimId))) /
        ((float)(MOTN_GetFrameCountFromAnimId(motion->currentAnimId) - motnGetRootMotionEndMarker(motion->currentAnimId)));
#else
    lookupLength = ((float)(MOTN_GetFrameCountFromAnimId(motion->lookupAnimId) - motnGetRootMotionEndMarker(motion->lookupAnimId)));
    scale = lookupLength / ((float)(MOTN_GetFrameCountFromAnimId(motion->currentAnimId) - motnGetRootMotionEndMarker(motion->currentAnimId)));
#endif
    g_motnFrameCount = MOTN_GetFrameCountFromAnimId(motion->lookupAnimId);
    g_motnFrameStart = motion->frameStart * scale;
    g_motnTimerRef = motion->frameTimerRef * scale;
    g_motnResidualTime = motion->residualFrameTime * scale;
    g_motnFrameEnd = motion->frameEnd * scale;
    g_motnMirror = (motion->motionFlags & 0x80000U) ? 1 : 0;
    g_motnReverse = motion->motionFlags & 0x20U;
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
    g_motnHoldShortIntervals = 0;
    if (g_framePresentationPermission >= 0 && motion->playbackRate > 0.98999995f && 1.01f > motion->playbackRate)
        g_motnHoldShortIntervals = 1;
#endif
#if defined(SHENMUE_S1_SHC)
    {
#if defined(SHENMUE_TARGET_S1_DC_JP)
        const float transitionTime = motion->frameTimer * scale;
#else
        const float transitionTime = scale * motion->frameTimer;
#endif
        MOTN_EvaluatePrimaryFCVPose(transitionTime, motion->transitionNodes, &motion->rootPreTranslate, 0, &motion->previousRootOffsetPosition);
    }
#else
    MOTN_EvaluatePrimaryFCVPose(scale * motion->frameTimer, ((MotionNodeRuntime *)(motion->transitionNodes)), &motion->rootPreTranslate, 0, &motion->previousRootOffsetPosition);
#endif
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
    g_motnHoldShortIntervals = 0;
#endif
    MOTN_AlignNodesToTrackedNode(motion, ((MotionNodeRuntime *)(motion->activeNodes)));
    if ((((uint32_t)(motion->trackedNodeIndex)) & 0x7fffffffU) < 10U) {
        if (motion->motionFlags & 0x40000000U)
            MOTN_AlignBlendNodesXZ(((MotionNodeRuntime *)(motion->activeNodes)), ((MotionNodeRuntime *)(motion->transitionNodes)), ((uint32_t)(motion->trackedNodeIndex)));
        else
            MOTN_AlignBlendNodes(((MotionNodeRuntime *)(motion->activeNodes)), ((MotionNodeRuntime *)(motion->transitionNodes)), ((uint32_t)(motion->trackedNodeIndex)));
    }
    g_motnNextEntityEuler = &motion->entityEuler;
    MOTN_RUN_MOTION_CALLBACKS(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(((MotionNodeRuntime *)(motion->transitionNodes)), ((MotionNodeRuntime *)(motion->activeNodes)));
    MOTN_ApplyBlendedHierarchyTransform(((MotionNodeRuntime *)(motion->activeNodes)), ((MotionNodeRuntime *)(motion->transitionNodes)));
#if defined(SHENMUE_S1_SHC)
    MOTN_RestoreAnklePositions(motion->transitionNodes, motion->activeNodes);
#else
    MOTN_RestoreAnklePositions(((MotionNodeRuntime *)(motion->transitionNodes)));
#endif
#if defined(MOTN_UPDATE_EVALUATORS) && !defined(SHENMUE_TARGET_S1_DC_JP)
    frameCount = (float)MOTN_GetFrameCountFromAnimId(motion->currentAnimId);
    ratio = frameCount / (float)MOTN_GetFrameCountFromAnimId(motion->lookupAnimId);
#else
    ratio = ((float)(MOTN_GetFrameCountFromAnimId(motion->currentAnimId))) / ((float)(MOTN_GetFrameCountFromAnimId(motion->lookupAnimId)));
#endif
    delta = SHEN_FMA(ratio - 1.0f, motion->interpolationAmount, motion->playbackRate);
    MOTN_SCALE_FRAME_DELTA(delta);
#if defined(MOTN_UPDATE_EVALUATORS)
    if (MOTN_AdvanceFrameTimer(&motion->frameTimer, &motion->frameTimerRef, &motion->residualFrameTime, motion->previousAnimId == 0xffffU ? 1 : 0,
            motion->motionFlags & 0x20U, motnGetRootMotionEndMarker(motion->currentAnimId), motion->frameStart, motion->frameEnd, delta))
#else
    timerDelta = delta;
    if (MOTN_AdvanceFrameTimer(&motion->frameTimer, &motion->frameTimerRef, &motion->residualFrameTime, motion->previousAnimId == 0xffffU ? 1 : 0,
            motion->motionFlags & 0x20U, motnGetRootMotionEndMarker(motion->currentAnimId), motion->frameStart, motion->frameEnd, timerDelta))
#endif
        motion->motionFlags |= 2U;
    return 1;
}

#if defined(MOTN_UPDATE_EVALUATORS)
#undef MOTN_ADVANCE_ACTIVE_CLOCK
#undef MOTN_ADVANCE_PREVIOUS_CLOCK
#endif
#undef MOTN_CHECK_POSE_OR_RETURN
#undef MOTN_RUN_MOTION_CALLBACKS
