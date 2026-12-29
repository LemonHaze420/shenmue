#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/vm_dc.h"
#include "s1/task/qte_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/ui_dc.h"
#else
#include "s1/ui_state_retail_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/scen/transitions_dc.h"

#if !MATCHING
void SCEN_WriteAccumulatorWord(ScenarioContext *context, uint32_t value);
#endif
#endif

int32_t SCNF_StartIconSystemMenu(ScenarioContext *context, void *params) {
    UI_ICONStartItemInfoPopup(((int16_t)(*((const uint32_t *)(params)))));
    return 0;
}

int32_t SCNF_WaitIconSystemMenu(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    UI_ICONAdvanceItemInfoPopup();
    if (UI_ICONIsItemInfoPopupActive())
        return 0;
    return 0x10000;
#else
    return UI_ICONAdvanceItemInfoPopup() ? 0x10000 : 0;
#endif
}

int32_t SCNF_StartCashOverlaySelector(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    UI_ICMoBeginSelector(*((const int32_t *)(params)), *((const int32_t *)((const uint32_t *)(params) + 1)));
#else
    UI_ICMoBeginSelector(*((const int32_t *)(params)), ((const int32_t *)(params))[1], ((const int32_t *)(params))[2], ((const int32_t *)(params))[3]);
#endif
    return 0;
}

#if !MATCHING
void SCEN_WriteAccumulatorWord(ScenarioContext *context, uint32_t value);
#endif

int32_t SCNF_GetCashOverlayResult(ScenarioContext *context, void *params) {
    if (((uint8_t)(UI_ICMoSelectorIsIdle()))) {
        SCEN_WriteAccumulatorWord(context, UI_ICMoGetSelectorResult());
        return 0x10000;
    }
    return 0;
}

int32_t SCNF_SetCashValue(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    UI_ICMoRequest(*((const int32_t *)(params)), *((const int32_t *)((const uint32_t *)(params) + 1)));
#else
    UI_ICMoRequest(((const int32_t *)(params))[0], *((const int32_t *)((const uint32_t *)(params) + 1)));
#endif
    return 0;
}

int32_t SCNF_WaitCashOverlayIdle(ScenarioContext *context, void *params) {
    return ((uint8_t)(UI_ICMoIsIdle())) ? 0x10000 : 0;
}

int32_t SCNF_RequestActionSelectorFromParams(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    int32_t *const words = ((int32_t *)(params));
    int16_t choices[4];
    choices[0] = ((int16_t)(words[0]));
    choices[1] = ((int16_t)(words[1]));
    choices[2] = ((int16_t)(words[2]));
    choices[3] = ((int16_t)(words[3]));
    if (words[6] >= 6)
        words[6] = 0;
    UI_ICSpRequest(&choices[0], ((int16_t)(words[4])), ((int16_t)(words[5])), ((int16_t)(words[6])));
    return 0;
#else
    const uint32_t *const words = ((const uint32_t *)(params));
    if (((uint8_t)(UI_ICSpRequest(words[0], words[1], words[2], words[3], words[4]))))
        return 0;
    context->stack->accumulator = 0xffffffffU;
    return 0x10000;
#endif
}

int32_t SCNF_GetSelectedHelpToken(ScenarioContext *context, void *params) {
    if (((uint8_t)(UI_ICSpIsIdle()))) {
        SCEN_WriteAccumulatorWord(context, ((uint16_t)(UI_ICSpGetSelectedHelpToken())));
        return 0x10000;
    }
    return 0;
}

#if SHENMUE_IS_S1

typedef struct TimedHelpSelectorChoiceSet {
    TimedHelpSelectorChoice choice0;
    TimedHelpSelectorChoice choice1;
    TimedHelpSelectorChoice choice2;
    TimedHelpSelectorChoice choice3;
} TimedHelpSelectorChoiceSet;

int32_t SCNF_ShowHelpMessage(ScenarioContext *context, void *params) {
    int16_t tokens[4];
    int32_t built;
    int32_t *words = ((int32_t *)(params));
    TimedHelpSelectorChoiceSet *choices = ((TimedHelpSelectorChoiceSet *)(words[1]));
    built = BuildTimedHelpSelectorChoices(words[0], ((TimedHelpSelectorChoice *)(choices)));
    if (words[2] >= 0) {
        if (built) {
            tokens[0] = choices->choice0.helpToken;
            tokens[1] = choices->choice2.helpToken;
            tokens[2] = choices->choice3.helpToken;
            tokens[3] = choices->choice1.helpToken;
            if (((uint8_t)(UI_ICSpRequest(tokens, words[2], 0xffff, 2))))
                return 0;
            SCEN_WriteAccumulatorWord(context, 0xffffffffU);
        } else {
            SCEN_WriteAccumulatorWord(context, 0xffffffffU);
        }
    } else {
        SCEN_WriteAccumulatorWord(context, built);
    }
    return 0x10000;
}

