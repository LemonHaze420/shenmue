#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

void SubmitCycleForDrawing(Mt5Object *node) {
top:
    if (node->sibling)
        Matrix4x4_Push(nullptr);
    if (node->transform) {
        LoadMatrix(&g_modelDrawBaseMatrix);
        Matrix4x4_Multiply(node->transform);
    } else {
        {
            const Vector3 *const position = &node->position;
            Matrix4x4_preTranslate(position->x, position->y, position->z);
        }
        if (node->rotation.z)
            Matrix4x4_RotateAroundZ_Wrapper(node->rotation.z);
        if (node->rotation.y)
            Matrix4x4_RotateAroundY_Wrapper(node->rotation.y);
        if (node->rotation.x)
            Matrix4x4_RotateAroundX_Wrapper(node->rotation.x);
        {
            const Vector3 *const scale = &node->scale;
            if (scale->x != 1.0f || scale->y != 1.0f || scale->z != 1.0f) {
                const Vector3 *const applied = &node->scale;
                Matrix4x4_Scale(applied->x, applied->y, applied->z);
            }
        }
    }
    if (node->mesh) {
        if (node->attachment)
            DrawBuiltInModelWithContext(node->mesh, node->attachment);
        else
            DrawBuiltInModel(node->mesh);
    }
    if (node->child)
        SubmitCycleForDrawing(node->child);
    if (!node->sibling)
        return;
    Matrix4x4_Pop(1);
    node = node->sibling;
    goto top;
}

void SubmitCycleModel(Mt5Object *node) {
    if (!node)
        return;
    Matrix4x4_Push(nullptr);
    GetMatrix(&g_modelDrawBaseMatrix);
    SubmitCycleForDrawing(node);
    Matrix4x4_Pop(1);
}

#endif
