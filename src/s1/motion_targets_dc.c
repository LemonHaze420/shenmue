#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_DEMO
#include "s1/motion_dc.h"
#endif

int32_t getMOTNType(int32_t nodeId) {
    switch (nodeId) {
    case 0:
        return 0;
    case 3:
        return 1;
    case 6:
        return 2;
    case 11:
        return 3;
    case 17:
        return 4;
    case 21:
        return 5;
    case 26:
        return 6;
    case 33:
        return 7;
    default:
        return -1;
    }
}

int32_t MOTM_SetWorldTarget(Character *character, int32_t nodeId, const Vector3 *position) {
    int32_t index;
    SHEN_BYTE *const component = ((SHEN_BYTE *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    index = getMOTNType(nodeId);
    if (index == -1)
        return 0;
#if SHENMUE_IS_DEMO
    ((MotionInformationPrefix *)(component + 0x14))->targetPositions[index] = *position;
    ((MotionInformationPrefix *)(component + 0x14))->localTargets[index] = nullptr;
    ((MotionInformationPrefix *)(component + 0x14))->worldTargets[index] = ((MotionInformationPrefix *)(component + 0x14))->targetPositions + index;
#else
    ((MotionInformationWork *)(component + 0x14))->targetPositions[index] = *position;
    ((MotionInformationWork *)(component + 0x14))->localTargets[index] = nullptr;
    ((MotionInformationWork *)(component + 0x14))->worldTargets[index] = ((MotionInformationWork *)(component + 0x14))->targetPositions + index;
#endif
    return 1;
}

#if SHENMUE_IS_DEMO
const Matrix4x4 *GetTransformForFACE_ForSpecificChara(Character *character, int32_t boneId) {
    const SHEN_BYTE *const component = ((const SHEN_BYTE *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    if (!component)
        return nullptr;
    return MOTN_GetNodeTransform(boneId, ((const MotionInformationPrefix *)(component + 0x14))->previousNodes);
}
#endif

void mtwkGetCharaBonePosition(Character *character, int32_t nodeId, Vector3 *position) {
    const SHEN_BYTE *const component = ((const SHEN_BYTE *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    if (component) {
#if SHENMUE_IS_DEMO
        if (MOTN_GetNodePosition(nodeId, ((const MotionInformationPrefix *)(component + 0x14))->previousNodes, position))
#else
        if (MOTN_GetNodePosition(nodeId, ((MotionNodeRuntime *)(((const MotionInformationWork *)(component + 0x14))->previousNodes)), position))
#endif
            return;
    }
    CHAR_GetPosition(character, position);
}

void MOTM_SetPoseEvaluationStage(Character *character, int32_t stage) {
    if (character) {
#if SHENMUE_IS_DEMO
        SHEN_BYTE *motion;
#else
        MotionManagerWork *work;
#endif
#if SHENMUE_IS_DEMO
        motion = ((SHEN_BYTE *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
        motion[0x23] = ((SHEN_BYTE)(stage));
#else
        work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
        work->motion.poseEvaluationStage = stage;
#endif
    }
}

int32_t MOTM_GetPoseEvaluationStage(Character *character) {
#if SHENMUE_IS_DEMO
    const int8_t *motion;
#else
    const MotionManagerWork *work;
#endif
    if (!character)
        return 0;
#if SHENMUE_IS_DEMO
    motion = ((const int8_t *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
    return motion[0x23];
#else
    work = ((const MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    return ((int8_t)(work->motion.poseEvaluationStage));
#endif
}

int32_t MOTM_SetLocalTarget(Character *character, int32_t nodeId, const Vector3 *position) {
    int32_t index;
    SHEN_BYTE *const component = ((SHEN_BYTE *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    index = getMOTNType(nodeId);
    if (index == -1)
        return 0;
#if SHENMUE_IS_S1
    ((MotionInformationWork *)(component + 0x14))->targetPositions[index] = *position;
    ((MotionInformationWork *)(component + 0x14))->localTargets[index] = ((MotionInformationWork *)(component + 0x14))->targetPositions + index;
    ((MotionInformationWork *)(component + 0x14))->worldTargets[index] = nullptr;
#else
    ((MotionInformationPrefix *)(component + 0x14))->targetPositions[index] = *position;
    ((MotionInformationPrefix *)(component + 0x14))->localTargets[index] = ((MotionInformationPrefix *)(component + 0x14))->targetPositions + index;
    ((MotionInformationPrefix *)(component + 0x14))->worldTargets[index] = nullptr;
#endif
    return 1;
}

int32_t MOTM_SetParentTarget(Character *character, int32_t nodeId, const Vector3 *position) {
#if SHENMUE_IS_S1
    CharacterNode *node;
#else
    CharacterNodePrefix *node;
#endif
    int32_t index;
    Vector3 local;
    SHEN_BYTE *const component = ((SHEN_BYTE *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    index = getMOTNType(nodeId);
    if (index == -1)
        return 0;
    local = *position;
#if SHENMUE_IS_S1
    node = CHAR_GetTransformNode(character);
    if (node->child)
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        LocalToEntityWorldPoint(node->child, &local);
#else
        WorldToEntityLocalPoint(node->child, &local);
#endif
#else
    node = CHAR_GetTransformNode(character);
    if (node->transformLink)
        WorldToEntityLocalPoint(node->transformLink, &local);
#endif
#if SHENMUE_IS_S1
    ((MotionInformationWork *)(component + 0x14))->targetPositions[index] = local;
    ((MotionInformationWork *)(component + 0x14))->localTargets[index] = nullptr;
    ((MotionInformationWork *)(component + 0x14))->worldTargets[index] = ((MotionInformationWork *)(component + 0x14))->targetPositions + index;
#else
    ((MotionInformationPrefix *)(component + 0x14))->targetPositions[index] = local;
    ((MotionInformationPrefix *)(component + 0x14))->localTargets[index] = nullptr;
    ((MotionInformationPrefix *)(component + 0x14))->worldTargets[index] = ((MotionInformationPrefix *)(component + 0x14))->targetPositions + index;
#endif
    return 1;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "platform/dc/sdk_dc.h"

int32_t SCEN_GetBoneFacingYaw(Character *character, int32_t firstBone, int32_t secondBone) {
    Vector3 first;
    Vector3 second;
    int32_t angle;
    mtwkGetCharaBonePosition(character, firstBone, &first);
    mtwkGetCharaBonePosition(character, secondBone, &second);
    if (first.x == second.x && first.z == second.z)
        angle = charaGetWorldYaw(character);
    else
        angle = ((int16_t)(ArcTan2Fixed(first.x - second.x, first.z - second.z)));
    return angle;
}
#endif

#endif
