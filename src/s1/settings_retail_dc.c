#include "s1/player_stats_dc.h"
#include "s1/arcade_scores_dc.h"
#include "s1/weather_textures_retail_dc.h"
void *AllocateColdStorageAsset(ColdStorageAsset asset, int32_t fromEnd, shen_name token);
void FreeColdStorage();
void ReadColdStorage();
#include "shenmue_dc.h"
#include "s1/cold_storage_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/font_dc.h"
#include "s1/hlib_dc.h"
#include <string.h>

#if SHENMUE_IS_DC && SHENMUE_IS_S1

void SCRL_SetLuminanceEnabled(uint32_t enabled);
void SCRL_SetLuminanceChannels(uint16_t first, uint16_t second, uint16_t third);
void SCRL_ResetPendingRead();
void InternalInit();
void Arcade_InitDefaultRankings();

void InitSettings() {
    shenInitDefaultSettings();
    shenInitDefaultStats();
    shenInitDefaultCassetteInventory();
    SCRL_SetLuminanceEnabled(0);
    SCRL_SetLuminanceChannels(0, 0, 0);
    InitializeWeatherTextureSurfaces();
    SCRL_ResetPendingRead();
    InternalInit();
    Arcade_InitDefaultRankings();
}

void *AllocateColdStorageAsset(ColdStorageAsset asset, int32_t fromEnd, shen_name token) {
    const ColdStorageEntry *entry;
    const SHEN_BYTE *source;
    const uint32_t *base;
    uint32_t size;
    void *result;
    if (((uint32_t)(asset)) >= kColdStorageAssetCount)
        return nullptr;
    base = ((const uint32_t *)(kColdStorageBuffer + 0x10));
    entry = &(((const ColdStorageEntry *)(((const SHEN_BYTE *)(base)) + base[3]))[asset]);
    source = ((const SHEN_BYTE *)(base)) + entry->offset;
    size = entry->size;
    if (fromEnd)
        result = HLib_AllocMemBlock(size, SHEN_NAME_VALUE(token));
    else
        result = HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(token));
    memcpy(result, source, size);
    return result;
}

void FreeColdStorage() {
    HLib_FreeTaskDataDefault(((TaskData *)(kColdStorageReservation)));
}

void ReadColdStorage() {
    HLib_ReserveMemBlock(kColdStorageReservation, kColdStorageReservationBytes, TASK_COLD);
    shenLoadFile("MISC", "COLD.BIN", ((void *)(kColdStorageBuffer)), -1);
}

#endif
