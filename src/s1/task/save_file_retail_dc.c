#include "shenmue_dc.h"
#include "s1/task/save_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/input_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/character_control_dc.h"
#include "s1/task/hplg_retail_dc.h"
#include <string.h>

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
static const char kVmuSaveShortDescription[18] = "SHENMUE1 \xd6\xba\xbd\xb6";
static const char kVmuSaveLongDescription[34] = "\x83\x56\x83\x46\x83\x93\x83\x80\x81\x5b\x81\x40\x88\xea\x8f\xcd\x81\x40\x89\xa1\x90\x7b\x89\xea";
#elif !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
static const char kVmuSaveShortDescription[18] = "US SHENMUE1 ";
static const char kVmuSaveLongDescription[34] = "US SHENMUE";
#else
static const char kVmuSaveShortDescription[18] = "SHENMUE1 ";
static const char kVmuSaveLongDescription[34] = "SHENMUE";
#endif

#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
const uint8_t kVmuSaveApplicationId[16] = {0x18, 0x09, 'S', 'A', 0x07, 'T', 'U'};
#else
const uint8_t kVmuSaveApplicationId[16] = SHEN_ZERO;
#endif

#if (defined(SHENMUE_TARGET_S1_DC_PASSPORT) && !SHENMUE_DC_HOST) || (defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU))
#include "s1/initialization_dc.h"
#endif

int32_t buInit(int32_t capacity, int32_t drives, void *work, void (*onReady)());
void buSetCompleteCallback(int32_t (*callback)(int32_t drive, int32_t event, int32_t result));
int32_t buStat(int32_t drive);
int32_t buIsFormat(int32_t drive);
int32_t buExit(void);
int32_t buGetFileSize(int32_t drive, const char *filename);
int32_t buLoadFile(int32_t drive, const char *filename, void *data, int32_t blocks);
int32_t buAnalyzeBackupFileImage(void *information, void *data);
uint32_t syRtcGetDate(void *date);
int32_t buMakeBackupFileImage(void *output, const SaveBackupImageDescriptor *descriptor);
int32_t buSaveFile(int32_t drive, const char *filename, void *data, int32_t blocks, const void *date, uint32_t flags);

#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
SaveFileData g_saveFileData;
#else
SaveFileData g_saveFileData = SHEN_ZERO;
#endif
#if defined(SHENMUE_S1_SHC)
const char *g_systemSaveFilename = "SHENMUE1_000";
#endif
SaveFileData *g_activeSaveFile = &g_saveFileData;
int32_t g_currentSlotIndex = 0;
int32_t g_saveDataAvailable = 0;
int32_t g_loadMenuJapaneseMode = 0;

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) && !SHENMUE_DC_HOST
int32_t IsBackupStorageBusy(void);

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
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_US_SHENMUE) || defined(SHENMUE_TARGET_S1_DC_JP) || SHENMUE_S1_DC_WESTERN)
    while (buInit(15, 1, (void *)kBackupWorkBegin, SAVE_InstallBackupCallback) != 0) {
#else
    while (buInit(15, 1, nullptr, SAVE_InstallBackupCallback) != 0) {
#endif
    }
}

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

int32_t SAVE_GetStorageStatus() {
    return g_backupStorageStatus;
}

int32_t SAVE_WaitForStorage() {
    while (g_backupStorageStatus == -2) {
    }
    return g_backupStorageStatus;
}

int32_t buIsExistFile(int32_t drive, const char *filename);
int32_t buGetDiskFree(int32_t drive, int32_t mode);

int32_t SAVE_CheckExistingGameFile() {
    if (g_backupStorageStatus)
        return g_backupStorageStatus;
    return buIsExistFile(0, g_systemSaveFilename) == 0 ? 0 : -4;
}

int32_t SAVE_GetFreeBlocks() {
    if (!g_backupStorageStatus)
        return buGetDiskFree(0, 0);
    else
        return g_backupStorageStatus;
}

void SAVE_NoOp_0() {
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
    descriptor.eyecatch = (const void *)0;
    descriptor.eyecatchType = 0;
    descriptor.data = (const SHEN_BYTE *)data + sizeof(data->backupHeader);
    descriptor.bytes = sizeof(*data) - sizeof(data->backupHeader);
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
        const int32_t existing = buGetFileSize(0, g_systemSaveFilename);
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
    status = buSaveFile(0, g_systemSaveFilename, data, 80, date, 0x80000000U);
    return status == 0 ? 0 : -6;
}

