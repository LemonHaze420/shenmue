#include "s1/motion_evaluation_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_adjust_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_primary_dc.h"
#include "s1/task/char_dc.h"

Matrix4x4 g_motnPreviousRootFrame;
Matrix4x4 g_motnCurrentRootFrame;
Matrix4x4 g_motnRootTranslationFrame;
Vector3 g_motnTargetPosition;
float g_motnTargetWeight;

void MOTN_ApplyNodeTranslationRotation(MotionNodeRuntime *node) {
    njTranslate(nullptr, node->effectorPosition.x, node->effectorPosition.y, node->effectorPosition.z);
    GetMatrix(&g_motnBoneFrame);
    Matrix4x4_SetViewMatrixFromEuler(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
}

void MOTN_SolveBoneHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *poseNode) {
    MotionNodeRuntime *const first = templateNode->children[0];
    MotionNodeRuntime *const poseFirst = poseNode->children[0];
    if (templateNode->flipFlags == 1) {
        MotionNodeRuntime *const target = poseFirst->children[0];
        g_motnTargetPosition = target->effectorPosition;
        if (poseNode->nodeId == 4 && (g_pMotion->motionFlags & 0x4000U))
            MOTN_TransformHeadTarget(&g_motnHeadFrame, &target->effectorPosition, &g_motnTargetPosition);
        if (!target->translationKeys) {
            MOTN_ApplyNodeTranslationRotation(poseFirst);
        } else {
            Matrix4x4 frame;
            Vector3 local;
            njTranslate(nullptr, first->bindPosition->x, first->bindPosition->y, first->bindPosition->z);

            GetMatrix(&frame);
            local = g_motnTargetPosition;
            WorldToMatrixLocalPoint(&frame, &local);
            Matrix4x4_RotateZY(&local);
        }
        if (poseNode->nodeId == 1)
            MOTN_ApplyUpperBodyTurn();
        else if (poseNode->nodeId == 19)
            MOTN_ApplyHalfUpperBodyTurn();
        GetMatrix(first->transform);
    } else if (templateNode->flipFlags == 2) {
        float distance;
        Vector2 angle;
        MotionNodeRuntime *const second = first->children[0];
        MotionNodeRuntime *const tip = second->children[0];
        MotionNodeRuntime *const poseSecond = poseFirst->children[0];
        MotionNodeRuntime *const target = poseSecond->children[0];
        distance = 0.0f;

        if (!target->translationKeys) {
            MOTN_ApplyNodeTranslationRotation(poseFirst);
        } else {
            Matrix4x4 frame;
            Vector3 local;
            njTranslate(nullptr, first->bindPosition->x, first->bindPosition->y, first->bindPosition->z);

            GetMatrix(&frame);
            local = target->effectorPosition;
            WorldToMatrixLocalPoint(&frame, &local);
            distance = Vector3_CalcMagnitude(&local);
            Matrix4x4_RotateZY(&local);
            if (templateNode->nodeId == 8 || templateNode->nodeId == 14)
                MOTN_CaptureLimbTwist(poseNode);
            MOTN_CalculateJointSinCos(second->bindPosition->x, distance, tip->bindPosition->x, second->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, angle.y);
        }
        GetMatrix(first->transform);
        if (!target->translationKeys) {
            MOTN_ApplyNodeTranslationRotation(poseSecond);
        } else {
            njTranslate(nullptr, second->bindPosition->x, second->bindPosition->y, second->bindPosition->z);
            MOTN_CalculateJointSinCos(second->bindPosition->x, tip->bindPosition->x, distance, 1 - second->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, -angle.y);
        }
        GetMatrix(second->transform);
    } else {
        g_motnTargetWeight = 0.0f;
    }
}

