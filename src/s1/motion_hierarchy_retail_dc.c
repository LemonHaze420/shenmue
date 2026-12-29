#include "s1/motion_evaluation_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_adjust_dc.h"
#include "s1/motion_cubic_dc.h"
#include <mathf.h>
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

#if defined(SHENMUE_S1_SHC)

#endif

void MOTN_ApplyAnkleWorldTarget(const Vector3 *world, Vector3 *target, int32_t *blendFrames) {
#if defined(SHENMUE_S1_SHC)
    Vector3 delta;
    float *const targetY = &target->y;
    float *const targetZ = &target->z;
#endif
    Vector3 position;
    if (g_currentMotionUpdateMode) {
        *blendFrames = 8;
        target->x = world->x;
#if defined(SHENMUE_S1_SHC)
        *targetY = world->y;
        *targetZ = world->z;
#else
        target->y = world->y;
        target->z = world->z;
#endif
        return;
    }

    if (g_motnAnkleKneeValid) {
#if !defined(SHENMUE_S1_SHC)
        Vector3 delta;
#endif
        float distance;
        delta.x = g_motnAnkleKnee->x - world->x;
        delta.y = g_motnAnkleKnee->y - world->y;
        delta.z = g_motnAnkleKnee->z - world->z;
        distance = Vector3_CalcMagnitude(&delta);
        g_motnAnkleReach *= 0.98999995f;
        if (distance > g_motnAnkleReach) {
            delta.x *= (distance - g_motnAnkleReach) / distance;
            delta.y *= (distance - g_motnAnkleReach) / distance;
            delta.z *= (distance - g_motnAnkleReach) / distance;
            position.x = world->x + delta.x;
            position.y = world->y + delta.y;
            position.z = world->z + delta.z;
        } else {
            position.x = world->x;
            position.y = world->y;
            position.z = world->z;
        }
    } else {
        position.x = world->x;
        position.y = world->y;
        position.z = world->z;
    }
    if (g_pMotion->rootAngleFlags & 0x1000000U) {
        float inverse;
        float amount = ((float)(*blendFrames)) / 8.0f;
        if (amount > 1.0f)
            amount = 1.0f;
        else if (amount < 0.0f)
            amount = 0.0f;
        inverse = 1.0f - amount;
#if defined(SHENMUE_S1_SHC)
        target->x = SHEN_FMA(target->x, inverse, amount * position.x);
        *targetY = SHEN_FMA(inverse, *targetY, amount * position.y);
        *targetZ = SHEN_FMA(inverse, *targetZ, amount * position.z);
    } else {
        target->x = position.x;
        *targetY = position.y;
        *targetZ = position.z;
#else
        target->x = SHEN_FMA(target->x, inverse, amount * position.x);
        target->y = SHEN_FMA(inverse, target->y, amount * position.y);
        target->z = SHEN_FMA(inverse, target->z, amount * position.z);
    } else {
        target->x = position.x;
        target->y = position.y;
        target->z = position.z;
#endif
    }
}

void MOTN_ApplyAnkleReleaseTarget(Vector3 *target, int32_t *blendFrames) {
    Vector3 release;
    float amount;
#if defined(SHENMUE_S1_SHC)
    float *axis;
#else
    float inverse;
#endif
    if (g_currentMotionUpdateMode) {
        *blendFrames = 0;
        return;
    }
    if (!g_motnAnkleReleaseValid)
        return;
    release.x = g_motnAnkleRelease->x;
    release.y = g_motnAnkleRelease->y;
    release.z = g_motnAnkleRelease->z;
    if (!(g_pMotion->rootAngleFlags & 0x1000000U))
        return;
    amount = ((float)(*blendFrames)) / 8.0f;
    if (amount > 1.0f)
        amount = 1.0f;
    else if (amount < 0.0f)
        amount = 0.0f;
#if defined(SHENMUE_S1_SHC)
    target->x = SHEN_FMA(target->x, 1.0f - amount, amount * release.x);
    axis = &target->y;
    *axis = SHEN_FMA(1.0f - amount, *axis, amount * release.y);
    axis = &target->z;
    *axis = SHEN_FMA(1.0f - amount, *axis, amount * release.z);
#else
    inverse = 1.0f - amount;
    target->x = SHEN_FMA(target->x, inverse, amount * release.x);
    target->y = SHEN_FMA(inverse, target->y, amount * release.y);
    target->z = SHEN_FMA(inverse, target->z, amount * release.z);
#endif
}

#if defined(SHENMUE_S1_SHC)
#include "s1/motion_rig_transforms_dc.inc"
#endif

