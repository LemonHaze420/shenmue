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

void SYGH_ApplyMajorStepMoveSkillProgression() {
#if defined(SHENMUE_S1_SHC)
    MoveSetRuntimeState *const punch = &g_playerStats.moveSets[0];
    uint16_t *const punchUsage = &g_wzogUsageCounts[0][0];
    MoveSetRuntimeState *const kick = &g_playerStats.moveSets[1];
    uint16_t *const kickUsage = &g_wzogUsageCounts[1][0];
    MoveSetRuntimeState *const throwMove = &g_playerStats.moveSets[2];
    uint16_t *const throwMoveUsage = &g_wzogUsageCounts[2][0];
#endif
    int32_t index;
    MoveSetRuntimeState *moves;
    const uint8_t animationSet = g_wzogTraining.trainingFocusMoveSet;
    if (animationSet == 0) {
        int32_t index;
        for (index = 0; index < 20; ++index) {
#if defined(SHENMUE_S1_SHC)
            int16_t increment;
            increment = 30;
            if (((int16_t)punch->learnValue[index]) < 12)
                increment = 1;
            punchUsage[index] += increment;
            increment = 30;
            if (((int16_t)kick->learnValue[index]) < 12)
                increment = 1;
            kickUsage[index] += increment;
            increment = 30;
            if (((int16_t)throwMove->learnValue[index]) < 12)
                increment = 1;
            throwMoveUsage[index] += increment;
#else
            int32_t bank;
            for (bank = 0; bank < 3; ++bank) {
                const uint16_t increment = ((int16_t)(g_playerStats.moveSets[bank].learnValue[index])) < 12 ? 1 : 30;
                g_wzogUsageCounts[bank][index] = ((uint16_t)(g_wzogUsageCounts[bank][index] + increment));
            }
#endif
        }
        ApplyMoveUsageSkillProgression(CommitProgress | EaseProgress);
        return;
    }

    if (animationSet == 1)
        moves = &g_playerStats.moveSets[0];
    else if (animationSet == 2)
        moves = &g_playerStats.moveSets[1];
    else if (animationSet == 3)
        moves = &g_playerStats.moveSets[2];
    for (index = 0; index < ((int8_t)(moves->count)); ++index) {
        int16_t previous;
        int32_t increment = 45;
        if (g_wzogTraining.trainingFocusSelectionMode == 1 && index == g_wzogTraining.trainingFocusMoveIndex)
            increment = 80;
        previous = ((int16_t)(moves->learnValue[index]));
        if (previous < 12)
            increment = index == g_wzogTraining.trainingFocusMoveIndex ? 2 : 1;
        moves->learnValue[index] = ((uint16_t)(CalculateMoveSkillProgression(CommitProgress | EaseProgress, increment, previous)));
        if (previous < 12 && ((int16_t)(moves->learnValue[index])) >= 12)
            UpdateMoveSkill(0, animationSet, ((int16_t)(moves->moveValue[index])), ((int16_t)(moves->learnValue[index])));
    }
}

int32_t CalculateMoveSkillProgression(uint8_t flags, int32_t increment, int32_t current) {
    const int32_t currentValue = ((int16_t)(current));
    if (flags & EaseProgress) {
        int32_t eased;
        int32_t originalIncrement;
        increment = ((int16_t)(increment));
        eased = increment;
        originalIncrement = increment;
        if (currentValue >= 56) {
            eased /= 20;
        } else if (currentValue >= 12) {
            if (currentValue + eased / 10 >= 56) {
                const int32_t remaining = 56 - currentValue;
                eased = remaining + (eased - remaining) / 20;
            } else {
                eased /= 10;
            }
        }
        if (originalIncrement != 0 && eased == 0 && currentValue < 100)
            increment = -1;
        else
            increment = eased;
    }
    if (flags & CommitProgress) {
        if (((int16_t)(increment)) > 0)
            current = ((int32_t)(((uint32_t)(current)) + ((uint32_t)(increment))));
        increment = current;
        if (((int16_t)(increment)) >= 100)
            increment = 100;
    } else if (currentValue + ((int16_t)(increment)) >= 100) {
        increment = ((int32_t)(100U - ((uint32_t)(current))));
    }
    return increment;
}

#if defined(SHENMUE_S1_SHC)

void ApplyMoveUsageSkillProgression(uint8_t flags) {
    MoveSetRuntimeState *const punch = &g_playerStats.moveSets[0];
    uint16_t *const punchUsage = &g_wzogUsageCounts[0][0];
    MoveSetRuntimeState *const kick = &g_playerStats.moveSets[1];
    uint16_t *const kickUsage = &g_wzogUsageCounts[1][0];
    MoveSetRuntimeState *const throwMove = &g_playerStats.moveSets[2];
    uint16_t *const throwMoveUsage = &g_wzogUsageCounts[2][0];
    int16_t index;
    for (index = 0; index < 20; ++index) {
        int32_t progress0, progress1, progress2;
        progress0 = CalculateMoveSkillProgression(flags, (int16_t)punchUsage[index], (int16_t)punch->learnValue[index]);
        progress1 = CalculateMoveSkillProgression(flags, (int16_t)kickUsage[index], (int16_t)kick->learnValue[index]);
        progress2 = CalculateMoveSkillProgression(flags, (int16_t)throwMoveUsage[index], (int16_t)throwMove->learnValue[index]);
        if (flags & CommitProgress) {
            register int16_t previous0 = (int16_t)punch->learnValue[index];
            register int16_t previous1 = (int16_t)kick->learnValue[index];
            register int16_t previous2 = (int16_t)throwMove->learnValue[index];
            punch->learnValue[index] = progress0;
            kick->learnValue[index] = progress1;
            throwMove->learnValue[index] = progress2;
            if ((int16_t)punch->moveValue[index] != -1 && previous0 < 12 && (int16_t)punch->learnValue[index] >= 12)
                UpdateMoveSkill(0, 1, (int16_t)punch->moveValue[index], (int16_t)punch->learnValue[index]);
            if ((int16_t)kick->moveValue[index] != -1 && previous1 < 12 && (int16_t)kick->learnValue[index] >= 12)
                UpdateMoveSkill(0, 2, (int16_t)kick->moveValue[index], (int16_t)kick->learnValue[index]);
            if ((int16_t)throwMove->moveValue[index] != -1 && previous2 < 12 && (int16_t)throwMove->learnValue[index] >= 12)
                UpdateMoveSkill(0, 3, (int16_t)throwMove->moveValue[index], (int16_t)throwMove->learnValue[index]);
            progress0 = progress1 = progress2 = 0;
        }
        punchUsage[index] = progress0;
        kickUsage[index] = progress1;
        throwMoveUsage[index] = progress2;
    }
}
#endif

#endif
