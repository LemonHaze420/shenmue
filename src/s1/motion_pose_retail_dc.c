#include "s1/motion_pose_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_secondary_pose_dc.h"

#if defined(SHENMUE_S1_SHC)
void MOTN_EvaluateSecondaryFCVPose(MotionNodeRuntime *nodes, float frame) {
#else
void MOTN_EvaluateSecondaryFCVPose(float frame, MotionNodeRuntime *nodes) {
#endif
    g_RootMotionVector.x = g_RootMotionVector.y = g_RootMotionVector.z = 0.0f;
    g_pMotion->sourceNodes = nullptr;
    MOTN_ReadNodePosition(frame, nodes);
#if defined(SHENMUE_S1_SHC)
    MOTN_EvaluateSecondaryFCVHierarchy(nodes, frame, 0);
#else
    MOTN_EvaluateSecondaryFCVHierarchy(frame, nodes, 0);
#endif
}

#endif
