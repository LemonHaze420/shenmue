#include "s1/motion_evaluation_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_adjust_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_primary_dc.h"
#include "s1/task/char_dc.h"
#include <mathf.h>

Matrix4x4 g_motnBlendStartFrame;
Matrix4x4 g_motnBlendEndFrame;
int32_t g_motnNeedsEntityRotation;

void MOTN_CaptureBlendedLimbTwist(MotionNodeRuntime *node, const Vector3 *target) {
    MotionNodeRuntime *child;
    Vector3 *point;
    Matrix4x4 frame;
    Vector3 local;
    Vector3i rotation;
    child = node->children[0];
    local.x = target->x;
    local.y = target->y;
    local.z = target->z;
    point = &local;
    WorldToMatrixLocalPoint(&g_motnBoneFrame, point);
    Matrix4x4_Push(nullptr);
    GetMatrix(&frame);
    LoadMatrix(&g_motnBoneFrame);
    Matrix4x4_preTranslate(child->bindPosition->x, child->bindPosition->y, child->bindPosition->z);
    Matrix4x4_RotateZY(point);
    Matrix4x4_Invert(nullptr);
    Matrix4x4_Multiply(&frame);
    GetMatrix(&frame);
    Matrix4x4_ExtractEulerAngles(&frame, &rotation);
    Matrix4x4_Pop(1);
    g_motnBoneTwistAngle = rotation.x;
}

#pragma inline(MOTN_TransformBlendTarget)
static void MOTN_TransformBlendTarget(const Matrix4x4 *frame, const Vector3 *input, Vector3 *output) {
    if (frame) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(frame);
        Matrix4x4_TransformPoint(input, output);
        Matrix4x4_Pop(1);
    } else {
        Matrix4x4_TransformPoint(input, output);
    }
}

#pragma inline(MOTN_RotateBlendEuler)
static void MOTN_RotateBlendEuler(const Vector3s *euler) {
    Matrix4x4_SetViewMatrixFromEuler(euler->x, euler->y, euler->z);
}

