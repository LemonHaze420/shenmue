#include "shenmue_dc.h"
#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/hlib_dc.h"
#include "s1/cuff_dc.h"
#include "s1/texture_loader_dc.h"

#include <string.h>

uint32_t g_modelInstanceNodeCount = 0;

void MT5_CountInstanceNodes(const Mt5Object *node) {
    ++g_modelInstanceNodeCount;
    if (node->child)
        MT5_CountInstanceNodes(node->child);
    if (node->sibling)
        MT5_CountInstanceNodes(node->sibling);
}

uint32_t MT5_GetInstanceNodeCount(const Mt5Object *node) {
    g_modelInstanceNodeCount = 0;
    if (node)
        MT5_CountInstanceNodes(node);
    return g_modelInstanceNodeCount;
}

Mt5Object *MT5_CopyInstanceNodes(Mt5Object *parent, const Mt5Object *source, Mt5Object *destination) {
    Mt5Object *node;
    memcpy(destination, source, sizeof(Mt5Object));
    node = destination;
    node->parent = parent;
    ++destination;
    if (source->child) {
        node->child = destination;
        destination = MT5_CopyInstanceNodes(node, source->child, destination);
    }
    if (source->sibling) {
        node->sibling = destination;
        destination = MT5_CopyInstanceNodes(parent, source->sibling, destination);
    }
    return destination;
}

Mt5Object *MT5_CloneInstance(const Mt5Object *node) {
    uint32_t size;
    if (node && (size = MT5_GetInstanceNodeCount(node) * sizeof(Mt5Object)) != 0) {
        Mt5Object *const result = ((Mt5Object *)(HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(MODEL_INSTANCE))));
        MT5_CopyInstanceNodes(nullptr, node, result);
        return result;
    }
    return nullptr;
}

#include "s1/scene_memory_dc.h"
#include "s1/fight_pose_dc.h"
#if SHENMUE_IS_S1

#include "platform/dc/sdk_dc.h"
#include "s1/hlib_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/texture_retail_dc.h"
#include "s1/character_models_retail_dc.h"
#include "s1/file_loader_dc.h"
#include <string.h>

