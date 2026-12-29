#include "shenmue_dc.h"
#include "s1/player_stats_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/scen_dc.h"
#include "s1/task/hplg_retail_dc.h"
#include "s1/task/disp_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/modu_dc.h"
#include "s1/task/save_retail_dc.h"
#include <string.h>

PlayerStatsRuntimeState g_playerStats;
SHEN_ARRAY(uint16_t, 2, g_batteryLives) = SHEN_ZERO;

void InitializeMovesScreenRuntimeData();
void InitializePlayerGameState();
void InitializeSleepSaveTrainingMenu();
void InitFlags();
void ResetCharacterInitializationState();
void SetNotebookPersistence(uint16_t page, uint16_t word);
extern uint8_t g_bIsFighting;

uint8_t GetLanguage() {
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    return (g_playerStats.settingsFlags & 4U) >> 2;
#else
    return 0;
#endif
}

void TrackUniqueInventoryItem(int32_t itemId) {
    if (g_playerStats.recentItemKeyLatest == itemId || g_playerStats.recentItemKeyPrevious == itemId || g_playerStats.recentItemKeyOldest == itemId ||
        g_playerStats.scenarioStepUniqueItemCount >= 32000)
        return;
    g_playerStats.recentItemKeyLatest = g_playerStats.recentItemKeyPrevious;
    g_playerStats.recentItemKeyPrevious = g_playerStats.recentItemKeyOldest;
    g_playerStats.recentItemKeyOldest = ((int16_t)(itemId));
    ++g_playerStats.scenarioStepUniqueItemCount;
}

void shenInitDefaultSettings() {
    g_playerStats.unknownSettings2e = 0;
    g_playerStats.unknownSettings2f = 0;
    SetDialogueMode(1);
    g_playerStats.settingsFlags &= ~4U;
    g_playerStats.settingsFlags &= ~8U;
    SetDefaultTriggerLayout(0);
    SetWeatherMode(0);
    SetNotebookPersistence(0, 0);
}

void shenInitDefaultStats() {
    g_playerStats.alternateHealth = 200;
    g_playerStats.defaultHealth = 200;
    g_playerStats.cameraShakeAmount = 10;
    g_playerStats.fightAssistScale = 35;
    g_playerStats.vfHpRegenerationProfile = 0;
    g_playerStats.runtimeFlags = 0;
    g_playerStats.contextActionMode = 0;
    g_playerStats.currentVfSkill[0] = 0;
    g_playerStats.currentVfSkill[1] = 0;
    g_playerStats.currentVfSkill[2] = 0;
    g_playerStats.currentVfSkill[3] = 0;
    g_playerStats.cash = 9800;
    g_playerStats.segaCoins = 0;
    g_bIsFighting = 0;
    memset(&g_playerStats.arcadeHighScores[0], 0, sizeof(g_playerStats.arcadeHighScores));
    memset(&g_playerStats.step[0], 0, sizeof(g_playerStats.step));
    memset(&g_playerStats.inventoryItemIds[0], 0, sizeof(g_playerStats.inventoryItemIds));
    g_playerStats.inventoryItemCount = 0;
    ResetPlayerRecentItems();
    InitializeMovesScreenRuntimeData();
    InitializePlayerGameState();
    InitializeSleepSaveTrainingMenu();
    InitFlags();
    g_playerStatShadowRecords[0].bestValue = 0;
    g_playerStatShadowRecords[1].bestValue = 0;
    g_playerStatShadowRecords[2].bestValue = 0;
    g_playerStatShadowRecords[3].bestValue = 0;
    g_playerStatShadowRecords[0].count = 0;
    g_playerStatShadowRecords[1].count = 0;
    g_playerStatShadowRecords[2].count = 0;
    g_playerStatShadowRecords[3].count = 0;
    g_playerStatShadowRecords[0].accumulatedValue = 0;
    g_playerStatShadowRecords[1].accumulatedValue = 0;
    g_playerStatShadowRecords[2].accumulatedValue = 0;
    g_playerStatShadowRecords[3].accumulatedValue = 0;
    InitializePlayerStatPages(&g_playerStats.pages);
    g_ctrlInitialized = false;
    g_moduleFrameCount = 0;
    ResetCharacterInitializationState();
}

void InitializePlayerStatPages(PlayerStatsPages *pages) {
    memset(pages, 0, sizeof(*pages));
    memset(&pages->sparsePairU8Slots[0], 0xff, 2);
}