void MOTN_SolveBoneTransform(MotionNodeRuntime *node) {
#if defined(SHENMUE_S1_SHC)
    MotionNodeRuntime *bone[2];
    Matrix4x4 frame;
    float local[3];
    float sine;
    float cosine;
#else
    Vector2 angle;
    MotionNodeRuntime *joint;
    Vector3 local;
    MotionNodeRuntime *bone[2];
    Matrix4x4 frame;
#endif
    MotionNodeRuntime *target;
    float distance;
    bone[0] = node->children[0];
    bone[1] = bone[0]->children[0];
    target = bone[1]->children[0];
    if (target->nodeId == 17) {
        if (g_pMotion->worldTargets[4]) {
            g_motnAnkleKnee = &g_motnRightKnee;
            g_motnAnkleReach = target->bindPosition->x + bone[1]->bindPosition->x;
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
            g_motnAnkleReach = target->bindPosition->x + bone[1]->bindPosition->x;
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
#if defined(SHENMUE_S1_SHC)
        local[0] = target->effectorPosition.x;
        local[1] = target->effectorPosition.y;
        local[2] = target->effectorPosition.z;
        WorldToMatrixLocalPoint(&frame, (Vector3 *)local);
        distance = Vector3_CalcMagnitude((Vector3 *)local);
        Matrix4x4_RotateZY((Vector3 *)local);
        MOTN_CalculateJointSinCos(bone[1]->bindPosition->x, distance, target->bindPosition->x, (int8_t)bone[1]->flipFlags, &sine, &cosine);
        RotateZSinCos(sine, cosine);
#else
        local.x = target->effectorPosition.x;
        local.y = target->effectorPosition.y;
        local.z = target->effectorPosition.z;
        WorldToMatrixLocalPoint(&frame, &local);
        distance = Vector3_CalcMagnitude(&local);
        Matrix4x4_RotateZY(&local);
        joint = bone[1];
        MOTN_CalculateJointSinCos(joint->bindPosition->x, distance, target->bindPosition->x, joint->flipFlags, &angle.x, &angle.y);
        RotateZSinCos(angle.x, angle.y);
#endif
    } else {
        MOTN_TranslateRotateNode(bone[0]);
    }
    Matrix4x4_StoreCurrentPairs(bone[0]->transform);
    if (target->translationKeys) {
        Matrix4x4_preTranslate(bone[1]->bindPosition->x, bone[1]->bindPosition->y, bone[1]->bindPosition->z);
#if defined(SHENMUE_S1_SHC)
        MOTN_CalculateJointSinCos(bone[1]->bindPosition->x, target->bindPosition->x, distance, 1 - (int8_t)bone[1]->flipFlags, &sine, &cosine);
        RotateZSinCos(sine, -cosine);
#else
        joint = bone[1];
        MOTN_CalculateJointSinCos(joint->bindPosition->x, target->bindPosition->x, distance, 1 - joint->flipFlags, &angle.x, &angle.y);
        RotateZSinCos(angle.x, -angle.y);
#endif
    } else {
        MOTN_TranslateRotateNode(bone[1]);
    }
    Matrix4x4_StoreCurrentPairs(bone[1]->transform);
}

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
    const int32_t secondaryNodeId = (uint16_t)g_pMotion->secondaryNodeId;
    if (templateNode->nodeId == secondaryNodeId && secondaryNodeId) {
        if (1.1920929e-07f < ((MotionNodeRuntime *)(g_pMotion->sourceNodes))->interpolationAmount || MOTN_GetAnimationFlag(g_pMotion->secondaryAnimId)) {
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

case 6:
#if defined(SHENMUE_S1_SHC)
        {
            const Vector3 *point = &poseNode->effectorPosition;
            Matrix4x4_preTranslate(point->x, point->y, point->z);
        }
#else
        Matrix4x4_preTranslate(poseNode->effectorPosition.x, poseNode->effectorPosition.y, poseNode->effectorPosition.z);
#endif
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
    }
    Matrix4x4_StoreCurrentPairs(templateNode->transform);
    templateNode->u.u.bindFlags |= 2U;
#if defined(SHENMUE_S1_SHC)
    if (g_pMotion->updateMode && templateNode->nodeId == 3) {
        if (templateNode->u.u.bindFlags & 1U)
            MATRIX_CALL(Pop)(1);
        return;
    }
#else
    if (!g_pMotion->updateMode || templateNode->nodeId != 3)
#endif
    {
        for (; firstChild < ((int8_t)(templateNode->childCount)); ++firstChild)
            MOTN_ApplyBoneHierarchyTransform(templateNode->children[firstChild], poseNode->children[firstChild]);
    }
    if (templateNode->u.u.bindFlags & 1U)
        MATRIX_CALL(Pop)(1);
}

void MOTN_ApplyNodeTranslationRotation(MotionNodeRuntime *node) {
    const Vector3s *euler;
    const Vector3 *const position = &node->effectorPosition;
    Matrix4x4_preTranslate(position->x, position->y, position->z);
    euler = &node->bindEuler;
    MATRIX_CALL(SetViewMatrixFromEuler)(euler->x, euler->y, euler->z);
}

void MOTN_SolveBoneHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *poseNode) {
    MotionNodeRuntime *bone[2];
    MotionNodeRuntime *pose[2];
    Matrix4x4 frame;
#if defined(SHENMUE_S1_SHC)
    Vector3 position;
    register Vector3 *local;
    float sine;
    float cosine;
#else
    Vector3 local;
    Vector2 angle;
#endif
    MotionNodeRuntime *target;
    register MotionNodeRuntime *tip;
#if defined(SHENMUE_S1_SHC)
    register float distance;
#else
    float distance;
#endif
    distance = 0.0f;
#if defined(SHENMUE_S1_SHC)
    switch ((int8_t)templateNode->flipFlags) {
    case 1:
#else
    if (templateNode->flipFlags == 1) {
#endif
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
#if defined(SHENMUE_S1_SHC)
            local = &position;
            local->x = g_motnTargetPosition.x;
            local->y = g_motnTargetPosition.y;
            local->z = g_motnTargetPosition.z;
            WorldToMatrixLocalPoint(&frame, local);
            MATRIX_CALL(RotateZY)(local);
#else
            local.x = g_motnTargetPosition.x;
            local.y = g_motnTargetPosition.y;
            local.z = g_motnTargetPosition.z;
            WorldToMatrixLocalPoint(&frame, &local);
            MATRIX_CALL(RotateZY)(&local);
#endif
        } else {
            MOTN_ApplyNodeTranslationRotation(pose[0]);
        }
        if (poseNode->nodeId == 1)
            MOTN_ApplyUpperBodyTurn();
        else if (poseNode->nodeId == 19)
            MOTN_ApplyHalfUpperBodyTurn();
        Matrix4x4_StoreCurrentPairs(bone[0]->transform);
#if defined(SHENMUE_S1_SHC)
        break;
    case 2:
#else
    } else if (templateNode->flipFlags == 2) {
#endif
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
#if defined(SHENMUE_S1_SHC)
            local = &position;
            local->x = target->effectorPosition.x;
            local->y = target->effectorPosition.y;
            local->z = target->effectorPosition.z;
            WorldToMatrixLocalPoint(&frame, local);
            distance = Vector3_CalcMagnitude(local);
            MATRIX_CALL(RotateZY)(local);
#else
            local.x = target->effectorPosition.x;
            local.y = target->effectorPosition.y;
            local.z = target->effectorPosition.z;
            WorldToMatrixLocalPoint(&frame, &local);
            distance = Vector3_CalcMagnitude(&local);
            MATRIX_CALL(RotateZY)(&local);
#endif
#if defined(SHENMUE_S1_SHC)
            MOTN_CalculateJointSinCos(bone[1]->bindPosition->x, distance, tip->bindPosition->x, (int8_t)bone[1]->flipFlags, &sine, &cosine);
            RotateZSinCos(sine, cosine);
#else
            MOTN_CalculateJointSinCos(bone[1]->bindPosition->x, distance, tip->bindPosition->x, bone[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, angle.y);
#endif
        } else {
            MOTN_ApplyNodeTranslationRotation(pose[0]);
        }
        Matrix4x4_StoreCurrentPairs(bone[0]->transform);
        if (target->translationKeys) {
            Matrix4x4_preTranslate(bone[1]->bindPosition->x, bone[1]->bindPosition->y, bone[1]->bindPosition->z);
#if defined(SHENMUE_S1_SHC)
            MOTN_CalculateJointSinCos(bone[1]->bindPosition->x, tip->bindPosition->x, distance, 1 - (int8_t)bone[1]->flipFlags, &sine, &cosine);
            RotateZSinCos(sine, -cosine);
#else
            MOTN_CalculateJointSinCos(bone[1]->bindPosition->x, tip->bindPosition->x, distance, 1 - bone[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, -angle.y);
#endif
        } else {
            MOTN_ApplyNodeTranslationRotation(pose[1]);
        }
        Matrix4x4_StoreCurrentPairs(bone[1]->transform);
#if defined(SHENMUE_S1_SHC)
        break;
    default:
        return;
#endif
    }
}

#if defined(SHENMUE_S1_SHC)

#define MOTN_STORE_BLEND_FRAME Matrix4x4_StoreCurrent
#define MOTN_STORE_BLEND_TRANSFORM Matrix4x4_StoreCurrentPairs
#define MOTN_TRANSFORM_BLEND_TARGET(matrix, source, destination) do { \
    const Matrix4x4 *targetFrame = (matrix); \
    if (targetFrame) { \
        Matrix4x4_Push(nullptr); \
        LoadMatrix(targetFrame); \
        Matrix4x4_TransformPoint((source), (destination)); \
        MATRIX_CALL(Pop)(1); \
    } else { \
        Matrix4x4_TransformPoint((source), (destination)); \
    } \
} while (0)
#define MOTN_BLEND_POINT (*point)
#else
#define MOTN_STORE_BLEND_FRAME GetMatrix
#define MOTN_STORE_BLEND_TRANSFORM GetMatrix
#define MOTN_TRANSFORM_BLEND_TARGET MOTN_TransformSecondaryTarget
#define MOTN_BLEND_POINT position
#endif

