#include "shenmue_dc.h"
#include "s1/motion_update_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#include <umachine.h>
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/initialization_dc.h"
#include "s1/motion_events_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/task/motf_dc.h"
#include <mathf.h>

uint32_t g_motionDenormalModeChanged = 0;
uint32_t g_motnIgnoreArmIK = 0;
int32_t g_currentMotionUpdateMode = 0;
uint32_t g_motionSoundEnabled = 1;
int32_t g_motnRightKneeValid = 0;
int32_t g_motnRightAnkleValid = 0;
int32_t g_motnLeftKneeValid = 0;
int32_t g_motnLeftAnkleValid = 0;
Vector3 g_motnRightKnee = SHEN_ZERO;
Vector3 g_motnRightAnkle = SHEN_ZERO;
Vector3 g_motnLeftKnee = SHEN_ZERO;
Vector3 g_motnLeftAnkle = SHEN_ZERO;

void AddFloatToIntArray(MotionNodeRuntime *node, const Vector3 *offset) {
    int32_t child;
    node->transform->rows[3].x += offset->x;
    node->transform->rows[3].y += offset->y;
    node->transform->rows[3].z += offset->z;
    for (child = 0; child < ((int8_t)(node->childCount)); ++child)
        AddFloatToIntArray(node->children[child], offset);
}

void ApplyBoneTransformRecursive(MotionNodeRuntime *node, const Matrix4x4 *matrix) {
    int32_t child;
    Matrix4x4_Push(nullptr);
    LoadMatrix(matrix);
    Matrix4x4_Multiply(node->transform);
    GetMatrix(node->transform);
    Matrix4x4_Pop(1);
    for (child = 0; child < ((int8_t)(node->childCount)); ++child)
        ApplyBoneTransformRecursive(node->children[child], matrix);
}

void Matrix4x4_RecursiveRotateMatrix(MotionNodeRuntime *node, const Matrix4x4 *matrix) {
    int32_t child;
    Matrix4x4_Push(nullptr);
    Matrix4x4_Multiply(node->transform);
    GetMatrix(node->transform);
    LoadMatrix(matrix);
    Matrix4x4_Multiply(node->transform);
    GetMatrix(node->transform);
    Matrix4x4_Pop(1);
    for (child = 0; child < ((int8_t)(node->childCount)); ++child)
        Matrix4x4_RecursiveRotateMatrix(node->children[child], matrix);
}

void MOTN_EnableDenormalFlush() {
    uint32_t changed;
    uint32_t fpscr;
    fpscr = get_fpscr();
    changed = 0;
    if (!(fpscr & 0x40000U)) {
        changed = 1;
        fpscr |= 0x40000U;
        set_fpscr(fpscr);
    }
    g_motionDenormalModeChanged = changed;
}

void MOTN_RestoreDenormalMode() {
    uint32_t fpscr;
    fpscr = get_fpscr();
    if (g_motionDenormalModeChanged) {
        fpscr &= ~0x40000U;
        set_fpscr(fpscr);
    }
}

void MOTN_UpdateFrameTimer(MotionInformationWork *motion) {
    if (!(motion->forcedFrameTime < motion->frameStart) && !(motion->frameEnd < motion->forcedFrameTime)) {
        motion->frameTimer = motion->forcedFrameTime;
        motion->forcedFrameTime = -1.0f;
        if ((motion->motionFlags & 0x800U) || (motion->motionFlags & 0x1000000U))
            motion->frameTimerRef = -1.0f;
        else if (!(motion->frameTimer - motion->playbackRate < 0.0f))
            motion->frameTimerRef = motion->frameTimer - motion->playbackRate;
        else
            motion->frameTimerRef = motion->frameTimer;
    }
    if (motion->frameTimer < motion->frameStart)
        motion->frameTimer = motion->frameStart;
    if (motion->frameTimer > motion->frameEnd)
        motion->frameTimer = motion->frameEnd;
}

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
    delta->z = 0.0f;
    delta->y = 0.0f;
    delta->x = 0.0f;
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

