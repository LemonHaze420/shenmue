#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_INFORMATION_DC_HPP)
#define SHENMUE_S1_MOTION_INFORMATION_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_dc.h"

void MOTI_InitializeBase(MotionInformationPrefix *motion);
void MOTI_Initialize(MotionInformationPrefix *motion);
void MOTI_InitializeCommon(MotionInformationPrefix *motion);
void MOTI_Cleanup(MotionInformationPrefix *motion);

#endif

#endif
