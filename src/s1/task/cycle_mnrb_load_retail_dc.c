#include "shenmue_dc.h"
#include "s1/task/cycle_chair_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include "s1/task/cycle_file_retail_dc.h"
#include "s1/task/cycle_man_dc.h"

MobjCycle *FindConfiguredCycle(uint32_t identifier) {
    int32_t index;
    for (index = 0; index < g_MOBJ_num_entries; ++index) {
        if (SHEN_NAME_VALUE(g_MOBJ_Cycles[index].moveConfig->obj_id) == identifier)
            return &g_MOBJ_Cycles[index];
    }
    return nullptr;
}

void LoadMNRB() {
    g_mnrbFile = ((MnrbFile *)(FindFileSection(nullptr, CYCLE_MNRB)));
    if (g_mnrbFile) {
        g_mnrbEntries = ((MnrbRuntimeEntry *)(HLib_AllocHeapMemBlock(g_mnrbFile->entryCount * sizeof(MnrbRuntimeEntry), SHEN_NAME_VALUE(TASK_MORS))));
        g_mnrbReservations = ((MnrbReservation *)(HLib_AllocHeapMemBlock(kMnrbReservationCount * sizeof(MnrbReservation), SHEN_NAME_VALUE(TASK_MORS))));
        HLib_KeepMemBlockOnReset(g_mnrbEntries);
        HLib_KeepMemBlockOnReset(g_mnrbReservations);
    } else {
        g_mnrbEntries = nullptr;
        g_mnrbReservations = nullptr;
    }
}

#endif
