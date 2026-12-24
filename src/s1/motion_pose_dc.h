#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_POSE_DC_HPP)
#define SHENMUE_S1_MOTION_POSE_DC_HPP

#include "shenmue_dc.h"

#include "s1/motion_fcv_dc.h"

extern const Vector3i *g_motnEntityEuler;
extern float g_motnTimerRef;
extern float g_motnFrameEnd;
extern float g_motnFrameStart;
extern float g_motnResidualTime;

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
extern void (*g_motionRotationSampler)(float, MotionNodeRuntime *);
#endif

void MOTN_ExtractRootMotion(MotionNodeRuntime *root, float frame);
void MOTN_EvaluateFCVNodes(float frame, MotionNodeRuntime *nodes, Vector3 *rootOffset);
int32_t MOTN_EvaluatePrimaryFCVPose(float frame, MotionNodeRuntime *nodes, const Vector3 *position, int8_t stage, Vector3 *rootOffset);

#endif
