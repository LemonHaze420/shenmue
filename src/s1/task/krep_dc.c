#include "shenmue_dc.h"
#include "s1/task/krep_dc.h"
#include "s1/hlib_dc.h"
#include "s1/input_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

void HLTaskFunc_KeyRepeat(TaskData *taskData) {
    uint32_t held;
#if MATCHING
    volatile uint16_t heldSlot;
#endif
    uint16_t pressed;
    uint16_t repeated;
    KeyRepeatTaskData *const data = ((KeyRepeatTaskData *)(taskData));
    pressed = g_inputState.slots[data->inputIndex].pressedPriority;
#if MATCHING
    heldSlot = g_inputState.slots[data->inputIndex].held;
    held = heldSlot;
#else
    held = g_inputState.slots[data->inputIndex].held;
#endif
    repeated = pressed;
    if ((held & 0x1000) != 0) {
        if ((pressed & 0x1000) != 0) {
            data->repeatCountdown[0] = 15;
        } else if (--data->repeatCountdown[0] < 0) {
            data->repeatCountdown[0] = 0;
            repeated |= 0x1000;
        }
    }
    if ((held & 0x2000) != 0) {
        if ((pressed & 0x2000) != 0) {
            data->repeatCountdown[1] = 15;
        } else if (--data->repeatCountdown[1] < 0) {
            data->repeatCountdown[1] = 0;
            repeated |= 0x2000;
        }
    }
    if ((held & 0x4000) != 0) {
        if ((pressed & 0x4000) != 0) {
            data->repeatCountdown[2] = 15;
        } else if (--data->repeatCountdown[2] < 0) {
            data->repeatCountdown[2] = 0;
            repeated |= 0x4000;
        }
    }
    if ((held & 0x8000) != 0) {
        if ((pressed & 0x8000) != 0) {
            data->repeatCountdown[3] = 15;
        } else if (--data->repeatCountdown[3] < 0) {
            data->repeatCountdown[3] = 0;
            repeated |= 0x8000;
        }
    }
    if ((held & 0x0040) != 0) {
        if ((pressed & 0x0040) != 0) {
            data->repeatCountdown[4] = 15;
        } else if (--data->repeatCountdown[4] < 0) {
            data->repeatCountdown[4] = 0;
            repeated |= 0x0040;
        }
    }
    if ((held & 0x0080) != 0) {
        if ((pressed & 0x0080) != 0) {
            data->repeatCountdown[5] = 15;
        } else if (--data->repeatCountdown[5] < 0) {
            data->repeatCountdown[5] = 0;
            repeated |= 0x0080;
        }
    }
    if ((held & 0x0400) != 0) {
        if ((pressed & 0x0400) != 0) {
            data->repeatCountdown[6] = 15;
        } else if (--data->repeatCountdown[6] < 0) {
            data->repeatCountdown[6] = 0;
            repeated |= 0x0400;
        }
    }
    if ((held & 0x0200) != 0) {
        if ((pressed & 0x0200) != 0) {
            data->repeatCountdown[7] = 15;
        } else if (--data->repeatCountdown[7] < 0) {
            data->repeatCountdown[7] = 0;
            repeated |= 0x0200;
        }
    }
    g_inputState.slots[data->inputIndex].repeatedPresses = repeated;
}

int32_t krepEnqueue(uint32_t inputIndex) {
    Task *task;
    KeyRepeatTaskData *data;
    if (inputIndex < 4) {
        task = HLib_EnqueueTaskWithParameter(HLTaskFunc_KeyRepeat, 15, 2, sizeof(KeyRepeatTaskData));
        if (task) {
            data = (KeyRepeatTaskData *)HLib_GetTaskDataForTask(task);
            data->inputIndex = inputIndex;
            data->repeatCountdown[0] = 15;
            data->repeatCountdown[1] = 15;
            data->repeatCountdown[2] = 15;
            data->repeatCountdown[3] = 15;
            data->repeatCountdown[4] = 15;
            data->repeatCountdown[5] = 15;
            data->repeatCountdown[6] = 15;
            data->repeatCountdown[7] = 15;
            data->trailingCountdown = 15;
            return 1;
        }
    }
    return 0;
}

