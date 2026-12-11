#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_MOTF_HPP)
#define SHENMUE_S1_TASK_MOTF_HPP
#include "s1/hlib_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct InvalidatedMotionRange {
    uint16_t endAnimId;
    uint16_t firstAnimId;
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
    uint32_t reserved_04;
#endif
    InvalidatedMotionRange *next;
};
#if SHENMUE_IS_DC && SHENMUE_IS_S1


#else



#endif


extern InvalidatedMotionRange *g_invalidatedMotionRange;

#if SHENMUE_IS_DC && SHENMUE_IS_S1
Task *MOTF_Init(int16_t queue);
#else
Task *MOTF_Init();
void MOTF_Shutdown();
Task *MOTF_GetTask();
#endif
void MotionFree_Callback(TaskData *taskData);

bool MOTF_RegisterInvalidatedRange(uint16_t firstAnimId, uint16_t endAnimId);
#if SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t MOTF_IsAnimationOutsideRanges(uint16_t animationId);
#else
bool MOTF_IsAnimationInvalidated(uint16_t animationId);
#endif
void MOTF_DrainInvalidatedRanges();

#endif
