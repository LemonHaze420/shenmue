#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_PENDING_DC_HPP)
#define SHENMUE_S1_MOTION_PENDING_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_primary_dc.h"

extern const uint16_t kMotionBasePoseAnimations[21];
int32_t MOTI_ResolvePendingAnimation(MotionInformationPrefix *motion, uint16_t animationId);
int32_t MOTI_ApplyPrimaryAnimation(MotionInformationPrefix *motion, uint16_t animationId);

#endif

#endif
