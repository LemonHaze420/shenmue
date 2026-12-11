#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/types_dc.h"
#include "s1/task/gull_dc.h"
#include "s1/task/scen/scen_dc.h"

void Script_GULLProgram_Utils(ScenarioContext *context, void *rawParams) {
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        SCEN_WriteAccumulatorWord(context, GULL_Enqueue(((const int32_t *)(rawParams))[1], ((const int32_t *)(rawParams))[2]));
        break;
    case 1:
        SCEN_WriteAccumulatorWord(context,
            ((int32_t)(GULL_Create(((const Vector3 *)(((const uint32_t *)(rawParams))[1])), ((const int32_t *)(rawParams))[2],
                ((GullSplinePayload *)(((const uint32_t *)(rawParams))[3])), ((const float *)(((const uint32_t *)(rawParams))[4])),
                ((const float *)(((const uint32_t *)(rawParams))[5])), ((const float *)(((const uint32_t *)(rawParams))[6]))))));
        break;
    case 2:
        GULL_Destroy();
        break;
    }
}

#endif
