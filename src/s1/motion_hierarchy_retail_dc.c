#include "s1/motion_evaluation_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_adjust_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_pose_dc.h"
#include "s1/motion_rig_pose_dc.h"
#include "s1/motion_secondary_pose_dc.h"
#include "s1/motion_update_dc.h"

Matrix4x4 g_motnPreviousRootFrame;
Matrix4x4 g_motnCurrentRootFrame;
Matrix4x4 g_motnRootTranslationFrame;
Vector3 g_motnTargetPosition;
float g_motnTargetWeight;
int32_t g_motnNeedsEntityRotation;

#pragma inline(MOTN_TransformSecondaryTarget)
static void MOTN_TransformSecondaryTarget(const Matrix4x4 *frame, const Vector3 *input, Vector3 *output) {
    if (frame) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(frame);
        Matrix4x4_TransformPoint(input, output);
        MATRIX_CALL(Pop)(1);
    } else {
        Matrix4x4_TransformPoint(input, output);
    }
}

#pragma inline(MOTN_RotateEuler)
static void MOTN_RotateEuler(const Vector3s *euler) {
    MATRIX_CALL(SetViewMatrixFromEuler)(euler->x, euler->y, euler->z);
}

void MOTN_ApplyBoneHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *poseNode) {
    Matrix4x4 frame;
    Vector3 translation;
    int32_t firstChild;
    int32_t target;
    MotionNodeRuntime *node;
    if (templateNode->nodeId == ((uint16_t)(g_pMotion->secondaryNodeId)) && g_pMotion->secondaryNodeId) {
        if (((MotionNodeRuntime *)(g_pMotion->sourceNodes))->interpolationAmount > 1.1920929e-07f || MOTN_GetAnimationFlag(g_pMotion->secondaryAnimId)) {
            MOTN_ApplyBlendedHierarchyTransform(templateNode, ((MotionNodeRuntime *)(g_pMotion->sourceNodes)));
            return;
        }
        GetMatrix(&frame);
        for (target = 1; target < 10; ++target) {
            node = MOTN_FindNode(kMotionTrackedNodeIds[target], ((MotionNodeRuntime *)(g_pMotion->sourceNodes)));
            if (!node)
                continue;
            if (g_pMotion->worldTargets[target]) {
                if (target == 4 || target == 3) {
                    MOTN_TransformSecondaryTarget(&frame, &g_motnSecondaryTargets[target], &node->effectorPosition);
                } else {
                    node->effectorPosition.x = g_pMotion->worldTargets[target]->x;
                    node->effectorPosition.y = g_pMotion->worldTargets[target]->y;
                    node->effectorPosition.z = g_pMotion->worldTargets[target]->z;
                }
            } else {
                MOTN_TransformSecondaryTarget(&frame, &g_motnSecondaryTargets[target], &node->effectorPosition);
            }
            if (node->nodeId == 6)
                MOTN_TransformSecondaryTarget(&frame, &g_motnSecondaryTargets[target], &g_pMotion->rootOffsetPosition);
        }
        poseNode = ((MotionNodeRuntime *)(g_pMotion->sourceNodes));
    }
    if (templateNode->u.u.bindFlags & 1U)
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
            MOTN_ApplyNodeTranslationRotation(poseNode);
            Matrix4x4_Push(nullptr);
            MOTN_SolveBoneHierarchyTransform(templateNode, poseNode);
            MATRIX_CALL(Pop)(1);
        }
        break;
    case 3:
        Matrix4x4_LoadCurrentPairs(templateNode->transform);
        break;
    case 4:
        Matrix4x4_preTranslate(templateNode->bindPosition->x, templateNode->bindPosition->y, templateNode->bindPosition->z);
        if (templateNode->flags) {
            GetTranslation(&translation);
            UnitCurrentMatrix();
            Matrix4x4_preTranslate(translation.x, translation.y, translation.z);
            {
                const Vector3i *const euler = g_motnEntityEuler;
                if (euler)
                    MATRIX_CALL(SetViewMatrixFromEuler)(euler->x, euler->y, euler->z);
            }
        }
        if (poseNode->nodeId == 3 && !(g_pMotion->rootAngleFlags & 0x80U)) {
            GetMatrix(&g_motnHeadFrame);
            node = MOTN_FindNode(11, poseNode);
            MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &node->effectorPosition, &node->effectorPosition);
            node = MOTN_FindNode(17, poseNode);
            MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &node->effectorPosition, &node->effectorPosition);
        }
        if (poseNode->nodeId == 38 && (g_pMotion->rootAngleFlags & 0x80U))
            GetMatrix(&g_motnHeadFrame);
        break;
    case 6:
        Matrix4x4_preTranslate(poseNode->effectorPosition.x, poseNode->effectorPosition.y, poseNode->effectorPosition.z);
        GetMatrix(&g_motnRootTranslationFrame);
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        {
            const Vector3i *const euler = g_motnEntityEuler;
            if (euler)
                MATRIX_CALL(SetViewMatrixFromEuler)(euler->x, euler->y, euler->z);
        }
        MOTN_RotateEuler(&poseNode->bindEuler);
        GetMatrix(&g_motnCurrentRootFrame);
        g_motnPreviousRootFrame = g_motnCurrentRootFrame;
        if (g_pMotion->updateMode)
            firstChild = 1;
        MATRIX_CALL(Pop)(1);
        MATRIX_CALL(Multiply)(&g_motnCurrentRootFrame);
        break;
    }
    Matrix4x4_StoreCurrentPairs(templateNode->transform);
    templateNode->u.u.bindFlags |= 2U;
    if (!g_pMotion->updateMode || templateNode->nodeId != 3) {
        for (; firstChild < ((int8_t)(templateNode->childCount)); ++firstChild)
            MOTN_ApplyBoneHierarchyTransform(templateNode->children[firstChild], poseNode->children[firstChild]);
    }
    if (templateNode->u.u.bindFlags & 1U)
        MATRIX_CALL(Pop)(1);
}

