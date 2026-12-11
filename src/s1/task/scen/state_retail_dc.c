#include "shenmue_dc.h"
#include "s1/task/scen/retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"

uint32_t g_scnfConversationRunning = 0;
uint32_t g_scnfSuspendedCueTicks = 0;
uint32_t g_scnfRequestedObjectName = 0;
uint32_t g_scenSequenceCharactersReady = 0;
SHEN_ARRAY(uint32_t, 9, g_scenSearchCharacters) = SHEN_ZERO;
int16_t g_debug_talk_status = 0;
int32_t g_scenFocusState = 0;
int32_t g_scenInteractionMode = 0;
int32_t g_generatedCharacterId = 0;

void UpdateScenTaskTimer_s1() {
    g_scenarioFunctionWork->active = 1;
    if (g_scenarioFunctionWork->pendingDeltaReset != 0) {
        g_scnfCueStartTicks = *((volatile uint32_t *)(kTimerCounterRegister)) - g_scnfSuspendedCueTicks;
        g_scenarioFunctionWork->pendingDeltaReset = 0;
    }
}

int32_t SCNF_HasConversationRequest() {
    return (g_scenarioFunctionWork->u.flagBytes[1] & SCNF_ConversationRequested) != 0;
}

void SCEN_SetConversationRequestsEnabled(int32_t enabled) {
    if (enabled)
        g_scenarioFunctionWork->u.flagBytes[2] &= ~0x10U;
    else
        g_scenarioFunctionWork->u.flagBytes[2] |= 0x10U;
}

#endif
