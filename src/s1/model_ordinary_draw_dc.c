#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1) && !defined(SHENMUE_S1_SHC)
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#endif


void MT5_DrawOrdinaryHierarchyOpaque(Mt5Object *node) {
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
#endif
    if (!node)
        return;
    GetMatrix(&g_modelDrawBaseMatrix);
    PushGraphicsWorkspace();
    MT5_DrawOrdinaryNodeTree(node);
    LoadMatrix(&g_modelDrawBaseMatrix);
    PopGraphicsWorkspace();
}

void MT5_DrawOrdinaryOpaque(Mt5Object *node) {
    Mt5Object *sibling;
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
#endif
    if (!node)
        return;
    sibling = node->sibling;
    node->sibling = nullptr;
    GetMatrix(&g_modelDrawBaseMatrix);
    PushGraphicsWorkspace();
    MT5_DrawOrdinaryNodeTree(node);
    LoadMatrix(&g_modelDrawBaseMatrix);
    node->sibling = sibling;
    PopGraphicsWorkspace();
}

void MT5_DrawOrdinaryTransparent(Mt5Object *node, float opacity) {
    Mt5Object *sibling;
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission || !node || !(opacity > 1e-05f))
        return;
#else
    if (!node || opacity == 0.0f)
        return;
#endif
    if (opacity == 1.0f) {
        MT5_DrawOrdinaryOpaque(node);
        return;
    }
    sibling = node->sibling;
    node->sibling = nullptr;
    GetMatrix(&g_modelDrawBaseMatrix);
    PushGraphicsWorkspace();
    MT5_DrawOrdinaryNodeTreeAlpha(node, opacity);
    LoadMatrix(&g_modelDrawBaseMatrix);
    node->sibling = sibling;
    PopGraphicsWorkspace();
}

#if SHENMUE_IS_S1
void MT5_NoOp_0(void) {
}
#endif

void MT5_DrawOrdinaryNodeTree(Mt5Object *node) {
    if (node->sibling) {
        PushGraphicsWorkspace();
        Matrix4x4_Push(nullptr);
    }
    if (node->transform) {
        LoadMatrix(&g_modelDrawBaseMatrix);
        MATRIX_CALL(Multiply)(node->transform);
    } else {
        Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
        if (node->rotation.z)
            MATRIX_CALL(RotateAroundZ_Wrapper)(((uint16_t)(node->rotation.z)));
        if (node->rotation.y)
            MATRIX_CALL(RotateAroundY_Wrapper)(((uint16_t)(node->rotation.y)));
        if (node->rotation.x)
            MATRIX_CALL(RotateAroundX_Wrapper)(((uint16_t)(node->rotation.x)));
    }
    if (node->mesh)
        DrawLitModel(node->mesh);
    if (node->child)
        MT5_DrawOrdinaryNodeTree(node->child);
    if (node->sibling) {
        PopGraphicsWorkspace();
        MATRIX_CALL(Pop)(1);
        MT5_DrawOrdinaryNodeTree(node->sibling);
    }
}

void MT5_DrawOrdinaryNodeTreeAlpha(Mt5Object *node, float opacity) {
    if (node->sibling) {
        PushGraphicsWorkspace();
        Matrix4x4_Push(nullptr);
    }
    if (node->transform) {
        LoadMatrix(&g_modelDrawBaseMatrix);
        MATRIX_CALL(Multiply)(node->transform);
    } else {
        Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
        if (node->rotation.z)
            MATRIX_CALL(RotateAroundZ_Wrapper)(((uint16_t)(node->rotation.z)));
        if (node->rotation.y)
            MATRIX_CALL(RotateAroundY_Wrapper)(((uint16_t)(node->rotation.y)));
        if (node->rotation.x)
            MATRIX_CALL(RotateAroundX_Wrapper)(((uint16_t)(node->rotation.x)));
    }
    if (node->mesh)
        DrawLitModelAlpha(node->mesh, opacity);
    if (node->child)
        MT5_DrawOrdinaryNodeTreeAlpha(node->child, opacity);
    if (node->sibling) {
        PopGraphicsWorkspace();
        MATRIX_CALL(Pop)(1);
        MT5_DrawOrdinaryNodeTreeAlpha(node->sibling, opacity);
    }
}

#endif
