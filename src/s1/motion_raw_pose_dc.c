#include "shenmue_dc.h"
#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_clock_dc.h"
#include "s1/motion_evaluation_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_update_dc.h"
#include <mathf.h>

void MOTN_ResolveRawFrame(MotionInformationPrefix *motion, MotionRawFrameContext *context) {
    context->fraction = motion->cameraPresetMetric - (float)(int32_t)motion->cameraPresetMetric;
    context->referenceFraction = motion->previousMotionRate - (float)(int32_t)motion->previousMotionRate;
    if (motion->secondaryNodeId)
        context->secondaryNodeId = (uint8_t)motion->secondaryNodeId;
    else
        context->secondaryNodeId = 0xffU;
    context->flags = 0;
    context->headLookPrevious = motion->headLookAnglePrevious;
    context->headLookBlendTimer = motion->headLookBlendTimer;
    MOTN_ResolveRawWords(context, motion->currentAnimationId, (int32_t)motion->cameraPresetMetric, 0);
    MOTN_ResolveRawWords(context, motion->secondaryAnimationId, (int32_t)motion->secondaryFrameTimer, 1);
    MOTN_ResolveRawRecords(context, motion->currentAnimationId, (int32_t)motion->cameraPresetMetric);
    MOTN_ResolveRawReferenceRecords(context, motion->currentAnimationId, (int32_t)motion->previousMotionRate);
    MOTN_ResolveRawPreviousWords(context, motion->requestedAnimationId, (int32_t)motion->previousFrameTimer);
    context->entityYaw = motion->rootRotation.y;
}

static int32_t EvaluateRawPose(MotionInformationPrefix *motion, MotionNodeRuntime *root, int8_t stage) {
    MotionRawFrameContext context;
    g_motnRawIKFlag = 0;
    g_motnMirror = (g_pMotion->motionFlags & 0x20000U) != 0;

    MOTN_ResolveRawFrame(motion, &context);
    MOTN_ReadRawRootPosition(motion, &context);
    context.rootPosition.x *= root->timeScale;
    context.rootPosition.y *= root->timeScale;
    context.rootPosition.z *= root->timeScale;
    root->effectorPosition = context.rootPosition;
    {
    struct Vector3s initialValue0 = {0};
    initialValue0.x = context.currentWords[0][0];
    initialValue0.y = context.currentWords[0][1];
    initialValue0.z = context.currentWords[0][2];
    root->bindEuler = initialValue0;
}
    if (!MOTN_TestRawRootVisibility(motion, &context, stage)) {
        int32_t child;
        Matrix4x4_Push(nullptr);
        MOTN_ApplyRawRootTransform(motion, &context, root);
        njGetTranslation(nullptr, &root->effectorPosition);
        GetMatrix(root->transform);
        root->bindFlags |= 2U;
        for (child = stage == 1 && (context.flags & 2U) ? 1 : 0; child < ((int8_t)(root->childCount)); ++child)
            MOTN_EvaluateRawNode(root->children[child], &context, context.currentWords[0], context.nextWords[0]);
        Matrix4x4_Pop(1);
    }
    return ((int8_t)(context.visible));
}

static void ApplyRawBlendRoot(MotionInformationPrefix *motion, MotionNodeRuntime *source, MotionNodeRuntime *active, const MotionRawFrameContext *context) {
    const Vector3 *position;
    const Vector3i *euler;
    const Vector3s *bind;
    float y;
    Matrix4x4 blended;
    const float amount = source->interpolationAmount;
    UnitCurrentMatrix();
    position = &motion->rootReferencePosition;
    Matrix4x4_preTranslate(position->x, position->y, position->z);
    euler = g_motnEntityEuler;
    if (euler)
        Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
    position = &context->rootPosition;
    Matrix4x4_preTranslate(position->x, position->y, position->z);
    GetTranslation(&active->effectorPosition);
    UnitCurrentMatrix();
    y = SHEN_FMA(1.0f - amount, source->effectorPosition.y, amount * active->effectorPosition.y);
    position = &active->effectorPosition;
    Matrix4x4_preTranslate(position->x, y, position->z);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    euler = g_motnNextEntityEuler;
    if (euler)
        Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
    bind = &source->bindEuler;
    Matrix4x4_SetViewMatrixFromEuler(bind->x, bind->y, bind->z);
    GetMatrix(&g_motnRawBlendStart);
    UnitCurrentMatrix();
    if (g_motnEntityEuler)
        Matrix4x4_SetViewMatrixFromEuler(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
    bind = &active->bindEuler;
    Matrix4x4_SetViewMatrixFromEuler(bind->x, bind->y, bind->z);
    GetMatrix(&g_motnRawBlendEnd);
    Matrix4x4_Pop(1);

    Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &blended, &g_motnRawBlendStart, &g_motnRawBlendEnd) ? &blended : &g_motnRawBlendEnd);
    GetMatrix(active->transform);
}

