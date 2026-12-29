#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_DEMO
#include "s1/motion_dc.h"
#endif
#include "s1/motion_primary_dc.h"
#include "s1/motion_adjust_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_registry_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

#define MOTQ_MATRIX(name) Matrix4x4_##name

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void MOTN_SetNodeInterpolation(MotionNodeRuntime *nodes, float amount) {
#else
void MOTN_SetNodeInterpolation(float amount, MotionNodeRuntime *nodes) {
#endif
    if (!nodes)
        return;
    for (;;) {
        if (nodes->nodeId == -1)
            return;
        nodes->interpolationAmount = amount;
        ++nodes;
    }
}

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO
#include "s1/motion_local_yaw_dc.inc"
#endif

int32_t MOTN_SetNodeCachedPosition(int32_t nodeId, MotionNodeRuntime *nodes, const Vector3 *position) {
    MotionNodeRuntime *node;
    if ((node = MOTN_FindNode(nodeId, nodes)) == nullptr)
        return 0;
    node->effectorPosition.x = position->x;
    node->effectorPosition.y = position->y;
    node->effectorPosition.z = position->z;
    return 1;
}

int32_t MOTN_GetNodeCachedPosition(int32_t nodeId, MotionNodeRuntime *nodes, Vector3 *position) {
    const MotionNodeRuntime *node;
    if ((node = MOTN_FindNode(nodeId, nodes)) == nullptr)
        return 0;
    position->x = node->effectorPosition.x;
    position->y = node->effectorPosition.y;
    position->z = node->effectorPosition.z;
    return 1;
}

int32_t MOTN_GetNodePosition(int32_t nodeId, MotionNodeRuntime *nodes, Vector3 *position) {
    MotionNodeRuntime *node;
    if ((node = MOTN_FindNode(nodeId, nodes)) == nullptr)
        return 0;
    position->x = node->transform->rows[3].x;
    position->y = node->transform->rows[3].y;
    position->z = node->transform->rows[3].z;
    return 1;
}

const Matrix4x4 *MOTN_GetNodeTransform(int32_t nodeId, MotionNodeRuntime *nodes) {
    MotionNodeRuntime *node;
    if ((node = MOTN_FindNode(nodeId, nodes)) == nullptr)
        return nullptr;
    return node->transform;
}

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#include "s1/motion_capture_euler_dc.inc"
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
int32_t MOTN_GetTrackedNodeCachedPosition(int32_t index, MotionNodeRuntime *nodes, Vector3 *position) {
    const MotionNodeRuntime *node;
    if ((node = MOTN_FindNode(kMotionTrackedNodeIds[index], nodes)) == nullptr)
        return 0;
    position->x = node->effectorPosition.x;
    position->y = node->effectorPosition.y;
    position->z = node->effectorPosition.z;
    return 1;
}

int32_t MOTN_SetTrackedNodeCachedPosition(int32_t index, MotionNodeRuntime *nodes, const Vector3 *position) {
    MotionNodeRuntime *node;
    if ((node = MOTN_FindNode(kMotionTrackedNodeIds[index], nodes)) == nullptr)
        return 0;
    node->effectorPosition.x = position->x;
    node->effectorPosition.y = position->y;
    node->effectorPosition.z = position->z;
    return 1;
}
#endif

int32_t MOTM_GetWorldYaw(Character *character) {
    const SHEN_BYTE *const component = ((const SHEN_BYTE *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    if (component) {
#if SHENMUE_IS_S1
        return ((const MotionInformationWork *)(component + 0x14))->extractedYaw;
#else
        return ((const MotionInformationPrefix *)(component + 0x14))->extractedYaw;
#endif
    }
    return charaGetWorldYaw(character);
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/motion_local_yaw_dc.inc"
#endif

#if SHENMUE_IS_DEMO || !defined(SHENMUE_S1_SHC)
#if SHENMUE_IS_DEMO
int32_t MOTI_GetNodeYaw(int32_t nodeId, MotionInformationPrefix *motion) {
#else
int32_t MOTI_GetNodeYaw(int32_t nodeId, MotionInformationWork *motion) {
#endif
    const MotionNodeRuntime *node;
    Matrix4x4 transform;
    Vector3 direction = {0.0f, 0.0f, -1.0f};
    Vector3 facing;
#if SHENMUE_IS_DEMO
    node = MOTN_FindNode(nodeId, motion->cachedNodes);
#else
    node = MOTN_FindNode(nodeId, ((MotionNodeRuntime *)(motion->activeNodes)));
#endif
    if (!node)
        return 0;
    transform = *node->transform;
    transform.rows[3].z = 0.0f;
    transform.rows[3].y = 0.0f;
    transform.rows[3].x = 0.0f;
    Matrix4x4_Push(nullptr);
    LoadMatrix(&transform);
    njCalcPoint(nullptr, &direction, &facing);
    MOTQ_MATRIX(Pop)(1);
    if (SHEN_FABS(facing.y) > 0.59999996f) {
        direction.x = 0.0f;
        direction.z = 0.0f;
        direction.y = facing.y < 0.0f ? 1.0f : -1.0f;
        Matrix4x4_Push(nullptr);
        LoadMatrix(&transform);
        njCalcPoint(nullptr, &direction, &facing);
        MOTQ_MATRIX(Pop)(1);
    }
    return ((int32_t)(ArcTan2Fixed(facing.z, -facing.x)));
}
#endif

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int8_t kMotionEulerNodeTriplets[11][3] = {
    {0, 1, 2}, {3, 4, 5}, {38, 4, 5}, {7, 8, 9}, {9, 10, 10}, {13, 14, 15}, {15, 16, 16}, {22, 23, 24}, {24, 25, 25}, {29, 30, 31}, {31, 32, 32}};
#endif