void shenInitDefaultCassetteInventory() {
    int32_t rangeIndex;
    uint8_t *count = g_playerStats.inventoryItemCounts0To66;
    for (rangeIndex = 0; rangeIndex < (int32_t)(sizeof(g_playerStats.inventoryItemCounts0To66) / sizeof((g_playerStats.inventoryItemCounts0To66)[0])); ++rangeIndex)
        *count++ = 0;
    count = g_playerStats.inventoryItemCounts67To234;
    for (rangeIndex = 0; rangeIndex < (int32_t)(sizeof(g_playerStats.inventoryItemCounts67To234) / sizeof((g_playerStats.inventoryItemCounts67To234)[0])); ++rangeIndex)
        *count++ = 0;
    AddInventoryItemCount(3, 1);
    count = (uint8_t *)g_playerStats.cassetteTapes;
    for (rangeIndex = 0; rangeIndex < (int32_t)(sizeof(g_playerStats.cassetteTapes) / sizeof((g_playerStats.cassetteTapes)[0])); ++rangeIndex) {
        count[0] = 0;
        count[1] = 0xff;
        count += 2;
    }

    g_batteryLives[0] = 28800;
    g_batteryLives[1] = 28800;
}

void SetSettingsFlagBit0(uint8_t enabled) {
    if (!enabled)
        g_playerStats.settingsFlags &= ~1U;
    else
        g_playerStats.settingsFlags |= 1U;
}

int32_t GetSettingsFlagBit0() {
    return ((uint8_t *)(&g_playerStats.settingsFlags))[0] & 1;
}

void SetVoicePlaybackEnabled(uint8_t enabled) {
    if (!enabled)
        g_playerStats.settingsFlags &= ~2U;
    else
        g_playerStats.settingsFlags |= 2U;
}

uint32_t GetVoicePlaybackEnabled() {
    uint32_t enabled = (g_playerStats.settingsFlags & 2U) >> 1U;
    if (g_sceneId == 1 && g_areaId == SHEN_NAME_VALUE(AREA_OP02))
        enabled = 1;
    return enabled;
}

#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SetLanguage(uint8_t language) {
    if (!language)
        g_playerStats.settingsFlags &= ~4U;
    else
        g_playerStats.settingsFlags |= 4U;
}
#else
void InitialiseShenmueSettings() {
    g_playerStats.settingsFlags &= ~4U;
}
#endif

void SetDefaultTriggerLayout(int32_t enabled) {
    if (!enabled)
        g_playerStats.settingsFlags &= ~0x40U;
    else
        g_playerStats.settingsFlags |= 0x40U;
}

int32_t GetDefaultTriggerLayout() {
    return ((int32_t)((g_playerStats.settingsFlags & 0x40U) >> 6U));
}

void SetWeatherMode(int32_t enabled) {
    if (!enabled)
        g_playerStats.settingsFlags &= ~0x80U;
    else
        g_playerStats.settingsFlags |= 0x80U;
}

int32_t GetWeatherMode() {
    return ((int32_t)((g_playerStats.settingsFlags & 0x80U) >> 7U));
}

void ResetPlayerRecentItems() {
    g_playerStats.recentItemKeyOldest = -1;
    g_playerStats.recentItemKeyPrevious = -1;
    g_playerStats.recentItemKeyLatest = -1;
    g_playerStats.scenarioStepUniqueItemCount = 0;
}

int16_t GetScenarioStepUniqueItemCount() {
    return g_playerStats.scenarioStepUniqueItemCount;
}

uint8_t *SAVE_FindSparsePairStatValue(uint8_t *table, uint32_t first, uint32_t second) {
    for (;;) {
        int32_t remaining = 127;
        uint8_t *cursor = table;
        while (remaining--) {
            if (*cursor == first) {
                ++cursor;
                if (*cursor == second)
                    return cursor + 1;
                cursor += 2;
            } else if (*cursor == 0xff) {
                *cursor++ = (uint8_t)first;
                *cursor++ = (uint8_t)second;
                cursor[2] = 0xff;
                cursor[1] = 0xff;
                return cursor;
            } else {
                cursor += sizeof(PlayerStatSparsePairSlot);
            }
        }
        table[1] = 0xff;
        table[0] = 0xff;
    }
}

#if SHENMUE_IS_S1
void PLAYER_NoOp_0() {
}
#endif

