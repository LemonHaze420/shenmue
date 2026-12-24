#include "shenmue_dc.h"
#include "s1/task/save_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#include "s1/task/hplg_retail_dc.h"
#include <string.h>

static int32_t ClampStat(int32_t value, int32_t minimum, int32_t maximum) {
    return value < minimum ? minimum : value > maximum ? maximum : value;
}
static int32_t ClampStatHigh(int32_t value, int32_t minimum, int32_t maximum) {
    return value < minimum ? minimum : value < maximum + 1 ? value : maximum;
}
static int32_t MaxStat(int32_t value, int32_t other) {
    return value > other ? value : other;
}
static uint32_t MaxStatU(uint32_t value, uint32_t other) {
    return value > other ? value : other;
}
#define MergeStatDelta(total, current, previous) ClampStat((int32_t)((((uint32_t)(total)) + (current)) - ((uint32_t)(previous))), 0, sizeof(total) == 1 ? 0xff : 0xffff)

void SAVE_MergeWeightedStat(PlayerStatsPages *total, const PlayerStatsPages *previous, const PlayerStatsPages *current, int32_t slot) {
    int32_t count;
    uint32_t previousCount;
    uint32_t currentCount;
    uint32_t totalProduct;
    uint32_t previousProduct;
    int32_t numerator;
    int32_t average;
    count = total->u3.weighted70MB.count[slot];
    totalProduct = count * total->u3.weighted70MB.average[slot];
    previousCount = previous->u3.weighted70MB.count[slot];
    previousProduct = previousCount * previous->u3.weighted70MB.average[slot];
    currentCount = current->u3.weighted70MB.count[slot];
    count = (count - previousCount) + currentCount;
    numerator = (totalProduct - previousProduct) + currentCount * current->u3.weighted70MB.average[slot];
    average = count ? numerator / count : 0;
    total->u3.weighted70MB.count[slot] = ClampStat(count, 0, 0xffff);
    total->u3.weighted70MB.average[slot] = ClampStat(average, 0, 0xffff);
}

uint8_t *SAVE_FindSparsePairStatValue(uint8_t *table, uint32_t first, uint32_t second) {
    int32_t remaining = 127;
    uint8_t *cursor = table;
    for (;;) {
        if (!remaining) {
            table[1] = 0xff;
            table[0] = 0xff;
            return SAVE_FindSparsePairStatValue(table, first, second);
        }
        if (cursor[0] == first) {
            if (cursor[1] == second)
                return cursor + 2;
        } else if (cursor[0] == 0xff) {
            cursor[0] = ((uint8_t)(first));
            cursor[1] = ((uint8_t)(second));
            cursor[4] = 0xff;
            cursor[3] = 0xff;
            return cursor + 2;
        }
        cursor += sizeof(PlayerStatSparsePairSlot);
        --remaining;
    }
}

void SAVE_MergeSparsePairStats(PlayerStatsPages *total, const PlayerStatsPages *previous, const PlayerStatsPages *current) {
    uint8_t previousPairs[0x180];
    const PlayerStatSparsePairSlot *source;
    int32_t remaining = 127;
    PlayerStatSparsePairSlot *slot = total->sparsePairU8Slots;
    if (slot->key0 != 0xff) {
        while (slot->value) {
            --remaining;
            ++slot;
            if (!remaining || slot->key0 == 0xff)
                break;
        }
        if (remaining && slot->key0 != 0xff) {
            slot->key1 = 0xff;
            slot->key0 = 0xff;
        }
    }

    memcpy(previousPairs, previous->sparsePairU8Slots, sizeof(previousPairs));
    source = current->sparsePairU8Slots;
    remaining = 127;
    while (remaining && source->key0 != 0xff) {
        const uint8_t first = source->key0;
        const uint8_t second = source->key1;
        const uint8_t value = source->value;
        uint8_t *old;
        uint8_t *destination;
        ++source;
        old = SAVE_FindSparsePairStatValue(previousPairs, first, second);
        destination = SAVE_FindSparsePairStatValue(((uint8_t *)(total->sparsePairU8Slots)), first, second);
        *destination = MergeStatDelta(*destination, value, *old);
        --remaining;
    }
}

