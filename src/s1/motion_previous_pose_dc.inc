int32_t MOTN_EvaluatePreviousPoseBlend(MotionInformationWork *motion) {
#if !defined(MOTN_UPDATE_EVALUATORS)
    float delta;
#endif
    MOTN_EvaluatePose(motion, 0, 0);
    MOTN_EvaluatePose(motion, 1, 1);
    MOTN_CHECK_POSE_OR_RETURN(motion);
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
#if defined(SHENMUE_S1_SHC)
    MOTN_SetNodeInterpolation(motion->blendTargetNodes,
        MOTN_CalculateBlendRatio(motion->blendFramesTotal - motion->blendFramesRemaining, motion->blendFramesTotal));
#else
    MOTN_SetNodeInterpolation(MOTN_CalculateBlendRatio(motion->blendFramesTotal - motion->blendFramesRemaining, motion->blendFramesTotal),
        ((MotionNodeRuntime *)(motion->blendTargetNodes)));
#endif
    g_motnEntityEuler = &motion->entityEuler;
    g_motnNextEntityEuler = &motion->nextEntityEuler;
    MOTN_RUN_MOTION_CALLBACKS(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(((MotionNodeRuntime *)(motion->blendTargetNodes)), ((MotionNodeRuntime *)(motion->activeNodes)));
    MOTN_ApplyBlendedHierarchyTransform(((MotionNodeRuntime *)(motion->activeNodes)), ((MotionNodeRuntime *)(motion->blendTargetNodes)));
#if defined(SHENMUE_S1_SHC)
    MOTN_RestoreAnklePositions(motion->blendTargetNodes, motion->activeNodes);
#else
    MOTN_RestoreAnklePositions(((MotionNodeRuntime *)(motion->blendTargetNodes)));
#endif
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
#if defined(MOTN_UPDATE_EVALUATORS)
    if (motion->interpolationMode == 2) {
        MOTN_ADVANCE_PREVIOUS_CLOCK(motion, 0);
    } else if (motion->interpolationMode == 5 || motion->interpolationMode == 9) {
        MOTN_ADVANCE_PREVIOUS_CLOCK(motion, motion->rootAngleFlags & 0x1000U);
    } else if (motion->interpolationMode == 6) {
        if (MOTN_ADVANCE_PREVIOUS_CLOCK(motion, motion->rootAngleFlags & 0x1000U)) {
#else
    if (motion->interpolationMode == 2) {
        delta = motion->smoothedFrameDelta;
        MOTN_SCALE_FRAME_DELTA(delta);
        MOTN_AdvanceFrameTimer(&motion->previousFrameTimer, &motion->previousFrameTimerRef, &motion->previousResidualFrameTime, 0, motion->motionFlags & 0x20U,
            motnGetRootMotionEndMarker(motion->requestedAnimId), motion->previousFrameStart, motion->previousFrameEnd, delta);
    } else if (motion->interpolationMode == 5 || motion->interpolationMode == 9) {
        delta = motion->smoothedFrameDelta;
        MOTN_SCALE_FRAME_DELTA(delta);
        MOTN_AdvanceFrameTimer(&motion->previousFrameTimer, &motion->previousFrameTimerRef, &motion->previousResidualFrameTime,
            motion->rootAngleFlags & 0x1000U, motion->motionFlags & 0x20U, motnGetRootMotionEndMarker(motion->requestedAnimId), motion->previousFrameStart,
            motion->previousFrameEnd, delta);
    } else if (motion->interpolationMode == 6) {
        delta = motion->smoothedFrameDelta;
        MOTN_SCALE_FRAME_DELTA(delta);
        if (MOTN_AdvanceFrameTimer(&motion->previousFrameTimer, &motion->previousFrameTimerRef, &motion->previousResidualFrameTime,
                motion->rootAngleFlags & 0x1000U, motion->motionFlags & 0x20U, motnGetRootMotionEndMarker(motion->requestedAnimId), motion->previousFrameStart,
                motion->previousFrameEnd, delta)) {
#endif
            motion->rootBlendScratch[0] = ((MotionNodeRuntime *)(motion->blendTargetNodes))->effectorPosition.x;
            motion->rootBlendScratch[2] = ((MotionNodeRuntime *)(motion->blendTargetNodes))->effectorPosition.z;
        }
    }
    return 1;
}
