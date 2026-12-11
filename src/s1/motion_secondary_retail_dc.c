#include "shenmue_dc.h"
#include "s1/motion_update_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_adjust_dc.h"
#include "s1/motion_clock_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_secondary_pose_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_primary_dc.h"
#include "s1/motion_registry_dc.h"
#include <string.h>
#include <mathf.h>

Vector3 g_motnSecondaryTargets[10] = SHEN_ZERO;

void MOTN_LinkSecondaryNodes(MotionNodeRuntime *nodes, MotionNodeRuntime *source) {
    int32_t child;
    nodes->pairedSourceNode = source;
    for (child = 0; child < ((int8_t)(nodes->childCount)); ++child)
        MOTN_LinkSecondaryNodes(nodes->children[child], source->children[child]);
}

void MOTN_RequestSecondaryMotionStop(MotionInformationWork *motion) {
    if (motion && !motion->motionControlLock && !motion->secondaryBlendCountdown) {
        motion->secondaryBlendCountdown = ((uint8_t)(((int32_t)(motion->secondaryBlendFrameScale * ((float)(motion->secondaryBlendFrames))))));
        motion->secondaryBlendFramesPrevious = motion->secondaryBlendFrames;
    }
}

int32_t MOTN_PlaySecondaryMotion(MotionInformationWork *motion, uint16_t animationId, int16_t nodeId, float start, float end, uint32_t flags) {
    const SHEN_BYTE *chained;
    MotionNodeRuntime *nodes;
    MotionNodeRuntime *previousNodes;
    const MotnAnimationHeader *animation;
    float frameCount;
    uint32_t mirrored;
    if (!motion->currentAnimId)
        return 0;
    g_pMotion = motion;
    if (motion->secondaryAnimId) {
        motion->queuedSecondaryAnimId = animationId;
        motion->queuedSecondaryNodeId = nodeId;
        motion->queuedSecondaryStartFrame = start;
        motion->queuedSecondaryEndFrame = end;
        motion->queuedSecondaryFlags = flags;
        motion->queuedSecondaryBlendFrames = motion->secondaryBlendFrames;
        motion->secondaryBlendFrames = 5;
        MOTN_RequestSecondaryMotionStop(motion);
        return 1;
    }
    if (!motion->activeNodes)
        return 0;
    animation = MOTN_GetDataForAnimId(animationId);
    if (!animation) {
        animationId = 1;
        animation = MOTN_GetDataForAnimId(1);
    }
    motion->secondaryAnimId = animationId;
    motion->secondaryNodeId = nodeId;
    chained = MOTN_FindAnimationExtraRecord(motion->secondaryAnimId, 1);
    if (chained)
        motion->secondaryLookupAnimId = ((const uint16_t *)(chained))[1];
    else
        motion->secondaryLookupAnimId = 0;
    frameCount = ((float)(MOTN_GetFrameCountFromAnimId(motion->secondaryAnimId)));
    if (motnGetRootMotionEndMarker(motion->secondaryAnimId))
        frameCount -= 0.0001f;
    motion->secondaryFrameStart = start;
    if (!(frameCount > motion->secondaryFrameStart))
        motion->secondaryFrameStart = frameCount - 1.0f;
    motion->secondaryFrameTimer = motion->secondaryFrameStart;
    motion->secondaryFrameEnd = end;
    if (motion->secondaryFrameEnd < motion->secondaryFrameStart || !(motion->secondaryFrameEnd < frameCount))
        motion->secondaryFrameEnd = frameCount - 1.0f;
    if (0.0f > motion->secondaryFrameTimer - motion->secondaryPlaybackRate)
        motion->secondaryFrameTimerRef = -1.0f;
    else
        motion->secondaryFrameTimerRef = motion->secondaryFrameTimer - motion->secondaryPlaybackRate;
    motion->blendScratch[0] = 0.0f;
    motion->blendScratch[1] = 0.0f;
    motion->secondaryBlendSeed = motion->secondaryBlendFrames;
    motion->secondaryBlendFramesPrevious = motion->secondaryBlendFrames;
    if (!motion->secondaryNodes) {
        AllocateMotionNodes_void_intptr_t_void(&(motion->secondaryNodes), &(motion->secondaryNodesCookie), nullptr);
        ((MotionNodeRuntime *)(motion->secondaryNodes))->nodeId = -1;
    }
    mirrored = MOTN_FindAnimationExtraRecord(animationId, 19) ? 1U : 0U;
    if (flags == mirrored)
        motion->motionFlags &= ~0x100000U;
    else
        motion->motionFlags |= 0x100000U;
    nodes = ((MotionNodeRuntime *)(motion->secondaryNodes));
    previousNodes = ((MotionNodeRuntime *)(motion->activeNodes));
    if (!(animation->sourceRig & 0x8000U)) {
        MOTN_BindAnimationChannels(nodes, animation, motion->basePoseTemplateIndex, ((MotnKeyframeChannel *)(motion->secondaryNodesCookie)), previousNodes);
        if (motion->motionFlags & 0x100000U)
            MOTN_MirrorRigChannels(nodes);
    } else {
        const float scale = kMotionRigRootHeights[motion->basePoseTemplateIndex] / kMotionRigRootHeights[animation->sourceRig & 0x7fffU];
        MOTN_InitializeRigNodes(nodes, motion->basePoseTemplateIndex, previousNodes, scale);
        MOTN_AssignRawChannelSlots(nodes, motion->secondaryAnimId);
    }
    motion->secondaryBlendCountdown = 0;
    motion->motionFlags &= ~0x4000000U;
    return 1;
}

