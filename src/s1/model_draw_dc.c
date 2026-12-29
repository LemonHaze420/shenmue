#include "shenmue_dc.h"
#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"


Matrix4x4 g_modelDrawBaseMatrix = SHEN_ZERO;
Matrix4x4 g_legacyModelDrawBaseMatrix = SHEN_ZERO;

void MT5_DrawLegacyNodeTree(Mt5Object *node) {
    if (node->sibling) {
        PushGraphicsWorkspace();
        Matrix4x4_Push(nullptr);
    }
    if (node->transform) {
        LoadMatrix(&g_legacyModelDrawBaseMatrix);
        Matrix4x4_Multiply(node->transform);
    } else {
        Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
        if (node->rotation.z)
            njRotateZ(nullptr, ((int16_t)(node->rotation.z)));
        if (node->rotation.y)
            njRotateY(nullptr, ((int16_t)(node->rotation.y)));
        if (node->rotation.x)
            njRotateX(nullptr, ((int16_t)(node->rotation.x)));
    }
    if (node->mesh)
        DrawLitModel(node->mesh);
    if (node->child)
        MT5_DrawLegacyNodeTree(node->child);
    if (node->sibling) {
        PopGraphicsWorkspace();
        Matrix4x4_Pop(1);
        MT5_DrawLegacyNodeTree(node->sibling);
    }
}

void MT5_DrawLegacyOpaque(Mt5Object *node) {
    if (!node)
        return;
    {
Mt5Object *const sibling = node->sibling;
    node->sibling = nullptr;
    GetMatrix(&g_legacyModelDrawBaseMatrix);
    PushGraphicsWorkspace();
    MT5_DrawLegacyNodeTree(node);
    node->sibling = sibling;
    LoadMatrix(&g_legacyModelDrawBaseMatrix);
    PopGraphicsWorkspace();

}
}

void MT5_DrawLegacyNodeTreeAlpha(Mt5Object *node, float opacity) {
    if (node->sibling) {
        PushGraphicsWorkspace();
        Matrix4x4_Push(nullptr);
    }
    if (node->transform) {
        LoadMatrix(&g_legacyModelDrawBaseMatrix);
        Matrix4x4_Multiply(node->transform);
    } else {
        Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
        if (node->rotation.z)
            njRotateZ(nullptr, ((int16_t)(node->rotation.z)));
        if (node->rotation.y)
            njRotateY(nullptr, ((int16_t)(node->rotation.y)));
        if (node->rotation.x)
            njRotateX(nullptr, ((int16_t)(node->rotation.x)));
    }
    if (node->mesh)
        DrawLitModelAlpha(node->mesh, opacity);
    if (node->child)
        MT5_DrawLegacyNodeTreeAlpha(node->child, opacity);
    if (node->sibling) {
        PopGraphicsWorkspace();
        Matrix4x4_Pop(1);
        MT5_DrawLegacyNodeTreeAlpha(node->sibling, opacity);
    }
}

void MT5_DrawLegacyTransparent(Mt5Object *node, float opacity) {
    if (!node || opacity == 0.0f)
        return;
    if (opacity == 1.0f) {
        MT5_DrawLegacyOpaque(node);
        return;
    }
    {
Mt5Object *const sibling = node->sibling;
    node->sibling = nullptr;
    GetMatrix(&g_legacyModelDrawBaseMatrix);
    PushGraphicsWorkspace();
    MT5_DrawLegacyNodeTreeAlpha(node, opacity);
    node->sibling = sibling;
    LoadMatrix(&g_legacyModelDrawBaseMatrix);
    PopGraphicsWorkspace();

}
}

void MT5_DrawLegacyTreeOpaque(Mt5Object *node) {
    if (!node)
        return;
    GetMatrix(&g_legacyModelDrawBaseMatrix);
    PushGraphicsWorkspace();
    MT5_DrawLegacyNodeTree(node);
    LoadMatrix(&g_legacyModelDrawBaseMatrix);
    PopGraphicsWorkspace();
}

void MT5_DrawLegacyTreeTransparent(void *model, float opacity) {
    Mt5Object *const node = ((Mt5Object *)(model));
    if (!node || opacity == 0.0f)
        return;
    if (opacity == 1.0f) {
        MT5_DrawLegacyTreeOpaque(node);
        return;
    }
    GetMatrix(&g_legacyModelDrawBaseMatrix);
    PushGraphicsWorkspace();
    MT5_DrawLegacyNodeTreeAlpha(node, opacity);
    LoadMatrix(&g_legacyModelDrawBaseMatrix);
    PopGraphicsWorkspace();
}

void MT5_DrawOrdinaryHierarchyTransparent(Mt5Object *node, float opacity) {
    if (!node || opacity == 0.0f)
        return;
    if (opacity == 1.0f) {
        MT5_DrawOrdinaryHierarchyOpaque(node);
        return;
    }
    GetMatrix(&g_modelDrawBaseMatrix);
    PushGraphicsWorkspace();
    MT5_DrawOrdinaryNodeTreeAlpha(node, opacity);
    LoadMatrix(&g_modelDrawBaseMatrix);
    PopGraphicsWorkspace();
}

#if !defined(SHENMUE_S1_SHC)
void MT5_DrawAnimatedOpaque(void *model, float unused) {
    if (!model)
        return;
    Matrix4x4_Push(nullptr);
    GetMatrix(&g_modelDrawBaseMatrix);
    MT5_DrawBuiltInNodeTree(((Mt5Object *)(model)));
    Matrix4x4_Pop(1);
}

void MT5_DrawAnimatedTransparent(void *model, float opacity) {
    if (!model || opacity == 0.0f)
        return;
    if (opacity == 1.0f) {
        MT5_DrawAnimatedOpaque(model, opacity);
        return;
    }
    GetMatrix(&g_modelDrawBaseMatrix);
    PushGraphicsWorkspace();
    MT5_DrawNodeTreeAlpha(((Mt5Object *)(model)), opacity);
    LoadMatrix(&g_modelDrawBaseMatrix);
    PopGraphicsWorkspace();
}
#endif

#endif
