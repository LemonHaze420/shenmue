#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/wexe_dc.h"
#include <stdio.h>
#include <string.h>

MapQuerySet *g_activeMapQuerySet = nullptr;
const int32_t *g_selectedCollisionFunction = nullptr;
uint32_t g_collisionSelectionFlags = 0;
int32_t g_taskCollisionCache[2] = SHEN_ZERO;

MapQuerySet *COLS_CreateMapQuerySet(MapInfoSubchunk *subchunk) {
    int32_t count = 0;
    MapQuerySet *const query = ((MapQuerySet *)(HLib_AllocHeapMemBlock(sizeof(MapQuerySet), SHEN_NAME_VALUE(TASK_MRGN))));
    if (query) {
        memset(query, 0, sizeof(*query));
        while (SHEN_NAME_VALUE(subchunk->token) || subchunk->size) {
            const int32_t size = subchunk->size;
            switch (SHEN_NAME_VALUE(subchunk->token)) {
            case COLLISION_COLI:
                query->collision = subchunk;
                query->collisionSize = size;
                break;
            case COLLISION_HGHT:
                query->height = subchunk;
                query->heightSize = size;
                break;
            case COLLISION_EVNT:
                query->event = subchunk;
                query->eventSize = size;
                break;
            case COLLISION_UNDU:
                query->undo = subchunk;
                query->undoSize = size;
                break;
            case COLLISION_SOND:
                query->sound = subchunk;
                query->soundSize = size;
                break;
            case COLLISION_PROP:
                query->property = subchunk;
                query->propertySize = size;
                break;
            }
            ++count;
            subchunk = ((MapInfoSubchunk *)(((SHEN_BYTE *)(subchunk)) + size + 8));
        }
        query->sectionOffsetTable = ((uint32_t *)(subchunk + 1));
        if (GetFCAS() & 2U)
            g_collisionForecastFlag02 = 1;
        else
            g_collisionForecastFlag02 = 0;
    }
    return query;
}

void COLS_FreeMapQuerySet(MapQuerySet *query) {
    HLib_FreeTaskDataDefault(((TaskData *)(query)));
}

void COLS_ResetQueryState() {
    int32_t index;
    g_activeMapQuerySet = nullptr;
    g_selectedCollisionFunction = nullptr;
    g_collisionSelectionFlags = 0;
    COLS_SetQueryVector(nullptr);
    for (index = 0; index < 2; ++index)
        g_taskCollisionCache[index] = -1;
}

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

void COLS_Process(void *chunk) {
    MapInfoSubchunk *section;
    MapInfoSubchunk *cursor;
    MapInfoSubchunk *walk;
    int32_t count;
    int32_t index;
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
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

void COLS_SetQueryVector(const Vector4 *vector) {
    if (vector) {
        g_collisionQueryVectorEnabled = 1;
        memcpy(&g_collisionQueryVector, vector, sizeof(g_collisionQueryVector));
    } else {
        g_collisionQueryVectorEnabled = 1;
        g_collisionQueryVector.x = 0.0f;
        g_collisionQueryVector.y = 0.0f;
        g_collisionQueryVector.z = 0.0f;
        g_collisionQueryVector.w = 0.0f;
    }
}

void COLS_ReloadMapChunk() {
    COLS_Free();
    COLS_Process(MAPINFO_FindNativeChunk(&MAPINFO_COLS, ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapInfo));
}

#endif
