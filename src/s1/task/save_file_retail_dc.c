#include "shenmue_dc.h"
#include "s1/task/save_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#include "s1/character_control_dc.h"
#include "s1/task/hplg_retail_dc.h"
#include <string.h>
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) && !SHENMUE_DC_HOST
#include "s1/initialization_dc.h"
int32_t buStat(int32_t drive);
#endif

int32_t buExit(void);
int32_t buGetFileSize(int32_t drive, const char *filename);
int32_t buLoadFile(int32_t drive, const char *filename, void *data, int32_t blocks);
int32_t buAnalyzeBackupFileImage(void *information, void *data);
uint32_t syRtcGetDate(void *date);
int32_t buMakeBackupFileImage(void *output, const SaveBackupImageDescriptor *descriptor);
int32_t buSaveFile(int32_t drive, const char *filename, void *data, int32_t blocks, const void *date, uint32_t flags);

SaveFileData g_saveFileData = SHEN_ZERO;
SaveFileData *g_activeSaveFile = &g_saveFileData;
int32_t g_currentSlotIndex = 0;
int32_t g_saveDataAvailable = 0;
int32_t g_loadMenuJapaneseMode = 0;

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) && !SHENMUE_DC_HOST
int32_t IsBackupStorageBusy(void) {
    int32_t busy = 0;
    if (buStat(0))
        busy = 1;
    if (buStat(1))
        busy = 1;
    return busy;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SAVE_NoOp_1() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SAVE_NoOp_2() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t SAVE_ReturnZero_0() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t SAVE_ReturnZero_1() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SAVE_NoOp_3() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SAVE_NoOp_4() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SAVE_NoOp_5() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SAVE_NoOp_6() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SAVE_NoOp_7() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SAVE_NoOp_8() {
}
#endif
#endif

void ExitBackupStorage() {
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) && !SHENMUE_DC_HOST
    const uint32_t start = *(volatile uint32_t *)kTimerCounterRegister;
    while (IsBackupStorageBusy()) {
        if ((float)(start - *(volatile uint32_t *)kTimerCounterRegister) / 12.5f > 60000000.0f)
            break;
    }
    buExit();
#else
    while (buExit()) {
    }
#endif
}

int32_t SAVE_LoadSystemFile(SaveFileData *data) {
    const int32_t status = SAVE_CheckExistingGameFile();
    if (status)
        return status;
    if (buGetFileSize(0, kSystemSaveFilename) < 1)
        return -6;
    g_backupStorageStatus = -2;
    return buLoadFile(0, kSystemSaveFilename, data, 0x50) == 0 ? 0 : -6;
}

void SAVE_BuildBackupFileImage(SaveFileData *data) {
    SaveBackupImageDescriptor descriptor;
    memset(&descriptor, 0, sizeof(descriptor));
    memcpy(descriptor.shortDescription, kVmuSaveShortDescription, sizeof(descriptor.shortDescription));
    memcpy(descriptor.longDescription, kVmuSaveLongDescription, sizeof(descriptor.longDescription));
    memcpy(descriptor.applicationId, kVmuSaveApplicationId, sizeof(descriptor.applicationId));
    descriptor.palette = g_vmuSavePalette;
    descriptor.icons = g_vmuSaveIconFrames;
    descriptor.iconCount = 3;
    descriptor.iconSpeed = 10;
    descriptor.eyecatch = nullptr;
    descriptor.eyecatchType = 0;
    descriptor.data = &data->storedStats;
    descriptor.bytes = 0x9980;
    buMakeBackupFileImage(data, &descriptor);
}

int32_t SAVE_WriteSystemFile(SaveFileData *data) {
    int32_t free;
    uint32_t blocks;
    int32_t status;
    uint32_t date[3];
    data->storedStats.settingsFlags = g_playerStats.settingsFlags;
    free = SAVE_GetFreeBlocks();
    if (free < 0)
        return -6;
    blocks = ((uint32_t)(free));
    status = SAVE_CheckExistingGameFile();
    if (!status) {
        const int32_t existing = buGetFileSize(0, kSystemSaveFilename);
        if (existing < 0)
            return -6;
        blocks += ((uint32_t)(existing));
    } else if (status != -4) {
        return status;
    }
    if (blocks < 80)
        return -5;
    SAVE_BuildBackupFileImage(data);
    syRtcGetDate(date);
    g_backupStorageStatus = -2;
    return buSaveFile(0, kSystemSaveFilename, data, 80, date, 0x80000000U) == 0 ? 0 : -6;
}

