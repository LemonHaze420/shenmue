#include "shenmue_dc.h"
#include "s1/motion_manager_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/char_dc.h"

void MOTM_GetWorldNodePosition(Character *character, int32_t nodeId, Vector3 *position) {
    MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
    if (work && MOTN_GetNodePosition(nodeId, work->motion.cachedNodes, position)) {
        CharacterNodePrefix *const node = CHAR_GetTransformNode(character);
        if (node->transformLink)
            LocalToEntityWorldPoint(node->transformLink, position);
    } else {
        CHAR_GetPosition(character, position);
    }
}

void MOTM_GetLocalNodePosition(Character *character, int32_t nodeId, Vector3 *position) {
    MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
    if (work && MOTN_GetNodePosition(nodeId, work->motion.cachedNodes, position))
        return;
    CHAR_GetLocalPosition(character, position);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

void MOTM_GetParentNodePosition(Character *character, int32_t nodeId, Vector3 *position) {
    const MotionManagerWork *const work = ((const MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    if (work && MOTN_GetNodePosition(nodeId, ((MotionNodeRuntime *)(work->motion.previousNodes)), position)) {
        CharacterNode *const node = CHAR_GetTransformNode(character);
        if (node->child)
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
            WorldToEntityLocalPoint(node->child, position);
#else
            LocalToEntityWorldPoint(node->child, position);
#endif
        return;
    }
    CHAR_GetLocalPosition(character, position);
}

void MOTM_GetWorldNodePosition(Character *character, int32_t nodeId, Vector3 *position) {
    const MotionManagerWork *const work = ((const MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    if (work && MOTN_GetNodePosition(nodeId, ((MotionNodeRuntime *)(work->motion.previousNodes)), position)) {
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        WorldToEntityLocalPoint(CHAR_GetTransformNode(character), position);
#else
        LocalToEntityWorldPoint(CHAR_GetTransformNode(character), position);
#endif
        return;
    }
    position->x = position->y = position->z = 0.0f;
}

void MOTM_GetParentEffectorPosition(register Character *character, int32_t nodeId, Vector3 *position) {
    Vector3i rotation;
    Vector3 translation;
    Vector3i *angles;
    const MotionManagerWork *const work = ((const MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    if (MOTN_GetNodeCachedPosition(nodeId, ((MotionNodeRuntime *)(work->motion.activeNodes)), position)) {
        CHAR_GetLocalPosition(character, &translation);
        angles = &rotation;
        CHAR_GetLocalRotation(character, angles);
        PushUnitMatrix();
#if defined(SHENMUE_S1_SHC)
        Matrix4x4_preTranslate(translation.x, translation.y, translation.z);
        if (angles->z)
            Matrix4x4_RotateAroundZ_Wrapper(angles->z);
        {
            const int32_t *const angle = &angles->y;
            if (*angle)
                Matrix4x4_RotateAroundY_Wrapper(*angle);
        }
        {
            const int32_t *const angle = &angles->x;
            if (*angle)
                Matrix4x4_RotateAroundX_Wrapper(*angle);
        }
#else
        njTranslate(nullptr, translation.x, translation.y, translation.z);
        if (rotation.z)
            Matrix4x4_RotateAroundZ_Wrapper((uint16_t)rotation.z);
        if (rotation.y)
            Matrix4x4_RotateAroundY_Wrapper((uint16_t)rotation.y);
        if (rotation.x)
            Matrix4x4_RotateAroundX_Wrapper((uint16_t)rotation.x);
#endif
        Matrix4x4_TransformPoint(position, position);
        Matrix4x4_Pop(1);
    } else {
        CHAR_GetLocalPosition(character, position);
    }
}

void MOTM_GetLocalEffectorPosition(Character *character, int32_t nodeId, Vector3 *position) {
    const MotionManagerWork *const work = ((const MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    if (MOTN_GetNodeCachedPosition(nodeId, ((MotionNodeRuntime *)(work->motion.activeNodes)), position))
#if defined(SHENMUE_S1_SHC)
        LocalToEntityWorldPoint(CHAR_GetTransformNode(character), position);
#else
        WorldToEntityLocalPoint(CHAR_GetTransformNode(character), position);
#endif
    else
        CHAR_GetPosition(character, position);
}

void MOTM_GetWorldEffectorPosition(Character *character, int32_t nodeId, Vector3 *position) {
    const MotionManagerWork *const work = ((const MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    if (!MOTN_GetNodeCachedPosition(nodeId, ((MotionNodeRuntime *)(work->motion.activeNodes)), position))
        position->x = position->y = position->z = 0.0f;
}

void MOTM_GetLocalNodePosition(Character *character, int32_t nodeId, Vector3 *position) {
    MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    if (work && MOTN_GetNodePosition(nodeId, ((MotionNodeRuntime *)(work->motion.previousNodes)), position)) {
        WorldToEntityLocalPoint(CHAR_GetTransformNode(character), position);
    } else {
        position->x = position->y = position->z = 0.0f;
    }
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void MOTM_SetChannelState(Character *character, int32_t index, int32_t value, int32_t mode) {
    MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    work->MMW_U channels[index].value = value;
    work->MMW_U channels[index].mode = mode;
}

#endif
