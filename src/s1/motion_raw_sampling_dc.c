#include "shenmue_dc.h"
#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_secondary_pose_dc.h"
#include <mathf.h>

int32_t MOTN_MirrorRawAxis(int32_t angle, uint8_t kind, int32_t axis) {
    return ((int32_t)(((float)(angle)) * kMotionMirrorDirections[kind][axis] - kMotionMirrorDirections[kind][axis + 3] * 65536.0f));
}

#if !defined(SHENMUE_S1_SHC)
void MOTN_SampleRawEuler(MotionNodeRuntime *node, MotionRawFrameContext *context, const int16_t *current, const int16_t *next, int32_t channel, uint32_t mirror,
    int32_t *euler, int32_t secondary) {
    uint8_t kind;
    const int32_t id = ((int8_t)(node->nodeId));
    if (id == 10 || id == 16 || id == 25 || id == 32 || id == 41) {
        euler[0] = euler[1] = 0;
        euler[2] = ((int16_t)(((int32_t)(((float)(next[channel] - current[channel])) * context->fraction)))) + current[channel];
    } else {
        int32_t axis;
        if (!secondary && id == 36)
            g_motnRawIKFlag = 1;
        for (axis = 2; axis >= 0; --axis) {
            if (secondary && (id == 27 || id == 34) && axis == 1) {
                const int16_t step = ((int16_t)(((int32_t)(((float)(next[channel + axis] - current[channel + axis])) * context->fraction))));
                euler[axis] = ((int16_t)(current[channel + axis] + step));
            } else {
                const int16_t difference = ((int16_t)(next[channel + axis] - current[channel + axis]));
                euler[axis] = ((int32_t)(SHEN_FMA(context->fraction, ((float)(difference)), ((float)(current[channel + axis])))));
            }
        }
    }
#if SHENMUE_IS_S1
    kind = node->nodeKind;
#else
    kind = node->kind;
#endif
    if (mirror && kind != 4) {
        if (id == 4) {
            euler[0] = ((int32_t)(-32768.0f - ((float)(euler[0]))));
            euler[1] = ((int32_t)(-((float)(euler[1]))));
        } else {
            int32_t axis;
            for (axis = 0; axis < 3; ++axis)
                euler[axis] = MOTN_MirrorRawAxis(euler[axis], kind, axis);
        }
    }
}

void MOTN_EvaluateRawSecondaryNode(MotionNodeRuntime *node, MotionRawFrameContext *context, const int16_t *current, const int16_t *next) {
    int32_t channel;
    int32_t child;
    if (((int8_t)(node->nodeId)) == g_pMotion->secondaryNodeId) {
        GetMatrix(&g_motnSecondaryAnchorFrame);
        g_pMotion->sourceNodes = node;
    }
    node->effectorPosition = *node->bindPosition;
    node->bindEuler.x = ((int16_t)(node->bindEulerSource->x));
    node->bindEuler.y = ((int16_t)(node->bindEulerSource->y));
    node->bindEuler.z = ((int16_t)(node->bindEulerSource->z));
    if (node->MNR_U_U bindFlags & 1U)
        Matrix4x4_Push(nullptr);
    njTranslate(nullptr, node->bindPosition->x, node->bindPosition->y, node->bindPosition->z);
    if (node->flags) {
        Vector3 position;
        njGetTranslation(nullptr, &position);
        njUnitMatrix(nullptr);
        njTranslate(nullptr, position.x, position.y, position.z);
    }
    channel = ((int8_t)(g_motnMirror ? node->MNR_U_U pairedKeyframeSlot : node->keyframeSlot));
    if (channel) {
        int32_t euler[3];
        MOTN_SampleRawEuler(node, context, current, next, channel, g_motnMirror, euler, 1);
        node->bindEuler.x = ((int16_t)(euler[0]));
        node->bindEuler.y = ((int16_t)(euler[1]));
        node->bindEuler.z = ((int16_t)(euler[2]));
        Matrix4x4_SetViewMatrixFromEuler(euler[0], euler[1], euler[2]);
    } else if (node->nodeId == 20 || node->nodeId == 37 || node->nodeId == 22 || node->nodeId == 29) {
        Matrix4x4_SetViewMatrixFromEuler(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
    }
    GetMatrix(node->transform);
    node->MNR_U_U bindFlags |= 2U;
    for (child = 0; child < ((int8_t)(node->childCount)); ++child)
        MOTN_EvaluateRawSecondaryNode(node->children[child], context, current, next);
    if (node->MNR_U_U bindFlags & 1U)
        Matrix4x4_Pop(1);
}
#endif

#endif
