#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_secondary_pose_dc.h"

static void MOTN_ResolveRawSecondaryFrame(MotionInformationPrefix *motion, MotionRawFrameContext *context) {
    context->fraction = motion->secondaryFrameTimer - (float)(int32_t)motion->secondaryFrameTimer;
    context->referenceFraction = 0.0f;
    context->flags = 0;
    context->headLookPrevious = motion->headLookAnglePrevious;
    context->headLookBlendTimer = motion->headLookBlendTimer;
    MOTN_ResolveRawWords(context, motion->secondaryAnimationId, (int32_t)motion->secondaryFrameTimer, 0);
    MOTN_ResolveRawWords(context, motion->secondaryAnimationId, (int32_t)motion->secondaryFrameTimer, 1);
    MOTN_ResolveRawRecords(context, motion->secondaryAnimationId, (int32_t)motion->secondaryFrameTimer);
    MOTN_ResolveRawReferenceRecords(context, motion->secondaryAnimationId, 0);
    MOTN_ResolveRawPreviousWords(context, motion->secondaryAnimationId, 0);
    context->entityYaw = 0;
}

#if defined(SHENMUE_S1_SHC)
#include "s1/motion_raw_secondary_node_dc.inc"
#endif

void MOTN_EvaluateRawSecondaryPose(MotionInformationPrefix *motion, MotionNodeRuntime *nodes) {
    MotionRawFrameContext context;
    uint8_t child;
    g_motnMirror = g_pMotion->motionFlags & 0x100000U ? 1 : 0;

    MOTN_ResolveRawSecondaryFrame(motion, &context);
    MOTN_ReadRawRootPosition(motion, &context);
#if defined(SHENMUE_S1_SHC)
    nodes->effectorPosition.x = context.rootPosition.x;
    nodes->effectorPosition.y = context.rootPosition.y;
    nodes->effectorPosition.z = context.rootPosition.z;
    nodes->bindEuler.x = context.currentWords[0][0];
    nodes->bindEuler.y = context.currentWords[0][1];
    nodes->bindEuler.z = context.currentWords[0][2];
#else
    nodes->effectorPosition = context.rootPosition;
    {
    struct Vector3s initialValue0 = {0};
    initialValue0.x = context.currentWords[0][0];
    initialValue0.y = context.currentWords[0][1];
    initialValue0.z = context.currentWords[0][2];
    nodes->bindEuler = initialValue0;
}
#endif
    MOTN_ApplyRawRootTransform(motion, &context, nodes);
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_StoreCurrentPairs(nodes->transform);
#else
    GetMatrix(nodes->transform);
#endif
    nodes->bindFlags |= 2U;
    for (child = 0; ((int8_t)(nodes->childCount)) > ((int32_t)(child)); ++child)
        MOTN_EvaluateRawSecondaryNode(nodes->children[child], &context, context.currentWords[0], context.nextWords[0]);
}

#endif
