#include "shenmue_dc.h"
#include "s1/motion_primary_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/startup_assets_dc.h"
#include <string.h>

void MOTN_CaptureIKNodePositions(MotionNodeRuntime *nodes) {
    if (nodes->nodeId == -1)
        return;
    if ((nodes->templateParentOrMode & 5U) == 4U) {
        float *dst = &nodes->effectorPosition.x;
        const float *src = &nodes->transform->rows[3].x;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst = *src;
    }
    MOTN_CaptureIKNodePositions(nodes + 1);
}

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

int32_t ApplyBasePose(MotionInformationWork *motion, uint16_t animationId) {
    const MotnAnimationHeader *animation;
    const SHEN_BYTE *chained;
    void *oldActiveNodes;
    MotionNodeRuntime *previousNodes;
    bool mirrored;
    uint16_t chainedAnimation;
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
    chained = MOTN_FindAnimationExtraRecord(motion->currentAnimId, 1);
    chainedAnimation = 0;
    if (chained)
        memcpy(&chainedAnimation, chained + 2, sizeof(chainedAnimation));
    motion->previousAnimId = chainedAnimation;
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
    if (motion->frameTimer - motion->playbackRate < 0.0f)
        motion->frameTimerRef = -1.0f;
    else
        motion->frameTimerRef = motion->frameTimer - motion->playbackRate;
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
    previousNodes = ((MotionNodeRuntime *)(motion->blendTargetNodes));
    if (!(motion->motionFlags & 0x40U) || (motion->motionFlags & 0x10000000U) || previousNodes->nodeId == -1) {
        motion->motionFlags &= ~0x10000U;
    } else {
        if (motion->motionFlags & 0x10000U) {
            g_motnIgnoreArmIK = 1;
            motion->requestedInterpolationMode = 1;
            if (!MOTN_GetAnimationFlag(motion->requestedAnimId) && !MOTN_GetAnimationFlag(motion->currentAnimId)) {
                MotionNodeRuntime *look;
                MOTN_CaptureIKNodePositions(previousNodes);
                look = MOTN_FindNode(6, previousNodes);
                if (look) {
                    look->effectorPosition.x = g_pMotion->rootOffsetPosition.x;
                    look->effectorPosition.y = g_pMotion->rootOffsetPosition.y;
                    look->effectorPosition.z = g_pMotion->rootOffsetPosition.z;
                }
            }
            if (MOTN_GetAnimationFlag(motion->requestedAnimId) && MOTN_GetAnimationFlag(motion->currentAnimId))
                MOTN_CaptureNodeEulerAngles(previousNodes);
        }
        if (MOTN_GetAnimationFlag(motion->requestedAnimId) && !MOTN_GetAnimationFlag(motion->currentAnimId)) {
            MotionNodeRuntime *look;
            MOTN_CaptureIKNodePositions(previousNodes);
            look = MOTN_FindNode(6, previousNodes);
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
            MOTN_CaptureNodeEulerAngles(previousNodes);
        motion->motionFlags |= 0x10000U;
        if (motion->requestedInterpolationMode == 2 || motion->requestedInterpolationMode == 3)
            motion->blendFramesTotal = ((uint16_t)(((int32_t)((motion->previousFrameEnd - motion->previousFrameTimer) / motion->smoothedFrameDelta))));
        else
            motion->blendFramesTotal = motion->blendFrameCount;
    }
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
    motion->pendingTurnEulerDelta.x = motion->pendingTurnEulerDelta.y = motion->pendingTurnEulerDelta.z = 0;
    mirrored = (motion->motionFlags & 0x1000000U) ?
        (motion->motionFlags & 0x80U) != 0 :
        ((motion->motionFlags & 0x80U) != 0) != (MOTN_FindAnimationExtraRecord(motion->currentAnimId, 19) != nullptr);
    if (mirrored)
        motion->motionFlags |= 0x20000U;
    else
        motion->motionFlags &= ~0x20000U;
    if (animation->sourceRig & 0x8000U) {
        float scale;
        motion->motionFlags |= 0x1000U;
        scale = kMotionRigRootHeights[motion->basePoseTemplateIndex] / kMotionRigRootHeights[animation->sourceRig & 0x7fffU];
        MOTN_InitializeRigNodes(((MotionNodeRuntime *)(motion->activeNodes)), motion->basePoseTemplateIndex, ((MotionNodeRuntime *)(motion->blendTargetNodes)), scale);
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
    bool mirrored;
    const MotnAnimationHeader *animation = MOTN_GetDataForAnimId(animationId);
    if (!animation) {
        animationId = 1;
        animation = MOTN_GetDataForAnimId(1);
    }
    motion->lookupAnimId = animationId;
    mirrored = (motion->motionFlags & 0x1000000U) ?
        (motion->motionFlags & 0x80U) != 0 :
        ((motion->motionFlags & 0x80U) != 0) != (MOTN_FindAnimationExtraRecord(animationId, 19) != nullptr);
    motion->motionFlags = mirrored ? motion->motionFlags | 0x80000U : motion->motionFlags & ~0x80000U;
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

#endif
