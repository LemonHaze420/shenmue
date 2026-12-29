#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include "s1/task/time_dc.h"

void Script_SetNewDateTimeWrapper(ScenarioContext *scenarioContext, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    TIME_ApplyDateRange(((GameDateTime *)(words[0])), ((const GameDateTime *)(words[1])), words[2]);
}

void Script_CompareDates(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorWord(context, ((uint8_t)(TIME_CompareWithCurrentDate(*((GameDateTime **)(params))))));
}

void Script_SetNewDateTime(ScenarioContext *scenarioContext, void *params) {
    SetNewDateTime(&(*((GameDateTime *)(*((const uint32_t *)(params))))));
}

void Script_ReturnTimeDate(ScenarioContext *scenarioContext, void *params) {
    shenGetCurrentDateTime(((GameDateTime *)(*((const uint32_t *)(params)))));
}

#if SHENMUE_IS_S1 || defined(SHENMUE_S1_SHC)
void Script_unused01_090(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorBoolean(context, ((uint32_t)(TIME_TrialReservedQuery())) & 0xff);
}

void Script_IncrementDateTimeByNum(ScenarioContext *scenarioContext, void *params) {
    TIME_IncrementCurrentDateByDays(*((const int32_t *)(params)));
}
#else
void Script_IncrementDateTimeByNum(ScenarioContext *scenarioContext, void *params) {
    IncrementDateTimeByDays(&(g_currentDateTime), ((int16_t)(*((const uint32_t *)(params)))));
}
#endif

void Script_SetDateAndTime_Wrapper(ScenarioContext *context, void *params) {
    SetDateAndTime(*((const int32_t *)(params)), ((const int32_t *)(params))[1], ((const int32_t *)(params))[2], ((const int32_t *)(params))[3],
        ((const uint32_t *)(params))[4]);
}

void Script_timeSetUpdateEnabled(ScenarioContext *unused, void *params) {
    TIME_SetUpdateEnabled(((uint8_t)(*((const uint32_t *)(params)))));
}

void Script_shenSetCurrentDate(ScenarioContext *scenarioContext, void *params) {
    TIME_UpdateDateTime(((const GameDateTime *)(*((const uint32_t *)(params)))), 0);
}

void Script_GetDateTimeUpdateHistory(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    TIME_WriteUpdateHistory(*((uint8_t **)(rawParams)));
#else
    TIME_WriteUpdateHistory(((uint8_t *)(*((const uint32_t *)(rawParams)))));
#endif
}
#endif
