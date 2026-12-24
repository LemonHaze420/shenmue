#include "shenmue_dc.h"
#include "s1/task/scen/vm_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && !SHENMUE_IS_DEMO

void SCEN_WriteAccumulatorFloat(ScenarioContext *context, float value);
void SCEN_WriteAccumulatorBoolean(ScenarioContext *context, int32_t value);

void Script_NoOp_163(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_164(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_unused01_165(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorBoolean(context, 0);
}

void Script_NoOp_166(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_Return0(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorFloat(context, 0.0f);
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCEN_NoOp_8(void) {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCEN_NoOp_9(void) {
}
#endif

void Script_NoOp_133(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_134(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

#endif
