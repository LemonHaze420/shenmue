#include "shenmue_dc.h"
#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_evaluation_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_secondary_pose_dc.h"
#include <mathf.h>

uint32_t g_motnRawIKFlag;
uint32_t g_motnRawParentUnrotated;

void MOTN_ResolveRawFrame(MotionInformationWork *motion, MotionRawFrameContext *context) {
    context->fraction = motion->frameTimer - ((float)(((int32_t)(motion->frameTimer))));
    context->referenceFraction = motion->frameTimerRef - ((float)(((int32_t)(motion->frameTimerRef))));
    if (motion->secondaryNodeId)
        context->secondaryNodeId = ((uint8_t)(motion->secondaryNodeId));
    else
        context->secondaryNodeId = 0xffU;
    context->flags = 0;
    MOTN_ResolveRawWords(context, motion->currentAnimId, ((int32_t)(motion->frameTimer)), 0);
    MOTN_ResolveRawWords(context, motion->secondaryAnimId, ((int32_t)(motion->secondaryFrameTimer)), 1);
    MOTN_ResolveRawRecords(context, motion->currentAnimId, ((int32_t)(motion->frameTimer)));
    MOTN_ResolveRawReferenceRecords(context, motion->currentAnimId, ((int32_t)(motion->frameTimerRef)));
    MOTN_ResolveRawPreviousWords(context, motion->requestedAnimId, ((int32_t)(motion->previousFrameTimer)));
    context->entityYaw = motion->entityEuler.y;
}

int32_t MOTN_EvaluateRawPrimaryPose(motion, root, stage)
MotionInformationWork *motion;
MotionNodeRuntime *root;
int32_t stage;
{
    MotionRawFrameContext context;
    g_motnRawIKFlag = 0;
    g_motnMirror = g_pMotion->motionFlags & 0x20000U ? 1 : 0;

    MOTN_ResolveRawFrame(motion, &context);
    MOTN_ReadRawRootPosition(motion, &context);
    context.rootPosition.x *= root->timeScale;
    context.rootPosition.y *= root->timeScale;
    context.rootPosition.z *= root->timeScale;
    root->effectorPosition.x = context.rootPosition.x;
    root->effectorPosition.y = context.rootPosition.y;
    root->effectorPosition.z = context.rootPosition.z;
    root->bindEuler.x = context.currentWords[0][0];
    root->bindEuler.y = context.currentWords[0][1];
    root->bindEuler.z = context.currentWords[0][2];
    if (!MOTN_TestRawRootVisibility(motion, &context, stage)) {
        uint8_t child;
        Matrix4x4_Push(nullptr);
        MOTN_ApplyRawRootTransform(motion, &context, root);
        GetTranslation(&root->effectorPosition);
        Matrix4x4_StoreCurrentPairs(root->transform);
        root->u.u.bindFlags |= 2U;
        for (child = stage == 1 && (context.flags & 2U) ? 1 : 0; child < ((int8_t)(root->childCount)); ++child)
            MOTN_EvaluateRawNode(root->children[child], &context, context.currentWords[0], context.nextWords[0]);
        Matrix4x4_Pop(1);
    }
    return ((int8_t)(context.visible));
}

