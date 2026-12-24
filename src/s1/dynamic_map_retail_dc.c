#include "shenmue_dc.h"
#include "s1/dynamic_map_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "s1/hlib_dc.h"
#include "s1/map_clip_tables_retail_dc.h"
#include "s1/collision_dc.h"
#include "s1/task/came_dc.h"

DynamicMapEntry g_dynamicMapSlots[32] = SHEN_ZERO;
DynamicMapStaticTransform g_dynamicMapStaticTransforms[32] = SHEN_ZERO;
DynamicMapLodSnapshot g_dynamicMapLodSnapshot = SHEN_ZERO;
DynamicMapAuxiliary g_dynamicMapAuxiliary[32] = SHEN_ZERO;
float g_mapBlockScale = 0.0f;
float g_configuredMapBlockScale = 0.0f;
int32_t g_mapViewYaw = 0;
int32_t g_alternateMapIds[32] = SHEN_ZERO;
uint32_t g_mapAreaOverrideId = 0;
float g_mapPrimaryClipDistance = 0.0f;
DynamicMapClipRecord *g_clipRecords = nullptr;
int32_t g_clipRecordCount = 0;
int32_t g_dynamicClipRecordCount = 0;
int32_t g_staticClipCellCount = 0;
int32_t g_dynamicClipCellCount = 0;
int32_t g_category4Count = 0;
int32_t g_category8Count = 0;
int32_t g_category12Count = 0;
int32_t g_category16Count = 0;
int16_t (*g_staticClipCells)[2] = nullptr;
int16_t (*g_dynamicClipCells)[2] = nullptr;
float g_activeBlockScale = 0.0f;
MapMeshPrefix *g_activeMapMesh = nullptr;
DynamicMapClipRecord *g_activeClipRecord = nullptr;
Matrix4x4 g_dynamicClipTransform = SHEN_ZERO;
float g_mapClipCellX = 0.0f;
float g_mapClipCellZ = 0.0f;
float g_mapClipMaxScale = 0.0f;
int16_t g_mapClipCellCoordinateX = 0;
int16_t g_mapClipCellCoordinateZ = 0;

void DYNM_CountClipRecords(Mt5Object *node) {
    if (node->mesh)
        ++g_clipRecordCount;
    if (node->child)
        DYNM_CountClipRecords(node->child);
    if (node->sibling)
        DYNM_CountClipRecords(node->sibling);
}

int32_t DYNM_InsertUniqueClipCell(int16_t x, int16_t z, int16_t (*cells)[2]) {
    Vector2s *cell = ((Vector2s *)(cells));
    Vector2s *entry;
    if (cell->x == kMapClipCellEnd) {
        cell->x = x;
        cell->y = z;
        ++cell;
        cell->y = kMapClipCellEnd;
        cell->x = kMapClipCellEnd;
    } else {
        do {
            if (x == cell->x && cell->y == z)
                return 0;
            ++cell;
            entry = cell - 1;
        } while (entry->x != kMapClipCellEnd);
        cell->x = entry->x;
        cell->y = entry->y;
        entry->x = x;
        entry->y = z;
    }
    return 1;
}

void DYNM_PrioritizeAlwaysVisibleCell(int32_t count, int16_t (*cells)[2]) {
    Vector2s first;
    int16_t (*head)[2];
    int32_t index;
    int32_t found;
    if (cells[0][0] == kMapClipAlwaysVisible)
        return;
    first.x = cells[0][0];
    first.y = cells[0][1];
    head = cells;
    found = 0;
    for (index = 1; index < count; ++index) {
        ++cells;
        if ((*cells)[0] == kMapClipAlwaysVisible) {
            found = 1;
            break;
        }
    }
    if (found) {
        (*cells)[0] = first.x;
        (*cells)[1] = first.y;
        head[0][1] = kMapClipAlwaysVisible;
        head[0][0] = kMapClipAlwaysVisible;
    }
}