uint16_t MOTN_ExtractSpineYaw(MotionInformationWork *motion) {
    Vector3 yAxis;
    Vector3 zAxis;
    uint16_t yaw;
    const MotionNodeRuntime *const node = MOTN_FindNode(2, ((MotionNodeRuntime *)(motion->activeNodes)));
    if (!node)
        return 0;
    zAxis.x = node->transform->rows[2].x;
    zAxis.y = 0.0f;
    zAxis.z = node->transform->rows[2].z;
    if (Vector3_CalcMagnitude(&zAxis) > 1.1920929e-07f) {
        yaw = ArcTan2Fixed(zAxis.x, zAxis.z) - 0x4000;
    } else {
        yAxis.x = node->transform->rows[1].x;
        yAxis.y = 0.0f;
        yAxis.z = node->transform->rows[1].z;
        yaw = ArcTan2Fixed(yAxis.x, yAxis.z);
    }
    return yaw;
}

void MOTI_StorePreviousRootRotation(MotionInformationWork *motion) {
    motion->previousEntityEuler.x = motion->entityEuler.x;
    motion->previousEntityEuler.y = motion->entityEuler.y;
    motion->previousEntityEuler.z = motion->entityEuler.z;
    motion->lastTurnEulerDelta.x = motion->activeTurnEulerDelta.x;
    motion->lastTurnEulerDelta.y = motion->activeTurnEulerDelta.y;
    motion->lastTurnEulerDelta.z = motion->activeTurnEulerDelta.z;
}

