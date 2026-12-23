#include "s2/stream_audio_dc.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/file_loader_dc.hpp"
#include "s2/hlib.hpp"
#include "s2/directory_cache.hpp"
#include <sg_xpt.h>
#include <cri_adxf.h>

extern "C" long ADXF_LoadPartitionNw(long ptid, const char *fname, void *dir, void *ptinfo);
extern "C" long ADXF_GetPtStat(long ptid);

namespace shenmue {
namespace s2 {

void ReserveAudioPartitionSlot() {
    ++g_audioPartitionCount;
}

// @verified - d
void *AllocateAudioPartitionInfo(std::int32_t entryCount) {
    return HLib::AllocateTaskData(((static_cast<std::uint32_t>(entryCount) + 0x20U) >> 1) << 2, AUDIO_PARTITION_STORAGE);
}

// @verified - d
void ResetAudioPartitions() {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    for (std::int32_t index = g_audioPartitionCount; index < 16; ++index)
#else
    for (std::int32_t index = g_audioPartitionCount; index < 12; ++index)
#endif
        g_audioPartitions[index].id = -1;
}

AudioPartition *MountAudioPartitionDefault(const char *directory, const char *filename, std::int32_t entries) {
    return MountAudioPartition(directory, filename, entries, 0);
}

std::int32_t LoadAudioPartition(const char *directory, const char *filename, void *info, std::int32_t slot);

AudioPartition *MountAudioPartition(const char *directory, const char *filename, std::int32_t entries, void *providedInfo) {
    std::int32_t index;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    for (index = 0; index < 16; ++index)
        if (g_audioPartitions[index].id == -1)
            break;
    if (index > 15)
        return 0;
#else
    for (index = 0; index < 12; ++index)
        if (g_audioPartitions[index].id == -1)
            break;
    if (index > 11)
        return 0;
#endif
    AudioPartition *const partition = &g_audioPartitions[index];
    partition->id = index;
    if (providedInfo)
        partition->handle = providedInfo;
    else
        partition->handle = HLib::AllocateTaskData(((static_cast<std::uint32_t>(entries) + 0x20U) >> 1) << 2, AUDIO_PARTITION_STORAGE);
    if (LoadAudioPartition(directory, filename, partition->handle, index))
        return 0;
    return partition;
}

std::int32_t LoadAudioPartition(const char *directory, const char *filename, void *info, std::int32_t slot) {
    const std::int32_t result = ADXF_LoadPartitionNw(slot, filename, GetCachedDiscDirectory(directory), info);
    if (result == 0) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        do
            CheckDiscTray();
        while (ADXF_GetPtStat(slot) != 3);
#else
        std::int32_t status;
        while (CheckDiscTray(), (status = ADXF_GetPtStat(slot)) != 3)
            if (status == 4)
                return status;
#endif
    }
    return result;
}

// @verified - d
void ReleaseAudioPartition(AudioPartition *partition) {
    HLib::FreeTaskData(partition->handle);
    partition->id = -1;
}

} // namespace s2
} // namespace shenmue
#endif
