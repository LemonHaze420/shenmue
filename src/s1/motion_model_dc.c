#include "shenmue_dc.h"

#include "s1/motion_model_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/task/char_dc.h"
#if SHENMUE_IS_S1
#include "s1/motion_rig_pose_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_update_dc.h"
#else
#include "s1/motion_twist_dc.h"
#endif
#include "platform/dc/sdk_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_registry_dc.h"

Matrix4x4 *g_motionReflectionMatrices = nullptr;

#if SHENMUE_IS_S1
int32_t AdjustBoneRotation(MotionNodeRuntime *node, float blend, int16_t previousAngle) {
    int16_t delta;
    int16_t angle;
    Vector3 local;
    Vector3 handLocal;
    Matrix4x4 frame;
    Matrix4x4 aligned;
    Vector3i rotation;
    MotionNodeRuntime *const child = node->children[0];
    MotionNodeRuntime *const grandchild = child->children[0];
    MotionNodeRuntime *const tip = grandchild->children[0]->children[0];
    Vector3 *const pLocal = &local;
    Vector3 *const pHand = &handLocal;
    pHand->x = pLocal->x = tip->transform->rows[3].x;
    pHand->y = pLocal->y = tip->transform->rows[3].y;
    pHand->z = pLocal->z = tip->transform->rows[3].z;
    Matrix4x4_Push(nullptr);
    LoadMatrix(node->transform);
    Matrix4x4_preTranslate(child->bindPosition->x, child->bindPosition->y, child->bindPosition->z);
    Matrix4x4_SetViewMatrixFromEuler(child->bindEulerSource->x, child->bindEulerSource->y, child->bindEulerSource->z);

    GetMatrix(&frame);
    WorldToMatrixLocalPoint(&frame, pLocal);
    Matrix4x4_RotateZY(pLocal);
    njInvertMatrix(nullptr);
    Matrix4x4_Push(nullptr);
    WorldToMatrixLocalPoint(grandchild->transform, pHand);
    LoadMatrix(grandchild->transform);
    Matrix4x4_RotateZY(pHand);

    GetMatrix(&aligned);
    Matrix4x4_Pop(1);
    Matrix4x4_Multiply(&aligned);
    GetMatrix(&aligned);

    Matrix4x4_ExtractEulerAngles(&aligned, &rotation);
    LoadMatrix(grandchild->transform);
    delta = ((int16_t)(((int32_t)(((float)(((int16_t)(rotation.x)))) * blend - ((float)(previousAngle))))));
    angle = ((int16_t)(((int32_t)(SHEN_FMA(0.02f, ((float)(delta)), ((float)(previousAngle)))))));
    Matrix4x4_RotateAroundX_Wrapper(-((int32_t)(angle)));
    GetMatrix(grandchild->transform);
    Matrix4x4_Pop(1);
    return angle;
}
#else
int32_t MOTN_ApplyHandTwist(MotionNodeRuntime *node, float blend) {
    Vector3 local;
    Vector3 handLocal;
    Matrix4x4 frame;
    Matrix4x4 aligned;
    Vector3i rotation;
    MotionNodeRuntime *const child = node->children[0];
    MotionNodeRuntime *const grandchild = child->children[0];
    MotionNodeRuntime *const tip = grandchild->children[0]->children[0];
    handLocal.x = local.x = tip->transform->rows[3].x;
    handLocal.y = local.y = tip->transform->rows[3].y;
    handLocal.z = local.z = tip->transform->rows[3].z;
    Matrix4x4_Push(nullptr);
    LoadMatrix(node->transform);
    Matrix4x4_preTranslate(child->bindPosition->x, child->bindPosition->y, child->bindPosition->z);
    Matrix4x4_SetViewMatrixFromEuler(child->bindEulerSource->x, child->bindEulerSource->y, child->bindEulerSource->z);

    GetMatrix(&frame);
    WorldToMatrixLocalPoint(&frame, &local);
    Matrix4x4_RotateZY(&local);
    njInvertMatrix(nullptr);
    Matrix4x4_Push(nullptr);
    WorldToMatrixLocalPoint(grandchild->transform, &handLocal);
    LoadMatrix(grandchild->transform);
    Matrix4x4_RotateZY(&handLocal);

    GetMatrix(&aligned);
    Matrix4x4_Pop(1);
    Matrix4x4_Multiply(&aligned);
    GetMatrix(&aligned);

    Matrix4x4_ExtractEulerAngles(&aligned, &rotation);
    LoadMatrix(grandchild->transform);
    Matrix4x4_RotateAroundX_Wrapper(((int32_t)(((float)(-((int16_t)(rotation.x)))) * blend)));
    GetMatrix(grandchild->transform);
    Matrix4x4_Pop(1);
    return ((int32_t)(((float)(((int16_t)(rotation.x)))) * blend));
}
#endif

