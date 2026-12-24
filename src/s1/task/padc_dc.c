#include "shenmue_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/input_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <string.h>

Task *g_pPadCaptureTask = nullptr;

#if !SHENMUE_IS_S1
void PADC_ResetEntries() {
    int32_t index;
    PadCaptureTaskData *const work = ((PadCaptureTaskData *)(HLib_GetTaskDataForTask(g_pPadCaptureTask)));
    work->currentBoundEntry = nullptr;
    for (index = 0; index < 16; ++index) {
        work->entries[(int16_t)(index)].flags = 0;
        work->entries[(int16_t)(index)].input.held = 0;
        PADC_ClearInput(&work->entries[(int16_t)(index)].input);
    }
}
#endif

void PADC_Init(int16_t queue) {
#if SHENMUE_IS_S1
    int32_t index;
    PadCaptureTaskData *work;
    g_pPadCaptureTask = HLib_EnqueueTaskWithParameter(PADC_Task_Callback, queue, 2, sizeof(PadCaptureTaskData));
    work = ((PadCaptureTaskData *)(HLib_GetTaskDataForTask(g_pPadCaptureTask)));
    work->currentBoundEntry = nullptr;
    for (index = 0; index < 16; ++index) {
        work->entries[(int16_t)(index)].flags = 0;
        work->entries[(int16_t)(index)].input.held = 0;
        PADC_ClearInput(&work->entries[(int16_t)(index)].input);
    }
#else
    g_pPadCaptureTask = HLib_EnqueueTaskWithParameter(PADC_Task_Callback, queue, 2, sizeof(PadCaptureTaskData));
#endif
}

void PADC_Task_Callback(TaskData *data) {
    int32_t index;
    PadCaptureTaskData *const work = ((PadCaptureTaskData *)(data));
    for (index = 0; index < 16; ++index) {
        if (work->entries[(int16_t)(index)].flags & 1U) {
            if (work->entries[(int16_t)(index)].flags & 2U)
                work->entries[(int16_t)(index)].input = g_inputState.slots[0];
            else
                PADC_ClearInput(&work->entries[(int16_t)(index)].input);
        }
    }
}

void PADC_ClearInput(InputSlot *input) {
    input->previousHeld = input->held;
    input->unknownMask = 0;
    input->held = 0;
    input->pressedPriority = 0;
    input->repeatedPresses = 0;
    input->leftStickX = 0x80;
    input->leftStickY = 0x80;
    input->triggers[0] = 0;
    input->triggers[1] = 0;
}

PadCaptureEntry *AllocateClearedPADCEntry() {
    int32_t index;
    PadCaptureTaskData *const work = ((PadCaptureTaskData *)(HLib_GetTaskDataForTask(g_pPadCaptureTask)));
    for (index = 0; index < 16; ++index) {
        if (!(work->entries[(int16_t)(index)].flags & 1U))
            break;
    }
    work->entries[(int16_t)(index)].flags |= 1U;
    work->entries[(int16_t)(index)].input.held = 0;
    PADC_ClearInput(&work->entries[(int16_t)(index)].input);
    return &work->entries[(int16_t)(index)];
}

void PADC_ReleaseEntry(PadCaptureEntry *entry) {
    HLib_GetTaskDataForTask(g_pPadCaptureTask);
    if (entry->flags & 2U)
        shenUpdateInputsInto(nullptr);
    entry->flags ^= 1U;
}

PadCaptureEntry *shenUpdateInputsInto(PadCaptureEntry *entry) {
    PadCaptureEntry *previous;
    PadCaptureTaskData *const work = ((PadCaptureTaskData *)(HLib_GetTaskDataForTask(g_pPadCaptureTask)));
    if (entry && !(entry->flags & 1U))
        entry = nullptr;
    previous = work->currentBoundEntry;
    if (entry != previous) {
        if (previous) {
            PADC_ClearInput(&previous->input);
            previous->flags &= ~2U;
        }
        if (entry) {
            entry->input = g_inputState.slots[0];
            entry->flags |= 2U;
        }
        work->currentBoundEntry = entry;
    }
    return previous;
}

InputSlot *PADC_GetInput(PadCaptureEntry *entry) {
    return &entry->input;
}

int32_t PADC_IsEntryCaptured(const PadCaptureEntry *entry) {
    if (entry->flags & 2U)
        return 1;
    return 0;
}

#endif
