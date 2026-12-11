#include "s1/cycle_stack_dc.h"

#include "shenmue_dc.h"
#include "common/math_dc.h"
#include "s1/task/scen/scen_dc.h"

uint32_t g_qtePrngSeed = 1;

int32_t QTE_NextRandom15(void) {
    g_qtePrngSeed = g_qtePrngSeed * 1103515245U + 12345U;
    return (int32_t)((g_qtePrngSeed >> 16U) & 0x7fffU);
}

float QTE_NextRandomUnit(void) {
    return (float)QTE_NextRandom15() * 0.000030517578125f;
}

void Script_IncrementQTEMinigameRand16(ScenarioContext *context, void *rawParams) {
    const uint32_t *params = (const uint32_t *)rawParams;
    if (*params++ == 0) {
        g_qtePrngSeed = *params;
        SCEN_WriteAccumulatorFloat(context, 0.0f);
    } else {
        float unit = QTE_NextRandomUnit();
        SCEN_WriteAccumulatorFloat(context, unit * *(const float *)params);
    }
}