void MOTN_SetReflectionAllocation(int32_t enabled) {
    if (enabled) {
        g_motionReflectionMatrices = ((Matrix4x4 *)(HLib_AllocHeapMemBlock(0x700, SHEN_NAME_VALUE(MOTION_MIRROR_MATRICES))));
    } else if (g_motionReflectionMatrices) {
#if SHENMUE_IS_S1
        HLib_FreeTaskDataDefault(((TaskData *)(g_motionReflectionMatrices)));
#else
        HLib_FreeTaskData(((TaskData *)(g_motionReflectionMatrices)), 1);
#endif
        g_motionReflectionMatrices = nullptr;
    }
}

#if SHENMUE_IS_DEMO
void MOTI_BindModelPose(MotionInformationPrefix *motion, Mt5Object *model) {
#else
void MOTI_BindModelPose(MotionInformationWork *motion, Mt5Object *model) {
#endif
    int32_t index;
    MotionNodeRuntime *node;
    Mt5Object *part;
    for (index = 0; kMotionModelNodeBindings[index].motionNode != -1; ++index) {
#if SHENMUE_IS_DEMO
        node = MOTN_FindNode(kMotionModelNodeBindings[index].motionNode, motion->cachedNodes);
#else
        node = MOTN_FindNode(kMotionModelNodeBindings[index].motionNode, ((MotionNodeRuntime *)(motion->activeNodes)));
#endif
        if (node && (((int8_t)(node->MNR_U_U bindFlags)) & 2)) {
            part = shenGetNodeByChildIdx(model, kMotionModelNodeBindings[index].modelNode);
            if (part)
                part->transform = node->transform;
        }
    }
}

#if SHENMUE_IS_S1
void MOTI_BindReflectedModelPose(MotionInformationWork *motion, Mt5Object *model) {
#else
void MOTI_BindReflectedModelPose(MotionInformationPrefix *motion, Mt5Object *model) {
#endif
    int32_t index;
    MotionNodeRuntime *node;
    Mt5Object *part;
    Matrix4x4_Push(nullptr);
    for (index = 0; kMotionModelNodeBindings[index].motionNode != -1; ++index) {
#if SHENMUE_IS_S1
        node = MOTN_FindNode(kMotionModelNodeBindings[index].motionNode, ((MotionNodeRuntime *)(motion->activeNodes)));
#else
        node = MOTN_FindNode(kMotionModelNodeBindings[index].motionNode, motion->cachedNodes);
#endif
        if (node && (((int8_t)(node->MNR_U_U bindFlags)) & 2)) {
            part = shenGetNodeByChildIdx(model, kMotionModelNodeBindings[index].modelNode);
            if (part) {
                LoadMatrix(OBJE_GetReflectionMatrix());
                MATRIX_CALL(Multiply)(node->transform);
                GetMatrix(&g_motionReflectionMatrices[index]);
                part->transform = &g_motionReflectionMatrices[index];
            }
        }
    }
    MATRIX_CALL(Pop)(1);
}

static void ReadFightRootPosition(uint16_t animation, int32_t rig, float frame, Vector3 *position) {
#if SHENMUE_IS_S1
    MOTN_ReadRootPositionAtFrame3D(animation, rig, frame, position);
#else
    MOTN_ReadRootPositionAtFrame_Vector3Ptr(animation, rig, frame, position);
#endif
}

#if SHENMUE_IS_S1
void motCalcDeltaXZFromAnimTime(MotionInformationWork *motion, float frame, Vector3 *position) {
    int32_t mirrored;
    uint16_t animationId;
    float previousFrame;
    Vector3 previous;
    if (motion->pendingAnimId) {
        animationId = motion->pendingAnimId;
        if (0.0f != frame)
            motion->forcedFrameTime = frame;
        mirrored = ((!MOTN_FindAnimationExtraRecord(motion->pendingAnimId, 19) ? 0 : 1) != ((motion->motionFlags & 0x80U) ? 1 : 0)) ? 1 : 0;
        previousFrame = -1.0f;
    } else {
        animationId = motion->currentAnimId;
        motion->frameTimer = frame;
        mirrored = (motion->motionFlags & 0x20000U) ? 1 : 0;
        previousFrame = motion->frameTimerRef;
    }
#else
void motCalcDeltaXZFromAnimTime(MotionInformationPrefix *motion, float frame, Vector3 *position) {
    uint16_t animationId;
    int32_t mirrored;
    float previousFrame;
    Vector3 previous;
    if (motion->pendingAnimationId) {
        animationId = motion->pendingAnimationId;
        if (frame != 0.0f)
            motion->startFrame = frame;
        mirrored = ((!MOTN_FindAnimationExtraRecord(motion->pendingAnimationId, 19) ? 0 : 1) != ((motion->motionFlags & 0x80U) ? 1 : 0)) ? 1 : 0;
        previousFrame = -1.0f;
    } else {
        animationId = motion->currentAnimationId;
        motion->cameraPresetMetric = frame;
        mirrored = (motion->motionFlags & 0x20000U) ? 1 : 0;
        previousFrame = motion->previousMotionRate;
    }
#endif
#if SHENMUE_IS_S1
    if (previousFrame >= 0.0f) {
        ReadFightRootPosition(animationId, motion->basePoseTemplateIndex, previousFrame, &previous);
        if (mirrored)
            previous.x = -previous.x;
    } else {
        previous.x = 0;
        previous.z = 0;
    }
#else
    if (previousFrame < 0.0f) {
        previous.x = 0;
        previous.z = 0;
    } else {
        ReadFightRootPosition(animationId, motion->basePoseTemplateIndex, previousFrame, &previous);
        if (mirrored)
            previous.x = -previous.x;
    }
#endif
    previous.y = 0;
    ReadFightRootPosition(animationId, motion->basePoseTemplateIndex, frame, position);
    if (mirrored)
        position->x = -position->x;
    position->x -= previous.x;
    position->z -= previous.z;
}

#if SHENMUE_IS_S1
void MOTN_ReadVfRootPosition(MotionInformationWork *motion, float frame, Vector3 *position) {
    int32_t mirrored;
    uint16_t animationId;
    if (motion->pendingAnimId) {
        animationId = motion->pendingAnimId;
        mirrored = ((!MOTN_FindAnimationExtraRecord(animationId, 19) ? 0 : 1) != ((motion->motionFlags & 0x80U) ? 1 : 0)) ? 1 : 0;
    } else {
        animationId = motion->currentAnimId;
        mirrored = (motion->motionFlags & 0x20000U) ? 1 : 0;
    }
#else
void MOTN_ReadVfRootPosition(MotionInformationPrefix *motion, float frame, Vector3 *position) {
    uint16_t animationId;
    int32_t mirrored;
    if (motion->pendingAnimationId) {
        animationId = motion->pendingAnimationId;
        mirrored = ((!MOTN_FindAnimationExtraRecord(animationId, 19) ? 0 : 1) != ((motion->motionFlags & 0x80U) ? 1 : 0)) ? 1 : 0;
    } else {
        animationId = motion->currentAnimationId;
        mirrored = (motion->motionFlags & 0x20000U) ? 1 : 0;
    }
#endif
    ReadFightRootPosition(animationId, motion->basePoseTemplateIndex, frame, position);
    if (mirrored)
        position->x = -position->x;
}

uint16_t MOTN_GetMirroredNodeId(uint16_t nodeId) {
    switch (nodeId) {
    case 7:
        return 13;
    case 8:
        return 14;
    case 9:
        return 15;
    case 10:
        return 16;
    case 11:
        return 17;
    case 12:
        return 18;
    case 13:
        return 7;
    case 14:
        return 8;
    case 15:
        return 9;
    case 16:
        return 10;
    case 17:
        return 11;
    case 18:
        return 12;
    case 22:
        return 29;
    case 23:
        return 30;
    case 24:
        return 31;
    case 25:
        return 32;
    case 26:
        return 33;
    case 27:
        return 34;
    case 28:
        return 35;
    case 29:
        return 22;
    case 30:
        return 23;
    case 31:
        return 24;
    case 32:
        return 25;
    case 33:
        return 26;
    case 34:
        return 27;
    case 35:
        return 28;
    }
    return nodeId;
}

#if SHENMUE_IS_DEMO
void MOTI_PublishModelPose(MotionInformationPrefix *motion, Mt5Object *model) {
#else
void MOTI_PublishModelPose(MotionInformationWork *motion, Mt5Object *model) {
#endif
    if (motion && model) {
        MOTN_ClearModelTransforms(model);
        MOTI_BindModelPose(motion, model);
    }
}

#if SHENMUE_IS_S1
void MOTI_PublishReflectedModelPose(MotionInformationWork *motion, Mt5Object *model) {
#else
void MOTI_PublishReflectedModelPose(MotionInformationPrefix *motion, Mt5Object *model) {
#endif
    if (motion && model) {
        MOTN_ClearModelTransforms(model);
        MOTI_BindReflectedModelPose(motion, model);
    }
}

#if SHENMUE_IS_S1
void MOTI_SetMotionFlags(MotionInformationWork *motion, uint32_t flags) {
#else
void MOTI_SetMotionFlags(MotionInformationPrefix *motion, uint32_t flags) {
#endif
    motion->motionFlags = flags;
}

#if SHENMUE_IS_S1
void MOTI_ApplyPositionOffset(MotionInformationWork *motion, float x, float y, float z) {
    Vector3 offset;
    MotionNodeRuntime *node;
    if (!motion->activeNodes)
        return;
    offset.x = x;
    offset.y = y;
    offset.z = z;
    motion->appliedPositionOffset.x += x;
    motion->appliedPositionOffset.y += y;
    motion->appliedPositionOffset.z += z;
    for (node = ((MotionNodeRuntime *)(motion->activeNodes)); node->nodeId != -1; ++node) {
        if (((int8_t)(node->u.u.bindFlags)) & 2) {
            node->transform->rows[3].x += x;
            node->transform->rows[3].y += y;
            node->transform->rows[3].z += z;
        }
    }
    MOTN_UpdateRootMotionDelta(motion);
}
#else
void MOTI_ApplyPositionOffset(MotionInformationPrefix *motion, float x, float y, float z) {
    Vector3 offset;
    MotionNodeRuntime *node;
    if (!motion->cachedNodes)
        return;
    offset.x = x;
    offset.y = y;
    offset.z = z;
    for (node = motion->cachedNodes; node->nodeId != -1; ++node) {
        node->transform->rows[3].x += x;
        node->transform->rows[3].y += y;
        node->transform->rows[3].z += z;
    }
    MOTI_UpdateRootDisplacement(motion);
}
#endif

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const MotionModelNodeBinding kMotionModelNodeBindings[] = {{0, 0}, {2, 1}, {37, 2}, {5, -67}, {13, 4}, {15, 5}, {16, 6}, {18, -65}, {7, 9},
    {9, 10}, {10, 11}, {12, -66}, {20, 14}, {29, 15}, {31, 16}, {32, 17}, {34, 18}, {22, 20}, {24, 21}, {25, 22}, {27, 23}, {40, 55}, {41, 56}, {43, 57},
    {45, 58}, {44, 59}, {46, 119}, {-1, -1}};
#endif
