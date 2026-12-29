#include "shenmue_dc.h"
#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/dynamic_map_dc.h"

void hmdlNormalizeNodeCommandHeaders(Mt5Object *node) {
    if (node->mesh)
        hmdlSetCommandFlags(((MapMeshPrefix *)(node->mesh)), 0xc0, 0x80);
    if (node->child)
        hmdlNormalizeNodeCommandHeaders(node->child);
    if (node->sibling)
        hmdlNormalizeNodeCommandHeaders(node->sibling);
}

void hmdlClearRootCommandFlags(Mt5Object *node) {
    if (node->mesh)
        hmdlSetCommandFlags(((MapMeshPrefix *)(node->mesh)), 0xc0, 0);
    if (node->child)
        hmdlNormalizeNodeCommandHeaders(node->child);
    if (node->sibling)
        hmdlNormalizeNodeCommandHeaders(node->sibling);
}

int32_t hmdlSetCommandFlags(MapMeshPrefix *mesh, uint32_t mask, uint32_t flags) {
    uint16_t *cursor = mesh->commands;
    for (;;) {
        const int32_t command = ((int16_t)(*cursor++));
        if (command < 0)
            break;
        switch (command & 255) {
        case 8:
        case 9:
        case 10:
        case 11:
            ++cursor;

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
    return 0;
}

#endif