void MOTN_ApplyBoneHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *poseNode) {
    int32_t firstChild;
    if (templateNode->nodeId == g_pMotion->secondaryNodeId && g_pMotion->secondaryNodeId != 0) {
        Matrix4x4 frame;
        int32_t target;
        if (g_pMotion->sourceNodes->interpolationAmount != 1.0f || MOTN_GetAnimationFlag(g_pMotion->secondaryAnimationId)) {
            MOTN_ApplyBlendedHierarchyTransform(templateNode, g_pMotion->sourceNodes, poseNode);
            return;
        }

        GetMatrix(&frame);
        for (target = 1; target < 10; ++target) {
            MotionNodeRuntime *const node = MOTN_FindNode(kMotionTrackedNodeIds[target], g_pMotion->sourceNodes);
            if (!node)
                continue;
            if (g_pMotion->worldTargets[target]) {
                node->effectorPosition = *g_pMotion->worldTargets[target];
            } else {
                Matrix4x4_Push(nullptr);
                LoadMatrix(&frame);
                Matrix4x4_TransformPoint(&g_pMotion->cachedTargetPositions[target], &(node->effectorPosition));
                Matrix4x4_Pop(1);
            }
            if (node->nodeId == 6) {
                Matrix4x4_Push(nullptr);
                LoadMatrix(&frame);
                Matrix4x4_TransformPoint(&g_pMotion->cachedTargetPositions[target], &(g_pMotion->rootOffsetPosition));
                Matrix4x4_Pop(1);
            }
        }
        poseNode = g_pMotion->sourceNodes;
    }
    if (templateNode->bindFlags & 1U)
        Matrix4x4_Push(nullptr);
    firstChild = 0;
    switch (templateNode->templateParentOrMode) {
    case 0:
    case 1:
        MOTN_ApplyNodeTranslationRotation(poseNode);
        break;
    case 2:
        if (templateNode->nodeId == 4) {
            MOTN_ApplyHeadTransform(poseNode);
        } else {
            g_motnBoneTwistAngle = 0;
            MOTN_ApplyNodeTranslationRotation(poseNode);
            Matrix4x4_Push(nullptr);
            MOTN_SolveBoneHierarchyTransform(templateNode, poseNode);
            Matrix4x4_Pop(1);
        }
        break;
    case 3:
#if defined(SHENMUE_S1_SHC)
        Matrix4x4_LoadCurrentPairs(templateNode->transform);
#else
        LoadMatrix(templateNode->transform);
#endif
        if (templateNode->nodeId == 9 || templateNode->nodeId == 15) {
            int32_t twist;
            const int16_t angle = ((int16_t)(g_motnBoneTwistAngle));
            njRotateX(nullptr, ((int32_t)(((float)(-angle)) * g_maxHandRotationBlend)));
            twist = ((int32_t)(((float)(angle)) * g_maxHandRotationBlend));
            if (templateNode->nodeId == 9)
                g_pMotion->rightHandTwistYaw = twist;
            else
                g_pMotion->leftHandTwistYaw = twist;
        }
        break;
    case 4:
        njTranslate(nullptr, templateNode->bindPosition->x, templateNode->bindPosition->y, templateNode->bindPosition->z);
        if (templateNode->flags) {
            Vector3 translation;
            njGetTranslation(nullptr, &translation);
            njUnitMatrix(nullptr);
            njTranslate(nullptr, translation.x, translation.y, translation.z);
            if (g_motnEntityEuler)
                Matrix4x4_SetViewMatrixFromEuler(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
        }
        if (poseNode->nodeId == 3) {
            MotionNodeRuntime *node;
            GetMatrix(&g_motnHeadFrame);
            node = MOTN_FindNode(11, templateNode);
            MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &node->effectorPosition, &node->effectorPosition);
            node = MOTN_FindNode(17, templateNode);
            MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &node->effectorPosition, &node->effectorPosition);
        }
        break;
    case 6:
        njTranslate(nullptr, poseNode->effectorPosition.x, poseNode->effectorPosition.y, poseNode->effectorPosition.z);
        GetMatrix(&g_motnRootTranslationFrame);
        Matrix4x4_Push(nullptr);
        njUnitMatrix(nullptr);
        if (g_motnEntityEuler)
            Matrix4x4_SetViewMatrixFromEuler(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
        Matrix4x4_SetViewMatrixFromEuler(poseNode->bindEuler.x, poseNode->bindEuler.y, poseNode->bindEuler.z);
        GetMatrix(&g_motnCurrentRootFrame);
        g_motnPreviousRootFrame = g_motnCurrentRootFrame;
        firstChild = g_pMotion->updateMode != 0;
        Matrix4x4_Pop(1);
        Matrix4x4_Multiply(&g_motnCurrentRootFrame);
        break;
    }
    GetMatrix(templateNode->transform);
    templateNode->bindFlags |= 2U;
    if (!g_pMotion->updateMode || templateNode->nodeId != 3) {
        int32_t child;
        for (child = firstChild; child < templateNode->childCount; ++child)
            MOTN_ApplyBoneHierarchyTransform(templateNode->children[child], poseNode->children[child]);
    }
    if (templateNode->bindFlags & 1U)
        Matrix4x4_Pop(1);
}

#endif
