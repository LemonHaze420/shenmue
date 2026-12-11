#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/face_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/pack_retail_dc.h"
#include "s1/startup_assets_dc.h"
#endif
#include <string.h>
#include <strings.h>

Mt5Object *FACE_FindModelNode(Mt5Object *node, int32_t kind) {
    Mt5Object *found;
    if (node->kind == (int16_t)kind)
        return node;
    if (node->child) {
        found = FACE_FindModelNode(node->child, kind);
        if (found->kind == (int16_t)kind)
            return found;
    }
    if (node->sibling) {
        found = FACE_FindModelNode(node->sibling, kind);
        if (found->kind == (int16_t)kind)
            return found;
    }
    return node;
}

#if SHENMUE_IS_S1
typedef struct FaceEyeBlock {
    SHEN_BYTE retained00[28];
    Mt5Object *leftEye;
    Mt5Object *rightEye;
    SHEN_BYTE retained24[28];
    int32_t leftEyeTargetYaw;
    int32_t leftEyeTargetRoll;
    SHEN_BYTE retained48[4];
    int32_t rightEyeTargetYaw;
    int32_t rightEyeTargetRoll;
    SHEN_BYTE retained54[24];
    int32_t pitchMaximum;
    int32_t pitchMinimum;
    int32_t leftYawMaximum;
    int32_t leftYawMinimum;
    int32_t rightYawMaximum;
    int32_t rightYawMinimum;
} FaceEyeBlock;

typedef struct FaceGeometryBlock {
    FtblChannelRigRecord *channelRigs;
    FtblBlendHeader *blendHeader;
    int32_t vertexCount;
    SHEN_BYTE retained0c[4];
    uint32_t geometryState;
    SHEN_BYTE retained14[4];
    uint8_t *eyeVertexFlags;
    FaceVertexRecord *vertices;
    Vector3 *targets;
    Vector3 *deltas;
} FaceGeometryBlock;