static int32_t EvaluateRawBlendPose(MotionInformationPrefix *motion, MotionNodeRuntime *source, MotionNodeRuntime *active, int8_t stage) {
    MotionRawFrameContext context;
    g_motnRawParentUnrotated = 0;
    g_motnRawIKFlag = 0;
    g_motnMirror = (g_pMotion->motionFlags & 0x20000U) != 0;

    MOTN_ResolveRawFrame(motion, &context);
    MOTN_ReadRawRootPosition(motion, &context);
    context.rootPosition.x *= active->timeScale;
    context.rootPosition.y *= active->timeScale;
    context.rootPosition.z *= active->timeScale;
    active->effectorPosition = context.rootPosition;
    {
const int16_t *const words = context.currentWords[0];
    if (g_motnMirror)
        {
    struct Vector3s initialValue1 = {0};
    initialValue1.x = ((int16_t)(MOTN_MirrorRawAxis(words[0], active->kind, 0)));
    initialValue1.y = ((int16_t)(MOTN_MirrorRawAxis(words[1], active->kind, 1)));
    initialValue1.z = ((int16_t)(MOTN_MirrorRawAxis(words[2], active->kind, 2)));
    active->bindEuler = initialValue1;
}
    else
        {
    struct Vector3s initialValue2 = {0};
    initialValue2.x = words[0];
    initialValue2.y = words[1];
    initialValue2.z = words[2];
    active->bindEuler = initialValue2;
}
    if (!MOTN_TestRawRootVisibility(motion, &context, stage)) {
        int32_t child;
        Matrix4x4_Push(nullptr);
        ApplyRawBlendRoot(motion, source, active, &context);
        active->bindFlags |= 2U;
        for (child = stage == 1 && (context.flags & 2U) ? 1 : 0; child < ((int8_t)(source->childCount)); ++child)
            MOTN_EvaluateRawBlendNode(source->children[child], active->children[child], &context, context.currentWords[0], context.nextWords[0]);
        Matrix4x4_Pop(1);
    }
    return ((int8_t)(context.visible));

}
}

int32_t MOTI_EvaluateRawPose(MotionInformationPrefix *motion, int32_t unused) {
    int32_t result;
    if ((motion->motionFlags & 0x10000U) && motion->secondaryNodeState) {
        if (motion->blendFramesRemaining)
            --motion->blendFramesRemaining;
        MOTN_SetNodeInterpolation(
            MOTN_CalculateBlendRatio(motion->blendFramesTotal - motion->blendFramesRemaining, motion->blendFramesTotal), motion->blendTargetNodes);
        if (!motion->blendFramesRemaining)
            motion->motionFlags &= ~0x10000U;
        g_motnNextEntityEuler = &motion->nextRootRotation;
        g_motnEntityEuler = &motion->rootRotation;
        result = EvaluateRawBlendPose(motion, motion->blendTargetNodes, motion->cachedNodes, ((int8_t)(motion->poseEvaluationStage)));
        motion->interpolationMode = 1;
    } else {
        motion->motionFlags &= ~0x10000U;
        MOTN_SetNodeInterpolation(0.0f, motion->blendTargetNodes);
        g_motnEntityEuler = &motion->rootRotation;
        result = EvaluateRawPose(motion, motion->cachedNodes, ((int8_t)(motion->poseEvaluationStage)));
        motion->interpolationMode = 0;
    }
    if (MOTN_AdvanceFrameTimer(&motion->cameraPresetMetric, &motion->previousMotionRate, &motion->primaryTimeOffset, motion->previousAnimationId == 0xffffU ? 1 : 0,
            motion->motionFlags & 0x20U, 0, motion->primaryStartFrame, motion->primaryEndFrame, motion->playbackRate))
        motion->motionFlags |= 2U;
    return result;
}

#endif
