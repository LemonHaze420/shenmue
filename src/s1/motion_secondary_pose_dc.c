#include "s1/motion_secondary_pose_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/task/char_dc.h"
#if SHENMUE_IS_S1
#include "s1/motion_manager_dc.h"
#endif

Matrix4x4 g_motnSecondaryAnchorFrame;
#if SHENMUE_IS_DEMO
Vector3 g_motnSecondaryRootDisplacement;

void MOTN_EvaluateSecondaryFCVPose(float frame, MotionNodeRuntime *nodes) {
    {
    struct Vector3 initialValue0 = {0};
    g_motnSecondaryRootDisplacement = initialValue0;
}
    g_pMotion->sourceNodes = nullptr;
    MOTN_ReadNodePosition(frame, nodes);
    MOTN_EvaluateSecondaryFCVHierarchy(frame, nodes, 0);
}

#endif

void MOTN_SampleSecondaryNodeRotation(float frame, MotionNodeRuntime *node) {
    MOTN_ReadNodeRotation(frame, node);
    njTranslate(nullptr, node->effectorPosition.x, node->effectorPosition.y, node->effectorPosition.z);
    Matrix4x4_SetViewMatrixFromEuler(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
}

void MOTN_SolveSecondaryFCVBoneChain(float frame, MotionNodeRuntime *node) {
    MotionNodeRuntime *chain[2];
    Matrix4x4 transform;
    Vector3 local;
    Vector2 angle;
    MotionNodeRuntime *target;
    float distance = 0.0f;
    if (((int8_t)(node->flipFlags)) == 1) {
        chain[0] = node->children[0];
        target = chain[0]->children[0];
        MOTN_ReadNodePosition(frame, target);
        if (target->translationKeys) {
            njTranslate(nullptr, chain[0]->bindPosition->x, chain[0]->bindPosition->y, chain[0]->bindPosition->z);
            GetMatrix(&transform);
            local.x = target->effectorPosition.x;
            local.y = target->effectorPosition.y;
            local.z = target->effectorPosition.z;
            WorldToMatrixLocalPoint(&transform, &local);
            Matrix4x4_RotateZY(&local);
        } else {
            MOTN_SampleSecondaryNodeRotation(frame, chain[0]);
        }
        GetMatrix(chain[0]->transform);
    } else if (((int8_t)(node->flipFlags)) == 2) {
        chain[0] = node->children[0];
        chain[1] = chain[0]->children[0];
        target = chain[1]->children[0];
        MOTN_ReadNodePosition(frame, target);
        if (target->translationKeys) {
            njTranslate(nullptr, chain[0]->bindPosition->x, chain[0]->bindPosition->y, chain[0]->bindPosition->z);
            GetMatrix(&transform);
            local.x = target->effectorPosition.x;
            local.y = target->effectorPosition.y;
            local.z = target->effectorPosition.z;
            WorldToMatrixLocalPoint(&transform, &local);
            distance = Vector3_CalcMagnitude(&local);
            Matrix4x4_RotateZY(&local);
            MOTN_CalculateJointSinCos(chain[1]->bindPosition->x, distance, target->bindPosition->x, ((int8_t)(chain[1]->flipFlags)), &angle.x, &angle.y);
            RotateZSinCos(angle.x, angle.y);
        } else {
            MOTN_SampleSecondaryNodeRotation(frame, chain[0]);
        }
        GetMatrix(chain[0]->transform);
        if (target->translationKeys) {
            njTranslate(nullptr, chain[1]->bindPosition->x, chain[1]->bindPosition->y, chain[1]->bindPosition->z);
            MOTN_CalculateJointSinCos(chain[1]->bindPosition->x, target->bindPosition->x, distance, 1 - ((int8_t)(chain[1]->flipFlags)), &angle.x, &angle.y);
            RotateZSinCos(angle.x, -angle.y);
        } else {
            MOTN_SampleSecondaryNodeRotation(frame, chain[1]);
        }
        GetMatrix(chain[1]->transform);
    }
}

#if SHENMUE_IS_DEMO
void MOTN_NoOp_9(void) {
}
#endif

void MOTN_EvaluateSecondaryFCVHierarchy(float frame, MotionNodeRuntime *node, int32_t publish) {
    int32_t firstChild;
    int32_t child;
#if SHENMUE_IS_DEMO
    MotionInformationPrefix *motion = g_pMotion;
#else
    MotionInformationWork *motion = g_pMotion;
#endif
    if (node->nodeId == motion->secondaryNodeId) {
        publish = 1;
        GetMatrix(&g_motnSecondaryAnchorFrame);
        motion->sourceNodes = node;
    }
    if (node->MNR_U_U bindFlags & 1U)
        Matrix4x4_Push(nullptr);
    firstChild = 0;
    switch (node->templateParentOrMode) {
    case 0:
    case 1:
        MOTN_SampleSecondaryNodeRotation(frame, node);
        break;
    case 2:
        MOTN_SampleSecondaryNodeRotation(frame, node);
        Matrix4x4_Push(nullptr);
        MOTN_SolveSecondaryFCVBoneChain(frame, node);
        Matrix4x4_Pop(1);
        break;
    case 3:
        LoadMatrix(node->transform);
        break;
    case 4:
        njTranslate(nullptr, node->bindPosition->x, node->bindPosition->y, node->bindPosition->z);
        if (node->flags) {
            Vector3 translation;
            njGetTranslation(nullptr, &translation);
            njUnitMatrix(nullptr);
            njTranslate(nullptr, translation.x, translation.y, translation.z);
        }
        break;
    case 6:
        MOTN_SampleSecondaryNodeRotation(frame, node);
        if (((uint16_t)(motion->secondaryNodeId)) < 19U)
            firstChild = 1;
        break;
    }
    if (publish) {
        GetMatrix(node->transform);
        node->MNR_U_U bindFlags |= 2U;
    }
#if SHENMUE_IS_DEMO
    for (child = firstChild; child < node->childCount; ++child) {
#else
    for (child = firstChild; child < ((int8_t)(node->childCount)); ++child) {
#endif
        if (node->children[child]->nodeId == motion->secondaryNodeId) {
            GetMatrix(node->transform);
            node->MNR_U_U bindFlags |= 2U;
        }
        MOTN_EvaluateSecondaryFCVHierarchy(frame, node->children[child], publish);
    }
    if (node->MNR_U_U bindFlags & 1U)
        Matrix4x4_Pop(1);
}

#endif