int32_t MOTN_TryPlaySecondaryMotion(MotionInformationWork *motion, uint16_t animationId, int16_t nodeId, float start, int32_t flags) {
    if (!motion || motion->basePoseTemplateIndex < 0 || motion->basePoseTemplateIndex > 20)
        return 0;
    if (motion->secondaryAnimId == animationId && motion->secondaryNodeId == nodeId && motion->secondaryFrameStart == start) {
        if (!(motion->motionFlags & 0x100000U)) {
            if (!flags)
                return 0;
        } else if (flags) {
            return 0;
        }
    }
    return MOTN_PlaySecondaryMotion(motion, animationId, nodeId, start, -1.0f, ((uint32_t)(flags)));
}

void MOTN_ClearSecondaryMotion(MotionInformationWork *motion) {
    if (!motion)
        return;
    motion->secondaryAnimId = 0;
    motion->secondaryNodeId = 0;
    MOTN_FreeNodesAndMatrixPool(&(motion->secondaryNodes), &(motion->secondaryNodesCookie), nullptr);
    motion->sourceNodes = nullptr;
}

void MOTN_UpdateSecondaryMotion(MotionInformationWork *motion) {
    int32_t target;
    float weight;
    if (motion->secondaryBlendSeed && (motion->motionScaleFrames < -5 || motion->motionScaleFrames > 5))
        --motion->secondaryBlendSeed;
    weight = MOTN_CalculateBlendRatio(motion->secondaryBlendFramesPrevious - motion->secondaryBlendSeed, motion->secondaryBlendFramesPrevious);
    if (-motion->baseMotionScale + 1.0f > 1.1920929e-07f && motion->baseMotionScale < weight)
        weight = motion->baseMotionScale;
    if (((MotionNodeRuntime *)(motion->secondaryNodes))->pairedSourceNode != motion->activeNodes && -motion->secondaryBlendFrameScale + 1.0f > 1.1920929e-07f &&
        (motion->motionScaleFrames < -5 || motion->motionScaleFrames > 5)) {
        motion->motionScaleFrames = 4;
        motion->motionScaleBlendStart = motion->secondaryBlendFrameScale;
    }
    if (motion->motionScaleFrames > -6 && motion->motionScaleFrames < 6) {
        if (motion->secondaryBlendSeed && -motion->secondaryBlendFrameScale + 1.0f < 1.1920929e-07f) {
            motion->motionScaleBlendStart = motion->baseMotionScale;
            motion->secondaryBlendSeed = 0;
        }
        weight = -(((-motion->motionScaleBlendStart + 1.0f) * SHEN_FABS(((float)(motion->motionScaleFrames)))) / 5.0f) + 1.0f;
        --motion->motionScaleFrames;
    }
    if (((MotionNodeRuntime *)(motion->secondaryNodes))->pairedSourceNode != motion->activeNodes && -motion->secondaryBlendFrameScale + 1.0f < 1.1920929e-07f)
        MOTN_LinkSecondaryNodes(((MotionNodeRuntime *)(motion->secondaryNodes)), ((MotionNodeRuntime *)(motion->activeNodes)));
    if (motion->motionFlags & 0x4000000U) {
        if (motion->secondaryFrameEnd - motion->secondaryFrameTimer < ((float)(motion->secondaryBlendFramesPrevious))) {
            weight = MOTN_CalculateBlendRatio(((int32_t)(motion->secondaryFrameEnd - motion->secondaryFrameTimer + 1.0f)), motion->secondaryBlendFramesPrevious);
            motion->motionScaleFrames = 10;
        }
    } else if (motion->secondaryBlendCountdown) {
        if (((MotionNodeRuntime *)(motion->secondaryNodes))->pairedSourceNode == motion->activeNodes &&
            (motion->motionScaleFrames < -5 || motion->motionScaleFrames > 5)) {
            weight = MOTN_CalculateBlendRatio(motion->secondaryBlendCountdown, motion->secondaryBlendFramesPrevious);
            motion->motionScaleFrames = 10;
        } else {
            ++motion->secondaryBlendCountdown;
        }
    }
    motion->secondaryBlendFrameScale = weight;
    MOTN_SetNodeInterpolation(1.0f - weight, ((MotionNodeRuntime *)(motion->secondaryNodes)));
    if (MOTN_GetAnimationFlag(motion->secondaryAnimId)) {
        Matrix4x4_Push(nullptr);
        njUnitMatrix(nullptr);
        MOTN_EvaluateRawSecondaryPose(motion, ((MotionNodeRuntime *)(motion->secondaryNodes)));
        if (!MOTN_GetAnimationFlag(motion->currentAnimId)) {
            MOTN_CaptureIKNodePositions(((MotionNodeRuntime *)(motion->secondaryNodes)));
            if (motion->sourceNodes) {
                int32_t target;
                for (target = 1; target < 10; ++target) {
                    MotionNodeRuntime *const node = MOTN_FindNode(kMotionTrackedNodeIds[target], ((MotionNodeRuntime *)(motion->sourceNodes)));
                    if (node) {
                        g_motnSecondaryTargets[target].x = node->effectorPosition.x;
                        g_motnSecondaryTargets[target].y = node->effectorPosition.y;
                        g_motnSecondaryTargets[target].z = node->effectorPosition.z;
                        WorldToMatrixLocalPoint(&g_motnSecondaryAnchorFrame, &g_motnSecondaryTargets[target]);
                    }
                }
            }
        }
        Matrix4x4_Pop(1);
        return;
    }
    g_motnFrameCount = MOTN_GetFrameCountFromAnimId(motion->secondaryAnimId);
    g_motnMirror = (motion->motionFlags & 0x100000U) ? 1 : 0;
    g_motnReverse = 0;
    g_motnEntityEuler = nullptr;
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    MOTN_EvaluateSecondaryFCVPose(motion->secondaryFrameTimer, ((MotionNodeRuntime *)(motion->secondaryNodes)));
    Matrix4x4_Pop(1);
    if (!motion->sourceNodes)
        return;
    if (((MotionNodeRuntime *)(motion->secondaryNodes))->interpolationAmount != 1.0f && MOTN_GetAnimationFlag(motion->currentAnimId)) {
        const int32_t right = g_pMotion->rightHandRotationAngle;
        const int32_t left = g_pMotion->leftHandRotationAngle;
        g_pMotion->rightHandRotationAngle = 0;
        g_pMotion->leftHandRotationAngle = 0;
        MOTN_CaptureNodeEulerAngles(((MotionNodeRuntime *)(motion->secondaryNodes)));
        g_pMotion->rightHandRotationAngle = right;
        g_pMotion->leftHandRotationAngle = left;
        return;
    }
    for (target = 1; target < 10; ++target) {
        MotionNodeRuntime *const node = MOTN_FindBranchNode(kMotionTrackedNodeIds[target], ((MotionNodeRuntime *)(motion->sourceNodes)));
        if (node) {
            g_motnSecondaryTargets[target].x = node->effectorPosition.x;
            g_motnSecondaryTargets[target].y = node->effectorPosition.y;
            g_motnSecondaryTargets[target].z = node->effectorPosition.z;
            WorldToMatrixLocalPoint(&g_motnSecondaryAnchorFrame, &g_motnSecondaryTargets[target]);
        }
    }
}

#endif
