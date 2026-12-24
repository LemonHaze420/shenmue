#include "s1/motion_pending_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

int32_t MOTI_ResolvePendingAnimation(MotionInformationPrefix *motion, uint16_t animationId) {
    bool defer;
    bool mirrored;
    Vector3i turn;
    float start;
    float end;
    int32_t result;
    if (!animationId)
        return motion->motionFlags & 0x1000U ? 1 : 0;
    if ((animationId == 0x2df || animationId == 0x55e || animationId == 0x66 || animationId == 0x28d || animationId == 0x28f || animationId == 0x4aa ||
            animationId == 0x4ab) &&
        (motion->motionFlags & 0x100U)) {
        MOTI_SetTransitionAnimation(motion, motion->walkBlendAnimationId);
    } else if (motion->queuedBlendAnimationId) {
        MOTI_SetTransitionAnimation(motion, motion->queuedBlendAnimationId);
        motion->queuedBlendAnimationId = 0;
    } else if (motion->transitionNodes) {
        MOTN_FreeNodesAndMatrixPool(&(motion->transitionNodes), &(motion->transitionNodesCookie), nullptr);
        motion->secondaryBlendCountdown = 0;
        motion->lookupAnimationId = 0;
    }
    defer = false;

    if (motion->blendMode == 8 && !motion->deferredAnimationId) {
        motion->deferredAnimationId = animationId;
        animationId = kMotionBasePoseAnimations[motion->basePoseTemplateIndex];
        mirrored = (motion->motionFlags & 0x80U) != 0;
        defer = true;
        {
    turn.x = motion->pendingTurnPitch;
    turn.y = motion->pendingTurnYaw;
    turn.z = motion->turnEulerParameters[0];
}
        motion->pendingTurnPitch = 0;
        motion->pendingTurnYaw = 0;
        motion->turnEulerParameters[0] = 0;
        start = motion->frameAccumulator;
        end = motion->endFrame;
        motion->frameAccumulator = 0.0f;
        motion->endFrame = 0.0f;
    }
    result = MOTI_StartPrimaryAnimation(motion, animationId);
    motion->pendingAnimationId = 0;
    motion->motionFlags &= ~0x80U;
    if (defer) {
        motion->pendingTurnPitch = turn.x;
        motion->pendingTurnYaw = turn.y;
        motion->turnEulerParameters[0] = turn.z;
        if (mirrored)
            motion->motionFlags |= 0x80U;
        motion->frameAccumulator = start;
        motion->endFrame = end;
    }
    return result;
}

int32_t MOTI_ApplyPrimaryAnimation(MotionInformationPrefix *motion, uint16_t animationId) {
    int32_t result;
    if (!animationId)
        return motion->motionFlags & 0x1000U ? 1 : 0;
    result = MOTI_StartPrimaryAnimation(motion, animationId);
    motion->pendingAnimationId = 0;
    return result;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint16_t kMotionBasePoseAnimations[21] = {
    594, 602, 762, 595, 596, 597, 600, 598, 599, 600, 600, 600, 601, 594, 601, 656, 814, 815, 832, 1000, 1405};
#endif
