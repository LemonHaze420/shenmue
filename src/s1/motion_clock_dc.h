#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_CLOCK_DC_HPP)
#define SHENMUE_S1_MOTION_CLOCK_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <stdbool.h>
#include <stdint.h>
#include "s1/motion_dc.h"

int32_t MOTN_AdvanceFrameTimer(
    float *timer, float *reference, float *residual, int32_t loop, int32_t reverse, int32_t compensateWrap, float start, float end, float delta);
float MOTN_CalculateBlendRatio(int32_t elapsed, int32_t total);
#if defined(SHENMUE_TARGET_S1_DC_EU) || (defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_PASSPORT))
float MOTN_CalculateFrameBlendRatio(float elapsed, float total);
#endif
#if SHENMUE_IS_DEMO
void MOTI_ApplyRequestedFrame(MotionInformationPrefix *motion);

#endif

#endif

#endif
