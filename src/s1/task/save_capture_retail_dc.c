#include "shenmue_dc.h"
#include "s1/task/save_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/startup_assets_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/scen/sleep_retail_dc.h"
#include "s1/task/time_dc.h"
#include <string.h>
void SAVE_CaptureHomeSnapshot(SaveHomeSnapshot *snapshot, void *auxiliary);
void SAVE_GetTemporarySceneInfo(int32_t *scene, uint32_t *area, uint32_t *entry);

uint32_t syRtcGetDate(void *date);

extern SHEN_ARRAY(uint32_t, 5, g_saveDataRelated);

void SAVE_ReadSystemTime(SaveSlotDateTime *date) {
    union SaveRtcTime rtc;
    syRtcGetDate(&rtc);
    date->year = rtc.time.year;
    date->month = rtc.time.month;
    date->day = rtc.time.day;
    date->hours = rtc.time.hours;
    date->minutes = rtc.time.minutes;
    date->seconds = rtc.time.seconds;
    date->dayOfWeek = rtc.time.dayOfWeek;
}

void SAVE_ReadGameTime(SaveSlotDateTime *date) {
    date->year = ((uint16_t)(((int16_t)(((int8_t)(g_currentDateTime.year))))));
    date->month = g_currentDateTime.month;
    date->day = g_currentDateTime.day;
    date->hours = g_currentDateTime.hours;
    date->minutes = g_currentDateTime.minutes;
    date->seconds = g_currentDateTime.seconds;
    date->dayOfWeek = g_currentDateTime.dayOfWeek;
}

void SAVE_ReadScenarioFlags(void *counters, void *localFlags, void *globalFlags) {
    ScenarioFlagTables tables;
    SCEN_GetFlagTablePointers(&tables);
    memcpy(counters, tables.counters, 32);
    memcpy(localFlags, tables.localFlagBits, 8);
    memcpy(globalFlags, tables.globalFlagBits, 128);
}

