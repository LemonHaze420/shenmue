#include "s2/pad_control_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

namespace shenmue {
namespace s2 {

std::int32_t g_prePadConfirmPulse;

// @verified - d
void PrePadControl_Callback(void *) {
    if (g_prePadConfirmPulse) {
        g_prePadConfirmPulse = 0;
        LegacyInputSlot &input = g_inputBuffer[0];
        input.held = input.previousHeld = input.pressedPriority = input.repeatedPresses = 0x200;
        input.triggers[0] = input.triggers[1] = input.rightStickX = input.rightStickY = 0;
        input.leftStickX = input.leftStickY = 0x80;
    }
}

// @verified - d
HLib::Task *Queue_PrePadControlTask(std::int8_t nextFunctionIndex) {
    g_prePadConfirmPulse = 0;
    return HLib::EnqueueTaskWithParameter(PrePadControl_Callback, nextFunctionIndex, 2, 0, TASK_PPAD);
}

// @verified - d
void padEnableTask() {
    g_prePadConfirmPulse = 1;
}

} // namespace s2
} // namespace shenmue

#endif
