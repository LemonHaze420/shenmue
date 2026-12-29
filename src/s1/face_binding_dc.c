#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/face_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#include <string.h>
#include <strings.h>

uint8_t facemot(FaceWork *face) {
    int32_t index;
    FaceModelCacheSlot *slot;
    PackSlot *const pack = PACK_IsCacheEnabled() ? PACK_GetReadyPack() : nullptr;
    if (!face)
        return 8;
#if defined(SHENMUE_S1_SHC)
    index = FACE_FindCacheSlotByModelName(face->faceName, 0);
#else
    index = FACE_FindCacheSlotByModelName(face->faceName);
#endif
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
