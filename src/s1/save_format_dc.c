#include "shenmue_dc.h"
#include "s1/save_format_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/player_stats_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/time_dc.h"
#include <string.h>

void S1Save_CaptureTrialStateTo(TrialSavedGameState *save) {
    ScenarioFlagTables tables;
    save->version = 1.03f;
    save->sceneId = g_sceneId;
    save->areaId = g_areaId;
    save->entryPoint = g_entryPoint;
    save->scenarioStep = SCEN_GetCurrentScenarioStep();
    memcpy(save->playerStats, &g_playerSavedFlags, sizeof(g_playerSavedFlags));
    memcpy(save->playerStats + sizeof(g_playerSavedFlags), &g_playerStats, 0x30);
    memcpy(save->dateTime, &g_currentDateTime, sizeof(save->dateTime));

    SCEN_GetFlagTablePointers(&tables);
    memcpy(save->scenarioBits, tables.localFlagBits, sizeof(save->scenarioBits));
    memcpy(save->shenmueFlags, tables.globalFlagBits, sizeof(save->shenmueFlags));
    memcpy(save->scenarioSteps, tables.counters, sizeof(save->scenarioSteps));
    memcpy(save->inventory, g_playerStats.trialInventory, sizeof(save->inventory));
    memcpy(save->arcadeScores, (&g_arcadeHighScores[0]), sizeof(save->arcadeScores));
    save->checksum = S1Save_CalculateTrialChecksum(offsetof(TrialSavedGameState, checksum), save);
}

int32_t S1Save_ValidateTrialState(const TrialSavedGameState *save) {
    return S1Save_CalculateTrialChecksum(offsetof(TrialSavedGameState, checksum), save) == save->checksum ? 1 : 0;
}

int32_t S1Save_RestoreTrialStateFrom(const TrialSavedGameState *save) {
    ScenarioFlagTables tables;
    if (!S1Save_ValidateTrialState(save))
        return 0;
    g_sceneId = save->sceneId;
    g_areaId = save->areaId;
    g_entryPoint = save->entryPoint;
    SCEN_SetCurrentScenarioStep(save->scenarioStep);
    memcpy(&g_playerSavedFlags, save->playerStats, sizeof(g_playerSavedFlags));
    memcpy(&g_playerStats, save->playerStats + sizeof(g_playerSavedFlags), 0x30);
    memcpy(&g_currentDateTime, save->dateTime, sizeof(save->dateTime));

    SCEN_GetFlagTablePointers(&tables);
    memcpy(tables.localFlagBits, save->scenarioBits, sizeof(save->scenarioBits));
    memcpy(tables.globalFlagBits, save->shenmueFlags, sizeof(save->shenmueFlags));
    memcpy(tables.counters, save->scenarioSteps, sizeof(save->scenarioSteps));
    memcpy(g_playerStats.trialInventory, save->inventory, sizeof(save->inventory));
    memcpy((&g_arcadeHighScores[0]), save->arcadeScores, sizeof(save->arcadeScores));
    return 1;
}

int32_t S1Save_RestoreTrialState() {
    return S1Save_RestoreTrialStateFrom(&g_trialSavedGameState);
}

void S1Save_CaptureTrialState() {
    S1Save_CaptureTrialStateTo(&g_trialSavedGameState);
}

#endif

#if SHENMUE_IS_DEMO
TrialSavedGameState g_trialSavedGameState = {0};

// @verified - d
uint32_t S1Save_CalculateTrialChecksum(uint32_t count, const void *data) {
    const uint8_t *const bytes = ((const uint8_t *)(data));
    uint32_t crc = 0xffffffffU;
    { uint32_t index = 0;
for (; index < count; ++index) {
        crc ^= ((uint32_t)(bytes[index])) << 24U;
        { unsigned bit = 0;
for (; bit < 8; ++bit)
            crc = (crc & 0x80000000U) ? (crc << 1U) ^ 0x04c11db7U : crc << 1U;
}
    }
}
    return ~crc;
}
#endif
