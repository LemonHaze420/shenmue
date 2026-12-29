#include "shenmue_dc.h"
#include "s1/task/char_hand_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void HND_SetTargetFrame(int32_t frame, HandAnimationState *animation, Matrix4x4 *matrices) {
    (void)matrices;
    HND_ComputeTargetDeltas(frame, animation);
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void HND_NoOp_0(void) {
}
#endif

#endif
