#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/map_info_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/collision_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/scrl_dc.h"
#if SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "s1/hlib_dc.h"
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#include "platform/dc/sdk_dc.h"
#endif
#endif
#include <stdio.h>

#if !MATCHING
PackSlot *PACK_QueueLoosePackage(const char *directory, const char *name);
#endif

#if SHENMUE_IS_S1

#pragma inline(DYNM_GetMapAsset, DYNM_GetClipRecords, DYNM_GetClipCellPointers, DYNM_GetSceneObjectData)
#pragma inline(DYNM_GetRenderEnabled, DYNM_GetOcclusionEnabled, DYNM_SetOcclusionEnabled, DYNM_GetStaticTransformYaw)

void DYNM_ResetLodSnapshot() {
    g_dynamicMapLodSnapshot.renderEnabledMask = 0xffffffffU;
    g_dynamicMapLodSnapshot.occlusionEnabledMask = 0xffffffffU;
    g_dynamicMapLodSnapshot.clipCellsReadyMask = 0xffffffffU;
    g_dynamicMapLodSnapshot.primaryDistance = 140.0f;
    g_dynamicMapLodSnapshot.secondaryDistance = 140.0f;
    g_dynamicMapLodSnapshot.tertiaryDistance = 48.0f;
}

void DYNM_TransferLodDistances(bool apply) {
    if (apply) {
        CAME_SetPrimaryLodDistance(g_dynamicMapLodSnapshot.primaryDistance);
        CAME_SetSecondaryLodDistance(g_dynamicMapLodSnapshot.secondaryDistance);
        CAME_SetTertiaryLodDistance(g_dynamicMapLodSnapshot.tertiaryDistance);
    } else {
        g_dynamicMapLodSnapshot.primaryDistance = CAME_GetPrimaryLodDistance();
        g_dynamicMapLodSnapshot.secondaryDistance = CAME_GetSecondaryLodDistance();
        g_dynamicMapLodSnapshot.tertiaryDistance = CAME_GetTertiaryLodDistance();
    }
}

void DYNM_TransferRenderEnabledMask(bool apply) {
    uint32_t i;
    if (apply) {
        uint32_t mask = g_dynamicMapLodSnapshot.renderEnabledMask;
        for (i = 0; i < 32; ++i) {
            uint32_t enabled;
            if (mask & 1)
                enabled = 1;
            else
                enabled = 0;
            DYNM_SetRenderEnabled(enabled, i);
            mask >>= 1U;
        }
    } else {
        uint32_t mask = 0;
        for (i = 0; i < 32; ++i) {
            if (DYNM_GetRenderEnabled(i))
                mask |= 1 << i;
        }
        g_dynamicMapLodSnapshot.renderEnabledMask = mask;
    }
}

void DYNM_TransferClipCellsReadyMask(bool apply) {
    uint32_t i;
    if (apply) {
        uint32_t mask = g_dynamicMapLodSnapshot.clipCellsReadyMask;
        for (i = 0; i < 32; ++i) {
            uint32_t enabled;
            if (mask & 1)
                enabled = 1;
            else
                enabled = 0;
            DYNM_SetClipCellsReady(enabled, i);
            mask >>= 1U;
        }
    } else {
        uint32_t mask = 0;
        for (i = 0; i < 32; ++i) {
            if (DYNM_GetClipCellsReady(i))
                mask |= 1 << i;
        }
        g_dynamicMapLodSnapshot.clipCellsReadyMask = mask;
    }
}

void DYNM_TransferOcclusionEnabledMask(bool apply) {
    uint32_t i;
    if (apply) {
        uint32_t mask = g_dynamicMapLodSnapshot.occlusionEnabledMask;
        for (i = 0; i < 32; ++i) {
            int32_t enabled;
            if (mask & 1)
                enabled = 1;
            else
                enabled = 0;
            DYNM_SetOcclusionEnabled(enabled, i);
            mask >>= 1U;
        }
    } else {
        uint32_t mask = 0;
        for (i = 0; i < 32; ++i) {
            if (DYNM_GetOcclusionEnabled(i))
                mask |= 1 << i;
        }
        g_dynamicMapLodSnapshot.occlusionEnabledMask = mask;
    }
}

void CAME_ExecuteLodSnapshotCommand(int32_t command) {
    switch (command) {
    case 4:
        DYNM_TransferLodDistances(false);
        break;
    case 5:
        DYNM_TransferLodDistances(true);
        break;
    case 2:
        DYNM_TransferRenderEnabledMask(false);
        DYNM_TransferClipCellsReadyMask(false);
        DYNM_TransferOcclusionEnabledMask(false);
        break;
    case 3:
        DYNM_TransferRenderEnabledMask(true);
        DYNM_TransferClipCellsReadyMask(true);
        DYNM_TransferOcclusionEnabledMask(true);
        break;
    }
}

