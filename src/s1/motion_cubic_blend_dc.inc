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
#if defined(SHENMUE_S1_SHC)
    MOTN_RestoreAnklePositions(motion->blendTargetNodes, motion->activeNodes);
#else
    MOTN_RestoreAnklePositions(((MotionNodeRuntime *)(motion->blendTargetNodes)));
#endif
    if (!(motion->blendFramesRemaining - 1))
        motion->motionFlags &= ~0x10000U;
    return 1;
}
