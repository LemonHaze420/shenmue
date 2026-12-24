#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/input_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/time_dc.h"
#include "s1/event_camera_dc.h"

void Script_GetCurrentFrameCount(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(g_eventCameraFrame)));
}

void Script_GetControllerInput(ScenarioContext *context, void *params) {
    uint16_t result;
    InputSlot *const input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());

    switch (*((const uint32_t *)(params))) {
    case 0:
        result = input->held;
        break;
    case 1:
        result = input->pressedPriority;
        break;
    case 2:
        result = input->repeatedPresses;
        break;
    case 3:
        result = input->triggers[0];
        break;
    case 4:
        result = input->triggers[1];
        break;
    case 5:
        result = input->leftStickX;
        break;
    case 6:
        result = input->leftStickY;
        break;
#if SHENMUE_IS_S1
    case 7:
        result = input->u.rawPressed;
        break;
#endif
    }
    SCEN_WriteAccumulatorWord(context, result);
}

void Script_GetInputData(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    uint16_t result;
    InputSlot *const slots = g_inputState.slots;
    switch (*((const int32_t *)(params) + 1)) {
    case 0:
        result = slots[*((const int32_t *)(params))].held;
        break;
    case 1:
        result = slots[*((const int32_t *)(params))].pressedPriority;
        break;
    case 2:
        result = slots[*((const int32_t *)(params))].repeatedPresses;
        break;
    case 3:
        result = slots[*((const int32_t *)(params))].triggers[0];
        break;
    case 4:
        result = slots[*((const int32_t *)(params))].triggers[1];
        break;
    case 5:
        result = slots[*((const int32_t *)(params))].leftStickX;
        break;
    case 6:
        result = slots[*((const int32_t *)(params))].leftStickY;
        break;
    case 7:
        result = slots[*((const int32_t *)(params))].u.rawPressed;
        break;
    }
    SCEN_WriteAccumulatorWord(context, result);
#else
    InputSlot *input;
    uint16_t result;
    const int32_t *const words = ((const int32_t *)(params));
    input = &(g_inputState.slots[words[0]]);

    switch (words[1]) {
    case 0:
        result = input->held;
        break;
    case 1:
        result = input->pressedPriority;
        break;
    case 2:
        result = input->repeatedPresses;
        break;
    case 4:
        result = input->leftStickX;
        break;
    case 5:
        result = input->leftStickY;
        break;
    case 6:
        result = input->triggers[0];
        break;
    case 7:
        result = input->triggers[1];
        break;
    }
    context->stack->accumulator = result;
#endif
}

void Script_timeSetUpdateEnabled(ScenarioContext *unused, void *params) {
    TIME_SetUpdateEnabled(((uint8_t)(*((const uint32_t *)(params)))));
}

#endif
