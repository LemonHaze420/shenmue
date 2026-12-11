#include "shenmue_dc.h"
#include "s1/motion_sequence_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_evaluation_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_update_dc.h"
#include <mathf.h>

int32_t MOTI_EvaluateCubicSequenceBlend(MotionInformationPrefix *motion) {
    float halfAmount;
    float headAmount;
    float secondAmount;
    float distance;
    float frameDuration;
    Matrix4x4 frame;
    Vector3 right;
    Vector3 left;
    float centre;
    float outsideRadius;
    Vector3 offset;
    float length;
    Matrix4x4 *rootFrame;
    float amount;
    MotionNodeRuntime *head;
    MotionNodeRuntime *firstArm;
    MotionNodeRuntime *secondArm;
    MotionNodeRuntime *firstLeg;
    MotionNodeRuntime *secondLeg;
    MotionNodeRuntime *firstHand;
    MotionNodeRuntime *secondHand;
    MotionNodeRuntime *activeFirstHand;
    MotionNodeRuntime *activeSecondHand;
    MotionNodeRuntime *rightAnkle;
    MotionNodeRuntime *leftAnkle;
    MotionNodeRuntime *activeRightAnkle;
    MotionNodeRuntime *activeLeftAnkle;
    Vector3 rootDelta;
    float rootOffset;
    float firstHandOffset;
    float secondHandOffset;
    Vector3 rightAdjustment = {0.0f, 0.0f, 0.0f};
    Vector3 leftAdjustment = {0.0f, 0.0f, 0.0f};
    Vector3 rightWorldAdjustment = {0.0f, 0.0f, 0.0f};
    Vector3 leftWorldAdjustment = {0.0f, 0.0f, 0.0f};
    g_motnEntityEuler = &motion->rootRotation;
    g_motnNextEntityEuler = &motion->nextRootRotation;
    g_motnFrameCount = MOTN_GetFrameCountFromAnimId(motion->currentAnimationId);
    g_motnFrameStart = motion->primaryStartFrame;
    g_motnResidualTime = motion->primaryTimeOffset;
    g_motnTimerRef = motion->previousMotionRate;
    g_motnFrameEnd = motion->primaryEndFrame;
    g_motnMirror = (motion->motionFlags & 0x20000U) != 0;
    g_motnReverse = motion->motionFlags & 0x20U;
    motion->poseEvaluationSucceeded = ((uint8_t)(MOTN_EvaluatePrimaryFCVPose(motion->cameraPresetMetric, motion->cachedNodes, &motion->rootReferencePosition,
        ((int8_t)(motion->poseEvaluationStage)), &motion->rootOffsetPosition)));
    if (!motion->poseEvaluationSucceeded) {
        if (((int8_t)(motion->poseEvaluationStage)) > 1) {
            motion->updateMode = 2;
            return 0;
        }
        if (motion->poseEvaluationStage == 1)
            motion->updateMode = 1;
    }
    if (motion->blendFramesRemaining)
        --motion->blendFramesRemaining;
    amount = ((((float)(motion->blendFramesTotal)) - ((float)(motion->blendFramesRemaining))) / ((float)(motion->blendFramesTotal))) * 2.0f;
    halfAmount = amount * 0.5f;
    MOTN_SetNodeInterpolation(halfAmount > 1.0f ? 1.0f : halfAmount, motion->blendTargetNodes);
    head = MOTN_FindNode(4, motion->blendTargetNodes);
    firstArm = MOTN_FindNode(g_cubicSequenceDirection ? 14 : 8, motion->blendTargetNodes);
    secondArm = MOTN_FindNode(g_cubicSequenceDirection ? 8 : 14, motion->blendTargetNodes);
    firstLeg = MOTN_FindNode(g_cubicSequenceDirection ? 30 : 23, motion->blendTargetNodes);
    secondLeg = MOTN_FindNode(g_cubicSequenceDirection ? 23 : 30, motion->blendTargetNodes);
    firstHand = MOTN_FindNode(g_cubicSequenceDirection ? 33 : 26, motion->blendTargetNodes);
    secondHand = MOTN_FindNode(g_cubicSequenceDirection ? 26 : 33, motion->blendTargetNodes);
    activeFirstHand = MOTN_FindNode(g_cubicSequenceDirection ? 33 : 26, motion->cachedNodes);
    activeSecondHand = MOTN_FindNode(g_cubicSequenceDirection ? 26 : 33, motion->cachedNodes);
    rightAnkle = MOTN_FindNode(17, motion->blendTargetNodes);
    leftAnkle = MOTN_FindNode(11, motion->blendTargetNodes);
    activeRightAnkle = MOTN_FindNode(17, motion->cachedNodes);
    activeLeftAnkle = MOTN_FindNode(11, motion->cachedNodes);
    headAmount = amount * 0.7f;
    MOTN_SetBranchInterpolation(headAmount > 1.0f ? 1.0f : headAmount, head);
    MOTN_SetBranchInterpolation(halfAmount > 1.0f ? 1.0f : halfAmount, firstArm);
    MOTN_SetBranchInterpolation(halfAmount > 1.0f ? 1.0f : halfAmount, secondArm);
    MOTN_SetBranchInterpolation(amount > 1.0f ? 1.0f : amount, firstLeg);
    secondAmount = amount + -1.0f;
    MOTN_SetBranchInterpolation(secondAmount < 0.0f ? 0.0f : secondAmount, secondLeg);
    rootDelta.x = motion->cachedNodes->effectorPosition.x - motion->blendTargetNodes->effectorPosition.x;
    rootDelta.y = motion->cachedNodes->effectorPosition.y - motion->blendTargetNodes->effectorPosition.y;
    rootDelta.z = motion->cachedNodes->effectorPosition.z - motion->blendTargetNodes->effectorPosition.z;
    distance = Vector3_CalcMagnitude(&(rootDelta));
    frameDuration = 0.03333333f;
    rootOffset = MOTN_EvaluateSequenceCurve((18.0f * motion->cachedNodes->interpolationAmount) * frameDuration, 4, kMotionSequenceRootCurve) + -1.0999999f;
    motion->blendTargetNodes->effectorPosition.y += rootOffset;
    motion->cachedNodes->effectorPosition.y += rootOffset;
    firstHandOffset = distance *
        (MOTN_EvaluateSequenceCurve(SHEN_FMA(23.0f, firstLeg->interpolationAmount, 13.0f) * frameDuration, 5, kMotionSequenceHandCurve) + -0.13999999f);
    firstHand->effectorPosition.y += firstHandOffset;
    activeFirstHand->effectorPosition.y += firstHandOffset;
    secondHandOffset = distance *
        (MOTN_EvaluateSequenceCurve(SHEN_FMA(23.0f, secondLeg->interpolationAmount, 13.0f) * frameDuration, 5, kMotionSequenceHandCurve) + -0.13999999f);
    secondHand->effectorPosition.y += secondHandOffset;
    activeSecondHand->effectorPosition.y += secondHandOffset;
    MOTN_UpdateSequenceAnchors(motion->blendTargetNodes, motion->cachedNodes);

    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    Matrix4x4_SetViewMatrixFromEuler(0, -g_motnSequenceYaw - g_motnEntityEuler->y, 0);
    njTranslate(nullptr, g_motnSequenceRightAnkle.x - g_motnSequenceRoot.x, 0.0f, g_motnSequenceRightAnkle.z - g_motnSequenceRoot.z);
    GetMatrix(&frame);
    right.x = frame.rows[3].x;
    right.y = frame.rows[3].y;
    right.z = frame.rows[3].z;
    Matrix4x4_Pop(1);
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    Matrix4x4_SetViewMatrixFromEuler(0, -g_motnSequenceYaw - g_motnEntityEuler->y, 0);
    njTranslate(nullptr, g_motnSequenceLeftAnkle.x - g_motnSequenceRoot.x, 0.0f, g_motnSequenceLeftAnkle.z - g_motnSequenceRoot.z);
    GetMatrix(&frame);
    left.x = frame.rows[3].x;
    left.y = frame.rows[3].y;
    left.z = frame.rows[3].z;
    Matrix4x4_Pop(1);
    centre = 0.29999998f;
    outsideRadius = 0.54999995f;
    offset.x = right.x - -centre;
    offset.y = 0.0f;
    offset.z = right.z - centre;
    length = Vector3_CalcMagnitude(&(offset));
    if (length < outsideRadius) {
        rightAdjustment.x = (offset.x / length) * (outsideRadius - length);
        rightAdjustment.z = (offset.z / length) * (outsideRadius - length);
        right.x += rightAdjustment.x;
        right.z += rightAdjustment.z;
    }
    length = Vector3_CalcMagnitude(&(right));
    if (length < 0.25f) {
        rightAdjustment.x = SHEN_FMA(0.25f - length, right.x / length, rightAdjustment.x);
        rightAdjustment.z = SHEN_FMA(0.25f - length, right.z / length, rightAdjustment.z);
    }
    offset.x = left.x - centre;
    offset.y = 0.0f;
    offset.z = left.z - centre;
    length = Vector3_CalcMagnitude(&(offset));
    if (length < outsideRadius) {
        leftAdjustment.x = (offset.x / length) * (outsideRadius - length);
        leftAdjustment.z = (offset.z / length) * (outsideRadius - length);
        left.x += leftAdjustment.x;
        left.z += leftAdjustment.z;
    }
    length = Vector3_CalcMagnitude(&(left));
    if (length < 0.25f) {
        leftAdjustment.x = SHEN_FMA(0.25f - length, left.x / length, leftAdjustment.x);
        leftAdjustment.z = SHEN_FMA(0.25f - length, left.z / length, leftAdjustment.z);
    }
    rootFrame = &(*motion->blendTargetNodes->transform);
    rightWorldAdjustment.x = SHEN_FMA(rightAdjustment.x, rootFrame->rows[0].x, rootFrame->rows[2].x * rightAdjustment.z);
    rightWorldAdjustment.z = SHEN_FMA(rightAdjustment.x, rootFrame->rows[0].z, rootFrame->rows[2].z * rightAdjustment.z);
    leftWorldAdjustment.x = SHEN_FMA(leftAdjustment.x, rootFrame->rows[0].x, rootFrame->rows[2].x * leftAdjustment.z);
    leftWorldAdjustment.z = SHEN_FMA(leftAdjustment.x, rootFrame->rows[0].z, rootFrame->rows[2].z * leftAdjustment.z);
    rightAnkle->effectorPosition.x += rightWorldAdjustment.x;
    rightAnkle->effectorPosition.z += rightWorldAdjustment.z;
    leftAnkle->effectorPosition.x += leftWorldAdjustment.x;
    leftAnkle->effectorPosition.z += leftWorldAdjustment.z;
    activeRightAnkle->effectorPosition.x += rightWorldAdjustment.x;
    activeRightAnkle->effectorPosition.z += rightWorldAdjustment.z;
    activeLeftAnkle->effectorPosition.x += leftWorldAdjustment.x;
    activeLeftAnkle->effectorPosition.z += leftWorldAdjustment.z;
    if (motion->motionCallback)
        motion->motionCallback(motion, motion->motionCallbackUser);
    if (motion->footPlantingCallback)
        motion->footPlantingCallback(motion);
    MOTN_ApplyArmTargetsAndLengthClamp(motion->blendTargetNodes, motion->cachedNodes);
    MOTN_ApplyBlendedHierarchyTransform(motion->cachedNodes, motion->blendTargetNodes, motion->cachedNodes);
    MOTN_RestoreAnklePositions(motion->blendTargetNodes, motion->cachedNodes);
    firstHand->effectorPosition.y -= firstHandOffset;
    secondHand->effectorPosition.y -= secondHandOffset;
    motion->blendTargetNodes->effectorPosition.y -= rootOffset;
    rightAnkle->effectorPosition.x -= rightWorldAdjustment.x;
    rightAnkle->effectorPosition.z -= rightWorldAdjustment.z;
    leftAnkle->effectorPosition.x -= leftWorldAdjustment.x;
    leftAnkle->effectorPosition.z -= leftWorldAdjustment.z;
    if (!motion->blendFramesRemaining)
        motion->motionFlags &= ~0x10000U;
    return 1;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const MotionSequenceCurveKey kMotionSequenceHandCurve[5] = {{0.0f, 0.0f, -0.076625995f, 0.116955996f},
    {0.53333294f, 0.39049298f, 0.39049098f, 0.173806f}, {0.733333f, -0.301134f, -0.30113298f, 0.296129f}, {1.0f, -0.252197f, -0.270878f, 0.164144f},
    {1.19999993f, -0.076625995f, -0.076625995f, 0.116955996f}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const MotionSequenceCurveKey kMotionSequenceRootCurve[4] = {{0.0f, 0.0f, 0.24647099f, 1.09343994f},
    {0.63333297f, 0.28016698f, 0.28016597f, 1.10435998f}, {1.16666698f, 0.080744f, 0.0f, 1.08863997f}, {1.19999993f, 0.0f, 0.24647099f, 1.09343994f}};
#endif
