#include "s1/task/scen/arguments_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/tmex_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/ui_dc.h"
#include "s1/ui_inventory_dc.h"
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#endif

void Script_ConversationUtils(ScenarioContext *context, void *rawParams) {
    switch (*((const uint32_t *)(rawParams))) {
    case 0: {
        Character *const participantA = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[2]);
        Character *const participantB = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[3]);
        convInitStates(((const int32_t *)(rawParams))[1], participantA, participantB, ((const float *)(rawParams))[4], ((const float *)(rawParams))[5]);
        break;
    }
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
    case 1:
        convSetCueParticipantSign(((const int32_t *)(rawParams))[1]);
        break;
    case 2:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(((int32_t)(convGetCueEndReached())))));
        break;
#endif
    default:
        break;
    }
}

