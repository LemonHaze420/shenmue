#include "shenmue_dc.h"
#include "s1/task/save_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#include "s1/task/hplg_retail_dc.h"
#include <string.h>

static int32_t ClampStat(int32_t value, int32_t minimum, int32_t maximum) {
    return value < minimum ? minimum : value > maximum ? maximum : value;
}
static int32_t MaxStat(int32_t value, int32_t other) {
    return value > other ? value : other;
}
static uint32_t MaxStatU(uint32_t value, uint32_t other) {
    return value > other ? value : other;
}
#define MergeStatDelta(total, current, previous) ClampStat((int32_t)((((uint32_t)(total)) + (current)) - ((uint32_t)(previous))), 0, sizeof(total) == 1 ? 0xff : 0xffff)

void SAVE_MergeSparsePairStats(PlayerStatsPages *total, const PlayerStatsPages *previous, const PlayerStatsPages *current) {
    uint8_t previousPairs[0x180];
#if defined(SHENMUE_S1_SHC)
    const uint8_t *source;
#else
    const PlayerStatSparsePairSlot *source;
#endif
    int32_t remaining = 127;
    PlayerStatSparsePairSlot *slot = total->sparsePairU8Slots;
#if defined(SHENMUE_S1_SHC)
    while (remaining && slot->key0 != 0xff) {
        if (!slot->value) {
            slot->key1 = 0xff;
            slot->key0 = 0xff;
            break;
        }
        ++slot;
        --remaining;
    }
#else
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
#endif

    memcpy(previousPairs, previous->sparsePairU8Slots, sizeof(previousPairs));
    slot = total->sparsePairU8Slots;
#if defined(SHENMUE_S1_SHC)
    source = (const uint8_t *)current->sparsePairU8Slots;
    remaining = 127;
    while (remaining && *source != 0xff) {
        const uint32_t first = *source++;
        const uint32_t second = *source++;
        const int32_t value = *source++;
#else
    source = current->sparsePairU8Slots;
    remaining = 127;
    while (remaining && source->key0 != 0xff) {
        const uint8_t first = source->key0;
        const uint8_t second = source->key1;
        const uint8_t value = source->value;
#endif
        uint8_t *old;
        uint8_t *destination;
#if !defined(SHENMUE_S1_SHC)
        ++source;
#endif
        old = SAVE_FindSparsePairStatValue(previousPairs, first, second);
        destination = SAVE_FindSparsePairStatValue((uint8_t *)slot, first, second);
        *destination = MergeStatDelta(*destination, value, *old);
        --remaining;
    }
}

void SAVE_MergeWeightedStat(PlayerStatsPages *total, const PlayerStatsPages *previous, const PlayerStatsPages *current, int32_t slot) {
    const uint32_t totalCount = total->u3.weighted70MB.count[slot];
    const uint32_t totalAverage = total->u3.weighted70MB.average[slot];
    const uint32_t totalProduct = totalCount * totalAverage;
    const uint32_t previousCount = previous->u3.weighted70MB.count[slot];
    const uint32_t previousAverage = previous->u3.weighted70MB.average[slot];
    const uint32_t previousProduct = previousCount * previousAverage;
    const uint32_t currentCount = current->u3.weighted70MB.count[slot];
    const uint32_t currentAverage = current->u3.weighted70MB.average[slot];
    const uint32_t currentProduct = currentCount * currentAverage;
    const int32_t count = (int32_t)((totalCount - previousCount) + currentCount);
    const int32_t numerator = (int32_t)((totalProduct - previousProduct) + currentProduct);
    int32_t average = count ? numerator / count : 0;
    total->u3.weighted70MB.count[slot] = ClampStat(count, 0, 0xffff);
    average = ClampStat(average, 0, 0xffff);
    total->u3.weighted70MB.average[slot] = average;
}

void SAVE_UpdateBookkeeping(SaveFileData *data) {
    const PlayerStatsPages *previous;
    PlayerStatsPages *total;
    PlayerStatsPages *current;
    const SaveSlotPayload *slotData;
    MoveSetRuntimeState *moves;
    int32_t learned;
    int32_t remaining;
    int32_t row;
    int32_t index;
    int32_t progress;
    const PlayerStatShadowRecord *record;
    MoveSetRuntimeState **set;
    PlayerStatsPages previousStorage[1];
    MoveSetRuntimeState *sets[3];

    if (g_currentSlotIndex < 0) {
        InitializePlayerStatPages(previousStorage);
        previous = previousStorage;
    } else {
        slotData = (const SaveSlotPayload *)((const SHEN_BYTE *)data->slotData + (int16_t)(g_currentSlotIndex * sizeof(SaveSlotPayload)));
        previous = &slotData->stats;
    }
    current = &g_playerStats.pages;
    total = &data->accumulatedStats;
    if (current->u.saveCount < 0xffff)
        ++current->u.saveCount;
    SAVE_MergeSparsePairStats(total, previous, current);
    SAVE_MergeWeightedStat(total, previous, current, 0);
    SAVE_MergeWeightedStat(total, previous, current, 1);
    total->u.saveCount = ClampStat(total->u.saveCount + 1, 0, 0xffff);
    total->strayCatAffinityPoints = MergeStatDelta(total->strayCatAffinityPoints, current->strayCatAffinityPoints, previous->strayCatAffinityPoints);
    total->strayCatInteractionCount = MergeStatDelta(total->strayCatInteractionCount, current->strayCatInteractionCount, previous->strayCatInteractionCount);
    learned = 0;
    moves = g_playerStats.moveSets;
    sets[0] = &moves[0];
    sets[1] = &moves[1];
    sets[2] = &moves[2];
    for (remaining = 3, set = sets; remaining; --remaining, ++set) {
        for (index = 0; index < ((int8_t)((*set)->count)); ++index) {
            if (((int16_t)((*set)->learnValue[index])) >= 12)
                ++learned;
        }
    }
    total->u1.learning.learnedMoveCount = MaxStat(total->u1.learning.learnedMoveCount, learned);
    for (index = 0, record = g_playerStatShadowRecords; index < 4; ++index, ++record) {
        total->dartsModePlayCountSlots[index] =
            MergeStatDelta(total->dartsModePlayCountSlots[index], record->count, previous->dartsModePlayCountSlots[index]);
        total->u2.dartsModeActiveFrameSlots[index] =
            (total->u2.dartsModeActiveFrameSlots[index] + record->accumulatedValue) - previous->u2.dartsModeActiveFrameSlots[index];
        total->u2.dartsModeActiveFrameSlots[16 + index] = MaxStatU(total->u2.dartsModeActiveFrameSlots[16 + index], record->bestValue);
    }
    for (; index < 11; ++index) {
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
            (total->matrix4x8U16 + row * 8)[column] =
                MergeStatDelta((total->matrix4x8U16 + row * 8)[column], (current->matrix4x8U16 + row * 8)[column], (previous->matrix4x8U16 + row * 8)[column]);
    }
    for (index = 0; index < 256; ++index)
        total->scenarioStepElapsedSeconds[index] =
            (total->scenarioStepElapsedSeconds[index] + current->scenarioStepElapsedSeconds[index]) - previous->scenarioStepElapsedSeconds[index];
    for (index = 0; index < 512; ++index)
        total->charaItemCounts[index] = MergeStatDelta(total->charaItemCounts[index], current->charaItemCounts[index], previous->charaItemCounts[index]);
    for (index = 0; index < 8; ++index)
        total->indexedU16Table3[index] = MergeStatDelta(total->indexedU16Table3[index], current->indexedU16Table3[index], previous->indexedU16Table3[index]);
    total->totalDefeatsDeltaAccum = MergeStatDelta(total->totalDefeatsDeltaAccum, current->totalDefeatsDeltaAccum, previous->totalDefeatsDeltaAccum);

    for (index = 0; index < 2; ++index) {
        typedef uint8_t StatPair[2];
        (*(StatPair *)&total->counter1_70MB)[index] = MergeStatDelta(
            (*(StatPair *)&total->counter1_70MB)[index], (*(StatPair *)&current->counter1_70MB)[index], (*(const StatPair *)&previous->counter1_70MB)[index]);
        (*(StatPair *)&total->statU8_0)[index] = MergeStatDelta(
            (*(StatPair *)&total->statU8_0)[index], (*(StatPair *)&current->statU8_0)[index], (*(const StatPair *)&previous->statU8_0)[index]);
    }
    for (index = 0; index < 5; ++index) {
        total->indexedU16Table0[index] = MergeStatDelta(total->indexedU16Table0[index], current->indexedU16Table0[index], previous->indexedU16Table0[index]);
        total->shugyoCourseActiveFrameSlots[index] =
            (total->shugyoCourseActiveFrameSlots[index] + current->shugyoCourseActiveFrameSlots[index]) - previous->shugyoCourseActiveFrameSlots[index];
        total->shugyoCourseClearCountSlots[index] = MergeStatDelta(
            total->shugyoCourseClearCountSlots[index], current->shugyoCourseClearCountSlots[index], previous->shugyoCourseClearCountSlots[index]);
    }
    memcpy(data->inventoryItemIds, g_playerStats.inventoryItemIds, sizeof(data->inventoryItemIds));
    data->inventoryItemCount = g_playerStats.inventoryItemCount;
    progress = g_currentSaveProgress;
    if (data->storedStats.progress < ((uint8_t)(ClampStat(progress, 0, 0xff)))) {
        data->storedStats.progress = ClampStat(progress, 0, 0xff);
        data->fastestProgressTicks = !data->fastestProgressTicks ? current->ctrlInitializedFrameCount :
            data->fastestProgressTicks < current->ctrlInitializedFrameCount ? data->fastestProgressTicks : current->ctrlInitializedFrameCount;
    }
}

#endif
