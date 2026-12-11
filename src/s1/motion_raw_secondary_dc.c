#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_secondary_pose_dc.h"

void MOTN_EvaluateRawSecondaryPose(MotionInformationPrefix *motion, MotionNodeRuntime *nodes) {
    MotionRawFrameContext context;
    uint8_t child;
    g_motnMirror = (g_pMotion->motionFlags & 0x100000U) != 0;

    MOTN_ResolveRawFrame(&context, motion, 1);
    MOTN_ReadRawRootPosition(motion, &context);
    nodes->effectorPosition = context.rootPosition;
    {
    struct Vector3s initialValue0 = {0};
    initialValue0.x = context.currentWords[0][0];
    initialValue0.y = context.currentWords[0][1];
    initialValue0.z = context.currentWords[0][2];
    nodes->bindEuler = initialValue0;
}
    MOTN_ApplyRawRootTransform(motion, &context, nodes);
    GetMatrix(nodes->transform);
    nodes->bindFlags |= 2U;
    for (child = 0; ((int8_t)(nodes->childCount)) > ((int32_t)(child)); ++child)
        MOTN_EvaluateRawSecondaryNode(nodes->children[child], &context, context.currentWords[0], context.nextWords[0]);
}

#endif