uint32_t SetPlayerStats(const uint32_t *a) {
    PlayerStatsPages *p = &(&g_playerStats)->pages;
    uint8_t *step = g_playerStats.step;

    switch (a[0]) {
    case 0:
        return step[a[1]] = ((const int32_t *)a)[2] > 0xff ? 0xff : (int32_t)a[2];
    case 1:
        return step[a[1]];
    case 4:
        return p->motorcycleRideFrameCountTotal = a[1];
    case 5:
        return p->motorcycleRideFrameCountTotal;
    case 6:
        return p->statU16_0 = ((const int32_t *)a)[1] > 0xffff ? 0xffff : (int32_t)a[1];
    case 7:
        return p->statU16_0;
    case 8:
        return p->statU32_0 = a[1];
    case 9:
        return p->statU32_0;
    case 10:
        return p->statU8_0 = ((const int32_t *)a)[1] > 0xff ? 0xff : (int32_t)a[1];
    case 11:
        return p->statU8_0;
    case 12:
        return p->statU8_1 = ((const int32_t *)a)[1] > 0xff ? 0xff : (int32_t)a[1];
    case 13:
        return p->statU8_1;
    case 14:
        return p->statU8_2 = ((const int32_t *)a)[1] > 0xff ? 0xff : (int32_t)a[1];
    case 15:
        return p->statU8_2;
    case 16:
        return p->statU32_1 = a[1];
    case 17:
        return p->statU32_1;
    case 18:
        return p->statU16_1 = ((const int32_t *)a)[1] > 0xffff ? 0xffff : (int32_t)a[1];
    case 19:
        return p->statU16_1;
    case 20:
        return p->statU32_2 = a[1];
    case 21:
        return p->statU32_2;
    case 22:
        return p->bestCompositeTime = a[1];
    case 23:
        return p->bestCompositeTime;
    case 24:
        return p->bestSegmentTime = a[1];
    case 25:
        return p->bestSegmentTime;
    case 26:
        return p->indexedU16Table0[a[1]] = ((const int32_t *)a)[2] > 0xffff ? 0xffff : (int32_t)a[2];
    case 27:
        return p->indexedU16Table0[a[1]];
    case 28:
        return p->slotMachineCashInTotal = a[1];
    case 29:
        return p->slotMachineCashInTotal;
    case 30:
        return p->slotMachinePlayCountBySlot[a[1]] = ((const int32_t *)a)[2] > 0xffff ? 0xffff : (int32_t)a[2];
    case 31:
        return p->slotMachinePlayCountBySlot[a[1]];
    case 32:
        return p->slotMachineTotalBetBySlot[a[1]] = a[2];
    case 33:
        return p->slotMachineTotalBetBySlot[a[1]];
    case 34:
        return p->slotMachineTotalWinBySlot[a[1]] = a[2];
    case 35:
        return p->slotMachineTotalWinBySlot[a[1]];
    case 36:
        return p->slotMachinePlayFramesBySlot[a[1]] = a[2];
    case 37:
        return p->slotMachinePlayFramesBySlot[a[1]];
    case 38:
        return p->motorcycleRaceAttemptCount = ((const int32_t *)a)[1] > 0xffff ? 0xffff : (int32_t)a[1];
    case 39:
        return p->motorcycleRaceAttemptCount;
    case 40:
        return p->motorcycleRaceBestTimeFrames = a[1];
    case 41:
        return p->motorcycleRaceBestTimeFrames;
    case 42: {
        uint8_t *count;
        int32_t value;
        switch (a[1]) {
        case 99:
            RegisterInventoryItem(704);
            RegisterInventoryItem(125);
            RegisterInventoryItem(253);
            break;
        case 100:
            RegisterInventoryItem(701);
            RegisterInventoryItem(705);
            RegisterInventoryItem(802);
            RegisterInventoryItem(803);
            RegisterInventoryItem(118);
            break;
        case 15:
        case 19:
            RegisterInventoryItem(702);
            RegisterInventoryItem(703);
            RegisterInventoryItem(704);
            break;
        case 90:
            RegisterInventoryItem(203);
            RegisterInventoryItem(284);
            break;
        case 92:
            RegisterInventoryItem(208);
            RegisterInventoryItem(211);
            break;
        case 79:
            RegisterInventoryItem(251);
            break;
        }
        count = &(p->spotVisitCounts[a[1]]);
        value = *count + 1;
        return *count = value > 0xff ? 0xff : value;
    }
    case 43:
        return p->strayCatAffinityPoints = ((const int32_t *)a)[1] > 0xffff ? 0xffff : (int32_t)a[1];
    case 44:
        return p->strayCatAffinityPoints;
    case 45:
        return p->indexedU8Table0[a[1]] = ((const int32_t *)a)[2] > 0xff ? 0xff : (int32_t)a[2];
    case 46:
        return p->indexedU8Table0[a[1]];
    case 47:
        return p->shugyoCourseClearCountSlots[a[1]] = ((const int32_t *)a)[2] > 0xffff ? 0xffff : (int32_t)a[2];
    case 48:
        return p->shugyoCourseClearCountSlots[a[1]];
    case 49:
        return p->shugyoCourseActiveFrameSlots[a[1]] = a[2];
    case 50:
        return p->shugyoCourseActiveFrameSlots[a[1]];
    case 51:
        return p->indexedU16Table3[a[1]] = ((const int32_t *)a)[2] > 0xffff ? 0xffff : (int32_t)a[2];
    case 52:
        return p->indexedU16Table3[a[1]];
    case 53:
        return (p->matrix4x8U16 + a[1] * 8u)[a[2]] = ((const int32_t *)a)[3] > 0xffff ? 0xffff : (int32_t)a[3];
    case 54:
        return (p->matrix4x8U16 + a[1] * 8u)[a[2]];
    case 55:
        return *SAVE_FindSparsePairStatValue((uint8_t *)p->sparsePairU8Slots, a[1], a[2]) = ((const int32_t *)a)[3] > 0xff ? 0xff : (int32_t)a[3];
    case 56:
        return *SAVE_FindSparsePairStatValue((uint8_t *)p->sparsePairU8Slots, a[1], a[2]);
    case 57:
        return p->strayCatInteractionCount = ((const int32_t *)a)[1] > 0xff ? 0xff : (int32_t)a[1];
    case 58:
        return p->strayCatInteractionCount;
    case 59:
        return p->strayCatSceneVisitCountSlots[a[1]] = ((const int32_t *)a)[2] > 0xffff ? 0xffff : (int32_t)a[2];
    case 60:
        return p->strayCatSceneVisitCountSlots[a[1]];
    case 61:
        return p->indexedU8Table1[a[1]] = ((const int32_t *)a)[2] > 0xff ? 0xff : (int32_t)a[2];
    case 62:
        return p->indexedU8Table1[a[1]];
    case 63:
        return p->playerStatFlags |= 1U << a[1];
    case 64:
        return p->playerStatFlags &= ~(1U << a[1]);
    case 65: {
        const uint32_t itemId = ResolveScenCharacterIndex(a[1], 0);
        RegisterInventoryItem(itemId);
        TrackUniqueInventoryItem(itemId);
        return p->charaItemCounts[itemId] = ((const int32_t *)a)[2] > 0xff ? 0xff : (int32_t)a[2];
    }
    case 66:
        return p->charaItemCounts[ResolveScenCharacterIndex(a[1], 0)];
    case 67:
        return p->dartsModePlayCountSlots[a[1]] = ((const int32_t *)a)[2] > 0xffff ? 0xffff : (int32_t)a[2];
    case 68:
        return p->dartsModePlayCountSlots[a[1]];
    case 69:
        return p->u2.dartsModeActiveFrameSlots[a[1]] = a[2];
    case 70:
        return p->u2.dartsModeActiveFrameSlots[a[1]];
    case 71:
        return p->timeCap70MB[a[1]] = ((const int32_t *)a)[2] > 0xff ? 0xff : (int32_t)a[2];
    case 72:
        return p->timeCap70MB[a[1]];
    case 73:
        return p->counter0_70MB = ((const int32_t *)a)[1] > 0xff ? 0xff : (int32_t)a[1];
    case 74:
        return p->counter0_70MB;
    case 75:
        return p->counter1_70MB = ((const int32_t *)a)[1] > 0xff ? 0xff : (int32_t)a[1];
    case 76:
        return p->counter1_70MB;
    case 77:
        return g_currentSaveProgress;
    default:
        return 0;
    }
}

