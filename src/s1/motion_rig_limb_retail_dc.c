#include "shenmue_dc.h"
#include "s1/motion_rig_pose_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_update_dc.h"
#include <mathf.h>

const Vector3 *g_motnAnkleKnee = nullptr;
const Vector3 *g_motnAnkleRelease = nullptr;
float g_motnAnkleReach = 0.0f;
int32_t g_motnAnkleKneeValid = 0;
int32_t g_motnAnkleReleaseValid = 0;

void MOTN_ApplyAnkleWorldTarget(const Vector3 *world, Vector3 *target, int32_t *blendFrames) {
    Vector3 position;
    if (g_currentMotionUpdateMode) {
        *blendFrames = 8;
        target->x = world->x;
        target->y = world->y;
        target->z = world->z;
        return;
    }

    if (g_motnAnkleKneeValid) {
        Vector3 delta;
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
        target->x = SHEN_FMA(target->x, inverse, amount * position.x);
        target->y = SHEN_FMA(inverse, target->y, amount * position.y);
        target->z = SHEN_FMA(inverse, target->z, amount * position.z);
    } else {
        target->x = position.x;
        target->y = position.y;
        target->z = position.z;
    }
}

void MOTN_ApplyAnkleReleaseTarget(Vector3 *target, int32_t *blendFrames) {
    Vector3 release;
    float amount;
    float inverse;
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
    inverse = 1.0f - amount;
    target->x = SHEN_FMA(target->x, inverse, amount * release.x);
    target->y = SHEN_FMA(inverse, target->y, amount * release.y);
    target->z = SHEN_FMA(inverse, target->z, amount * release.z);
}

void MOTN_SolveBoneTransform(MotionNodeRuntime *node) {
    Vector2 angle;
    MotionNodeRuntime *joint;
    Vector3 local;
    Matrix4x4 frame;
    MotionNodeRuntime *bone[2];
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
        local.x = target->effectorPosition.x;
        local.y = target->effectorPosition.y;
        local.z = target->effectorPosition.z;
        WorldToMatrixLocalPoint(&frame, &local);
        distance = Vector3_CalcMagnitude(&local);
        Matrix4x4_RotateZY(&local);
        joint = bone[1];
        MOTN_CalculateJointSinCos(joint->bindPosition->x, distance, target->bindPosition->x, joint->flipFlags, &angle.x, &angle.y);
        RotateZSinCos(angle.x, angle.y);
    } else {
        MOTN_TranslateRotateNode(bone[0]);
    }
    Matrix4x4_StoreCurrentPairs(bone[0]->transform);
    if (target->translationKeys) {
        Matrix4x4_preTranslate(bone[1]->bindPosition->x, bone[1]->bindPosition->y, bone[1]->bindPosition->z);
        joint = bone[1];
        MOTN_CalculateJointSinCos(joint->bindPosition->x, target->bindPosition->x, distance, 1 - joint->flipFlags, &angle.x, &angle.y);
        RotateZSinCos(angle.x, -angle.y);
    } else {
        MOTN_TranslateRotateNode(bone[1]);
    }
    Matrix4x4_StoreCurrentPairs(bone[1]->transform);
}

#endif