void MOTN_ApplyRawBlendRoot(MotionInformationWork *motion, MotionNodeRuntime *source, MotionNodeRuntime *active, SHEN_CONST MotionRawFrameContext *context) {
    const Vector3 *position;
    const Vector3i *euler;
    const Vector3s *bind;
    Matrix4x4 blended;
    Vector3 blendedPosition;
    const float amount = source->interpolationAmount;
    UnitCurrentMatrix();
    position = &motion->rootPreTranslate;
    Matrix4x4_preTranslate(position->x, position->y, position->z);
    euler = g_motnEntityEuler;
    if (euler)
        Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
    position = &context->rootPosition;
    Matrix4x4_preTranslate(position->x, position->y, position->z);
    GetTranslation(&active->effectorPosition);
    UnitCurrentMatrix();
    blendedPosition.y = SHEN_FMA(1.0f - amount, source->effectorPosition.y, amount * active->effectorPosition.y);
    position = &active->effectorPosition;
    Matrix4x4_preTranslate(position->x, blendedPosition.y, position->z);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    euler = g_motnNextEntityEuler;
    if (euler)
        Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
    bind = &source->bindEuler;
    Matrix4x4_SetViewMatrixFromEuler(bind->x, bind->y, bind->z);
    Matrix4x4_StoreCurrent(&g_motnBlendStartFrame);
    UnitCurrentMatrix();
    if (g_motnEntityEuler)
        Matrix4x4_SetViewMatrixFromEuler(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
    bind = &active->bindEuler;
    Matrix4x4_SetViewMatrixFromEuler(bind->x, bind->y, bind->z);
    Matrix4x4_StoreCurrent(&g_motnBlendEndFrame);
    Matrix4x4_Pop(1);

    Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
    Matrix4x4_StoreCurrentPairs(active->transform);
}

int32_t MOTN_EvaluateRawBlendedPose(motion, source, active, stage)
MotionInformationWork *motion;
MotionNodeRuntime *source;
MotionNodeRuntime *active;
int32_t stage;
{
    MotionRawFrameContext context;
    g_motnRawParentUnrotated = 0;
    g_motnRawIKFlag = 0;
    g_motnMirror = g_pMotion->motionFlags & 0x20000U ? 1 : 0;

    MOTN_ResolveRawFrame(motion, &context);
    MOTN_ReadRawRootPosition(motion, &context);
    context.rootPosition.x *= active->timeScale;
    context.rootPosition.y *= active->timeScale;
    context.rootPosition.z *= active->timeScale;
    active->effectorPosition.x = context.rootPosition.x;
    active->effectorPosition.y = context.rootPosition.y;
    active->effectorPosition.z = context.rootPosition.z;
    if (g_motnMirror) {
        active->bindEuler.x = ((int16_t)(((int32_t)(((float)(context.currentWords[0][0])) * kMotionMirrorDirections[active->nodeKind][0] -
            kMotionMirrorDirections[active->nodeKind][3] * 65536.0f))));
        active->bindEuler.y = ((int16_t)(((int32_t)(((float)(context.currentWords[0][1])) * kMotionMirrorDirections[active->nodeKind][1] -
            kMotionMirrorDirections[active->nodeKind][4] * 65536.0f))));
        active->bindEuler.z = ((int16_t)(((int32_t)(((float)(context.currentWords[0][2])) * kMotionMirrorDirections[active->nodeKind][2] -
            kMotionMirrorDirections[active->nodeKind][5] * 65536.0f))));
    } else {
        active->bindEuler.x = context.currentWords[0][0];
        active->bindEuler.y = context.currentWords[0][1];
        active->bindEuler.z = context.currentWords[0][2];
    }
    if (!MOTN_TestRawRootVisibility(motion, &context, stage)) {
        uint8_t child;
        Matrix4x4_Push(nullptr);
        MOTN_ApplyRawBlendRoot(motion, source, active, &context);
        active->u.u.bindFlags |= 2U;
        for (child = stage == 1 && (context.flags & 2U) ? 1 : 0; child < ((int8_t)(source->childCount)); ++child)
            MOTN_EvaluateRawBlendNode(source->children[child], active->children[child], &context, context.currentWords[0], context.nextWords[0]);
        Matrix4x4_Pop(1);
    }
    return ((int8_t)(context.visible));
}

void MOTN_ResolveRawSecondaryFrame(MotionInformationWork *motion, MotionRawFrameContext *context) {
    context->fraction = motion->secondaryFrameTimer - ((float)(((int32_t)(motion->secondaryFrameTimer))));
    context->referenceFraction = 0.0f;
    context->flags = 0;
    MOTN_ResolveRawWords(context, motion->secondaryAnimId, ((int32_t)(motion->secondaryFrameTimer)), 0);
    MOTN_ResolveRawWords(context, motion->secondaryAnimId, ((int32_t)(motion->secondaryFrameTimer)), 1);
    MOTN_ResolveRawRecords(context, motion->secondaryAnimId, ((int32_t)(motion->secondaryFrameTimer)));
    MOTN_ResolveRawReferenceRecords(context, motion->secondaryAnimId, 0);
    MOTN_ResolveRawPreviousWords(context, motion->secondaryAnimId, 0);
    context->entityYaw = 0;
}

void MOTN_EvaluateRawSecondaryPose(MotionInformationWork *motion, MotionNodeRuntime *nodes) {
    MotionRawFrameContext context;
    uint8_t child;
    g_motnMirror = g_pMotion->motionFlags & 0x100000U ? 1 : 0;

    MOTN_ResolveRawSecondaryFrame(motion, &context);
    MOTN_ReadRawRootPosition(motion, &context);
    nodes->effectorPosition.x = context.rootPosition.x;
    nodes->effectorPosition.y = context.rootPosition.y;
    nodes->effectorPosition.z = context.rootPosition.z;
    nodes->bindEuler.x = context.currentWords[0][0];
    nodes->bindEuler.y = context.currentWords[0][1];
    nodes->bindEuler.z = context.currentWords[0][2];
    MOTN_ApplyRawRootTransform(motion, &context, nodes);
    GetMatrix(nodes->transform);
    nodes->u.u.bindFlags |= 2U;
    for (child = 0; child < ((int8_t)(nodes->childCount)); ++child)
        MOTN_EvaluateRawSecondaryNode(nodes->children[child], &context, context.currentWords[0], context.nextWords[0]);
}

#endif
