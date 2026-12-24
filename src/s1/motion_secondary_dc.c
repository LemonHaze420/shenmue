#include "shenmue_dc.h"
#include "s1/motion_decode_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#include <string.h>

int32_t MOTN_TryPlaySecondaryMotion(MotionInformationPrefix *motion, uint16_t animationId, int16_t nodeId, float start, int32_t flags) {
    if (!motion)
        return 0;
    if (motion->secondaryAnimationId == animationId && motion->secondaryNodeId == nodeId && motion->secondaryStartFrame == start) {
        if (!(motion->motionFlags & 0x100000U)) {
            if (!flags)
                return 0;
        } else if (flags) {
            return 0;
        }
    }
    return MOTN_PlaySecondaryMotion(motion, animationId, nodeId, start, -1.0f, ((uint32_t)(flags)));
}

int32_t MOTN_PlaySecondaryMotion(MotionInformationPrefix *motion, uint16_t animationId, int16_t nodeId, float start, float end, uint32_t flags) {
    MotnAnimationHeader *animation;
    int16_t lookupAnimation;
    float previousTime;
    uint32_t mirrored;
    const SHEN_BYTE * lookup;

    g_pMotion = motion;
    if (motion->secondaryAnimationId) {
        motion->queuedSecondaryAnimationId = animationId;
        motion->queuedSecondaryNodeId = nodeId;
        motion->queuedSecondaryStartFrame = start;
        motion->queuedSecondaryEndFrame = end;
        motion->queuedSecondaryFlags = flags;
        motion->queuedSecondaryBlendFrames = motion->secondaryBlendFrames;
        motion->secondaryBlendFrames = 5;
        MOTN_RequestSecondaryMotionStop(motion);
        return 1;
    }
    if (!motion->cachedNodes)
        return 0;
    animation = MOTN_GetDataForAnimId(animationId);
    if (!animation) {
        animationId = 1;
        animation = MOTN_GetDataForAnimId(animationId);
    }
    motion->secondaryAnimationId = animationId;
    motion->secondaryNodeId = nodeId;
    lookup = MOTN_FindAnimationExtraRecord(motion->secondaryAnimationId, 1);
    lookupAnimation = 0;
    if (lookup)
        memcpy(&lookupAnimation, lookup + 2, sizeof(lookupAnimation));
    motion->secondaryLookupAnimationId = ((uint16_t)(lookupAnimation));
    motion->secondaryFrameCount = ((float)(MOTN_GetFrameCountFromAnimId(motion->secondaryAnimationId)));
    if (MOTN_FindAnimationExtraRecord(motion->secondaryAnimationId, 24))
        motion->secondaryFrameCount -= 0.0001f;
    motion->secondaryStartFrame = start;
    if (!(motion->secondaryFrameCount > motion->secondaryStartFrame))
        motion->secondaryStartFrame = motion->secondaryFrameCount - 1.0f;
    motion->secondaryFrameTimer = motion->secondaryStartFrame;
    motion->secondaryEndFrame = end;
    if (motion->secondaryStartFrame > motion->secondaryEndFrame || !(motion->secondaryFrameCount > motion->secondaryEndFrame))
        motion->secondaryEndFrame = motion->secondaryFrameCount - 1.0f;
    previousTime = motion->secondaryFrameTimer - motion->smoothedFrameDelta;
    motion->secondaryFrameTimerReference = previousTime < 0.0f ? -1.0f : previousTime;
    motion->secondaryBlendTime = 0.0f;
    motion->secondaryBlendTimeReference = 0.0f;
    motion->queuedSecondaryBlendSeed = motion->secondaryBlendFrames;
    motion->secondaryBlendFramesPrevious = motion->secondaryBlendFrames;
    motion->secondaryNodeCount = ((uint8_t)(kMotionRigData[motion->basePoseTemplateIndex].nodeCount));
    if (!motion->secondaryNodes)
        AllocateMotionNodes(&(motion->secondaryNodes), &(motion->secondaryNodesCookie), nullptr);
    mirrored = MOTN_FindAnimationExtraRecord(animationId, 19) ? 1U : 0U;
    if (flags == mirrored)
        motion->motionFlags &= ~0x100000U;
    else
        motion->motionFlags |= 0x100000U;
    if (!(animation->sourceRig & 0x8000U)) {
        MOTN_BindAnimationChannels(motion->secondaryNodes, animation, motion->basePoseTemplateIndex, ((MotnKeyframeChannel *)(motion->secondaryNodesCookie)));
        if (motion->motionFlags & 0x100000U)
            MOTN_MirrorRigChannels(motion->secondaryNodeCount, motion->secondaryNodes);
    } else {
        const float targetHeight = kMotionRigData[motion->basePoseTemplateIndex].nodes[0].position.y;
        const float sourceHeight = kMotionRigData[animation->sourceRig & 0x7fffU].nodes[0].position.y;
        MOTN_InitializeRigNodes(motion->secondaryNodeCount, motion->secondaryNodes, motion->basePoseTemplateIndex, targetHeight / sourceHeight);
        MOTN_AssignRawChannelSlots(motion->secondaryNodes, motion->secondaryAnimationId);
    }
    motion->queuedSecondaryBlendCountdown = 0;
    motion->motionFlags &= ~0x4000000U;
    return 1;
}

void MOTN_RequestSecondaryMotionStop(MotionInformationPrefix *motion) {
    if (motion && !motion->headLookModeOverride && !motion->queuedSecondaryBlendCountdown) {
        motion->queuedSecondaryBlendCountdown = ((uint8_t)(motion->secondaryBlendFrames - 1U));
        motion->secondaryBlendFramesPrevious = motion->secondaryBlendFrames;
    }
}

void MOTI_ClearSecondaryNodes(MotionInformationPrefix *motion) {
    if (motion) {
        motion->secondaryAnimationId = 0;
        motion->secondaryNodeId = 0;
        MOTN_FreeNodesAndMatrixPool(&(motion->secondaryNodes), &(motion->secondaryNodesCookie), nullptr);
        motion->sourceNodes = nullptr;
    }
}

#endif