void DYNM_FinalizeClipCells(int32_t index, int32_t recordCount, int32_t dynamicRecordCount) {
    int32_t cell;
    int32_t firstIndex;
    int32_t cellCount;
    int16_t (*cells)[2];
    DynamicMapClipCell *output;
    DynamicMapClipCellRun *runs;
    DynamicMapClipCellRun *run;
    DynamicMapClipRecord **records;
    cellCount = 0;
    cells = g_staticClipCells;
    while ((*cells)[0] != kMapClipCellEnd) {
        ++cells;
        ++cellCount;
    }
    DYNM_SetSceneObjectCount(cellCount, index);
    runs =
        ((DynamicMapClipCellRun *)(HLib_AllocHeapMemBlock(((uint32_t)(cellCount + 1)) * 12, SHEN_NAME_VALUE(MAP_STATIC_CELLS))));
    DYNM_SetClipCellPointers(runs, index);
    records =
        ((DynamicMapClipRecord **)(HLib_AllocHeapMemBlock(((uint32_t)(recordCount - dynamicRecordCount + 1)) * 4, SHEN_NAME_VALUE(MAP_STATIC_RECORDS))));
    DYNM_SetSceneObjectData(records, index);
    cells = g_staticClipCells;
    DYNM_PrioritizeAlwaysVisibleCell(cellCount, cells);
    run = runs;
    for (cell = 0; cell < cellCount; ++cell, ++run, ++cells) {
        run->cellX = (*cells)[0];
        run->cellZ = (*cells)[1];
        run->count = 0;
        run->firstIndex = 0;
    }
    run = runs;
    for (cell = 0; cell < cellCount; ++cell, ++run) {
        int32_t entry;
        DynamicMapClipRecord *record = DYNM_GetClipRecords(((int16_t)(index)));
        for (entry = 0; entry < recordCount; ++entry, ++record) {
            if (record->category != 255 && record->cellX == run->cellX && record->cellZ == run->cellZ) {
                ++run->count;
                *records++ = record;
            }
        }
    }
    runs->firstIndex = 0;
    firstIndex = 0;
    run = runs + 1;
    for (cell = 1; cell < cellCount; ++cell, ++run) {
        firstIndex += run[-1].count;
        run->firstIndex = firstIndex;
    }
    if (!dynamicRecordCount)
        return;
    cellCount = 0;
    cells = g_dynamicClipCells;
    while ((*cells)[0] != kMapClipCellEnd) {
        ++cells;
        ++cellCount;
    }
    runs =
        ((DynamicMapClipCellRun *)(HLib_AllocHeapMemBlock(((uint32_t)(cellCount)) * 12, SHEN_NAME_VALUE(MAP_DYNAMIC_RUNS))));
    DYNM_SetDynamicCellRuns(runs, ((int16_t)(index)));
    DYNM_SetDynamicCellRunCount(cellCount, ((int16_t)(index)));
    run = runs;
    cells = g_dynamicClipCells;
    for (cell = 0; cell < cellCount; ++cell, ++run, ++cells) {
        run->cellX = (*cells)[0];
        run->cellZ = (*cells)[1];
        run->count = 0;
        run->firstIndex = 0;
    }
    output = DYNM_GetClipCells(((int16_t)(index)));
    run = runs;
    for (cell = 0; cell < cellCount; ++cell, ++run) {
        int32_t entry;
        const DynamicMapClipRecord *record = DYNM_GetClipRecords(((int16_t)(index)));
        for (entry = 0; entry < recordCount; ++entry, ++record) {
            if (record->category == 255 && record->cellX == run->cellX && record->cellZ == run->cellZ) {
                ++run->count;
                output->position.x = record->position.x;
                output->position.y = record->position.y;
                output->position.z = record->position.z;
                output->radius = record->radius * 0.69f;
                ++output;
            }
        }
    }
    runs->firstIndex = 0;
    firstIndex = 0;
    run = runs + 1;
    for (cell = 1; cell < cellCount; ++cell, ++run) {
        firstIndex += run[-1].count;
        run->firstIndex = firstIndex;
    }
}

