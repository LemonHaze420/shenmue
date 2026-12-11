#include "s1/fight_pose_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/initialization_dc.h"


#if SHENMUE_IS_S1

static void DrawBlurNodeTree(Mt5Object *node) {
    if (node->sibling) {
        Matrix4x4_Push(nullptr);
        PushGraphicsWorkspace();
    }
    if (node->transform) {
        LoadMatrix(&g_modelDrawBaseMatrix);
        MATRIX_CALL(Multiply)(node->transform);
    } else {
        njTranslate(nullptr, node->position.x, node->position.y, node->position.z);
        if (node->rotation.z)
            njRotateZ(nullptr, node->rotation.z);
        if (node->rotation.y)
            njRotateY(nullptr, node->rotation.y);
        if (node->rotation.x)
            njRotateX(nullptr, node->rotation.x);
        if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f)
            njScale(nullptr, node->scale.x, node->scale.y, node->scale.z);
    }
    if (node->mesh)
        DrawLitModel(node->mesh);
    if (node->child)
        DrawBlurNodeTree(node->child);
    if (node->sibling) {
        MATRIX_CALL(Pop)(1);
        PopGraphicsWorkspace();
        DrawBlurNodeTree(node->sibling);
    }
}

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

#endif