void MOTN_ApplyBlendedHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *source, MotionNodeRuntime *active) {
    int32_t target;
    int32_t child;
    Vector3 position;
    Matrix4x4 blended;
    float amount;
    if (templateNode->nodeId == ((uint16_t)(g_pMotion->secondaryNodeId)) && g_pMotion->secondaryNodeId) {
        MotionNodeRuntime *node;
        if (g_pMotion->sourceNodes->interpolationAmount == 1.0f && !MOTN_GetAnimationFlag(g_pMotion->secondaryAnimationId)) {
            MOTN_ApplyBoneHierarchyTransform(templateNode, active);
            return;
        }
        GetMatrix(&blended);
        for (target = 1; target < 10; ++target) {
            node = MOTN_FindBranchNode(kMotionTrackedNodeIds[target], g_pMotion->sourceNodes);
            if (!node)
                continue;
            if (g_pMotion->worldTargets[target]) {
                node->effectorPosition.x = g_pMotion->worldTargets[target]->x;
                node->effectorPosition.y = g_pMotion->worldTargets[target]->y;
                node->effectorPosition.z = g_pMotion->worldTargets[target]->z;
            } else {
                MOTN_TransformBlendTarget(&blended, &g_pMotion->cachedTargetPositions[target], &node->effectorPosition);
            }
            if (node->nodeId == 6)
                MOTN_TransformBlendTarget(&blended, &g_pMotion->cachedTargetPositions[target], &g_pMotion->previousRootOffsetPosition);
        }
        source = g_pMotion->sourceNodes;
    }
    amount = source->interpolationAmount;
    if (templateNode->bindFlags & 1U)
        Matrix4x4_Push(nullptr);
    child = 0;

    switch (templateNode->templateParentOrMode) {
    case 6:
        MOTN_BlendPosition(amount, &position, &source->effectorPosition, &active->effectorPosition);
        Matrix4x4_preTranslate(position.x, position.y, position.z);
        GetMatrix(&g_motnRootTranslationFrame);
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        if (g_motnNextEntityEuler)
            Matrix4x4_SetViewMatrixFromEuler(g_motnNextEntityEuler->x, g_motnNextEntityEuler->y, g_motnNextEntityEuler->z);
        MOTN_RotateBlendEuler(&source->bindEuler);
        Matrix4x4_StoreCurrent(&g_motnBlendStartFrame);
        g_motnPreviousRootFrame = g_motnBlendStartFrame;
        UnitCurrentMatrix();
        if (g_motnEntityEuler)
            Matrix4x4_SetViewMatrixFromEuler(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
        MOTN_RotateBlendEuler(&active->bindEuler);
        Matrix4x4_StoreCurrent(&g_motnBlendEndFrame);
        g_motnCurrentRootFrame = g_motnBlendEndFrame;
        Matrix4x4_Pop(1);
        Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
        g_motnNeedsEntityRotation = 0;
        if (g_pMotion->updateMode)
            child = 1;
        break;
    case 0:
    case 1:
        MOTN_BlendNodeTranslationRotation(amount, templateNode, source, active);
        break;
    case 2:
        if (templateNode->nodeId == 1) {
            MOTN_BlendPosition(amount, &position, &source->children[0]->children[0]->effectorPosition, &active->children[0]->children[0]->effectorPosition);
            LoadMatrix(&g_motnRootTranslationFrame);
            Matrix4x4_Multiply(&g_motnPreviousRootFrame);
            MOTN_ApplyRotationAim(source, &position);
            GetMatrix(&g_motnBlendStartFrame);
            LoadMatrix(&g_motnRootTranslationFrame);
            Matrix4x4_Multiply(&g_motnCurrentRootFrame);
            MOTN_ApplyRotationAim(active, &position);
            GetMatrix(&g_motnBlendEndFrame);
            LoadMatrix(&g_motnRootTranslationFrame);
            Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
            MOTN_ApplyUpperBodyTurn();
        } else if (templateNode->nodeId == 4) {
            MOTN_BlendPosition(amount, &position, &source->effectorPosition, &active->effectorPosition);
            Matrix4x4_preTranslate(position.x, position.y, position.z);
            MOTN_BlendPosition(amount, &g_pMotion->rootOffsetPosition, &g_pMotion->previousRootOffsetPosition, &g_pMotion->rootOffsetPosition);
            MOTN_BlendPosition(amount, &position, &source->children[0]->children[0]->effectorPosition, &active->children[0]->children[0]->effectorPosition);
            if (g_pMotion->motionFlags & 0x4000U)
                MOTN_TransformHeadTarget(&g_motnHeadFrame, &position, &position);
            Matrix4x4_Push(nullptr);
            Matrix4x4_Push(nullptr);
            MOTN_ApplyRotationAim(source, &position);
            GetMatrix(&g_motnBlendStartFrame);
            Matrix4x4_Pop(1);
            Matrix4x4_Invert(nullptr);
            Matrix4x4_Multiply(&g_motnBlendStartFrame);
            GetMatrix(&g_motnBlendStartFrame);
            Matrix4x4_Pop(1);
            Matrix4x4_Push(nullptr);
            Matrix4x4_Push(nullptr);
            MOTN_ApplyRotationAim(active, &position);
            GetMatrix(&g_motnBlendEndFrame);
            Matrix4x4_Pop(1);
            Matrix4x4_Invert(nullptr);
            Matrix4x4_Multiply(&g_motnBlendEndFrame);
            GetMatrix(&g_motnBlendEndFrame);
            Matrix4x4_Pop(1);
            if (g_pMotion->handRotationBlendAmount == 0.0f) {
                Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
            } else {
                if (MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame))
                    g_motnBlendEndFrame = blended;
                Matrix4x4_Push(nullptr);
                Matrix4x4_Push(nullptr);
                MOTN_ApplyBindRotationAim(active, &position);
                GetMatrix(&g_motnBlendStartFrame);
                Matrix4x4_Pop(1);
                Matrix4x4_Invert(nullptr);
                Matrix4x4_Multiply(&g_motnBlendStartFrame);
                GetMatrix(&g_motnBlendStartFrame);
                Matrix4x4_Pop(1);
                Matrix4x4_Multiply(MOTN_InterpolateMatrices(g_pMotion->handRotationBlendAmount, &blended, &g_motnBlendEndFrame, &g_motnBlendStartFrame) ? &blended : &g_motnBlendStartFrame);
            }
        } else {
            g_motnBoneTwistAngle = 0;
            MOTN_BlendNodeTranslationRotation(amount, templateNode, source, active);
            Matrix4x4_Push(nullptr);
            MOTN_SolveBlendedBoneHierarchy(amount, templateNode, source, active);
            Matrix4x4_Pop(1);
            break;
        }
        Matrix4x4_StoreCurrentPairs(templateNode->children[0]->transform);
        break;
    case 3:
        Matrix4x4_LoadCurrentPairs(templateNode->transform);
        if (templateNode->nodeId == 9) {
            Matrix4x4_RotateAroundX_Wrapper(((int32_t)(((float)(-((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend)));
            g_pMotion->rightHandTwistYaw = ((int32_t)(((float)(((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend));
        }
        if (templateNode->nodeId == 15) {
            Matrix4x4_RotateAroundX_Wrapper(((int32_t)(((float)(-((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend)));
            g_pMotion->leftHandTwistYaw = ((int32_t)(((float)(((int16_t)(g_motnBoneTwistAngle)))) * g_maxHandRotationBlend));
        }
        break;
    case 4:
        Matrix4x4_preTranslate(templateNode->bindPosition->x, templateNode->bindPosition->y, templateNode->bindPosition->z);
        if (templateNode->flags)
            g_motnNeedsEntityRotation = 1;
        if (templateNode->nodeId == 3) {
            MotionNodeRuntime *node;
            GetMatrix(&g_motnHeadFrame);
            node = MOTN_FindNode(11, active);
            MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &node->effectorPosition, &node->effectorPosition);
            node = MOTN_FindNode(17, active);
            MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &node->effectorPosition, &node->effectorPosition);
            if (g_pMotion->interpolationMode != 1 || g_pMotion->previousFootContactTargetIndex[0] != -1) {
                node = MOTN_FindNode(11, source);
                MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &node->effectorPosition, &node->effectorPosition);
                node = MOTN_FindNode(17, source);
                MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &node->effectorPosition, &node->effectorPosition);
            }
        }
        break;
    }
    Matrix4x4_StoreCurrentPairs(templateNode->transform);
    templateNode->bindFlags |= 2U;
    if (g_pMotion->updateMode && templateNode->nodeId == 3) {
        if (templateNode->bindFlags & 1U)
            Matrix4x4_Pop(1);
        return;
    }
    for (; child < templateNode->childCount; ++child)
        MOTN_ApplyBlendedHierarchyTransform(templateNode->children[child], source->children[child], active->children[child]);
    if (templateNode->bindFlags & 1U)
        Matrix4x4_Pop(1);
}

void MOTN_BlendNodeTranslationRotation(float amount, MotionNodeRuntime *motionNodeRuntime, MotionNodeRuntime *source, MotionNodeRuntime *active) {
    Vector3 translation;
    Matrix4x4 blended;
    Vector3 *point;
    point = &translation;
    MOTN_BlendPosition(amount, point, &source->effectorPosition, &active->effectorPosition);
    Matrix4x4_preTranslate(point->x, point->y, point->z);
    if (g_motnNeedsEntityRotation) {
        GetTranslation(point);
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(point->x, point->y, point->z);
    }
    GetMatrix(&g_motnBoneFrame);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    if (g_motnNeedsEntityRotation && g_motnNextEntityEuler)
        Matrix4x4_SetViewMatrixFromEuler(g_motnNextEntityEuler->x, g_motnNextEntityEuler->y, g_motnNextEntityEuler->z);
    MOTN_RotateBlendEuler(&source->bindEuler);
    Matrix4x4_StoreCurrent(&g_motnBlendStartFrame);
    UnitCurrentMatrix();
    if (g_motnNeedsEntityRotation && g_motnEntityEuler)
        Matrix4x4_SetViewMatrixFromEuler(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
    MOTN_RotateBlendEuler(&active->bindEuler);
    Matrix4x4_StoreCurrentPairs(&g_motnBlendEndFrame);
    Matrix4x4_Pop(1);
    Matrix4x4_Multiply(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
    g_motnNeedsEntityRotation = 0;
}

void MOTN_SolveBlendedBoneHierarchy(float amount, MotionNodeRuntime *templateNode, MotionNodeRuntime *source, MotionNodeRuntime *active) {
    MotionNodeRuntime *nodes[2];
    MotionNodeRuntime *sourceNodes[2];
    MotionNodeRuntime *activeNodes[2];
    Vector3 position;
    Vector3 world;
    Matrix4x4 frame;
    MotionNodeRuntime *target;
    MotionNodeRuntime *sourceTarget;
    MotionNodeRuntime *tip;
    Vector2 angle;
    float distance;
    Vector3 *point;
    point = &position;
    distance = 0.0f;
    switch ((int8_t)templateNode->flipFlags) {
    case 1:
        nodes[0] = templateNode->children[0];
        sourceNodes[0] = source->children[0];
        sourceTarget = sourceNodes[0]->children[0];
        activeNodes[0] = active->children[0];
        target = activeNodes[0]->children[0];
        MOTN_BlendPosition(amount, point, &sourceTarget->effectorPosition, &target->effectorPosition);
        if (target->translationKeys) {
            Matrix4x4_preTranslate(nodes[0]->bindPosition->x, nodes[0]->bindPosition->y, nodes[0]->bindPosition->z);
            GetMatrix(&frame);
            WorldToMatrixLocalPoint(&frame, point);
            Matrix4x4_RotateZY(point);
        } else {
            MOTN_BlendNodeTranslationRotation(amount, nodes[0], sourceNodes[0], activeNodes[0]);
        }
        if (templateNode->nodeId == 19)
            MOTN_ApplyHalfUpperBodyTurn();
        Matrix4x4_StoreCurrentPairs(nodes[0]->transform);
        break;
    case 2:
        nodes[0] = templateNode->children[0];
        nodes[1] = nodes[0]->children[0];
        tip = nodes[1]->children[0];
        sourceNodes[0] = source->children[0];
        sourceNodes[1] = sourceNodes[0]->children[0];
        sourceTarget = sourceNodes[1]->children[0];
        activeNodes[0] = active->children[0];
        activeNodes[1] = activeNodes[0]->children[0];
        target = activeNodes[1]->children[0];
        if (target->translationKeys) {
            Matrix4x4_preTranslate(nodes[0]->bindPosition->x, nodes[0]->bindPosition->y, nodes[0]->bindPosition->z);
            MOTN_BlendPosition(amount, point, &sourceTarget->effectorPosition, &target->effectorPosition);
            world.x = point->x;
            world.y = point->y;
            world.z = point->z;
            GetMatrix(&frame);
            WorldToMatrixLocalPoint(&frame, point);
            distance = Vector3_CalcMagnitude(point);
            Matrix4x4_RotateZY(point);
            if (templateNode->nodeId == 8 || templateNode->nodeId == 14)
                MOTN_CaptureBlendedLimbTwist(source, &world);
            MOTN_CalculateJointSinCos(nodes[1]->bindPosition->x, distance, tip->bindPosition->x, nodes[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, angle.y);
        } else {
            MOTN_BlendNodeTranslationRotation(amount, nodes[0], sourceNodes[0], activeNodes[0]);
        }
        Matrix4x4_StoreCurrentPairs(nodes[0]->transform);
        if (target->translationKeys) {
            Matrix4x4_preTranslate(nodes[1]->bindPosition->x, nodes[1]->bindPosition->y, nodes[1]->bindPosition->z);
            MOTN_CalculateJointSinCos(nodes[1]->bindPosition->x, tip->bindPosition->x, distance, 1 - nodes[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, -angle.y);
        } else {
            MOTN_BlendNodeTranslationRotation(amount, nodes[1], sourceNodes[1], activeNodes[1]);
        }
        Matrix4x4_StoreCurrentPairs(nodes[1]->transform);
        break;
    }
}

#if SHENMUE_IS_DEMO
void MOTN_NoOp_6(void) {
}
#endif


#endif
