#include "s1/task/conv_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/initialization_dc.h"

uint32_t g_conversationCueStartTicks = 0;
uint32_t g_conversationStartTicks = 0;
uint32_t g_conversationPausedCueTicks = 0;
uint32_t g_conversationPausedTicks = 0;

void CONV_SetPaused(int32_t paused) {
    volatile uint32_t *timer;
#if SHENMUE_IS_S1
    if (!g_conversationCameraEnabled)
        return;
#else
    if (!g_Conv.conversationCameraOverrideActive)
        return;
#endif
    timer = ((volatile uint32_t *)(kTimerCounterRegister));
    if (paused) {
        g_conversationPausedCueTicks = *timer - g_conversationCueStartTicks;
        g_conversationPausedTicks = *timer - g_conversationStartTicks;
    } else {
        g_conversationCueStartTicks = *timer - g_conversationPausedCueTicks;
        g_conversationStartTicks = *timer - g_conversationPausedTicks;
    }
}

#endif
