#include "shenmue_dc.h"
#include "s1/task/obje_render_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/obje_dc.h"

static void DrawObjectCells(
    const DynamicMapEntry *map, const Vector3 *position, int32_t yaw, int32_t count, const ObjectGridCell *cells, bool occluded) {
    int32_t run;
    ObjectGridCell origin;
    if (position->x == 0.0f && position->y == 0.0f && position->z == 0.0f && !yaw) {
        origin.x = g_objeCameraGridX;
        origin.z = g_objeCameraGridZ;
    } else {
        float x;
        Vector3 local;
        const float deltaX = g_objeCameraPosition.x - position->x;
        const float deltaZ = g_objeCameraPosition.z - position->z;
        Vector2 rotation;
        CalculateFixedSinCos(((uint16_t)(yaw)), &rotation);
        x = rotation.x * deltaZ;
        x = __builtin_fmaf(deltaX, rotation.y, x);
        {
    struct Vector3 initialValue0 = {0};
    initialValue0.x = x;
    initialValue0.y = 0.0f;
    initialValue0.z = rotation.y * deltaZ - rotation.x * deltaX;
    local = initialValue0;
}
        OBJE_GetGridCell(&local, &origin);
        njTranslate(nullptr, position->x, position->y, position->z);
        njRotateY(nullptr, yaw);
    }
    GetMatrix(&g_mapClipBaseMatrix);
    run = 0;
    if (map->clipCellPointers[0].cellX == kMapClipAlwaysVisible) {
        const DynamicMapClipCellRun *cell = &(map->clipCellPointers[0]);
        MT5_DrawAlwaysVisibleClipRecords(map->sceneObjectData + cell->firstIndex, cell->count);
        ++run;
    }
    for (; run < map->sceneObjectCount; ++run) {
        int32_t candidate;
        const DynamicMapClipCellRun *cell = &(map->clipCellPointers[run]);
        for (candidate = 0; candidate < count; ++candidate) {
            if (cell->cellX == ((int32_t)(cells[candidate].x)) + origin.x && cell->cellZ == ((int32_t)(cells[candidate].z)) + origin.z) {
                if (occluded)
                    MT5_DrawOccludedClipRecords(map->sceneObjectData + cell->firstIndex, cell->count);
                else
                    MT5_DrawClipRecords(map->sceneObjectData + cell->firstIndex, cell->count);
                break;
            }
        }
    }
}

void OBJE_DrawMapCells(int32_t slot, int32_t cellCount, const ObjectGridCell *cells) {
    const DynamicMapEntry *map = &(g_dynamicMapSlots[slot]);
    DrawObjectCells(map, &map->position, map->yaw, cellCount, cells, false);
}

void OBJE_DrawOccludedMapCells(int32_t slot, int32_t cellCount, const ObjectGridCell *cells) {
    const DynamicMapEntry *map = &(g_dynamicMapSlots[slot]);
    DrawObjectCells(map, &map->position, map->yaw, cellCount, cells, true);
}

void OBJE_DrawTransformedMapCells(int32_t slot, int32_t transform, int32_t cellCount, const ObjectGridCell *cells) {
    const DynamicMapStaticTransform *placement = &(g_dynamicMapStaticTransforms[transform]);
    DrawObjectCells(&g_dynamicMapSlots[slot], &placement->position, placement->yaw, cellCount, cells, false);
}

