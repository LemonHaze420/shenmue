#if !defined(__cplusplus) && !defined(SHENMUE_S1_CYCLE_STACK_HPP)
#define SHENMUE_S1_CYCLE_STACK_HPP

#include "shenmue_dc.h"
#include <stdbool.h>
#include <stdint.h>

extern uint32_t g_qtePrngSeed;

void CycleStack_ResetLists();

void Script_IncrementQTEMinigameRand16(ScenarioContext *context, void *rawParams);

void Script_StartNozomiBikeSeq(ScenarioContext *context, void *rawParams);

#if defined(SHENMUE_S1_SHC)
typedef union {
    uint32_t operation;
    uint32_t seed;
    float limit;
} QteArgument;
#endif

#endif