void DYNM_ResetSlot(DynamicMapEntry *slot) {
    slot->renderEnabled = 1;
    slot->clipRuntime = nullptr;
    slot->mapAsset = nullptr;
    slot->sceneObjectCount = 0;
    slot->clipCellPointers = nullptr;
    slot->sceneObjectData = nullptr;
    slot->position.x = 0.0f;
    slot->position.y = 0.0f;
    slot->position.z = 0.0f;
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
    slot->lightingOverride01 = 1.0f;
    slot->drawState = 0;
    slot->preparation = nullptr;
}

void DYNM_ResetStaticTransform(DynamicMapStaticTransform *transform) {
    transform->enabled = 1;
    transform->sourceMapSlot = 0x7fff;
    transform->position.x = 0.0f;
    transform->position.y = 0.0f;
    transform->position.z = 0.0f;
    transform->yaw = 0;
    transform->retainedControl = 1;
}

void DYNM_BindMapModel(int32_t index, PackModel *model) {
    if (DYNM_GetMapModel(((int16_t)(index))))
        return;
    DYNM_SetMapAsset(model, index);
    BuildMapPackClipRuntimeTables(DYNM_GetMapModel(((int16_t)(index))), index);
    if (model->model) {
        hmdlNormalizeNodeCommandHeaders(((Mt5Object *)(model->model)));
        if (!g_dynamicMapSlots[(int16_t)(index)].preparation)
            g_dynamicMapSlots[(int16_t)(index)].preparation = hmdlAllocateAttachmentTables(model->model);
        ((Mt5Object *)(model->model))->position.x = 0.0f;
        ((Mt5Object *)(model->model))->position.y = 0.0f;
        ((Mt5Object *)(model->model))->position.z = 0.0f;
        ((Mt5Object *)(model->model))->rotation.x = 0;
        ((Mt5Object *)(model->model))->rotation.y = 0;
        ((Mt5Object *)(model->model))->rotation.z = 0;
        ((Mt5Object *)(model->model))->scale.x = 1.0f;
        ((Mt5Object *)(model->model))->scale.y = 1.0f;
        ((Mt5Object *)(model->model))->scale.z = 1.0f;
    }
    g_dynamicMapSlots[(int16_t)(index)].preparationReady = 0;
}

void DYNM_SetMapModel(int32_t index, PackModel *model) {
    DYNM_BindMapModel(index, model);
    g_dynamicMapSlots[index].sourceKind = 0;
}

#endif

void DYNM_LoadLooseMap(PakChunkHeader *data, int32_t index) {
#if SHENMUE_IS_S1
    PackModel *const model = PAKF_ReadStandalone(data);
    DYNM_BindMapModel(index, model);
    g_dynamicMapSlots[index].sourceKind = 1;
#else
    if (!DYNM_GetMapModel(((int16_t)(index)))) {
        PackModel *const model = PAKF_ReadStandalone(data);
    DYNM_SetMapModel(index, model);
        {
        DynamicMapEntry *slot = &(g_dynamicMapSlots[((int16_t)(index))]);
        slot->sourceKind = 1;
        if (model->model) {
            hmdlNormalizeNodeCommandHeaders(((Mt5Object *)(model->model)));
            slot->preparation = nullptr;
        }
    }
}
#endif
}

#if SHENMUE_IS_S1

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
            HLib_FreeTaskDataDefault(((TaskData *)(((DynamicMapEntry *)(((SHEN_BYTE *)(g_dynamicMapSlots)) + offset))->preparation)));
            DYNM_ReleaseAuxiliary(index);
            DYNM_ResetSlot(((DynamicMapEntry *)(((SHEN_BYTE *)(g_dynamicMapSlots)) + offset)));
        }
    }
}

#endif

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

#if SHENMUE_IS_S1

void LoadPackedMapModels(int32_t lastIndex, const char *directory) {
    int32_t index;
    char filename[64];
    if (!lastIndex)
        lastIndex = 1;
    for (index = 0; index < lastIndex; ++index) {
        sprintf(filename, "MPK%02d", index);
        PACK_QueueLoosePackage(directory, filename);
        PACK_Drain();
    }
}