int32_t MOTI_Update(MotionInformationWork *motion) {
    uint8_t savedStage;
    int32_t basePose;
    Matrix4x4 rootFrame;
    Matrix4x4 scaledFrame;
    float scratchBlend;
    Vector3 *delta;
    Vector3 view;
    MotionNodeRuntime *node;
    int32_t playResult;
    Vector3i savedEntityEuler;
    Vector3i savedNextEntityEuler;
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
        motion->poseEvaluationSucceeded = ((uint8_t)(MT5_TestPrimaryClipSphere(&motion->rootPreTranslate, 2.0f)));
        if (!motion->poseEvaluationSucceeded) {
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
    if (!motion->pendingAnimId && !MOTN_GetDataForAnimId(motion->currentAnimId))
        motion->pendingAnimId = ((uint16_t)(kBasePoseMotionIds[motion->basePoseTemplateIndex]));
    g_motnLeftKneeValid = 0;
    g_motnRightKneeValid = 0;
    g_motnLeftAnkleValid = 0;
    g_motnRightAnkleValid = 0;
    node = MOTN_FindNode(15, ((MotionNodeRuntime *)(g_pMotion->activeNodes)));
    if (node && (node->u.u.bindFlags & 2U)) {
        g_motnRightKnee.x = node->transform->rows[3].x;
        g_motnRightKnee.y = node->transform->rows[3].y;
        g_motnRightKnee.z = node->transform->rows[3].z;
        g_motnRightKneeValid = 1;
    }
    node = MOTN_FindNode(17, node);
    if (node && (node->u.u.bindFlags & 2U)) {
        g_motnRightAnkle.x = node->transform->rows[3].x;
        g_motnRightAnkle.y = node->transform->rows[3].y;
        g_motnRightAnkle.z = node->transform->rows[3].z;
        g_motnRightAnkleValid = 1;
    }
    node = MOTN_FindNode(9, ((MotionNodeRuntime *)(g_pMotion->activeNodes)));
    if (node && (node->u.u.bindFlags & 2U)) {
        g_motnLeftKnee.x = node->transform->rows[3].x;
        g_motnLeftKnee.y = node->transform->rows[3].y;
        g_motnLeftKnee.z = node->transform->rows[3].z;
        g_motnLeftKneeValid = 1;
    }
    node = MOTN_FindNode(11, node);
    if (node && (node->u.u.bindFlags & 2U)) {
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
        if (motion->updateMode)
            motion->motionFlags &= ~0x10000U;
    }
    g_currentMotionUpdateMode = ((int8_t)(motion->updateMode));
    motion->updateMode = 0;
    MOTN_UpdateFrameTimer(motion);
    savedEntityEuler.x = motion->entityEuler.x;
    savedEntityEuler.y = motion->entityEuler.y;
    savedEntityEuler.z = motion->entityEuler.z;
    if (motion->activeTurnEulerDelta.y)
        MOTN_ApplyTurnCurve(motion->frameStart, motion->frameTimer, motion->frameEnd, &motion->activeTurnEulerDelta, &motion->entityEuler);
    savedNextEntityEuler.x = motion->nextEntityEuler.x;
    savedNextEntityEuler.y = motion->nextEntityEuler.y;
    savedNextEntityEuler.z = motion->nextEntityEuler.z;
    if (motion->previousTurnEulerDelta.y)
        MOTN_ApplyTurnCurve(
            motion->previousFrameStart, motion->previousFrameTimer, motion->previousFrameEnd, &motion->previousTurnEulerDelta, &motion->nextEntityEuler);
    previousTime = motion->residualFrameTime == 0.0f ? motion->frameTimer : motion->frameStart + motion->residualFrameTime;
    previousFrameTimer = motion->previousFrameTimer;
    if (motion->motionFlags & 4U)
        motion->previousAnimId = 0xffffU;
    if (motion->motionFlags & 0x1000000U)
        motion->frameTimerRef = -1.0f;
    if (!motion->secondaryAnimId && motion->queuedSecondaryAnimId) {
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
        motion->poseEvaluationSucceeded = ((uint8_t)(MOTN_EvaluateRawMotion(motion)));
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
        njUnitMatrix(nullptr);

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
    if (g_pMotion->worldTargets[3]) {
        if (!(g_pMotion->rootAngleFlags & 0x1000000U)) {
            g_pMotion->leftAnkleTargetBlendFrames = 8;
        } else {
            g_pMotion->leftAnkleTargetBlendFrames++;
            if (g_pMotion->leftAnkleTargetBlendFrames > 8)
                g_pMotion->leftAnkleTargetBlendFrames = 8;
        }
    } else if (g_pMotion->leftAnkleTargetBlendFrames > 0) {
        if (!(g_pMotion->rootAngleFlags & 0x1000000U))
            g_pMotion->leftAnkleTargetBlendFrames = 0;
        else
            g_pMotion->leftAnkleTargetBlendFrames--;
    }
    if (g_pMotion->worldTargets[4]) {
        if (!(g_pMotion->rootAngleFlags & 0x1000000U)) {
            g_pMotion->rightAnkleTargetBlendFrames = 8;
        } else {
            g_pMotion->rightAnkleTargetBlendFrames++;
            if (g_pMotion->rightAnkleTargetBlendFrames > 8)
                g_pMotion->rightAnkleTargetBlendFrames = 8;
        }
    } else if (g_pMotion->rightAnkleTargetBlendFrames > 0) {
        if (!(g_pMotion->rootAngleFlags & 0x1000000U))
            g_pMotion->rightAnkleTargetBlendFrames = 0;
        else
            g_pMotion->rightAnkleTargetBlendFrames--;
    }
    if (motion->secondaryAnimId) {
        float rate = motion->secondaryPlaybackRate;
        if (g_framePresentationPermission > 0)
            rate *= 1.1875f;
        else if (!g_framePresentationPermission)
            rate *= 0.0625f;
        if (MOTN_AdvanceFrameTimer(&motion->secondaryFrameTimer, &motion->secondaryFrameTimerRef, &motion->secondaryResidualFrameTime,
                motion->secondaryLookupAnimId == 0xffffU, 0, motnGetRootMotionEndMarker(motion->secondaryAnimId), motion->secondaryFrameStart,
                motion->secondaryFrameEnd, rate)) {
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
        if (node && (node->u.u.bindFlags & 2U))
            motion->rightHandRotationAngle = AdjustBoneRotation(node, motion->handRotationBlend, ((int16_t)(motion->rightHandRotationAngle)));
        node = MOTN_FindNode(13, ((MotionNodeRuntime *)(motion->activeNodes)));
        if (node && (node->u.u.bindFlags & 2U))
            motion->leftHandRotationAngle = AdjustBoneRotation(node, motion->handRotationBlend, ((int16_t)(motion->leftHandRotationAngle)));
    } else {
        motion->rightHandRotationAngle = 0;
        motion->leftHandRotationAngle = 0;
    }
    allEvaluated = true;
    for (node = ((MotionNodeRuntime *)(motion->activeNodes)); node->nodeId != -1; ++node) {
        if (!(node->u.u.bindFlags & 2U))
            allEvaluated = false;
    }
    if (allEvaluated && SHEN_FABS(-motion->currentMotionScale + 1.0f) > 1.1920929e-07f) {
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(motion->rootPreTranslate.x, motion->rootPreTranslate.y, motion->rootPreTranslate.z);
        Matrix4x4_SetViewMatrixFromEuler(motion->entityEuler.x, motion->entityEuler.y, motion->entityEuler.z);
        GetMatrix(&rootFrame);
        Matrix4x4_Push(nullptr);
        Matrix4x4_Scale(motion->currentMotionScale, motion->currentMotionScale, motion->currentMotionScale);
        GetMatrix(&scaledFrame);
        Matrix4x4_Pop(1);
        njInvertMatrix(nullptr);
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
    if (allEvaluated && SHEN_FABS(motion->currentMotionScale - motion->targetMotionScale) > 1.1920929e-07f && SHEN_FABS(motion->currentMotionScale) > 1.1920929e-07f) {
        const float ratio = motion->targetMotionScale / motion->currentMotionScale;
        node = MOTN_FindNode(4, ((MotionNodeRuntime *)(motion->activeNodes)));
        if (node) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(node->transform);
            Matrix4x4_Push(nullptr);
            Matrix4x4_Scale(ratio, ratio, ratio);
            GetMatrix(&rootFrame);
            Matrix4x4_Pop(1);
            njInvertMatrix(nullptr);
            Matrix4x4_RecursiveRotateMatrix(node, &rootFrame);
            Matrix4x4_Pop(1);
        }
    }
    motion->previousPlaybackRate = motion->playbackRate;
    motion->entityEuler.x = savedEntityEuler.x;
    motion->entityEuler.y = savedEntityEuler.y;
    motion->entityEuler.z = savedEntityEuler.z;
    motion->nextEntityEuler.x = savedNextEntityEuler.x;
    motion->nextEntityEuler.y = savedNextEntityEuler.y;
    motion->nextEntityEuler.z = savedNextEntityEuler.z;
    MOTN_UpdateRootMotionDelta(motion);
    MOTI_StorePreviousRootRotation(motion);
    motion->previousNodes = motion->activeNodes;
    extracted = ((uint32_t)(MOTI_GetNodeYaw(2, motion)));
    motion->extractedYaw = ((int32_t)(extracted));
    motion->spineYaw = MOTN_ExtractSpineYaw(motion);
    motion->trackedNodeIndex = 10;
    if (motion->externalTransform) {
        Vector3 offset;
        if (motion->externalTransformAnchorNodeId != -1) {
            node = MOTN_FindNode(motion->externalTransformAnchorNodeId, ((MotionNodeRuntime *)(motion->activeNodes)));
            if (!node)
                node = ((MotionNodeRuntime *)(motion->activeNodes));
            offset.x = -node->transform->rows[3].x;
            offset.y = -node->transform->rows[3].y;
            offset.z = -node->transform->rows[3].z;
            AddFloatToIntArray(((MotionNodeRuntime *)(motion->activeNodes)), &offset);
        } else {
            offset.x = motion->externalTransform->rows[3].x;
            offset.y = motion->externalTransform->rows[3].y;
            offset.z = motion->externalTransform->rows[3].z;
            Matrix4x4_Push(nullptr);
            UnitCurrentMatrix();
            Matrix4x4_preTranslate(offset.x, offset.y, offset.z);
            njInvertMatrix(nullptr);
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
        if (!motion->soundCommand) {
            if (g_motnBasePoseOnly && motion->requestedAnimId == 1374 && motion->currentAnimId == 903 && motion->interpolationMode) {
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

#endif