void MOTN_ApplyNodeTranslationRotation(MotionNodeRuntime *node) {
    const Vector3 *const position = &node->effectorPosition;
    Matrix4x4_preTranslate(position->x, position->y, position->z);
    MOTN_RotateEuler(&node->bindEuler);
}

void MOTN_SolveBoneHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *poseNode) {
    MotionNodeRuntime *bone[2];
    MotionNodeRuntime *pose[2];
    Matrix4x4 frame;
    Vector3 local;
    Vector2 angle;
    MotionNodeRuntime *target;
    MotionNodeRuntime *tip;
    float distance;
    distance = 0.0f;
    if (templateNode->flipFlags == 1) {
        bone[0] = templateNode->children[0];
        pose[0] = poseNode->children[0];
        target = pose[0]->children[0];
        g_motnTargetPosition.x = target->effectorPosition.x;
        g_motnTargetPosition.y = target->effectorPosition.y;
        g_motnTargetPosition.z = target->effectorPosition.z;
        if (poseNode->nodeId == 4)
            MOTN_TransformHeadTarget(&g_motnHeadFrame, &target->effectorPosition, &g_motnTargetPosition);
        if (target->translationKeys) {
            Matrix4x4_preTranslate(bone[0]->bindPosition->x, bone[0]->bindPosition->y, bone[0]->bindPosition->z);
            GetMatrix(&frame);
            local.x = g_motnTargetPosition.x;
            local.y = g_motnTargetPosition.y;
            local.z = g_motnTargetPosition.z;
            WorldToMatrixLocalPoint(&frame, &local);
            MATRIX_CALL(RotateZY)(&local);
        } else {
            MOTN_ApplyNodeTranslationRotation(pose[0]);
        }
        if (poseNode->nodeId == 1)
            MOTN_ApplyUpperBodyTurn();
        else if (poseNode->nodeId == 19)
            MOTN_ApplyHalfUpperBodyTurn();
        Matrix4x4_StoreCurrentPairs(bone[0]->transform);
    } else if (templateNode->flipFlags == 2) {
        bone[0] = templateNode->children[0];
        bone[1] = bone[0]->children[0];
        tip = bone[1]->children[0];
        pose[0] = poseNode->children[0];
        pose[1] = pose[0]->children[0];
        target = pose[1]->children[0];
        if (target->nodeId == 17) {
            if (g_pMotion->worldTargets[4]) {
                g_motnAnkleKnee = &g_motnRightKnee;
                g_motnAnkleReach = target->bindPosition->x + pose[1]->bindPosition->x;
                g_motnAnkleKneeValid = g_motnRightKneeValid;
                MOTN_ApplyAnkleWorldTarget(g_pMotion->worldTargets[4], &target->effectorPosition, &g_pMotion->rightAnkleTargetBlendFrames);
            } else if (g_pMotion->rightAnkleTargetBlendFrames) {
                g_motnAnkleRelease = &g_motnRightAnkle;
                g_motnAnkleReleaseValid = g_motnRightAnkleValid;
                MOTN_ApplyAnkleReleaseTarget(&target->effectorPosition, &g_pMotion->rightAnkleTargetBlendFrames);
            }
        } else if (target->nodeId == 11) {
            if (g_pMotion->worldTargets[3]) {
                g_motnAnkleKnee = &g_motnLeftKnee;
                g_motnAnkleReach = target->bindPosition->x + pose[1]->bindPosition->x;
                g_motnAnkleKneeValid = g_motnLeftKneeValid;
                MOTN_ApplyAnkleWorldTarget(g_pMotion->worldTargets[3], &target->effectorPosition, &g_pMotion->leftAnkleTargetBlendFrames);
            } else if (g_pMotion->leftAnkleTargetBlendFrames) {
                g_motnAnkleRelease = &g_motnLeftAnkle;
                g_motnAnkleReleaseValid = g_motnLeftAnkleValid;
                MOTN_ApplyAnkleReleaseTarget(&target->effectorPosition, &g_pMotion->leftAnkleTargetBlendFrames);
            }
        }
        if (target->translationKeys) {
            Matrix4x4_preTranslate(bone[0]->bindPosition->x, bone[0]->bindPosition->y, bone[0]->bindPosition->z);
            GetMatrix(&frame);
            local.x = target->effectorPosition.x;
            local.y = target->effectorPosition.y;
            local.z = target->effectorPosition.z;
            WorldToMatrixLocalPoint(&frame, &local);
            distance = Vector3_CalcMagnitude(&local);
            MATRIX_CALL(RotateZY)(&local);
            MOTN_CalculateJointSinCos(bone[1]->bindPosition->x, distance, tip->bindPosition->x, bone[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, angle.y);
        } else {
            MOTN_ApplyNodeTranslationRotation(pose[0]);
        }
        Matrix4x4_StoreCurrentPairs(bone[0]->transform);
        if (target->translationKeys) {
            Matrix4x4_preTranslate(bone[1]->bindPosition->x, bone[1]->bindPosition->y, bone[1]->bindPosition->z);
            MOTN_CalculateJointSinCos(bone[1]->bindPosition->x, tip->bindPosition->x, distance, 1 - bone[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, -angle.y);
        } else {
            MOTN_ApplyNodeTranslationRotation(pose[1]);
        }
        Matrix4x4_StoreCurrentPairs(bone[1]->transform);
    }
}

void MOTN_ApplyBlendedHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *source) {
    float amount;
    int32_t child;
    Vector3 position;
    Vector3 *const pos = &position;
    if (source->nodeId == ((uint16_t)(g_pMotion->secondaryNodeId)) && source->nodeId) {
        Matrix4x4 frame;
        MotionNodeRuntime *node;
        source = ((MotionNodeRuntime *)(g_pMotion->sourceNodes));
        if (source->interpolationAmount < 1.1920929e-07f && !MOTN_GetAnimationFlag(g_pMotion->secondaryAnimId)) {
            MOTN_ApplyBoneHierarchyTransform(templateNode, source);
            return;
        }

        GetMatrix(&frame);
        child = 1;
        do {
            node = MOTN_FindBranchNode(kMotionTrackedNodeIds[child], source);
            if (!node)
                continue;
            if (g_pMotion->worldTargets[child]) {
                if (child == 4 || child == 3) {
                    MOTN_TransformSecondaryTarget(&frame, &g_motnSecondaryTargets[child], &node->effectorPosition);
                } else {
                    node->effectorPosition.x = g_pMotion->worldTargets[child]->x;
                    node->effectorPosition.y = g_pMotion->worldTargets[child]->y;
                    node->effectorPosition.z = g_pMotion->worldTargets[child]->z;
                }
            } else {
                MOTN_TransformSecondaryTarget(&frame, &g_motnSecondaryTargets[child], &node->effectorPosition);
            }
            if (node->nodeId == 6)
                MOTN_TransformSecondaryTarget(&frame, &g_motnSecondaryTargets[child], &g_pMotion->previousRootOffsetPosition);
        } while (++child < 10);
    }
    amount = source->interpolationAmount;
    {
    Matrix4x4 blended;
    MotionNodeRuntime *const active = source->pairedSourceNode;
    if (((int8_t)templateNode->u.u.bindFlags) & 1)
        Matrix4x4_Push(nullptr);
    child = 0;

    switch (active->templateParentOrMode) {
    case 6:
        MOTN_BlendPosition(amount, pos, &source->effectorPosition, &active->effectorPosition);
        Matrix4x4_preTranslate(pos->x, pos->y, pos->z);
        GetMatrix(&g_motnRootTranslationFrame);
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        {
            const Vector3i *const euler = g_motnNextEntityEuler;
            if (euler)
                MATRIX_CALL(SetViewMatrixFromEuler)(euler->x, euler->y, euler->z);
        }
        MOTN_RotateEuler(&source->bindEuler);
        GetMatrix(&g_motnBlendStartFrame);
        g_motnPreviousRootFrame = g_motnBlendStartFrame;
        UnitCurrentMatrix();
        {
            const Vector3i *const euler = g_motnEntityEuler;
            if (euler)
                MATRIX_CALL(SetViewMatrixFromEuler)(euler->x, euler->y, euler->z);
        }
        MOTN_RotateEuler(&active->bindEuler);
        GetMatrix(&g_motnBlendEndFrame);
        g_motnCurrentRootFrame = g_motnBlendEndFrame;
        MATRIX_CALL(Pop)(1);
        MATRIX_CALL(Multiply)(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
        g_motnNeedsEntityRotation = 0;
        child = g_pMotion->updateMode != 0;
        break;
    case 0:
    case 1:
        MOTN_BlendNodeTranslationRotation(amount, source, active);
        break;
    case 2:
        if (templateNode->nodeId == 1) {
            MOTN_BlendPosition(amount, pos, &source->children[0]->children[0]->effectorPosition, &active->children[0]->children[0]->effectorPosition);
            LoadMatrix(&g_motnRootTranslationFrame);
            MATRIX_CALL(Multiply)(&g_motnPreviousRootFrame);
            MOTN_ApplyRotationAim(source, pos);
            GetMatrix(&g_motnBlendStartFrame);
            LoadMatrix(&g_motnRootTranslationFrame);
            MATRIX_CALL(Multiply)(&g_motnCurrentRootFrame);
            MOTN_ApplyRotationAim(active, pos);
            GetMatrix(&g_motnBlendEndFrame);
            LoadMatrix(&g_motnRootTranslationFrame);
            MATRIX_CALL(Multiply)(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
            MOTN_ApplyUpperBodyTurn();
        } else if (templateNode->nodeId == 4) {
            MOTN_BlendPosition(amount, pos, &source->effectorPosition, &active->effectorPosition);
            Matrix4x4_preTranslate(pos->x, pos->y, pos->z);
            MOTN_BlendPosition(amount, &g_pMotion->rootOffsetPosition, &g_pMotion->previousRootOffsetPosition, &g_pMotion->rootOffsetPosition);
            if (!g_pMotion->worldTargets[2]) {
                MOTN_BlendPosition(amount, pos, &source->children[0]->children[0]->effectorPosition, &active->children[0]->children[0]->effectorPosition);
            } else {
                pos->x = g_pMotion->worldTargets[2]->x;
                pos->y = g_pMotion->worldTargets[2]->y;
                pos->z = g_pMotion->worldTargets[2]->z;
            }
            MOTN_TransformHeadTarget(&g_motnHeadFrame, pos, pos);
            Matrix4x4_Push(nullptr);
            Matrix4x4_Push(nullptr);
            MOTN_ApplyRotationAim(source, pos);
            GetMatrix(&g_motnBlendStartFrame);
            MATRIX_CALL(Pop)(1);
            njInvertMatrix(nullptr);
            MATRIX_CALL(Multiply)(&g_motnBlendStartFrame);
            GetMatrix(&g_motnBlendStartFrame);
            MATRIX_CALL(Pop)(1);
            Matrix4x4_Push(nullptr);
            Matrix4x4_Push(nullptr);
            MOTN_ApplyRotationAim(active, pos);
            GetMatrix(&g_motnBlendEndFrame);
            MATRIX_CALL(Pop)(1);
            njInvertMatrix(nullptr);
            MATRIX_CALL(Multiply)(&g_motnBlendEndFrame);
            GetMatrix(&g_motnBlendEndFrame);
            MATRIX_CALL(Pop)(1);
            if (g_pMotion->blendScratch[3] == 0.0f) {
                MATRIX_CALL(Multiply)(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
            } else {
                if (MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame))
                    g_motnBlendEndFrame = blended;
                Matrix4x4_Push(nullptr);
                Matrix4x4_Push(nullptr);
                MOTN_ApplyBindRotationAim(active, pos);
                GetMatrix(&g_motnBlendStartFrame);
                MATRIX_CALL(Pop)(1);
                njInvertMatrix(nullptr);
                MATRIX_CALL(Multiply)(&g_motnBlendStartFrame);
                GetMatrix(&g_motnBlendStartFrame);
                MATRIX_CALL(Pop)(1);
                MATRIX_CALL(Multiply)(MOTN_InterpolateMatrices(g_pMotion->blendScratch[3], &blended, &g_motnBlendEndFrame, &g_motnBlendStartFrame) ?
                        &blended :
                        &g_motnBlendStartFrame);
            }
        } else {
            MOTN_SolveBlendedBoneHierarchy(amount, source, active);
            break;
        }
        GetMatrix(templateNode->children[0]->transform);
        break;
    case 3:
        Matrix4x4_LoadCurrentPairs(templateNode->transform);
        break;
    case 4:
        njTranslate(nullptr, templateNode->bindPosition->x, templateNode->bindPosition->y, templateNode->bindPosition->z);
        if (templateNode->flags)
            g_motnNeedsEntityRotation = 1;
        if (templateNode->nodeId == 3 && !(g_pMotion->rootAngleFlags & 0x80U)) {
            MotionNodeRuntime *node;
            GetMatrix(&g_motnHeadFrame);
            node = MOTN_FindNode(11, active);
            MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &node->effectorPosition, &node->effectorPosition);
            node = MOTN_FindNode(17, active);
            MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &node->effectorPosition, &node->effectorPosition);
            node = MOTN_FindNode(11, source);
            MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &node->effectorPosition, &node->effectorPosition);
            node = MOTN_FindNode(17, source);
            MOTN_ConstrainAnkleTarget(&g_motnHeadFrame, &node->effectorPosition, &node->effectorPosition);
        }
        if (templateNode->nodeId == 38 && (g_pMotion->rootAngleFlags & 0x80U))
            GetMatrix(&g_motnHeadFrame);
        break;
    case 5:
        break;
    }
    GetMatrix(templateNode->transform);
    templateNode->u.u.bindFlags |= 2U;
    if (!g_pMotion->updateMode || templateNode->nodeId != 3) {
        for (; child < ((int8_t)(templateNode->childCount)); ++child)
            MOTN_ApplyBlendedHierarchyTransform(templateNode->children[child], source->children[child]);
    }
    if (((int8_t)templateNode->u.u.bindFlags) & 1)
        MATRIX_CALL(Pop)(1);
}
}

