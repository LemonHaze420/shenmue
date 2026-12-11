#include "shenmue_dc.h"
#include "s1/task/save_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/mmtk_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/time_dc.h"
#include <string.h>

extern SHEN_ARRAY(uint32_t, 5, g_saveDataRelated);
void SetNotebookPersistence(uint16_t page, uint16_t word);

void SAVE_RestoreGameTime(const SaveSlotDateTime *date) {
    g_currentDateTime.year = ((uint8_t)(date->year));
    g_currentDateTime.month = date->month;
    g_currentDateTime.day = date->day;
    g_currentDateTime.hours = date->hours;
    g_currentDateTime.minutes = date->minutes;
    g_currentDateTime.seconds = date->seconds;
    g_currentDateTime.dayOfWeek = date->dayOfWeek;
}

void SAVE_RestoreScenarioFlags(const void *counters, const void *localFlags, const void *globalFlags) {
    ScenarioFlagTables tables;
    SCEN_GetFlagTablePointers(&tables);
    memcpy(tables.counters, counters, 32);
    memcpy(tables.localFlagBits, localFlags, 8);
    memcpy(tables.globalFlagBits, globalFlags, 128);
}

void SAVE_RestoreSlot(const SaveSlotHeader *header, const SaveSlotPayload *payload) {
    int32_t index;
    int32_t kind;
    MoveSetRuntimeState *moveSets[3];
    MoveSetRuntimeState **set;
    PlayerStatsRuntimeState *player;
    PlayerStatShadowRecord *record;
    uint8_t *dst;
    const uint8_t *src;
    const SaveSlotPayload *stats = payload;
    player = &g_playerStats;
    player->savedFlags = payload->savedFlags;
    for (index = 0; index < 4; ++index)
        player->currentVfSkill[index] = payload->currentVfSkill[index];
    player->runtimeFlags = payload->runtimeFlags;
    player->cash = payload->cash;
    player->segaCoins = payload->segaCoins;
    player->alternateHealth = payload->alternateHealth;
    player->defaultHealth = payload->defaultHealth;
    player->cameraShakeAmount = payload->cameraShakeAmount;
    player->fightAssistScale = payload->fightAssistScale;
    player->settingsFlags = payload->settingsFlags;
    player->contextActionMode = payload->contextActionMode;
    player->unknownSettings2e = payload->unknownSettings2e;
    player->unknownSettings2f = payload->unknownSettings2f;
    player->vfHpRegenerationProfile = payload->vfHpRegenerationProfile;
    moveSets[0] = &(g_playerStats.moveSets[0]);
    moveSets[1] = &(g_playerStats.moveSets[1]);
    moveSets[2] = &(g_playerStats.moveSets[2]);
    set = moveSets;
    for (kind = 0; kind < 3; ++kind) {
        for (index = 0; index < 20; ++index) {
            (*set)->learnValue[index] = payload->moveSets[kind].learnValue[index];
            (*set)->moveValue[index] = payload->moveSets[kind].moveValue[index];
        }
        (*set)->count = payload->moveSets[kind].count;
        (*set++)->countOrUnknown = payload->moveSets[kind].countOrUnknown;
    }
    SAVE_RestoreScenarioFlags(payload->scenarioCounters, payload->scenarioLocalFlags, payload->scenarioGlobalFlags);
    dst = g_playerStats.inventoryItemCounts0To66;
    src = payload->inventory0To66;
    for (index = 0; index < 256; ++index, ++dst, ++src)
        *dst = *src;
    dst = g_playerStats.inventoryItemCounts67To234;
    src = payload->inventory67To234;
    for (index = 0; index < 256; ++index, ++dst, ++src)
        *dst = *src;
    memcpy(&g_playerStats.cassetteTapes[0], payload->cassetteTapes, sizeof(payload->cassetteTapes));
    dst = g_playerStats.step;
    src = payload->playerStatsStep;
    for (index = 0; index < 16; ++index, ++dst, ++src)
        *dst = *src;
    memcpy(g_flmwFollowerLoadSnapshots, payload->followerLoadSnapshots, sizeof(payload->followerLoadSnapshots));
    for (index = 0; index < 16; ++index)
        g_arcadeHighScores[index] = payload->arcadeHighScores[index];
    memcpy((&g_spaceHarrierScores[0]), payload->spaceHarrierScores, sizeof(payload->spaceHarrierScores));
    memcpy((&g_hangOnScores[0]), payload->hangOnScores, sizeof(payload->hangOnScores));
    g_batteryLives[0] = payload->batteryLives[0];
    g_batteryLives[1] = payload->batteryLives[1];
    g_playerStats.recentItemKeyLatest = payload->recentItemKeyLatest;
    g_playerStats.recentItemKeyPrevious = payload->recentItemKeyPrevious;
    g_playerStats.recentItemKeyOldest = payload->recentItemKeyOldest;
    g_playerStats.scenarioStepUniqueItemCount = payload->scenarioStepUniqueItemCount;
    for (index = 0; index < 5; ++index)
        SAVE_SetGameCounter(index, payload->gameCounters[index]);
    SetNotebookPersistence(payload->notebookLastEntryPage, payload->notebookPersistenceWord);
    SAVE_CopyHomeSnapshot(&payload->homeSnapshot, payload->homeAuxiliary);
    g_playerStats.pages = stats->stats;
    record = g_playerStatShadowRecords;
    for (index = 0; index < 4; ++index, ++record) {
        record->bestValue = stats->stats.u2.dartsModeActiveFrameSlots[16 + index];
        record->count = stats->stats.dartsModePlayCountSlots[index];
        record->accumulatedValue = stats->stats.u2.dartsModeActiveFrameSlots[index];
    }
    memcpy(g_flmwFollowerLoadSnapshots + 10, stats->stats.unknownF60, sizeof(stats->stats.unknownF60));
    SAVE_RestoreGameTime(&header->gameTime);
    SCEN_SetCurrentScenarioStep(((int16_t)(header->scenarioStep)));
}

void SAVE_SetGameCounter(int32_t index, uint32_t value) {
    if (index < 5)
        g_saveDataRelated[index] = value;
}
#endif
