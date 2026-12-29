#include "shenmue_dc.h"
#include "s1/player_stats_dc.h"
#include <mathf.h>
#include <string.h>

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/player_stats_dc.h"
#include "s1/task/disp_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/ui_item_menu_dc.h"

PlayerStatsRuntimeState g_playerStats = SHEN_ZERO;
uint32_t g_playerSavedFlags = 0;
SHEN_ARRAY(uint32_t, 8, g_arcadeHighScores) = SHEN_ZERO;
SHEN_ARRAY(float, 64, g_movesScreenLearnValues) = SHEN_ZERO;
uint8_t g_selectedMove = 0;
int32_t g_trialInventoryControl = 0;
int16_t g_inventoryOwnedEntryCount = 0;
int16_t g_inventoryOwnedItemCount = 0;
int16_t g_inventorySlotsPerPage = 0;
int8_t g_inventorySelectionPage = 0;
int8_t g_inventorySelectionSlot = 0;
int8_t g_inventoryPageCount = 0;
int8_t g_inventorySelectedItem = 0;
int32_t g_inventoryDirty = 0;
extern int32_t g_sceneId;
void ResetCharacterInitializationState();

int32_t GetTrialInventoryItemCount(uint8_t itemId) {
    size_t index;
    for (index = 0; index < sizeof(g_playerStats.trialInventory) / sizeof(g_playerStats.trialInventory[0]); ++index) {
        const TrialInventoryEntry *entry = &g_playerStats.trialInventory[index];
        if (entry->itemId == itemId)
            return entry->count;
    }
    return 0;
}

bool AddTrialInventoryItem(uint8_t itemId, int16_t amount, int16_t attribute) {
    TrialInventoryEntry *entry;
    size_t index = 0;
    while (index < (sizeof(g_playerStats.trialInventory) / sizeof(g_playerStats.trialInventory[0])) && g_playerStats.trialInventory[index].itemId != itemId)
        ++index;
    if (index == (sizeof(g_playerStats.trialInventory) / sizeof(g_playerStats.trialInventory[0]))) {
        index = 0;
        while (index < (sizeof(g_playerStats.trialInventory) / sizeof(g_playerStats.trialInventory[0])) && g_playerStats.trialInventory[index].itemId != -1)
            ++index;
        if (index == (sizeof(g_playerStats.trialInventory) / sizeof(g_playerStats.trialInventory[0])))
            return false;
        g_playerStats.trialInventory[index].itemId = ((int8_t)(itemId));
        g_playerStats.trialInventoryMetadata[index].values[1] = attribute;
    }
    entry = &(g_playerStats.trialInventory[index]);
    entry->count = ((int16_t)(entry->count + amount));
    if (entry->count > 63)
        entry->count = 64;
    RebuildTrialInventory();
    return true;
}

void SetTrialInventoryItemAttribute(uint8_t itemId, int16_t attribute) {
    size_t index;
    for (index = 0; index < (sizeof(g_playerStats.trialInventory) / sizeof(g_playerStats.trialInventory[0])); ++index) {
        if (g_playerStats.trialInventory[index].itemId == itemId) {
            g_playerStats.trialInventoryMetadata[index].values[1] = attribute;
            return;
        }
    }
}

uint8_t RemoveTrialInventoryItem(uint8_t itemId, int16_t amount) {
    size_t index;
    uint8_t result = 2;
    for (index = 0; index < (sizeof(g_playerStats.trialInventory) / sizeof(g_playerStats.trialInventory[0])); ++index) {
        TrialInventoryEntry *entry = &(g_playerStats.trialInventory[index]);
        if (entry->itemId != itemId)
            continue;
        result = 0;
        entry->count = amount ? ((int16_t)(entry->count - amount)) : 0;
        if (entry->count < 1) {
            entry->itemId = -1;
            entry->count = 0;
            g_playerStats.trialInventoryMetadata[index].values[1] = 0;
            g_playerStats.trialInventoryMetadata[index].values[0] = 0;
            g_playerStats.trialInventoryMetadata[index].values[2] = 0;
            if (((uint8_t)(UI_GetInputMode())) < 2U)
                g_iconDeferredAction = 0;
            result = 1;
        }
        break;
    }
    RebuildTrialInventory();
    return result;
}

