#include "shenmue_dc.h"
#include "s1/motion_manager_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_decode_dc.h"
#include "s1/motion_head_dc.h"
#if SHENMUE_IS_S1
#include "s1/motion_registry_dc.h"
#endif
#include "platform/dc/sdk_dc.h"
#include "common/matrix_stack_dc.h"
#include <mathf.h>

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO
#include "s1/motion_head_update_dc.inc"
#endif

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO
#include "s1/motion_look_point_animation_dc.inc"
#endif

#if SHENMUE_IS_DEMO

void MOTI_StopLookPointMotion(MotionInformationPrefix *motion) {
    motion->headLookModeOverride = 0;
    MOTN_RequestSecondaryMotionStop(motion);
    motion->secondaryBlendFrames = 8;
}

#endif

#endif
