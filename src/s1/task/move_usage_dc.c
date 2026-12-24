#include "shenmue_dc.h"
#include "s1/task/move_skill_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/vf_internal_dc.h"

#include <string.h>

int16_t AccessMoveUsage(uint8_t animationSet, int16_t move, int16_t amount) {
    int32_t index;
    int16_t *usage;
    const MoveSetRuntimeState *set = nullptr;
    if (animationSet == 1) {
        usage = ((int16_t *)(g_wzogUsageCounts[0]));
        set = &g_playerStats.moveSets[0];
    } else if (animationSet == 2) {
        usage = ((int16_t *)(g_wzogUsageCounts[1]));
        set = &g_playerStats.moveSets[1];
    } else if (animationSet == 3) {
        usage = ((int16_t *)(g_wzogUsageCounts[2]));
        set = &g_playerStats.moveSets[2];
    }
    if (set) {
        for (index = 0; index < ((int8_t)(set->count)); ++index) {
            if (((int16_t)(set->moveValue[index])) == move) {
                if (amount != 0) {
                    usage[index] += amount;
                } else {
                    amount = ((int16_t)(set->learnValue[index]));
                    if (usage[index] > 0)
                        amount += usage[index];
                }
                break;
            }
        }
    }
    return amount;
}

#endif
