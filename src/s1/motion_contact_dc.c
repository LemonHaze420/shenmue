#include "shenmue_dc.h"
#include "s1/motion_contact_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_evaluation_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_primary_dc.h"
#include "s1/motion_update_dc.h"
#include <mathf.h>

float g_motnContactRadiusBias;
MotionNodeRuntime *g_motnRightAnkleNode;
MotionNodeRuntime *g_motnLeftAnkleNode;
MotionNodeRuntime *g_motnRightAnkleSourceNode;
MotionNodeRuntime *g_motnLeftAnkleSourceNode;
Vector3 g_motnRightAnkleSampled;
Vector3 g_motnLeftAnkleSampled;
Vector3 g_motnRightAnkleSourceSampled;
Vector3 g_motnLeftAnkleSourceSampled;

void MOTN_ApplyArmAimOffsetWithDamping(
    float radiusBias, MotionNodeRuntime *ankle, SHEN_CONST ClothCollisionSphere *sphere, Vector3 *current, Vector3 *damping, int32_t changed) {
    float distance;
    float reach;
    float scale;
    Vector3 push;
    Vector3 delta = {0};
    delta.x = ankle->effectorPosition.x - sphere->position.x;
    delta.y = ankle->effectorPosition.y - sphere->position.y;
    delta.z = ankle->effectorPosition.z - sphere->position.z;
    distance = Vector3_CalcMagnitude(&delta);
    reach = radiusBias + sphere->radius;

    if (distance < 1.1920929e-07f)
        scale = 0.0f;
    else if (distance < reach / 2.0f)
        scale = (reach - distance) / distance;
    else
        scale = (reach * reach) / ((distance * distance) * 4.0f);
    {
    push.x = delta.x * scale;
    push.y = delta.y * scale;
    push.z = delta.z * scale;
}
    if (changed) {
        damping->x += current->x - push.x;
        damping->y += current->y - push.y;
        damping->z += current->z - push.z;
    }
    damping->x *= 0.9f;
    damping->y *= 0.9f;
    damping->z *= 0.9f;
    ankle->effectorPosition.x += push.x + damping->x;
    ankle->effectorPosition.y += push.y + damping->y;
    ankle->effectorPosition.z += push.z + damping->z;
    *current = push;
}

void MOTN_ProjectToMaxDistance(float maximum, MotionNodeRuntime *ankle, MotionNodeRuntime *thigh) {
    float distance;
    Vector3 delta;
    delta.x = thigh->transform->rows[3].x - ankle->effectorPosition.x;
    delta.y = thigh->transform->rows[3].y - ankle->effectorPosition.y;
    delta.z = thigh->transform->rows[3].z - ankle->effectorPosition.z;
    distance = Vector3_CalcMagnitude(&delta);
    if (distance > maximum && distance > 1.1920929e-07f) {
        const float scale = (distance - maximum) / distance;
        ankle->effectorPosition.x += delta.x * scale;
        ankle->effectorPosition.y += delta.y * scale;
        ankle->effectorPosition.z += delta.z * scale;
    }
}

