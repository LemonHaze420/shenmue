#include "s1/motion_secondary_pose_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_adjust_dc.h"
#include "s1/motion_clock_dc.h"
#include "s1/motion_evaluation_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_primary_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/task/char_dc.h"

void MOTI_UpdateSecondaryMotion(MotionInformationPrefix *motion) {
    float ratio;
    if (motion->queuedSecondaryBlendSeed)
        --motion->queuedSecondaryBlendSeed;
    ratio = MOTN_CalculateBlendRatio(motion->secondaryBlendFramesPrevious - motion->queuedSecondaryBlendSeed, motion->secondaryBlendFramesPrevious);
    if (motion->motionFlags & 0x4000000U) {
        const float remaining = motion->secondaryEndFrame - motion->secondaryFrameTimer;
        if (remaining < ((float)(motion->secondaryBlendFramesPrevious)))
            ratio = MOTN_CalculateBlendRatio(((int32_t)(remaining + 1.0f)), motion->secondaryBlendFramesPrevious);
    } else if (motion->queuedSecondaryBlendCountdown) {
        ratio = MOTN_CalculateBlendRatio(motion->queuedSecondaryBlendCountdown, motion->secondaryBlendFramesPrevious);
    }
    MOTN_SetNodeInterpolation(1.0f - ratio, motion->secondaryNodes);
    if (!MOTN_GetAnimationFlag(motion->secondaryAnimationId)) {
        int32_t target;
        g_motnFrameCount = MOTN_GetFrameCountFromAnimId(motion->secondaryAnimationId);
        g_motnMirror = (motion->motionFlags & 0x100000U) != 0;
        g_motnEntityEuler = nullptr;
        Matrix4x4_Push(nullptr);
        njUnitMatrix(nullptr);
        MOTN_EvaluateSecondaryFCVPose(motion->secondaryFrameTimer, motion->secondaryNodes);
        Matrix4x4_Pop(1);
        if (!motion->sourceNodes)
            return;
        if (motion->secondaryNodes->interpolationAmount != 1.0f && MOTN_GetAnimationFlag(motion->currentAnimationId)) {
            const int32_t rightTwist = motion->rightHandTwistYaw;
            const int32_t leftTwist = motion->leftHandTwistYaw;
            motion->rightHandTwistYaw = 0;
            motion->leftHandTwistYaw = 0;
            MOTN_CaptureNodeEulerAngles(motion->secondaryNodes);
            motion->rightHandTwistYaw = rightTwist;
            motion->leftHandTwistYaw = leftTwist;
            return;
        }
        for (target = 1; target < 10; ++target) {
            MotionNodeRuntime *const node = MOTN_FindBranchNode(kMotionTrackedNodeIds[target], motion->sourceNodes);
            if (node) {
                motion->cachedTargetPositions[target] = node->effectorPosition;
                WorldToMatrixLocalPoint(&g_motnSecondaryAnchorFrame, &motion->cachedTargetPositions[target]);
            }
        }
        return;
    }
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    MOTN_EvaluateRawSecondaryPose(motion, motion->secondaryNodes);
    if (!MOTN_GetAnimationFlag(motion->currentAnimationId)) {
        MOTN_CaptureIKNodePositions(motion->secondaryNodes, ((int8_t)(motion->secondaryNodeCount)));
        if (motion->sourceNodes) {
            int32_t target;
            for (target = 1; target < 10; ++target) {
                MotionNodeRuntime *const node = MOTN_FindNode(kMotionTrackedNodeIds[target], motion->sourceNodes);
                if (node) {
                    motion->cachedTargetPositions[target] = node->effectorPosition;
                    WorldToMatrixLocalPoint(&g_motnSecondaryAnchorFrame, &motion->cachedTargetPositions[target]);
                }
            }
        }
    }
    Matrix4x4_Pop(1);
}

#endif
