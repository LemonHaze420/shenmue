#include "shenmue_dc.h"
#include "s1/notebook_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_types_dc.h"
#include "s1/texture_loader_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

NotebookTextureBinding g_notebookMemoTextures[kNotebookTextureCapacity] = SHEN_ZERO;
NotebookTextureBinding g_notebookModelTextures[kNotebookTextureCapacity] = SHEN_ZERO;
NotebookTextureBinding g_notebookModelTextureCopies[kNotebookTextureCapacity] = SHEN_ZERO;
int32_t g_notebookStripTextures[32] = SHEN_ZERO;
void *g_notebookTextureFile = nullptr;
int32_t g_notebookTextureCount = 0;
int32_t g_notebookMemoSurfaceIds[4] = SHEN_ZERO;
PakChunkHeader *g_notebookMemoChunks[4] = SHEN_ZERO;
int32_t g_notebookSavedMotionVisible = 0;
int32_t g_notebookSavedShadowVisible = 0;

int32_t MEMO_LoadPageTextures(void *file, uint32_t size, int32_t *surfaces, NotebookTextureBinding *textures) {
    int32_t count;
    SHEN_BYTE *cursor = ((SHEN_BYTE *)(file));
    const SHEN_BYTE *const end = cursor + size;
    count = 0;
    for (; cursor < end; cursor += ((const uint32_t *)(cursor))[1]) {
        surfaces[count] = LoadTEXN(cursor);
        textures[count].texture = ((const uint32_t *)(cursor + 8));
        textures[count].idLow = textures[count].texture[0];
        textures[count].idHigh = textures[count].texture[1];
        ++count;
    }
    return count;
}

static uint32_t CopyMeshTextures(BuiltInModel *mesh, int32_t *textures, int32_t mode, uint32_t index) {
    uint16_t *cursor = mesh->polygons;
    for (;;) {
        const uint16_t command = *cursor;
        if ((command >= 2 && command <= 7) || (command >= 12 && command <= 21) || (command >= 24 && command <= 29)) {
            cursor = ((uint16_t *)(((SHEN_BYTE *)(cursor)) + (cursor[1] & ~1U) + 4));
        } else if (command == 9) {
            if (!mode)
                textures[index] = cursor[1];
            else if (mode == 1)
                cursor[1] = ((uint16_t)(textures[index]));
            ++index;
            cursor += 2;
        } else if (command == 8 || command == 10 || command == 11) {
            cursor += 2;
        } else if (((uint8_t)(command)) >= 16 && ((uint8_t)(command)) <= 21) {
            cursor = ((uint16_t *)(((SHEN_BYTE *)(cursor)) + (cursor[1] & ~1U) + 4));
        } else if (!command) {
            ++cursor;
        } else {
            return index;
        }
    }
}

uint32_t MEMO_CopyStripTextures(Mt5Object *model, int32_t *textures, int32_t mode, uint32_t index) {
    BuiltInModel *const mesh = ((BuiltInModel *)(model->mesh));
    mesh->flags &= ~0x8000U;
    if (mesh)
        index = CopyMeshTextures(mesh, textures, mode, ((uint8_t)(index)));
    if (model->child)
        index = MEMO_CopyStripTextures(model->child, textures, mode, index);
    if (model->sibling)
        index = MEMO_CopyStripTextures(model->sibling, textures, mode, index);
    return ((uint8_t)(index));
}

void MEMO_UpdateModelTextures(Mt5Object *model, NotebookTextureBinding *textures, int32_t count, int32_t *stripTextures) {
    MEMO_CopyStripTextures(model, stripTextures, 1, 0);
    MT5_InitializeModelBindings(model, textures, count);
}

PackModel *MEMO_LoadModel(PakChunkHeader *file, NotebookTextureBinding *textures, int32_t *stripTextures) {
    Mt5Object *model = nullptr;
    int32_t textureCount;
    NotebookTextureBinding *textureList;
#if SHENMUE_IS_S1
    int32_t surfaces[kStandaloneTextureIdCount];
#else
    int32_t surfaces[1536];
#endif
    PakChunkHeader *chunk = file;
    PackModel *result;
    uint32_t bytes;
    for (;;) {
        switch (chunk->tag) {
        case MT5_HRCM:
            model = (Mt5Object *)((SHEN_BYTE *)file + ((const uint32_t *)chunk)[2]);
            break;
        case MT5_TEXD:
            textureCount = ((const int32_t *)chunk)[2];
            break;
        case MT5_TEXN: {
            int32_t index;
            PakChunkHeader *texture = chunk;
            int32_t *surface = surfaces;
            for (index = 0; index < textureCount; ++index) {
                chunk = texture;
                *surface++ = LoadTEXN(texture);
                texture = (PakChunkHeader *)((SHEN_BYTE *)chunk + chunk->size);
            }
            break;
        }
        case MT5_TEXL:
            textureList = (NotebookTextureBinding *)((SHEN_BYTE *)file + ((const uint32_t *)chunk)[2]);
            break;
        case MT5_PTRL: {
            int32_t index;
            const int32_t count = ((const int32_t *)chunk)[2];
            const uint32_t *offset = (const uint32_t *)chunk + 3;
            for (index = 0; index < count; ++index, ++offset) {
                uintptr_t *const field = (uintptr_t *)((SHEN_BYTE *)file + *offset);
                if (*field)
                    *field += (uintptr_t)file;
            }
            break;
        }
        }
        if (chunk->tag == MT5_PTRL) {
            int32_t index;
            for (index = 0; index < textureCount; ++index) {
                textures[index].texture = textureList[index].texture;
                textures[index].idLow = textures[index].texture[0];
                textures[index].idHigh = textures[index].texture[1];
            }
            if (textureCount) {
                MEMO_CopyStripTextures(model, stripTextures, 0, 0);
                MT5_InitializeModelBindings(model, textureList, textureCount);
            }
            break;
        }
        chunk = (PakChunkHeader *)((SHEN_BYTE *)chunk + chunk->size);
    }
    bytes = (uint32_t)textureCount * sizeof(int32_t);
    result = (PackModel *)HLib_AllocHeapMemBlock(bytes + sizeof(PackModel), SHEN_NAME_VALUE(MT5_MAI));
    result->characterType = 0;
    result->pakf = file;
    result->model = model;
    result->textureCount = textureCount;
    if (textureCount)
        memcpy(result + 1, surfaces, bytes);
    return result;
}

#endif
