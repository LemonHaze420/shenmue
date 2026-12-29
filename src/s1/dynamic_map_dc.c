#include "shenmue_dc.h"
#include "s1/dynamic_map_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/came_dc.h"

static const int32_t kMapClipCategories[12] = {0, 0, 255, 0, 4, 0, 8, 0, 12, 16, 0, 0};

DynamicMapEntry g_dynamicMapSlots[32] = {0};
DynamicMapAuxiliary g_dynamicMapAuxiliary[32] = {0};
float g_mapBlockScale = 0.0f;
DynamicMapClipRecord *g_clipRecords = nullptr;
int32_t g_clipRecordCount = 0;
int32_t g_dynamicClipRecordCount = 0;
int32_t g_category4Count = 0;
int32_t g_category8Count = 0;
int32_t g_category12Count = 0;
int32_t g_category16Count = 0;
int16_t g_staticClipCells[256][2] = {0};
float g_activeBlockScale = 0.0f;
MapMeshPrefix *g_activeMapMesh = nullptr;
DynamicMapClipRecord *g_activeClipRecord = nullptr;
Matrix4x4 g_dynamicClipTransform = SHEN_ZERO;
float g_mapClipCellX = 0.0f;
float g_mapClipCellZ = 0.0f;
float g_mapClipMaxScale = 0.0f;
int16_t g_mapClipCellCoordinates[2] = {0};
int32_t g_objeCameraYaw = 0;
float g_CurrLODDistance_0 = 0.0f;
float g_CurrLODDistance_2 = 0.0f;
float g_objectHorizontalCullTangent = 0.0f;
float g_objectVerticalCullTangent = 0.0f;
Vector4 g_modelClipParameters = SHEN_ZERO;

void DYNM_SetClipCellsReady(int32_t value, int32_t index) {
    if (!((DynamicMapAuxiliary *)(((SHEN_BYTE *)(g_dynamicMapAuxiliary)) + ((int16_t)(((uint32_t)(index)) * sizeof(DynamicMapAuxiliary)))))->clipCells)
        ((DynamicMapAuxiliary *)(((SHEN_BYTE *)(g_dynamicMapAuxiliary)) + ((int16_t)(((uint32_t)(index)) * sizeof(DynamicMapAuxiliary)))))->clipCellsReady = 0;
    ((DynamicMapAuxiliary *)(((SHEN_BYTE *)(g_dynamicMapAuxiliary)) + ((int16_t)(((uint32_t)(index)) * sizeof(DynamicMapAuxiliary)))))->clipCellsReady = value;
}

void DYNM_SetAllClipCellsReady(int32_t value) {
    int32_t index;
    for (index = 0; index < 32; ++index)
        DYNM_SetClipCellsReady(value, index);
}

int32_t MT5_IsSphereWithinDistance(const Vector3 *position, float radius, float distance) {
    Vector3 view;
    Matrix4x4_TransformPoint(position, &view);
    return CalculatePlanarMagnitude(view.x, view.z) - radius < distance;
}

int32_t MT5_TestPrimaryClipSphere(const Vector3 *position, float radius) {
    float depth;
    float horizontal;
    float vertical;
    Vector3 view;
    Matrix4x4_TransformPoint(position, &view);
    depth = -view.z + radius;
    if (depth < 0.0f || -view.z - radius > g_modelClipParameters.x)
        return 0;
    horizontal = g_modelClipParameters.z * depth + radius;
    if (view.x > horizontal || !(view.x > -horizontal))
        return 0;
    vertical = g_modelClipParameters.w * depth + radius;
    if (view.y > vertical || !(view.y > -vertical))
        return 0;
    return 1;
}

float MT5_SetClipParameters(float primaryDistance, float secondaryDistance, float horizontalTangent, float verticalTangent) {
    {
    g_modelClipParameters.x = primaryDistance;
    g_modelClipParameters.y = secondaryDistance;
    g_modelClipParameters.z = horizontalTangent;
    g_modelClipParameters.w = verticalTangent;
}
    return secondaryDistance;
}

void DYNM_UpdateCameraState() {
    g_objeCameraYaw = ReturnCurrentFixed16Angle();
    g_CurrLODDistance_0 = CAME_GetPrimaryLodDistance();
    g_CurrLODDistance_2 = CAME_GetSecondaryLodDistance();
    g_objectHorizontalCullTangent = CAME_GetHorizontalCullTangent();
    g_objectVerticalCullTangent = CAME_GetVerticalCullTangent();
    MT5_SetClipParameters(g_CurrLODDistance_0, g_CurrLODDistance_2, g_objectHorizontalCullTangent, g_objectVerticalCullTangent);
}

