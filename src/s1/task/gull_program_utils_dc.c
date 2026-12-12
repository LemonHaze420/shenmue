#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/types_dc.h"
#include "s1/task/gull_dc.h"
#include "s1/task/hato_dc.h"
#include "s1/task/scen/scen_dc.h"

void Script_GULLProgram_Utils(ScenarioContext *context, void *rawParams) {
    int32_t mode = *((const int32_t *)(rawParams));
    switch (mode) {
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

void Script_HATO_Funcs(ScenarioContext *context, void *rawParams) {
    int32_t mode = *((const int32_t *)(rawParams));
    switch (mode) {
    case 0:
        SCEN_WriteAccumulatorBoolean(context, HATO_Init());
        break;
    case 1:
        SCEN_WriteAccumulatorBoolean(context, HATO_Setup(((const Vector3 *)(((const uint32_t *)(rawParams))[1])), ((const float *)(rawParams))[2]));
        break;
    case 2:
        SCEN_WriteAccumulatorWord(context, HATO_Enqueue(((const int32_t *)(rawParams))[1], ((const int32_t *)(rawParams))[2]));
        break;
    case 3:
        HATO_Stop();
        break;
    case 4:
        HATO_Release();
        break;
    }
}

#endif
