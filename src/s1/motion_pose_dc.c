#include "shenmue_dc.h"
#include "s1/motion_pose_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/dynamic_map_dc.h"
#include <mathf.h>

#if SHENMUE_IS_DEMO
const Vector3i *g_motnEntityEuler;
float g_motnTimerRef;
float g_motnFrameEnd;
float g_motnFrameStart;
float g_motnResidualTime;
void (*g_motionRotationSampler)(float, MotionNodeRuntime *);
#endif

void MOTN_ExtractRootMotion(MotionNodeRuntime *root, float frame) {
    Vector3 wrap;
    float *const wrapX = &wrap.x;
    float *const wrapZ = &wrap.z;
    *wrapZ = 0.0f;
    wrap.y = 0.0f;
    *wrapX = 0.0f;
    g_RootMotionVector.z = 0.0f;
    g_RootMotionVector.y = 0.0f;
    g_RootMotionVector.x = 0.0f;
    if (!g_motnReverse && g_motnResidualTime > 0.0f) {
        MOTN_ReadNodePosition(SHEN_CEIL(g_motnFrameEnd) - g_motnResidualTime, root);
        *wrapX = -root->effectorPosition.x;
        *wrapZ = -root->effectorPosition.z;
        MOTN_ReadNodePosition(SHEN_CEIL(g_motnFrameEnd), root);
        *wrapX += root->effectorPosition.x;
        *wrapZ += root->effectorPosition.z;
        g_motnTimerRef = g_motnFrameStart;
    }
    if (!(g_motnTimerRef < 0.0f)) {
        MOTN_ReadNodePosition(g_motnTimerRef, root);
        g_RootMotionVector.x = -root->effectorPosition.x;
        g_RootMotionVector.z = -root->effectorPosition.z;
    }
    g_RootMotionVector.x += *wrapX;
    g_RootMotionVector.z += *wrapZ;
    MOTN_ReadNodePosition(frame, root);
    MOTN_ReadNodeRotation(frame, root);
}

#if SHENMUE_IS_DEMO

void MOTN_EvaluateFCVNodes(float frame, MotionNodeRuntime *nodes, Vector3 *rootOffset) {
    const bool applyLocal = rootOffset != nullptr;
    const bool applyWorld = rootOffset != nullptr;
    for (; nodes->nodeId != -1; ++nodes) {
        int32_t target;
    MotionInformationPrefix * motion;

        g_motionRotationSampler(frame, nodes);
        if (nodes->templateParentOrMode != 4)
            continue;
        MOTN_ReadNodePosition(frame, nodes);
        target = 10;
        motion = g_pMotion;
        switch (nodes->nodeId) {
        case 3:
            target = 1;
            break;
        case 6:
            target = 2;
            if (rootOffset)
                Matrix4x4_TransformPoint(&nodes->effectorPosition, rootOffset);
            break;
        case 11:
            target = 3;
            if (rootOffset)
                Matrix4x4_TransformPoint(&nodes->effectorPosition, &(motion->basePoseAnklePosition[0]));
            break;
        case 17:
            target = 4;
            if (rootOffset)
                Matrix4x4_TransformPoint(&nodes->effectorPosition, &(motion->basePoseAnklePosition[1]));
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
            if (motion->worldTargets[target] && applyWorld) {
                nodes->effectorPosition = *motion->worldTargets[target];
                continue;
            }
        }
        Matrix4x4_TransformPoint(&nodes->effectorPosition, &(nodes->effectorPosition));
    }
}

int32_t MOTN_EvaluatePrimaryFCVPose(float frame, MotionNodeRuntime *nodes, const Vector3 *position, int8_t stage, Vector3 *rootOffset) {
    int32_t visible;
    Vector3 view;
    MOTN_ExtractRootMotion(nodes, frame);
    if (g_pMotion->motionFlags & 0x400U) {
        g_RootMotionVector.x -= nodes->effectorPosition.x;
        g_RootMotionVector.y -= nodes->effectorPosition.y;
        g_RootMotionVector.z -= nodes->effectorPosition.z;
        nodes->effectorPosition.x = 0.0f;
        nodes->effectorPosition.y = 0.0f;
        nodes->effectorPosition.z = 0.0f;
    } else if (g_pMotion->motionFlags & 8U) {
        g_RootMotionVector.x -= nodes->effectorPosition.x;
        g_RootMotionVector.z -= nodes->effectorPosition.z;
        nodes->effectorPosition.x = 0.0f;
        nodes->effectorPosition.z = 0.0f;
    }
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    if (position)
        Matrix4x4_preTranslate(position->x, position->y, position->z);
    if (g_motnEntityEuler)
        Matrix4x4_SetViewMatrixFromEuler(g_motnEntityEuler->x, g_motnEntityEuler->y, g_motnEntityEuler->z);
    Matrix4x4_TransformPoint(&nodes->effectorPosition, &(nodes->effectorPosition));
    Matrix4x4_Push(nullptr);
    LoadMatrix(&g_pMotion->rootTransformCache);
    visible = MT5_TestPrimaryClipSphere(&nodes->effectorPosition, 2.0f);

    Matrix4x4_TransformPoint(&nodes->effectorPosition, &view);
    Matrix4x4_Pop(1);
    if (visible || stage < 2) {
        g_motionRotationSampler = Vector3_CalcMagnitude(&view) < 20.0f ? MOTN_ReadNodeRotation : MOTN_ReadDefaultNodeRotation;
        MOTN_EvaluateFCVNodes(frame, nodes + 1, rootOffset);
    }
    Matrix4x4_Pop(1);
    return visible;
}

#endif

#endif
