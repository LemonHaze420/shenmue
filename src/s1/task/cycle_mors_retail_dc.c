#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"
#include <mathf.h>

uint32_t GetMorsDeadline(uint32_t identifier) {
    const MobjCycle *const cycle = FindConfiguredCycle(identifier);
    uint32_t deadline;
    if (cycle && ((int16_t)(cycle->currentOpcode)) == CycleOpcode_ScheduleMnrBEntry && ((int16_t)(cycle->morsCommandStatus >> 16U)) == 0 &&
        ((uint16_t)(cycle->morsCommandStatus)) == 3)
        deadline = cycle->morsDeadlineTime;
    else
        deadline = 0;
    return deadline;
}

float GetCharacterMotionFraction(uint32_t identifier, int32_t kind) {
    const MobjCycle *const cycle = FindConfiguredCycle(identifier);
    float progress;
    if (cycle)
        progress = GetMnrBProgress(cycle, kind);
    else
        progress = 0.0f;
    return progress;
}

void SetMorsRequest(uint32_t identifier, int32_t requested) {
    MobjCycle *const cycle = FindConfiguredCycle(identifier);
    if (cycle) {
        if (requested)
            cycle->morsRequest = 1;
        else
            cycle->morsRequest = 0;
    }
}

void BeginScriptTransformOverride(uint32_t identifier) {
    MobjCycle *const cycle = FindCycleByIdentifier(identifier);
    if (cycle && ((int16_t)(cycle->currentOpcode)) != CycleOpcode_ScriptTransformOverride) {
        cycle->savedCycleOpcode = cycle->currentOpcode;
        cycle->areaID = g_areaIdCopy;
        cycle->currentOpcode = CycleOpcode_ScriptTransformOverride;
    }
}

void EndScriptTransformOverride(uint32_t identifier) {
    MobjCycle *const cycle = FindCycleByIdentifier(identifier);
    if (cycle && ((int16_t)(cycle->currentOpcode)) == CycleOpcode_ScriptTransformOverride)
        cycle->currentOpcode = cycle->savedCycleOpcode;
}

#endif