void MOTN_ApplyArmTargetsAndLengthClamp(MotionNodeRuntime *source, MotionNodeRuntime *active) {
    float rightLength;
    float leftLength;
    float rightBest;
    float leftBest;
    int32_t rightIndex;
    int32_t leftIndex;
    int32_t index;
    MotionInformationPrefix *motion = g_pMotion;
    if (g_motionPreviousUpdateMode != 0 || g_motnIsRyo == 1 || motion->updateMode || !(motion->motionStateFlags & 0x800U) || !motion->clothModelWork)
        return;
    {
ClothModelWork *const cloth = ((ClothModelWork *)(motion->clothModelWork));
    if (!cloth->spheres)
        return;
    {
MotionNodeRuntime *const rightThigh = MOTN_FindNode(14, active);
    if (!rightThigh)
        return;
    {
MotionNodeRuntime *const leftThigh = MOTN_FindNode(8, active);
    if (!leftThigh)
        return;
    g_motnRightAnkleNode = MOTN_FindNode(17, rightThigh);
    if (!g_motnRightAnkleNode)
        return;
    g_motnLeftAnkleNode = MOTN_FindNode(11, leftThigh);
    if (!g_motnLeftAnkleNode)
        return;
    g_motnRightAnkleSampled = g_motnRightAnkleNode->effectorPosition;
    g_motnLeftAnkleSampled = g_motnLeftAnkleNode->effectorPosition;
    if (source) {
        g_motnRightAnkleSourceNode = MOTN_FindNode(17, source);
        if (!g_motnRightAnkleSourceNode)
            return;
        g_motnLeftAnkleSourceNode = MOTN_FindNode(11, source);
        if (!g_motnLeftAnkleSourceNode)
            return;
        if (g_motionRestartedDuringBlend) {
            g_motnRightAnkleSourceNode->effectorPosition = motion->cachedAnklePosition[1];
            g_motnLeftAnkleSourceNode->effectorPosition = motion->cachedAnklePosition[0];
        }
        g_motnRightAnkleSourceSampled = g_motnRightAnkleSourceNode->effectorPosition;
        g_motnLeftAnkleSourceSampled = g_motnLeftAnkleSourceNode->effectorPosition;
        MOTN_BlendPosition(g_motnRightAnkleSourceNode->interpolationAmount, &g_motnRightAnkleNode->effectorPosition,
            &g_motnRightAnkleSourceNode->effectorPosition, &g_motnRightAnkleNode->effectorPosition);
        MOTN_BlendPosition(g_motnLeftAnkleSourceNode->interpolationAmount, &g_motnLeftAnkleNode->effectorPosition, &g_motnLeftAnkleSourceNode->effectorPosition,
            &g_motnLeftAnkleNode->effectorPosition);
    }
    motion->cachedAnklePosition[1] = g_motnRightAnkleNode->effectorPosition;
    motion->cachedAnklePosition[0] = g_motnLeftAnkleNode->effectorPosition;
    {
Vector3 delta = {0};
    delta.x = rightThigh->transform->rows[3].x - g_motnRightAnkleNode->effectorPosition.x;
    delta.y = rightThigh->transform->rows[3].y - g_motnRightAnkleNode->effectorPosition.y;
    delta.z = rightThigh->transform->rows[3].z - g_motnRightAnkleNode->effectorPosition.z;
    rightLength = Vector3_CalcMagnitude(&delta);
    {
    delta.x = leftThigh->transform->rows[3].x - g_motnLeftAnkleNode->effectorPosition.x;
    delta.y = leftThigh->transform->rows[3].y - g_motnLeftAnkleNode->effectorPosition.y;
    delta.z = leftThigh->transform->rows[3].z - g_motnLeftAnkleNode->effectorPosition.z;
}
    leftLength = Vector3_CalcMagnitude(&delta);
    rightBest = 10000.0f;
    leftBest = 10000.0f;

    g_motnContactRadiusBias = motion->contactTargetRadiusBias;
    for (index = 0; index < cloth->sphereCount; ++index) {
        float deltaAxis;
        float distance;
        const ClothCollisionSphere *sphere = &(cloth->spheres[index]);
        if (sphere->node >= 7 && sphere->node <= 18)
            continue;
        deltaAxis = g_motnRightAnkleNode->effectorPosition.y - sphere->position.y;
        distance = deltaAxis * deltaAxis;
        if (distance < rightBest) {
            deltaAxis = g_motnRightAnkleNode->effectorPosition.x - sphere->position.x;
            distance = SHEN_FMA(deltaAxis, deltaAxis, distance);
            if (distance < rightBest) {
                deltaAxis = g_motnRightAnkleNode->effectorPosition.z - sphere->position.z;
                distance = SHEN_FMA(deltaAxis, deltaAxis, distance);
                if (distance < rightBest) {
                    rightBest = distance;
                    rightIndex = index;
                }
            }
        }
        deltaAxis = g_motnLeftAnkleNode->effectorPosition.y - sphere->position.y;
        distance = deltaAxis * deltaAxis;
        if (distance < leftBest) {
            deltaAxis = g_motnLeftAnkleNode->effectorPosition.x - sphere->position.x;
            distance = SHEN_FMA(deltaAxis, deltaAxis, distance);
            if (distance < leftBest) {
                deltaAxis = g_motnLeftAnkleNode->effectorPosition.z - sphere->position.z;
                distance = SHEN_FMA(deltaAxis, deltaAxis, distance);
                if (distance < leftBest) {
                    leftBest = distance;
                    leftIndex = index;
                }
            }
        }
    }
    MOTN_ApplyArmAimOffsetWithDamping(g_motnContactRadiusBias, g_motnRightAnkleNode, &cloth->spheres[rightIndex], &motion->footTargetCurrent[1],
        &motion->footTargetDamping[1], rightIndex != motion->previousFootContactTargetIndex[1] && motion->previousFootContactTargetIndex[1] != -1);
    motion->previousFootContactTargetIndex[1] = rightIndex;
    MOTN_ApplyArmAimOffsetWithDamping(g_motnContactRadiusBias, g_motnLeftAnkleNode, &cloth->spheres[leftIndex], &motion->footTargetCurrent[0],
        &motion->footTargetDamping[0], leftIndex != motion->previousFootContactTargetIndex[0] && motion->previousFootContactTargetIndex[0] != -1);
    motion->previousFootContactTargetIndex[0] = leftIndex;
    MOTN_ProjectToMaxDistance(rightLength, g_motnRightAnkleNode, rightThigh);
    MOTN_ProjectToMaxDistance(leftLength, g_motnLeftAnkleNode, leftThigh);
    if (source) {
        g_motnRightAnkleSourceNode->effectorPosition = g_motnRightAnkleNode->effectorPosition;
        g_motnLeftAnkleSourceNode->effectorPosition = g_motnLeftAnkleNode->effectorPosition;
    }

}
}
}
}
}

void MOTN_RestoreAnklePositions(MotionNodeRuntime *source, MotionNodeRuntime * unused) {
    MotionInformationPrefix *motion = g_pMotion;
    if (g_motionPreviousUpdateMode != 0 || g_motnIsRyo == 1 || motion->updateMode || !(motion->motionStateFlags & 0x800U) || !motion->clothModelWork)
        return;
    {
ClothModelWork *const cloth = ((ClothModelWork *)(motion->clothModelWork));
    if (!cloth->spheres || !g_motnRightAnkleNode || !g_motnLeftAnkleNode)
        return;
    g_motnRightAnkleNode->effectorPosition = g_motnRightAnkleSampled;
    g_motnLeftAnkleNode->effectorPosition = g_motnLeftAnkleSampled;
    if (source && g_motnRightAnkleSourceNode && g_motnLeftAnkleSourceNode) {
        g_motnRightAnkleSourceNode->effectorPosition = g_motnRightAnkleSourceSampled;
        g_motnLeftAnkleSourceNode->effectorPosition = g_motnLeftAnkleSourceSampled;
    }

}
}

#endif
