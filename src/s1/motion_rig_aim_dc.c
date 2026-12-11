#include "s1/motion_ik_dc.h"
#include "s1/motion_evaluation_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_rig_pose_dc.h"

#define RIG_AIM_MATRIX(name) Matrix4x4_##name
#define RIG_AIM_OUT(value) &(value)

void MOTN_ApplyRotationAim(MotionNodeRuntime *node, const Vector3 *target) {
    Matrix4x4 frame;
    Vector3 local;
    RIG_AIM_MATRIX(SetViewMatrixFromEuler)(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
    GetMatrix(node->transform);

    GetMatrix(&frame);
    local = *target;
    WorldToMatrixLocalPoint(&frame, &local);
    RIG_AIM_MATRIX(RotateZY)(&local);
}

void MOTN_ApplyBindRotationAim(MotionNodeRuntime *node, const Vector3 *target) {
    Matrix4x4 frame;
    Vector3 local;
    RIG_AIM_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);

    GetMatrix(&frame);
    local = *target;
    WorldToMatrixLocalPoint(&frame, &local);
    RIG_AIM_MATRIX(RotateZY)(&local);
}

#if SHENMUE_IS_DEMO

void MOTN_ApplyHalfUpperBodyTurn() {
    if (g_pMotion->motionStateFlags & 0x20000U)
        njRotateX(nullptr, -(((int32_t)(g_pMotion->headLookScratch[3])) >> 1));
}

void MOTN_ApplyUpperBodyTurn() {
    if (!(g_pMotion->motionFlags & 0x400000U)) {
        g_pMotion->headLookFinalAngle = 0;
        g_pMotion->contactFlags = 0;
        g_pMotion->headLookScratch[3] = 0;
        g_pMotion->motionStateFlags |= 0x2000U;
        return;
    }
    if ((g_pMotion->headLookAngleCommand & 0x8000U) && (g_pMotion->headLookAngleCommand & 0x7fffU) > 100)
        MOTN_UpdateUpperBodyLookYaw();
    njRotateX(nullptr, g_pMotion->headLookScratch[3]);
    g_pMotion->headLookFinalAngle = g_pMotion->headLookScratch[3];
}

void MOTN_ConstrainAnkleTarget(const Matrix4x4 *frame, const Vector3 *input, Vector3 *output) {
    Vector3 local;
    if (!(g_pMotion->motionFlags & 0x800000U)) {
        *output = *input;
        return;
    }
    local = *input;
    WorldToMatrixLocalPoint(frame, &local);
    Matrix4x4_Push(nullptr);
    LoadMatrix(frame);
    njRotateX(nullptr, g_pMotion->headLookScratch[3]);
    RIG_AIM_MATRIX(TransformPoint)(&local, RIG_AIM_OUT(*output));
    RIG_AIM_MATRIX(Pop)(1);
}

#endif

void MOTN_AimChildNode(MotionNodeRuntime *node) {
    MotionNodeRuntime *const child = node->children[0];
    MotionNodeRuntime *const grandchild = child->children[0];
    if (!grandchild->translationKeys) {
        MOTN_TranslateRotateNode(child);
    } else {
        Matrix4x4 frame;
        Vector3 target;
        njTranslate(nullptr, child->bindPosition->x, child->bindPosition->y, child->bindPosition->z);

        GetMatrix(&frame);
        target = grandchild->effectorPosition;
        WorldToMatrixLocalPoint(&frame, &target);
        RIG_AIM_MATRIX(RotateZY)(&target);
    }
    MOTN_ApplyHalfUpperBodyTurn();
    GetMatrix(child->transform);
}

void MOTN_AimChestNode(MotionNodeRuntime *node) {
    MotionNodeRuntime *const child = node->children[0];
    MotionNodeRuntime *const grandchild = child->children[0];
    if (!grandchild->translationKeys) {
        MOTN_TranslateRotateNode(child);
    } else {
        Matrix4x4 frame;
        Vector3 target;
        njTranslate(nullptr, child->bindPosition->x, child->bindPosition->y, child->bindPosition->z);

        GetMatrix(&frame);
        target = grandchild->effectorPosition;
        WorldToMatrixLocalPoint(&frame, &target);
        RIG_AIM_MATRIX(RotateZY)(&target);
    }
    MOTN_ApplyUpperBodyTurn();
    GetMatrix(child->transform);
}

void MOTN_AimHeadChild(MotionNodeRuntime *node, const Vector3 *target) {
    MotionNodeRuntime *const child = node->children[0];
    MotionNodeRuntime *const grandchild = child->children[0];
    if (!grandchild->translationKeys) {
        MOTN_TranslateRotateNode(child);
    } else {
        Matrix4x4 frame;
        Vector3 local;
        local = *target;
        njTranslate(nullptr, child->bindPosition->x, child->bindPosition->y, child->bindPosition->z);

        GetMatrix(&frame);
        WorldToMatrixLocalPoint(&frame, &local);
        RIG_AIM_MATRIX(RotateZY)(&local);
    }
    GetMatrix(child->transform);
}

#if SHENMUE_IS_DEMO

void MOTN_ApplyHeadTransform(MotionNodeRuntime *node) {
    Vector3 target;
    njTranslate(nullptr, node->effectorPosition.x, node->effectorPosition.y, node->effectorPosition.z);
    {
MotionNodeRuntime *const grandchild = node->children[0]->children[0];
    target = grandchild->effectorPosition;
    if (g_pMotion->motionFlags & 0x4000U)
        MOTN_TransformHeadTarget(&g_motnHeadFrame, &grandchild->effectorPosition, &target);
    if (g_pMotion->handRotationBlendAmount == 0.0f) {
        RIG_AIM_MATRIX(SetViewMatrixFromEuler)(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
        Matrix4x4_Push(nullptr);
        MOTN_AimHeadChild(node, &target);
        RIG_AIM_MATRIX(Pop)(1);
    } else {
        Matrix4x4 base;
        Matrix4x4 animated;
        Matrix4x4 blended;
        int32_t interpolated;
        Matrix4x4_Push(nullptr);
        RIG_AIM_MATRIX(SetViewMatrixFromEuler)(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
        MOTN_AimHeadChild(node, &target);

        GetMatrix(&base);
        RIG_AIM_MATRIX(Pop)(1);
        Matrix4x4_Push(nullptr);
        RIG_AIM_MATRIX(SetViewMatrixFromEuler)(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
        MOTN_AimHeadChild(node, &target);

        GetMatrix(&animated);
        RIG_AIM_MATRIX(Pop)(1);
        Matrix4x4_Push(nullptr);
        njInvertMatrix(nullptr);
        Matrix4x4_Push(nullptr);
        RIG_AIM_MATRIX(Multiply)(&base);
        GetMatrix(&base);
        RIG_AIM_MATRIX(Pop)(1);
        RIG_AIM_MATRIX(Multiply)(&animated);
        GetMatrix(&animated);
        RIG_AIM_MATRIX(Pop)(1);

        interpolated = MOTN_InterpolateMatrices(g_pMotion->handRotationBlendAmount, &blended, &animated, &base);
        RIG_AIM_MATRIX(Multiply)(interpolated ? &blended : &base);
        GetMatrix(node->children[0]->transform);
    }
    GetMatrix(node->transform);
    node->bindFlags |= 2U;

}
}

#endif

#endif