int32_t SCNF_GetSelectedChoiceIndex(ScenarioContext *context, void *params) {
    uint32_t selected;
    int32_t result;
    const TimedHelpSelectorChoiceSet *const choices = ((const TimedHelpSelectorChoiceSet *)(((const uint32_t *)(params))[1]));
    if (((uint8_t)(UI_ICSpIsIdle()))) {
        selected = (uint16_t)UI_ICSpGetSelectedHelpToken();
        if (selected == ((uint16_t)(choices->choice0.helpToken)) && choices->choice0.enabled == 1)
            result = 0;
        else if (selected == ((uint16_t)(choices->choice2.helpToken)) && choices->choice2.enabled == 1)
            result = 2;
        else if (selected == ((uint16_t)(choices->choice3.helpToken)) && choices->choice3.enabled == 1)
            result = 3;
        else if (selected == ((uint16_t)(choices->choice1.helpToken)) && choices->choice1.enabled == 1)
            result = 1;
        else
            result = -1;
        SCEN_WriteAccumulatorWord(context, result);
        return 0x10000;
    }
    return 0;
}

int32_t SCNF_ReturnMinusOne(ScenarioContext *context, void *rawParams) {
    (void)rawParams;
    SCEN_WriteAccumulatorWord(context, 0xffffffffU);
    return 0x10000;
}

int32_t SCNF_CompleteImmediately(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
    return 0x10000;
}
#endif

int32_t SCNF_RequestActionSelector(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    int16_t choices[4];
    int16_t selected;
    const int32_t *const words = ((const int32_t *)(params));
    choices[0] = -1;
    choices[1] = 0;
    choices[2] = 1;
    choices[3] = -1;
    selected = ((int16_t)(words[1]));
    if (selected == 0)
        selected = 1;
    else if (selected == 1)
        selected = 0;
    UI_ICSpRequest(choices, words[0], selected, words[2]);
#else
    UI_ICSpRequestActionMenu(*((const uint32_t *)(params)));
#endif
    return 0;
}

int32_t SCNF_GetSelectedBinary(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    int16_t selected;
#endif
#if SHENMUE_IS_S1
    if (((uint8_t)(UI_ICSpIsIdle()))) {
        selected = UI_ICSpGetSelectedHelpToken();
        if (selected == 0)
            selected = 1;
        else if (selected == 1)
            selected = 0;
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(selected)));
        return 0x10000;
    }
    return 0;
#else
    if (!((uint8_t)(UI_ICSpActionMenuComplete())))
        return 0;
    context->stack->accumulator = ((uint16_t)(UI_ICSpActionMenuResult()));
#endif
    return 0x10000;
}

int32_t SCNF_RequestIconNotification(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
#if SHENMUE_IS_S1
    if (!words[3]) {
        UI_ICONRequestNotification(words[0], words[1], words[2], words[3] | 0x8000U);
        return 0;
    }
    UI_ICONRequestNotification(words[0], words[1], words[2], words[3] | 0x8000U);
    return 0x10000;
#else
    UI_ICONRequestNotification(words[0], words[1], words[2], ((uint16_t)(words[3])) | 0x8000U);
    return words[3] ? 0x10000 : 0;
#endif
}

int32_t SCNF_WaitIconNotification(ScenarioContext *context, void *params) {
    return ((uint8_t)(UI_ICONNotificationIsFadingOut())) ? 0x10000 : 0;
}

int32_t SCNF_RequestSleepSaveTraining(ScenarioContext *context, void *params) {
    UI_ICSVRequest(((int8_t)(*((const uint32_t *)(params)))));
    return 0;
}

int32_t SCNF_WaitSleepSaveTraining(ScenarioContext *context, void *params) {
    if (((uint8_t)(UI_ICSVGetScriptResult()))) {
        SCEN_WriteAccumulatorWord(context, ((uint8_t)(UI_ICSVGetScriptResult())));
        return 0x10000;
    }
    return 0;
}

#if SHENMUE_IS_S1

void Script_memoToggle(ScenarioContext *context, void *params) {
    switch (((int32_t *)(params))[0]) {
    case 0:
        shenBeginNotebook(((int32_t *)(params))[1]);
        break;
    case 1:
        shenEndNotebook();
        break;
    case 2:
        SCEN_WriteAccumulatorWord(context, ((uint8_t)(GetNotebookHelpOverrideActive())));
        break;
    }
}

int32_t SCNF_PrepareCassetteUI(ScenarioContext *context, void *params) {
    if (UI_ICMCBegin())
        return 0;
    SCEN_WriteAccumulatorWord(context, 0xffffffffU);
    return 0x10000;
}

int32_t SCNF_WaitCassetteUI(ScenarioContext *context, void *params) {
    if (UI_ICMCIsOpen())
        return 0;
    SCEN_WriteAccumulatorWord(context, 0xffffffffU);
    return 0x10000;
}

#endif

#endif
