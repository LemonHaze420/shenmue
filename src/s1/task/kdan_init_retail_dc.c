#include "shenmue_dc.h"
#include "s1/task/kdan_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"

void KDAN_Init() {
    g_kaidanOccupancyHead = nullptr;
    g_kaidanFreeListHead = nullptr;
    g_kaidanData = ((KaidanOccupancyEntry *)(HLib_AllocHeapMemBlock(kKaidanOccupancyCapacity * sizeof(KaidanOccupancyEntry), SHEN_NAME_VALUE(TASK_KDAN))));
}

#endif
