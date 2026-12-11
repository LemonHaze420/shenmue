#include "shenmue_dc.h"
#include "s1/motion_primary_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_dc.h"
#include <string.h>

int32_t g_motionRestartedDuringBlend = 0;

void MOTN_CaptureIKNodePositions(MotionNodeRuntime *nodes, int32_t count) {
    int32_t index;
    for (index = 0; index < count; ++index) {
        if (nodes[index].templateParentOrMode == 4 || nodes[index].templateParentOrMode == 6) {
            nodes[index].effectorPosition.x = nodes[index].transform->rows[3].x;
            nodes[index].effectorPosition.y = nodes[index].transform->rows[3].y;
            nodes[index].effectorPosition.z = nodes[index].transform->rows[3].z;
        }
    }
}

int32_t MOTI_SetTransitionAnimation(MotionInformationPrefix *motion, uint16_t animationId) {
    const MotnAnimationHeader *animation = MOTN_GetDataForAnimId(animationId);
    if (!animation) {
        animationId = 1;
        animation = MOTN_GetDataForAnimId(1);
    }
    motion->lookupAnimationId = animationId;
    if (motion->motionFlags & 0x1000000U) {
        if (!(motion->motionFlags & 0x80U))
            motion->motionFlags &= ~0x80000U;
        else
            motion->motionFlags |= 0x80000U;
    } else {
        const bool mirrored = MOTN_FindAnimationExtraRecord(animationId, 19) != nullptr;
        if (((bool)(motion->motionFlags & 0x80U)) == mirrored)
            motion->motionFlags &= ~0x80000U;
        else
            motion->motionFlags |= 0x80000U;
    }
    if (animation->sourceRig & 0x8000U)
        return 2;
    motion->secondaryBlendCountdown = ((uint8_t)(kMotionRigData[motion->basePoseTemplateIndex].nodeCount));
    if (!motion->transitionNodes)
        AllocateMotionNodes(&(motion->transitionNodes), &(motion->transitionNodesCookie), nullptr);
    MOTN_BindAnimationChannels(motion->transitionNodes, animation, motion->basePoseTemplateIndex, ((MotnKeyframeChannel *)(motion->transitionNodesCookie)));
    if (motion->motionFlags & 0x80000U)
        MOTN_MirrorRigChannels(((int8_t)(motion->secondaryBlendCountdown)), motion->transitionNodes);
    return 0;
}

