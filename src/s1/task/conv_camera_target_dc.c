#include "shenmue_dc.h"
#include "s1/task/conv_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scnt_dc.h"

void CONV_SetCameraTarget(int32_t index, const Vector3 *point) {
    g_Conv.interactionCueLocation = *point;
}

void CONV_ClearCueStartCount() {
    g_Conv.cueStartCount = 0;
}

int8_t CONV_UpdateDoorInteractionReady() {
    ConversationCameraState *const conv = &g_Conv;
    if (g_freetalk_timer_complete_flag)
        ++conv->doorInteractionReadyFrameCount;
    else
        conv->doorInteractionReadyFrameCount = 0;
    if (conv->doorInteractionReadyFrameCount >= 10)
        return 1;
    return 0;
}

#endif
