#if defined(MOTN_UPDATE_EVALUATORS)
#include "s1/motion_update_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/initialization_dc.h"
#include "s1/motion_events_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/task/motf_dc.h"
#endif

void MOTN_UpdateRootMotionDelta(MotionInformationWork *motion) {
    Vector3 *delta;
    Vector3i *euler;
    motion->previousRootPreTranslate.x = motion->rootPreTranslate.x;
    motion->previousRootPreTranslate.y = motion->rootPreTranslate.y;
    motion->previousRootPreTranslate.z = motion->rootPreTranslate.z;
    motion->rootWorldPosition.x = ((MotionNodeRuntime *)(motion->activeNodes))->transform->rows[3].x;
    motion->rootWorldPosition.y = ((MotionNodeRuntime *)(motion->activeNodes))->transform->rows[3].y;
    motion->rootWorldPosition.z = ((MotionNodeRuntime *)(motion->activeNodes))->transform->rows[3].z;
    delta = &motion->rootMotionDelta;
    delta->x = delta->y = delta->z = 0.0f;
    euler = &motion->entityEuler;
    if (!euler->x && !euler->z && !(motion->motionFlags & 0x1000000U)) {
        if (motion->motionFlags & 0x10U) {
            motion->rootPreTranslate.x = motion->rootWorldPosition.x;
            motion->rootPreTranslate.z = motion->rootWorldPosition.z;
        }
        motion->rootMotionDelta.x = motion->rootWorldPosition.x - motion->rootPreTranslate.x;
        motion->rootMotionDelta.z = motion->rootWorldPosition.z - motion->rootPreTranslate.z;
    }
}

void MOTI_StorePreviousRootRotation(MotionInformationWork *motion) {
    motion->previousEntityEuler.x = motion->entityEuler.x;
    motion->previousEntityEuler.y = motion->entityEuler.y;
    motion->previousEntityEuler.z = motion->entityEuler.z;
    motion->lastTurnEulerDelta.x = motion->activeTurnEulerDelta.x;
    motion->lastTurnEulerDelta.y = motion->activeTurnEulerDelta.y;
    motion->lastTurnEulerDelta.z = motion->activeTurnEulerDelta.z;
}

#if defined(SHENMUE_S1_SHC)

extern float fabsf(float);

#define MOTN_TransformNodeDirection(matrix, input, output) \
    do { \
        Matrix4x4 *frame = (matrix); \
        if (frame) { \
            Matrix4x4_Push(nullptr); \
            LoadMatrix(frame); \
            Matrix4x4_TransformPoint(input, output); \
            Matrix4x4_Pop(1); \
        } else { \
            Matrix4x4_TransformPoint(input, output); \
        } \
    } while (0)

