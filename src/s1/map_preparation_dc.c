#include "shenmue_dc.h"
#include "s1/map_info_dc.h"
#include "s1/lighting_dc.h"
#include "s1/model_types_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/model_loader_dc.h"

uint32_t MT5_CountPreparationBytes(Mt5Object *node, uint32_t bytes) {
    if (node->mesh)
        bytes += ((MapMeshPrefix *)(node->mesh))->vertexCount * 4U;
    if (node->child)
        bytes = MT5_CountPreparationBytes(node->child, bytes);
    if (node->sibling)
        bytes = MT5_CountPreparationBytes(node->sibling, bytes);
    return bytes;
}

SHEN_BYTE *MT5_BindPreparation(Mt5Object *node, SHEN_BYTE *data) {
    if (node->mesh) {
        node->attachment = data;
        data += ((MapMeshPrefix *)(node->mesh))->vertexCount * 4U;
    }
    if (node->child)
        data = MT5_BindPreparation(node->child, data);
    if (node->sibling)
        data = MT5_BindPreparation(node->sibling, data);
    return data;
}

void *MT5_AllocatePreparation(Mt5Object *node) {
    const uint32_t bytes = MT5_CountPreparationBytes(node, 0);
    SHEN_BYTE *const data = ((SHEN_BYTE *)(HLib_AllocHeapMemBlock(bytes, MAP_PREPARATION)));
    if (data)
        MT5_BindPreparation(node, data);
    return data;
}

void MT5_PrelightNodeTree(Mt5Object *node) {
    do {
        if (node->sibling)
            Matrix4x4_Push(nullptr);
        if (node->transform) {
            LoadMatrix(&g_modelDrawBaseMatrix);
            Matrix4x4_Multiply(node->transform);
        } else {
            Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
            if (node->rotation.z)
                Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(node->rotation.z)));
            if (node->rotation.y)
                Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(node->rotation.y)));
            if (node->rotation.x)
                Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(node->rotation.x)));
            if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f)
                Matrix4x4_Scale(node->scale.x, node->scale.y, node->scale.z);
        }
        if (node->mesh) {
            ((MapMeshPrefix *)(node->mesh))->flags &= ~0x10U;
            if (node->attachment)
                LGHT_PrepareModelVertexColours(((BuiltInModel *)(node->mesh)), ((uint32_t *)(node->attachment)));
        }
        if (node->child)
            MT5_PrelightNodeTree(node->child);
        if (!node->sibling)
            return;
        Matrix4x4_Pop(1);
        node = node->sibling;
    } while (true);
}

void MT5_PrelightModel(Mt5Object *node) {
    if (node) {
        Matrix4x4_Push(nullptr);
        GetMatrix(&g_modelDrawBaseMatrix);
        MT5_PrelightNodeTree(node);
        Matrix4x4_Pop(1);
    }
}

void MT5_ClearPreparation(Mt5Object *node) {
    while (node) {
        if (node->mesh)
            ((MapMeshPrefix *)(node->mesh))->flags &= ~0x10U;
        if (node->child)
            MT5_ClearPreparation(node->child);
        node = node->sibling;
    }
}

#endif
