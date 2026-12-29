#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_PRIMARY_DC_HPP)
#define SHENMUE_S1_MOTION_PRIMARY_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <stdbool.h>
#include <stdint.h>

extern const int8_t kMotionEulerNodeTriplets[11][3];

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_decode_dc.h"

void MOTN_CaptureIKNodePositions(MotionNodeRuntime *nodes, int32_t count);
uint32_t MOTN_GetAnimationFlag(uint16_t animationId);
int32_t MOTI_SetTransitionAnimation(MotionInformationPrefix *motion, uint16_t animationId);
int32_t MOTI_StartPrimaryAnimation(MotionInformationPrefix *motion, uint16_t animationId);
void MOTN_CaptureNodeEulerAngles(MotionNodeRuntime *nodes);
extern int32_t g_motionRestartedDuringBlend;

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"

#if defined(SHENMUE_S1_SHC)
uint16_t MOTN_GetChainedAnimationId(uint16_t animationId);
#endif

void MOTN_CaptureIKNodePositions(MotionNodeRuntime *nodes);
void MOTN_CaptureNodeEulerAngles(MotionNodeRuntime *nodes);
int32_t MOTN_LoadTransitionNodes(MotionInformationWork *motion, uint16_t animationId);
int32_t PlayMotionForRyo(MotionInformationWork *motion, uint16_t animationId);
int32_t ApplyBasePose(MotionInformationWork *motion, uint16_t animationId);
void MOTN_InitializeRigNodes(MotionNodeRuntime *nodes, int32_t rig, MotionNodeRuntime *previousNodes, float scale);
void MOTN_BindAnimationChannels(
    MotionNodeRuntime *nodes, SHEN_CONST MotnAnimationHeader *animation, int32_t rig, MotnKeyframeChannel *channels, MotionNodeRuntime *previousNodes);
void MOTN_MirrorRigChannels(MotionNodeRuntime *nodes);
#if defined(SHENMUE_S1_SHC)
void MOTN_AssignRawChannelSlots(MotionNodeRuntime *nodes, int32_t id);
#else
void MOTN_AssignRawChannelSlots(MotionNodeRuntime *nodes, uint16_t animationId);
#endif

#endif

#endif
