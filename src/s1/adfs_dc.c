#include "shenmue_dc.h"
#include "s1/adfs_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/file_loader_dc.h"
#include <cri_adxf.h>

SHEN_ARRAY(PackAdfsWrapper, 32, g_adfsWrappers) = SHEN_ZERO;
int32_t g_adfsPersistentPartitionCount = 0;

void SOND_PreserveNextPartition() {
    ++g_adfsPersistentPartitionCount;
}

static uint32_t CalculateADFSWorkBytes(int32_t entries) {
    return (((uint32_t)(entries + 1)) * 2U + 0x16U) / 4U * 4U;
}

void *AllocateADFS(int32_t entries) {
    return HLib_AllocMemBlock(CalculateADFSWorkBytes(entries), SHEN_NAME_VALUE(TASK_ADFS));
}

void SOND_ResetPartitions() {
    int32_t index;
    for (index = g_adfsPersistentPartitionCount; index < 32; ++index)
        g_adfsWrappers[index].status = -1;
}

PackAdfsWrapper *ReadADFS_Wrapper(char *directory, const char *filename, int32_t entries) {
    return ReadADFSIntoBuffer(directory, filename, entries, nullptr);
}

PackAdfsWrapper *ReadADFSIntoBuffer(char *directory, const char *filename, int32_t entries, void *buffer) {
    int32_t index;
    int32_t result;
    PackAdfsWrapper *partition;
    for (index = 0; index < 32; ++index) {
        if (g_adfsWrappers[index].status == -1)
            break;
    }
    if (index < 32) {
        partition = &(g_adfsWrappers[index]);
        partition->status = index;
        if (buffer)
            partition->taskData = ((TaskData *)(buffer));
        else
            partition->taskData = ((TaskData *)(HLib_AllocHeapMemBlock(CalculateADFSWorkBytes(entries), SHEN_NAME_VALUE(TASK_ADFS))));
        ReselectDiscDirectory(directory);
        result = ADXF_LoadPartition(index, ((char *)(filename)), partition->taskData, entries);
        if (!result)
            return partition;
    }
    return nullptr;
}

void FreeADFS(PackAdfsWrapper *partition) {
    HLib_FreeTaskDataDefault(partition->taskData);
    partition->status = -1;
}

#endif