void MT5_InitializeNodeBindings(Mt5Object *node, int32_t textureCount, const int32_t *textureIds) {
    void *const mesh = node->mesh;
    if (mesh) {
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

#if defined(SHENMUE_S1_SHC)
#include "s1/notebook_dc.h"
#include "s1/model_types_dc.h"
#include "s1/notebook_mesh_dc.inc"
#endif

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
    register PakChunkHeader *cursor = chunk;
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
            register int32_t index = 0;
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

#else

#include "platform/dc/sdk_dc.h"
#include "s1/hlib_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"

#include <string.h>

void MT5_InitializeNodeBindings_Mt5Object_int32_t(Mt5Object *node, int32_t textureCount) {
    if (node->mesh) {
        if (textureCount)
            PrepareTexturedModel(node->mesh);
        else
            PrepareUntexturedModel(node->mesh, nullptr, nullptr);
    }
    if (node->child)
        MT5_InitializeNodeBindings_Mt5Object_int32_t(node->child, textureCount);
    if (node->sibling)
        MT5_InitializeNodeBindings_Mt5Object_int32_t(node->sibling, textureCount);
    node->attachment = nullptr;
}

void MT5_InitializeModelBindings(Mt5Object *node, void *textures, int32_t textureCount) {
    if (textureCount)
        SetModelTextureIds(textures, textureCount);
    MT5_InitializeNodeBindings_Mt5Object_int32_t(node, textureCount);
}

#if defined(SHENMUE_S1_SHC)
#include "s1/notebook_dc.h"
#include "s1/model_types_dc.h"
#include "s1/notebook_mesh_dc.inc"
#endif

PackModel *PAKF_Mallocs(PakChunkHeader *chunk, int32_t *textureIds, int32_t shrink) {
    PackModel *model;
    Mt5Object *node = nullptr;
    void *textures = textureIds;
    int32_t textureCount;
    PakChunkHeader *textureData;
    PakChunkHeader *cursor = chunk;
    for (;;) {
        switch (cursor->tag) {
        case MT5_HRCM:
            node = ((Mt5Object *)(((SHEN_BYTE *)(chunk)) + ((const uint32_t *)(cursor))[2]));
            break;
        case MT5_TEXD:
            textureData = cursor;
            textureCount = ((int32_t *)(cursor))[2];
            break;
        case MT5_TEXL:
            textures = ((SHEN_BYTE *)(chunk)) + ((const uint32_t *)(cursor))[2];
            break;
        case MT5_PTRL: {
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
        case MT5_NAME:
            break;
        }
        if (cursor->tag == MT5_PTRL) {
            MT5_InitializeModelBindings(node, textures, textureCount);
            break;
        }
        cursor = ((PakChunkHeader *)(((SHEN_BYTE *)(cursor)) + cursor->size));
    }
    if (shrink && textureData)
        HLib_ShrinkMemBlock(chunk, ((SHEN_BYTE *)(textureData)) - ((SHEN_BYTE *)(chunk)));
    if (textureIds) {
        const uint32_t size = ((uint32_t)(textureCount)) * sizeof(int32_t);
        model = ((PackModel *)(HLib_AllocHeapMemBlock(size + sizeof(PackModel), MT5_MAI)));
        if (textureCount)
            memcpy(model + 1, textureIds, size);
    } else {
        model = ((PackModel *)(HLib_AllocHeapMemBlock(sizeof(PackModel), MT5_MAI)));
    }
    model->characterType = 0;
    model->pakf = chunk;
    model->model = node;
    model->textureCount = textureCount;
    return model;
}

PackModel *PAKF_ReadStandalone(PakChunkHeader *chunk) {
    void *textures;
    Mt5Object *node = nullptr;
    PakChunkHeader *textureData;
    int32_t textureIds[1536];
    int32_t textureCount;
    PakChunkHeader *cursor = chunk;
    for (;;) {
        switch (cursor->tag) {
        case MT5_HRCM:
            node = ((Mt5Object *)(((SHEN_BYTE *)(chunk)) + ((const uint32_t *)(cursor))[2]));
            break;
        case MT5_TEXD:
            textureData = cursor;
            textureCount = ((int32_t *)(cursor))[2];
            break;
        case MT5_TEXN: {
            int32_t index;
            int32_t *textureId = textureIds;
            PakChunkHeader *texture = cursor;
            for (index = 0; index < textureCount; ++index) {
                cursor = texture;
                *textureId++ = LoadTEXN(texture);
                texture = ((PakChunkHeader *)(((SHEN_BYTE *)(cursor)) + cursor->size));
            }
            break;
        }
        case MT5_TEXL:
            textures = ((SHEN_BYTE *)(chunk)) + ((const uint32_t *)(cursor))[2];
            break;
        case MT5_PTRL: {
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
        }
        if (cursor->tag == MT5_PTRL) {
            MT5_InitializeModelBindings(node, textures, textureCount);
            break;
        }
        cursor = ((PakChunkHeader *)(((SHEN_BYTE *)(cursor)) + cursor->size));
    }
    if (textureData)
        HLib_ShrinkMemBlock(chunk, ((SHEN_BYTE *)(textureData)) - ((SHEN_BYTE *)(chunk)));
    {
        PackModel *const model = ((PackModel *)(HLib_AllocHeapMemBlock(textureCount * 4 + sizeof(PackModel), MT5_MAI)));
        model->characterType = 0;
        model->pakf = chunk;
        model->model = node;
        model->textureCount = textureCount;
        if (textureCount)
            memcpy(model + 1, textureIds, textureCount * 4);
        return model;
    }
}

#endif

void PAKF_ReleaseCharacterModel(PackModel *model) {
    const uint32_t token = HLib_GetAllocationToken(model);
    if (token) {
        int32_t index;
        const int32_t *const textures = ((const int32_t *)(model + 1));
        for (index = 0; index < ((int32_t)(model->textureCount)); ++index)
            ReleaseSpriteTexture(textures[index]);
        HLib_FreeTaskDataDefault(((TaskData *)(model->pakf)));
        HLib_FreeTaskDataDefault(((TaskData *)(model)));
    }
}

Mt5Object *PAKF_CreateModelFromChunk(PakChunkHeader *chunk, PackModel **owner) {
    PackModel *const model = PAKF_ReadStandalone(chunk);
    if (owner)
        *owner = model;
    return ((Mt5Object *)(model->model));
}

#if defined(SHENMUE_S1_SHC)
Mt5Object *PAKF_LoadModelWithTextures(const char *directory, const char *modelName, const char *textureName) {
    int32_t *textures = ((int32_t *)(AllocateSceneTransient(640 * sizeof(int32_t))));
    const uint32_t size = shenOpenFile(directory, textureName);
    void *const data = HLib_AllocHeapMemBlock(size, SHEN_NAME4('S', 'P', 'R', 'T'));
    PackModel *model;
    shenLoadFile(directory, textureName, data, ((int32_t)(size)));
    LoadSpriteTextureListSized(data, size, textures);
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    model = PAKF_Mallocs(((PakChunkHeader *)(ReadFile(directory, modelName, SHEN_NAME_VALUE(MT5_MODEL)))), textures, 1);
    ReleaseSceneTransient(textures);
    return ((Mt5Object *)(model->model));
}
#endif

#if SHENMUE_IS_S1
Mt5Object *PAKF_CloneModel(PackModel *model) {
    return MT5_CloneInstance(((Mt5Object *)(model->model)));
}
#endif

#if SHENMUE_IS_DEMO
Mt5Object *PAKF_CloneModelRoot(PackModel *model) {
    return MT5_CloneInstance(((Mt5Object *)(model->model)));
}
#endif

void PAKF_ReleaseModelInstance(void *model) {
    HLib_FreeTaskDataDefault(((TaskData *)(model)));
}

#if SHENMUE_IS_S1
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
#else
void PAKF_SetModelName_char(PackModel *model, const char *name) {
    if (!model)
        return;
    {
        const Mt5Object *const node = ((const Mt5Object *)(model->model));
        if (node && node->kind > kModelCharacterTypeBase - 1)
            model->characterType = node->kind - kModelCharacterTypeBase;
        else
            model->characterType = PAKF_GetCharacterType(name);
    }
}
#endif

PackModel *PAKF_ReadCharacterModel(PakChunkHeader *data, const char *name) {
    PackModel *model = PAKF_ReadStandalone(data);
#if SHENMUE_IS_S1
    PAKF_SetModelName(model, name);
#else
    PAKF_SetModelName_char(model, name);
#endif
    return model;
}

PackModel *PAKF_LoadCharacterModel(const char *directory, const char *filename) {
#if SHENMUE_IS_S1
    PackModel *model = FindBuiltInCharacterModel(filename);
    if (model) {
        PAKF_SetModelName(model, filename);
        return model;
    }
#if !defined(SHENMUE_S1_SHC)
    model = PAKF_ReadStandalone(((PakChunkHeader *)(ReadFile(directory, filename, SHEN_NAME_VALUE(MT5_MODEL)))));
    PAKF_SetModelName(model, filename);
    return model;
#else
    return PAKF_ReadCharacterModel(((PakChunkHeader *)(ReadFile(directory, filename, SHEN_NAME_VALUE(MT5_MODEL)))), filename);
#endif
#else
    return PAKF_ReadCharacterModel(((PakChunkHeader *)(ReadFile(directory, filename, MT5_MODEL))), filename);
#endif
}

Mt5Object *MT5_FindPart(Mt5Object *node, int32_t kind, int32_t occurrence) {
    int32_t index;
    while (node->kind != kind) {
        node = node->sibling;
        if (!node)
            return nullptr;
    }
    node = node->child;
    for (index = 0; index < occurrence; ++index) {
        node = node->sibling;
        if (!node)
            return nullptr;
    }
    return node;
}

Mt5Object *PAKF_CreateModelInstance(PackModel *model, int32_t childIndex, int32_t kind, int32_t occurrence) {
    Mt5Object *node = ((Mt5Object *)(model->model));
    if (childIndex) {
        for (node = node->child; node && childIndex > 1; --childIndex)
            node = node->sibling;
    }
    if (!node)
        return nullptr;
    if (kind != -1) {
        const int32_t nodeKind = node->kind;
        if (nodeKind == 62 || nodeKind > 0x7000) {
            Mt5Object *const part = MT5_FindPart(node->child, kind, occurrence);
            if (part)
                node = part;
            if (!node)
                return nullptr;
        }
    }
    {
    Mt5Object *const sibling = node->sibling;
    node->sibling = nullptr;
    {
    Mt5Object *const result = MT5_CloneInstance(node);
    node->sibling = sibling;
    return result;
}
}
}

#if defined(SHENMUE_S1_SHC)
int32_t MT5_SetNodeTransform(Mt5Object *node, int16_t kind, Matrix4x4 *transform) {
    if (node->kind == kind) {
        node->transform = transform;
        return 1;
    }
    if (node->child) {
        if (MT5_SetNodeTransform(node->child, kind, transform))
            return 1;
    }
    if (node->sibling) {
        if (MT5_SetNodeTransform(node->sibling, kind, transform))
            return 1;
    }
    return 0;
}
#endif

Mt5Object *MT5_DetachLastLeaf(Mt5Object *node) {
    Mt5Object *parent;
    if (!node)
        return nullptr;
    parent = node;
    for (;;) {
        if (node->sibling) {
            parent = node;
            node = node->sibling;
            continue;
        }
        if (node->child) {
            parent = node;
            node = node->child;
            continue;
        }
        break;
    }
    if (node == parent->child)
        parent->child = nullptr;
    else
        parent->sibling = nullptr;
    return node;
}

#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/initialization_dc.h"

#if defined(SHENMUE_S1_SHC)
#include "s1/model_local_transform_dc.inc"
#endif

#if SHENMUE_IS_S1 || defined(SHENMUE_S1_SHC)
#if SHENMUE_IS_S1
static void DrawBlurNodeTree(Mt5Object *node) {
#else
void MT5_DrawNodeTree(Mt5Object *node) {
#endif
    if (node->sibling) {
        Matrix4x4_Push(nullptr);
        PushGraphicsWorkspace();
    }
    if (node->transform) {
        LoadMatrix(&g_modelDrawBaseMatrix);
        MATRIX_CALL(Multiply)(node->transform);
    } else {
#if defined(SHENMUE_S1_SHC)
        MT5_APPLY_LOCAL_TRANSFORM(node);
#else
        njTranslate(nullptr, node->position.x, node->position.y, node->position.z);
        if (node->rotation.z)
            njRotateZ(nullptr, node->rotation.z);
        if (node->rotation.y)
            njRotateY(nullptr, node->rotation.y);
        if (node->rotation.x)
            njRotateX(nullptr, node->rotation.x);
        if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f)
            njScale(nullptr, node->scale.x, node->scale.y, node->scale.z);
#endif
    }
    if (node->mesh)
        DrawLitModel(node->mesh);
    if (node->child)
#if SHENMUE_IS_S1
        DrawBlurNodeTree(node->child);
#else
        MT5_DrawNodeTree(node->child);
#endif
    if (node->sibling) {
        MATRIX_CALL(Pop)(1);
        PopGraphicsWorkspace();
#if SHENMUE_IS_S1
        DrawBlurNodeTree(node->sibling);
#else
        MT5_DrawNodeTree(node->sibling);
#endif
    }
}

#endif

#if defined(SHENMUE_S1_SHC)
#if SHENMUE_IS_DEMO || defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void MT5_DrawLitNode(Mt5Object *node) {
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    if (node->transform)
        Matrix4x4_Multiply(node->transform);
    else
        MT5_APPLY_LOCAL_TRANSFORM(node);
    if (node->mesh)
        DrawLitModel(node->mesh);
    Matrix4x4_Pop(1);
    PopGraphicsWorkspace();
}
#endif

#endif

void MT5_DrawBuiltInNodeTree(Mt5Object *node) {
    if (node->sibling)
        Matrix4x4_Push(nullptr);
    if (node->transform) {
        LoadMatrix(&g_modelDrawBaseMatrix);
        MATRIX_CALL(Multiply)(node->transform);
    } else {
#if defined(SHENMUE_S1_SHC)
        MT5_APPLY_LOCAL_TRANSFORM(node);
#else
        MATRIX_CALL(preTranslate)(node->position.x, node->position.y, node->position.z);
        if (node->rotation.z)
            MATRIX_CALL(RotateAroundZ_Wrapper)(node->rotation.z);
        if (node->rotation.y)
            MATRIX_CALL(RotateAroundY_Wrapper)(node->rotation.y);
        if (node->rotation.x)
            MATRIX_CALL(RotateAroundX_Wrapper)(node->rotation.x);
        if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f)
            njScale(nullptr, node->scale.x, node->scale.y, node->scale.z);
#endif
    }
    if (node->mesh)
        DrawBuiltInModel(node->mesh);
    if (node->child)
        MT5_DrawBuiltInNodeTree(node->child);
    if (node->sibling) {
        MATRIX_CALL(Pop)(1);
        MT5_DrawBuiltInNodeTree(node->sibling);
    }
}

#if defined(SHENMUE_S1_SHC)
void MT5_DrawBuiltInHierarchyOpaque(Mt5Object *node) {
#if SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    if (!node)
        return;
    Matrix4x4_Push(nullptr);
    GetMatrix(&g_modelDrawBaseMatrix);
    MT5_DrawBuiltInNodeTree(node);
    Matrix4x4_Pop(1);
}
#endif

void MT5_DrawBuiltInOpaque(Mt5Object *node) {
    Mt5Object *sibling;
#if SHENMUE_IS_S1
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
#endif
    if (!node)
        return;
    sibling = node->sibling;
    node->sibling = nullptr;
    Matrix4x4_Push(nullptr);
    MT5_DrawBuiltInNodeTree(node);
    MATRIX_CALL(Pop)(1);
    node->sibling = sibling;
}

#if defined(SHENMUE_S1_SHC)

#if SHENMUE_IS_DEMO || defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void MT5_DrawBuiltInNode(Mt5Object *node) {
    Matrix4x4_Push(nullptr);
    if (node->transform)
        Matrix4x4_Multiply(node->transform);
    else
        MT5_APPLY_LOCAL_TRANSFORM(node);
    if (node->mesh)
        DrawBuiltInModel(node->mesh);
    Matrix4x4_Pop(1);
}

void MT5_DrawBuiltInMesh(void *mesh) {
    DrawBuiltInModel(mesh);
}
#endif
#endif

void FIGP_DrawSelectedSubtree(Mt5Object *model, int16_t excludedKind) {
    Mt5Object *sibling;
    Mt5Object *excluded;
    Mt5Object *child;
    Mt5Object *excludedSibling;
    Mt5Object *parent;
#if SHENMUE_IS_S1
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
#endif
    if (!model)
        return;
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    GetMatrix(&g_modelDrawBaseMatrix);
    parent = model->parent;
    if (parent && parent->mesh) {
        Matrix4x4_Push(nullptr);
        MATRIX_CALL(Multiply)(parent->transform);
        TransformLitModel(parent->mesh);
        MATRIX_CALL(Pop)(1);
    }
    sibling = model->sibling;
    model->sibling = nullptr;
    if (excludedKind == -1)
        excluded = nullptr;
    else
        excluded = shenGetNodeByChildIdx(model, excludedKind);

    if (excluded) {
        child = excluded->child;
        excludedSibling = excluded->sibling;
        excluded->child = nullptr;
        excluded->sibling = nullptr;
    }
#if SHENMUE_IS_S1
    DrawBlurNodeTree(model);
#else
    MT5_DrawNodeTree(model);
#endif
    if (excluded) {
        excluded->child = child;
        excluded->sibling = excludedSibling;
    }
    model->sibling = sibling;
    MATRIX_CALL(Pop)(1);
    PopGraphicsWorkspace();
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void FIGP_DrawSingleNode(Mt5Object *model) {
    Mt5Object *child;
    Mt5Object *sibling;
    Mt5Object *parent;
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    if (!model)
        return;
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    GetMatrix(&g_modelDrawBaseMatrix);
    parent = model->parent;
    if (parent && parent->mesh) {
        Matrix4x4_Push(nullptr);
        MATRIX_CALL(Multiply)(parent->transform);
        TransformLitModel(parent->mesh);
        MATRIX_CALL(Pop)(1);
    }
    child = model->child;
    sibling = model->sibling;
    model->child = nullptr;
    model->sibling = nullptr;
    DrawBlurNodeTree(model);
    model->child = child;
    model->sibling = sibling;
    MATRIX_CALL(Pop)(1);
    PopGraphicsWorkspace();
}

void FIGP_DrawTransparentSubtree(Mt5Object *model, int16_t excludedKind, float opacity) {
    Mt5Object *sibling;
    Mt5Object *excluded;
    Mt5Object *child;
    Mt5Object *excludedSibling;
    Mt5Object *parent;
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    if (!model)
        return;
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    parent = model->parent;
    if (parent && parent->mesh) {
        Matrix4x4_Push(nullptr);
        MATRIX_CALL(Multiply)(parent->transform);
        TransformLitModel(parent->mesh);
        MATRIX_CALL(Pop)(1);
    }
    sibling = model->sibling;
    model->sibling = nullptr;
    if (excludedKind == -1)
        excluded = nullptr;
    else
        excluded = shenGetNodeByChildIdx(model, excludedKind);

    if (excluded) {
        child = excluded->child;
        excludedSibling = excluded->sibling;
        excluded->child = nullptr;
        excluded->sibling = nullptr;
    }
    MT5_DrawOrdinaryTransparent(model, opacity);
    MATRIX_CALL(Pop)(1);
    PopGraphicsWorkspace();
    if (excluded) {
        excluded->child = child;
        excluded->sibling = excludedSibling;
    }
    model->sibling = sibling;
}
#endif

#undef MT5_APPLY_LOCAL_TRANSFORM

#endif