void DYNM_BuildClipRecords(Mt5Object *node) {
    if (node->mesh) {
        g_activeMapMesh = ((MapMeshPrefix *)(node->mesh));
        g_activeClipRecord = g_clipRecords + g_clipRecordCount;
        g_activeClipRecord->position.x = g_activeMapMesh->centre.x;
        g_activeClipRecord->position.y = g_activeMapMesh->centre.y;
        g_activeClipRecord->position.z = g_activeMapMesh->centre.z;
        g_activeClipRecord->radius = g_activeMapMesh->radius;
        g_mapClipMaxScale = node->scale.x;
        if (node->scale.y > g_mapClipMaxScale)
            g_mapClipMaxScale = node->scale.y;
        if (node->scale.z > g_mapClipMaxScale)
            g_mapClipMaxScale = node->scale.z;
        g_activeClipRecord->radius *= g_mapClipMaxScale;
        g_activeClipRecord->maxScale = g_mapClipMaxScale;
        g_activeClipRecord->node = node;
        g_mapClipCellX = (g_activeClipRecord->position.x + node->position.x) * g_activeBlockScale;
        g_mapClipCellZ = (g_activeClipRecord->position.z + node->position.z) * g_activeBlockScale;
        if (node->flags >= 12)
            node->flags = 0;
        g_activeClipRecord->category = kMapClipCategories[node->flags];
        if (g_activeClipRecord->category != 255 && g_activeClipRecord->category > 16)
            g_activeClipRecord->category = 0;
        if (g_mapClipCellX < 0.0f)
            g_mapClipCellX -= 1.0f;
        if (g_mapClipCellZ < 0.0f)
            g_mapClipCellZ -= 1.0f;
        g_mapClipCellCoordinateX = ((int16_t)(((int32_t)(g_mapClipCellX))));
        g_mapClipCellCoordinateZ = ((int16_t)(((int32_t)(g_mapClipCellZ))));
        switch (g_activeClipRecord->category) {
        case 4:
            ++g_category4Count;
            break;
        case 8:
            ++g_category8Count;
            break;
        case 12:
            ++g_category12Count;
            break;
        case 16:
            ++g_category16Count;
            g_mapClipCellCoordinateX = g_mapClipCellCoordinateZ = kMapClipAlwaysVisible;
            break;
        }
        g_activeClipRecord->cellX = g_mapClipCellCoordinateX;
        g_activeClipRecord->cellZ = g_mapClipCellCoordinateZ;
        if (g_activeClipRecord->category != 255) {
            if ((g_staticClipCellCount += DYNM_InsertUniqueClipCell(g_mapClipCellCoordinateX, g_mapClipCellCoordinateZ, g_staticClipCells)) > 512) {
            }
        } else {
            const Vector3 *vector;
            Matrix4x4_Push(nullptr);
            vector = &node->position;
            Matrix4x4_preTranslate(vector->x, vector->y, vector->z);
            Matrix4x4_RotateAroundZ_Wrapper(node->rotation.z);
            Matrix4x4_RotateAroundY_Wrapper(node->rotation.y);
            Matrix4x4_RotateAroundX_Wrapper(node->rotation.x);
            vector = &node->scale;
            Matrix4x4_Scale(vector->x, vector->y, vector->z);
            GetMatrix(&g_dynamicClipTransform);
            Matrix4x4_Pop(1);
            g_activeClipRecord->position.x = g_dynamicClipTransform.rows[3].x;
            g_activeClipRecord->position.y = g_dynamicClipTransform.rows[3].y;
            g_activeClipRecord->position.z = g_dynamicClipTransform.rows[3].z;
            if ((g_dynamicClipCellCount += DYNM_InsertUniqueClipCell(g_mapClipCellCoordinateX, g_mapClipCellCoordinateZ, g_dynamicClipCells)) > 512) {
            }
            ++g_dynamicClipRecordCount;
        }
        ++g_clipRecordCount;
    }
    if (node->child)
        DYNM_BuildClipRecords(node->child);
    if (node->sibling)
        DYNM_BuildClipRecords(node->sibling);
}

void BuildMapPackClipRuntimeTables(Mt5Object *model, int32_t index) {
    int16_t mapIndex;
    DynamicMapClipRecord *records;
    g_clipRecordCount = 0;
    DYNM_CountClipRecords(model);
    records =
        ((DynamicMapClipRecord *)(HLib_AllocHeapMemBlock(((uint32_t)(g_clipRecordCount + 1)) * 32, SHEN_NAME_VALUE(MAP_CLIP))));
    DYNM_SetClipRecords(records, index);
    g_clipRecordCount = 0;
    g_dynamicClipRecordCount = 0;
    g_category8Count = 0;
    g_category16Count = 0;
    g_category12Count = 0;
    g_category4Count = 0;
    mapIndex = ((int16_t)(index));
    g_clipRecords = DYNM_GetClipRecords(mapIndex);
    g_staticClipCells = ((int16_t (*)[2])(HLib_AllocMemBlock(0x800, SHEN_NAME_VALUE(MAP_STATIC_CELL_TEMP))));
    g_dynamicClipCells = ((int16_t (*)[2])(HLib_AllocMemBlock(0x800, SHEN_NAME_VALUE(MAP_DYNAMIC_CELL_TEMP))));
    g_staticClipCells[0][0] = kMapClipCellEnd;
    g_staticClipCells[0][1] = kMapClipCellEnd;
    g_dynamicClipCells[0][0] = kMapClipCellEnd;
    g_dynamicClipCells[0][1] = kMapClipCellEnd;
    g_activeBlockScale = DYNM_GetMapBlockScale();
    g_staticClipCellCount = 0;
    g_dynamicClipCellCount = 0;
    PushUnitMatrix();
    DYNM_BuildClipRecords(model);
    Matrix4x4_Pop(1);
    DYNM_SetClipCells(nullptr, mapIndex);
    DYNM_SetClipCellsReady(0, mapIndex);
    if (g_dynamicClipRecordCount) {
        DynamicMapClipCell *const cells =
            ((DynamicMapClipCell *)(HLib_AllocHeapMemBlock(((uint32_t)(g_dynamicClipRecordCount)) * 16, SHEN_NAME_VALUE(MAP_DYNAMIC_CELLS))));
        DYNM_SetClipCells(cells, mapIndex);
        DYNM_SetClipCellCount(g_dynamicClipRecordCount, mapIndex);
        DYNM_SetClipCellsReady(1, mapIndex);
    }
    DYNM_FinalizeClipCells(index, g_clipRecordCount, g_dynamicClipRecordCount);
    HLib_FreeTaskDataDefault(((TaskData *)(g_staticClipCells)));
    HLib_FreeTaskDataDefault(((TaskData *)(g_dynamicClipCells)));
    DYNM_SetStaticRecordCount(g_clipRecordCount - g_dynamicClipRecordCount, mapIndex);
    DYNM_SetCategory16Count(g_category16Count, mapIndex);
    DYNM_SetCategory8Count(g_category8Count, mapIndex);
    DYNM_SetDynamicRecordCount(g_dynamicClipRecordCount, mapIndex);
    DYNM_SetCategory12Count(g_category12Count, mapIndex);
    DYNM_SetCategory4Count(g_category4Count, mapIndex);
}

