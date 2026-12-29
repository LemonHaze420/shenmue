#include "shenmue_dc.h"
#include "s1/task/save_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#include "s1/character_control_dc.h"
#include "s1/task/hplg_retail_dc.h"
#include <string.h>
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) && !SHENMUE_DC_HOST
#include "s1/initialization_dc.h"
void Arcade_InitDefaultRankings();
void shenResetNewGameState();
bool shenSetupPlayerDefaultsNewGame();
#include "s1/task/disp_retail_dc.h"
#include "s1/arcade_scores_dc.h"
#include "s1/input_dc.h"
#include "s1/task/cdtt_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/warn_dc.h"
#include "s1/task/wexe_dc.h"
int32_t buStat(int32_t drive);
#endif

int32_t buExit(void);
int32_t buGetFileSize(int32_t drive, const char *filename);
int32_t buLoadFile(int32_t drive, const char *filename, void *data, int32_t blocks);
int32_t buAnalyzeBackupFileImage(void *information, void *data);
uint32_t syRtcGetDate(void *date);
int32_t buMakeBackupFileImage(void *output, const SaveBackupImageDescriptor *descriptor);
int32_t buSaveFile(int32_t drive, const char *filename, void *data, int32_t blocks, const void *date, uint32_t flags);

extern SaveFileData *g_activeSaveFile;

void shenResetNewGameState() {
    ClearScenarioFlags();
    ResetNotebookJingle();
    shenInitDefaultSettings();
    shenInitDefaultStats();
    shenInitDefaultCassetteInventory();
    ResetSceneClock();
    Arcade_InitDefaultRankings();
    ResetClock();
    SAVE_SelectSlot(-1);
}
int32_t SAVE_LoadNewGameBookkeeping() {
    int32_t status;
    SaveFileData *const data = g_activeSaveFile;
    BookkeepingStoredStats *const stats = &data->storedStats;
    status = SAVE_WaitForStorage();
    if (!status) {
        status = SAVE_LoadSystemFile(data);
        if (!status) {
            status = SAVE_WaitForStorage();
            if (!status) {
                status = SAVE_ValidateBackupImage(data) ? 0 : -6;
                if (!status) {
                    status = SAVE_IsBookkeepingValid(stats) ? 0 : -6;
                    if (!status)
                        SAVE_RestoreBookkeeping(data);
                }
            }
        }
    }
    SAVE_SetDataAvailable(status == 0);
    return status;
}

bool SAVE_AcceptNewGameBookkeeping(int32_t status) {
    switch (status) {
    case -4:
    case -3:
    case -1:
        SAVE_InitializeFile(g_activeSaveFile);
        break;
    case 0:
        break;
    default:
        return false;
    }
    return true;
}

bool shenSetupPlayerDefaultsNewGame() {
    const uint32_t settings = g_playerStats.settingsFlags;
    shenResetNewGameState();
    if (SAVE_AcceptNewGameBookkeeping(SAVE_LoadNewGameBookkeeping())) {
        SAVE_SetPendingMapStartStateFlag(0);
        g_playerStats.settingsFlags = settings;
        return true;
    }
    g_playerStats.settingsFlags = settings;
    return false;
}

int32_t LoadScene(int32_t slot) {
    int32_t status;
    const uint32_t settings = g_playerStats.settingsFlags;
    if (slot <= 3) {
        register SaveFileData *data;
        const SaveSlotHeader *header;
        const SHEN_BYTE *records;
        const SaveSlotPayload *payload;
        const PlayerStatsPages *accumulated;
        shenResetNewGameState();
        data = g_activeSaveFile;
        records = (const SHEN_BYTE *)data + sizeof(data->backupHeader);
        header = (const SaveSlotHeader *)(records + sizeof(data->storedStats)) + slot;
        payload = ((const SaveSlotPayload *)(((const SHEN_BYTE *)(data->slotData)) + ((int16_t)(slot * 0x1800))));
        accumulated = &data->accumulatedStats;
        status = SAVE_LoadNewGameBookkeeping();
        if (!status) {
            status = SAVE_ValidateSlot(header, payload) ? 0 : -6;
            if (!status) {
                SAVE_SelectSlot(slot);
                SAVE_RestoreSlot(header, payload);
                SAVE_Restore70ManBattleStats(accumulated);
                if (!slot)
                    RestoreCharacterInitializationState();
                SAVE_SetPendingMapStartStateFlag(1);
                g_playerStats.settingsFlags = settings;
                return 1;
            }
        }
        g_playerStats.settingsFlags = settings;
    }
    return 0;
}

#endif
