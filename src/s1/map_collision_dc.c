#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"

MapQuerySet *COLS_FindQuerySet(uint32_t name) {
    const MapQueryRuntimeEntry *entry;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    entry = ((const MapQueryRuntimeEntry *)(control->mapQueryRuntimeTable));
    if (entry) {
        while (entry->name) {
            if (entry->name == name)
                return entry->querySet;
            ++entry;
        }
    }
    return nullptr;
}

#endif