void RebuildTrialInventory() {
    size_t index;
    int32_t selectedCount;
    int32_t selection;
    int16_t accumulated;
    size_t count = 0;
    g_inventoryPageCount = 0;
    for (index = 0; index < (sizeof(g_playerStats.trialInventory) / sizeof(g_playerStats.trialInventory[0])); ++index) {
        if (g_playerStats.trialInventory[index].itemId == -1)
            continue;
        if ((g_inventoryPageCount + 1) * g_inventorySlotsPerPage == ((int32_t)(count)))
            ++g_inventoryPageCount;
        g_playerStats.trialInventory[count] = g_playerStats.trialInventory[index];
        g_playerStats.trialInventoryMetadata[count] = g_playerStats.trialInventoryMetadata[index];
        ++count;
    }
    g_inventoryOwnedEntryCount = ((int16_t)(count));
    g_inventoryOwnedItemCount = 0;
    for (index = count; index < (sizeof(g_playerStats.trialInventory) / sizeof(g_playerStats.trialInventory[0])); ++index) {
        g_playerStats.trialInventory[index].itemId = -1;
        g_playerStats.trialInventory[index].count = 0;
        memset(&g_playerStats.trialInventoryMetadata[index], 0, sizeof(g_playerStats.trialInventoryMetadata[index]));
    }
    for (index = 0; index < count; ++index)
        g_inventoryOwnedItemCount = ((uint16_t)(g_inventoryOwnedItemCount + g_playerStats.trialInventory[index].count));
    selectedCount = g_inventorySelectionPage * g_inventorySlotsPerPage + g_inventorySelectionSlot + 1;
    selection = -1;
    accumulated = 0;
    for (index = 0; index < count; ++index) {
        accumulated = ((int16_t)(accumulated + g_playerStats.trialInventory[index].count));
        if (selectedCount <= accumulated) {
            selection = ((int32_t)(index));
            break;
        }
    }
    if (g_inventoryOwnedEntryCount < 1 || selection < 0) {
        g_inventorySelectionPage = 0;
        g_inventorySelectionSlot = 0;
    } else if (g_inventoryOwnedEntryCount <= selection) {
        g_inventorySelectionPage = g_inventoryPageCount;
        g_inventorySelectionSlot = ((int8_t)(g_inventoryOwnedItemCount - g_inventorySlotsPerPage * g_inventoryPageCount - 1));
    }
    g_inventoryDirty = 1;
}

void shenInitDefaultSettings() {
    g_fightInputSettings[0] = 1;
    g_fightInputSettings[1] = 11;
    g_fightInputSettings[2] = 17;
    SetDialogueMode(1);
    g_playerStats.settingsFlags &= ~4U;
}

void InitializeMovesScreenRuntimeData() {
    size_t set;
    size_t valueIndex;
    const uint8_t counts[3] = {13, 11, 7};
    g_selectedMove = 0;
    for (valueIndex = 0; valueIndex < sizeof(g_movesScreenLearnValues) / sizeof(g_movesScreenLearnValues[0]); ++valueIndex)
        g_movesScreenLearnValues[valueIndex] = 0.01f;
    for (set = 0; set < 3; ++set) {
        uint8_t index;
        TrialMoveSetState *moves = &(g_playerStats.trialMoveSets[set]);
        for (valueIndex = 0; valueIndex < sizeof(moves->learnValue) / sizeof(moves->learnValue[0]); ++valueIndex)
            moves->learnValue[valueIndex] = 0.01f;
        moves->count = counts[set];
        moves->selection = 0;
        for (index = 0; index < moves->count; ++index) {
            moves->moveId[index] = index;
            moves->learnValue[index] = kTrialMoveProgress[set][index];
        }
    }
}

void shenInitDefaultStats() {
    size_t index;
    g_playerStats.alternateHealth = 200;
    g_playerStats.defaultHealth = 200;
    g_playerStats.cameraShakeAmount = 10;
    g_playerStats.fightAssistScale = 40;
    g_playerStats.vfHpRegenerationProfile = 0;
    g_playerStats.runtimeFlags = 0;
    g_playerStats.contextActionMode = 0;
    for (index = 0; index < sizeof(g_playerStats.currentVfSkill) / sizeof(g_playerStats.currentVfSkill[0]); ++index)
        g_playerStats.currentVfSkill[index] = 0;
    g_playerStats.cash = 2000;
    g_playerStats.segaCoins = 0;
    g_bIsFighting = 0;
    g_arcadeHighScores[0] = 3000;
    for (index = 1; index < (sizeof(g_arcadeHighScores) / sizeof((g_arcadeHighScores)[0])); ++index)
        g_arcadeHighScores[index] = 0;
    InitializeMovesScreenRuntimeData();
    ResetCharacterInitializationState();
    TrialTitle_ResetState();
}