void DYNM_LoadMapScene(int32_t scene, uint32_t area, void *mapInfo) {
    int32_t index;
    int32_t alternate;
    int32_t packed;
    char directory[64];
    union {
        uint32_t id;
        char name[4];
    } areaName;
    const int32_t lastIndex = MAPINFO_ReadMapCount(((const int32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_MAPR, mapInfo))));
    const char *const overrideName = MAPINFO_ReadAreaOverride(((const char *)(MAPINFO_FindNativeChunk(&MAPINFO_MAPP, mapInfo))));
    alternate = MAPINFO_ReadAlternateMaps(((const int32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_MAPE, mapInfo))));
    packed = MAPINFO_ReadMapType(((const int32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_MAPT, mapInfo))));
    CAME_SetPrimaryLodDistance(140.0f);
    CAME_SetSecondaryLodDistance(140.0f);
    CAME_SetTertiaryLodDistance(48.0f);
    DYNM_ResetLodSnapshot();
    for (index = 0; index < 32; ++index)
        DYNM_ResetSlot(&g_dynamicMapSlots[(int16_t)(index)]);
    for (index = 0; index < 32; ++index)
        DYNM_ResetStaticTransform(&g_dynamicMapStaticTransforms[(int16_t)(index)]);
    DYNM_InitializeAuxiliary();
    areaName.id = area;
    if (overrideName) {
        for (index = 0; index < 4; ++index)
            areaName.name[index] = overrideName[index];
    }
    sprintf(directory, "scene/%02d/%c%c%c%c", scene, areaName.name[0], areaName.name[1], areaName.name[2], areaName.name[3]);
    if (alternate) {
        LoadAlternateMapModels(directory);
        return;
    }
    if (lastIndex < 0)
        return;
    if (packed)
        LoadPackedMapModels(lastIndex, directory);
    else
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
    if (index >= 32)
        return;
    g_dynamicMapSlots[index].clipRuntime = records;
}

PackModel *DYNM_GetMapAsset(int16_t index) {
    return g_dynamicMapSlots[index].mapAsset;
}

void DYNM_SetMapAsset(PackModel *model, int32_t index) {
    if (index >= 32)
        return;
    g_dynamicMapSlots[index].mapAsset = model;
}

int32_t DYNM_GetOcclusionEnabled(int16_t index) {
    return g_dynamicMapSlots[index].occlusionEnabled;
}

void DYNM_SetOcclusionEnabled(int32_t enabled, int16_t index) {
    g_dynamicMapSlots[index].occlusionEnabled = enabled;
}

int32_t DYNM_GetRenderEnabled(int16_t index) {
    return g_dynamicMapSlots[index].renderEnabled;
}

void DYNM_SetRenderEnabled(int32_t enabled, int32_t index) {
    if (index >= 32)
        return;
    g_dynamicMapSlots[index].renderEnabled = enabled;
}

float DYNM_GetMapHeight(int16_t index) {
    return g_dynamicMapSlots[index].position.y;
}

