#include "shenmue_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/motion_dc.h"

float F16ToF32(int16_t value) {
    const uint32_t packed = ((uint16_t)(value));
    if (!(packed & 0x7fffU))
        return 0.0f;
    return u32AsFloat(((packed & 0x7fffU) << 13) + ((packed & 0x8000U) << 16) + 0x38000000U);
}

int16_t F32ToF16(float value) {
    const uint32_t bits = floatAsU32(value);
    if (!(bits << 1))
        return 0;
    return ((int16_t)(((((bits - 0x38000000U) << 4) >> 1) | (bits & 0x80000000U)) >> 16));
}

MotionNodeRuntime *MOTN_FindNode(int32_t nodeId, MotionNodeRuntime *nodes) {
    if (nodes) {
        for (; nodes->nodeId != -1; ++nodes) {
            if (nodes->nodeId == nodeId)
                return nodes;
        }
    }
    return nullptr;
}

SHEN_CONST MotnAnimationHeader *MOTN_GetDataForAnimId(uint16_t animationId) {
    const SHEN_BYTE *data;
    uint32_t index;
    uint32_t tableOffset;
    uint32_t dataOffset;
    uint32_t offset;
    uint32_t first;
    const MotnFileNode *file = g_baseMotionFile;
    do {
        first = file->firstAnimation;
        if (((uint32_t)(animationId)) > first && ((uint32_t)(file->endAnimation)) > ((uint32_t)(animationId)))
            goto found;
        file = file->next;
    } while (file);
    return 0;
found:
    index = animationId - 1 - first;
    data = ((const SHEN_BYTE *)(file->data));
    tableOffset = *((const uint32_t *)(data));
    dataOffset = *((const uint32_t *)(data + 8));
    offset = *((const uint32_t *)(data + tableOffset + index * 8U));
    return ((SHEN_CONST MotnAnimationHeader *)(data + offset + dataOffset));
}

MotnFileNode *MOTN_FindFileForAnimId(uint16_t animationId) {
    MotnFileNode *node = g_baseMotionFile;
    while (animationId <= node->firstAnimation || animationId >= node->endAnimation) {
        node = node->next;
        if (!node)
            return 0;
    }
    return node;
}

const SHEN_BYTE *MOTN_GetMarkerData(uint16_t animationId) {
    const SHEN_BYTE *data;
    uint32_t index;
    uint32_t tableOffset;
    uint32_t offset;
    uintptr_t result;
    uint32_t first;
    const MotnFileNode *file = g_baseMotionFile;
    do {
        first = file->firstAnimation;
        if (((uint32_t)(animationId)) > first && ((uint32_t)(file->endAnimation)) > ((uint32_t)(animationId)))
            goto found;
        file = file->next;
    } while (file);
    return 0;
found:
    index = animationId - 1 - first;
    data = ((const SHEN_BYTE *)(file->data));
    tableOffset = *((const uint32_t *)(data));
    offset = *((const uint32_t *)(data + tableOffset + index * 8U + 4));
    result = ((uintptr_t)(data)) + offset;
    return result ? ((const SHEN_BYTE *)(result)) : kEmptyMotionMarkerData;
}