uint8_t facemot(FaceWork *face) {
    uint8_t index;
    PackSlot *pack;
    const char *name;
    SHEN_BYTE *table;
    if (PACK_IsCacheEnabled())
        pack = PACK_GetReadyPack();
    else
        pack = nullptr;
    name = face->faceName;
    index = 8;
    if (!name)
        return index;
    index = FACE_FindCacheSlotByModelName(name);
    if (index >= 8)
        return index;
    if (!g_faceModelCache[index].state) {
        Mt5Object *head;
        const BuiltInModel *mesh;
        const FaceVertexRecord *vertices;
        FaceVertexRecord *copies;
        Vector3 *rest;
        Vector3 *targets;
        int32_t vertex;
        const FtblPrologue *header;
        FACE_AcquireModelCache(g_faceDirectory, name, index);
        FACE_SetCacheModelName(name, 0, index);
        if (!strcmp(face->faceTableName, kDefaultFaceTable)) {
            table = ((SHEN_BYTE *)(g_YKBE));
        } else {
            uint32_t bytes;
            if (pack) {
                bytes = PACK_FindFileSize(pack, face->faceTableName, SHEN_NAME_VALUE(PACK_FILE_BIN));
                table = ((SHEN_BYTE *)(LoadFileIntoHeapMem(pack, face->faceTableName, SHEN_NAME_VALUE(PACK_FILE_BIN))));
            }
            if (!pack || !bytes || !table) {
                uint32_t size = ((uint32_t)(shenOpenFile(g_faceDirectory, face->faceTableName)));
                table = ((SHEN_BYTE *)(HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(FACE_ENVIRONMENT))));
                HLib_EnableTokenCheck(table);
                shenLoadFile(g_faceDirectory, face->faceTableName, table, ((int32_t)(size)));
            }
        }
        g_faceTableFiles[index] = table;
        header = ((const FtblPrologue *)(table));
        if (header->channelBlock & 0xffff0000U)
            g_faceTableBindings[index][0] = header->channelBlock;
        else
            g_faceTableBindings[index][0] = ((uint32_t)(table + header->channelBlock));
        if (header->blendHeader & 0xffff0000U) {
            uint32_t *binding = g_faceTableBindings[index];
            binding[1] = header->blendHeader;
            binding[2] = ((const uint32_t *)(header->blendHeader))[0];
            binding[3] = ((const uint32_t *)(header->blendHeader))[1];
            binding[4] = ((const uint32_t *)(header->blendHeader))[2];
        } else {
            uint32_t *binding = g_faceTableBindings[index];
            binding[1] = ((uint32_t)(table + header->blendHeader));
            binding[2] = ((uint32_t)(table + ((const uint32_t *)(binding[1]))[0]));
            binding[3] = ((uint32_t)(table + ((const uint32_t *)(binding[1]))[1]));
            binding[4] = ((uint32_t)(table + ((const uint32_t *)(binding[1]))[2]));
        }
        head = FACE_FindModelNode(((Mt5Object *)(g_faceModelCache[index].modelRoot)), 3);
        mesh = ((const BuiltInModel *)(head->mesh));
        vertices = ((const FaceVertexRecord *)(mesh->vertices));
        copies = g_faceVertexCopies[index];
        rest = g_faceRestPositions[index];
        targets = g_faceTargetPositions[index];
        for (vertex = 0; vertex < mesh->vertexCount; ++vertex) {
            copies[vertex].position.x = vertices[vertex].position.x;
            copies[vertex].position.y = vertices[vertex].position.y;
            copies[vertex].position.z = vertices[vertex].position.z;
            copies[vertex].normal.x = vertices[vertex].normal.x;
            copies[vertex].normal.y = vertices[vertex].normal.y;
            copies[vertex].normal.z = vertices[vertex].normal.z;
            rest[vertex].x = vertices[vertex].position.x;
            rest[vertex].y = vertices[vertex].position.y;
            rest[vertex].z = vertices[vertex].position.z;
            targets[vertex].x = vertices[vertex].position.x;
            targets[vertex].y = vertices[vertex].position.y;
            targets[vertex].z = vertices[vertex].position.z;
        }
    } else {
        g_faceModelCache[index].state = 1;
    }
    if (g_faceModelCache[index].state) {
        FaceModelCacheSlot *slot;
        Mt5Object *head;
        const BuiltInModel *mesh;
        FaceEyeBlock *eye;
        FaceGeometryBlock *geometry;
        uint32_t *binding;
        const FtblPrologue *header;
        int32_t model;
        face->cacheIndex = index;
        slot = &g_faceModelCache[index];
        face->model = ((Mt5Object *)(slot->modelRoot));
        head = FACE_FindModelNode(((Mt5Object *)(slot->modelRoot)), 3);
        face->head = head;
        eye = ((FaceEyeBlock *)(&face->u));
        geometry = ((FaceGeometryBlock *)(&face->channelRigs));
        mesh = ((const BuiltInModel *)(head->mesh));
        binding = g_faceTableBindings[index];
        geometry->channelRigs = ((FtblChannelRigRecord *)(binding[0]));
        geometry->blendHeader = ((FtblBlendHeader *)(binding[1]));
        if (!(((uint32_t)(geometry->blendHeader->counts)) & 0xff000000U))
            geometry->blendHeader->counts = ((int32_t *)(g_faceTableBindings[index][2]));
        if (!(((uint32_t)(geometry->blendHeader->indices)) & 0xff000000U))
            geometry->blendHeader->indices = ((int32_t *)(g_faceTableBindings[index][3]));
        if (!(((uint32_t)(geometry->blendHeader->weights)) & 0xff000000U))
            geometry->blendHeader->weights = ((float *)(g_faceTableBindings[index][4]));
        header = ((const FtblPrologue *)(g_faceTableFiles[index]));
        face->programIndex = header->programIndex;
        for (model = 0; model < 8; ++model) {
            if (!strcasecmp(name, kFaceDialogueModels[model]))
                break;
        }
        if (model < 8)
            face->programIndex = 4;
        eye->pitchMaximum = header->pitchMaximum;
        eye->pitchMinimum = header->pitchMinimum;
        eye->leftYawMaximum = header->leftYawMaximum;
        eye->leftYawMinimum = header->leftYawMinimum;
        eye->rightYawMaximum = header->rightYawMaximum;
        eye->rightYawMinimum = header->rightYawMinimum;
        geometry->vertexCount = mesh->vertexCount;
        geometry->geometryState = 0;
        geometry->vertices = g_faceVertexCopies[index];
        geometry->targets = g_faceTargetPositions[index];
        geometry->deltas = g_faceBlendDeltas[index];
        geometry->eyeVertexFlags = g_faceEyeVertexFlags[index];
        eye->leftEye = FACE_FindModelNode(head, 77);
        eye->rightEye = FACE_FindModelNode(head, 78);
        eye->leftEyeTargetYaw = 0;
        eye->leftEyeTargetRoll = 0;
        eye->rightEyeTargetYaw = 0;
        eye->rightEyeTargetRoll = 0;
        face->state38 = 0;
        face->state3c = 0;
        face->state40 = 0;
    }
    return index;
}
#else
uint8_t facemot(FaceWork *face) {
    int32_t index;
    FaceModelCacheSlot *slot;
    PackSlot *const pack = PACK_IsCacheEnabled() ? PACK_GetReadyPack() : nullptr;
    if (!face)
        return 8;
    index = FACE_FindCacheSlotByModelName(face->faceName);
    if (index >= 8)
        return index;
    slot = &(g_faceModelCache[index]);
    if (!slot->state) {
        Mt5Object *head;
        const BuiltInModel *mesh;
        const FaceVertexRecord *vertices;
        int32_t vertex;
        PackModel *model = pack ? PACK_FindModel(pack, face->faceName) : nullptr;
        if (!model) {
            model = PAKF_ReadStandalone(((PakChunkHeader *)(ReadFile(g_faceDirectory, face->faceName, COMPONENT_FACE))));
            slot->modelRoot = model->model;
        } else {
            slot->modelRoot = PAKF_CloneModelRoot(model);
        }
        slot->modelOwner = model;
        strcpy(slot->filename, face->faceName);
        slot->state = 1;
        {
SHEN_BYTE *table;
        if (!pack) {
            const uint32_t bytes = ((uint32_t)(shenOpenFile(g_faceDirectory, face->faceTableName)));
            table = ((SHEN_BYTE *)(HLib_AllocHeapMemBlock(bytes, SHEN_NAME4('F', 'E', 'N', 'V'))));
            shenLoadFile(g_faceDirectory, face->faceTableName, table, ((int32_t)(bytes)));
        } else {
            PACK_FindChunk(pack, face->faceTableName, PACK_BIN);
            table = ((SHEN_BYTE *)(PACK_FindChunk(pack, face->faceTableName, PACK_BIN)));
        }
        g_faceTableFiles[index] = table;
        {
const uint32_t *const header = ((const uint32_t *)(table));
        uint32_t *const binding = g_faceTableBindings[index];
        binding[0] = ((uint32_t)(table + header[1]));
        binding[1] = ((uint32_t)(table + header[2]));
        {
const uint32_t *const blend = ((const uint32_t *)(binding[1]));
        binding[2] = ((uint32_t)(table + blend[0]));
        binding[3] = ((uint32_t)(table + blend[1]));
        binding[4] = ((uint32_t)(table + blend[2]));
        head = FACE_FindModelNode(((Mt5Object *)(slot->modelRoot)), 3);
        mesh = ((const BuiltInModel *)(head->mesh));
        vertices = ((const FaceVertexRecord *)(mesh->vertices));
        for (vertex = 0; vertex < mesh->vertexCount; ++vertex) {
            g_faceVertexCopies[index][vertex] = vertices[vertex];
            g_faceRestPositions[index][vertex] = vertices[vertex].position;
            g_faceTargetPositions[index][vertex] = vertices[vertex].position;
        }
    
}

}

}
} else {
        slot->state = 1;
    }
    if (slot->state) {
        const uint32_t *binding;
        face->cacheIndex = index;
        face->model = ((Mt5Object *)(slot->modelRoot));
        face->head = FACE_FindModelNode(face->model, 3);
        binding = g_faceTableBindings[index];
        face->channelRigs = ((FtblChannelRigRecord *)(binding[0]));
        face->blendHeader = ((FtblBlendHeader *)(binding[1]));
        face->blendHeader->counts = ((int32_t *)(binding[2]));
        face->blendHeader->indices = ((int32_t *)(binding[3]));
        face->blendHeader->weights = ((float *)(binding[4]));
        {
const uint32_t *const header = ((const uint32_t *)(g_faceTableFiles[index]));
        face->programIndex = header[0];
        face->pitchMaximum = ((int32_t)(header[3]));
        face->pitchMinimum = ((int32_t)(header[4]));
        face->leftYawMaximum = ((int32_t)(header[5]));
        face->leftYawMinimum = ((int32_t)(header[6]));
        face->rightYawMaximum = ((int32_t)(header[7]));
        face->rightYawMinimum = ((int32_t)(header[8]));
        face->vertexCount = ((BuiltInModel *)(face->head->mesh))->vertexCount;
        face->geometryState = 0;
        face->vertices = g_faceVertexCopies[index];
        face->targets = g_faceTargetPositions[index];
        face->deltas = g_faceBlendDeltas[index];
        face->eyeVertexFlags = g_faceEyeVertexFlags[index];
        face->leftEye = FACE_FindModelNode(face->head, 77);
        face->rightEye = FACE_FindModelNode(face->head, 78);
        face->leftEyeTargetYaw = 0;
        face->leftEyeTargetRoll = 0;
        face->rightEyeTargetYaw = 0;
        face->rightEyeTargetRoll = 0;
        face->state38 = 0;
        face->state3c = 0;
        face->state40 = 0;
    
}
}
    return index;
}
#endif

#endif
