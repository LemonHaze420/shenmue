#include "shenmue_dc.h"
#include "s1/map_info_dc.h"
#include "s1/lighting_dc.h"
#include "s1/model_types_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scrl_dc.h"

#include <stdio.h>

#pragma inline(DYNM_GetMapAsset, DYNM_GetClipRecords, DYNM_GetClipCellPointers, DYNM_GetSceneObjectData, DYNM_GetStaticTransformYaw)

DynamicMapStaticTransform g_dynamicMapStaticTransforms[32] = {0};
int32_t g_alternateMapIds[32] = {0};
uint32_t g_mapAreaOverrideId = 0;

void DYNM_ResetSlot(DynamicMapEntry *slot) {
    slot->renderEnabled = 1;
    slot->clipRuntime = nullptr;
    slot->mapAsset = nullptr;
    slot->sceneObjectCount = 0;
    slot->clipCellPointers = nullptr;
    slot->sceneObjectData = nullptr;
    {
    slot->position.x = 0.0f;
    slot->position.y = 0.0f;
    slot->position.z = 0.0f;
}
    slot->yaw = 0;
    slot->sourceKind = 0;
    slot->staticSceneMode = 1;
    slot->debugDrawFlag = 0;
    slot->occlusionEnabled = 1;
    slot->clipMetrics[0] = 0;
    slot->clipMetrics[1] = 0;
    slot->clipMetrics[2] = 0;
    slot->clipMetrics[3] = 0;
    slot->clipMetrics[5] = 0;
    slot->preparation = nullptr;
}

void DYNM_ResetStaticTransform(DynamicMapStaticTransform *transform) {
    transform->enabled = 1;
    transform->sourceMapSlot = 0x7fff;
    transform->position.x = 0.0f;
    transform->position.y = 0.0f;
    transform->position.z = 0.0f;
    transform->yaw = 0;
    transform->field18 = 1;
}

void DYNM_SetMapModel(int32_t index, PackModel *model) {
    DYNM_SetMapAsset(model, index);
    BuildMapPackClipRuntimeTables(DYNM_GetMapModel(((int16_t)(index))), index);
    g_dynamicMapSlots[index].sourceKind = 0;
    if (model->model) {
        hmdlNormalizeNodeCommandHeaders(((Mt5Object *)(model->model)));
        g_dynamicMapSlots[index].preparation = nullptr;
    }
}

void DYNM_LoadLooseMap(PakChunkHeader *data, int32_t index) {
    if (!DYNM_GetMapModel(((int16_t)(index)))) {
        PackModel *const model = PAKF_ReadStandalone(data);
        DYNM_SetMapModel(index, model);
        g_dynamicMapSlots[index].sourceKind = 1;
        if (model->model) {
            hmdlNormalizeNodeCommandHeaders(((Mt5Object *)(model->model)));
            g_dynamicMapSlots[index].preparation = nullptr;
        }
    }
}

int32_t DYNM_AllocateMapSlot() {
    int32_t index;
    for (index = 0; index < 32; ++index) {
        if (!g_dynamicMapSlots[index].mapAsset)
            return index;
    }
    return -1;
}

int32_t DYNM_FindMapSlot(PackModel *model) {
    int32_t index;
    for (index = 0; index < 32; ++index) {
        if (g_dynamicMapSlots[index].mapAsset == model)
            return index;
    }
    return -1;
}

void DYNM_ReleaseMapSlot(int32_t index) {
    int16_t offset;
    if (index < 32) {
        offset = ((int16_t)(index * sizeof(DynamicMapEntry)));
        if (((DynamicMapEntry *)(((SHEN_BYTE *)(g_dynamicMapSlots)) + offset))->mapAsset) {
            if (((DynamicMapEntry *)(((SHEN_BYTE *)(g_dynamicMapSlots)) + offset))->sourceKind) {
                PackModel *const model = DYNM_GetMapAsset(((int16_t)(index)));
                PAKF_ReleaseCharacterModel(model);
            }
            HLib_FreeTaskDataDefault(((TaskData *)(DYNM_GetClipRecords(((int16_t)(index))))));
            HLib_FreeTaskDataDefault(((TaskData *)(DYNM_GetClipCellPointers(((int16_t)(index))))));
            HLib_FreeTaskDataDefault(((TaskData *)(DYNM_GetSceneObjectData(((int16_t)(index))))));
            {
            DynamicMapEntry *const slot = ((DynamicMapEntry *)(((SHEN_BYTE *)(g_dynamicMapSlots)) + offset));
            HLib_FreeTaskDataDefault(((TaskData *)(slot->preparation)));
            DYNM_ReleaseAuxiliary(index);
            DYNM_ResetSlot(slot);
            }
        }
    }
}

