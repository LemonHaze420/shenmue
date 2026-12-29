#include "s1/task/scen/arguments_dc.h"
#include "s1/task/cdtt_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/ui_dc.h"
#include "s1/ui_help_dc.h"
#include "s1/ui_cash_dc.h"
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/player_stats_dc.h"
#if defined(SHENMUE_S1_SHC)
#define SHENMUE_TMLT_SCRIPT_ONLY
#include "s1/task/tmlt_dc.h"
#undef SHENMUE_TMLT_SCRIPT_ONLY
#endif
#endif

void Script_SetICval(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    UI_ICMoSetCurrency(((int8_t)(*((const uint32_t *)(rawParams)))));
#else
    ResetInventoryControlValue9(*((const uint32_t *)(rawParams)));
#endif
}

void Script_uiUtils(ScenarioContext *context, void *rawParams) {
    int32_t mode;
    uint8_t token;
    uint8_t button;
    if (!rawParams)
        return;
    mode = *((const int32_t *)(rawParams));
    token = ((uint8_t)(((const uint32_t *)(rawParams))[1]));
    button = ((uint8_t)(((const uint32_t *)(rawParams))[2]));
    if (!mode) {
        UI_SetDefaultHelp(((int8_t)(token)), button);
        return;
    }
    if (mode == 1)
        LoadRetrySprite(token);
    else
        shenLoadSprite(((int8_t)(mode)), token, button);
}

void Script_cdttUtil(ScenarioContext *context, void *rawParams) {
#if !SHENMUE_IS_S1
    if (!rawParams)
        return;
#endif
    CDTT_SetMode(((CDTTMode)(*((const int32_t *)(rawParams)))));
}

#if SHENMUE_IS_DC && defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/task/tmlt_script_dc.inc"
#endif

void Script_sicnUtils(ScenarioContext *context, void *rawParams) {
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
        if (((const uint32_t *)(rawParams))[1] == 0)
            UI_SICNEnqueue(1, ((int8_t)(((const uint32_t *)(rawParams))[2])));
        else if (((const uint32_t *)(rawParams))[1] == 1)
            UI_SICNEnqueue(0x40, ((int8_t)(((const uint32_t *)(rawParams))[2])));
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
        EnqueueSICN(((uint16_t)(((const uint32_t *)(rawParams))[1])), ((uint8_t)(((const uint32_t *)(rawParams))[2])));
#endif
        break;
    case 1:
        UI_SICNClearAll();
        break;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    case 2:
        SICN_ClearUiStateBits(((uint16_t)(((const uint32_t *)(rawParams))[1])));
        break;
#endif
    }
}