void DYNM_ReleaseAuxiliary(int32_t index) {
    if (g_dynamicMapAuxiliary[(int16_t)(index)].clipCells)
        HLib_FreeTaskDataDefault(((TaskData *)(g_dynamicMapAuxiliary[(int16_t)(index)].clipCells)));
    g_dynamicMapAuxiliary[(int16_t)(index)].clipCells = nullptr;
    g_dynamicMapAuxiliary[(int16_t)(index)].clipCellCount = 0;
    g_dynamicMapAuxiliary[(int16_t)(index)].clipCellsReady = 0;
}

void DYNM_ResetAuxiliary() {
    int32_t index;
    DynamicMapAuxiliary *entry = g_dynamicMapAuxiliary;
    for (index = 32; index > 0; --index, ++entry) {
        entry->clipCells = nullptr;
        entry->clipCellCount = 0;
        entry->clipCellsReady = 0;
    }
}

void DYNM_AddClipCell(int16_t x, int16_t z) {
    int16_t (*cell)[2] = g_staticClipCells;
    if ((*cell)[0] == kMapClipCellEnd) {
        (*cell)[0] = x;
        (*cell)[1] = z;
        cell[1][0] = kMapClipCellEnd;
        cell[1][1] = kMapClipCellEnd;
        return;
    }
    while ((*cell)[0] != x || (*cell)[1] != z) {
        if ((*cell)[0] == kMapClipCellEnd) {
            cell[1][0] = (*cell)[0];
            cell[1][1] = (*cell)[1];
            (*cell)[0] = x;
            (*cell)[1] = z;
            return;
        }
        ++cell;
    }
}

void DYNM_BuildClipRecords(Mt5Object *node) {
    do {
        if (node->mesh) {
            g_activeMapMesh = ((MapMeshPrefix *)(node->mesh));
            g_activeClipRecord = g_clipRecords + g_clipRecordCount;
            g_activeClipRecord->position = g_activeMapMesh->centre;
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
            g_activeClipRecord->category = kMapClipCategories[node->flags];
            if (g_mapClipCellX < 0.0f)
                g_mapClipCellX -= 1.0f;
            if (g_mapClipCellZ < 0.0f)
                g_mapClipCellZ -= 1.0f;
            g_mapClipCellCoordinates[0] = ((int16_t)(((int32_t)(g_mapClipCellX))));
            g_mapClipCellCoordinates[1] = ((int16_t)(((int32_t)(g_mapClipCellZ))));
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
                g_mapClipCellCoordinates[0] = kMapClipAlwaysVisible;
                g_mapClipCellCoordinates[1] = kMapClipAlwaysVisible;
                break;
            }
            if (g_activeClipRecord->category == 255) {
                Matrix4x4_Push(nullptr);
                njTranslate(nullptr, node->position.x, node->position.y, node->position.z);
                njRotateZ(nullptr, node->rotation.z);
                njRotateY(nullptr, node->rotation.y);
                njRotateX(nullptr, node->rotation.x);
                njScale(nullptr, node->scale.x, node->scale.y, node->scale.z);
                njGetMatrix(&g_dynamicClipTransform);
                Matrix4x4_Pop(1);
                g_activeClipRecord->position.x = g_dynamicClipTransform.rows[3].x;
                g_activeClipRecord->position.y = g_dynamicClipTransform.rows[3].y;
                g_activeClipRecord->position.z = g_dynamicClipTransform.rows[3].z;
                ++g_dynamicClipRecordCount;
            } else {
                g_activeClipRecord->cellX = g_mapClipCellCoordinates[0];
                g_activeClipRecord->cellZ = g_mapClipCellCoordinates[1];
                DYNM_AddClipCell(g_mapClipCellCoordinates[0], g_mapClipCellCoordinates[1]);
            }
            ++g_clipRecordCount;
        }
        if (node->child)
            DYNM_BuildClipRecords(node->child);
        node = node->sibling;
    } while (node);
}

