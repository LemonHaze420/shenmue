#if !defined(__cplusplus) && !defined(SHENMUE_S1_ADFS_DC_HPP)
#define SHENMUE_S1_ADFS_DC_HPP
#include "shenmue_dc.h"
#include "s1/task/pack_base_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#define TASK_ADFS ((shen_name)(SHEN_NAME4('A', 'D', 'F', 'S')))
extern int32_t g_adfsPersistentPartitionCount;

void *AllocateADFS(int32_t entries);
void SOND_ResetPartitions();
void SOND_PreserveNextPartition();
PackAdfsWrapper *ReadADFSIntoBuffer(char *directory, const char *filename, int32_t entries, void *buffer);
PackAdfsWrapper *ReadADFS_Wrapper(char *directory, const char *filename, int32_t entries);
void FreeADFS(PackAdfsWrapper *partition);

#endif

#endif