void shenInitDefaultCassetteInventory() {
    size_t index;
    for (index = 0; index < sizeof(g_playerStats.trialInventory) / sizeof(g_playerStats.trialInventory[0]); ++index) {
        g_playerStats.trialInventory[index].itemId = -1;
        g_playerStats.trialInventory[index].count = 0;
    }
    memset(g_playerStats.trialInventoryMetadata, 0, sizeof(g_playerStats.trialInventoryMetadata));
    AddTrialInventoryItem(0, 1, 6);
    if (g_sceneId == 80) {
        AddTrialInventoryItem(14, 1, 6);
        AddTrialInventoryItem(39, 1, 6);
        g_trialInventoryControl = 1;
    } else
        AddTrialInventoryItem(5, 1, 6);
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
uint32_t ConsumeCassetteUtilityResult(bool gameStateActive) {
    uint32_t result;
    uint32_t *storage;
    (void)gameStateActive;
    storage = &(g_iconItemMenuRequest);
    result = ((uint32_t)((*storage)));
    (*storage) = 0;
    return result;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
uint16_t CountOwnedCassetteTapes() {
    uint16_t result = 0;
    {
        uint32_t tapeIndex;
        for (tapeIndex = 0; tapeIndex < sizeof(g_playerStats.cassetteTapes) / sizeof((g_playerStats.cassetteTapes)[0]); ++tapeIndex) {
            const CassetteTapeState *tape = &(g_playerStats.cassetteTapes)[tapeIndex];
            if (tape->id != 0xffU)
                ++result;
        }
    }
    return result;
}

#endif

#if SHENMUE_IS_DEMO

void SetVfSkillFlags(int8_t mode, uint32_t flags) {
    int32_t *slot;
    const size_t bank = ((flags & 0x80000000U) ? 2U : 0U) | ((flags & 0x40000000U) ? 1U : 0U);
    flags &= 0x3fffffffU;
    slot = &(g_playerStats.currentVfSkill[bank]);
    if (mode == 0)
        (*slot) = ((int32_t)(((uint32_t)((*slot))) | flags));
    else if (mode == 1)
        (*slot) = ((int32_t)(((uint32_t)((*slot))) & ~flags));
    else if (mode == 2) {
        if (bank == 3 && flags == 0x3fffffffU)
        {
            size_t index;
            for (index = 0; index < sizeof(g_playerStats.currentVfSkill) / sizeof(g_playerStats.currentVfSkill[0]); ++index)
                g_playerStats.currentVfSkill[index] = ((int32_t)(flags));
        }
        else
            (*slot) = ((int32_t)(flags));
    }
}

#endif

const uint8_t g_dialogueModeVoiceTextEnable[4][2] = {{1, 0}, {1, 0}, {1, 1}, {0, 1}};

uint32_t S1SettingsFlags_Get() noexcept {
    return g_playerStats.settingsFlags;
}

void S1SettingsFlags_Set(uint32_t flags) {
    g_playerStats.settingsFlags = flags;
}

#if SHENMUE_IS_DEMO || (SHENMUE_IS_DC && SHENMUE_IS_S1)
void SetAreaJumpEnabled(uint8_t enabled) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    enum { mask = 8U };
#else
    uint32_t flags = S1SettingsFlags_Get();
    enum { mask = 4U };
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    if (!enabled)
        g_playerStats.settingsFlags &= ~mask;
    else
        g_playerStats.settingsFlags |= mask;
#else
    flags = enabled ? flags | mask : flags & ~mask;
#endif
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
    S1SettingsFlags_Set(flags);
#endif
}
#endif

#if SHENMUE_IS_DEMO || (SHENMUE_IS_DC && SHENMUE_IS_S1)

uint8_t GetAreaJumpEnabled() {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    return ((uint8_t)((g_playerStats.settingsFlags & 8U) >> 3U));
#else
    return (S1SettingsFlags_Get() >> 2U) & 1U;
#endif
}

uint8_t GetDialogueMode() {
    return ((uint8_t)((g_playerStats.settingsFlags & 0x30U) >> 4U));
}

void SetDialogueMode(uint8_t mode) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    uint32_t flags = (g_playerStats.settingsFlags & ~0x30U) | ((uint32_t)(mode)) << 4U;
#else
    uint32_t flags = (S1SettingsFlags_Get() & ~0x30U) | ((uint32_t)(mode)) << 4U;
#endif
    flags = g_dialogueModeVoiceTextEnable[mode][0] ? flags | 2U : flags & ~2U;
    flags = g_dialogueModeVoiceTextEnable[mode][1] ? flags | 1U : flags & ~1U;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    g_playerStats.settingsFlags = flags;
#else
    S1SettingsFlags_Set(flags);
#endif
}

