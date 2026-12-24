#include "shenmue_dc.h"
#include "s1/cuff_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"

void TEJO_Detach(uint32_t mode);

void Script_ComputeBoneMidpoint(ScenarioContext *context, void *parameters) {
#if SHENMUE_IS_S1
    int32_t result = -1;
    Character *const source = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(parameters)));
    Character *const target = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(parameters))[2]);
    if (source && target)
        result = TEJO_Attach(source, ((const uint32_t *)(parameters))[1], target, ((const uint32_t *)(parameters))[3], ((const float *)(parameters))[4]);
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(result)));
#else
    const uint32_t *const words = ((const uint32_t *)(parameters));
    Character *const source = SCEN_FindCharacterByFunctionId(context, words[0]);
    Character *const target = SCEN_FindCharacterByFunctionId(context, words[2]);
    context->stack->accumulator = ((uint32_t)(TEJO_Attach(source, words[1], target, words[3], *((const float *)(&words[4])))));
#endif
}

void Script_cuffUtils(ScenarioContext *context, void *param) {
    (void)context;
    TEJO_Detach(*((const uint32_t *)(param)));
}

#endif
