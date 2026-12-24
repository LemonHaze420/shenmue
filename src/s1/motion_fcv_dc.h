#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_FCV_DC_HPP)
#define SHENMUE_S1_MOTION_FCV_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
extern const float kMotionMirrorDirections[4][6];

#endif

#include "s1/motion_keyframes_dc.h"

extern Vector3 g_RootMotionVector;
extern uint32_t g_motnMirror;
extern uint32_t g_motnReverse;
float MOTN_ReadReverseKeyframe(MotnKeyframeChannel *channel, float time);
void MOTN_ReadNodePosition(float frame, MotionNodeRuntime *node);
void MOTN_ReadNodeRotation(float frame, MotionNodeRuntime *node);

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void MOTN_ReadDefaultNodeRotation(float frame, MotionNodeRuntime *node);
#endif

#endif
