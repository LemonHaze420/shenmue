#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/wexe_dc.h"
#include <stdio.h>
#include <string.h>
MapQuerySet *COLS_CreateMapQuerySet(MapInfoSubchunk *subchunk);
void COLS_FreeMapQuerySet(MapQuerySet *query);
void COLS_ResetQueryState();

MapQuerySet *g_activeMapQuerySet = nullptr;
const int32_t *g_selectedCollisionFunction = nullptr;
uint32_t g_collisionSelectionFlags = 0;
int32_t g_taskCollisionCache[2] = SHEN_ZERO;

uint32_t COLS_UpdateTaskCollisionCache(int32_t slot, int32_t onlyIfChanged, const Vector3 *point) {
    int32_t values[4];
    CollisionPointQueryOutputs outputs;
    CollisionPointQueryOutputs *const query = &outputs;
    uint32_t result;
    query->value4 = &values[0];
    query->value8 = &values[1];
    query->valueC = &values[2];
    query->value10 = &values[3];
    if (CheckIsPointIntersectWith(point, query, (((uint32_t)((uint8_t)(slot + '0'))) << 24U) | SHEN_NAME4('C', 'N', 'T', '\0'))) {
        if (onlyIfChanged) {
            if (*((int32_t *)(query->value4)) == g_taskCollisionCache[slot])
                result = 0xffffffffU;
            else
                result = g_taskCollisionCache[slot] = *((int32_t *)(query->value4));
        } else {
            result = g_taskCollisionCache[slot] = *((int32_t *)(query->value4));
        }
    } else {
        g_taskCollisionCache[slot] = -1;
        result = 0xffffffffU;
    }
    return result;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void COLS_NoOp_10() {
}
#endif

void COLS_Process(void *chunk) {
    MapInfoSubchunk *section;
    MapInfoSubchunk *cursor;
    MapInfoSubchunk *walk;
    register int32_t count;
    register int32_t index;
    register MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (!chunk) {
        control->mapQueryRuntimeTable = nullptr;
        return;
    }
    section = ((MapInfoSubchunk *)(chunk)) + 1;
    cursor = section;
    count = 0;
    while (cursor->size > 0U) {
        cursor = ((MapInfoSubchunk *)(((SHEN_BYTE *)(cursor)) + cursor->size));
        ++count;
    }
    control->mapQueryRuntimeTable = HLib_AllocHeapMemBlock((count + 1) * sizeof(MapQueryRuntimeEntry), SHEN_NAME_VALUE(TASK_iCLT));
    walk = section;
    for (index = 0; index < count; ++index) {
        ((MapQueryRuntimeEntry *)(control->mapQueryRuntimeTable))[index].name = SHEN_NAME_VALUE(walk->token);
        ((MapQueryRuntimeEntry *)(control->mapQueryRuntimeTable))[index].querySet = COLS_CreateMapQuerySet(walk + 1);
        walk = ((MapInfoSubchunk *)(((SHEN_BYTE *)(walk)) + walk->size));
    }
    ((MapQueryRuntimeEntry *)(control->mapQueryRuntimeTable))[count].name = 0;
    ((MapQueryRuntimeEntry *)(control->mapQueryRuntimeTable))[count].querySet = nullptr;
    for (index = 0; index < 32; ++index) {
        int32_t entry;
        char name[8];
        const MapQueryRuntimeEntry *entries;
        sprintf(name, "%04d", index);
        entries = ((const MapQueryRuntimeEntry *)(control->mapQueryRuntimeTable));
        for (entry = 0; entry < count; ++entry) {
            if (entries[entry].name == *((const uint32_t *)(name))) {
                control->mapQuerySetsBySection[index] = entries[entry].querySet;
                break;
            }
        }
    }
}

void COLS_Free() {
    MapQueryRuntimeEntry last;
    int32_t index;
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->mapQueryRuntimeTable) {
        index = 0;
        last.querySet = nullptr;
        while (((MapQueryRuntimeEntry *)(control->mapQueryRuntimeTable))[index].querySet || ((MapQueryRuntimeEntry *)(control->mapQueryRuntimeTable))[index].name) {
            if (((MapQueryRuntimeEntry *)(control->mapQueryRuntimeTable))[index].querySet)
                COLS_FreeMapQuerySet(((MapQueryRuntimeEntry *)(control->mapQueryRuntimeTable))[index].querySet);
            last.name = ((MapQueryRuntimeEntry *)(control->mapQueryRuntimeTable))[index].name;
            ++index;
        }
        HLib_FreeTaskDataDefault(((TaskData *)(control->mapQueryRuntimeTable)));
        control->mapQueryRuntimeTable = nullptr;
        for (index = 0; index < 32; ++index)
            control->mapQuerySetsBySection[index] = nullptr;
        COLS_ResetQueryState();
    }
}

uint32_t g_collisionForecastFlag02 = 0;

void COLS_ReloadMapChunk() {
    COLS_Free();
    COLS_Process(MAPINFO_FindNativeChunk(&MAPINFO_COLS, ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapInfo));
}

#if SHENMUE_IS_S1
void COLS_NoOp_8() {
}
#endif

#endif
