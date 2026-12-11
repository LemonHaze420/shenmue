#include "s1/motion_rig_pose_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_pose_dc.h"
#if SHENMUE_IS_S1
#include "s1/motion_manager_dc.h"
#endif

#define MRT_MATRIX(name) Matrix4x4_##name

#if SHENMUE_IS_DEMO
Matrix4x4 g_motnBoneFrame;
int32_t g_motnBoneTwistAngle;
#endif
Matrix4x4 g_motnHeadFrame;

void MOTN_TranslateRotateNode(MotionNodeRuntime *node) {
    njTranslate(nullptr, node->effectorPosition.x, node->effectorPosition.y, node->effectorPosition.z);
    MRT_MATRIX(SetViewMatrixFromEuler)(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
    GetMatrix(node->transform);
    node->MNR_U_U bindFlags |= 2U;
}

void MOTN_BuildBoneTransform(MotionNodeRuntime *node) {
    njTranslate(nullptr, node->effectorPosition.x, node->effectorPosition.y, node->effectorPosition.z);
#if SHENMUE_IS_DEMO
    GetMatrix(&g_motnBoneFrame);
#endif
    MRT_MATRIX(SetViewMatrixFromEuler)(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
    Matrix4x4_Push(nullptr);
    MOTN_SolveBoneTransform(node);
    MRT_MATRIX(Pop)(1);
    GetMatrix(node->transform);
    node->MNR_U_U bindFlags |= 2U;
}

void MOTN_ApplyChestTransform(MotionNodeRuntime *node) {
    njTranslate(nullptr, node->effectorPosition.x, node->effectorPosition.y, node->effectorPosition.z);
    MRT_MATRIX(SetViewMatrixFromEuler)(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
    Matrix4x4_Push(nullptr);
    MOTN_AimChestNode(node);
    MRT_MATRIX(Pop)(1);
    GetMatrix(node->transform);
    node->MNR_U_U bindFlags |= 2U;
}

void MOTN_AdoptNodeTransform(MotionNodeRuntime *node) {
    LoadMatrix(node->transform);
#if SHENMUE_IS_DEMO
    if (node->nodeId == 9) {
        njRotateX(nullptr, ((int32_t)(((float)(-((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend)));
        GetMatrix(node->transform);
        g_pMotion->rightHandTwistYaw = ((int32_t)(((float)(((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend));
    }
    if (node->nodeId == 15) {
        njRotateX(nullptr, ((int32_t)(((float)(-((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend)));
        GetMatrix(node->transform);
        g_pMotion->leftHandTwistYaw = ((int32_t)(((float)(((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend));
    }
#endif
    node->MNR_U_U bindFlags |= 2U;
}

void MOTN_PublishNodeState(MotionNodeRuntime *node) {
#if SHENMUE_IS_DEMO
    if (node->nodeId == 9) {
        LoadMatrix(node->transform);
        njRotateX(nullptr, ((int32_t)(((float)(-((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend)));
        GetMatrix(node->transform);
        g_pMotion->rightHandTwistYaw = ((int32_t)(((float)(((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend));
    }
    if (node->nodeId == 15) {
        LoadMatrix(node->transform);
        njRotateX(nullptr, ((int32_t)(((float)(-((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend)));
        GetMatrix(node->transform);
        g_pMotion->leftHandTwistYaw = ((int32_t)(((float)(((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend));
    }
#endif
    node->MNR_U_U bindFlags |= 2U;
}

void MOTN_ApplyRootTransform(MotionNodeRuntime *node) {
    njTranslate(nullptr, node->effectorPosition.x, node->effectorPosition.y, node->effectorPosition.z);
    if (g_motnEntityEuler)
        MRT_MATRIX(SetViewMatrixFromEuler)(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
    MRT_MATRIX(SetViewMatrixFromEuler)(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
    GetMatrix(node->transform);
    node->MNR_U_U bindFlags |= 2U;
}

void MOTN_ApplyTransformation(MotionNodeRuntime *node) {
    njTranslate(nullptr, node->effectorPosition.x, node->effectorPosition.y, node->effectorPosition.z);
    MRT_MATRIX(SetViewMatrixFromEuler)(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
    Matrix4x4_Push(nullptr);
    MOTN_AimChildNode(node);
    MRT_MATRIX(Pop)(1);
    GetMatrix(node->transform);
    node->MNR_U_U bindFlags |= 2U;
}

void MOTN_TranslateNode(MotionNodeRuntime *node) {
    Matrix4x4_preTranslate(node->bindPosition->x, node->bindPosition->y, node->bindPosition->z);
    GetMatrix(node->transform);
    node->MNR_U_U bindFlags |= 2U;
#if SHENMUE_IS_S1
    if (node->nodeId == 38 && (g_pMotion->rootAngleFlags & 0x80U))
        GetMatrix(&g_motnHeadFrame);
#endif
}

void MOTN_ApplyAnkleFrame() {
    Vector3 position;
    Vector3 *const translation = &position;
    GetTranslation(translation);
    UnitCurrentMatrix();
    Matrix4x4_preTranslate(translation->x, translation->y, translation->z);
    if (g_motnEntityEuler)
        MRT_MATRIX(SetViewMatrixFromEuler)(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
}

void MOTN_AdjustLookTargets(MotionNodeRuntime *node, int32_t first, int32_t second) {
#if SHENMUE_IS_S1
    if (g_pMotion->rootAngleFlags & 0x80U)
        return;
#endif
    GetMatrix(&g_motnHeadFrame);
    MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &(node + second)->effectorPosition, &(node + second)->effectorPosition);
    MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &(node + first)->effectorPosition, &(node + first)->effectorPosition);
}

#endif
