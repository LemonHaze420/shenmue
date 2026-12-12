#include "shenmue_dc.h"
#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/hlib_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/texture_retail_dc.h"
#include "s1/character_models_retail_dc.h"
#include "s1/file_loader_dc.h"
#include <string.h>

void MT5_InitializeNodeBindings(Mt5Object *node, int32_t textureCount, const int32_t *textureIds) {
    if (node->mesh) {
        if (textureCount)
            PrepareTexturedModel(node->mesh, textureIds);
        else
            PrepareUntexturedModel(node->mesh, nullptr, nullptr);
    }
    if (node->child)
        MT5_InitializeNodeBindings(node->child, textureCount, textureIds);
    if (node->sibling)
        MT5_InitializeNodeBindings(node->sibling, textureCount, textureIds);
    node->attachment = nullptr;
}

void ResolveModelTextureIds(const NJS_TEXNAME *records, int32_t count, int32_t *textureIds);
void CopyModelTextureIds(const int32_t *source, int32_t count, int32_t *textureIds);

void MT5_InitializeModelBindings(Mt5Object *node, void *textureRecords, int32_t textureCount) {
    int32_t textureIds[0x600];
    if (textureCount)
        ResolveModelTextureIds(((const NJS_TEXNAME *)(textureRecords)), textureCount, textureIds);
    MT5_InitializeNodeBindings(node, textureCount, textureIds);
}

void MT5_InitializeModelBindings_int32_t(Mt5Object *node, const int32_t *textureIds, int32_t textureCount) {
    int32_t bindings[0x600];
    if (textureCount)
        CopyModelTextureIds(textureIds, textureCount, bindings);
    MT5_InitializeNodeBindings(node, textureCount, bindings);
}

void MT5_InitializeModelBindings_int32_tPtr_int32_t(Mt5Object *node, void *textures, const int32_t *packageTextureIds, int32_t textureCount) {
    int32_t textureIds[0x600];
    if (textureCount)
        SetPackageModelTextureIds(packageTextureIds, textures, textureCount, textureIds);
    MT5_InitializeNodeBindings(node, textureCount, textureIds);
}

PackModel *PAKF_Mallocs(PakChunkHeader *chunk, int32_t *textureIds, int32_t shrink) {
    PackModel *model;
    Mt5Object *node = nullptr;
    void *textures = textureIds;
    int32_t textureCount;
    PakChunkHeader *textureData;
    PakChunkHeader *cursor = chunk;
    for (;;) {
        switch (cursor->tag) {
        case SHEN_NAME_VALUE(MT5_HRCM):
            node = ((Mt5Object *)(((SHEN_BYTE *)(chunk)) + ((const uint32_t *)(cursor))[2]));
            break;
        case SHEN_NAME_VALUE(MT5_TEXD):
            textureData = cursor;
            textureCount = ((const int32_t *)(cursor))[2];
            break;
        case SHEN_NAME_VALUE(MT5_TEXL):
            textures = ((SHEN_BYTE *)(chunk)) + ((const uint32_t *)(cursor))[2];
            break;
        case SHEN_NAME_VALUE(MT5_PTRL): {
            int32_t index;
            const int32_t count = ((const int32_t *)(cursor))[2];
            const uint32_t *offset = ((const uint32_t *)(cursor)) + 3;
            for (index = 0; index < count; ++index, ++offset) {
                uint32_t *const field = ((uint32_t *)(((SHEN_BYTE *)(chunk)) + *offset));
                if (*field)
                    *field += ((uint32_t)(chunk));
            }
            break;
        }
        case SHEN_NAME_VALUE(MT5_NAME):
            break;
        }
        if (cursor->tag == SHEN_NAME_VALUE(MT5_PTRL)) {
            MT5_InitializeModelBindings_int32_tPtr_int32_t(node, textures, textureIds, textureCount);
            break;
        }
        cursor = ((PakChunkHeader *)(((SHEN_BYTE *)(cursor)) + cursor->size));
    }
    if (shrink && textureData)
        HLib_ShrinkMemBlock(chunk, ((SHEN_BYTE *)(textureData)) - ((SHEN_BYTE *)(chunk)));

    if (textureIds) {
        const uint32_t size = ((uint32_t)(textureCount)) * sizeof(int32_t);
        model = ((PackModel *)(HLib_AllocHeapMemBlock(size + sizeof(PackModel), SHEN_NAME_VALUE(MT5_MAI))));
        if (textureCount)
            memcpy(model + 1, textureIds, size);
    } else {
        model = ((PackModel *)(HLib_AllocHeapMemBlock(sizeof(PackModel), SHEN_NAME_VALUE(MT5_MAI))));
    }
    model->characterType = 0;
    model->pakf = chunk;
    model->model = node;
    model->textureCount = textureCount;
    return model;
}

