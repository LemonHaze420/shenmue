int32_t PlayMotionForRyo(MotionInformationWork *motion, uint16_t animationId) {
    bool deferred;
    bool mirrored;
    Vector3i turn;
    float start;
    float end;
    float forced;
    int32_t result;
    deferred = false;
    if (animationId) {
        if (!(motion->rootAngleFlags & 0x800000U) &&
            (animationId == 735 || animationId == 1374 || animationId == 102 || animationId == 653 || animationId == 655 || animationId == 1194 ||
                animationId == 1195) &&
            (motion->motionFlags & 0x100U)) {
            MOTN_LoadTransitionNodes(motion, motion->walkBlendAnimId);
        } else if (motion->queuedBlendAnimId) {
            MOTN_LoadTransitionNodes(motion, motion->queuedBlendAnimId);
            motion->queuedBlendAnimId = 0;
        } else if (motion->transitionNodes) {
            MOTN_FreeNodesAndMatrixPool(&(motion->transitionNodes), &(motion->transitionNodesCookie), nullptr);
            motion->lookupAnimId = 0;
        }

        if (motion->blendMode == 8 && !motion->deferredPrimaryAnimId) {
            motion->deferredPrimaryAnimId = animationId;
            animationId = ((uint16_t)(kBasePoseMotionIds[motion->basePoseTemplateIndex]));
            mirrored = motion->motionFlags & 0x80U ? true : false;
            turn.x = motion->pendingTurnEulerDelta.x;
            turn.y = motion->pendingTurnEulerDelta.y;
            turn.z = motion->pendingTurnEulerDelta.z;
            motion->pendingTurnEulerDelta.x = 0;
            motion->pendingTurnEulerDelta.y = 0;
            motion->pendingTurnEulerDelta.z = 0;
            start = motion->scriptStartFrame;
            end = motion->scriptEndFrame;
            forced = motion->forcedFrameTime;
            motion->scriptStartFrame = 0.0f;
            motion->scriptEndFrame = 0.0f;
            motion->forcedFrameTime = -1.0f;
            deferred = true;
        }
        result = ApplyBasePose(motion, animationId);
        motion->pendingAnimId = 0;
        motion->motionFlags &= ~0x80U;
        if (deferred) {
            motion->pendingTurnEulerDelta.x = turn.x;
            motion->pendingTurnEulerDelta.y = turn.y;
            motion->pendingTurnEulerDelta.z = turn.z;
            if (mirrored)
                motion->motionFlags |= 0x80U;
            motion->scriptStartFrame = start;
            motion->scriptEndFrame = end;
            motion->forcedFrameTime = forced;
        }
        return result;
    }
    return motion->motionFlags & 0x1000U ? 1 : 0;
}

#if defined(SHENMUE_S1_SHC)
int32_t MOTN_TryPlayPrimaryMotion(MotionInformationWork *motion, uint16_t animationId) {
    if (animationId) {
        const int32_t result = ApplyBasePose(motion, animationId);
        motion->pendingAnimId = 0;
        return result;
    }
    if (motion->motionFlags & 0x1000U)
        return 1;
    return 0;
}
#endif