void RecordArcadeFrames(uint32_t frames) {
    g_moduleFrameCount += frames;
    {
        PlayerStatsPages *const pages = &g_playerStats.pages;
        if (pages->ctrlInitializedFrameCount != UINT32_MAX)
            pages->ctrlInitializedFrameCount += frames;
    }
}

#endif

#include "s1/player_stats_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1

void RegisterInventoryItem(int16_t itemId) {
    int32_t index;
    for (index = 0; index < g_playerStats.inventoryItemCount; ++index) {
        if (g_playerStats.inventoryItemIds[index] == itemId)
            return;
    }
    if (g_playerStats.inventoryItemCount >= 512)
        return;
    g_playerStats.inventoryItemIds[g_playerStats.inventoryItemCount++] = itemId;
}

void RegisterInventoryItemGroup(uint16_t groupId) {
    const int16_t *entry = kInventoryGroupTable;
    while (*entry >= 0) {
        const uint16_t group = ((uint16_t)(*entry++));
        if (group == groupId) {
            while (*entry >= 0) {
                const int16_t itemId = *entry++;
                if (itemId < 500 && g_playerStats.pages.charaItemCounts[((size_t)(itemId))] == 0) {
                    g_playerStats.pages.charaItemCounts[((size_t)(itemId))] = 1;
                }
                RegisterInventoryItem(itemId);
            }
            return;
        }
        while (*entry >= 0)
            ++entry;
        ++entry;
    }
}