void DYNM_FinalizeClipCells(int32_t index) {
    int32_t cell;
    int32_t firstIndex;
    DynamicMapClipCell *output;
    const int32_t recordCount = g_clipRecordCount;
    int32_t cellCount = 0;
    while (g_staticClipCells[cellCount][0] != kMapClipCellEnd)
        ++cellCount;
    if (index < 32)
        g_dynamicMapSlots[index].sceneObjectCount = cellCount;
    {
DynamicMapClipCellRun *const runs = ((DynamicMapClipCellRun *)(HLib_AllocHeapMemBlock((cellCount + 1) * 12, MAP_STATIC_CELLS)));
    if (index < 32)
        g_dynamicMapSlots[index].clipCellPointers = runs;
    {
DynamicMapClipRecord **records =
        ((DynamicMapClipRecord **)(HLib_AllocHeapMemBlock((recordCount - g_dynamicClipRecordCount + 1) * 4, MAP_STATIC_RECORDS)));
    if (index < 32)
        g_dynamicMapSlots[index].sceneObjectData = records;
    DYNM_PrioritizeAlwaysVisibleCell(cellCount, g_staticClipCells);
    for (cell = 0; cell < cellCount; ++cell) {
        runs[cell].cellX = g_staticClipCells[cell][0];
        runs[cell].cellZ = g_staticClipCells[cell][1];
        runs[cell].count = 0;
        runs[cell].firstIndex = 0;
    }
    { int32_t cell = 0;
for (; cell < cellCount; ++cell) {
        DynamicMapClipRecord *record;
        int32_t entry;
        DynamicMapClipCellRun *run = &(runs[cell]);
        run->count = 0;
        record = DYNM_GetClipRecords(((int16_t)(index)));
        for (entry = 0; entry < recordCount; ++entry, ++record) {
            if (record->category != 255 && record->cellX == run->cellX && record->cellZ == run->cellZ) {
                ++run->count;
                *records++ = record;
            }
        }
    }
}
    runs[0].firstIndex = 0;
    firstIndex = 0;
    { int32_t cell = 1;
for (; cell < cellCount; ++cell) {
        firstIndex += runs[cell - 1].count;
        runs[cell].firstIndex = firstIndex;
    }
}
    output = g_dynamicMapAuxiliary[index].clipCells;
    {
const DynamicMapClipRecord *record = DYNM_GetClipRecords(((int16_t)(index)));
    { int32_t entry = 0;
for (; entry < recordCount; ++entry, ++record) {
        if (record->category == 255) {
            output->position = record->position;
            output->radius = record->radius * 0.7f;
            ++output;
        }
    }
}

}
}
}
}

void BuildMapPackClipRuntimeTables(Mt5Object *model, int32_t index) {
    g_clipRecordCount = 0;
    DYNM_CountClipRecords(model);
    {
DynamicMapClipRecord *const records = ((DynamicMapClipRecord *)(HLib_AllocHeapMemBlock((g_clipRecordCount + 1) * 32, MAP_CLIP)));
    DYNM_SetClipRecords(records, index);
    g_clipRecordCount = 0;
    g_dynamicClipRecordCount = 0;
    g_category8Count = 0;
    g_category16Count = 0;
    g_category12Count = 0;
    g_category4Count = 0;
    g_clipRecords = DYNM_GetClipRecords(((int16_t)(index)));
    g_staticClipCells[0][0] = kMapClipCellEnd;
    g_staticClipCells[0][1] = kMapClipCellEnd;
    g_activeBlockScale = g_mapBlockScale;
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    DYNM_BuildClipRecords(model);
    Matrix4x4_Pop(1);
    g_dynamicMapAuxiliary[index].clipCells = nullptr;
    g_dynamicMapAuxiliary[index].clipCellsReady = 0;
    if (g_dynamicClipRecordCount) {
        g_dynamicMapAuxiliary[index].clipCellsReady = 1;
        g_dynamicMapAuxiliary[index].clipCells = ((DynamicMapClipCell *)(HLib_AllocHeapMemBlock(g_dynamicClipRecordCount * 16, MAP_DYNAMIC_CELLS)));
        g_dynamicMapAuxiliary[index].clipCellCount = g_dynamicClipRecordCount;
    }
    DYNM_FinalizeClipCells(index);
    g_dynamicMapSlots[index].clipMetrics[0] = g_clipRecordCount - g_dynamicClipRecordCount;
    g_dynamicMapSlots[index].clipMetrics[1] = g_category16Count;
    g_dynamicMapSlots[index].clipMetrics[2] = g_category8Count;
    g_dynamicMapSlots[index].clipMetrics[3] = g_dynamicClipRecordCount;
    g_dynamicMapSlots[index].clipMetrics[4] = g_category12Count;
    g_dynamicMapSlots[index].clipMetrics[5] = g_category4Count;

}
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

void DYNM_CountClipRecords(Mt5Object *node) {
    do {
        if (node->mesh)
            ++g_clipRecordCount;
        if (node->child)
            DYNM_CountClipRecords(node->child);
        node = node->sibling;
    } while (node);
}

void DYNM_PrioritizeAlwaysVisibleCell(int32_t count, int16_t (*cells)[2]) {
    if (cells[0][0] != kMapClipAlwaysVisible) {
        int32_t index;
        for (index = 1; index < count; ++index) {
            if (cells[index][0] == kMapClipAlwaysVisible) {
                cells[index][0] = cells[0][0];
                cells[index][1] = cells[0][1];
                cells[0][0] = kMapClipAlwaysVisible;
                cells[0][1] = kMapClipAlwaysVisible;
                break;
            }
        }
    }
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#endif