void SAVE_CaptureSlot(SaveSlotHeader *header, void *data, int32_t mode) {
    int32_t index;
    int32_t learned;
    int32_t kind;
    int32_t scene;
    uint32_t area;
    uint32_t entry;
    const MoveSetRuntimeState *moveSets[3];
    const MoveSetRuntimeState **set;
    const uint32_t *scores;
    const PlayerStatShadowRecord *record;
    const uint8_t *src;
    SaveSlotPayload *const payload = ((SaveSlotPayload *)(data));
    const PlayerStatsRuntimeState *const player = &g_playerStats;
    payload->savedFlags = player->savedFlags;
    for (index = 0; index < 4; ++index)
        payload->currentVfSkill[index] = player->currentVfSkill[index];
    payload->runtimeFlags = player->runtimeFlags;
    payload->cash = player->cash;
    payload->segaCoins = player->segaCoins;
    payload->alternateHealth = player->alternateHealth;
    payload->defaultHealth = player->defaultHealth;
    payload->cameraShakeAmount = player->cameraShakeAmount;
    payload->fightAssistScale = player->fightAssistScale;
    payload->settingsFlags = player->settingsFlags;
    payload->contextActionMode = player->contextActionMode;
    payload->unknownSettings2e = player->unknownSettings2e;
    payload->unknownSettings2f = player->unknownSettings2f;
    payload->vfHpRegenerationProfile = player->vfHpRegenerationProfile;
    learned = 0;
    moveSets[0] = &(g_playerStats.moveSets[0]);
    moveSets[1] = &(g_playerStats.moveSets[1]);
    moveSets[2] = &(g_playerStats.moveSets[2]);
    set = moveSets;
    for (kind = 0; kind < 3; ++kind) {
        for (index = 0; index < ((int8_t)((*set)->count)); ++index) {
            payload->moveSets[kind].learnValue[index] = (*set)->learnValue[index];
            payload->moveSets[kind].moveValue[index] = (*set)->moveValue[index];
            if (((int16_t)((*set)->learnValue[index])) >= 12)
                ++learned;
        }
        payload->moveSets[kind].count = (*set)->count;
        payload->moveSets[kind].countOrUnknown = (*set++)->countOrUnknown;
    }
    SAVE_ReadScenarioFlags(payload->scenarioCounters, payload->scenarioLocalFlags, payload->scenarioGlobalFlags);
    src = g_playerStats.inventoryItemCounts0To66;
    for (index = 0; index < 256; ++index)
        payload->inventory0To66[index] = *src++;
    src = g_playerStats.inventoryItemCounts67To234;
    for (index = 0; index < 256; ++index)
        payload->inventory67To234[index] = *src++;
    memcpy(payload->cassetteTapes, &g_playerStats.cassetteTapes[0], sizeof(payload->cassetteTapes));
    src = g_playerStats.step;
    for (index = 0; index < 16; ++index)
        payload->playerStatsStep[index] = *src++;
    memcpy(payload->followerLoadSnapshots, g_flmwFollowerLoadSnapshots, sizeof(payload->followerLoadSnapshots));
    for (index = 0; index < 16; ++index)
        payload->arcadeHighScores[index] = g_arcadeHighScores[index];
    memcpy(payload->spaceHarrierScores, (&g_spaceHarrierScores[0]), sizeof(payload->spaceHarrierScores));
    memcpy(payload->hangOnScores, (&g_hangOnScores[0]), sizeof(payload->hangOnScores));
    payload->batteryLives[0] = g_batteryLives[0];
    payload->batteryLives[1] = g_batteryLives[1];
    payload->recentItemKeyLatest = g_playerStats.recentItemKeyLatest;
    payload->recentItemKeyPrevious = g_playerStats.recentItemKeyPrevious;
    payload->recentItemKeyOldest = g_playerStats.recentItemKeyOldest;
    payload->scenarioStepUniqueItemCount = g_playerStats.scenarioStepUniqueItemCount;
    for (index = 0; index < 5; ++index)
        payload->gameCounters[index] = SAVE_GetGameCounter(index);
    payload->notebookLastEntryPage = ((uint16_t)(GetNotebookPersistence(0)));
    payload->notebookPersistenceWord = ((uint16_t)(GetNotebookPersistence(1)));
    if (!mode)
        SAVE_CaptureHomeSnapshot(&payload->homeSnapshot, payload->homeAuxiliary);
    payload->stats = g_playerStats.pages;
    payload->stats.u1.learning.learnedMoveCount = ((uint8_t)(learned));
    scores = g_arcadeHighScores;
    record = g_playerStatShadowRecords;
    for (index = 0; index < 4; ++index, ++record) {
        payload->stats.u2.dartsModeActiveFrameSlots[16 + index] = record->bestValue;
        payload->stats.dartsModePlayCountSlots[index] = ((uint16_t)(record->count));
        payload->stats.u2.dartsModeActiveFrameSlots[index] = record->accumulatedValue;
    }
    payload->stats.u2.dartsModeActiveFrameSlots[20] = scores[2];
    payload->stats.u2.dartsModeActiveFrameSlots[21] = scores[8];
    payload->stats.u2.dartsModeActiveFrameSlots[22] = scores[10];
    payload->stats.u2.dartsModeActiveFrameSlots[23] = scores[12];
    payload->stats.u2.dartsModeActiveFrameSlots[24] = scores[14];
    payload->stats.u2.dartsModeActiveFrameSlots[25] = scores[0];
    payload->stats.u2.dartsModeActiveFrameSlots[26] = scores[5];
    memcpy(payload->stats.unknownF60, g_flmwFollowerLoadSnapshots + 10, sizeof(payload->stats.unknownF60));
    SAVE_ReadSystemTime(&header->systemTime);
    SAVE_ReadGameTime(&header->gameTime);

    SAVE_GetTemporarySceneInfo(&scene, &area, &entry);
    ++header->saveCount;
    if (!header->saveCount)
        --header->saveCount;
    header->scenarioStep = ((uint16_t)(SCEN_GetCurrentScenarioStep()));
    header->scene = ((int16_t)(scene));
    header->area = area;
    header->entry = ((int32_t)(entry));
    header->checksum = SAVE_CalculateChecksum(data, sizeof(*payload));
#if defined(SHENMUE_S1_SHC)
    header->saveState = (uint8_t)SAVE_GetScreenFlag();
#else
    header->saveState = ((uint8_t)(SAVE_GetDisplayModuleState()));
#endif
    header->actNumber = ((int16_t)(header->saveState == 4 ? g_actNumber + 1 : g_actNumber));
}

uint32_t SAVE_GetGameCounter(int32_t index) {
    return index < 5 ? g_saveDataRelated[index] : 0;
}

#endif