#pragma inline(MOTN_TranslateVector)
static void MOTN_TranslateVector(const Vector3 *translation) {
    Matrix4x4_preTranslate(translation->x, translation->y, translation->z);
}

void MOTN_BlendNodeTranslationRotation(float amount, MotionNodeRuntime *source, MotionNodeRuntime *active) {
    float translation[3];
    Matrix4x4 blended;
    MOTN_BlendPosition(amount, ((Vector3 *)(translation)), &source->effectorPosition, &active->effectorPosition);
    Matrix4x4_preTranslate(translation[0], translation[1], translation[2]);
    if (g_motnNeedsEntityRotation) {
        GetTranslation(((Vector3 *)(&translation[0])));
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(translation[0], translation[1], translation[2]);
    }
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    if (g_motnNeedsEntityRotation) {
        const Vector3i *const euler = g_motnNextEntityEuler;
        if (euler)
            MATRIX_CALL(SetViewMatrixFromEuler)(euler->x, euler->y, euler->z);
    }
    MOTN_RotateEuler(&source->bindEuler);
    GetMatrix(&g_motnBlendStartFrame);
    UnitCurrentMatrix();
    if (g_motnNeedsEntityRotation) {
        const Vector3i *const euler = g_motnEntityEuler;
        if (euler)
            MATRIX_CALL(SetViewMatrixFromEuler)(euler->x, euler->y, euler->z);
    }
    MOTN_RotateEuler(&active->bindEuler);
    GetMatrix(&g_motnBlendEndFrame);
    MATRIX_CALL(Pop)(1);

    MATRIX_CALL(Multiply)(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
    g_motnNeedsEntityRotation = 0;
}

void MOTN_SolveBlendedBoneHierarchy(float amount, MotionNodeRuntime *source, MotionNodeRuntime *active) {
    MotionNodeRuntime *sourceNodes[2];
    MotionNodeRuntime *activeNodes[2];
    Vector3 position;
    Vector3 sourceLocal;
    Vector3 activeLocal;
    Matrix4x4 frame;
    Vector2 angle;
    MotionNodeRuntime *sourceTarget;
    MotionNodeRuntime *target;
    float distance;
    distance = 0.0f;
    switch ((int8_t)active->flipFlags) {
    case 1:
        sourceNodes[0] = source->children[0];
        sourceTarget = sourceNodes[0]->children[0];
        activeNodes[0] = active->children[0];
        target = activeNodes[0]->children[0];
        MOTN_BlendNodeTranslationRotation(amount, source, active);
        Matrix4x4_Push(nullptr);

        MOTN_BlendPosition(amount, &position, &sourceTarget->effectorPosition, &target->effectorPosition);
        if (target->translationKeys) {
            Matrix4x4_preTranslate(activeNodes[0]->bindPosition->x, activeNodes[0]->bindPosition->y, activeNodes[0]->bindPosition->z);

            GetMatrix(&frame);
            WorldToMatrixLocalPoint(&frame, &position);
            MATRIX_CALL(RotateZY)(&position);
        } else {
            MOTN_BlendNodeTranslationRotation(amount, sourceNodes[0], activeNodes[0]);
        }
        if (active->nodeId == 19)
            MOTN_ApplyHalfUpperBodyTurn();
        Matrix4x4_StoreCurrentPairs(activeNodes[0]->transform);
        break;
    case 2:
        sourceNodes[0] = source->children[0];
        sourceNodes[1] = sourceNodes[0]->children[0];
        activeNodes[0] = active->children[0];
        activeNodes[1] = activeNodes[0]->children[0];
        sourceTarget = sourceNodes[1]->children[0];
        target = activeNodes[1]->children[0];

        MOTN_BlendPosition(amount, &position, &sourceTarget->effectorPosition, &target->effectorPosition);
        if (sourceTarget->nodeId == 17) {
            if (g_pMotion->worldTargets[4]) {
                g_motnAnkleKnee = &g_motnRightKnee;
                g_motnAnkleReach = sourceNodes[1]->bindPosition->x + sourceTarget->bindPosition->x;
                g_motnAnkleKneeValid = g_motnRightKneeValid;
                MOTN_ApplyAnkleWorldTarget(g_pMotion->worldTargets[4], &position, &g_pMotion->rightAnkleTargetBlendFrames);
            } else if (g_pMotion->rightAnkleTargetBlendFrames) {
                g_motnAnkleRelease = &g_motnRightAnkle;
                g_motnAnkleReleaseValid = g_motnRightAnkleValid;
                MOTN_ApplyAnkleReleaseTarget(&position, &g_pMotion->rightAnkleTargetBlendFrames);
            }
        } else if (sourceTarget->nodeId == 11) {
            if (g_pMotion->worldTargets[3]) {
                g_motnAnkleKnee = &g_motnLeftKnee;
                g_motnAnkleReach = sourceNodes[1]->bindPosition->x + sourceTarget->bindPosition->x;
                g_motnAnkleKneeValid = g_motnLeftKneeValid;
                MOTN_ApplyAnkleWorldTarget(g_pMotion->worldTargets[3], &position, &g_pMotion->leftAnkleTargetBlendFrames);
            } else if (g_pMotion->leftAnkleTargetBlendFrames) {
                g_motnAnkleRelease = &g_motnLeftAnkle;
                g_motnAnkleReleaseValid = g_motnLeftAnkleValid;
                MOTN_ApplyAnkleReleaseTarget(&position, &g_pMotion->leftAnkleTargetBlendFrames);
            }
        }
        activeLocal.x = sourceLocal.x = position.x;
        activeLocal.y = sourceLocal.y = position.y;
        activeLocal.z = sourceLocal.z = position.z;
        Matrix4x4_preTranslate(source->effectorPosition.x, source->effectorPosition.y, source->effectorPosition.z);
        Matrix4x4_Push(nullptr);
        MOTN_RotateEuler(&source->bindEuler);

        GetMatrix(&frame);
        WorldToMatrixLocalPoint(&frame, &sourceLocal);
        UnitCurrentMatrix();
        MOTN_RotateEuler(&source->bindEuler);
        MATRIX_CALL(RotateZY)(&sourceLocal);
        GetMatrix(&g_motnBlendStartFrame);
        MATRIX_CALL(Pop)(1);
        Matrix4x4_Push(nullptr);
        MOTN_RotateEuler(&active->bindEuler);
        GetMatrix(&frame);
        WorldToMatrixLocalPoint(&frame, &activeLocal);
        UnitCurrentMatrix();
        MOTN_RotateEuler(&active->bindEuler);
        MATRIX_CALL(RotateZY)(&activeLocal);
        GetMatrix(&g_motnBlendEndFrame);
        MATRIX_CALL(Pop)(1);

        MATRIX_CALL(Multiply)(MOTN_InterpolateMatrices(amount, &frame, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &frame : &g_motnBlendEndFrame);
        Matrix4x4_Push(nullptr);

        if (target->translationKeys) {
            Matrix4x4_preTranslate(activeNodes[0]->bindPosition->x, activeNodes[0]->bindPosition->y, activeNodes[0]->bindPosition->z);
            GetMatrix(&frame);
            WorldToMatrixLocalPoint(&frame, &position);
            distance = VECTOR3_MAGNITUDE(position);
            MATRIX_CALL(RotateZY)(&position);
            MOTN_CalculateJointSinCos(activeNodes[1]->bindPosition->x, distance, target->bindPosition->x, activeNodes[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, angle.y);
        } else {
            MOTN_BlendNodeTranslationRotation(amount, sourceNodes[0], activeNodes[0]);
        }
        Matrix4x4_StoreCurrentPairs(activeNodes[0]->transform);
        if (target->translationKeys) {
            Matrix4x4_preTranslate(activeNodes[1]->bindPosition->x, activeNodes[1]->bindPosition->y, activeNodes[1]->bindPosition->z);
            MOTN_CalculateJointSinCos(activeNodes[1]->bindPosition->x, target->bindPosition->x, distance, 1 - activeNodes[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, -angle.y);
        } else {
            MOTN_BlendNodeTranslationRotation(amount, sourceNodes[1], activeNodes[1]);
        }
        Matrix4x4_StoreCurrentPairs(activeNodes[1]->transform);
        break;
    default:
        return;
    }
    MATRIX_CALL(Pop)(1);
}
#endif
