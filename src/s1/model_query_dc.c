#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#if SHENMUE_IS_DEMO
Matrix4x4 g_modelQueryBaseMatrix;
#endif

static bool QueryNodeMatrix(Matrix4x4 *output, Mt5Object *root, Mt5Object *node) {
    if (root->sibling)
        Matrix4x4_Push(nullptr);
    if (root->transform) {
#if SHENMUE_IS_S1
        RestoreWorkMatrix();
#else
        LoadMatrix(&g_modelQueryBaseMatrix);
#endif
        Matrix4x4_Multiply(root->transform);
    } else {
        const Vector3 *vector = &root->position;
        njTranslate(nullptr, vector->x, vector->y, vector->z);
        Matrix4x4_RotateAroundZ_Wrapper(root->rotation.z);
        Matrix4x4_RotateAroundY_Wrapper(root->rotation.y);
        Matrix4x4_RotateAroundX_Wrapper(root->rotation.x);
        vector = &root->scale;
        Matrix4x4_Scale(vector->x, vector->y, vector->z);
    }
    GetMatrix(output);
    if (root == node) {
        if (root->sibling)
            Matrix4x4_Pop(1);
        return true;
    }
    if (root->child && QueryNodeMatrix(output, root->child, node) == 1) {
        if (root->sibling)
            Matrix4x4_Pop(1);
        return true;
    }
    if (root->sibling) {
        Matrix4x4_Pop(1);
        if (QueryNodeMatrix(output, root->sibling, node) == 1)
            return true;
    }
    return false;
}

void MT5_GetNodeMatrix(Matrix4x4 *output, Mt5Object *root, Mt5Object *node) {
    Matrix4x4_Push(nullptr);
#if SHENMUE_IS_S1
    SaveWorkMatrix();
#else
    GetMatrix(&g_modelQueryBaseMatrix);
#endif
    QueryNodeMatrix(output, root, node);
    Matrix4x4_Pop(1);
}

#endif