int32_t SAVE_LoadSystemFile(SaveFileData *data) {
    int32_t status = SAVE_CheckExistingGameFile();
    if (status)
        return status;
    if (buGetFileSize(0, g_systemSaveFilename) <= 0)
        return -6;
    g_backupStorageStatus = -2;
    status = buLoadFile(0, g_systemSaveFilename, data, 0x50);
    return status == 0 ? 0 : -6;
}

int32_t buLoadFileEx(int32_t drive, const char *filename, void *data, int32_t firstBlock, int32_t blocks);

int32_t SAVE_ReadBookkeeping(void *data, int32_t firstBlock, int32_t blocks) {
    int32_t status = SAVE_CheckExistingGameFile();
    if (status)
        return status;
    if (buGetFileSize(0, g_systemSaveFilename) < firstBlock + blocks)
        return -6;
    g_backupStorageStatus = -2;
    status = buLoadFileEx(0, g_systemSaveFilename, data, firstBlock, blocks);
    return status == 0 ? 0 : -6;
}

bool SAVE_ValidateBackupImage(void *data) {
#if defined(SHENMUE_S1_SHC)
    SaveBackupImageDescriptor information;
    return buAnalyzeBackupFileImage(&information, data) == 0;
#else
    SHEN_BYTE information[100];
    return buAnalyzeBackupFileImage(information, data) == 0;
#endif
}

uint32_t SAVE_CalculateChecksum(const void *data, int32_t size) {
    int32_t index;
    const uint8_t *bytes = ((const uint8_t *)(data));
    uint32_t checksum = 0xffffffffU;
    for (index = 0; index < size; ++index) {
        int32_t bits;
        checksum ^= ((uint32_t)(*bytes++)) << 24U;
        for (bits = 0; bits < 8; ++bits) {
            if (checksum & 0x80000000U)
                checksum = (checksum << 1U) ^ 0x04c11db7U;
            else
                checksum <<= 1U;
        }
    }
    return ~checksum;
}

int32_t SAVE_IsBookkeepingValid(const void *data) {
    const BookkeepingStoredStats *const stats = ((const BookkeepingStoredStats *)(data));
    return stats->name == SAVE_BOOKKEEPING_SIGNATURE && stats->version == kBookkeepingVersion ? 1 : 0;
}

bool SAVE_ValidateSlot(const SaveSlotHeader *header, const SaveSlotPayload *data) {
    return SAVE_CalculateChecksum(data, sizeof(*data)) == header->checksum;
}

void SAVE_InitializeFile(SaveFileData *data) {
    uint32_t checksum;
    int32_t slotIndex;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    BookkeepingStoredStats *stats;
    SaveSlotHeader *slot;
#endif
    memset(data, 0, sizeof(*data));
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    stats = &data->storedStats;
    stats->name = SAVE_BOOKKEEPING_SIGNATURE;
    stats->version = kBookkeepingVersion;
    stats->retained09[0] = (uint8_t)GetVideoMode();
    stats->settingsFlags = g_playerStats.settingsFlags;
#else
    data->storedStats.name = SAVE_BOOKKEEPING_SIGNATURE;
    data->storedStats.version = kBookkeepingVersion;
    data->storedStats.settingsFlags = g_playerStats.settingsFlags;
#endif
    checksum = SAVE_CalculateChecksum(data->slotData, 0x1800);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    slot = data->slots;
    for (slotIndex = 0; slotIndex < 4; ++slotIndex)
        (slot++)->checksum = checksum;
#else
    for (slotIndex = 0; slotIndex < 4; ++slotIndex)
        data->slots[slotIndex].checksum = checksum;
#endif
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
#if defined(SHENMUE_S1_SHC)

    uint32_t *out = (uint32_t *)destination->save70MBSamples;
    const uint32_t *in = (const uint32_t *)source->save70MBSamples;
    int32_t count;
    for (count = 6; count > 0; --count)
        *out++ = *in++;
#else
    size_t index;
    for (index = 0; index < sizeof(destination->save70MBSamples); index += sizeof(uint32_t))
        memcpy(destination->save70MBSamples + index, source->save70MBSamples + index, sizeof(uint32_t));
    destination->bestTimeTicks = source->bestTimeTicks;
    destination->stateTick70MB = source->stateTick70MB;
#endif
    destination->attemptCount70MB = source->attemptCount70MB;
#if defined(SHENMUE_S1_SHC)
    *(uint32_t *)destination->u3.timeAccum70MB = *(const uint32_t *)source->u3.timeAccum70MB;
#else
    memcpy(destination->u3.timeAccum70MB, source->u3.timeAccum70MB, sizeof(uint32_t));
#endif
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
