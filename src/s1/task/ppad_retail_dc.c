#include "s1/task/ppad_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/input_dc.h"

int32_t g_ppadNeedsSetup = 0;

void PPAD_RequestSetup() {
    g_ppadNeedsSetup = 1;
}

void PPAD_Callback(TaskData *unused0) {
    if (g_ppadNeedsSetup) {
        InputSlot *input;
        g_ppadNeedsSetup = 0;
        input = &(g_inputState.slots[0]);
        input->repeatedPresses = 0x200;
        input->pressedPriority = 0x200;
        input->previousHeld = 0x200;
        input->held = 0x200;
        input->rightStickY = 0;
        input->rightStickX = 0;
        input->triggers[1] = 0;
        input->triggers[0] = 0;
        input->leftStickY = 0x80;
        input->leftStickX = 0x80;
    }
}

void PPAD_Init(uint16_t queue) {
    g_ppadNeedsSetup = 0;
    HLib_EnqueueTaskWithParameter(PPAD_Callback, queue, 2, 0);
}

#endif