void DYNM_SetMapHeight(float height, int32_t index) {
    if (index >= 32)
        return;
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

void DYNM_SetMapYaw(int32_t yaw, int16_t index) {
    g_dynamicMapSlots[index].yaw = yaw;
}

int32_t DYNM_GetMapYaw(int16_t index) {
    return (&g_dynamicMapSlots[index])->yaw;
}

float DYNM_GetSceneScale(int16_t index) {
    return g_dynamicMapSlots[index].lightingOverride01;
}

void DYNM_SetSceneScale(float value, int16_t index) {
    if (value > 1.0f)
        value = 1.0f;
    if (__builtin_fabsf(value) < 1.1920929e-07f)
        value = 0.0f;
    g_dynamicMapSlots[index].lightingOverride01 = value;
}

int32_t DYNM_GetRenderParameter(int16_t index) {
    return g_dynamicMapSlots[index].drawState;
}

void DYNM_SetRenderParameter(int32_t value, int16_t index) {
    g_dynamicMapSlots[index].drawState = value;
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
    char *result;
    if (!chunk)
        return nullptr;
    chunk += 8;
    name = (char *)&g_mapAreaOverrideId;
    result = (char *)&g_mapAreaOverrideId;
    result[0] = chunk[0];
    name[1] = chunk[1];
    name[2] = chunk[2];
    name[3] = chunk[3];
    return result;
}

void DYNM_LoadMapBlockSize(SHEN_CONST MapInfoSubchunk *chunk) {
    float size;
    if (!chunk)
        size = 45.0f;
    else {
        const float *data = ((const float *)(chunk));
        data += 2;
        size = *data;
    }
    g_configuredMapBlockScale = 1.0f / size;
}

int32_t MAPINFO_ReadAlternateMaps(const int32_t *chunk) {
    const int32_t *entry;
    int32_t index;
    int32_t *output;
    if (!chunk)
        return 0;
    output = g_alternateMapIds;
    index = 0;
    do {
        output[index] = -1;
        ++index;
    } while (index < 32);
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

#endif

void MAPINFO_ApplyMapDisable(const int32_t *chunk) {
    if (chunk) {
        const int32_t *entry;
        for (entry = chunk + 2; *entry != -1; ++entry)
            DYNM_SetRenderEnabled(0, *entry);
    }
}

#if SHENMUE_IS_S1

int32_t MAPINFO_ReadMapType(const int32_t *chunk) {
    if (!chunk)
        return 0;
    return chunk[2];
}

int32_t DYNM_GetSceneObjectCount(int16_t index) {
    return g_dynamicMapSlots[index].sceneObjectCount;
}

void DYNM_SetSceneObjectCount(int32_t count, int32_t index) {
    if (index >= 32)
        return;
    g_dynamicMapSlots[index].sceneObjectCount = count;
}

DynamicMapClipCellRun *DYNM_GetClipCellPointers(int16_t index) {
    return g_dynamicMapSlots[index].clipCellPointers;
}

void DYNM_SetClipCellPointers(DynamicMapClipCellRun *runs, int32_t index) {
    if (index >= 32)
        return;
    g_dynamicMapSlots[index].clipCellPointers = runs;
}

DynamicMapClipRecord **DYNM_GetSceneObjectData(int16_t index) {
    return g_dynamicMapSlots[index].sceneObjectData;
}

void DYNM_SetSceneObjectData(DynamicMapClipRecord **records, int32_t index) {
    if (index >= 32)
        return;
    g_dynamicMapSlots[index].sceneObjectData = records;
}

int32_t DYNM_GetStaticSceneMode(int16_t index) {
    return g_dynamicMapSlots[index].staticSceneMode;
}

void DYNM_SetStaticSceneMode(int32_t enabled, int32_t index) {
    if (index >= 32)
        return;
    g_dynamicMapSlots[index].staticSceneMode = enabled;
}

int32_t DYNM_GetDebugDrawFlag(int16_t index) {
    return g_dynamicMapSlots[index].debugDrawFlag;
}

void DYNM_SetDebugDrawFlag(int32_t enabled, int32_t index) {
    if (index >= 32)
        return;
    g_dynamicMapSlots[index].debugDrawFlag = enabled;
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
    return g_dynamicMapStaticTransforms[index].retainedControl;
}

void DYNM_SetStaticTransformRetainedControl(int32_t value, int32_t index) {
    if (index < 32)
        g_dynamicMapStaticTransforms[index].retainedControl = value;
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

void DYNM_SetStaticTransformYaw(int32_t yaw, int16_t index) {
    g_dynamicMapStaticTransforms[index].yaw = yaw;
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
    g_configuredMapBlockScale = 1.0f / size;
}

float DYNM_GetMapBlockScale() {
    return g_configuredMapBlockScale;
}

#endif

void ReadMAPR(const char *directory, const char *filename, int32_t index) {
    if (!DYNM_GetMapModel(((int16_t)(index))))
        DYNM_LoadLooseMap(((PakChunkHeader *)(ReadFile(directory, filename, SHEN_NAME4('M', 'A', 'P', 'R')))), index);
    (void)index;
}

#if SHENMUE_IS_S1

void DYNM_PrepareMapLighting(int32_t index) {
    MapSpotLightRenderRecord lights[kMapSpotLightCapacity];
    Vector3 position;
    int32_t yaw;
    Mt5Object *root;
    int32_t count;
    if (index < 0 || index >= 32)
        return;
    count = BuildActiveSpotLightRenderParams_MapSpotLightRenderRecord(lights);
    if (!count)
        return;
    TransformPrelightLights(lights, count);
    root = DYNM_GetMapModel(((int16_t)(index)));
    if (!root)
        return;
    if (!g_dynamicMapSlots[(int16_t)(index)].preparation)
        g_dynamicMapSlots[(int16_t)(index)].preparation = hmdlAllocateAttachmentTables(root);
    DYNM_GetStaticTransformPosition(&position, ((int16_t)(index)));
    yaw = DYNM_GetStaticTransformYaw(index);
    Matrix4x4_Push(nullptr);
    TranslateVector(&position);
    Matrix4x4_RotateAroundY_Wrapper(yaw);
    hmdlPrelightSpotLights(root, lights, count);
    Matrix4x4_Pop(1);
    g_dynamicMapSlots[(int16_t)(index)].preparationReady = 1;
}

void DYNM_PrepareAllMapLighting() {
    int32_t index;
    MapSpotLightRenderRecord lights[kMapSpotLightCapacity];
    const int32_t count = BuildActiveSpotLightRenderParams_MapSpotLightRenderRecord(lights);
    if (!count)
        return;
    TransformPrelightLights(lights, count);
    for (index = 0; index < 32; ++index) {
        Vector3 position;
        int32_t yaw;
        Mt5Object *const root = DYNM_GetMapModel(index);
        if (!root)
            continue;
        if (!g_dynamicMapSlots[(int16_t)(index)].preparation)
            g_dynamicMapSlots[(int16_t)(index)].preparation = hmdlAllocateAttachmentTables(root);
        DYNM_GetStaticTransformPosition(&position, index);
        yaw = DYNM_GetStaticTransformYaw(index);
        Matrix4x4_Push(nullptr);
        TranslateVector(&position);
        Matrix4x4_RotateAroundY_Wrapper(yaw);
        hmdlPrelightSpotLights(root, lights, count);
        Matrix4x4_Pop(1);
        g_dynamicMapSlots[(int16_t)(index)].preparationReady = 1;
    }
}

void DYNM_ClearMapPreparation(int32_t index) {
    Mt5Object *root;
    if (index >= 32)
        return;
    root = DYNM_GetMapModel(((int16_t)(index)));
    if (!root)
        return;
    hmdlClearPrelitNodeFlags(root);
    g_dynamicMapSlots[index].preparationReady = 0;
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

void DYNM_EnsureMapPreparationStorage(int16_t index) {
    Mt5Object *const root = DYNM_GetMapModel(index);
    if (root && !g_dynamicMapSlots[index].preparation)
        g_dynamicMapSlots[index].preparation = hmdlAllocateAttachmentTables(root);
}

void DYNM_EnsureAllMapPreparationStorage() {
    int32_t index;
    for (index = 0; index < 32; ++index)
        DYNM_EnsureMapPreparationStorage(((int16_t)(index)));
}

void DYNM_ClearAllocatedMapPreparation(int32_t index) {
    Mt5Object *const model = DYNM_GetMapModel(((int16_t)(index)));
    if (model && g_dynamicMapSlots[(int16_t)(index)].preparation)
        DYNM_ClearMapPreparation(index);
}

void DYNM_ClearAllAllocatedMapPreparation() {
    int32_t index;
    for (index = 0; index < 32; ++index)
        DYNM_ClearAllocatedMapPreparation(index);
}

int32_t DYNM_GetPreparationReady(int32_t index) {
    if (index >= 0 && index < 32)
        return g_dynamicMapSlots[(int16_t)(index)].preparationReady;
    return 0;
}

#endif

void MAPINFO_ApplyPreparation(const int32_t *chunk) {
    const int32_t *entry;
    if (!chunk)
        return;
    for (entry = chunk + 2; *entry != -1; ++entry) {
        if (*entry == -2) {
            int32_t index;
            for (index = 0; index < 32; ++index)
#if SHENMUE_IS_S1
                DYNM_EnsureMapPreparationStorage(((int16_t)(index)));
#else
                PACK_EnsureMapPreparationStorage(((int16_t)(index)));
#endif
        } else {
#if SHENMUE_IS_S1
            DYNM_EnsureMapPreparationStorage(((int16_t)(*entry)));
#else
            PACK_EnsureMapPreparationStorage(((int16_t)(*entry)));
#endif
        }
    }
}

#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
void MAPINFO_InitializeSceneParameters(int32_t scene, uint32_t area, void *mapInfo) {
    DYNM_LoadMapBlockSize(((MapInfoSubchunk *)(MAPINFO_FindNativeChunk(&MAPINFO_BLKS, mapInfo))));
    DYNM_LoadMapScene(scene, area, mapInfo);
    MAPINFO_ApplyMapDisable(((const int32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_MAPD, mapInfo))));
    MAPINFO_ApplyPreparation(((const int32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_PRER, mapInfo))));
    ReadSCRL(mapInfo);
    LoadSPR_0(MAPINFO_FindNativeChunk(&MAPINFO_SCLM, mapInfo));
}
#elif SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void NullTaskCallback(TaskData *taskData) {
    (void)taskData;
}

void HLib_SetCurrentTaskToNULL(TaskData *taskData) {
    (void)taskData;
    njSetBackColor(0xff00af00, 0xffaf0000, 0xff0000af);
    HLib_SetCurrentTaskMainCallback(NullTaskCallback);
}

#endif

#endif