void MOTN_ApplyBlendedHierarchyTransform(MotionNodeRuntime *templateNode, MotionNodeRuntime *source) {
    float amount;
#if defined(SHENMUE_S1_SHC)
    Vector3 position;
    Vector3 *point;
#else
    int32_t child;
    Vector3 position;
#endif
    if (source->nodeId == ((uint16_t)(g_pMotion->secondaryNodeId)) && source->nodeId) {
        Matrix4x4 frame;
#if defined(SHENMUE_S1_SHC)
        int32_t child;
#endif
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
                    MOTN_TRANSFORM_BLEND_TARGET(&frame, &g_motnSecondaryTargets[child], &node->effectorPosition);
                } else {
                    node->effectorPosition.x = g_pMotion->worldTargets[child]->x;
                    node->effectorPosition.y = g_pMotion->worldTargets[child]->y;
                    node->effectorPosition.z = g_pMotion->worldTargets[child]->z;
                }
            } else {
                MOTN_TRANSFORM_BLEND_TARGET(&frame, &g_motnSecondaryTargets[child], &node->effectorPosition);
            }
            if (node->nodeId == 6)
                MOTN_TRANSFORM_BLEND_TARGET(&frame, &g_motnSecondaryTargets[child], &g_pMotion->previousRootOffsetPosition);
        } while (++child < 10);
    }
    amount = source->interpolationAmount;
    {
    Matrix4x4 blended;
#if defined(SHENMUE_S1_SHC)
    int32_t child;
#endif
    MotionNodeRuntime *const active = source->pairedSourceNode;
    if (((int8_t)templateNode->u.u.bindFlags) & 1)
        Matrix4x4_Push(nullptr);
#if defined(SHENMUE_S1_SHC)
    point = &position;
#endif
    child = 0;

    switch (active->templateParentOrMode) {
    case 6:
        MOTN_BlendPosition(amount, &MOTN_BLEND_POINT, &source->effectorPosition, &active->effectorPosition);
        Matrix4x4_preTranslate(MOTN_BLEND_POINT.x, MOTN_BLEND_POINT.y, MOTN_BLEND_POINT.z);
        GetMatrix(&g_motnRootTranslationFrame);
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        {
            const Vector3i *const euler = g_motnNextEntityEuler;
            if (euler)
                MATRIX_CALL(SetViewMatrixFromEuler)(euler->x, euler->y, euler->z);
        }
        MOTN_RotateEuler(&source->bindEuler);
        MOTN_STORE_BLEND_FRAME(&g_motnBlendStartFrame);
        g_motnPreviousRootFrame = g_motnBlendStartFrame;
        UnitCurrentMatrix();
        {
            const Vector3i *const euler = g_motnEntityEuler;
            if (euler)
                MATRIX_CALL(SetViewMatrixFromEuler)(euler->x, euler->y, euler->z);
        }
        MOTN_RotateEuler(&active->bindEuler);
        MOTN_STORE_BLEND_FRAME(&g_motnBlendEndFrame);
        g_motnCurrentRootFrame = g_motnBlendEndFrame;
        MATRIX_CALL(Pop)(1);
        MATRIX_CALL(Multiply)(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
        g_motnNeedsEntityRotation = 0;
#if defined(SHENMUE_S1_SHC)
        if (g_pMotion->updateMode)
            child = 1;
#else
        child = g_pMotion->updateMode != 0;
#endif
        break;
    case 0:
    case 1:
        MOTN_BlendNodeTranslationRotation(amount, source, active);
        break;
    case 2:
        if (templateNode->nodeId == 1) {
            MOTN_BlendPosition(amount, &MOTN_BLEND_POINT, &source->children[0]->children[0]->effectorPosition, &active->children[0]->children[0]->effectorPosition);
            LoadMatrix(&g_motnRootTranslationFrame);
            MATRIX_CALL(Multiply)(&g_motnPreviousRootFrame);
            MOTN_ApplyRotationAim(source, &MOTN_BLEND_POINT);
            GetMatrix(&g_motnBlendStartFrame);
            LoadMatrix(&g_motnRootTranslationFrame);
            MATRIX_CALL(Multiply)(&g_motnCurrentRootFrame);
            MOTN_ApplyRotationAim(active, &MOTN_BLEND_POINT);
            GetMatrix(&g_motnBlendEndFrame);
            LoadMatrix(&g_motnRootTranslationFrame);
            MATRIX_CALL(Multiply)(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
            MOTN_ApplyUpperBodyTurn();
        } else if (templateNode->nodeId == 4) {
            MOTN_BlendPosition(amount, &MOTN_BLEND_POINT, &source->effectorPosition, &active->effectorPosition);
            Matrix4x4_preTranslate(MOTN_BLEND_POINT.x, MOTN_BLEND_POINT.y, MOTN_BLEND_POINT.z);
            MOTN_BlendPosition(amount, &g_pMotion->rootOffsetPosition, &g_pMotion->previousRootOffsetPosition, &g_pMotion->rootOffsetPosition);
            if (!g_pMotion->worldTargets[2]) {
                MOTN_BlendPosition(amount, &MOTN_BLEND_POINT, &source->children[0]->children[0]->effectorPosition, &active->children[0]->children[0]->effectorPosition);
            } else {
                MOTN_BLEND_POINT.x = g_pMotion->worldTargets[2]->x;
                MOTN_BLEND_POINT.y = g_pMotion->worldTargets[2]->y;
                MOTN_BLEND_POINT.z = g_pMotion->worldTargets[2]->z;
            }
            MOTN_TransformHeadTarget(&g_motnHeadFrame, &MOTN_BLEND_POINT, &MOTN_BLEND_POINT);
            Matrix4x4_Push(nullptr);
            Matrix4x4_Push(nullptr);
            MOTN_ApplyRotationAim(source, &MOTN_BLEND_POINT);
            GetMatrix(&g_motnBlendStartFrame);
            MATRIX_CALL(Pop)(1);
            Matrix4x4_Invert(nullptr);
            MATRIX_CALL(Multiply)(&g_motnBlendStartFrame);
            GetMatrix(&g_motnBlendStartFrame);
            MATRIX_CALL(Pop)(1);
            Matrix4x4_Push(nullptr);
            Matrix4x4_Push(nullptr);
            MOTN_ApplyRotationAim(active, &MOTN_BLEND_POINT);
            GetMatrix(&g_motnBlendEndFrame);
            MATRIX_CALL(Pop)(1);
            Matrix4x4_Invert(nullptr);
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
                MOTN_ApplyBindRotationAim(active, &MOTN_BLEND_POINT);
                GetMatrix(&g_motnBlendStartFrame);
                MATRIX_CALL(Pop)(1);
                Matrix4x4_Invert(nullptr);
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
        MOTN_STORE_BLEND_TRANSFORM(templateNode->children[0]->transform);
        break;
    case 3:
        Matrix4x4_LoadCurrentPairs(templateNode->transform);
        break;
    case 4:
#if defined(SHENMUE_S1_SHC)
        Matrix4x4_preTranslate(templateNode->bindPosition->x, templateNode->bindPosition->y, templateNode->bindPosition->z);
#else
        njTranslate(nullptr, templateNode->bindPosition->x, templateNode->bindPosition->y, templateNode->bindPosition->z);
#endif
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
    MOTN_STORE_BLEND_TRANSFORM(templateNode->transform);
    templateNode->u.u.bindFlags |= 2U;
#if defined(SHENMUE_S1_SHC)
    if (g_pMotion->updateMode && templateNode->nodeId == 3) {
        if (templateNode->u.u.bindFlags & 1U)
            MATRIX_CALL(Pop)(1);
        return;
    }
#else
    if (!g_pMotion->updateMode || templateNode->nodeId != 3)
#endif
    {
        for (; child < ((int8_t)(templateNode->childCount)); ++child)
            MOTN_ApplyBlendedHierarchyTransform(templateNode->children[child], source->children[child]);
    }
    if (((int8_t)templateNode->u.u.bindFlags) & 1)
        MATRIX_CALL(Pop)(1);
}
}

#undef MOTN_STORE_BLEND_FRAME
#undef MOTN_STORE_BLEND_TRANSFORM
#undef MOTN_TRANSFORM_BLEND_TARGET
#undef MOTN_BLEND_POINT

#pragma inline(MOTN_TranslateVector)
static void MOTN_TranslateVector(const Vector3 *translation) {
    Matrix4x4_preTranslate(translation->x, translation->y, translation->z);
}

#if defined(SHENMUE_S1_SHC)
void MOTN_BlendNodeTranslationRotation(float amount, MotionNodeRuntime *source, MotionNodeRuntime *active) {
#else
void MOTN_BlendNodeTranslationRotation(register float amount, MotionNodeRuntime *source, MotionNodeRuntime *active) {
#endif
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
        register const Vector3i *const euler = g_motnNextEntityEuler;
        if (euler)
            MATRIX_CALL(SetViewMatrixFromEuler)(euler->x, euler->y, euler->z);
    }
    MOTN_RotateEuler(&source->bindEuler);
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_StoreCurrent(&g_motnBlendStartFrame);
#else
    GetMatrix(&g_motnBlendStartFrame);
#endif
    UnitCurrentMatrix();
    if (g_motnNeedsEntityRotation) {
        register const Vector3i *const euler = g_motnEntityEuler;
        if (euler)
            MATRIX_CALL(SetViewMatrixFromEuler)(euler->x, euler->y, euler->z);
    }
    MOTN_RotateEuler(&active->bindEuler);
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_StoreCurrent(&g_motnBlendEndFrame);
#else
    GetMatrix(&g_motnBlendEndFrame);
#endif
    MATRIX_CALL(Pop)(1);

    MATRIX_CALL(Multiply)(MOTN_InterpolateMatrices(amount, &blended, &g_motnBlendStartFrame, &g_motnBlendEndFrame) ? &blended : &g_motnBlendEndFrame);
    g_motnNeedsEntityRotation = 0;
}

#if defined(SHENMUE_S1_SHC)
#define BLEND_POINT(v) ((Vector3 *)(v))
#else
#define BLEND_POINT(v) (&(v))
#endif

void MOTN_SolveBlendedBoneHierarchy(float amount, MotionNodeRuntime *source, MotionNodeRuntime *active) {
    MotionNodeRuntime *sourceNodes[2];
    MotionNodeRuntime *activeNodes[2];
#if defined(SHENMUE_S1_SHC)
    float position[3];
    float sourceLocal[3];
    float activeLocal[3];
    const MotionNodeRuntime *sourceRoot;
    Vector3 *activePosition;
#else
    Vector3 position;
    Vector3 sourceLocal;
    Vector3 activeLocal;
#endif
    Matrix4x4 frame;
#if defined(SHENMUE_S1_SHC)
    float sine;
    float cosine;
#else
    Vector2 angle;
#endif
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

        MOTN_BlendPosition(amount, BLEND_POINT(position), &sourceTarget->effectorPosition, &target->effectorPosition);
        if (target->translationKeys) {
            Matrix4x4_preTranslate(activeNodes[0]->bindPosition->x, activeNodes[0]->bindPosition->y, activeNodes[0]->bindPosition->z);

            GetMatrix(&frame);
            WorldToMatrixLocalPoint(&frame, BLEND_POINT(position));
            MATRIX_CALL(RotateZY)(BLEND_POINT(position));
        } else {
            MOTN_BlendNodeTranslationRotation(amount, sourceNodes[0], activeNodes[0]);
        }
        if (active->nodeId == 19)
            MOTN_ApplyHalfUpperBodyTurn();
        Matrix4x4_StoreCurrentPairs(activeNodes[0]->transform);
        MATRIX_CALL(Pop)(1);
        break;
    case 2:
        sourceNodes[0] = source->children[0];
        sourceNodes[1] = sourceNodes[0]->children[0];
#if defined(SHENMUE_S1_SHC)
        sourceTarget = sourceNodes[1]->children[0];
        activeNodes[0] = active->children[0];
        activeNodes[1] = activeNodes[0]->children[0];
#else
        activeNodes[0] = active->children[0];
        activeNodes[1] = activeNodes[0]->children[0];
        sourceTarget = sourceNodes[1]->children[0];
#endif
        target = activeNodes[1]->children[0];

        MOTN_BlendPosition(amount, BLEND_POINT(position), &sourceTarget->effectorPosition, &target->effectorPosition);
        if (sourceTarget->nodeId == 17) {
            if (g_pMotion->worldTargets[4]) {
                g_motnAnkleKnee = &g_motnRightKnee;
                g_motnAnkleReach = sourceNodes[1]->bindPosition->x + sourceTarget->bindPosition->x;
                g_motnAnkleKneeValid = g_motnRightKneeValid;
                MOTN_ApplyAnkleWorldTarget(g_pMotion->worldTargets[4], BLEND_POINT(position), &g_pMotion->rightAnkleTargetBlendFrames);
            } else if (g_pMotion->rightAnkleTargetBlendFrames) {
                g_motnAnkleRelease = &g_motnRightAnkle;
                g_motnAnkleReleaseValid = g_motnRightAnkleValid;
                MOTN_ApplyAnkleReleaseTarget(BLEND_POINT(position), &g_pMotion->rightAnkleTargetBlendFrames);
            }
        } else if (sourceTarget->nodeId == 11) {
            if (g_pMotion->worldTargets[3]) {
                g_motnAnkleKnee = &g_motnLeftKnee;
                g_motnAnkleReach = sourceNodes[1]->bindPosition->x + sourceTarget->bindPosition->x;
                g_motnAnkleKneeValid = g_motnLeftKneeValid;
                MOTN_ApplyAnkleWorldTarget(g_pMotion->worldTargets[3], BLEND_POINT(position), &g_pMotion->leftAnkleTargetBlendFrames);
            } else if (g_pMotion->leftAnkleTargetBlendFrames) {
                g_motnAnkleRelease = &g_motnLeftAnkle;
                g_motnAnkleReleaseValid = g_motnLeftAnkleValid;
                MOTN_ApplyAnkleReleaseTarget(BLEND_POINT(position), &g_pMotion->leftAnkleTargetBlendFrames);
            }
        }
#if defined(SHENMUE_S1_SHC)
        {
            float *const activePoint = activeLocal;
            activePoint[0] = sourceLocal[0] = position[0];
            activePoint[1] = sourceLocal[1] = position[1];
            activePoint[2] = sourceLocal[2] = position[2];
        }
#else
        activeLocal.x = sourceLocal.x = position.x;
        activeLocal.y = sourceLocal.y = position.y;
        activeLocal.z = sourceLocal.z = position.z;
#endif
#if defined(SHENMUE_S1_SHC)
        sourceRoot = source;
        MOTN_TranslateVector(&sourceRoot->effectorPosition);
#else
        MOTN_TranslateVector(&source->effectorPosition);
#endif
        Matrix4x4_Push(nullptr);
        MOTN_RotateEuler(&source->bindEuler);

        GetMatrix(&frame);
        WorldToMatrixLocalPoint(&frame, BLEND_POINT(sourceLocal));
        UnitCurrentMatrix();
        MOTN_RotateEuler(&source->bindEuler);
        MATRIX_CALL(RotateZY)(BLEND_POINT(sourceLocal));
        GetMatrix(&g_motnBlendStartFrame);
        MATRIX_CALL(Pop)(1);
        Matrix4x4_Push(nullptr);
#if defined(SHENMUE_S1_SHC)
        MOTN_RotateEuler(&active->bindEuler);
        GetMatrix(&frame);
        activePosition = BLEND_POINT(activeLocal);
        WorldToMatrixLocalPoint(&frame, activePosition);
#else
        Matrix4x4_SetViewMatrixFromEuler(active->bindEuler.x, active->bindEuler.y, active->bindEuler.z);
        GetMatrix(&frame);
        WorldToMatrixLocalPoint(&frame, BLEND_POINT(activeLocal));
#endif
        UnitCurrentMatrix();
        MOTN_RotateEuler(&active->bindEuler);
#if defined(SHENMUE_S1_SHC)
        MATRIX_CALL(RotateZY)(activePosition);
#else
        MATRIX_CALL(RotateZY)(BLEND_POINT(activeLocal));
#endif
        GetMatrix(&g_motnBlendEndFrame);
        MATRIX_CALL(Pop)(1);

        if (MOTN_InterpolateMatrices(amount, &frame, &g_motnBlendStartFrame, &g_motnBlendEndFrame))
            MATRIX_CALL(Multiply)(&frame);
        else
            MATRIX_CALL(Multiply)(&g_motnBlendEndFrame);
        Matrix4x4_Push(nullptr);

        if (target->translationKeys) {
            Matrix4x4_preTranslate(activeNodes[0]->bindPosition->x, activeNodes[0]->bindPosition->y, activeNodes[0]->bindPosition->z);
            GetMatrix(&frame);
            WorldToMatrixLocalPoint(&frame, BLEND_POINT(position));
            distance = Vector3_CalcMagnitude(BLEND_POINT(position));
            MATRIX_CALL(RotateZY)(BLEND_POINT(position));
#if defined(SHENMUE_S1_SHC)
            MOTN_CalculateJointSinCos(activeNodes[1]->bindPosition->x, distance, target->bindPosition->x, (int8_t)activeNodes[1]->flipFlags, &sine, &cosine);
            RotateZSinCos(sine, cosine);
#else
            MOTN_CalculateJointSinCos(activeNodes[1]->bindPosition->x, distance, target->bindPosition->x, activeNodes[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, angle.y);
#endif
        } else {
            MOTN_BlendNodeTranslationRotation(amount, sourceNodes[0], activeNodes[0]);
        }
        Matrix4x4_StoreCurrentPairs(activeNodes[0]->transform);
        if (target->translationKeys) {
            Matrix4x4_preTranslate(activeNodes[1]->bindPosition->x, activeNodes[1]->bindPosition->y, activeNodes[1]->bindPosition->z);
#if defined(SHENMUE_S1_SHC)
            MOTN_CalculateJointSinCos(activeNodes[1]->bindPosition->x, target->bindPosition->x, distance,
                                       1 - (int8_t)activeNodes[1]->flipFlags, &sine, &cosine);
            RotateZSinCos(sine, -cosine);
#else
            MOTN_CalculateJointSinCos(activeNodes[1]->bindPosition->x, target->bindPosition->x, distance, 1 - activeNodes[1]->flipFlags, &angle.x, &angle.y);
            RotateZSinCos(angle.x, -angle.y);
#endif
        } else {
            MOTN_BlendNodeTranslationRotation(amount, sourceNodes[1], activeNodes[1]);
        }
        Matrix4x4_StoreCurrentPairs(activeNodes[1]->transform);
        MATRIX_CALL(Pop)(1);
        break;
    default:
        return;
    }
}

#undef BLEND_POINT

#if defined(SHENMUE_S1_SHC)
#include "s1/motion_rig_aim_dc.inc"
#endif

#if defined(SHENMUE_S1_SHC)
extern void njRotate(Matrix4x4 *matrix, Vector3 *axis, int32_t angle);
#undef fabsf
extern float fabsf(float);

int32_t MOTN_BlendRotateByAngle(Matrix4x4 *output, float amount, const Matrix4x4 *source, const Matrix4x4 *active) {
    Vector3 direction;
    Vector3 normal;
    Vector3 up;
    Vector3 cross;
    Vector3 axis;
    Matrix4x4 rotation;
    float length;
    Vector2 turn;
    register float inverse;
    int32_t angle;

    axis.x = source->rows[1].x * active->rows[2].x - source->rows[2].x * active->rows[1].x;
    axis.y = source->rows[2].x * active->rows[0].x - source->rows[0].x * active->rows[2].x;
    axis.z = source->rows[0].x * active->rows[1].x - source->rows[1].x * active->rows[0].x;
    turn.y = Vector3_CalcMagnitude(&axis);
    turn.x = (source->rows[0].x * active->rows[0].x + active->rows[1].x * source->rows[1].x) + source->rows[2].x * active->rows[2].x;
    inverse = 1.0f - amount;
    if (__builtin_fabsf(turn.y) > 1.1920929e-07f) {
        angle = (int32_t)ArcTan2Fixed(turn.y, turn.x);
        angle = (int32_t)((float)angle * amount);
    } else if (turn.x > 0.0f) {
        output->rows[0].x = direction.x = source->rows[0].x;
        output->rows[1].x = direction.y = source->rows[1].x;
        output->rows[2].x = direction.z = source->rows[2].x;
        goto orthogonalize;
    } else {
        angle = (int32_t)(amount * 32768.0f);
        axis.x = SHEN_FMA(inverse, source->rows[0].y, amount * active->rows[0].y);
        axis.y = SHEN_FMA(inverse, source->rows[1].y, amount * active->rows[1].y);
        axis.z = SHEN_FMA(inverse, source->rows[2].y, amount * active->rows[2].y);
    }
    length = Vector3_CalcMagnitude(&axis);
    if (length < 1.1920929e-07f)
        return 0;
    axis.x /= length;
    axis.y /= length;
    axis.z /= length;

    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    njRotate(nullptr, &axis, angle);
    axis.x = source->rows[0].x;
    axis.y = source->rows[1].x;
    axis.z = source->rows[2].x;
    GetMatrix(&rotation);
    MOTN_TransformSecondaryTarget(&rotation, &axis, &direction);
    Matrix4x4_Pop(1);
    length = Vector3_CalcMagnitude(&direction);
    if (length < 1.1920929e-07f)
        return 0;
    output->rows[0].x = direction.x / length;
    output->rows[1].x = direction.y / length;
    output->rows[2].x = direction.z / length;

orthogonalize:
    up.x = SHEN_FMA(inverse, source->rows[0].y, amount * active->rows[0].y);
    up.y = SHEN_FMA(inverse, source->rows[1].y, amount * active->rows[1].y);
    up.z = SHEN_FMA(inverse, source->rows[2].y, amount * active->rows[2].y);
    cross.x = direction.y * up.z - direction.z * up.y;
    cross.y = direction.z * up.x - direction.x * up.z;
    cross.z = direction.x * up.y - direction.y * up.x;
    normal.x = cross.y * direction.z - cross.z * direction.y;
    normal.y = cross.z * direction.x - cross.x * direction.z;
    normal.z = cross.x * direction.y - cross.y * direction.x;
    length = Vector3_CalcMagnitude(&normal);
    if (!(SHEN_FABS(length) > 1.1920929e-07f))
        return 0;
    output->rows[0].y = normal.x / length;
    output->rows[1].y = normal.y / length;
    output->rows[2].y = normal.z / length;
    length = Vector3_CalcMagnitude(&cross);
    if (!(SHEN_FABS(length) > 1.1920929e-07f))
        return 0;
    output->rows[0].z = cross.x / length;
    output->rows[1].z = cross.y / length;
    output->rows[2].z = cross.z / length;
    output->rows[0].w = output->rows[1].w = output->rows[2].w = 0.0f;
    output->rows[3].x = output->rows[3].y = output->rows[3].z = 0.0f;
    output->rows[3].w = 1.0f;
    return 1;
}
#endif

int32_t MOTN_InterpolateTurnMatrices(float amount, Matrix4x4 *output, const Matrix4x4 *source, const Matrix4x4 *active) {
    Vector3 start;
    Vector3 end;
    Vector3 cross;
    Matrix4x4 unturned;
    float magnitude;
    float cosine;
    int32_t angle;
    float length;
    start.x = source->rows[0].x;
    start.y = 0.0f;
    start.z = source->rows[2].x;
    length = Vector3_CalcMagnitude(&start);
    if (length < 1.1920929e-07f)
        return 0;
    start.x /= length;
    start.z /= length;
    end.x = active->rows[0].x;
    end.y = 0.0f;
    end.z = active->rows[2].x;
    length = Vector3_CalcMagnitude(&end);
    if (length < 1.1920929e-07f)
        return 0;
    end.x /= length;
    end.z /= length;
    cross.x = 0.0f;
    cross.y = start.z * end.x - start.x * end.z;
    cross.z = 0.0f;
    magnitude = __builtin_fabsf(cross.y);
    cosine = SHEN_FMA(end.x, start.x, start.z * end.z);

    if (__builtin_fabsf(magnitude) > 1.1920929e-07f) {
        angle = Shenmue_Atan2Fixed(magnitude, cosine);
    } else if (cosine > 0.0f) {
        angle = 0;
    } else {
        angle = 0x8000;
        cross.y = 1.0f;
    }
    if (!g_motnNeedsEntityRotation) {
        g_motnCubicAngleDifference = angle;
        g_motnCubicAngleSine = cross.y;
    }
    if (angle > 0x4000 && source->rows[1].y * active->rows[1].y < 0.0f)
        angle -= 0x8000;
    if (g_motnNeedsEntityRotation && g_motnCubicAngleDifference > 0x5000 && g_motnCubicAngleSine * cross.y < 0.0f)
        angle += -0x10000;
    if (cross.y < 0.0f)
        angle = -angle;
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_SetViewMatrixFromEuler(0, -angle, 0);
    Matrix4x4_Multiply(source);

    GetMatrix(&unturned);
#if defined(SHENMUE_S1_SHC)
    MOTN_BlendRotateByAngle(output, amount, &unturned, active);
#else
    MOTN_InterpolateMatrices(amount, output, &unturned, active);
#endif
    UnitCurrentMatrix();
    Matrix4x4_SetViewMatrixFromEuler(0, ((int32_t)((1.0f - amount) * ((float)(angle)))), 0);
    Matrix4x4_Multiply(output);
    GetMatrix(output);
    Matrix4x4_Pop(1);
    return 1;
}

#endif
