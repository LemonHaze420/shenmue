#include "s1/task/scen/selection_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/input_dc.h"

void UpdateTrialSelectionNavigation(SHEN_CONST InputSlot *input) {
    const uint16_t buttons = input->pressedPriority | input->repeatedPresses;
    int32_t *counter;
    int32_t next;
    int32_t canMove;
    if (buttons & 0x4000U) {
        counter = &g_trialSelectionRepeatLeft;
        next = g_trialSelectionSlot - 1;
        canMove = g_trialSelectionSlot > 0 && g_trialSelectionSlot != 10;
        g_trialSelectionRepeatRight = 0;
        g_trialSelectionRepeatUp = 0;
        g_trialSelectionRepeatDown = 0;
    } else if (buttons & 0x8000U) {
        counter = &g_trialSelectionRepeatRight;
        next = g_trialSelectionSlot + 1;
        canMove = g_trialSelectionSlot != 5 && g_trialSelectionSlot < 11;
        g_trialSelectionRepeatLeft = 0;
        g_trialSelectionRepeatUp = 0;
        g_trialSelectionRepeatDown = 0;
    } else if (buttons & 0x1000U) {
        counter = &g_trialSelectionRepeatUp;
        next = g_trialSelectionSlot - 6;
        canMove = g_trialSelectionSlot >= 10;
        g_trialSelectionRepeatLeft = 0;
        g_trialSelectionRepeatRight = 0;
        g_trialSelectionRepeatDown = 0;
    } else if (buttons & 0x2000U) {
        counter = &g_trialSelectionRepeatDown;
        next = g_trialSelectionSlot + 6;
        if (next < 10)
            next = 10;
        canMove = g_trialSelectionSlot < 10;
        g_trialSelectionRepeatLeft = 0;
        g_trialSelectionRepeatRight = 0;
        g_trialSelectionRepeatUp = 0;
    } else {
        g_trialSelectionRepeatLeft = 0;
        g_trialSelectionRepeatRight = 0;
        g_trialSelectionRepeatUp = 0;
        g_trialSelectionRepeatDown = 0;
        return;
    }
    if (canMove && (!*counter || *counter > 15)) {
        g_trialSelectionTransitionCurve = *counter ? kTrialSelectionFastCurve : kTrialSelectionSlowCurve;
        g_trialSelectionTransitionFrames = *counter ? 5 : 7;
        g_trialSelectionPreviousSlot = g_trialSelectionSlot;
        g_trialSelectionSlot = next;
        g_trialSelectionFrame = 0;
        g_trialSelectionStage = SwitchSlot;
    }
    ++*counter;
}

void UpdateTrialSelectionRepeat(SHEN_CONST InputSlot *input) {
    const uint16_t buttons = input->pressedPriority | input->repeatedPresses;
    if (buttons & 0x4000U) {
        ++g_trialSelectionRepeatLeft;
        g_trialSelectionRepeatRight = 0;
        g_trialSelectionRepeatUp = 0;
        g_trialSelectionRepeatDown = 0;
    } else if (buttons & 0x8000U) {
        ++g_trialSelectionRepeatRight;
        g_trialSelectionRepeatLeft = 0;
        g_trialSelectionRepeatUp = 0;
        g_trialSelectionRepeatDown = 0;
    } else if (buttons & 0x1000U) {
        ++g_trialSelectionRepeatUp;
        g_trialSelectionRepeatLeft = 0;
        g_trialSelectionRepeatRight = 0;
        g_trialSelectionRepeatDown = 0;
    } else if (buttons & 0x2000U) {
        ++g_trialSelectionRepeatDown;
        g_trialSelectionRepeatLeft = 0;
        g_trialSelectionRepeatRight = 0;
        g_trialSelectionRepeatUp = 0;
    } else {
        g_trialSelectionRepeatLeft = 0;
        g_trialSelectionRepeatRight = 0;
        g_trialSelectionRepeatUp = 0;
        g_trialSelectionRepeatDown = 0;
    }
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const float kTrialSelectionSlowCurve[7] = {0.022727f, 0.113635994f, 0.318182f, 0.68181795f, 0.886364f, 0.977273f, 1.0f};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const float kTrialSelectionFastCurve[5] = {0.052631997f, 0.263158f, 0.736842f, 0.94736797f, 1.0f};
#endif