#endif

const int16_t kInventoryGroupTable[] = {753, 120, 62, -1, 757, 134, -1, 775, 134, 135, 136, -1, 746, 11, -1, 910, 134, 135, 136, -1, 852, 243,
    244, -1, 876, 291, 292, 187, -1, 920, 13, 14, -1, 100, 30, 151, 184, 185, -1, 801, 239, 148, -1, 140, 24, 278, -1, 851, 90, 89, -1, 160, 60, 196, 230, 236,
    238, -1, 170, 265, -1, 928, 181, -1, 220, 194, 244, 200, -1, 192, 170, 172, -1, 242, 172, 287, -1, 841, 18, 69, 70, -1, 799, 40, 69, 71, 72, -1, 838, 18,
    -1, 913, 69, -1, 250, 69, 70, 71, 72, 214, -1, 260, 6, 7, -1, 249, 144, 240, 241, -1, 310, 8, -1, 956, 12, 177, 142, 114, 46, 119, 26, 32, 44, 57, 33, 129,
    161, -1, 857, 183, 154, 67, -1, 858, 18, 104, 103, -1, 450, 181, -1, 460, 603, 611, 618, -1, 470, 648, 650, 600, 153, -1, 500, 109, 160, 162, 164, 166, 207,
    285, 286, 66, -1, 909, 264, 193, 152, 602, 605, 607, 608, 610, 613, 614, -1, 970, 38, -1, 972, 620, 622, 635, 666, 683, 632, 626, 630, 627, 631, 629, 639,
    633, 624, 628, 637, 625, 640, 634, 677, 665, 682, 656, 657, 659, 681, 674, 678, 675, 679, 676, 680, 684, 664, 654, 669, 660, 652, 670, 662, 653, 655, 661,
    667, 663, 658, 668, 699, 636, 638, 687, 688, 686, 690, 689, 697, 698, 695, 692, 693, -1, 573, 187, -1, 745, 15, -1, 597, 131, -1, 670, 263, 15, 16, 131, -1,
    520, 114, -1, 733, 114, -1, 961, 0, 5, 4, 2, 1, 9, 10, 250, -1, 904, 2, 3, -1, 902, 2, 3, -1, 906, 2, 3, -1, 110, 13, 14, 151, 184, 185, -1, 815, 265, -1,
    816, 265, -1, 766, 265, -1, 180, 52, -1, 210, 37, -1, 678, 224, 225, -1, 600, 40, 144, 240, 241, -1, 248, 40, 144, 240, 241, -1, 280, 20, -1, 45, 300, -1,
    46, 300, -1, 47, 300, -1, 845, 112, -1, 862, 112, -1, 360, 36, -1, 861, 36, -1, 370, 12, 108, 237, -1, 425, 163, 182, 164, 171, -1, 955, 239, 227, -1, 475,
    194, 13, -1, 527, 238, 196, -1, 833, 239, 264, 66, 193, 236, -1, 545, 6, 264, 600, 602, 603, 605, 607, 608, -1, 979, 300, -1, 181, 300, -1, 818, 300, -1,
    -1, 0};
