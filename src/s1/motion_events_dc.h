#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_EVENTS_DC_HPP)
#define SHENMUE_S1_MOTION_EVENTS_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_DEMO
#include "s1/motion_dc.h"
#else
#include "s1/task/char_retail_dc.h"
#include "platform/dc/motion_file_dc.h"
#endif

extern int8_t g_motionSoundMode;
const SHEN_BYTE *MOTN_FindFrameEvent(int8_t eventType, uint16_t animationId, float firstFrame, float lastFrame, int32_t occurrence);
int32_t MOTN_FindSoundCommand(uint16_t animationId, float firstFrame, float lastFrame);
#if SHENMUE_IS_DEMO
const SHEN_BYTE *MOTN_FindHandCommand(MotionInformationPrefix *motion, int32_t occurrence);
#else
const SHEN_BYTE *MOTN_FindHandCommand(MotionInformationWork *motion, int32_t occurrence);
uint32_t GetRandomSoundEffectForAnim(uint16_t animationId, float firstFrame, float lastFrame);
#endif

#endif

#endif
