#include "shenmue_dc.h"
#include "s1/task/save_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/sleep_retail_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/kdan_dc.h"
#include <string.h>

int32_t buInit(int32_t portMask, int32_t mode, void *work, void (*onReady)());
void buSetCompleteCallback(int32_t (*callback)(int32_t drive, int32_t event, int32_t result));
int32_t buStat(int32_t drive);
int32_t buIsFormat(int32_t drive);
int32_t buIsExistFile(int32_t drive, const char *filename);
int32_t buGetFileSize(int32_t drive, const char *filename);
int32_t buGetDiskFree(int32_t drive, int32_t mode);
int32_t buLoadFileEx(int32_t drive, const char *filename, void *data, int32_t firstBlock, int32_t blocks);

volatile int32_t g_backupStorageStatus = 0;
SaveHomeSnapshot g_savedHomeSnapshot = SHEN_ZERO;
uint8_t g_homeSnapshotApplyPending = 0;
SHEN_BYTE g_savedHomeAuxiliary[32] = SHEN_ZERO;
uint32_t g_homeSnapshotRestoreEnabled = 0;

void SAVE_SetPendingMapStartStateFlag(uint8_t enabled) {
    g_homeSnapshotApplyPending = enabled;
}

void SAVE_SetHomeAuxiliaryFloat(int32_t index, float value) {
    memcpy(g_savedHomeAuxiliary + index, &value, sizeof(value));
}

uint32_t SAVE_GetHomeSnapshotRestoreEnabled() {
    return g_homeSnapshotRestoreEnabled;
}

void SAVE_SetHomeSnapshotRestoreEnabled(uint32_t enabled) {
    g_homeSnapshotRestoreEnabled = enabled;
}

int32_t SAVE_OnBackupCompleted(int32_t drive, int32_t event, int32_t result) {
    if (drive == 0) {
        switch (event) {
        case 1:
            while (buStat(0) == -1) {
            }
            g_backupStorageStatus = buIsFormat(0) == 0 ? 0 : -3;
            break;
        case 2:
            g_backupStorageStatus = -1;
            break;
        case 11:
        case 12:
        case 14:
            while (buStat(0) == -1) {
            }
            g_backupStorageStatus = result == 0 ? 0 : -6;
            break;
        }
    }
    return 0;
}

void SAVE_InstallBackupCallback() {
    buSetCompleteCallback(SAVE_OnBackupCompleted);
}

void BUP_Initialize() {
    g_backupStorageStatus = -1;
    while (buInit(15, 1, nullptr, SAVE_InstallBackupCallback) != 0) {
    }
}

void SAVE_RestorePlayerHomePosition() {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const character = control->ryo;
    if (character) {
        int32_t state;
        CHAR_SetWorldPosition(character, &g_savedHomeSnapshot.position);
        CHAR_SetWorldYaw(character, g_savedHomeSnapshot.yaw);
        CHAR_SetEventGroup(character, g_savedHomeSnapshot.eventGroup);
        g_temporaryKaidanId = ((int8_t)(g_savedHomeSnapshot.stairGuideEntry));
        g_playerKaidanGuideActive = g_savedHomeSnapshot.stairGuideActive;
        state = CAME_GetAuthorGameState();
        SetNewAuthorGameState(9);
        SetNewAuthorGameState(state);
        CAME_SetConversationInactive(1);
    }
}

void SAVE_ApplyPendingMapStartState() {
    if (g_homeSnapshotApplyPending) {
        g_homeSnapshotApplyPending = 0;
        g_shouldSleep = g_savedHomeSnapshot.shouldSleep;
        g_sleepPromptWindowStartMinutes = g_savedHomeSnapshot.sleepPromptStartMinutes;
        g_sleepPromptWindowEndMinutes = g_savedHomeSnapshot.sleepPromptEndMinutes;
        g_forcedSleepWindowStartMinutes = g_savedHomeSnapshot.forcedSleepStartMinutes;
        g_forcedSleepWindowEndMinutes = g_savedHomeSnapshot.forcedSleepEndMinutes;
        g_homeAreaId = g_savedHomeSnapshot.homeArea;
        g_homeSceneId = g_savedHomeSnapshot.homeScene;
        g_requestedEntryPoint = ((uint32_t)(((int32_t)(g_savedHomeSnapshot.requestedEntryPoint))));
        g_temporaryDateTime = g_savedHomeSnapshot.temporaryDateTime;
    }
}

void SAVE_CopyHomeSnapshot(const void *snapshot, const void *auxiliary) {
    memcpy(&g_savedHomeSnapshot, snapshot, sizeof(g_savedHomeSnapshot));
    memcpy(g_savedHomeAuxiliary, auxiliary, sizeof(g_savedHomeAuxiliary));
}

void SAVE_SetHomeAuxiliaryByte(int32_t index, uint8_t value) {
    g_savedHomeAuxiliary[index] = ((SHEN_BYTE)(value));
}

uint32_t SAVE_GetHomeAuxiliaryByte(int32_t index) {
    return ((uint8_t)(g_savedHomeAuxiliary[index]));
}

float SAVE_GetHomeAuxiliaryFloat(int32_t index) {
    float value;
    memcpy(&value, g_savedHomeAuxiliary + index, sizeof(value));
    return value;
}

int32_t SAVE_GetStorageStatus() {
    return g_backupStorageStatus;
}

int32_t SAVE_CheckExistingGameFile() {
    if (g_backupStorageStatus)
        return g_backupStorageStatus;
    return buIsExistFile(0, kSystemSaveFilename) == 0 ? 0 : -4;
}

int32_t SAVE_GetFreeBlocks() {
    if (g_backupStorageStatus)
        return g_backupStorageStatus;
    return buGetDiskFree(0, 0);
}

int32_t SAVE_ReadBookkeeping(void *data, int32_t firstBlock, int32_t blocks) {
    const int32_t status = SAVE_CheckExistingGameFile();
    if (status)
        return status;
    if (buGetFileSize(0, kSystemSaveFilename) < firstBlock + blocks)
        return -6;
    g_backupStorageStatus = -2;
    return buLoadFileEx(0, kSystemSaveFilename, data, firstBlock, blocks) == 0 ? 0 : -6;
}

int32_t SAVE_IsBookkeepingValid(const void *data) {
    const BookkeepingStoredStats *const stats = ((const BookkeepingStoredStats *)(data));
    return stats->name == SAVE_BOOKKEEPING_SIGNATURE && stats->version == kBookkeepingVersion ? 1 : 0;
}

#endif
