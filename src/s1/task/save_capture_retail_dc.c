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

    uint32_t
    syRtcGetDate(void *date);

extern SHEN_ARRAY(uint32_t, 5, g_saveDataRelated);

void SAVE_ReadSystemTime(SaveSlotDateTime *date) {
    uint32_t words[3];
    const SHEN_BYTE *const value = ((const SHEN_BYTE *)(words));
    syRtcGetDate(words);
    memcpy(&date->year, value, sizeof(date->year));
    date->month = ((uint8_t)(value[2]));
    date->day = ((uint8_t)(value[3]));
    date->hours = ((uint8_t)(value[4]));
    date->minutes = ((uint8_t)(value[5]));
    date->seconds = ((uint8_t)(value[6]));
    date->dayOfWeek = ((uint8_t)(value[7]));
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

void SAVE_CaptureHomeSnapshot(SaveHomeSnapshot *snapshot, void *auxiliary) {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const character = control->ryo;
    if (!character) {
        memset(snapshot, 0, sizeof(*snapshot));
        return;
    }
    CHAR_GetPosition(character, &snapshot->position);
    snapshot->yaw = charaGetWorldYaw(character);
    snapshot->eventGroup = ((uint8_t)(CHAR_GetEventGroup(character)));
    snapshot->stairGuideEntry = ((uint8_t)(g_temporaryKaidanId));
    snapshot->stairGuideActive = ((uint8_t)(g_playerKaidanGuideActive));
    snapshot->shouldSleep = g_shouldSleep;
    snapshot->sleepPromptStartMinutes = g_sleepPromptWindowStartMinutes;
    snapshot->sleepPromptEndMinutes = g_sleepPromptWindowEndMinutes;
    snapshot->forcedSleepStartMinutes = g_forcedSleepWindowStartMinutes;
    snapshot->forcedSleepEndMinutes = g_forcedSleepWindowEndMinutes;
    snapshot->homeArea = g_homeAreaId;
    snapshot->homeScene = ((uint8_t)(g_homeSceneId));
    snapshot->requestedEntryPoint = ((int16_t)(g_requestedEntryPoint));
    memcpy(&snapshot->temporaryDateTime, &g_temporaryDateTime, sizeof(snapshot->temporaryDateTime));
    memcpy(auxiliary, g_savedHomeAuxiliary, sizeof(g_savedHomeAuxiliary));
}

void SAVE_CaptureSlot(SaveSlotHeader *header, void *data, int32_t mode) {
    int32_t index;
    int32_t learned;
    int32_t kind;
    int32_t scene;
    uint32_t area;
    uint32_t entry;
    const MoveSetRuntimeState *moveSets[3];
    SaveSlotPayload *const payload = ((SaveSlotPayload *)(data));
    payload->savedFlags = g_playerStats.savedFlags;
    for (index = 0; index < 4; ++index)
        payload->currentVfSkill[index] = g_playerStats.currentVfSkill[index];
    payload->runtimeFlags = g_playerStats.runtimeFlags;
    payload->cash = g_playerStats.cash;
    payload->segaCoins = g_playerStats.segaCoins;
    payload->alternateHealth = g_playerStats.alternateHealth;
    payload->defaultHealth = g_playerStats.defaultHealth;
    payload->cameraShakeAmount = g_playerStats.cameraShakeAmount;
    payload->fightAssistScale = g_playerStats.fightAssistScale;
    payload->settingsFlags = g_playerStats.settingsFlags;
    payload->contextActionMode = g_playerStats.contextActionMode;
    payload->unknownSettings2e = g_playerStats.unknownSettings2e;
    payload->unknownSettings2f = g_playerStats.unknownSettings2f;
    payload->vfHpRegenerationProfile = g_playerStats.vfHpRegenerationProfile;
    learned = 0;
    moveSets[0] = &(g_playerStats.moveSets[0]);
    moveSets[1] = &(g_playerStats.moveSets[1]);
    moveSets[2] = &(g_playerStats.moveSets[2]);
    for (kind = 0; kind < 3; ++kind) {
        for (index = 0; index < ((int8_t)(moveSets[kind]->count)); ++index) {
            payload->moveSets[kind].learnValue[index] = moveSets[kind]->learnValue[index];
            payload->moveSets[kind].moveValue[index] = moveSets[kind]->moveValue[index];
            if (((int16_t)(moveSets[kind]->learnValue[index])) >= 12)
                ++learned;
        }
        payload->moveSets[kind].count = moveSets[kind]->count;
        payload->moveSets[kind].countOrUnknown = moveSets[kind]->countOrUnknown;
    }
    SAVE_ReadScenarioFlags(payload->scenarioCounters, payload->scenarioLocalFlags, payload->scenarioGlobalFlags);
    for (index = 0; index < 256; ++index)
        payload->inventory0To66[index] = g_playerStats.inventoryItemCounts0To66[index];
    for (index = 0; index < 256; ++index)
        payload->inventory67To234[index] = g_playerStats.inventoryItemCounts67To234[index];
    memcpy(payload->cassetteTapes, &g_playerStats.cassetteTapes[0], sizeof(payload->cassetteTapes));
    for (index = 0; index < 16; ++index)
        payload->playerStatsStep[index] = g_playerStats.step[index];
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
    memcpy(&payload->stats, &g_playerStats.pages, sizeof(payload->stats));
    payload->stats.u1.learning.learnedMoveCount = ((uint8_t)(learned));
    for (index = 0; index < 4; ++index) {
        payload->stats.u2.dartsModeActiveFrameSlots[16 + index] = g_playerStatShadowRecords[index].bestValue;
        payload->stats.dartsModePlayCountSlots[index] = ((uint16_t)(g_playerStatShadowRecords[index].count));
        payload->stats.u2.dartsModeActiveFrameSlots[index] = g_playerStatShadowRecords[index].accumulatedValue;
    }
    payload->stats.u2.dartsModeActiveFrameSlots[20] = g_arcadeHighScores[2];
    payload->stats.u2.dartsModeActiveFrameSlots[21] = g_arcadeHighScores[8];
    payload->stats.u2.dartsModeActiveFrameSlots[22] = g_arcadeHighScores[10];
    payload->stats.u2.dartsModeActiveFrameSlots[23] = g_arcadeHighScores[12];
    payload->stats.u2.dartsModeActiveFrameSlots[24] = g_arcadeHighScores[14];
    payload->stats.u2.dartsModeActiveFrameSlots[25] = g_arcadeHighScores[0];
    payload->stats.u2.dartsModeActiveFrameSlots[26] = g_arcadeHighScores[5];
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
    header->checksum = SAVE_CalculateChecksum(payload, sizeof(*payload));
    header->saveState = ((uint8_t)(SAVE_GetDisplayModuleState()));
    header->actNumber = ((int16_t)(header->saveState == 4 ? g_actNumber + 1 : g_actNumber));
}

uint32_t SAVE_GetGameCounter(int32_t index) {
    return index < 5 ? g_saveDataRelated[index] : 0;
}

void SAVE_GetTemporarySceneInfo(int32_t *scene, uint32_t *area, uint32_t *entry) {
    *scene = g_temporarySaveSceneId;
    *area = g_temporarySaveAreaId;
    *entry = g_temporarySaveEntryPoint;
}

#endif