void SAVE_UpdateBookkeeping(SaveFileData *data) {
    const PlayerStatsPages *previous;
    PlayerStatsPages *total;
    PlayerStatsPages *current;
    int32_t learned;
    int32_t remaining;
    int32_t row;
    int32_t index;
    int32_t progress;
    SHEN_BYTE *stored;
    MoveSetRuntimeState **set;
    PlayerStatsPages previousStorage[1];
    MoveSetRuntimeState *sets[3];

    current = &((&g_playerStats)->pages);
    if (g_currentSlotIndex < 0) {
        InitializePlayerStatPages(previousStorage);
        previous = previousStorage;
    } else {
        previous = ((const PlayerStatsPages *)(((const SHEN_BYTE *)(data->slotData)) + ((int16_t)(g_currentSlotIndex * 0x1800)) + 0x800));
    }
    stored = (SHEN_BYTE *)&(data->accumulatedStats);
    total = (PlayerStatsPages *)stored;
    if (current->u.saveCount < 0xffff)
        ++current->u.saveCount;
    SAVE_MergeSparsePairStats(total, previous, current);
    SAVE_MergeWeightedStat(total, previous, current, 0);
    SAVE_MergeWeightedStat(total, previous, current, 1);
    total->u.saveCount = ClampStat(total->u.saveCount + 1, 0, 0xffff);
    total->strayCatAffinityPoints = MergeStatDelta(total->strayCatAffinityPoints, current->strayCatAffinityPoints, previous->strayCatAffinityPoints);
    total->strayCatInteractionCount = MergeStatDelta(total->strayCatInteractionCount, current->strayCatInteractionCount, previous->strayCatInteractionCount);
    learned = 0;
    sets[0] = &((&g_playerStats)->moveSets[0]);
    sets[1] = &((&g_playerStats)->moveSets[1]);
    sets[2] = &((&g_playerStats)->moveSets[2]);
    for (remaining = 3, set = sets; remaining; --remaining, ++set) {
        for (index = 0; index < ((int8_t)((*set)->count)); ++index) {
            if (((int16_t)((*set)->learnValue[index])) >= 12)
                ++learned;
        }
    }
    total->u1.learning.learnedMoveCount = MaxStat(total->u1.learning.learnedMoveCount, learned);
    for (index = 0; index < 4; ++index) {
        total->dartsModePlayCountSlots[index] =
            MergeStatDelta(total->dartsModePlayCountSlots[index], (&g_playerStats)->shadowRecords[index].count, previous->dartsModePlayCountSlots[index]);
        total->u2.dartsModeActiveFrameSlots[index] =
            (total->u2.dartsModeActiveFrameSlots[index] + (&g_playerStats)->shadowRecords[index].accumulatedValue) - previous->u2.dartsModeActiveFrameSlots[index];
        total->u2.dartsModeActiveFrameSlots[16 + index] = MaxStatU(total->u2.dartsModeActiveFrameSlots[16 + index], (&g_playerStats)->shadowRecords[index].bestValue);
    }
    for (index = 4; index < 11; ++index) {
        total->dartsModePlayCountSlots[index] =
            MergeStatDelta(total->dartsModePlayCountSlots[index], current->dartsModePlayCountSlots[index], previous->dartsModePlayCountSlots[index]);
        total->u2.dartsModeActiveFrameSlots[index] =
            (total->u2.dartsModeActiveFrameSlots[index] + current->u2.dartsModeActiveFrameSlots[index]) - previous->u2.dartsModeActiveFrameSlots[index];
    }
    total->u2.dartsModeActiveFrameSlots[20] = MaxStatU(total->u2.dartsModeActiveFrameSlots[20], (&g_playerStats)->arcadeHighScores[2]);
    total->u2.dartsModeActiveFrameSlots[21] = MaxStatU(total->u2.dartsModeActiveFrameSlots[21], (&g_playerStats)->arcadeHighScores[8]);
    total->u2.dartsModeActiveFrameSlots[22] = MaxStatU(total->u2.dartsModeActiveFrameSlots[22], (&g_playerStats)->arcadeHighScores[10]);
    total->u2.dartsModeActiveFrameSlots[23] = MaxStatU(total->u2.dartsModeActiveFrameSlots[23], (&g_playerStats)->arcadeHighScores[12]);
    total->u2.dartsModeActiveFrameSlots[24] = MaxStatU(total->u2.dartsModeActiveFrameSlots[24], (&g_playerStats)->arcadeHighScores[14]);
    total->u2.dartsModeActiveFrameSlots[25] = MaxStatU(total->u2.dartsModeActiveFrameSlots[25], (&g_playerStats)->arcadeHighScores[0]);
    total->u2.dartsModeActiveFrameSlots[26] = MaxStatU(total->u2.dartsModeActiveFrameSlots[26], (&g_playerStats)->arcadeHighScores[5]);
    total->statU8_2 = MergeStatDelta(total->statU8_2, current->statU8_2, previous->statU8_2);
    total->searchEnterCount = MergeStatDelta(total->searchEnterCount, current->searchEnterCount, previous->searchEnterCount);
    total->searchSelectCount = MergeStatDelta(total->searchSelectCount, current->searchSelectCount, previous->searchSelectCount);
    total->noInputFrameCount = (total->noInputFrameCount + current->noInputFrameCount) - previous->noInputFrameCount;
    total->ctrlInitializedFrameCount = (total->ctrlInitializedFrameCount + current->ctrlInitializedFrameCount) - previous->ctrlInitializedFrameCount;
    total->nonNeutralNonRunAnimFrameCount =
        (total->nonNeutralNonRunAnimFrameCount + current->nonNeutralNonRunAnimFrameCount) - previous->nonNeutralNonRunAnimFrameCount;
    total->runAnimFrameCount = (total->runAnimFrameCount + current->runAnimFrameCount) - previous->runAnimFrameCount;
    total->motorcycleRideFrameCountTotal =
        (total->motorcycleRideFrameCountTotal + current->motorcycleRideFrameCountTotal) - previous->motorcycleRideFrameCountTotal;
    if (!total->motorcycleRaceBestTimeFrames ||
        (current->motorcycleRaceBestTimeFrames && total->motorcycleRaceBestTimeFrames > current->motorcycleRaceBestTimeFrames))
        total->motorcycleRaceBestTimeFrames = current->motorcycleRaceBestTimeFrames;
    total->statU32_1 = (total->statU32_1 + current->statU32_1) - previous->statU32_1;
    total->statU32_0 = (total->statU32_0 + current->statU32_0) - previous->statU32_0;
    total->statU16_0 = MergeStatDelta(total->statU16_0, current->statU16_0, previous->statU16_0);
    total->statU16_1 = MergeStatDelta(total->statU16_1, current->statU16_1, previous->statU16_1);
    total->statU32_2 = (total->statU32_2 + current->statU32_2) - previous->statU32_2;
    if (!total->bestCompositeTime || (current->bestCompositeTime && total->bestCompositeTime > current->bestCompositeTime))
        total->bestCompositeTime = current->bestCompositeTime;
    if (!total->bestSegmentTime || (current->bestSegmentTime && total->bestSegmentTime > current->bestSegmentTime))
        total->bestSegmentTime = current->bestSegmentTime;
    for (index = 0; index < 16; ++index) {
        total->slotMachinePlayCountBySlot[index] =
            MergeStatDelta(total->slotMachinePlayCountBySlot[index], current->slotMachinePlayCountBySlot[index], previous->slotMachinePlayCountBySlot[index]);
        total->slotMachineTotalBetBySlot[index] =
            (total->slotMachineTotalBetBySlot[index] + current->slotMachineTotalBetBySlot[index]) - previous->slotMachineTotalBetBySlot[index];
        total->slotMachineTotalWinBySlot[index] =
            (total->slotMachineTotalWinBySlot[index] + current->slotMachineTotalWinBySlot[index]) - previous->slotMachineTotalWinBySlot[index];
        total->slotMachinePlayFramesBySlot[index] =
            (total->slotMachinePlayFramesBySlot[index] + current->slotMachinePlayFramesBySlot[index]) - previous->slotMachinePlayFramesBySlot[index];
        total->strayCatSceneVisitCountSlots[index] = MergeStatDelta(
            total->strayCatSceneVisitCountSlots[index], current->strayCatSceneVisitCountSlots[index], previous->strayCatSceneVisitCountSlots[index]);
        total->indexedU8Table0[index] = MergeStatDelta(total->indexedU8Table0[index], current->indexedU8Table0[index], previous->indexedU8Table0[index]);
    }
    total->u2.darts.segaCoinsMaximum = MaxStatU(total->u2.darts.segaCoinsMaximum, current->u2.darts.segaCoinsMaximum);
    total->slotMachineCashInTotal = (total->slotMachineCashInTotal + current->slotMachineCashInTotal) - previous->slotMachineCashInTotal;
    total->motorcycleRaceAttemptCount =
        MergeStatDelta(total->motorcycleRaceAttemptCount, current->motorcycleRaceAttemptCount, previous->motorcycleRaceAttemptCount);
    total->motorcycleRoadEdgeHitCount =
        MergeStatDelta(total->motorcycleRoadEdgeHitCount, current->motorcycleRoadEdgeHitCount, previous->motorcycleRoadEdgeHitCount);
    total->notebookOpenCount = MergeStatDelta(total->notebookOpenCount, current->notebookOpenCount, previous->notebookOpenCount);
    for (index = 0; index < 128; ++index) {
        total->helpCounts[index] = MergeStatDelta(total->helpCounts[index], current->helpCounts[index], previous->helpCounts[index]);
        total->spotVisitCounts[index] = MergeStatDelta(total->spotVisitCounts[index], current->spotVisitCounts[index], previous->spotVisitCounts[index]);
        total->areaIdleFrameCountSlots[index] =
            MergeStatDelta(total->areaIdleFrameCountSlots[index], current->areaIdleFrameCountSlots[index], previous->areaIdleFrameCountSlots[index]);
        total->playerCombatContactCounts[index] =
            MergeStatDelta(total->playerCombatContactCounts[index], current->playerCombatContactCounts[index], previous->playerCombatContactCounts[index]);
        total->playerCombatConfirmedHitCounts[index] = MergeStatDelta(
            total->playerCombatConfirmedHitCounts[index], current->playerCombatConfirmedHitCounts[index], previous->playerCombatConfirmedHitCounts[index]);
    }
    total->playerStatFlags |= current->playerStatFlags;
    for (index = 0; index < 32; ++index) {
        total->indexedU8Table1[index] = MergeStatDelta(total->indexedU8Table1[index], current->indexedU8Table1[index], previous->indexedU8Table1[index]);
        if (!total->vfBestFightTicks[index] || (current->vfBestFightTicks[index] && total->vfBestFightTicks[index] > current->vfBestFightTicks[index]))
            total->vfBestFightTicks[index] = current->vfBestFightTicks[index];
        if (!total->vfHpRegenProfiles[index] || (current->vfHpRegenProfiles[index] && total->vfHpRegenProfiles[index] > current->vfHpRegenProfiles[index]))
            total->vfHpRegenProfiles[index] = current->vfHpRegenProfiles[index];
        if (!total->timeCap70MB[index] || (current->timeCap70MB[index] && total->timeCap70MB[index] > current->timeCap70MB[index]))
            total->timeCap70MB[index] = current->timeCap70MB[index];
    }
    for (row = 0; row < 4; ++row) {
        int32_t column;
        for (column = 0; column < 8; ++column)
            total->matrix4x8U16[row * 8 + column] =
                MergeStatDelta(total->matrix4x8U16[row * 8 + column], current->matrix4x8U16[row * 8 + column], previous->matrix4x8U16[row * 8 + column]);
    }
    for (index = 0; index < 256; ++index)
        total->scenarioStepElapsedSeconds[index] =
            (total->scenarioStepElapsedSeconds[index] + current->scenarioStepElapsedSeconds[index]) - previous->scenarioStepElapsedSeconds[index];
    for (index = 0; index < 512; ++index)
        total->charaItemCounts[index] = MergeStatDelta(total->charaItemCounts[index], current->charaItemCounts[index], previous->charaItemCounts[index]);
    for (index = 0; index < 8; ++index)
        total->indexedU16Table3[index] = MergeStatDelta(total->indexedU16Table3[index], current->indexedU16Table3[index], previous->indexedU16Table3[index]);
    total->totalDefeatsDeltaAccum =
        ClampStatHigh((int32_t)((((uint32_t)(total->totalDefeatsDeltaAccum)) + current->totalDefeatsDeltaAccum) - previous->totalDefeatsDeltaAccum), 0, 0xffff);
    for (index = 0; index < 2; ++index) {
        (&(total->counter1_70MB))[index] = MergeStatDelta((&(total->counter1_70MB))[index], (&(current->counter1_70MB))[index], (&(previous->counter1_70MB))[index]);
        (&(total->statU8_0))[index] = MergeStatDelta((&(total->statU8_0))[index], (&(current->statU8_0))[index], (&(previous->statU8_0))[index]);
    }
    for (index = 0; index < 5; ++index) {
        total->indexedU16Table0[index] = MergeStatDelta(total->indexedU16Table0[index], current->indexedU16Table0[index], previous->indexedU16Table0[index]);
        total->shugyoCourseActiveFrameSlots[index] =
            (total->shugyoCourseActiveFrameSlots[index] + current->shugyoCourseActiveFrameSlots[index]) - previous->shugyoCourseActiveFrameSlots[index];
        total->shugyoCourseClearCountSlots[index] = MergeStatDelta(
            total->shugyoCourseClearCountSlots[index], current->shugyoCourseClearCountSlots[index], previous->shugyoCourseClearCountSlots[index]);
    }
    memcpy(stored + 0x1000, (&g_playerStats)->inventoryItemIds, 0x400);
    *(int16_t *)(stored + 0x1400) = (&g_playerStats)->inventoryItemCount;
    progress = g_currentSaveProgress;
    if (data->storedStats.progress < ((uint8_t)(ClampStat(progress, 0, 0xff)))) {
        data->storedStats.progress = ClampStat(progress, 0, 0xff);
        *(uint32_t *)(stored + 0x1404) = !*(uint32_t *)(stored + 0x1404) || *(uint32_t *)(stored + 0x1404) >= current->ctrlInitializedFrameCount ?
            current->ctrlInitializedFrameCount : *(uint32_t *)(stored + 0x1404);
    }
}

#endif