int32_t MOTI_StartPrimaryAnimation(MotionInformationPrefix *motion, uint16_t animationId) {
    int16_t lookupAnimation;
    float reference;
    const MotnAnimationHeader *animation;
    const SHEN_BYTE *lookup;
    void *oldActiveCookie;
    MotionNodeRuntime *oldActiveNodes;
    g_pMotion = motion;
    motion->previousFrameReference = motion->previousMotionRate;
    motion->previousRootFrameReference = motion->previousMotionRate;
    motion->previousFrameTimer = motion->cameraPresetMetric;
    motion->previousStartFrame = motion->primaryStartFrame;
    motion->previousEndFrame = motion->primaryEndFrame;
    motion->previousFrameOffset = motion->primaryTimeOffset;
    motion->requestedAnimationId = motion->currentAnimationId;
    motion->previousMotionRate = -1.0f;
    motion->cameraPresetMetric = 0.0f;
    motion->secondaryPlaybackRate = motion->previousPlaybackRate;
    motion->rootBlendScratch = motion->previousRootReferencePosition;
    if (motion->motionFlags & 0x20000U)
        motion->motionFlags |= 0x40000U;
    else
        motion->motionFlags &= ~0x40000U;
    if (motion->previousAnimationId == 0xffffU)
        motion->motionStateFlags |= 0x1000U;
    else
        motion->motionStateFlags &= ~0x1000U;
    if (!MOTN_GetDataForAnimId(animationId))
        animationId = 1;
    motion->currentAnimationId = animationId;
    animation = MOTN_GetDataForAnimId(motion->currentAnimationId);
    lookup = MOTN_FindAnimationExtraRecord(motion->currentAnimationId, 1);
    lookupAnimation = 0;
    if (lookup)
        memcpy(&lookupAnimation, lookup + 2, sizeof(lookupAnimation));
    motion->previousAnimationId = ((uint16_t)(lookupAnimation));
    motion->primaryFrameCount = ((float)(MOTN_GetFrameCountFromAnimId(motion->currentAnimationId)));
    if (MOTN_FindAnimationExtraRecord(motion->currentAnimationId, 24))
        motion->primaryFrameCount -= 0.0001f;
    motion->primaryTimeOffset = 0.0f;
    motion->primaryStartFrame = motion->frameAccumulator;
    if (!(motion->primaryFrameCount > motion->primaryStartFrame))
        motion->primaryStartFrame = motion->primaryFrameCount - 1.0f;
    motion->primaryEndFrame = motion->endFrame;
    if (motion->primaryEndFrame == 0.0f || !(motion->primaryFrameCount > motion->primaryEndFrame))
        motion->primaryEndFrame = motion->primaryFrameCount - 1.0f;
    motion->cameraPresetMetric = motion->motionFlags & 0x20U ? motion->primaryEndFrame : motion->primaryStartFrame;
    reference = motion->cameraPresetMetric - motion->playbackRate;
    motion->previousMotionRate = reference < 0.0f ? -1.0f : reference;
    motion->frameAccumulator = 0.0f;
    motion->endFrame = 0.0f;
    oldActiveCookie = motion->activeNodesCookie;
    motion->activeNodesCookie = motion->blendTargetNodesCookie;
    motion->blendTargetNodesCookie = oldActiveCookie;
    oldActiveNodes = motion->cachedNodes;
    motion->cachedNodes = motion->blendTargetNodes;
    motion->blendTargetNodes = oldActiveNodes;
    motion->secondaryNodeState = motion->primaryNodeState;
    motion->primaryNodeState = ((uint8_t)(kMotionRigData[motion->basePoseTemplateIndex].nodeCount));
    motion->previousRootOffsetPosition = motion->rootOffsetPosition;
    motion->requestedInterpolationMode = motion->blendMode;
    if (!(motion->motionFlags & 0x40U) || (motion->motionFlags & 0x10000000U) || !motion->secondaryNodeState) {
        motion->motionFlags &= ~0x10000U;
    } else {
        if (motion->motionFlags & 0x10000U) {
            g_motionRestartedDuringBlend = 1;
            motion->requestedInterpolationMode = 1;
            if (!MOTN_GetAnimationFlag(motion->requestedAnimationId) && !MOTN_GetAnimationFlag(motion->currentAnimationId)) {
                MotionNodeRuntime *root;
                MOTN_CaptureIKNodePositions(motion->blendTargetNodes, ((int8_t)(motion->secondaryNodeState)));
                root = MOTN_FindNode(6, motion->blendTargetNodes);
                if (root)
                    root->effectorPosition = g_pMotion->rootOffsetPosition;
            }
            if (MOTN_GetAnimationFlag(motion->requestedAnimationId) && MOTN_GetAnimationFlag(motion->currentAnimationId))
                MOTN_CaptureNodeEulerAngles(motion->blendTargetNodes);
        }
        if (MOTN_GetAnimationFlag(motion->requestedAnimationId) && !MOTN_GetAnimationFlag(motion->currentAnimationId)) {
            MotionNodeRuntime *root;
            MOTN_CaptureIKNodePositions(motion->blendTargetNodes, ((int8_t)(motion->secondaryNodeState)));
            root = MOTN_FindNode(6, motion->blendTargetNodes);
            if (root)
                root->effectorPosition = g_pMotion->worldTargets[2] ? *g_pMotion->worldTargets[2] : g_pMotion->rootOffsetPosition;
        }
        if (!MOTN_GetAnimationFlag(motion->requestedAnimationId) && MOTN_GetAnimationFlag(motion->currentAnimationId))
            MOTN_CaptureNodeEulerAngles(motion->blendTargetNodes);
        motion->motionFlags |= 0x10000U;
        if (motion->requestedInterpolationMode == 2 || motion->requestedInterpolationMode == 3)
            motion->blendFramesTotal = ((uint16_t)(((int32_t)((motion->previousEndFrame - motion->previousFrameTimer) / motion->secondaryPlaybackRate))));
        else
            motion->blendFramesTotal = motion->blendFrameCount;
    }
    motion->motionFlags &= ~0x10000000U;
    motion->blendFramesRemaining = motion->blendFramesTotal;
    motion->nextRootRotation = motion->previousRootRotation;
    motion->turnEulerParameters[4] = motion->turnEulerParameters[7];
    motion->turnEulerParameters[5] = motion->turnEulerParameters[8];
    motion->turnEulerParameters[6] = motion->turnEulerParameters[9];
    motion->turnEulerParameters[1] = motion->pendingTurnPitch;
    motion->turnEulerParameters[2] = motion->pendingTurnYaw;
    motion->turnEulerParameters[3] = motion->turnEulerParameters[0];
    motion->pendingTurnPitch = 0;
    motion->pendingTurnYaw = 0;
    motion->turnEulerParameters[0] = 0;
    if (motion->motionFlags & 0x1000000U) {
        if (!(motion->motionFlags & 0x80U))
            motion->motionFlags &= ~0x20000U;
        else
            motion->motionFlags |= 0x20000U;
    } else {
        const bool mirrored = MOTN_FindAnimationExtraRecord(motion->currentAnimationId, 19) != nullptr;
        if (((bool)(motion->motionFlags & 0x80U)) == mirrored)
            motion->motionFlags &= ~0x20000U;
        else
            motion->motionFlags |= 0x20000U;
    }
    if (animation->sourceRig & 0x8000U) {
        float targetHeight;
        float sourceHeight;
        motion->motionFlags |= 0x1000U;
        targetHeight = kMotionRigData[motion->basePoseTemplateIndex].nodes[0].position.y;
        sourceHeight = kMotionRigData[animation->sourceRig & 0x7fffU].nodes[0].position.y;
        MOTN_InitializeRigNodes(((int8_t)(motion->primaryNodeState)), motion->cachedNodes, motion->basePoseTemplateIndex, targetHeight / sourceHeight);
        MOTN_AssignRawChannelSlots(motion->cachedNodes, motion->currentAnimationId);
        return 2;
    }
    motion->motionFlags &= ~0x1000U;
    MOTN_BindAnimationChannels(motion->cachedNodes, animation, motion->basePoseTemplateIndex, ((MotnKeyframeChannel *)(motion->activeNodesCookie)));
    if (motion->motionFlags & 0x20000U)
        MOTN_MirrorRigChannels(((int8_t)(motion->primaryNodeState)), motion->cachedNodes);
    motion->motionFlags &= ~1U;
    return 0;
}

#endif
