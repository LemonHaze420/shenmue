#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"
#include <mathf.h>

int32_t GetMnrBUseReadiness(MobjCycle *cycle, int32_t fallback) {
    if (cycle) {
        if (!cycle->xmResumeState) {
            switch ((int16_t)(cycle->morsCommandStatus >> 16U)) {
            case 0: {
                MobjCycle *peer;
                const MnrbUseCommand *const command = cycle->morsCommandArg;
                if (command) {
                    const MnrbRuntimeEntry *const entry = FindMnrbRuntimeEntry(command->owner);
                    if (entry) {
                        const MnrbLine *const line = entry->line;
                        if (line)
                            peer = FindConfiguredCycle(SHEN_NAME_VALUE(line->ownerTokens[0]));
                        else
                            peer = nullptr;
                    } else
                        peer = nullptr;
                } else
                    peer = nullptr;
                if (peer && peer->currentOpcode == CycleOpcode_ScheduleMnrBEntry && !(int16_t)(peer->morsCommandStatus >> 16U) &&
                    (uint16_t)peer->morsCommandStatus == 3 && (uint16_t)cycle->morsCommandStatus < 13)
                    fallback = 0;
                else
                    fallback = 1;
                if (!fallback && command->waitPolicy > 0)
                    fallback = GetMnrBProgress(peer, 1) > 0.5f ? 0 : 1;
                break;
            }
            case 1:
            case 3:
                fallback = 1;
                break;
            }
        } else
            fallback = 1;
    } else
        fallback = 0;
    return fallback;
}

int32_t GetMnrBScheduleReadiness(MobjCycle *cycle, int32_t fallback) {
    if (cycle) {
        if (!cycle->xmResumeState) {
            switch (((int16_t)(cycle->morsCommandStatus >> 16U))) {
            case 0:
                fallback = 0;
                break;
            case 1:
            case 3:
                fallback = 1;
                break;
            }
        } else {
            fallback = ((int32_t)(cycle->xmResumeState));
        }
    } else {
        fallback = 0;
    }
    return fallback;
}

void SetScriptTransformOverridePosition(uint32_t identifier, float x, float y, float z, int32_t yaw) {
    MobjCycle *const cycle = FindCycleByIdentifier(identifier);
    if (cycle && ((int16_t)(cycle->currentOpcode)) == CycleOpcode_ScriptTransformOverride) {
        cycle->pos.x = x;
        cycle->pos.y = y;
        cycle->pos.z = z;
        cycle->desiredPathYaw = yaw;
        cycle->areaID = g_areaIdCopy;
    }
}

void SetScriptTransformOverrideAnimation(uint32_t identifier, uint32_t animationId) {
    MobjCycle *const cycle = FindCycleByIdentifier(identifier);
    if (cycle && ((int16_t)(cycle->currentOpcode)) == CycleOpcode_ScriptTransformOverride) {
        cycle->activeAnimId = animationId;
        cycle->areaID = g_areaIdCopy;
    }
}

uint32_t PollLoadPending() {
    g_cycleLoadSettleFrameCounter = ((int32_t)(((uint32_t)(g_cycleLoadSettleFrameCounter)) + 1U));
    if (g_cycleLoadSettleFrameCounter < 5 || (g_loadingActive && g_cycleLoadSettleFrameCounter < 60))
        return 1;
    return 0;
}

#endif