void LoadAlternateMapModels(const char *directory) {
    int32_t index;
    for (index = 0; index < 32; ++index) {
        char filename[64];
        const int32_t map = g_alternateMapIds[index];
        if (map == -1)
            return;

        if (!map)
            sprintf(filename, "MAP.MT5");
        else
            sprintf(filename, "MAP%02d.MT5", map);
        DYNM_LoadLooseMap(((PakChunkHeader *)(ReadFile(directory, filename, SHEN_NAME_VALUE(MAP_MODEL_DATA)))), index);
    }
}

void LoadMapModels(int32_t lastIndex, const char *directory) {
    int32_t index;
    char filename[64];
    DYNM_LoadLooseMap(((PakChunkHeader *)(ReadFile(directory, "MAP.MT5", SHEN_NAME_VALUE(MAP_MODEL_DATA)))), 0);
    if (lastIndex) {
        for (index = 1; index <= lastIndex; ++index) {
            sprintf(filename, "MAP%02d.MT5", index);
            DYNM_LoadLooseMap(((PakChunkHeader *)(ReadFile(directory, filename, SHEN_NAME_VALUE(MAP_MODEL_DATA)))), index);
        }
    }
}

void DYNM_InitializeMapModels(int32_t scene, uint32_t area, int32_t lastIndex, const char *areaOverride, int32_t alternate) {
    int32_t index;
    char directory[64];
    union {
        uint32_t id;
        char name[4];
    } areaName;
    CAME_SetPrimaryLodDistance(140.0f);
    CAME_SetSecondaryLodDistance(140.0f);
    for (index = 0; index < 32; ++index)
        DYNM_ResetSlot(&g_dynamicMapSlots[(int16_t)(index)]);
    for (index = 0; index < 32; ++index)
        DYNM_ResetStaticTransform(&g_dynamicMapStaticTransforms[(int16_t)(index)]);
    DYNM_ResetAuxiliary();
    areaName.id = area;
    if (areaOverride) {
        for (index = 0; index < 4; ++index)
            areaName.name[index] = areaOverride[index];
    }
    sprintf(directory, "scene/%02d/%c%c%c%c", scene, areaName.name[0], areaName.name[1], areaName.name[2], areaName.name[3]);
    if (alternate)
        LoadAlternateMapModels(directory);
    else if (lastIndex >= 0)
        LoadMapModels(lastIndex, directory);
}

Mt5Object *DYNM_GetMapModel(int16_t index) {
    if (!g_dynamicMapSlots[index].mapAsset)
        return nullptr;
    return ((Mt5Object *)(g_dynamicMapSlots[index].mapAsset->model));
}

DynamicMapClipRecord *DYNM_GetClipRecords(int16_t index) {
    return g_dynamicMapSlots[index].clipRuntime;
}

void DYNM_SetClipRecords(DynamicMapClipRecord *records, int32_t index) {
    if (index < 32)
        g_dynamicMapSlots[index].clipRuntime = records;
}

PackModel *DYNM_GetMapAsset(int16_t index) {
    return g_dynamicMapSlots[index].mapAsset;
}

void DYNM_SetMapAsset(PackModel *model, int32_t index) {
    if (index < 32)
        g_dynamicMapSlots[index].mapAsset = model;
}

int32_t DYNM_GetOcclusionEnabled(int16_t index) {
    return g_dynamicMapSlots[index].occlusionEnabled;
}

void DYNM_SetOcclusionEnabled(int32_t value, int32_t index) {
    g_dynamicMapSlots[(int16_t)(index)].occlusionEnabled = value;
}

int32_t DYNM_GetRenderEnabled(int16_t index) {
    return g_dynamicMapSlots[index].renderEnabled;
}

void DYNM_SetRenderEnabled(int32_t value, int32_t index) {
    if (index < 32)
        g_dynamicMapSlots[index].renderEnabled = value;
}

float DYNM_GetMapHeight(int16_t index) {
    return g_dynamicMapSlots[index].position.y;
}

void DYNM_SetMapHeight(float height, int32_t index) {
    if (index < 32)
        g_dynamicMapSlots[index].position.y = height;
}

