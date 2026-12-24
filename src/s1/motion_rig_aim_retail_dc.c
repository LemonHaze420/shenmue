#include "shenmue_dc.h"
#define AIM_TRANSFORM_POINT(input, output) Matrix4x4_TransformPoint(&(input), (output))
#include "s1/motion_rig_pose_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_evaluation_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_manager_dc.h"


Matrix4x4 g_motnBlendStartFrame = SHEN_ZERO;
Matrix4x4 g_motnBlendEndFrame = SHEN_ZERO;


void MOTN_ApplyHeadTransform(MotionNodeRuntime *node) {
    MotionNodeRuntime *targetNode;
    Vector3 target;
    njTranslate(nullptr, node->effectorPosition.x, node->effectorPosition.y, node->effectorPosition.z);
    targetNode = node->children[0]->children[0];
    target = targetNode->effectorPosition;
    MOTN_TransformHeadTarget(&g_motnHeadFrame, &targetNode->effectorPosition, &target);
    if (g_pMotion->blendScratch[3] == 0.0f) {
        MATRIX_CALL(SetViewMatrixFromEuler)(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
        Matrix4x4_Push(nullptr);
        MOTN_AimHeadChild(node, &target);
        MATRIX_CALL(Pop)(1);
    } else {
        Matrix4x4 blended;
        Matrix4x4_Push(nullptr);
        Matrix4x4_Push(nullptr);
        MOTN_ApplyRotationAim(node, &target);
        GetMatrix(&g_motnBlendEndFrame);
        MATRIX_CALL(Pop)(1);
        njInvertMatrix(nullptr);
        MATRIX_CALL(Multiply)(&g_motnBlendEndFrame);
        GetMatrix(&g_motnBlendEndFrame);
        MATRIX_CALL(Pop)(1);
        Matrix4x4_Push(nullptr);
        Matrix4x4_Push(nullptr);
        MOTN_ApplyBindRotationAim(node, &target);
        GetMatrix(&g_motnBlendStartFrame);
        MATRIX_CALL(Pop)(1);
        njInvertMatrix(nullptr);
        MATRIX_CALL(Multiply)(&g_motnBlendStartFrame);
        GetMatrix(&g_motnBlendStartFrame);
        MATRIX_CALL(Pop)(1);

        MATRIX_CALL(Multiply)(
            MOTN_InterpolateMatrices(g_pMotion->blendScratch[3], &blended, &g_motnBlendEndFrame, &g_motnBlendStartFrame) ? &blended : &g_motnBlendStartFrame);
        GetMatrix(node->children[0]->transform);
    }
    GetMatrix(node->transform);
    node->u.u.bindFlags |= 2U;
}

void MOTN_ApplyHalfUpperBodyTurn() {
    if (!(g_pMotion->rootAngleFlags & 0x80U) && (g_pMotion->rootAngleFlags & 0x20000U) && g_pMotion->lookAtFlags)
        Matrix4x4_RotateAroundX_Wrapper(-(((int32_t)(((int16_t)(g_pMotion->lookAtFlags)))) >> 1));
}

void MOTN_ConstrainAnkleTarget(const Matrix4x4 *frame, const Vector3 *input, Vector3 *output) {
    if (!(g_pMotion->rootAngleFlags & 0x80U) && ((g_pMotion->motionFlags & 0x800000U) || g_pMotion->lookAtFlags)) {
        Vector3 local;
        local = *input;
        WorldToMatrixLocalPoint(frame, &local);
        Matrix4x4_Push(nullptr);
        LoadMatrix(frame);
        njRotateX(nullptr, ((int16_t)(g_pMotion->lookAtFlags)));
        AIM_TRANSFORM_POINT(local, output);
        MATRIX_CALL(Pop)(1);
    } else {
        *output = *input;
    }
}

#endif
