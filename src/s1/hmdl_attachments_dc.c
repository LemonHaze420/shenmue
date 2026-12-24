#include "shenmue_dc.h"
#include "s1/dynamic_map_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"

uint32_t hmdlCountAttachmentBytes(Mt5Object *node, uint32_t bytes) {
    if (node->mesh)
        bytes += ((uint32_t)(((MapMeshPrefix *)(node->mesh))->vertexCount)) * 4;
    if (node->child)
        bytes = hmdlCountAttachmentBytes(node->child, bytes);
    if (node->sibling)
        bytes = hmdlCountAttachmentBytes(node->sibling, bytes);
    return bytes;
}

uint32_t hmdlGetAttachmentByteCount(Mt5Object *node) {
    return hmdlCountAttachmentBytes(node, 0);
}

SHEN_BYTE *hmdlAssignAttachmentStorage(Mt5Object *node, SHEN_BYTE *storage) {
    if (node->mesh) {
        node->attachment = storage;
        storage += ((MapMeshPrefix *)(node->mesh))->vertexCount * 4;
    }
    if (node->child)
        storage = hmdlAssignAttachmentStorage(node->child, storage);
    if (node->sibling)
        storage = hmdlAssignAttachmentStorage(node->sibling, storage);
    return storage;
}

void *hmdlAllocateAttachmentTables(void *model) {
    SHEN_BYTE *storage;
    int32_t bytes;
    bytes = hmdlCountAttachmentBytes(((Mt5Object *)(model)), 0);
    storage = ((SHEN_BYTE *)(HLib_AllocHeapMemBlock(bytes, SHEN_NAME_VALUE(MAP_PREPARATION))));
    if (storage)
        hmdlAssignAttachmentStorage(((Mt5Object *)(model)), storage);
    return storage;
}

void hmdlIsolateNode(Mt5Object *node) {
    if (node) {
        Mt5Object *const child = node->child;
        Mt5Object *const sibling = node->sibling;
        node->child = nullptr;
        node->sibling = nullptr;
        node->child = child;
        node->sibling = sibling;
    }
}

void hmdlClearPrelitNodeFlags(Mt5Object *node) {
    if (!node)
        return;
    if (node->mesh)
        ((MapMeshPrefix *)(node->mesh))->flags &= ~0x10U;
    if (node->child)
        hmdlClearPrelitNodeFlags(node->child);
    if (node->sibling)
        hmdlClearPrelitNodeFlags(node->sibling);
}

void hmdlClearNodePrelitFlags(Mt5Object *node) {
    if (node) {
        Mt5Object *const child = node->child;
        Mt5Object *const sibling = node->sibling;
        node->child = nullptr;
        node->sibling = nullptr;
        hmdlClearPrelitNodeFlags(node);
        node->child = child;
        node->sibling = sibling;
    }
}

#endif
