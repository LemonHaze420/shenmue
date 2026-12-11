#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_KREP_HPP)
#define SHENMUE_S1_TASK_KREP_HPP
#include "s1/hlib_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct KeyRepeatTaskData {
    uint32_t inputIndex;
    int32_t repeatCountdown[8];
    int32_t trailingCountdown;
};





void HLTaskFunc_KeyRepeat(TaskData *taskData);
int32_t krepEnqueue(uint32_t inputIndex);

#endif