void DYNM_GetMapPosition(Vector3 *position, int16_t index) {
    position->x = g_dynamicMapSlots[index].position.x;
    position->y = g_dynamicMapSlots[index].position.y;
    position->z = g_dynamicMapSlots[index].position.z;
}

void DYNM_SetMapPosition(const Vector3 *position, int32_t index) {
    if (index >= 32)
        return;
    g_dynamicMapSlots[(int16_t)(index)].position.x = position->x;
    g_dynamicMapSlots[(int16_t)(index)].position.y = position->y;
    g_dynamicMapSlots[(int16_t)(index)].position.z = position->z;
}

void DYNM_SetMapYaw(int32_t yaw, int32_t index) {
    g_dynamicMapSlots[(int16_t)(index)].yaw = yaw;
}

int32_t DYNM_GetMapYaw(int16_t index) {
    return g_dynamicMapSlots[index].yaw;
}

int32_t MAPINFO_ReadMapCount(const int32_t *chunk) {
    int32_t count;
    if (!chunk)
        return 0;
    count = chunk[2];
    if (count >= 32)
        count = 31;
    if (count <= -1)
        count = -1;
    return count;
}

const char *MAPINFO_ReadAreaOverride(const char *chunk) {
    char *name;
    if (!chunk)
        return nullptr;
    chunk += 8;
    name = ((char *)(&g_mapAreaOverrideId));
    name[0] = chunk[0];
    name[1] = chunk[1];
    name[2] = chunk[2];
    name[3] = chunk[3];
    return name;
}

void MAPINFO_ReadBlockSize(const float *chunk) {
    float size;
    if (!chunk)
        size = 50.0f;
    else {
        chunk += 2;
        size = *chunk;
    }
    g_mapBlockScale = 1.0f / size;
}

int32_t MAPINFO_ReadAlternateMaps(const int32_t *chunk) {
    const int32_t *entry;
    int32_t index;
    if (!chunk)
        return 0;
    for (index = 0; index < 32; ++index)
        g_alternateMapIds[index] = -1;
    entry = chunk + 2;
    for (;;) {
        if (((uint32_t)(*entry)) == g_entryPoint) {
            do {
                ++entry;
            } while (*entry != -1);
            ++entry;
            index = 0;
            while (*entry != -1)
                g_alternateMapIds[index++] = *entry++;
            g_alternateMapIds[index] = -1;
            return 1;
        }
        if (*entry == -1)
            break;
        ++entry;
        if (*entry == -1) {
            ++entry;
            while (*entry != -1)
                ++entry;
            ++entry;
        }
    }
    return 0;
}

void MAPINFO_ApplyMapDisable(const int32_t *chunk) {
    if (chunk) {
        const int32_t *entry;
        for (entry = chunk + 2; *entry != -1; ++entry)
            DYNM_SetRenderEnabled(0, *entry);
    }
}

int32_t DYNM_GetSceneObjectCount(int16_t index) {
    return g_dynamicMapSlots[index].sceneObjectCount;
}

void DYNM_SetSceneObjectCount(int32_t count, int32_t index) {
    if (index < 32)
        g_dynamicMapSlots[index].sceneObjectCount = count;
}

DynamicMapClipCellRun *DYNM_GetClipCellPointers(int16_t index) {
    return g_dynamicMapSlots[index].clipCellPointers;
}

void DYNM_SetClipCellPointers(DynamicMapClipCellRun *runs, int32_t index) {
    if (index < 32)
        g_dynamicMapSlots[index].clipCellPointers = runs;
}

DynamicMapClipRecord **DYNM_GetSceneObjectData(int16_t index) {
    return g_dynamicMapSlots[index].sceneObjectData;
}

void DYNM_SetSceneObjectData(DynamicMapClipRecord **records, int32_t index) {
    if (index < 32)
        g_dynamicMapSlots[index].sceneObjectData = records;
}

int32_t DYNM_GetStaticSceneMode(int16_t index) {
    return g_dynamicMapSlots[index].staticSceneMode;
}

void DYNM_SetStaticSceneMode(int32_t value, int32_t index) {
    if (index >= 32)
        return;
    g_dynamicMapSlots[(int16_t)(index)].staticSceneMode = value;
}

int32_t DYNM_GetDebugDrawFlag(int16_t index) {
    return g_dynamicMapSlots[index].debugDrawFlag;
}

void DYNM_SetDebugDrawFlag(int32_t value, int32_t index) {
    if (index >= 32)
        return;
    g_dynamicMapSlots[(int16_t)(index)].debugDrawFlag = value;
}

