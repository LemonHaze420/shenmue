#include "s1/motion_update_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_adjust_dc.h"
#include "s1/motion_clock_dc.h"
#include "s1/motion_events_dc.h"
#include "s1/motion_pending_dc.h"
#include "s1/motion_twist_dc.h"

int32_t g_motionPreviousUpdateMode;

void MOTI_StorePreviousRootRotation(MotionInformationPrefix *motion) {
    motion->previousRootRotation = motion->rootRotation;
    motion->turnEulerParameters[7] = motion->turnEulerParameters[1];
    motion->turnEulerParameters[8] = motion->turnEulerParameters[2];
    motion->turnEulerParameters[9] = motion->turnEulerParameters[3];
}

int32_t MOTI_Update(MotionInformationPrefix *motion) {
    Vector3 view;
    int32_t rawMode;
    Vector3i rotation;
    Vector3i previousRotation;
    float firstSoundFrame;
    Vector3 rootPosition;
    float lastSoundFrame;
    if (!motion)
        return 0;
    g_pMotion = motion;
    if (motion->motionFlags & 0x1000000U)
        motion->clothModelWork = nullptr;
    motion->soundCommand = 0;
    g_motionRestartedDuringBlend = 0;
    if (!motion->cachedNodes)
        return 0;
    if (motion->pendingAnimationId == 0xffffU) {
        motion->motionFlags |= 0x10000000U;
        return 0;
    }
    if (MOTN_IsAnimationUnavailable(motion->pendingAnimationId))
        return 0;
    MOTN_CaptureTrackedNodePosition(motion);
    motion->motionStateFlags &= ~0x20U;
    if (motion->basePoseTemplateIndex != motion->previousBasePoseTemplateIndex) {
        int32_t rig;
        if (!(motion->motionFlags & 1U)) {
            if (!motion->pendingAnimationId)
                motion->pendingAnimationId = motion->currentAnimationId;
            motion->motionFlags |= 0x10000000U;
            motion->motionStateFlags |= 0x20U;
        }
        motion->previousBasePoseTemplateIndex = motion->basePoseTemplateIndex;
        rig = motion->basePoseTemplateIndex;
        if (rig == 16 || rig == 17 || rig == 18 || rig == 20)
            motion->motionStateFlags |= 0x80U;
        else
            motion->motionStateFlags &= ~0x80U;
    }
    motion->motionFlags &= ~0x202U;
    if (motion->motionStateFlags & 0x200000U) {
        const float amount = motion->handRotationBlendAmount + 0.0625f;
        motion->handRotationBlendAmount = amount > 1.0f ? 1.0f : amount;
    } else {
        const float amount = motion->handRotationBlendAmount + -0.0625f;
        motion->handRotationBlendAmount = amount < 0.0f ? 0.0f : amount;
    }
    motion->rootDisplacement.z = 0.0f;
    motion->rootDisplacement.y = 0.0f;
    motion->rootDisplacement.x = 0.0f;
    if (motion->poseEvaluationStage == 3) {
        motion->poseEvaluationSucceeded = ((uint8_t)(MT5_TestPrimaryClipSphere(&motion->rootReferencePosition, 2.0f)));
        if (!motion->poseEvaluationSucceeded) {
            motion->updateMode = 3;
            return 0;
        }
    }

    GetTranslation(&view);
    GetMatrix(&motion->rootTransformCache);
    if (!motion->pendingAnimationId && !MOTN_GetDataForAnimId(motion->currentAnimationId))
        motion->pendingAnimationId = 89;
    rawMode = MOTI_ResolvePendingAnimation(motion, motion->pendingAnimationId);
    {
MotionNodeRuntime *nodeSets[4] = {0};
    nodeSets[0] = motion->secondaryNodes;
    nodeSets[1] = motion->transitionNodes;
    nodeSets[2] = motion->blendTargetNodes;
    nodeSets[3] = motion->cachedNodes;
    {
    int32_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < (int32_t)(sizeof(nodeSets) / sizeof(nodeSets[0])); ++arrayIndex0) {
        MotionNodeRuntime * nodes = nodeSets[arrayIndex0];

        if (!nodes)
            continue;
        for (; nodes->nodeId != -1; ++nodes)
            nodes->bindFlags &= ~2U;
    
    }
}
    if (motion->motionFlags & 0x10000U) {
        if (!MOTN_GetDataForAnimId(motion->requestedAnimationId))
            motion->motionFlags &= ~0x10000U;
        if (motion->updateMode)
            motion->motionFlags &= ~0x10000U;
    }
    g_motionPreviousUpdateMode = ((int8_t)(motion->updateMode));
    motion->updateMode = 0;
    MOTI_ApplyRequestedFrame(motion);
    rotation = motion->rootRotation;
    if (motion->pendingTurnYaw) {
        Vector3i command = {0};
    command.x = motion->pendingTurnPitch;
    command.y = motion->pendingTurnYaw;
    command.z = motion->turnEulerParameters[0];
        MOTN_ApplyTurnCurve(motion->primaryStartFrame, motion->cameraPresetMetric, motion->primaryEndFrame, &command, &motion->rootRotation);
    }
    previousRotation = motion->nextRootRotation;
    if (motion->turnEulerParameters[5]) {
        Vector3i command = {0};
    command.x = motion->turnEulerParameters[4];
    command.y = motion->turnEulerParameters[5];
    command.z = motion->turnEulerParameters[6];
        MOTN_ApplyTurnCurve(motion->previousStartFrame, motion->previousFrameTimer, motion->previousEndFrame, &command, &motion->nextRootRotation);
    }
    firstSoundFrame = motion->primaryTimeOffset == 0.0f ? motion->cameraPresetMetric : motion->primaryStartFrame + motion->primaryTimeOffset;
    if (motion->motionFlags & 4U)
        motion->previousAnimationId = 0xffffU;
    if (motion->motionFlags & 0x1000000U)
        motion->previousMotionRate = -1.0f;
    if (!motion->secondaryAnimationId && motion->queuedSecondaryAnimationId) {
        motion->secondaryBlendFrames = motion->queuedSecondaryBlendFrames;
        MOTN_PlaySecondaryMotion(motion, motion->queuedSecondaryAnimationId, motion->queuedSecondaryNodeId, motion->queuedSecondaryStartFrame,
            motion->queuedSecondaryEndFrame, motion->queuedSecondaryFlags);
        motion->queuedSecondaryAnimationId = 0;
        motion->queuedSecondaryNodeId = 0;
        motion->queuedSecondaryStartFrame = 0.0f;
        motion->queuedSecondaryEndFrame = 0.0f;
        motion->queuedSecondaryFlags = 0;
    }
    if (motion->secondaryAnimationId) {
        if (!MOTN_GetDataForAnimId(motion->secondaryAnimationId))
            MOTI_ClearSecondaryNodes(motion);
        else
            MOTI_UpdateSecondaryMotion(motion);
    }
    if (!(motion->motionFlags & 0x10000U))
        motion->motionFlags &= ~0x40000000U;
    if (rawMode) {
        motion->poseEvaluationSucceeded = ((uint8_t)(MOTI_EvaluateRawPose(motion, rawMode)));
        if (!motion->poseEvaluationSucceeded) {
            if (((int8_t)(motion->poseEvaluationStage)) >= 2) {
                motion->updateMode = 2;
                return 0;
            }
            if (motion->poseEvaluationStage == 1)
                motion->updateMode = 1;
        }
    } else {
        int32_t evaluated;
        bool transition = false;
        if (motion->interpolationAmount != 0.0f) {
            const uint16_t animation = motion->currentAnimationId;
            if ((motion->motionFlags & 0x100U) &&
                (animation == 735 || animation == 1374 || animation == 102 || animation == 653 || animation == 655 || animation == 1194 || animation == 1195))
                transition = true;
            else if (motion->lookupAnimationId && motion->transitionNodes)
                transition = true;
        }
        if (transition) {
            motion->interpolationMode = 4;
            motion->motionFlags &= ~0x10000U;
        } else if (!(motion->motionFlags & 0x10000U) || !motion->secondaryNodeState) {
            motion->interpolationMode = 0;
        } else if (motion->requestedInterpolationMode == 4 && (!motion->lookupAnimationId || !motion->transitionNodes)) {
            motion->interpolationMode = 1;
        } else {
            motion->interpolationMode = motion->requestedInterpolationMode;
        }
        Matrix4x4_Push(nullptr);
        njUnitMatrix(nullptr);

        switch (motion->interpolationMode) {
        case 0:
            motion->motionFlags &= ~0x10000U;
            evaluated = MOTI_EvaluateActivePose(motion);
            break;
        case 1:
            evaluated = MOTI_EvaluateStandardBlend(motion);
            break;
        case 2:
            evaluated = MOTI_EvaluatePreviousPoseBlend(motion);
            break;
        case 3:
            evaluated = MOTI_EvaluateFrameCarryBlend(motion);
            break;
        case 4:
            evaluated = MOTI_EvaluateTransitionBlend(motion);
            break;
        case 5:
            evaluated = MOTI_EvaluateHeldFrameBlend(motion);
            break;
        case 6:
            evaluated = MOTI_EvaluateHeldRootBlend(motion);
            break;
        case 7:
            evaluated = MOTI_EvaluateCubicSequenceBlend(motion);
            break;
        case 8:
            evaluated = MOTI_EvaluateStandardBlend(motion);
            if (!(motion->motionFlags & 0x10000U) && motion->deferredAnimationId) {
                motion->pendingAnimationId = motion->deferredAnimationId;
                motion->deferredAnimationId = 0;
                motion->blendMode = 1;
            }
            break;
        case 9:
            evaluated = MOTI_EvaluateCubicPositionBlend(motion);
            break;
        case 10:
            evaluated = MOTI_EvaluateCubicRotationBlend(motion);
            break;
        default:
            evaluated = MOTI_EvaluateStandardBlend(motion);
        }
        Matrix4x4_Pop(1);
        if (!evaluated)
            return 0;
    }
    if (motion->secondaryAnimationId) {
        const int32_t compensate = MOTN_FindAnimationExtraRecord(motion->secondaryAnimationId, 24) != nullptr;
        if (MOTN_AdvanceFrameTimer(&motion->secondaryFrameTimer, &motion->secondaryFrameTimerReference, &motion->secondaryFrameOffset,
                motion->secondaryLookupAnimationId == 0xffffU, 0, compensate, motion->secondaryStartFrame, motion->secondaryEndFrame,
                motion->secondaryPlaybackRate)) {
            motion->motionFlags |= 0x200U;
            if (motion->motionFlags & 0x4000000U)
                MOTI_ClearSecondaryNodes(motion);
        }
        if (motion->queuedSecondaryBlendCountdown && !--motion->queuedSecondaryBlendCountdown)
            MOTI_ClearSecondaryNodes(motion);
    }
    {
const Matrix4x4 *const root = motion->cachedNodes->transform;
    {
    rootPosition.x = root->rows[3].x;
    rootPosition.y = root->rows[3].y;
    rootPosition.z = root->rows[3].z;
}
    Matrix4x4_TransformPoint(&rootPosition, &view);
    if (Vector3_CalcMagnitude(&view) < 10.0f) {
        const float blend = motion->handRotationBlend + 0.049999997f;
        motion->handRotationBlend = g_maxHandRotationBlend > blend ? blend : g_maxHandRotationBlend;
    } else {
        const float blend = motion->handRotationBlend + -0.049999997f;
        motion->handRotationBlend = blend < 0.0f ? 0.0f : blend;
    }
    if (motion->handRotationBlend > 0.0f) {
        MotionNodeRuntime *node = MOTN_FindNode(7, motion->cachedNodes);
        if (node && node->bindFlags & 2U)
            motion->rightHandTwistYaw = MOTN_ApplyHandTwist(node, motion->handRotationBlend);
        node = MOTN_FindNode(13, motion->cachedNodes);
        if (node && node->bindFlags & 2U)
            motion->leftHandTwistYaw = MOTN_ApplyHandTwist(node, motion->handRotationBlend);
    } else {
        motion->rightHandTwistYaw = 0;
        motion->leftHandTwistYaw = 0;
    }
    motion->previousPlaybackRate = motion->playbackRate;
    motion->rootRotation = rotation;
    motion->nextRootRotation = previousRotation;
    MOTI_UpdateRootDisplacement(motion);
    MOTI_StorePreviousRootRotation(motion);
    motion->previousNodes = motion->cachedNodes;
    motion->extractedYaw = MOTI_GetNodeYaw(2, motion);
    motion->trackedNodeIndex = 10;
    lastSoundFrame = motion->cameraPresetMetric + motion->primaryTimeOffset;
    if (firstSoundFrame > lastSoundFrame) {
        motion->soundCommand = ((int32_t)(MOTN_FindSoundCommand(motion->currentAnimationId, firstSoundFrame, motion->primaryEndFrame)));
        if (!motion->soundCommand)
            motion->soundCommand = ((int32_t)(MOTN_FindSoundCommand(motion->currentAnimationId, motion->primaryStartFrame, lastSoundFrame)));
    } else {
        motion->soundCommand = ((int32_t)(MOTN_FindSoundCommand(motion->currentAnimationId, firstSoundFrame, lastSoundFrame)));
    }
    motion->motionStateFlags &= ~0x800U;
    return ((int8_t)(motion->poseEvaluationSucceeded));

}
}
}

#endif
