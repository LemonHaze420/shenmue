#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_DEMO
#include "s1/motion_dc.h"
#endif
#include "s1/motion_primary_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_registry_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

#define MOTQ_MATRIX(name) Matrix4x4_##name

void MOTN_BlendPosition(float amount, Vector3 *output, const Vector3 *source, const Vector3 *active) {
    const float inverse = 1.0f - amount;
    output->x = SHEN_FMA(inverse, source->x, amount * active->x);
    output->y = SHEN_FMA(inverse, source->y, amount * active->y);
    output->z = SHEN_FMA(inverse, source->z, amount * active->z);
}

void MOTN_SetNodeInterpolation(float amount, MotionNodeRuntime *nodes) {
    if (!nodes)
        return;
    for (;;) {
        if (nodes->nodeId == -1)
            return;
        nodes->interpolationAmount = amount;
        ++nodes;
    }
}

int32_t MOTM_GetLocalYaw(Character *character) {
    const SHEN_BYTE *component;
#if SHENMUE_IS_S1
    const CharacterNode *node;
#else
    const CharacterNodePrefix *node;
#endif
    uint32_t yaw;
    component = ((const SHEN_BYTE *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    if (component) {
#if SHENMUE_IS_S1
        yaw = ((uint32_t)(((const MotionInformationWork *)(component + 0x14))->extractedYaw));
        for (node = CHAR_GetTransformNode(character)->child; node; node = node->child)
            yaw -= ((uint32_t)(node->rotation.y));
#else
        yaw = ((uint32_t)(((const MotionInformationPrefix *)(component + 0x14))->extractedYaw));
        for (node = CHAR_GetTransformNode(character)->transformLink; node; node = node->transformLink)
            yaw -= ((uint32_t)(node->localRotation.y));
#endif
        return ((int16_t)(yaw));
    }
    return CHAR_GetLocalYaw(character);
}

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

uint32_t MOTN_GetAnimationFlag(uint16_t animationId) {
    const MotnAnimationHeader *animation;
    if (!animationId)
        return 0;
    if (!(animation = MOTN_GetDataForAnimId(animationId)))
        return 0;
    return animation->sourceRig & 0x8000U;
}

void MOTN_CaptureNodeEulerAngles(MotionNodeRuntime *nodes) {
    int32_t index;
    Matrix4x4_Push(nullptr);
    for (index = 0; index < 11; ++index) {
        MotionNodeRuntime *first;
        MotionNodeRuntime *middle;
        MotionNodeRuntime *last;
        Matrix4x4 matrix;
        int32_t rotation[3];
        first = MOTN_FindNode(kMotionEulerNodeTriplets[index][0], nodes);
        if (!first || !(first->MNR_U_U bindFlags & 2U))
            continue;
        middle = MOTN_FindNode(kMotionEulerNodeTriplets[index][1], nodes);
        if (!middle || !(middle->MNR_U_U bindFlags & 2U))
            continue;
        last = MOTN_FindNode(kMotionEulerNodeTriplets[index][2], nodes);
        if (!last || !(last->MNR_U_U bindFlags & 2U))
            continue;
        LoadMatrix(first->transform);
        if (first->nodeId == 9)
#if SHENMUE_IS_DEMO
            njRotateX(nullptr, g_pMotion->rightHandTwistYaw);
#else
            Matrix4x4_RotateAroundX_Wrapper(g_pMotion->rightHandRotationAngle);
#endif
        if (first->nodeId == 15)
#if SHENMUE_IS_DEMO
            njRotateX(nullptr, g_pMotion->leftHandTwistYaw);
#else
            Matrix4x4_RotateAroundX_Wrapper(g_pMotion->leftHandRotationAngle);
#endif
        if (first->nodeId == 3)
#if SHENMUE_IS_DEMO
            njRotateX(nullptr, g_pMotion->headLookFinalAngle);
#else
            Matrix4x4_RotateAroundX_Wrapper(g_pMotion->spineTurnCompensationAngle);
#endif
        njInvertMatrix(nullptr);
        MOTQ_MATRIX(Multiply)(last->transform);
        if (last->nodeId == 2)
#if SHENMUE_IS_DEMO
            njRotateX(nullptr, -((int32_t)(g_pMotion->headLookFinalAngle)));
#else
            Matrix4x4_RotateAroundX_Wrapper(-((int32_t)(g_pMotion->spineTurnCompensationAngle)));
#endif
        if (last->nodeId == 9)
#if SHENMUE_IS_DEMO
            njRotateX(nullptr, g_pMotion->rightHandTwistYaw);
#else
            Matrix4x4_RotateAroundX_Wrapper(g_pMotion->rightHandRotationAngle);
#endif
        if (last->nodeId == 15)
#if SHENMUE_IS_DEMO
            njRotateX(nullptr, g_pMotion->leftHandTwistYaw);
#else
            Matrix4x4_RotateAroundX_Wrapper(g_pMotion->leftHandRotationAngle);
#endif

        GetMatrix(&matrix);

        Matrix4x4_ExtractEulerAngles(&matrix, (Vector3i *)rotation);
        middle->bindEuler.x = ((int16_t)(rotation[0]));
        middle->bindEuler.y = ((int16_t)(rotation[1]));
        middle->bindEuler.z = ((int16_t)(rotation[2]));
    }
    MOTQ_MATRIX(Pop)(1);
}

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

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int8_t kMotionEulerNodeTriplets[11][3] = {
    {0, 1, 2}, {3, 4, 5}, {38, 4, 5}, {7, 8, 9}, {9, 10, 10}, {13, 14, 15}, {15, 16, 16}, {22, 23, 24}, {24, 25, 25}, {29, 30, 31}, {31, 32, 32}};
#endif
