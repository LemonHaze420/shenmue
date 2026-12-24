#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_TWIST_DC_HPP)
#define SHENMUE_S1_MOTION_TWIST_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_dc.h"

int32_t MOTN_ApplyHandTwist(MotionNodeRuntime *node, float blend);

#endif

#endif
