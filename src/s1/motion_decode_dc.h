#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_DECODE_DC_HPP)
#define SHENMUE_S1_MOTION_DECODE_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_rigs_dc.h"

void MOTN_InitializeRigNodes(int32_t count, MotionNodeRuntime *nodes, int32_t rig, float scale);
void MOTN_BindAnimationChannels(MotionNodeRuntime *nodes, SHEN_CONST MotnAnimationHeader *animation, int32_t rig, MotnKeyframeChannel *channels);
void MOTN_MirrorRigChannels(int32_t count, MotionNodeRuntime *nodes);
void MOTN_AssignRawChannelSlots(MotionNodeRuntime *nodes, uint16_t animationId);
int32_t MOTN_PlaySecondaryMotion(MotionInformationPrefix *motion, uint16_t animationId, int16_t nodeId, float start, float end, uint32_t flags);
int32_t MOTN_TryPlaySecondaryMotion(MotionInformationPrefix *motion, uint16_t animationId, int16_t nodeId, float start, int32_t flags);

#endif

#endif
