#include "shenmue_dc.h"
#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/hlib_dc.h"
#include "s1/cuff_dc.h"
#include "s1/dynamic_map_dc.h"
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

#if SHENMUE_IS_S1
Mt5Object *PAKF_CloneModel(PackModel *model) {
    return MT5_CloneInstance(((Mt5Object *)(model->model)));
}
#endif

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

Mt5Object *PAKF_CreateModelFromChunk(PakChunkHeader *chunk, PackModel **owner) {
    PackModel *const model = PAKF_ReadStandalone(chunk);
    if (owner)
        *owner = model;
    return ((Mt5Object *)(model->model));
}

void PAKF_ReleaseModelInstance(void *model) {
    HLib_FreeTaskDataDefault(((TaskData *)(model)));
}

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

void hmdlNormalizeNodeCommandHeaders(Mt5Object *node) {
    do {
        if (node->mesh)
            hmdlSetCommandFlags(((MapMeshPrefix *)(node->mesh)), 0xc0, 0x80);
        if (node->child)
            hmdlNormalizeNodeCommandHeaders(node->child);
        node = node->sibling;
    } while (node);
}

int32_t hmdlSetCommandFlags(MapMeshPrefix *mesh, uint32_t mask, uint32_t flags) {
    uint16_t *cursor = mesh->commands;
    for (;;) {
        const int16_t command = ((int16_t)(*cursor++));
        if (command < 0)
            return 0;
        switch (command & 255) {
        case 0:
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7: {
            const uint16_t size = *cursor++;
            uint32_t *const attributes = ((uint32_t *)(cursor));
            cursor = ((uint16_t *)(((SHEN_BYTE *)(cursor)) + size));
            if ((*attributes & mask) != mask)
                *attributes = (*attributes & ~mask) | flags;
            break;
        }
        case 8:
        case 9:
        case 10:
        case 11:
            ++cursor;
            break;
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29: {
            const uint16_t size = *cursor++;
            cursor = ((uint16_t *)(((SHEN_BYTE *)(cursor)) + size));
            break;
        }
        default:
            return -1;
        }
    }
}

#endif