#endif

uint32_t GetPlayerSimpleStat(uint32_t command) {

    switch (command) {
    case 0:
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
        return g_playerSavedFlags;
#else
        return g_playerStats.savedFlags;
#endif
    case 1:
        return g_playerStats.runtimeFlags;
    case 2:
        return ((uint32_t)(g_playerStats.cash));
    case 3:
        return ((int16_t)(g_playerStats.alternateHealth));
    case 4:
        return ((int16_t)(g_playerStats.defaultHealth));
    case 5:
        return ((int16_t)(g_playerStats.cameraShakeAmount));
    case 6:
        return ((int16_t)(g_playerStats.fightAssistScale));
    case 7:
        return ((int16_t)(g_playerStats.contextActionMode));
    case 8:
        return g_playerStats.segaCoins;
    default:
        return SHENMUE_IS_DEMO ? command : 0xffffffffU;
    }
}

void SetPlayerSimpleStat(uint32_t command, uint32_t value) {
    switch (command) {
    case 0:
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
        g_playerSavedFlags = value;
#else
        g_playerStats.savedFlags = value;
#endif
        break;
    case 1:
        g_playerStats.runtimeFlags = value;
        break;
    case 2:
        g_playerStats.cash = ((int32_t)(value));
        break;
    case 3:
        g_playerStats.alternateHealth = ((uint16_t)(value));
        break;
    case 4:
        g_playerStats.defaultHealth = ((uint16_t)(value));
        break;
    case 5:
        g_playerStats.cameraShakeAmount = ((uint16_t)(value));
        break;
    case 6:
        g_playerStats.fightAssistScale = ((uint16_t)(value));
        break;
    case 7:
        g_playerStats.contextActionMode = ((uint16_t)(value));
        break;
    case 8:
        g_playerStats.segaCoins = value;

#if SHENMUE_IS_DC && SHENMUE_IS_S1
        {
            PlayerStatsPages *const pages = &g_playerStats.pages;
            pages->u2.darts.segaCoinsMaximum = pages->u2.darts.segaCoinsMaximum > value ? pages->u2.darts.segaCoinsMaximum : value;
        }
#endif
        break;
    default:
        break;
    }
}

uint32_t SAVE_GetArcadeHighScore(size_t slot) {
    const int32_t index = ((int32_t)(slot));
    if (index >= 0 && index < ((int32_t)(sizeof(g_arcadeHighScores) / sizeof((g_arcadeHighScores)[0]))))
        return g_arcadeHighScores[index];
    return 0;
}

void SAVE_SetArcadeHighScore(size_t slot, uint32_t value) {
    const int32_t index = ((int32_t)(slot));
    if (index >= 0 && index < ((int32_t)(sizeof(g_arcadeHighScores) / sizeof((g_arcadeHighScores)[0]))))
        g_arcadeHighScores[index] = value;
}

#if (SHENMUE_IS_DEMO)
const float kTrialMoveProgress[3][13] = {
    {0.95f, 0.9f, 0.65f, 0.98999995f, 0.7f, 0.7f, 0.79999995f, 0.65f, 0.7f, 0.65f, 0.65f, 0.79999995f, 0.7f},
        {0.7f, 0.79999995f, 0.84999996f, 0.84999996f, 0.7f, 0.7f, 0.75f, 0.65f, 0.65f, 0.65f, 0.75f},
        {1.0f, 1.0f, 0.84999996f, 0.84999996f, 0.84999996f, 0.79999995f, 0.79999995f}};
#endif
