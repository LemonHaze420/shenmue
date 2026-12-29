#include "shenmue_dc.h"
#include "s1/motion_evaluation_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || (SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)))
#include "s1/motion_adjust_dc.h"
#include <mathf.h>

void MOTN_SetBranchInterpolation(float amount, MotionNodeRuntime *node) {
    int32_t child;
    if (!node)
        return;
    node->interpolationAmount = amount;
#if SHENMUE_IS_S1
    for (child = 0; child < ((int8_t)(node->childCount)); ++child)
#else
    for (child = 0; child < node->childCount; ++child)
#endif
        MOTN_SetBranchInterpolation(amount, node->children[child]);
}

void MOTN_AlignBlendNodes(MotionNodeRuntime *reference, MotionNodeRuntime *nodes, uint32_t tracked) {
    int32_t target;
    const uint32_t index = tracked & 0x7fffffffU;
    Vector3 offset;
    if (index == 10) {
        offset.x = nodes->effectorPosition.x - reference->effectorPosition.x;
        offset.y = 0.0f;
        offset.z = nodes->effectorPosition.z - reference->effectorPosition.z;
    } else {
#if SHENMUE_IS_S1
        MotionNodeRuntime *const node = MOTN_FindBranchNode(kMotionTrackedNodeIds[index], nodes);
#else
        MotionNodeRuntime *const node = MOTN_FindNode(kMotionTrackedNodeIds[index], nodes);
#endif
        if (node) {
            offset.x = node->effectorPosition.x - g_motnTrackedNodePosition.x;
            offset.y = node->effectorPosition.y - g_motnTrackedNodePosition.y;
            offset.z = node->effectorPosition.z - g_motnTrackedNodePosition.z;
        }
        if (!(tracked & 0x80000000U))
            offset.y = 0.0f;
    }
    for (target = 0; target < 10; ++target) {
#if SHENMUE_IS_S1
        MotionNodeRuntime *const node = MOTN_FindBranchNode(kMotionTrackedNodeIds[target], nodes);
#else
        MotionNodeRuntime *const node = MOTN_FindNode(kMotionTrackedNodeIds[target], nodes);
#endif
        if (node) {
            node->effectorPosition.x -= offset.x;
            node->effectorPosition.y -= offset.y;
            node->effectorPosition.z -= offset.z;
        }
    }
}

void MOTN_AlignBlendNodesXZ(MotionNodeRuntime *reference, MotionNodeRuntime *nodes, uint32_t tracked) {
    float squaredDistance;
    int32_t target;
    const uint32_t index = tracked & 0x7fffffffU;
    Vector3 offset;
    if (index == 10) {
        offset.x = nodes->effectorPosition.x - reference->effectorPosition.x;
        offset.y = 0.0f;
        offset.z = nodes->effectorPosition.z - reference->effectorPosition.z;
    } else {
#if SHENMUE_IS_S1
        MotionNodeRuntime *const node = MOTN_FindBranchNode(kMotionTrackedNodeIds[index], nodes);
#else
        MotionNodeRuntime *const node = MOTN_FindNode(kMotionTrackedNodeIds[index], nodes);
#endif
        if (node) {
            offset.x = node->effectorPosition.x - g_motnTrackedNodePosition.x;
#if SHENMUE_IS_S1
            offset.y = node->effectorPosition.y - g_motnTrackedNodePosition.y;
#endif
            offset.z = node->effectorPosition.z - g_motnTrackedNodePosition.z;
#if !SHENMUE_IS_S1
            offset.y = (tracked & 0x80000000U) ? node->effectorPosition.y - g_motnTrackedNodePosition.y : 0.0f;
#endif
        }
#if SHENMUE_IS_S1
        if (!(tracked & 0x80000000U))
            offset.y = 0.0f;
#endif
    }
#if SHENMUE_IS_S1
    squaredDistance = SHEN_FMA(offset.z, offset.z, SHEN_FMA(offset.y, offset.y, offset.x * offset.x));
#else
    squaredDistance = SHEN_FMA(offset.z, offset.z, SHEN_FMA(offset.x, offset.x, offset.y * offset.y));
#endif
    if (squaredDistance < 0.08999999f)
        return;
    for (target = 0; target < 10; ++target) {
#if SHENMUE_IS_S1
        MotionNodeRuntime *const node = MOTN_FindBranchNode(kMotionTrackedNodeIds[target], nodes);
#else
        MotionNodeRuntime *const node = MOTN_FindNode(kMotionTrackedNodeIds[target], nodes);
#endif
        if (node) {
            node->effectorPosition.x -= offset.x;
#if SHENMUE_IS_S1
            node->effectorPosition.y -= offset.y;
#endif
            node->effectorPosition.z -= offset.z;
        }
    }
}

#endif
