#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_SECONDARY_POSE_DC_HPP)
#define SHENMUE_S1_MOTION_SECONDARY_POSE_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_dc.h"

extern Matrix4x4 g_motnSecondaryAnchorFrame;
extern Vector3 g_motnSecondaryRootDisplacement;
void MOTN_EvaluateSecondaryFCVPose(float frame, MotionNodeRuntime *nodes);
void MOTN_EvaluateSecondaryFCVHierarchy(float frame, MotionNodeRuntime *node, int32_t publish);
void MOTN_SampleSecondaryNodeRotation(float frame, MotionNodeRuntime *node);
void MOTN_SolveSecondaryFCVBoneChain(float frame, MotionNodeRuntime *node);
void MOTN_EvaluateRawSecondaryPose(MotionInformationPrefix *motion, MotionNodeRuntime *nodes);

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"

extern Matrix4x4 g_motnSecondaryAnchorFrame;
extern Vector3 g_motnSecondaryTargets[10];
void MOTN_EvaluateSecondaryFCVPose(float frame, MotionNodeRuntime *nodes);
void MOTN_EvaluateSecondaryFCVHierarchy(float frame, MotionNodeRuntime *node, int32_t publish);
void MOTN_SampleSecondaryNodeRotation(float frame, MotionNodeRuntime *node);
void MOTN_SolveSecondaryFCVBoneChain(float frame, MotionNodeRuntime *node);
void MOTN_EvaluateRawSecondaryPose(MotionInformationWork *motion, MotionNodeRuntime *nodes);
void MOTN_LinkSecondaryNodes(MotionNodeRuntime *nodes, MotionNodeRuntime *source);

#endif

#endif
