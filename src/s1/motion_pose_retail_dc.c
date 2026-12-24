#include "s1/motion_pose_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_secondary_pose_dc.h"

int32_t MOTN_EvaluatePrimaryFCVPose(float frame, MotionNodeRuntime *nodes, const Vector3 *position, int8_t stage, Vector3 *rootOffset) {
    int32_t visible;
    MOTN_ExtractRootMotion(nodes, frame);
    if (g_pMotion->motionFlags & 0x400U) {
        g_RootMotionVector.x -= nodes->effectorPosition.x;
        g_RootMotionVector.y -= nodes->effectorPosition.y;
        g_RootMotionVector.z -= nodes->effectorPosition.z;
        memset(&(nodes->effectorPosition), 0, sizeof(nodes->effectorPosition));
    } else if (g_pMotion->motionFlags & 8U) {
        g_RootMotionVector.x -= nodes->effectorPosition.x;
        g_RootMotionVector.z -= nodes->effectorPosition.z;
        nodes->effectorPosition.x = 0.0f;
        nodes->effectorPosition.z = 0.0f;
    }
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    if (position)
        njTranslate(nullptr, position->x, position->y, position->z);
    if (g_motnEntityEuler)
        MATRIX_CALL(SetViewMatrixFromEuler)(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
    MATRIX_TRANSFORM_POINT(nodes->effectorPosition, nodes->effectorPosition);
    Matrix4x4_Push(nullptr);
    LoadMatrix(&g_pMotion->rootTransformCache);
    visible = MT5_TestPrimaryClipSphere(&nodes->effectorPosition, 1.8f);
    MATRIX_CALL(Pop)(1);
    if (visible || stage < 2)
        MOTN_EvaluateFCVNodes(frame, nodes + 1, rootOffset);
    MATRIX_CALL(Pop)(1);
    return visible;
}

void MOTN_EvaluateSecondaryFCVPose(float frame, MotionNodeRuntime *nodes) {
    memset(&(g_RootMotionVector), 0, sizeof(g_RootMotionVector));
    g_pMotion->sourceNodes = nullptr;
    MOTN_ReadNodePosition(frame, nodes);
    MOTN_EvaluateSecondaryFCVHierarchy(frame, nodes, 0);
}

void MOTN_EvaluateFCVNodes(float frame, MotionNodeRuntime *nodes, Vector3 *rootOffset) {
    const bool applyLocal = rootOffset != nullptr;
    const bool applyWorld = rootOffset != nullptr;
    for (; nodes->nodeId != -1; ++nodes) {
        int32_t target;
        MOTN_ReadNodeRotation(frame, nodes);
        if (nodes->templateParentOrMode != 4)
            continue;
        MOTN_ReadNodePosition(frame, nodes);
        target = 10;
        {
        MotionInformationWork *const motion = g_pMotion;
        switch (nodes->nodeId) {
        case 3:
            target = 1;
            break;
        case 6:
            target = 2;
            if (rootOffset)
                MATRIX_TRANSFORM_POINT(nodes->effectorPosition, *rootOffset);
            break;
        case 11:
            target = 3;
            if (rootOffset)
                MATRIX_TRANSFORM_POINT(nodes->effectorPosition, motion->basePoseAnklePosition[0]);
            break;
        case 17:
            target = 4;
            if (rootOffset)
                MATRIX_TRANSFORM_POINT(nodes->effectorPosition, motion->basePoseAnklePosition[1]);
            break;
        case 21:
            target = 5;
            break;
        case 26:
            target = 6;
            break;
        case 33:
            target = 7;
            break;
        }
        if (target != 10) {
            if (motion->localTargets[target] && applyLocal)
                nodes->effectorPosition = *motion->localTargets[target];
            if (motion->worldTargets[target] && applyWorld && target != 4 && target != 3) {
                nodes->effectorPosition = *motion->worldTargets[target];
                continue;
            }
        }
        MATRIX_TRANSFORM_POINT(nodes->effectorPosition, nodes->effectorPosition);
    }
    }
}

#endif
