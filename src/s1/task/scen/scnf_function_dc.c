#include "shenmue_dc.h"

#include <umachine.h>

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/vm_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"

#include <string.h>
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/scnt_dialogue_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/save_format_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/player_control_dc.h"
#include "s1/ui_dc.h"
#elif SHENMUE_DC_HOST
#include "s1/task/scen/scen_dc.h"
#endif

int32_t SCNF_BeginScriptFunction(ScenarioContext *context, int32_t index, void *params) {
    const SCNFScenarioFunction *function;
    ((void (*)(ScenarioContext *, uint32_t))(SCEN_WriteAccumulatorWord))(context, 0);
    function = ((const SCNFScenarioFunction *)(((const SHEN_BYTE *)(SCNF_Functions)) + (index << 3)));
    if (*function)
        return (*function)(context, params);
    return 0;
}

int32_t SCNF_UpdateScriptFunction(ScenarioContext *context, int32_t index, void *params) {
    const SCNFScenarioFunction (*function)[2];
    ((void (*)(ScenarioContext *, uint32_t))(SCEN_WriteAccumulatorWord))(context, 0);
    function = ((const SCNFScenarioFunction (*)[2])(((const SHEN_BYTE *)(SCNF_Functions)) + (index << 3)));
    if ((*function)[1])
        return (*function)[1](context, params);
    return 0x10000;
}

#endif