const Vector2s *DYNM_GetDirectionalClipOffsets(int16_t direction) {
    return kMapDirectionalClipSectors[direction].offsets;
}

int32_t DYNM_GetClipDistanceTier(float distance) {
    int32_t tier = ((int32_t)(g_mapBlockScale * distance));
    if (tier < 0)
        tier = 0;
    if (tier >= 11)
        tier = 10;
    return tier;
}

int32_t DYNM_GetDirectionalClipCount(int16_t direction, int32_t distanceTier) {
    return kMapDirectionalClipSectors[direction].counts[distanceTier];
}

#if SHENMUE_IS_S1
void DYNM_NoOp_0() {
}
#endif

void DYNM_GetClipCellCoordinates(const Vector3 *position, Vector2s *cell) {
    float x = position->x * g_mapBlockScale;
    float z = position->z * g_mapBlockScale;
    if (x < 0.0f)
        x -= 1.0f;
    if (z < 0.0f)
        z -= 1.0f;
    cell->x = ((int16_t)(((int32_t)(x))));
    cell->y = ((int16_t)(((int32_t)(z))));
}

void DYNM_UpdateCameraState() {
    g_mapBlockScale = DYNM_GetMapBlockScale();
    g_mapViewYaw = ReturnCurrentFixed16Angle();
    g_mapPrimaryClipDistance = CAME_GetPrimaryLodDistance();
    MT5_SetClipParameters(g_mapPrimaryClipDistance, CAME_GetSecondaryLodDistance(), CAME_GetTertiaryLodDistance(), CAME_GetHorizontalCullTangent(),
                          CAME_GetVerticalCullTangent());
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const MapDirectionalClipSector kMapDirectionalClipSectors[16] = {{kMapDirectionalClipOffsets0, {9, 17, 25, 36, 48, 64, 79, 98, 116, 137, 162}},
    {kMapDirectionalClipOffsets1, {9, 15, 23, 34, 45, 60, 76, 94, 114, 136, 159}},
    {kMapDirectionalClipOffsets2, {9, 15, 23, 34, 45, 60, 76, 94, 114, 134, 159}},
    {kMapDirectionalClipOffsets3, {9, 17, 25, 36, 48, 64, 79, 98, 116, 137, 160}},
    {kMapDirectionalClipOffsets4, {9, 17, 25, 36, 48, 64, 79, 98, 116, 137, 162}},
    {kMapDirectionalClipOffsets5, {9, 15, 23, 34, 45, 60, 76, 94, 114, 136, 159}},
    {kMapDirectionalClipOffsets6, {9, 15, 23, 34, 45, 60, 76, 94, 114, 134, 159}},
    {kMapDirectionalClipOffsets7, {9, 17, 25, 36, 48, 64, 79, 98, 116, 137, 160}},
    {kMapDirectionalClipOffsets8, {9, 17, 25, 36, 48, 64, 79, 98, 116, 137, 162}},
    {kMapDirectionalClipOffsets9, {9, 15, 23, 34, 45, 60, 76, 94, 114, 136, 159}},
    {kMapDirectionalClipOffsets10, {9, 15, 23, 34, 45, 60, 76, 94, 114, 134, 159}},
    {kMapDirectionalClipOffsets11, {9, 17, 25, 36, 48, 64, 79, 98, 116, 137, 160}},
    {kMapDirectionalClipOffsets12, {9, 17, 25, 36, 48, 64, 79, 98, 116, 137, 162}},
    {kMapDirectionalClipOffsets13, {9, 15, 23, 34, 45, 60, 76, 94, 114, 136, 159}},
    {kMapDirectionalClipOffsets14, {9, 15, 23, 34, 45, 60, 76, 94, 114, 134, 159}},
    {kMapDirectionalClipOffsets15, {9, 17, 25, 36, 48, 64, 79, 98, 116, 137, 160}}};
#endif
