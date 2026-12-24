#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_evaluation_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_primary_dc.h"

uint32_t g_motnRawIKFlag;
uint32_t g_motnRawParentUnrotated;
Matrix4x4 g_motnRawBlendStart;
Matrix4x4 g_motnRawBlendEnd;
Matrix4x4 g_motnRawLookStart;
Matrix4x4 g_motnRawLookEnd;
Matrix4x4 g_motnRawLookBlend;

void MOTN_EvaluateRawNode(MotionNodeRuntime *node, MotionRawFrameContext *context, const int16_t *current, const int16_t *next) {
    int32_t channel;
    int32_t child;
    if (((int8_t)(node->nodeId)) == g_pMotion->secondaryNodeId && g_pMotion->secondaryNodeId) {
        const float amount = g_pMotion->sourceNodes->interpolationAmount;
        if (amount == 1.0f && !MOTN_GetAnimationFlag(g_pMotion->secondaryAnimationId)) {
            MOTN_ApplyBoneHierarchyTransform(node, node);
            return;
        }
        if (amount != 1.0f) {
            MOTN_EvaluateRawBlendNode(g_pMotion->sourceNodes, node, context, current, next);
            return;
        }
        g_motnMirror = (g_pMotion->motionFlags & 0x100000U) ? 1 : 0;
        current = context->currentWords[1];
        next = context->nextWords[1];
    }
    node->effectorPosition.x = node->bindPosition->x;
    node->effectorPosition.y = node->bindPosition->y;
    node->effectorPosition.z = node->bindPosition->z;
    node->bindEuler.x = ((int16_t)(node->bindEulerSource->x));
    node->bindEuler.y = ((int16_t)(node->bindEulerSource->y));
    node->bindEuler.z = ((int16_t)(node->bindEulerSource->z));
    if (node->bindFlags & 1U)
        Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate(node->bindPosition->x, node->bindPosition->y, node->bindPosition->z);
    if (node->flags) {
        Vector3 position;
        njGetTranslation(nullptr, &position);
        njUnitMatrix(nullptr);
        Matrix4x4_preTranslate(position.x, position.y, position.z);
        if (g_motnEntityEuler)
            Matrix4x4_SetViewMatrixFromEuler(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
    }
    channel = ((int8_t)(g_motnMirror ? node->pairedKeyframeSlot : node->keyframeSlot));
    if (channel) {
        int32_t euler[3];
        switch (node->nodeId) {
        case 10:
        case 16:
        case 25:
        case 32:
        case 41:
            euler[0] = 0;
            euler[1] = 0;
            euler[2] = ((int16_t)(((int32_t)(((float)(next[channel] - current[channel])) * context->fraction)))) + current[channel];
            break;
        case 36:
            g_motnRawIKFlag = 1;
        default: {
            int32_t axis;
            for (axis = 2; axis >= 0; --axis) {
                const int16_t difference = ((int16_t)(next[channel + axis] - current[channel + axis]));
                euler[axis] = ((int32_t)(SHEN_FMA(context->fraction, ((float)(difference)), ((float)(current[channel + axis])))));
            }
            break;
        }
        }
        if (g_motnMirror && node->kind != 4) {
            if (node->nodeId == 4) {
                euler[0] = ((int32_t)(((float)(euler[0])) * -1.0f - 32768.0f));
                euler[1] = ((int32_t)(((float)(euler[1])) * -1.0f - 0.0f));
                euler[2] = ((int32_t)(((float)(euler[2])) * 1.0f - 0.0f));
            } else {
                int32_t axis;
                for (axis = 0; axis < 3; ++axis)
                    euler[axis] = ((int32_t)(((float)(euler[axis])) * kMotionMirrorDirections[node->kind][axis] - kMotionMirrorDirections[node->kind][axis + 3] * 65536.0f));
            }
        }
        node->bindEuler.x = ((int16_t)(euler[0]));
        node->bindEuler.y = ((int16_t)(euler[1]));
        node->bindEuler.z = ((int16_t)(euler[2]));
        if (node->nodeId == 4 && !g_motnRawIKFlag) {
            GetMatrix(&g_motnHeadFrame);
            Matrix4x4_Push(nullptr);
            Matrix4x4_RotateAroundX_Wrapper(-g_pMotion->headLookScratch[3]);
            Matrix4x4_SetViewMatrixFromEuler(euler[0], euler[1], euler[2]);
            Matrix4x4_preTranslate(0.0f, 0.5f, 0.0f);
            njGetTranslation(nullptr, &g_pMotion->rootOffsetPosition);
            Matrix4x4_Pop(1);
            if (g_pMotion->handRotationBlendAmount == 0.0f) {
                Matrix4x4_SetViewMatrixFromEuler(euler[0], euler[1], euler[2]);
            } else {
                Matrix4x4_Push(nullptr);
                njUnitMatrix(nullptr);
                Matrix4x4_SetViewMatrixFromEuler(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
                GetMatrix(&g_motnRawLookEnd);
                njUnitMatrix(nullptr);
                Matrix4x4_SetViewMatrixFromEuler(euler[0], euler[1], euler[2]);
                GetMatrix(&g_motnRawLookStart);
                Matrix4x4_Pop(1);
                Matrix4x4_Multiply(MOTN_InterpolateMatrices(g_pMotion->handRotationBlendAmount, &g_motnRawLookBlend, &g_motnRawLookStart, &g_motnRawLookEnd) ?
                        &g_motnRawLookBlend :
                        &g_motnRawLookEnd);
            }
            if (g_pMotion->motionFlags & 0x4000U)
                MOTN_ApplyRawHeadLook();
        } else {
            Matrix4x4_SetViewMatrixFromEuler(euler[0], euler[1], euler[2]);
            if (node->nodeId == 1 && !g_motnRawIKFlag)
                MOTN_ApplyUpperBodyTurn();
        }
    } else if (node->nodeId == 37 || node->nodeId == 22 || node->nodeId == 29) {
        Matrix4x4_SetViewMatrixFromEuler(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
    } else if (node->nodeId == 20) {
        Matrix4x4_SetViewMatrixFromEuler(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
        if (!g_motnRawIKFlag)
            MOTN_ApplyHalfUpperBodyTurn();
    }
    GetMatrix(node->transform);
    node->bindFlags |= 2U;
    if (node->nodeId == 2 && context->visible == 1 && (context->flags & 2U)) {
        if (node->bindFlags & 1U)
            Matrix4x4_Pop(1);
        return;
    }
    for (child = 0; child < ((int8_t)(node->childCount)); ++child)
        MOTN_EvaluateRawNode(node->children[child], context, current, next);
    if (node->bindFlags & 1U)
        Matrix4x4_Pop(1);
    g_motnMirror = (g_pMotion->motionFlags & 0x20000U) ? 1 : 0;
}

void MOTN_EvaluateRawBlendNode(
    MotionNodeRuntime *source, MotionNodeRuntime *node, MotionRawFrameContext *context, const int16_t *current, const int16_t *next) {
    int32_t channel;
    int32_t child;
    MotionInformationPrefix *motion = g_pMotion;
    if (((int8_t)(source->nodeId)) == motion->secondaryNodeId && motion->secondaryNodeId) {
        const float amount = motion->sourceNodes->interpolationAmount;
        if (amount == 1.0f) {
            if (!MOTN_GetAnimationFlag(motion->secondaryAnimationId))
                MOTN_ApplyBoneHierarchyTransform(node, node);
            else
                MOTN_EvaluateRawNode(node, context, current, next);
            return;
        }
        g_motnMirror = (motion->motionFlags & 0x20000U) ? 1 : 0;
        source = motion->sourceNodes;
    }
    {
const float amount = source->interpolationAmount;
    node->effectorPosition.x = node->bindPosition->x;
    node->effectorPosition.y = node->bindPosition->y;
    node->effectorPosition.z = node->bindPosition->z;
    node->bindEuler.x = ((int16_t)(node->bindEulerSource->x));
    node->bindEuler.y = ((int16_t)(node->bindEulerSource->y));
    node->bindEuler.z = ((int16_t)(node->bindEulerSource->z));
    if (node->bindFlags & 1U)
        Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate(node->bindPosition->x, node->bindPosition->y, node->bindPosition->z);
    if (g_motnRawParentUnrotated) {
        Vector3 position;
        njGetTranslation(nullptr, &position);
        njUnitMatrix(nullptr);
        Matrix4x4_preTranslate(position.x, position.y, position.z);
    }
    channel = ((int8_t)(g_motnMirror ? node->pairedKeyframeSlot : node->keyframeSlot));
    if (channel) {
        Matrix4x4 blended;
        int32_t euler[3];
        switch (node->nodeId) {
        case 10:
        case 16:
        case 25:
        case 32:
        case 41:
            euler[0] = 0;
            euler[1] = 0;
            euler[2] = ((int16_t)(((int32_t)(((float)(next[channel] - current[channel])) * context->fraction)))) + current[channel];
            break;
        case 36:
            g_motnRawIKFlag = 1;
        default: {
            int32_t axis;
            for (axis = 2; axis >= 0; --axis) {
                const int16_t difference = ((int16_t)(next[channel + axis] - current[channel + axis]));
                euler[axis] = ((int32_t)(SHEN_FMA(context->fraction, ((float)(difference)), ((float)(current[channel + axis])))));
            }
            break;
        }
        }
        if (g_motnMirror && node->kind != 4) {
            if (node->nodeId == 4) {
                euler[0] = ((int32_t)(((float)(euler[0])) * -1.0f - 32768.0f));
                euler[1] = ((int32_t)(((float)(euler[1])) * -1.0f - 0.0f));
                euler[2] = ((int32_t)(((float)(euler[2])) * 1.0f - 0.0f));
            } else {
                int32_t axis;
                for (axis = 0; axis < 3; ++axis)
                    euler[axis] = ((int32_t)(((float)(euler[axis])) * kMotionMirrorDirections[node->kind][axis] - kMotionMirrorDirections[node->kind][axis + 3] * 65536.0f));
            }
        }
        node->bindEuler.x = ((int16_t)(euler[0]));
        node->bindEuler.y = ((int16_t)(euler[1]));
        node->bindEuler.z = ((int16_t)(euler[2]));
        Matrix4x4_Push(nullptr);
        njUnitMatrix(nullptr);
        if (g_motnRawParentUnrotated && g_motnEntityEuler)
            Matrix4x4_SetViewMatrixFromEuler(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
        Matrix4x4_SetViewMatrixFromEuler(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
        GetMatrix(&g_motnRawBlendEnd);
        njUnitMatrix(nullptr);
        if (g_motnRawParentUnrotated && g_motnNextEntityEuler)
            Matrix4x4_SetViewMatrixFromEuler(g_motnNextEntityEuler->x, g_motnNextEntityEuler->y, g_motnNextEntityEuler->z);
        Matrix4x4_SetViewMatrixFromEuler(source->bindEuler.x, source->bindEuler.y, source->bindEuler.z);
        GetMatrix(&g_motnRawBlendStart);
        Matrix4x4_Pop(1);

        if (node->nodeId == 4) {
            GetMatrix(&g_motnHeadFrame);
            if (!g_motnRawIKFlag) {
                Matrix4x4_Push(nullptr);
                Matrix4x4_RotateAroundX_Wrapper(-motion->headLookScratch[3]);
                Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &blended, &g_motnRawBlendStart, &g_motnRawBlendEnd) ? &blended : &g_motnRawBlendEnd);
                Matrix4x4_preTranslate(0.0f, 0.5f, 0.0f);
                njGetTranslation(nullptr, &motion->rootOffsetPosition);
                Matrix4x4_Pop(1);
            }
            if (motion->handRotationBlendAmount == 0.0f) {
                Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &blended, &g_motnRawBlendStart, &g_motnRawBlendEnd) ? &blended : &g_motnRawBlendEnd);
            } else {
                if (MOTN_InterpolateMatrices(amount, &blended, &g_motnRawBlendStart, &g_motnRawBlendEnd))
                    g_motnRawBlendEnd = blended;
                Matrix4x4_Push(nullptr);
                njUnitMatrix(nullptr);
                Matrix4x4_SetViewMatrixFromEuler(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
                GetMatrix(&g_motnRawBlendStart);
                Matrix4x4_Pop(1);
                Matrix4x4_Multiply(MOTN_InterpolateMatrices(motion->handRotationBlendAmount, &blended, &g_motnRawBlendEnd, &g_motnRawBlendStart) ?
                        &blended :
                        &g_motnRawBlendStart);
            }
            if (!g_motnRawIKFlag && (motion->motionFlags & 0x4000U))
                MOTN_ApplyRawHeadLook();
        } else {
            Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &blended, &g_motnRawBlendStart, &g_motnRawBlendEnd) ? &blended : &g_motnRawBlendEnd);
            if (node->nodeId == 1 && !g_motnRawIKFlag)
                MOTN_ApplyUpperBodyTurn();
        }
    } else if (node->nodeId == 37 || node->nodeId == 22 || node->nodeId == 29) {
        Matrix4x4_SetViewMatrixFromEuler(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
    } else if (node->nodeId == 20) {
        Matrix4x4_SetViewMatrixFromEuler(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
        if (!g_motnRawIKFlag)
            MOTN_ApplyHalfUpperBodyTurn();
    }
    GetMatrix(node->transform);
    node->bindFlags |= 2U;
    if (node->nodeId == 2 && context->visible == 1 && (context->flags & 2U)) {
        if (node->bindFlags & 1U)
            Matrix4x4_Pop(1);
        return;
    }
    g_motnRawParentUnrotated = node->flags != 0;
    for (child = 0; child < ((int8_t)(node->childCount)); ++child)
        MOTN_EvaluateRawBlendNode(source->children[child], node->children[child], context, current, next);
    if (node->bindFlags & 1U)
        Matrix4x4_Pop(1);

}
}

#endif