int32_t DYNM_GetStaticRecordCount(int16_t index) {
    return g_dynamicMapSlots[index].clipMetrics[0];
}

void DYNM_SetStaticRecordCount(int32_t count, int16_t index) {
    g_dynamicMapSlots[index].clipMetrics[0] = count;
}

int32_t DYNM_GetDynamicRecordCount(int16_t index) {
    return g_dynamicMapSlots[index].clipMetrics[3];
}

void DYNM_SetDynamicRecordCount(int32_t count, int16_t index) {
    g_dynamicMapSlots[index].clipMetrics[3] = count;
}

int32_t DYNM_GetCategory16Count(int16_t index) {
    return g_dynamicMapSlots[index].clipMetrics[1];
}

void DYNM_SetCategory16Count(int32_t count, int16_t index) {
    g_dynamicMapSlots[index].clipMetrics[1] = count;
}

int32_t DYNM_GetCategory8Count(int16_t index) {
    return g_dynamicMapSlots[index].clipMetrics[2];
}

void DYNM_SetCategory8Count(int32_t count, int16_t index) {
    g_dynamicMapSlots[index].clipMetrics[2] = count;
}

int32_t DYNM_GetCategory12Count(int16_t index) {
    return g_dynamicMapSlots[index].clipMetrics[4];
}

void DYNM_SetCategory12Count(int32_t count, int16_t index) {
    g_dynamicMapSlots[index].clipMetrics[4] = count;
}

int32_t DYNM_GetCategory4Count(int16_t index) {
    return g_dynamicMapSlots[index].clipMetrics[5];
}

void DYNM_SetCategory4Count(int32_t count, int16_t index) {
    g_dynamicMapSlots[index].clipMetrics[5] = count;
}

int32_t DYNM_GetStaticTransformRetainedControl(int16_t index) {
    return g_dynamicMapStaticTransforms[index].field18;
}

void DYNM_SetStaticTransformRetainedControl(int32_t value, int32_t index) {
    if (index < 32)
        g_dynamicMapStaticTransforms[index].field18 = value;
}

int32_t DYNM_GetStaticTransformEnabled(int16_t index) {
    return g_dynamicMapStaticTransforms[index].enabled;
}

void DYNM_SetStaticTransformEnabled(int32_t enabled, int32_t index) {
    if (index >= 32)
        return;
    g_dynamicMapStaticTransforms[(int16_t)(index)].enabled = enabled;
}

void DYNM_GetStaticTransformPosition(Vector3 *position, int16_t index) {
    position->x = g_dynamicMapStaticTransforms[index].position.x;
    position->y = g_dynamicMapStaticTransforms[index].position.y;
    position->z = g_dynamicMapStaticTransforms[index].position.z;
}

void DYNM_SetStaticTransformPosition(const Vector3 *position, int32_t index) {
    if (index >= 32)
        return;
    g_dynamicMapStaticTransforms[(int16_t)(index)].position.x = position->x;
    g_dynamicMapStaticTransforms[(int16_t)(index)].position.y = position->y;
    g_dynamicMapStaticTransforms[(int16_t)(index)].position.z = position->z;
}

void DYNM_SetStaticTransformYaw(int32_t yaw, int32_t index) {
    g_dynamicMapStaticTransforms[(int16_t)(index)].yaw = yaw;
}

int32_t DYNM_GetStaticTransformYaw(int16_t index) {
    return g_dynamicMapStaticTransforms[index].yaw;
}

int32_t DYNM_GetStaticTransformSource(int16_t index) {
    return g_dynamicMapStaticTransforms[index].sourceMapSlot;
}

void DYNM_SetStaticTransformSource(int32_t source, int32_t index) {
    if (source <= -1 || !DYNM_GetMapModel(((int16_t)(source))))
        source = 0x7fff;
    g_dynamicMapStaticTransforms[(int16_t)(index)].sourceMapSlot = source;
}

void DYNM_SetMapBlockSize(float size) {
    g_mapBlockScale = 1.0f / size;
}

float DYNM_GetMapBlockScale() {
    return g_mapBlockScale;
}

void ReadMAPR(const char *directory, const char *filename, int32_t index) {
    if (!DYNM_GetMapModel(((int16_t)(index))))
        DYNM_LoadLooseMap(((PakChunkHeader *)(ReadFile(directory, filename, SHEN_NAME4('M', 'A', 'P', 'R')))), index);
    (void)index;
}