int32_t ApplyBasePose(MotionInformationWork *motion, uint16_t animationId) {
    const MotnAnimationHeader *animation;
    void *oldActiveNodes;
#if !defined(SHENMUE_S1_SHC)
    MotionNodeRuntime *previousNodes;
#endif
    bool mirrored;
    float frameCount;
    intptr_t oldActiveCookie;
    g_pMotion = motion;
    g_motnBasePoseOnly = 1;
    motion->previousFrameTimerRef = motion->frameTimerRef;
    motion->previousPlaybackRate2 = motion->frameTimerRef;
    motion->previousFrameTimer = motion->frameTimer;
    motion->previousFrameStart = motion->frameStart;
    motion->previousFrameEnd = motion->frameEnd;
    motion->previousResidualFrameTime = motion->residualFrameTime;
    motion->requestedAnimId = motion->currentAnimId;
    motion->frameTimerRef = -1.0f;
    motion->frameTimer = 0.0f;
    motion->smoothedFrameDelta = motion->previousPlaybackRate;
    motion->rootBlendScratch[0] = motion->previousRootPreTranslate.x;
    motion->rootBlendScratch[1] = motion->previousRootPreTranslate.y;
    motion->rootBlendScratch[2] = motion->previousRootPreTranslate.z;
    if ((motion->motionFlags & 0x20000U) && g_motnBasePoseOnly)
        motion->motionFlags |= 0x40000U;
    else
        motion->motionFlags &= ~0x40000U;
    if (motion->previousAnimId == 0xffffU)
        motion->rootAngleFlags |= 0x1000U;
    else
        motion->rootAngleFlags &= ~0x1000U;
    if (!MOTN_GetDataForAnimId(animationId))
        animationId = ((uint16_t)(kBasePoseMotionIds[motion->basePoseTemplateIndex]));
    motion->currentAnimId = animationId;
    animation = MOTN_GetDataForAnimId(motion->currentAnimId);
#if defined(SHENMUE_S1_SHC)
    motion->previousAnimId = MOTN_GetChainedAnimationId(motion->currentAnimId);
#else
    {
        const SHEN_BYTE *chained = MOTN_FindAnimationExtraRecord(motion->currentAnimId, 1);
        uint16_t chainedAnimation = 0;
        if (chained)
            memcpy(&chainedAnimation, chained + 2, sizeof(chainedAnimation));
        motion->previousAnimId = chainedAnimation;
    }
#endif
    frameCount = ((float)(MOTN_GetFrameCountFromAnimId(motion->currentAnimId)));
    if (motnGetRootMotionEndMarker(motion->currentAnimId))
        frameCount -= 0.0001f;
    motion->residualFrameTime = 0.0f;
    motion->frameStart = motion->scriptStartFrame;
    if (!(frameCount > motion->frameStart))
        motion->frameStart = frameCount - 1.0f;
    motion->frameEnd = motion->scriptEndFrame;
    if (motion->frameEnd == 0.0f || !(frameCount > motion->frameEnd))
        motion->frameEnd = frameCount - 1.0f;
    motion->frameTimer = motion->motionFlags & 0x20U ? motion->frameEnd : motion->frameStart;
    if (!(motion->frameTimer - motion->playbackRate < 0.0f))
        motion->frameTimerRef = motion->frameTimer - motion->playbackRate;
    else
        motion->frameTimerRef = -1.0f;
    motion->scriptStartFrame = 0.0f;
    motion->scriptEndFrame = 0.0f;
    oldActiveCookie = motion->blendTargetNodesCookie;
    motion->blendTargetNodesCookie = motion->activeNodesCookie;
    motion->activeNodesCookie = oldActiveCookie;
    oldActiveNodes = motion->blendTargetNodes;
    motion->blendTargetNodes = motion->activeNodes;
    motion->activeNodes = oldActiveNodes;
    motion->previousRootOffsetPosition.x = motion->rootOffsetPosition.x;
    motion->previousRootOffsetPosition.y = motion->rootOffsetPosition.y;
    motion->previousRootOffsetPosition.z = motion->rootOffsetPosition.z;
    motion->requestedInterpolationMode = motion->blendMode;
    if (motion->blendMode == 11 && !g_motnCubicScratch)
        motion->requestedInterpolationMode = 1;
#if defined(SHENMUE_S1_SHC)
#define MOTN_PREVIOUS_NODES(m) ((MotionNodeRuntime *)(m)->blendTargetNodes)
#else
    previousNodes = ((MotionNodeRuntime *)(motion->blendTargetNodes));
#define MOTN_PREVIOUS_NODES(m) previousNodes
#endif
    if (!(motion->motionFlags & 0x40U) || (motion->motionFlags & 0x10000000U) || MOTN_PREVIOUS_NODES(motion)->nodeId == -1) {
        motion->motionFlags &= ~0x10000U;
    } else {
        if (motion->motionFlags & 0x10000U) {
            g_motnIgnoreArmIK = 1;
            motion->requestedInterpolationMode = 1;
            if (!MOTN_GetAnimationFlag(motion->requestedAnimId) && !MOTN_GetAnimationFlag(motion->currentAnimId)) {
                MotionNodeRuntime *look;
                MOTN_CaptureIKNodePositions(MOTN_PREVIOUS_NODES(motion));
                look = MOTN_FindNode(6, MOTN_PREVIOUS_NODES(motion));
                if (look) {
                    look->effectorPosition.x = g_pMotion->rootOffsetPosition.x;
                    look->effectorPosition.y = g_pMotion->rootOffsetPosition.y;
                    look->effectorPosition.z = g_pMotion->rootOffsetPosition.z;
                }
            }
            if (MOTN_GetAnimationFlag(motion->requestedAnimId) && MOTN_GetAnimationFlag(motion->currentAnimId))
                MOTN_CaptureNodeEulerAngles(MOTN_PREVIOUS_NODES(motion));
        }
        if (MOTN_GetAnimationFlag(motion->requestedAnimId) && !MOTN_GetAnimationFlag(motion->currentAnimId)) {
            MotionNodeRuntime *look;
            MOTN_CaptureIKNodePositions(MOTN_PREVIOUS_NODES(motion));
            look = MOTN_FindNode(6, MOTN_PREVIOUS_NODES(motion));
            if (look) {
                if (g_pMotion->worldTargets[2]) {
                    look->effectorPosition.x = g_pMotion->worldTargets[2]->x;
                    look->effectorPosition.y = g_pMotion->worldTargets[2]->y;
                    look->effectorPosition.z = g_pMotion->worldTargets[2]->z;
                } else {
                    look->effectorPosition.x = g_pMotion->rootOffsetPosition.x;
                    look->effectorPosition.y = g_pMotion->rootOffsetPosition.y;
                    look->effectorPosition.z = g_pMotion->rootOffsetPosition.z;
                }
            }
        }
        if (!MOTN_GetAnimationFlag(motion->requestedAnimId) && MOTN_GetAnimationFlag(motion->currentAnimId))
            MOTN_CaptureNodeEulerAngles(MOTN_PREVIOUS_NODES(motion));
        motion->motionFlags |= 0x10000U;
#if defined(MOTN_UPDATE_EVALUATORS)
        if ((int8_t)motion->requestedInterpolationMode == 2 || (int8_t)motion->requestedInterpolationMode == 3)
#else
        if (motion->requestedInterpolationMode == 2 || motion->requestedInterpolationMode == 3)
#endif
            motion->blendFramesTotal = ((uint16_t)(((int32_t)((motion->previousFrameEnd - motion->previousFrameTimer) / motion->smoothedFrameDelta))));
        else
            motion->blendFramesTotal = motion->blendFrameCount;
    }
#undef MOTN_PREVIOUS_NODES
    motion->motionFlags &= ~0x10000000U;
    motion->blendFramesRemaining = motion->blendFramesTotal;
    motion->nextEntityEuler.x = motion->previousEntityEuler.x;
    motion->nextEntityEuler.y = motion->previousEntityEuler.y;
    motion->nextEntityEuler.z = motion->previousEntityEuler.z;
    motion->previousTurnEulerDelta.x = motion->lastTurnEulerDelta.x;
    motion->previousTurnEulerDelta.y = motion->lastTurnEulerDelta.y;
    motion->previousTurnEulerDelta.z = motion->lastTurnEulerDelta.z;
    motion->activeTurnEulerDelta.x = motion->pendingTurnEulerDelta.x;
    motion->activeTurnEulerDelta.y = motion->pendingTurnEulerDelta.y;
    motion->activeTurnEulerDelta.z = motion->pendingTurnEulerDelta.z;
    motion->pendingTurnEulerDelta.x = 0;
    motion->pendingTurnEulerDelta.y = 0;
    motion->pendingTurnEulerDelta.z = 0;
    mirrored = (motion->motionFlags & 0x1000000U) ?
        (motion->motionFlags & 0x80U) != 0 :
        ((motion->motionFlags & 0x80U) != 0) != (MOTN_FindAnimationExtraRecord(motion->currentAnimId, 19) != nullptr);
    if (mirrored)
        motion->motionFlags |= 0x20000U;
    else
        motion->motionFlags &= ~0x20000U;
    if (animation->sourceRig & 0x8000U) {
#if defined(SHENMUE_S1_SHC)
        motion->motionFlags |= 0x1000U;
        MOTN_InitializeRigNodes(((MotionNodeRuntime *)(motion->activeNodes)), motion->basePoseTemplateIndex, ((MotionNodeRuntime *)(motion->blendTargetNodes)),
            kMotionRigData[motion->basePoseTemplateIndex].nodes[0].position.y / kMotionRigData[animation->sourceRig & 0x7fffU].nodes[0].position.y);
#else
        float scale;
        motion->motionFlags |= 0x1000U;
        scale = kMotionRigRootHeights[motion->basePoseTemplateIndex] / kMotionRigRootHeights[animation->sourceRig & 0x7fffU];
        MOTN_InitializeRigNodes(((MotionNodeRuntime *)(motion->activeNodes)), motion->basePoseTemplateIndex, ((MotionNodeRuntime *)(motion->blendTargetNodes)), scale);
#endif
        MOTN_AssignRawChannelSlots(((MotionNodeRuntime *)(motion->activeNodes)), motion->currentAnimId);
        return 2;
    }
    motion->motionFlags &= ~0x1000U;
    MOTN_BindAnimationChannels(((MotionNodeRuntime *)(motion->activeNodes)), animation, motion->basePoseTemplateIndex,
        ((MotnKeyframeChannel *)(motion->activeNodesCookie)), ((MotionNodeRuntime *)(motion->blendTargetNodes)));
    if (motion->motionFlags & 0x20000U)
        MOTN_MirrorRigChannels(((MotionNodeRuntime *)(motion->activeNodes)));
    motion->motionFlags &= ~1U;
    return 0;
}