void OBJE_DrawOccludedTransformedMapCells(int32_t slot, int32_t transform, int32_t cellCount, const ObjectGridCell *cells) {
    const DynamicMapStaticTransform *placement = &(g_dynamicMapStaticTransforms[transform]);
    DrawObjectCells(&g_dynamicMapSlots[slot], &placement->position, placement->yaw, cellCount, cells, true);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"

#if defined(SHENMUE_S1_SHC)
void OBJE_DrawCellRuns(int32_t cellCount, const Vector2s *cells, const DynamicMapClipCellRun *runs, DynamicMapClipRecord *const *records, int32_t runCount,
    int16_t originX, int16_t originZ) {
    int32_t run;
    int32_t first;
    MT5_SaveClipMatrix();
    first = 0;
    if (runs->cellX == kMapClipAlwaysVisible) {
        MT5_DrawAlwaysVisibleClipRecords(records, runs->count);
        ++runs;
        ++first;
    }
    for (run = first; run < runCount; ++run, ++runs) {
        int32_t cell;
        const int16_t x = (int16_t)(runs->cellX - originX);
        const int16_t z = (int16_t)(runs->cellZ - originZ);
        const Vector2s *point = cells;
        for (cell = 0; cell < cellCount; ++cell, ++point) {
            if (x == point->x && z == point->y) {
                MT5_DrawClipRecords(records + runs->firstIndex, runs->count);
                break;
            }
        }
    }
}

void OBJE_DrawOccludedCellRuns(int32_t cellCount, const Vector2s *cells, const DynamicMapClipCellRun *runs, DynamicMapClipRecord *const *records,
    int32_t runCount, int16_t originX, int16_t originZ) {
    int32_t run;
    int32_t first;
    MT5_SaveClipMatrix();
    first = 0;
    if (runs->cellX == kMapClipAlwaysVisible) {
        MT5_DrawAlwaysVisibleClipRecords(records, runs->count);
        ++runs;
        ++first;
    }
    for (run = first; run < runCount; ++run, ++runs) {
        int32_t cell;
        const int16_t x = (int16_t)(runs->cellX - originX);
        const int16_t z = (int16_t)(runs->cellZ - originZ);
        const Vector2s *point = cells;
        for (cell = 0; cell < cellCount; ++cell, ++point) {
            if (x == point->x && z == point->y) {
                MT5_DrawOccludedClipRecords(records + runs->firstIndex, runs->count);
                break;
            }
        }
    }
}

void OBJE_DrawAlphaCellRuns(int32_t cellCount, const Vector2s *cells, const DynamicMapClipCellRun *runs, DynamicMapClipRecord *const *records, int32_t runCount,
    int16_t originX, int16_t originZ, float opacity) {
    int32_t run;
    int32_t first;
    MT5_SaveAlphaClipMatrix();
    first = 0;
    if (runs->cellX == kMapClipAlwaysVisible) {
        MT5_DrawAlwaysVisibleAlphaClipRecords(records, runs->count, opacity);
        ++runs;
        ++first;
    }
    for (run = first; run < runCount; ++run, ++runs) {
        int32_t cell;
        const int16_t x = (int16_t)(runs->cellX - originX);
        const int16_t z = (int16_t)(runs->cellZ - originZ);
        const Vector2s *point = cells;
        for (cell = 0; cell < cellCount; ++cell, ++point) {
            if (x == point->x && z == point->y) {
                MT5_DrawAlphaClipRecords(records + runs->firstIndex, runs->count, opacity);
                break;
            }
        }
    }
}
#else
void OBJE_DrawCellRuns(DynamicMapClipRecord *const *records, int32_t cellCount, const Vector2s *cells, const DynamicMapClipCellRun *runs, int32_t runCount,
    int16_t originX, int16_t originZ) {
    int32_t run;
    GetMatrix(&g_mapClipBaseMatrix);
    run = 0;
    if (runs->cellX == kMapClipAlwaysVisible) {
        MT5_DrawAlwaysVisibleClipRecords(records, runs->count);
        ++runs;
        ++run;
    }
    for (; run < runCount; ++run, ++runs) {
        int32_t cell;
        for (cell = 0; cell < cellCount; ++cell) {
            if (((int16_t)(runs->cellX - originX)) == cells[cell].x && ((int16_t)(runs->cellZ - originZ)) == cells[cell].y) {
                MT5_DrawClipRecords(records + runs->firstIndex, runs->count);
                break;
            }
        }
    }
}

void OBJE_DrawOccludedCellRuns(DynamicMapClipRecord *const *records, int32_t cellCount, const Vector2s *cells, const DynamicMapClipCellRun *runs,
    int32_t runCount, int16_t originX, int16_t originZ) {
    int32_t run;
    GetMatrix(&g_mapClipBaseMatrix);
    run = 0;
    if (runs->cellX == kMapClipAlwaysVisible) {
        MT5_DrawAlwaysVisibleClipRecords(records, runs->count);
        ++runs;
        ++run;
    }
    for (; run < runCount; ++run, ++runs) {
        int32_t cell;
        for (cell = 0; cell < cellCount; ++cell) {
            if (((int16_t)(runs->cellX - originX)) == cells[cell].x && ((int16_t)(runs->cellZ - originZ)) == cells[cell].y) {
                MT5_DrawOccludedClipRecords(records + runs->firstIndex, runs->count);
                break;
            }
        }
    }
}

void OBJE_DrawAlphaCellRuns(DynamicMapClipRecord *const *records, int32_t cellCount, const Vector2s *cells, const DynamicMapClipCellRun *runs, int32_t runCount,
    int16_t originX, int16_t originZ, float opacity) {
    int32_t run;
    GetMatrix(&g_mapAlphaClipBaseMatrix);
    run = 0;
    if (runs->cellX == kMapClipAlwaysVisible) {
        MT5_DrawAlwaysVisibleAlphaClipRecords(records, runs->count, opacity);
        ++runs;
        ++run;
    }
    for (; run < runCount; ++run, ++runs) {
        int32_t cell;
        for (cell = 0; cell < cellCount; ++cell) {
            if (((int16_t)(runs->cellX - originX)) == cells[cell].x && ((int16_t)(runs->cellZ - originZ)) == cells[cell].y) {
                MT5_DrawAlphaClipRecords(records + runs->firstIndex, runs->count, opacity);
                break;
            }
        }
    }
}
#endif

#endif
