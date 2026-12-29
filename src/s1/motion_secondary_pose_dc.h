#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_SECONDARY_POSE_DC_HPP)
#define SHENMUE_S1_MOTION_SECONDARY_POSE_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_DEMO
#include "s1/motion_dc.h"

extern Vector3 g_motnSecondaryRootDisplacement;
void MOTN_EvaluateRawSecondaryPose(MotionInformationPrefix *motion, MotionNodeRuntime *nodes);
#else
#include "s1/task/char_retail_dc.h"

extern Vector3 g_motnSecondaryTargets[10];
void MOTN_EvaluateRawSecondaryPose(MotionInformationWork *motion, MotionNodeRuntime *nodes);
void MOTN_LinkSecondaryNodes(MotionNodeRuntime *nodes, MotionNodeRuntime *source);
#endif

extern Matrix4x4 g_motnSecondaryAnchorFrame;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void MOTN_EvaluateSecondaryFCVPose(MotionNodeRuntime *nodes, float frame);
#else
void MOTN_EvaluateSecondaryFCVPose(float frame, MotionNodeRuntime *nodes);
#endif
#if defined(SHENMUE_S1_SHC)
void MOTN_EvaluateSecondaryFCVHierarchy(MotionNodeRuntime *node, float frame, int32_t publish);
void MOTN_SampleSecondaryNodeRotation(MotionNodeRuntime *node, float frame);
void MOTN_SolveSecondaryFCVBoneChain(MotionNodeRuntime *node, float frame);
#else
void MOTN_EvaluateSecondaryFCVHierarchy(float frame, MotionNodeRuntime *node, int32_t publish);
void MOTN_SampleSecondaryNodeRotation(float frame, MotionNodeRuntime *node);
void MOTN_SolveSecondaryFCVBoneChain(float frame, MotionNodeRuntime *node);
#endif

#endif

#endif