void DYNM_PrepareMapLighting(int32_t index) {
    Mt5Object *node;
    DynamicMapEntry *slot;
    int32_t yaw;
    Vector3 position;
    if (index >= 32)
        return;
    node = DYNM_GetMapModel(((int16_t)(index)));
    if (!node)
        return;
    slot = &g_dynamicMapSlots[(int16_t)(index)];
    if (!slot->preparation)
        slot->preparation = MT5_AllocatePreparation(node);
    DYNM_GetStaticTransformPosition(&position, ((int16_t)(index)));
    yaw = DYNM_GetStaticTransformYaw(((int16_t)(index)));
    Matrix4x4_Push(nullptr);
    TranslateVector(&position);
    Matrix4x4_RotateAroundY_Wrapper(yaw);
    MT5_PrelightModel(node);
    Matrix4x4_Pop(1);
}

void DYNM_PrepareAllMapLighting() {
    int32_t index;
    for (index = 0; index < 32; ++index)
        DYNM_PrepareMapLighting(index);
}

void DYNM_ClearMapPreparation(int32_t index) {
    Mt5Object *node;
    if (index >= 32)
        return;
    node = DYNM_GetMapModel(((int16_t)(index)));
    if (!node)
        return;
    MT5_ClearPreparation(node);
    HLib_FreeTaskDataDefault(((TaskData *)(g_dynamicMapSlots[(int16_t)(index)].preparation)));
    g_dynamicMapSlots[(int16_t)(index)].preparation = nullptr;
}

void DYNM_ClearAllMapPreparation() {
    int32_t index;
    for (index = 0; index < 32; ++index)
        DYNM_ClearMapPreparation(index);
}

void MT5_RelocatePreparation(Mt5Object *node, int32_t delta) {
    if (node->attachment)
        node->attachment = ((SHEN_BYTE *)(node->attachment)) + delta;
    if (node->child)
        MT5_RelocatePreparation(node->child, delta);
    if (node->sibling)
        MT5_RelocatePreparation(node->sibling, delta);
}

void DYNM_RelocateMapPreparation(void *previous, void *current) {
    int32_t index;
    const int32_t delta = ((SHEN_BYTE *)(current)) - ((SHEN_BYTE *)(previous));
    for (index = 0; index < 32; ++index) {
        if (((DynamicMapEntry *)(((SHEN_BYTE *)(g_dynamicMapSlots)) + ((int16_t)(((uint32_t)(index)) * sizeof(DynamicMapEntry)))))->preparation == previous) {
            Mt5Object *node;
            ((DynamicMapEntry *)(((SHEN_BYTE *)(g_dynamicMapSlots)) + ((int16_t)(((uint32_t)(index)) * sizeof(DynamicMapEntry)))))->preparation = current;
            node = DYNM_GetMapModel(((int16_t)(index)));
            if (node)
                MT5_RelocatePreparation(node, delta);
        }
    }
}

void PACK_EnsureMapPreparationStorage(int16_t index) {
    Mt5Object *const node = DYNM_GetMapModel(index);
    if (node && !g_dynamicMapSlots[index].preparation)
        g_dynamicMapSlots[index].preparation = MT5_AllocatePreparation(node);
}

void PACK_EnsureAllMapPreparationStorage() {
    int32_t index;
    for (index = 0; index < 32; ++index)
        PACK_EnsureMapPreparationStorage(((int16_t)(index)));
}

void DYNM_ClearAllocatedMapPreparation(int32_t index) {
    Mt5Object *const node = DYNM_GetMapModel(((int16_t)(index)));
    if (node && g_dynamicMapSlots[(int16_t)(index)].preparation)
        DYNM_ClearMapPreparation(index);
}

void DYNM_ClearAllAllocatedMapPreparation() {
    int32_t index;
    for (index = 0; index < 32; ++index)
        DYNM_ClearAllocatedMapPreparation(index);
}

void MAPINFO_ApplyPreparation(const int32_t *chunk) {
    const int32_t *entry;
    if (!chunk)
        return;
    for (entry = chunk + 2; *entry != -1; ++entry) {
        if (*entry == -2) {
            int32_t index;
            for (index = 0; index < 32; ++index)
                PACK_EnsureMapPreparationStorage(((int16_t)(index)));
        } else {
            PACK_EnsureMapPreparationStorage(((int16_t)(*entry)));
        }
    }
}

#endif
