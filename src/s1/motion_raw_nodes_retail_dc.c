#include "s1/motion_raw_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_evaluation_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_rig_pose_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_fcv_dc.h"
#include <mathf.h>

#define MOTN_MATRIX(name) Matrix4x4_##name

Matrix4x4 g_motnRawLookEnd;
Matrix4x4 g_motnRawLookBlend;

void MOTN_EvaluateRawNode(MotionNodeRuntime *node, MotionRawFrameContext *context, const int16_t *current, const int16_t *next) {
    int32_t channel;
    int32_t child;
    int32_t euler[3];
    Vector3 position;
    const uint16_t secondary = ((uint16_t)(g_pMotion->secondaryNodeId));
    if (((int8_t)(node->nodeId)) == secondary && secondary) {
        if (1.1920929e-07f > ((MotionNodeRuntime *)(g_pMotion->sourceNodes))->interpolationAmount && !MOTN_GetAnimationFlag(g_pMotion->secondaryAnimId)) {
            MOTN_ApplyBoneHierarchyTransform(node, node);
            return;
        }
        if (((MotionNodeRuntime *)(g_pMotion->sourceNodes))->interpolationAmount != 0.0f) {
            MOTN_EvaluateRawBlendNode(((MotionNodeRuntime *)(g_pMotion->sourceNodes)), node, context, current, next);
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
    if (node->u.u.bindFlags & 1U)
        Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate( node->bindPosition->x, node->bindPosition->y, node->bindPosition->z);
    if (node->flags) {
        GetTranslation( &position);
        UnitCurrentMatrix();
        Matrix4x4_preTranslate( position.x, position.y, position.z);
        if (g_motnEntityEuler)
            MOTN_MATRIX(SetViewMatrixFromEuler)(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
    }
    channel = g_motnMirror ? ((int8_t)(node->u.u.pairedKeyframeSlot)) : ((int8_t)(node->keyframeSlot));
    if (channel) {
        switch (((int8_t)(node->nodeId))) {
        case 10:
        case 16:
        case 25:
        case 32:
        case 41:
            euler[0] = euler[1] = 0;
            euler[2] = ((int16_t)(((int32_t)(((float)(next[channel] - current[channel])) * context->fraction)))) + current[channel];
            break;
        case 36:
            g_motnRawIKFlag = 1;
        default:
            euler[2] = ((int32_t)(SHEN_FMA(context->fraction, ((float)(((int16_t)(next[channel + 2] - current[channel + 2])))), ((float)(current[channel + 2])))));
            euler[1] = ((int32_t)(SHEN_FMA(context->fraction, ((float)(((int16_t)(next[channel + 1] - current[channel + 1])))), ((float)(current[channel + 1])))));
            euler[0] = ((int32_t)(SHEN_FMA(context->fraction, ((float)(((int16_t)(next[channel] - current[channel])))), ((float)(current[channel])))));
            break;
        }
        if (g_motnMirror && node->nodeKind != 4) {
            if (node->nodeId == 4) {
                euler[0] = ((int32_t)(-32768.0f - ((float)(euler[0])) * 1.0f));
                euler[1] = ((int32_t)(-0.0f - ((float)(euler[1])) * 1.0f));
                euler[2] = ((int32_t)(((float)(euler[2])) * 1.0f + -0.0f));
            } else {
                euler[0] = ((int32_t)(((float)(euler[0])) * kMotionMirrorDirections[node->nodeKind][0] - kMotionMirrorDirections[node->nodeKind][3] * 65536.0f));
                euler[1] = ((int32_t)(((float)(euler[1])) * kMotionMirrorDirections[node->nodeKind][1] - kMotionMirrorDirections[node->nodeKind][4] * 65536.0f));
                euler[2] = ((int32_t)(((float)(euler[2])) * kMotionMirrorDirections[node->nodeKind][2] - kMotionMirrorDirections[node->nodeKind][5] * 65536.0f));
            }
        }
        node->bindEuler.x = ((int16_t)(euler[0]));
        node->bindEuler.y = ((int16_t)(euler[1]));
        node->bindEuler.z = ((int16_t)(euler[2]));
        if (node->nodeId == 4) {
            if (g_motnRawIKFlag) {
                MOTN_MATRIX(SetViewMatrixFromEuler)(euler[0], euler[1], euler[2]);
            } else {
                GetMatrix(&g_motnHeadFrame);
                Matrix4x4_Push(nullptr);
                Matrix4x4_RotateAroundX_Wrapper(-((int16_t)(g_pMotion->lookAtFlags)));
                MOTN_MATRIX(SetViewMatrixFromEuler)(euler[0], euler[1], euler[2]);
                Matrix4x4_preTranslate( 0.5f, 0.0f, 0.0f);
                GetTranslation( &g_pMotion->rootOffsetPosition);
                MOTN_MATRIX(Pop)(1);
                if (g_pMotion->blendScratch[3] != 0.0f) {
                    Matrix4x4_Push(nullptr);
                    UnitCurrentMatrix();
                    MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
                    GetMatrix(&g_motnRawLookEnd);
                    UnitCurrentMatrix();
                    MOTN_MATRIX(SetViewMatrixFromEuler)(euler[0], euler[1], euler[2]);
                    GetMatrix(&g_motnBlendEndFrame);
                    MOTN_MATRIX(Pop)(1);
                    MOTN_MATRIX(Multiply)(MOTN_InterpolateMatrices(g_pMotion->blendScratch[3], &g_motnRawLookBlend, &g_motnBlendEndFrame, &g_motnRawLookEnd) ?
                            &g_motnRawLookBlend :
                            &g_motnRawLookEnd);
                } else {
                    MOTN_MATRIX(SetViewMatrixFromEuler)(euler[0], euler[1], euler[2]);
                }
                MOTN_ApplyRawHeadLook();
            }
        } else if (node->nodeId == 1) {
            MOTN_MATRIX(SetViewMatrixFromEuler)(euler[0], euler[1], euler[2]);
            if (!g_motnRawIKFlag)
                MOTN_ApplyUpperBodyTurn();
        } else {
            MOTN_MATRIX(SetViewMatrixFromEuler)(euler[0], euler[1], euler[2]);
        }
    } else if (node->nodeId == 37 || node->nodeId == 22 || node->nodeId == 29) {
        MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
    } else if (node->nodeId == 20) {
        MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
        if (!g_motnRawIKFlag)
            MOTN_ApplyHalfUpperBodyTurn();
    }
    Matrix4x4_StoreCurrentPairs(node->transform);
    node->u.u.bindFlags |= 2U;
    if (node->nodeId == 2 && context->visible == 1 && (context->flags & 2U)) {
        if (node->u.u.bindFlags & 1U)
            MOTN_MATRIX(Pop)(1);
        return;
    }
    for (child = 0; child < ((int8_t)(node->childCount)); ++child)
        MOTN_EvaluateRawNode(node->children[child], context, current, next);
    if (node->u.u.bindFlags & 1U)
        MOTN_MATRIX(Pop)(1);
    g_motnMirror = (g_pMotion->motionFlags & 0x20000U) ? 1 : 0;
}

void MOTN_EvaluateRawBlendNode(
    MotionNodeRuntime *source, MotionNodeRuntime *node, MotionRawFrameContext *context, const int16_t *current, const int16_t *next) {
    float amount;
    int32_t channel;
    int32_t child;
    int32_t euler[3];
    Vector3 position;
    Matrix4x4 blended;
    const uint16_t secondary = ((uint16_t)(g_pMotion->secondaryNodeId));
    if (((int8_t)(source->nodeId)) == secondary && secondary) {
        if (1.1920929e-07f > ((MotionNodeRuntime *)(g_pMotion->sourceNodes))->interpolationAmount && !MOTN_GetAnimationFlag(g_pMotion->secondaryAnimId)) {
            MOTN_ApplyBoneHierarchyTransform(node, ((MotionNodeRuntime *)(g_pMotion->sourceNodes)));
            return;
        }
        if (1.1920929e-07f > ((MotionNodeRuntime *)(g_pMotion->sourceNodes))->interpolationAmount) {
            MOTN_EvaluateRawNode(((MotionNodeRuntime *)(g_pMotion->sourceNodes)), context, current, next);
            return;
        }
        g_motnMirror = (g_pMotion->motionFlags & 0x20000U) ? 1 : 0;
        source = ((MotionNodeRuntime *)(g_pMotion->sourceNodes));
    }
    amount = source->interpolationAmount;
    node->effectorPosition.x = node->bindPosition->x;
    node->effectorPosition.y = node->bindPosition->y;
    node->effectorPosition.z = node->bindPosition->z;
    node->bindEuler.x = ((int16_t)(node->bindEulerSource->x));
    node->bindEuler.y = ((int16_t)(node->bindEulerSource->y));
    node->bindEuler.z = ((int16_t)(node->bindEulerSource->z));
    if (node->u.u.bindFlags & 1U)
        Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate( node->bindPosition->x, node->bindPosition->y, node->bindPosition->z);
    if (g_motnRawParentUnrotated) {
        GetTranslation( &position);
        UnitCurrentMatrix();
        Matrix4x4_preTranslate( position.x, position.y, position.z);
    }
    channel = g_motnMirror ? ((int8_t)(node->u.u.pairedKeyframeSlot)) : ((int8_t)(node->keyframeSlot));
    if (channel) {
        const Vector3i *entityEuler;
        switch (((int8_t)(node->nodeId))) {
        case 10:
        case 16:
        case 25:
        case 32:
        case 41:
            euler[0] = euler[1] = 0;
            euler[2] = ((int16_t)(((int32_t)(((float)(next[channel] - current[channel])) * context->fraction)))) + current[channel];
            break;
        case 36:
            g_motnRawIKFlag = 1;
        default:
            euler[2] = ((int32_t)(SHEN_FMA(context->fraction, ((float)(((int16_t)(next[channel + 2] - current[channel + 2])))), ((float)(current[channel + 2])))));
            euler[1] = ((int32_t)(SHEN_FMA(context->fraction, ((float)(((int16_t)(next[channel + 1] - current[channel + 1])))), ((float)(current[channel + 1])))));
            euler[0] = ((int32_t)(SHEN_FMA(context->fraction, ((float)(((int16_t)(next[channel] - current[channel])))), ((float)(current[channel])))));
            break;
        }
        if (g_motnMirror && node->nodeKind != 4) {
            if (node->nodeId == 4) {
                euler[0] = ((int32_t)(-32768.0f - ((float)(euler[0])) * 1.0f));
                euler[1] = ((int32_t)(-0.0f - ((float)(euler[1])) * 1.0f));
                euler[2] = ((int32_t)(((float)(euler[2])) * 1.0f + -0.0f));
            } else {
                euler[0] = ((int32_t)(((float)(euler[0])) * kMotionMirrorDirections[node->nodeKind][0] - kMotionMirrorDirections[node->nodeKind][3] * 65536.0f));
                euler[1] = ((int32_t)(((float)(euler[1])) * kMotionMirrorDirections[node->nodeKind][1] - kMotionMirrorDirections[node->nodeKind][4] * 65536.0f));
                euler[2] = ((int32_t)(((float)(euler[2])) * kMotionMirrorDirections[node->nodeKind][2] - kMotionMirrorDirections[node->nodeKind][5] * 65536.0f));
            }
        }
        node->bindEuler.x = ((int16_t)(euler[0]));
        node->bindEuler.y = ((int16_t)(euler[1]));
        node->bindEuler.z = ((int16_t)(euler[2]));
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        if (g_motnRawParentUnrotated && (entityEuler = g_motnEntityEuler) != nullptr)
            MOTN_MATRIX(SetViewMatrixFromEuler)(entityEuler->x, entityEuler->y, entityEuler->z);
        MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
        Matrix4x4_StoreCurrent(&g_motnBlendEndFrame);
        UnitCurrentMatrix();
        if (g_motnRawParentUnrotated && (entityEuler = g_motnNextEntityEuler) != nullptr)
            MOTN_MATRIX(SetViewMatrixFromEuler)(entityEuler->x, entityEuler->y, entityEuler->z);
        MOTN_MATRIX(SetViewMatrixFromEuler)(source->bindEuler.x, source->bindEuler.y, source->bindEuler.z);
        Matrix4x4_StoreCurrent(&g_motnBlendStartFrame);
        MOTN_MATRIX(Pop)(1);

        if (node->nodeId == 4) {
            GetMatrix(&g_motnHeadFrame);
            if (!g_motnRawIKFlag) {
                Matrix4x4_Push(nullptr);
                Matrix4x4_RotateAroundX_Wrapper(-((int16_t)(g_pMotion->lookAtFlags)));
                MOTN_MATRIX(Multiply)(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
                Matrix4x4_preTranslate( 0.5f, 0.0f, 0.0f);
                GetTranslation( &g_pMotion->rootOffsetPosition);
                MOTN_MATRIX(Pop)(1);
            }
            if (g_pMotion->blendScratch[3] != 0.0f) {
                if (MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame))
                    g_motnBlendEndFrame = blended;
                Matrix4x4_Push(nullptr);
                UnitCurrentMatrix();
                MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
                Matrix4x4_StoreCurrent(&g_motnBlendStartFrame);
                MOTN_MATRIX(Pop)(1);
                MOTN_MATRIX(Multiply)(MOTN_InterpolateMatrices(g_pMotion->blendScratch[3], &blended, &g_motnBlendEndFrame, &g_motnBlendStartFrame) ?
                        &blended :
                        &g_motnBlendStartFrame);
            } else {
                MOTN_MATRIX(Multiply)(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
            }
            if (!g_motnRawIKFlag)
                MOTN_ApplyRawHeadLook();
        } else {
            MOTN_MATRIX(Multiply)(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
            if (node->nodeId == 1 && !g_motnRawIKFlag)
                MOTN_ApplyUpperBodyTurn();
        }
    } else if (node->nodeId == 37 || node->nodeId == 22 || node->nodeId == 29) {
        MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
    } else if (node->nodeId == 20) {
        MOTN_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
        if (!g_motnRawIKFlag)
            MOTN_ApplyHalfUpperBodyTurn();
    }
    Matrix4x4_StoreCurrentPairs(node->transform);
    node->u.u.bindFlags |= 2U;
    if (node->nodeId == 2 && context->visible == 1 && (context->flags & 2U)) {
        if (node->u.u.bindFlags & 1U)
            MOTN_MATRIX(Pop)(1);
        return;
    }
    g_motnRawParentUnrotated = node->flags != 0;
    for (child = 0; child < ((int8_t)(node->childCount)); ++child)
        MOTN_EvaluateRawBlendNode(source->children[child], node->children[child], context, current, next);
    if (node->u.u.bindFlags & 1U)
        MOTN_MATRIX(Pop)(1);
}

#endif