int32_t MOTI_GetNodeYaw(int32_t nodeId, MotionInformationWork *motion) {
    const MotionNodeRuntime *node;
    Matrix4x4 transform;
    int32_t index;
    Vector3 direction = {0.0f, 0.0f, -1.0f};
    Vector3 facing;
    if (!(node = MOTN_FindNode(nodeId, ((MotionNodeRuntime *)(motion->activeNodes)))))
        return 0;
    for (index = 0; index < 16; ++index) {
        float *dst = (float *)((SHEN_BYTE *)&transform + index * sizeof(float));
        *dst = *(const float *)(index * sizeof(float) + (const SHEN_BYTE *)node->transform);
    }
    {
        Matrix4x4 *frame = &transform;
        frame->rows[3].z = 0.0f;
        frame->rows[3].y = 0.0f;
        frame->rows[3].x = 0.0f;
    }
    MOTN_TransformNodeDirection(&transform, &direction, &facing);
    if (SHEN_FABS(facing.y) > 0.59999996f) {
        direction.x = 0.0f;
        direction.z = 0.0f;
        direction.y = facing.y < 0.0f ? 1.0f : -1.0f;
        MOTN_TransformNodeDirection(&transform, &direction, &facing);
    }
    return ((int32_t)(ArcTan2Fixed(facing.z, -facing.x)));
}
#undef MOTN_TransformNodeDirection
#endif

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
uint32_t MOTN_ExtractSpineYaw(MotionInformationWork *motion) {
#else
uint16_t MOTN_ExtractSpineYaw(MotionInformationWork *motion) {
#endif
    Vector3 yAxis;
    Vector3 zAxis;
    uint16_t yaw;
    const MotionNodeRuntime *node;
    if (!(node = MOTN_FindNode(2, ((MotionNodeRuntime *)(motion->activeNodes)))))
        return 0;
    zAxis.x = node->transform->rows[2].x;
    zAxis.y = 0.0f;
    zAxis.z = node->transform->rows[2].z;
    if (Vector3_CalcMagnitude(&zAxis) > 1.1920929e-07f) {
#if defined(SHENMUE_S1_SHC)
        yaw = ArcTan2Fixed(zAxis.x, zAxis.z);
        yaw -= 0x4000;
#else
        yaw = ArcTan2Fixed(zAxis.x, zAxis.z) - 0x4000;
#endif
    } else {
        yAxis.x = node->transform->rows[1].x;
        yAxis.y = 0.0f;
        yAxis.z = node->transform->rows[1].z;
        yaw = ArcTan2Fixed(yAxis.x, yAxis.z);
    }
    return yaw;
}

#include <mathf.h>

#include "s1/motion_adjust_dc.h"
#include "s1/motion_clock_dc.h"
#include "s1/motion_evaluation_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_secondary_pose_dc.h"
#include "s1/motion_primary_dc.h"
#if defined(SHENMUE_S1_SHC)
#define MOTN_UNSIZED_RIG_TABLE
#include "s1/motion_rigs_dc.h"
#undef MOTN_UNSIZED_RIG_TABLE

#if defined(MOTN_UPDATE_EVALUATORS)
#include "s1/motion_tracked_nodes_dc.inc"
#include "common/matrix_stack_dc.h"
#define MOTQ_MATRIX(name) Matrix4x4_##name
#include "s1/motion_capture_euler_dc.inc"
#undef MOTQ_MATRIX
#include "s1/motion_link_secondary_dc.inc"
#include "s1/motion_primary_retail_dc.inc"
#endif

#endif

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

#if defined(SHENMUE_S1_SHC)
int32_t MOTN_QueueOrTrySecondaryMotion(MotionInformationWork *motion, uint16_t animationId, float start, int16_t nodeId, int32_t flags) {
    if (!motion)
        return 0;
    if (!motion->currentAnimId) {
        MOTN_ClearSecondaryMotion(motion);
        motion->queuedSecondaryAnimId = animationId;
        motion->queuedSecondaryNodeId = nodeId;
        motion->queuedSecondaryStartFrame = start;
        motion->queuedSecondaryEndFrame = -1.0f;
        motion->queuedSecondaryFlags = (uint32_t)flags;
        motion->queuedSecondaryBlendFrames = motion->secondaryBlendFrames;
        return 0;
    }
    MOTN_TryPlaySecondaryMotion(motion, animationId, nodeId, start, flags);
    return 1;
}
#endif

int32_t MOTN_PlaySecondaryMotion(MotionInformationWork *motion, uint16_t animationId, int16_t nodeId, float start, float end, uint32_t flags) {
#if !defined(SHENMUE_S1_SHC)
    MotionNodeRuntime *nodes;
    MotionNodeRuntime *previousNodes;
#endif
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
    if ((animation = MOTN_GetDataForAnimId(animationId)) == nullptr) {
        animationId = 1;
        animation = MOTN_GetDataForAnimId(1);
    }
    motion->secondaryAnimId = animationId;
    motion->secondaryNodeId = nodeId;
#if defined(SHENMUE_S1_SHC)
    motion->secondaryLookupAnimId = MOTN_GetChainedAnimationId(motion->secondaryAnimId);
#else
    {
        const SHEN_BYTE *chained = MOTN_FindAnimationExtraRecord(motion->secondaryAnimId, 1);
        if (chained)
            motion->secondaryLookupAnimId = ((const uint16_t *)(chained))[1];
        else
            motion->secondaryLookupAnimId = 0;
    }
#endif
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
#if defined(SHENMUE_S1_SHC)
    if (!(0.0f > motion->secondaryFrameTimer - motion->secondaryPlaybackRate))
        motion->secondaryFrameTimerRef = motion->secondaryFrameTimer - motion->secondaryPlaybackRate;
    else
        motion->secondaryFrameTimerRef = -1.0f;
#else
    if (0.0f > motion->secondaryFrameTimer - motion->secondaryPlaybackRate)
        motion->secondaryFrameTimerRef = -1.0f;
    else
        motion->secondaryFrameTimerRef = motion->secondaryFrameTimer - motion->secondaryPlaybackRate;
#endif
    motion->blendScratch[0] = 0.0f;
    motion->blendScratch[1] = 0.0f;
    motion->secondaryBlendSeed = motion->secondaryBlendFrames;
    motion->secondaryBlendFramesPrevious = motion->secondaryBlendFrames;
    if (!motion->secondaryNodes) {
        AllocateMotionNodes_void_intptr_t_void(&(motion->secondaryNodes), &(motion->secondaryNodesCookie), nullptr);
        ((MotionNodeRuntime *)(motion->secondaryNodes))->nodeId = -1;
    }
#if defined(SHENMUE_S1_SHC)
    mirrored = MOTN_FindAnimationExtraRecord(animationId, 19) == nullptr ? 0U : 1U;
#else
    mirrored = MOTN_FindAnimationExtraRecord(animationId, 19) ? 1U : 0U;
#endif
    if (flags != mirrored)
        motion->motionFlags |= 0x100000U;
    else
        motion->motionFlags &= ~0x100000U;
#if defined(SHENMUE_S1_SHC)
    if (!(animation->sourceRig & 0x8000U)) {
        MOTN_BindAnimationChannels(motion->secondaryNodes, animation, motion->basePoseTemplateIndex,
            ((MotnKeyframeChannel *)(motion->secondaryNodesCookie)), motion->activeNodes);
        if (motion->motionFlags & 0x100000U)
            MOTN_MirrorRigChannels(motion->secondaryNodes);
    } else {
        MotionNodeRuntime *previousNodes = motion->activeNodes;
        MOTN_InitializeRigNodes(motion->secondaryNodes, motion->basePoseTemplateIndex, previousNodes,
            kMotionRigData[motion->basePoseTemplateIndex].nodes[0].position.y / kMotionRigData[animation->sourceRig & 0x7fffU].nodes[0].position.y);
        MOTN_AssignRawChannelSlots(motion->secondaryNodes, motion->secondaryAnimId);
    }
#else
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
#endif
    motion->secondaryBlendCountdown = 0;
    motion->motionFlags &= ~0x4000000U;
    return 1;
}

void MOTN_RequestSecondaryMotionStop(MotionInformationWork *motion) {
    if (motion && !motion->motionControlLock && !motion->secondaryBlendCountdown) {
        motion->secondaryBlendCountdown = ((uint8_t)(((int32_t)(motion->secondaryBlendFrameScale * ((float)(motion->secondaryBlendFrames))))));
        motion->secondaryBlendFramesPrevious = motion->secondaryBlendFrames;
    }
}

void MOTN_ClearSecondaryMotion(MotionInformationWork *motion) {
    if (!motion)
        return;
    motion->secondaryAnimId = 0;
    motion->secondaryNodeId = 0;
    MOTN_FreeNodesAndMatrixPool(&(motion->secondaryNodes), &(motion->secondaryNodesCookie), nullptr);
    motion->sourceNodes = nullptr;
}

int32_t MOTN_EvaluateRawMotion(MotionInformationWork *motion, int32_t playResult) {
    int32_t result;
    float delta;

    if ((motion->motionFlags & 0x10000U) && ((MotionNodeRuntime *)(motion->blendTargetNodes))->nodeId != -1) {
        if (motion->blendFramesRemaining)
            --motion->blendFramesRemaining;
#if defined(SHENMUE_S1_SHC)
        MOTN_SetNodeInterpolation(motion->blendTargetNodes,
            MOTN_CalculateBlendRatio(motion->blendFramesTotal - motion->blendFramesRemaining, motion->blendFramesTotal));
#else
        MOTN_SetNodeInterpolation(MOTN_CalculateBlendRatio(motion->blendFramesTotal - motion->blendFramesRemaining, motion->blendFramesTotal),
            ((MotionNodeRuntime *)(motion->blendTargetNodes)));
#endif
        if (!motion->blendFramesRemaining)
            motion->motionFlags &= ~0x10000U;
        g_motnNextEntityEuler = &motion->nextEntityEuler;
        g_motnEntityEuler = &motion->entityEuler;
        result = MOTN_EvaluateRawBlendedPose(motion, ((MotionNodeRuntime *)(motion->blendTargetNodes)), ((MotionNodeRuntime *)(motion->activeNodes)),
            ((int8_t)(motion->poseEvaluationStage)));
        motion->interpolationMode = 1;
    } else {
        motion->motionFlags &= ~0x10000U;
#if defined(SHENMUE_S1_SHC)
        MOTN_SetNodeInterpolation(motion->blendTargetNodes, 0.0f);
#else
        MOTN_SetNodeInterpolation(0.0f, ((MotionNodeRuntime *)(motion->blendTargetNodes)));
#endif
        g_motnEntityEuler = &motion->entityEuler;
        result = MOTN_EvaluateRawPrimaryPose(motion, ((MotionNodeRuntime *)(motion->activeNodes)), ((int8_t)(motion->poseEvaluationStage)));
        motion->interpolationMode = 0;
    }
    delta = motion->playbackRate;
    MOTN_SCALE_FRAME_DELTA(delta);
    if (MOTN_AdvanceFrameTimer(&motion->frameTimer, &motion->frameTimerRef, &motion->residualFrameTime, motion->previousAnimId == 0xffffU ? 1 : 0,
            motion->motionFlags & 0x20U, 0, motion->frameStart, motion->frameEnd, delta))
        motion->motionFlags |= 2U;
    return result;
}

void MOTN_UpdateFrameTimer(MotionInformationWork *motion) {
    if (!(motion->forcedFrameTime < motion->frameStart) && !(motion->frameEnd < motion->forcedFrameTime)) {
        motion->frameTimer = motion->forcedFrameTime;
        motion->forcedFrameTime = -1.0f;
        if ((motion->motionFlags & 0x800U) || (motion->motionFlags & 0x1000000U))
            motion->frameTimerRef = -1.0f;
        else if (!(0.0f > motion->frameTimer - motion->playbackRate))
            motion->frameTimerRef = motion->frameTimer - motion->playbackRate;
        else
            motion->frameTimerRef = motion->frameTimer;
    }
    if (motion->frameTimer < motion->frameStart)
        motion->frameTimer = motion->frameStart;
    if (motion->frameTimer > motion->frameEnd)
        motion->frameTimer = motion->frameEnd;
}

void Matrix4x4_RecursiveRotateMatrix(MotionNodeRuntime *node, const Matrix4x4 *matrix) {
    int32_t child = 0;
    Matrix4x4_Push(nullptr);
    Matrix4x4_Multiply(node->transform);
    GetMatrix(node->transform);
    LoadMatrix(matrix);
    Matrix4x4_Multiply(node->transform);
    GetMatrix(node->transform);
    Matrix4x4_Pop(1);
    for (; child < ((int8_t)(node->childCount)); ++child)
        Matrix4x4_RecursiveRotateMatrix(node->children[child], matrix);
}

#if defined(MOTN_UPDATE_EVALUATORS)
#if defined(SHENMUE_TARGET_S1_DC_JP)
#define MOTN_FRAME_DELTA(value) (value)
#else
#pragma inline(PresentationFrameDelta)
static inline float PresentationFrameDelta(float delta) {
    MOTN_SCALE_FRAME_DELTA(delta);
    return delta;
}
#define MOTN_FRAME_DELTA(value) PresentationFrameDelta(value)
#endif
#endif

int32_t MOTI_Update(MotionInformationWork *motion) {
    uint8_t savedStage;
    int32_t basePose;
    int32_t savedEuler[3];
    int32_t savedNextEuler[3];
    Vector3 view;
#if !defined(SHENMUE_S1_SHC)
    Matrix4x4 rootFrame;
    Matrix4x4 scaledFrame;
#endif
    float scratchBlend;
    Vector3 *delta;
    MotionNodeRuntime *node;
    int32_t playResult;
    int32_t nodeBound;
    float previousTime;
    float previousFrameTimer;
    bool allEvaluated;
    uint32_t extracted;
    if (!motion)
        return 0;
    g_pMotion = motion;
    if (motion->externalTransform) {
        savedStage = motion->poseEvaluationStage;
        motion->poseEvaluationStage = 0;
    }
    MOTN_EnableDenormalFlush();
    if (g_pMotion->motionFlags & 0x1000000U)
        g_pMotion->frameContactOverlay = 0;
    motion->soundCommand = 0;
    g_motnIgnoreArmIK = 0;
    if (!motion->activeNodes) {
        MOTN_RestoreDenormalMode();
        return 0;
    }
    if (motion->pendingAnimId == 0xffffU) {
        motion->motionFlags |= 0x10000000U;
        MOTN_RestoreDenormalMode();
        return 0;
    }
    if (MOTN_IsAnimationUnavailable(motion->pendingAnimId)) {
        MOTN_RestoreDenormalMode();
        return 0;
    }
    MOTN_CaptureTrackedNodePosition(motion);
    if (motion->basePoseTemplateIndex < 0 || motion->basePoseTemplateIndex >= 21)
        motion->basePoseTemplateIndex = 0;
    motion->rootAngleFlags &= ~0x20U;
    if (motion->basePoseTemplateIndex != motion->previousBasePoseTemplateIndex) {
        if (!(motion->motionFlags & 1U)) {
            if (!motion->pendingAnimId)
                motion->pendingAnimId = motion->currentAnimId;
            motion->motionFlags |= 0x10000000U;
            motion->rootAngleFlags |= 0x20U;
        }
        motion->previousBasePoseTemplateIndex = motion->basePoseTemplateIndex;
        basePose = motion->basePoseTemplateIndex;
        if (basePose == 16 || basePose == 17 || basePose == 18 || basePose == 20)
            motion->rootAngleFlags |= 0x80U;
        else
            motion->rootAngleFlags &= ~0x80U;
    }
    motion->motionFlags &= ~2U;
    motion->motionFlags &= ~0x200U;
    if (motion->rootAngleFlags & 0x200000U) {
        const float amount = motion->blendScratch[3] + 0.0625f;
        scratchBlend = amount > 1.0f ? 1.0f : amount;
    } else {
        const float amount = motion->blendScratch[3] + -0.0625f;
        scratchBlend = amount < 0.0f ? 0.0f : amount;
    }
    motion->blendScratch[3] = scratchBlend;
    delta = &motion->rootMotionDelta;
    delta->z = 0.0f;
    delta->y = 0.0f;
    delta->x = 0.0f;
    if (motion->poseEvaluationStage == 3) {
        if ((int8_t)(motion->poseEvaluationSucceeded = (uint8_t)MT5_TestMotionClipSphere(&motion->rootPreTranslate, 2.0f)) == 0) {
            motion->updateMode = 3;
            MOTN_RestoreDenormalMode();
            return 0;
        }
    }

    GetTranslation(&view);
    GetMatrix(&motion->rootTransformCache);
    if (!MOTF_IsAnimationOutsideRanges(motion->currentAnimId)) {
        if (!motion->pendingAnimId)
            motion->pendingAnimId = ((uint16_t)(kBasePoseMotionIds[motion->basePoseTemplateIndex]));
        motion->motionFlags |= 0x10000000U;
    }
    if (!motion->pendingAnimId) {
        if (!MOTN_GetDataForAnimId(motion->currentAnimId))
            motion->pendingAnimId = ((uint16_t)(kBasePoseMotionIds[motion->basePoseTemplateIndex]));
    }
    nodeBound = 2;
    g_motnLeftKneeValid = 0;
    g_motnRightKneeValid = 0;
    g_motnLeftAnkleValid = 0;
    g_motnRightAnkleValid = 0;
    if ((node = MOTN_FindNode(15, ((MotionNodeRuntime *)(g_pMotion->activeNodes)))) && ((int8_t)node->u.u.bindFlags & nodeBound)) {
        g_motnRightKnee.x = node->transform->rows[3].x;
        g_motnRightKnee.y = node->transform->rows[3].y;
        g_motnRightKnee.z = node->transform->rows[3].z;
        g_motnRightKneeValid = 1;
    }
    if ((node = MOTN_FindNode(17, node)) && ((int8_t)node->u.u.bindFlags & nodeBound)) {
        g_motnRightAnkle.x = node->transform->rows[3].x;
        g_motnRightAnkle.y = node->transform->rows[3].y;
        g_motnRightAnkle.z = node->transform->rows[3].z;
        g_motnRightAnkleValid = 1;
    }
    if ((node = MOTN_FindNode(9, ((MotionNodeRuntime *)(g_pMotion->activeNodes)))) && ((int8_t)node->u.u.bindFlags & nodeBound)) {
        g_motnLeftKnee.x = node->transform->rows[3].x;
        g_motnLeftKnee.y = node->transform->rows[3].y;
        g_motnLeftKnee.z = node->transform->rows[3].z;
        g_motnLeftKneeValid = 1;
    }
    if ((node = MOTN_FindNode(11, node)) && ((int8_t)node->u.u.bindFlags & nodeBound)) {
        g_motnLeftAnkle.x = node->transform->rows[3].x;
        g_motnLeftAnkle.y = node->transform->rows[3].y;
        g_motnLeftAnkle.z = node->transform->rows[3].z;
        g_motnLeftAnkleValid = 1;
    }
    playResult = PlayMotionForRyo(motion, motion->pendingAnimId);
    node = ((MotionNodeRuntime *)(motion->secondaryNodes));
    if (node) {
        for (; node->nodeId != -1; ++node)
            node->u.u.bindFlags &= ~2U;
    }
    node = ((MotionNodeRuntime *)(motion->transitionNodes));
    if (node) {
        for (; node->nodeId != -1; ++node)
            node->u.u.bindFlags &= ~2U;
    }
    node = ((MotionNodeRuntime *)(motion->blendTargetNodes));
    if (node) {
        for (; node->nodeId != -1; ++node)
            node->u.u.bindFlags &= ~2U;
    }
    node = ((MotionNodeRuntime *)(motion->activeNodes));
    if (node) {
        for (; node->nodeId != -1; ++node)
            node->u.u.bindFlags &= ~2U;
    }
    if (motion->motionFlags & 0x10000U) {
        if (!MOTN_GetDataForAnimId(motion->requestedAnimId))
            motion->motionFlags &= ~0x10000U;
        if (motion->updateMode != 0)
            motion->motionFlags &= ~0x10000U;
    }
    g_currentMotionUpdateMode = ((int8_t)(motion->updateMode));
    motion->updateMode = 0;
    MOTN_UpdateFrameTimer(motion);
    savedEuler[0] = motion->entityEuler.x;
    savedEuler[1] = motion->entityEuler.y;
    savedEuler[2] = motion->entityEuler.z;
    if (motion->activeTurnEulerDelta.y)
        MOTN_ApplyTurnCurve(motion->frameStart, motion->frameTimer, motion->frameEnd, &motion->activeTurnEulerDelta, &motion->entityEuler);
    savedNextEuler[0] = motion->nextEntityEuler.x;
    savedNextEuler[1] = motion->nextEntityEuler.y;
    savedNextEuler[2] = motion->nextEntityEuler.z;
    if (motion->previousTurnEulerDelta.y)
        MOTN_ApplyTurnCurve(
            motion->previousFrameStart, motion->previousFrameTimer, motion->previousFrameEnd, &motion->previousTurnEulerDelta, &motion->nextEntityEuler);
    previousTime = 0.0f == motion->residualFrameTime ? motion->frameTimer : motion->frameStart + motion->residualFrameTime;
    previousFrameTimer = motion->previousFrameTimer;
    if (motion->motionFlags & 4U)
        motion->previousAnimId = 0xffffU;
    if (motion->motionFlags & 0x1000000U)
        motion->frameTimerRef = -1.0f;
    if (motion->secondaryAnimId == 0 && motion->queuedSecondaryAnimId != 0) {
        motion->secondaryBlendFrames = motion->queuedSecondaryBlendFrames;
        MOTN_PlaySecondaryMotion(motion, motion->queuedSecondaryAnimId, motion->queuedSecondaryNodeId, motion->queuedSecondaryStartFrame,
            motion->queuedSecondaryEndFrame, motion->queuedSecondaryFlags);
        motion->queuedSecondaryAnimId = 0;
        motion->queuedSecondaryNodeId = 0;
        motion->queuedSecondaryStartFrame = 0.0f;
        motion->queuedSecondaryEndFrame = 0.0f;
        motion->queuedSecondaryFlags = 0;
    }
    if (motion->secondaryAnimId) {
        if (!MOTN_GetDataForAnimId(motion->secondaryAnimId))
            MOTN_ClearSecondaryMotion(motion);
        else
            MOTN_UpdateSecondaryMotion(motion);
    }
    if (!(motion->motionFlags & 0x10000U))
        motion->motionFlags &= ~0x40000000U;
    if (playResult) {
        if ((int8_t)(motion->poseEvaluationSucceeded = (uint8_t)MOTN_EvaluateRawMotion(motion, playResult)) == 0) {
            if (((int8_t)(motion->poseEvaluationStage)) >= 2) {
                motion->updateMode = 2;
                return 0;
            }
            if (motion->poseEvaluationStage == 1)
                motion->updateMode = 1;
        }
    } else {
        int32_t evaluated;
        if (motion->interpolationAmount != 0.0f && !(motion->rootAngleFlags & 0x800000U) && (motion->motionFlags & 0x100U) &&
            (motion->currentAnimId == 735 || motion->currentAnimId == 1374 || motion->currentAnimId == 102 || motion->currentAnimId == 653 ||
                motion->currentAnimId == 655 || motion->currentAnimId == 1194 || motion->currentAnimId == 1195)) {
            motion->interpolationMode = 4;
            motion->motionFlags &= ~0x10000U;
        } else if (motion->interpolationAmount != 0.0f && motion->lookupAnimId && motion->transitionNodes) {
            motion->interpolationMode = 4;
            motion->motionFlags &= ~0x10000U;
        } else if ((motion->motionFlags & 0x10000U) && ((MotionNodeRuntime *)(motion->blendTargetNodes))->nodeId != -1) {
            if ((motion->requestedInterpolationMode == 4 && (!motion->lookupAnimId || !motion->transitionNodes)) || motion->requestedInterpolationMode == 10 ||
                (motion->requestedInterpolationMode == 11 && !g_motnCubicScratch))
                motion->interpolationMode = 1;
            else
                motion->interpolationMode = motion->requestedInterpolationMode;
        } else {
            motion->interpolationMode = 0;
        }
        Matrix4x4_Push(nullptr);
#if defined(SHENMUE_S1_SHC)
        UnitCurrentMatrix();
#else
        njUnitMatrix(nullptr);
#endif

        switch (motion->interpolationMode) {
        case 0:
            motion->motionFlags &= ~0x10000U;
            evaluated = MOTN_EvaluateActiveMotion(motion);
            break;
        case 1:
            evaluated = MOTN_EvaluateStandardBlend(motion);
            break;
        case 2:
        case 5:
        case 6:
        case 9:
            evaluated = MOTN_EvaluatePreviousPoseBlend(motion);
            break;
        case 3:
            evaluated = MOTN_EvaluateFrameCarryBlend(motion);
            break;
        case 4:
            evaluated = MOTN_EvaluateTransitionNodesBlend(motion);
            break;
        case 7:
        case 10:
        case 11:
            evaluated = MOTN_EvaluateCubicSequenceBlend(motion);
            break;
        case 8:
            evaluated = MOTN_EvaluateStandardBlend(motion);
            if (!(motion->motionFlags & 0x10000U) && motion->deferredPrimaryAnimId) {
                motion->pendingAnimId = motion->deferredPrimaryAnimId;
                motion->deferredPrimaryAnimId = 0;
                motion->blendMode = 1;
            }
            break;
        default:
            evaluated = MOTN_EvaluateStandardBlend(motion);
            break;
        }
        Matrix4x4_Pop(1);
        if (!evaluated) {
            MOTN_RestoreDenormalMode();
            return 0;
        }
    }
    {
        MotionInformationWork *active = g_pMotion;
        if (active->worldTargets[3]) {
            if (!(active->rootAngleFlags & 0x1000000U)) {
                active->leftAnkleTargetBlendFrames = 8;
            } else {
                active->leftAnkleTargetBlendFrames++;
#if defined(MOTN_UPDATE_EVALUATORS)
                if (g_pMotion->leftAnkleTargetBlendFrames > 8)
                    g_pMotion->leftAnkleTargetBlendFrames = 8;
#else
                active = g_pMotion;
                if (active->leftAnkleTargetBlendFrames > 8)
                    active->leftAnkleTargetBlendFrames = 8;
#endif
            }
        } else if (active->leftAnkleTargetBlendFrames > 0) {
            if (!(active->rootAngleFlags & 0x1000000U))
                active->leftAnkleTargetBlendFrames = 0;
            else
                active->leftAnkleTargetBlendFrames--;
        }
#if defined(MOTN_UPDATE_EVALUATORS)
    }
    {
        MotionInformationWork *const *current = &g_pMotion;
        MotionInformationWork *active = *current;
#else
        active = g_pMotion;
#endif
        if (active->worldTargets[4]) {
            if (!(active->rootAngleFlags & 0x1000000U)) {
                active->rightAnkleTargetBlendFrames = 8;
            } else {
                active->rightAnkleTargetBlendFrames++;
#if defined(MOTN_UPDATE_EVALUATORS)
                if ((*current)->rightAnkleTargetBlendFrames > 8)
                    (*current)->rightAnkleTargetBlendFrames = 8;
#else
                active = g_pMotion;
                if (active->rightAnkleTargetBlendFrames > 8)
                    active->rightAnkleTargetBlendFrames = 8;
#endif
            }
        } else if (active->rightAnkleTargetBlendFrames > 0) {
            if (!(active->rootAngleFlags & 0x1000000U))
                active->rightAnkleTargetBlendFrames = 0;
            else
                active->rightAnkleTargetBlendFrames--;
        }
    }
    if (motion->secondaryAnimId) {
        int32_t ended;
#if defined(MOTN_UPDATE_EVALUATORS)
        ended = MOTN_AdvanceFrameTimer(&motion->secondaryFrameTimer, &motion->secondaryFrameTimerRef, &motion->secondaryResidualFrameTime,
            motion->secondaryLookupAnimId == 0xffffU ? 1 : 0, 0, motnGetRootMotionEndMarker(motion->secondaryAnimId), motion->secondaryFrameStart,
            motion->secondaryFrameEnd, MOTN_FRAME_DELTA(motion->secondaryPlaybackRate));
#else
        float rate = motion->secondaryPlaybackRate;
        if (g_framePresentationPermission > 0)
            rate *= 1.1875f;
        else if (!g_framePresentationPermission)
            rate *= 0.0625f;
        ended = MOTN_AdvanceFrameTimer(&motion->secondaryFrameTimer, &motion->secondaryFrameTimerRef, &motion->secondaryResidualFrameTime,
            motion->secondaryLookupAnimId == 0xffffU ? 1 : 0, 0, motnGetRootMotionEndMarker(motion->secondaryAnimId), motion->secondaryFrameStart,
            motion->secondaryFrameEnd,
            rate);
#endif
        if (ended) {
            motion->motionFlags |= 0x200U;
            if (motion->motionFlags & 0x4000000U)
                MOTN_ClearSecondaryMotion(motion);
        }
        if (motion->secondaryBlendCountdown && !--motion->secondaryBlendCountdown)
            MOTN_ClearSecondaryMotion(motion);
    }
    Matrix4x4_TransformPoint((const Vector3 *)&((MotionNodeRuntime *)(motion->activeNodes))->transform->rows[3], &view);
    if (Vector3_CalcMagnitude(&view) < 10.0f) {
        const float blend = motion->handRotationBlend + 0.049999998f;
        motion->handRotationBlend = blend < g_maxHandRotationBlend ? blend : g_maxHandRotationBlend;
    } else {
        const float blend = motion->handRotationBlend + -0.049999998f;
        motion->handRotationBlend = blend < 0.0f ? 0.0f : blend;
    }
    if (motion->handRotationBlend > 0.0f) {
        node = MOTN_FindNode(7, ((MotionNodeRuntime *)(motion->activeNodes)));
        if (node && ((int8_t)node->u.u.bindFlags & nodeBound))
            motion->rightHandRotationAngle = AdjustBoneRotation(node, motion->handRotationBlend, ((int16_t)(motion->rightHandRotationAngle)));
        node = MOTN_FindNode(13, ((MotionNodeRuntime *)(motion->activeNodes)));
        if (node && ((int8_t)node->u.u.bindFlags & nodeBound))
            motion->leftHandRotationAngle = AdjustBoneRotation(node, motion->handRotationBlend, ((int16_t)(motion->leftHandRotationAngle)));
    } else {
        motion->rightHandRotationAngle = 0;
        motion->leftHandRotationAngle = 0;
    }
    allEvaluated = true;
    for (node = ((MotionNodeRuntime *)(motion->activeNodes)); node->nodeId != -1; ++node) {
        if (!((int8_t)node->u.u.bindFlags & nodeBound))
            allEvaluated = false;
    }
    if (allEvaluated && SHEN_FABS(-motion->currentMotionScale + 1.0f) > 1.1920929e-07f) {
#if defined(SHENMUE_S1_SHC)
        Matrix4x4 rootFrame;
        Matrix4x4 scaledFrame;
#endif
        const Vector3 *root = &motion->rootPreTranslate;
        const Vector3i *angles = &motion->entityEuler;
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(root->x, root->y, root->z);
        Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
        GetMatrix(&rootFrame);
        Matrix4x4_Push(nullptr);
        Matrix4x4_Scale(motion->currentMotionScale, motion->currentMotionScale, motion->currentMotionScale);
        GetMatrix(&scaledFrame);
        Matrix4x4_Pop(1);
        Matrix4x4_Invert(nullptr);
        for (node = ((MotionNodeRuntime *)(motion->activeNodes)); node->nodeId != -1; ++node) {
            Matrix4x4_Push(nullptr);
            Matrix4x4_Multiply(node->transform);
            GetMatrix(node->transform);
            Matrix4x4_Pop(1);
        }
        LoadMatrix(&scaledFrame);
        for (node = ((MotionNodeRuntime *)(motion->activeNodes)); node->nodeId != -1; ++node) {
            Matrix4x4_Push(nullptr);
            Matrix4x4_Multiply(node->transform);
            GetMatrix(node->transform);
            Matrix4x4_Pop(1);
        }
        Matrix4x4_Pop(1);
    }
#if defined(SHENMUE_S1_SHC)
    if (allEvaluated && 1.1920929e-07f < SHEN_FABS(motion->currentMotionScale - motion->targetMotionScale) && 1.1920929e-07f < SHEN_FABS(motion->currentMotionScale)) {
        Matrix4x4 rootFrame;
#else
    if (allEvaluated && SHEN_FABS(motion->currentMotionScale - motion->targetMotionScale) > 1.1920929e-07f && SHEN_FABS(motion->currentMotionScale) > 1.1920929e-07f) {
#endif
        const float ratio = motion->targetMotionScale / motion->currentMotionScale;
        node = MOTN_FindNode(4, ((MotionNodeRuntime *)(motion->activeNodes)));
        if (node) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(node->transform);
            Matrix4x4_Push(nullptr);
            Matrix4x4_Scale(ratio, ratio, ratio);
            GetMatrix(&rootFrame);
            Matrix4x4_Pop(1);
            Matrix4x4_Invert(nullptr);
            Matrix4x4_RecursiveRotateMatrix(node, &rootFrame);
            Matrix4x4_Pop(1);
        }
    }
    motion->previousPlaybackRate = motion->playbackRate;
    motion->entityEuler.x = savedEuler[0];
    motion->entityEuler.y = savedEuler[1];
    motion->entityEuler.z = savedEuler[2];
    motion->nextEntityEuler.x = savedNextEuler[0];
    motion->nextEntityEuler.y = savedNextEuler[1];
    motion->nextEntityEuler.z = savedNextEuler[2];
    MOTN_UpdateRootMotionDelta(motion);
    MOTI_StorePreviousRootRotation(motion);
    motion->previousNodes = motion->activeNodes;
    extracted = ((uint32_t)(MOTI_GetNodeYaw(2, motion)));
    motion->extractedYaw = ((int32_t)(extracted));
    motion->spineYaw = MOTN_ExtractSpineYaw(motion);
    motion->trackedNodeIndex = 10;
    if (motion->externalTransform) {
        Vector3 offset;
        Vector3 *const translation = &offset;
        if (motion->externalTransformAnchorNodeId != -1) {
            node = MOTN_FindNode(motion->externalTransformAnchorNodeId, ((MotionNodeRuntime *)(motion->activeNodes)));
            if (!node)
                node = ((MotionNodeRuntime *)(motion->activeNodes));
            offset.x = -node->transform->rows[3].x;
            offset.y = -node->transform->rows[3].y;
            offset.z = -node->transform->rows[3].z;
            AddFloatToIntArray(((MotionNodeRuntime *)(motion->activeNodes)), &offset);
        } else {
            translation->x = motion->externalTransform->rows[3].x;
            translation->y = motion->externalTransform->rows[3].y;
            translation->z = motion->externalTransform->rows[3].z;
            Matrix4x4_Push(nullptr);
            UnitCurrentMatrix();
            Matrix4x4_preTranslate(translation->x, translation->y, translation->z);
            Matrix4x4_Invert(nullptr);
            for (node = ((MotionNodeRuntime *)(motion->activeNodes)); node->nodeId != -1; ++node) {
                Matrix4x4_Push(nullptr);
                Matrix4x4_Multiply(node->transform);
                GetMatrix(node->transform);
                Matrix4x4_Pop(1);
            }
            Matrix4x4_Pop(1);
        }
        ApplyBoneTransformRecursive(((MotionNodeRuntime *)(motion->activeNodes)), motion->externalTransform);
        motion->poseEvaluationStage = savedStage;
        motion->poseEvaluationSucceeded = 1;
    }
    if (g_motionSoundEnabled) {
        const float currentTime = motion->frameTimer + motion->residualFrameTime;
        if (currentTime < previousTime) {
            motion->soundCommand = MOTN_FindSoundCommand(motion->currentAnimId, previousTime, motion->frameEnd);
            if (!motion->soundCommand)
                motion->soundCommand = MOTN_FindSoundCommand(motion->currentAnimId, motion->frameStart, currentTime);
        } else {
            motion->soundCommand = MOTN_FindSoundCommand(motion->currentAnimId, previousTime, currentTime);
            if (!motion->soundCommand)
                motion->soundCommand = ((int32_t)(GetRandomSoundEffectForAnim(motion->currentAnimId, previousTime, currentTime)));
        }
#if defined(MOTN_UPDATE_EVALUATORS)
        {
            if (!motion->soundCommand && g_motnBasePoseOnly && motion->requestedAnimId == 1374 && motion->currentAnimId == 903 && motion->interpolationMode) {
#else
        if (!motion->soundCommand) {
            if (g_motnBasePoseOnly && motion->requestedAnimId == 1374 && motion->currentAnimId == 903 && motion->interpolationMode) {
#endif
                const float previousEnd = previousFrameTimer + motion->smoothedFrameDelta;
                if (!(motion->soundCommand = MOTN_FindSoundCommand(1374, previousFrameTimer, previousEnd)) && motion->previousFrameEnd < previousEnd)
                    motion->soundCommand =
                        MOTN_FindSoundCommand(1374, motion->previousFrameStart, (motion->previousFrameStart + previousEnd) - motion->previousFrameEnd);
            }
            if (!motion->soundCommand &&
                (motion->requestedAnimId == 1374 || motion->requestedAnimId == 603 || motion->requestedAnimId == 607 || motion->requestedAnimId == 604 ||
                    motion->requestedAnimId == 608 || motion->requestedAnimId == 605 || motion->requestedAnimId == 609 || motion->requestedAnimId == 606 ||
                    motion->requestedAnimId == 610) &&
                motion->currentAnimId == 903 && motion->interpolationMode && !(motion->motionFlags & 0x10000U) && g_motionSoundEnabled)
                motion->soundCommand = MOTN_FindSoundCommand(1374, 0.0f, motion->previousPlaybackRate);
        }
    }
    motion->rootAngleFlags &= ~0x800U;
    MOTN_RestoreDenormalMode();
    return ((int8_t)(motion->poseEvaluationSucceeded));
}

#if defined(MOTN_UPDATE_EVALUATORS)

#include "s1/motion_sequence_dc.h"
#include "s1/motion_cubic_dc.h"
#include "s1/motion_contact_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_rig_pose_dc.h"
#include "s1/motion_evaluate_blends_dc.inc"
#undef MOTN_FRAME_DELTA
#undef MOTN_UPDATE_EVALUATORS
#endif