bool SAVE_ValidateBackupImage(void *data) {
    SHEN_BYTE information[100];
    return buAnalyzeBackupFileImage(information, data) == 0;
}

bool SAVE_ValidateSlot(const SaveSlotHeader *header, const SaveSlotPayload *data) {
    return SAVE_CalculateChecksum(data, sizeof(*data)) == header->checksum;
}

int32_t SAVE_WaitForStorage() {
    while (g_backupStorageStatus == -2) {
    }
    return g_backupStorageStatus;
}

#if SHENMUE_IS_S1
void SAVE_NoOp_0() {
}
#endif

uint32_t SAVE_CalculateChecksum(const void *data, int32_t size) {
    int32_t index;
    const uint8_t *bytes = ((const uint8_t *)(data));
    uint32_t checksum = 0xffffffffU;
    for (index = 0; index < size; ++index) {
        int32_t bits;
        checksum ^= ((uint32_t)(*bytes++)) << 24U;
        for (bits = 0; bits < 8; ++bits)
            checksum = (checksum & 0x80000000U) ? (checksum << 1U) ^ 0x04c11db7U : checksum << 1U;
    }
    return ~checksum;
}

void SAVE_InitializeFile(SaveFileData *data) {
    uint32_t checksum;
    int32_t slotIndex;
    memset(data, 0, sizeof(*data));
    data->storedStats.name = SAVE_BOOKKEEPING_SIGNATURE;
    data->storedStats.version = kBookkeepingVersion;
    data->storedStats.settingsFlags = g_playerStats.settingsFlags;
    checksum = SAVE_CalculateChecksum(data->slotData, 0x1800);
    for (slotIndex = 0; slotIndex < 4; ++slotIndex)
        data->slots[slotIndex].checksum = checksum;
}

void SAVE_SelectSlot(int32_t slot) {
    g_currentSlotIndex = slot;
}

#if SHENMUE_IS_S1
int32_t SAVE_GetCurrentSlotIndex() {
    return g_currentSlotIndex;
}
#endif

void SAVE_RestoreBookkeeping(const SaveFileData *data) {
    g_currentSaveProgress = data->storedStats.progress;
    memcpy(&g_playerStats.inventoryItemIds[0], data->inventoryItemIds, sizeof(data->inventoryItemIds));
    g_playerStats.inventoryItemCount = data->inventoryItemCount;
}

void SAVE_Copy70ManBattleStats(PlayerStatsPages *destination, const PlayerStatsPages *source) {
    size_t index;
    for (index = 0; index < sizeof(destination->save70MBSamples); index += sizeof(uint32_t))
        memcpy(destination->save70MBSamples + index, source->save70MBSamples + index, sizeof(uint32_t));
    destination->bestTimeTicks = source->bestTimeTicks;
    destination->stateTick70MB = source->stateTick70MB;
    destination->attemptCount70MB = source->attemptCount70MB;
    memcpy(destination->u3.timeAccum70MB, source->u3.timeAccum70MB, sizeof(uint32_t));
    destination->totalDefeated70MB = source->totalDefeated70MB;
}

void SAVE_Capture70ManBattleStats(PlayerStatsPages *destination) {
    SAVE_Copy70ManBattleStats(destination, &g_playerStats.pages);
}

void SAVE_Restore70ManBattleStats(const PlayerStatsPages *source) {
    SAVE_Copy70ManBattleStats(&g_playerStats.pages, source);
}

void SAVE_SetDataAvailable(int32_t available) {
    g_saveDataAvailable = available;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const uint8_t kVmuSaveApplicationId[16] = {0x18, 0x09, 'S', 'A', 0x07, 'T', 'U', 0, 0, 0, 0, 0, 0, 0, 0, 0};
#endif