int32_t MOTN_LoadTransitionNodes(MotionInformationWork *motion, uint16_t animationId) {
#if !defined(SHENMUE_S1_SHC)
    bool mirrored;
#endif
    const MotnAnimationHeader *animation = MOTN_GetDataForAnimId(animationId);
    if (!animation) {
        animationId = 1;
        animation = MOTN_GetDataForAnimId(1);
    }
    motion->lookupAnimId = animationId;
#if defined(SHENMUE_S1_SHC)
    if (motion->motionFlags & 0x1000000U) {
        if (!(motion->motionFlags & 0x80U))
            motion->motionFlags &= ~0x80000U;
        else
            motion->motionFlags |= 0x80000U;
    } else {
        const int32_t mirrored = MOTN_FindAnimationExtraRecord(animationId, 19) != nullptr;
        if (((motion->motionFlags & 0x80U) ? 1 : 0) != mirrored)
            motion->motionFlags |= 0x80000U;
        else
            motion->motionFlags &= ~0x80000U;
    }
#else
    mirrored = (motion->motionFlags & 0x1000000U) ?
        (motion->motionFlags & 0x80U) != 0 :
        ((motion->motionFlags & 0x80U) != 0) != (MOTN_FindAnimationExtraRecord(animationId, 19) != nullptr);
    motion->motionFlags = mirrored ? motion->motionFlags | 0x80000U : motion->motionFlags & ~0x80000U;
#endif
    if (animation->sourceRig & 0x8000U)
        return 2;
    if (!motion->transitionNodes) {
        AllocateMotionNodes_void_intptr_t_void(&(motion->transitionNodes), &(motion->transitionNodesCookie), nullptr);
        ((MotionNodeRuntime *)(motion->transitionNodes))->nodeId = -1;
    }
    MOTN_BindAnimationChannels(((MotionNodeRuntime *)(motion->transitionNodes)), animation, motion->basePoseTemplateIndex,
        ((MotnKeyframeChannel *)(motion->transitionNodesCookie)), ((MotionNodeRuntime *)(motion->blendTargetNodes)));
    if (motion->motionFlags & 0x80000U)
        MOTN_MirrorRigChannels(((MotionNodeRuntime *)(motion->transitionNodes)));
    return 0;
}