PackModel *PAKF_ReadStandalone(PakChunkHeader *chunk) {
    uint32_t bytes;
    Mt5Object *node = nullptr;
    int32_t textureCount;
    PakChunkHeader *textureData;
    int32_t textureIds[kStandaloneTextureIdCount];
    PakChunkHeader *cursor = chunk;
    PackModel *model;
    for (;;) {
        switch (cursor->tag) {
        case SHEN_NAME_VALUE(MT5_HRCM):
            node = ((Mt5Object *)(((SHEN_BYTE *)(chunk)) + ((const uint32_t *)(cursor))[2]));
            break;
        case SHEN_NAME_VALUE(MT5_TEXD):
            textureData = cursor;
            textureCount = ((const int32_t *)(cursor))[2];
            break;
        case SHEN_NAME_VALUE(MT5_TEXN): {
            PakChunkHeader *texture = cursor;
            int32_t index = 0;
            for (; index < textureCount; ++index) {
                cursor = texture;
                textureIds[index] = LoadTEXN(cursor);
                texture = ((PakChunkHeader *)(((SHEN_BYTE *)(cursor)) + cursor->size));
            }
            textureIds[index] = -1;
            break;
        }
        case SHEN_NAME_VALUE(MT5_PTRL): {
            int32_t index;
            const int32_t count = ((const int32_t *)(cursor))[2];
            const uint32_t *offset = ((const uint32_t *)(cursor)) + 3;
            for (index = 0; index < count; ++index, ++offset) {
                uint32_t *const field = ((uint32_t *)(((SHEN_BYTE *)(chunk)) + *offset));
                if (*field)
                    *field += ((uint32_t)(chunk));
            }
            break;
        }
        case SHEN_NAME_VALUE(MT5_TEXL):
            break;
        }
        if (cursor->tag == SHEN_NAME_VALUE(MT5_PTRL)) {
            MT5_InitializeModelBindings_int32_t(node, ((const int32_t *)(textureIds)), textureCount);
            break;
        }
        cursor = ((PakChunkHeader *)(((SHEN_BYTE *)(cursor)) + cursor->size));
    }
    if (textureData)
        HLib_ShrinkMemBlock(chunk, ((SHEN_BYTE *)(textureData)) - ((SHEN_BYTE *)(chunk)));
    bytes = ((uint32_t)(textureCount)) * sizeof(int32_t);
    model = ((PackModel *)(HLib_AllocHeapMemBlock(bytes + sizeof(PackModel), SHEN_NAME_VALUE(MT5_MAI))));
    model->characterType = 0;
    model->pakf = chunk;
    model->model = node;
    model->textureCount = textureCount;
    if (textureCount)
        memcpy(model + 1, textureIds, bytes);
    return model;
}

void PAKF_SetModelName(PackModel *model, const char *unused) {
    int16_t *kind;
    if (model) {
        kind = ((int16_t *)(model->model));
        if (kind && *kind > 0x7000)
            model->characterType = *kind - 0x7001;
        else
            model->characterType = 0;
    }
}

PackModel *PAKF_ReadCharacterModel(PakChunkHeader *data, const char *name) {
    PackModel *model = PAKF_ReadStandalone(data);
    PAKF_SetModelName(model, name);
    return model;
}

void FreePVR(void *modelPointer) {
    int32_t index;
    PackModel *const model = ((PackModel *)(modelPointer));
    const int32_t *textures;
    if (!HLib_GetAllocationToken(model))
        return;
    textures = ((const int32_t *)(model + 1));
    for (index = 0; index < ((int32_t)(model->textureCount)); ++index)
        ReleaseSpriteTexture(textures[index]);
    HLib_FreeTaskDataDefault(((TaskData *)(model->pakf)));
    HLib_FreeTaskDataDefault(((TaskData *)(model)));
}

PackModel *PAKF_LoadCharacterModel(const char *directory, const char *filename) {
    PackModel *model = FindBuiltInCharacterModel(filename);
    if (model) {
        PAKF_SetModelName(model, filename);
        return model;
    }
    model = PAKF_ReadStandalone(((PakChunkHeader *)(ReadFile(directory, filename, SHEN_NAME_VALUE(MT5_MODEL)))));
    PAKF_SetModelName(model, filename);
    return model;
}

#endif
