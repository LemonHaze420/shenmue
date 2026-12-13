#include "shenmue_dc.h"
#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/task/char_retail_dc.h"
#endif
#include <mathf.h>


#if SHENMUE_IS_S1
Matrix4x4 g_characterModelDrawBaseMatrix = SHEN_ZERO;
#endif

static void TransformCharacterModelNode(Mt5Object *node, bool scale) {
    if (node->transform) {
#if SHENMUE_IS_S1
        LoadMatrix(&g_characterModelDrawBaseMatrix);
#else
        LoadMatrix(&g_modelDrawBaseMatrix);
#endif
        MATRIX_CALL(Multiply)(node->transform);
    } else {
        njTranslate(nullptr, node->position.x, node->position.y, node->position.z);
        if (node->rotation.z)
            njRotateZ(nullptr, ((int16_t)(((uint16_t)(node->rotation.z)))));
        if (node->rotation.y)
            njRotateY(nullptr, ((int16_t)(((uint16_t)(node->rotation.y)))));
        if (node->rotation.x)
            njRotateX(nullptr, ((int16_t)(((uint16_t)(node->rotation.x)))));
        if (scale && (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f))
            njScale(nullptr, node->scale.x, node->scale.y, node->scale.z);
    }
}

#if SHENMUE_IS_S1

static void DrawAnimatedModelNodeTree(Mt5Object *node) {
    Matrix4x4 matrix;
    if (node->sibling) {
        PushGraphicsWorkspace();
        Matrix4x4_Push(nullptr);
    }
    TransformCharacterModelNode(node, true);

    GetMatrix(&matrix);
    if (SHEN_FABS((matrix.rows[0].x + matrix.rows[1].y) + matrix.rows[2].z) != 0.0f && node->mesh)
        DrawLitModel(node->mesh);
    if (node->child)
        DrawAnimatedModelNodeTree(node->child);
    if (node->sibling) {
        PopGraphicsWorkspace();
        MATRIX_CALL(Pop)(1);
        DrawAnimatedModelNodeTree(node->sibling);
    }
}

static void DrawAnimatedModelNodeTreeAlpha(Mt5Object *node, float opacity) {
    Matrix4x4 matrix;
    if (node->sibling) {
        PushGraphicsWorkspace();
        Matrix4x4_Push(nullptr);
    }
    TransformCharacterModelNode(node, true);

    GetMatrix(&matrix);
    if (SHEN_FABS((matrix.rows[0].x + matrix.rows[1].y) + matrix.rows[2].z) != 0.0f && node->mesh)
        DrawLitModelAlpha(node->mesh, opacity);
    if (node->child)
        DrawAnimatedModelNodeTreeAlpha(node->child, opacity);
    if (node->sibling) {
        PopGraphicsWorkspace();
        MATRIX_CALL(Pop)(1);
        DrawAnimatedModelNodeTreeAlpha(node->sibling, opacity);
    }
}
#endif


static void CopyModelTransformsRecursive(Mt5Object *source, Mt5Object *destination);

void MT5_CopyModelTransforms(Mt5Object *source, Mt5Object *destination) {
    if (source && destination && source != destination)
        CopyModelTransformsRecursive(source, destination);
}

void MT5_DrawOpaque(void *model, float unused1) {
    Mt5Object *node;
    Mt5Object *sibling;
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
#endif
    node = ((Mt5Object *)(model));
    if (!node)
        return;
    sibling = node->sibling;
    node->sibling = nullptr;
#if SHENMUE_IS_S1
    GetMatrix(&g_characterModelDrawBaseMatrix);
#else
    GetMatrix(&g_modelDrawBaseMatrix);
#endif
    PushGraphicsWorkspace();
    MT5_DrawNodeTree(node);
    node->sibling = sibling;
#if SHENMUE_IS_S1
    LoadMatrix(&g_characterModelDrawBaseMatrix);
#else
    LoadMatrix(&g_modelDrawBaseMatrix);
#endif
    PopGraphicsWorkspace();
}

void MT5_DrawTransparent(void *model, float opacity) {
    Mt5Object *node;
    Mt5Object *sibling;
    node = ((Mt5Object *)(model));
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission || !node || !(opacity > 1e-05f))
        return;
#else
    if (!node || opacity == 0.0f)
        return;
#endif
    if (opacity == 1.0f) {
        MT5_DrawOpaque(node, opacity);
        return;
    }
    sibling = node->sibling;
    node->sibling = nullptr;
#if SHENMUE_IS_S1
    GetMatrix(&g_characterModelDrawBaseMatrix);
#else
    GetMatrix(&g_modelDrawBaseMatrix);
#endif
    PushGraphicsWorkspace();
    MT5_DrawNodeTreeAlpha(node, opacity);
    node->sibling = sibling;
#if SHENMUE_IS_S1
    LoadMatrix(&g_characterModelDrawBaseMatrix);
#else
    LoadMatrix(&g_modelDrawBaseMatrix);
#endif
    PopGraphicsWorkspace();
}

static void CopyModelTransformsRecursive(Mt5Object *source, Mt5Object *destination) {
    if (destination->kind != -1) {
        Mt5Object *const node = shenGetNodeByChildIdx(source, destination->kind);
        if (node)
            destination->transform = node->transform;
    }
    if (destination->child)
        CopyModelTransformsRecursive(source, destination->child);
    if (destination->sibling)
        CopyModelTransformsRecursive(source, destination->sibling);
}

void MT5_DrawBuiltInNodeTree(Mt5Object *node) {
    if (node->sibling)
        Matrix4x4_Push(nullptr);
    if (node->transform) {
        LoadMatrix(&g_modelDrawBaseMatrix);
        MATRIX_CALL(Multiply)(node->transform);
    } else {
        MATRIX_CALL(preTranslate)(node->position.x, node->position.y, node->position.z);
        if (node->rotation.z)
            MATRIX_CALL(RotateAroundZ_Wrapper)(node->rotation.z);
        if (node->rotation.y)
            MATRIX_CALL(RotateAroundY_Wrapper)(node->rotation.y);
        if (node->rotation.x)
            MATRIX_CALL(RotateAroundX_Wrapper)(node->rotation.x);
        if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f)
            njScale(nullptr, node->scale.x, node->scale.y, node->scale.z);
    }
    if (node->mesh)
        DrawBuiltInModel(node->mesh);
    if (node->child)
        MT5_DrawBuiltInNodeTree(node->child);
    if (node->sibling) {
        MATRIX_CALL(Pop)(1);
        MT5_DrawBuiltInNodeTree(node->sibling);
    }
}

void MT5_DrawBuiltInOpaque(Mt5Object *node) {
    Mt5Object *sibling;
#if SHENMUE_IS_S1
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
#endif
    if (!node)
        return;
    sibling = node->sibling;
    node->sibling = nullptr;
    Matrix4x4_Push(nullptr);
    MT5_DrawBuiltInNodeTree(node);
    MATRIX_CALL(Pop)(1);
    node->sibling = sibling;
}

void MT5_DrawNodeTree(Mt5Object *node) {
    if (node->sibling) {
        PushGraphicsWorkspace();
        Matrix4x4_Push(nullptr);
    }
    TransformCharacterModelNode(node, SHENMUE_IS_DEMO);
    if (node->mesh)
        DrawLitModel(node->mesh);
    if (node->child)
        MT5_DrawNodeTree(node->child);
    if (node->sibling) {
        PopGraphicsWorkspace();
        MATRIX_CALL(Pop)(1);
        MT5_DrawNodeTree(node->sibling);
    }
}

void MT5_DrawNodeTreeAlpha(Mt5Object *node, float opacity) {
    if (node->sibling) {
        PushGraphicsWorkspace();
        Matrix4x4_Push(nullptr);
    }
    TransformCharacterModelNode(node, SHENMUE_IS_DEMO);
    if (node->mesh)
        DrawLitModelAlpha(node->mesh, opacity);
    if (node->child)
        MT5_DrawNodeTreeAlpha(node->child, opacity);
    if (node->sibling) {
        PopGraphicsWorkspace();
        MATRIX_CALL(Pop)(1);
        MT5_DrawNodeTreeAlpha(node->sibling, opacity);
    }
}

#if SHENMUE_IS_S1

void MT5_DrawAnimatedSingleOpaque(Mt5Object *node) {
    Mt5Object *sibling;
#if defined(SHENMUE_TARGET_S1_DC_JP)
    if (!node)
#else
    if (!g_framePresentationPermission || !node)
#endif
        return;
    sibling = node->sibling;
    node->sibling = nullptr;
    GetMatrix(&g_characterModelDrawBaseMatrix);
    PushGraphicsWorkspace();
    DrawAnimatedModelNodeTree(node);
    node->sibling = sibling;
    LoadMatrix(&g_characterModelDrawBaseMatrix);
    PopGraphicsWorkspace();
}

#if SHENMUE_IS_S1
void MT5_NoOp_1(void) {
}
#endif

#if SHENMUE_IS_S1
void MT5_NoOp_2(void) {
}
#endif

void MT5_DrawAnimatedOpaque(void *model, float unused1) {
#if defined(SHENMUE_TARGET_S1_DC_JP)
    if (!model)
#else
    if (!g_framePresentationPermission || !model)
#endif
        return;
    Matrix4x4_Push(nullptr);
    GetMatrix(&g_characterModelDrawBaseMatrix);
    DrawAnimatedModelNodeTree(((Mt5Object *)(model)));
    MATRIX_CALL(Pop)(1);
}

void MT5_DrawAnimatedTransparent(void *model, float opacity) {
    if (!g_framePresentationPermission || !model || opacity == 0.0f)
        return;
    if (opacity == 1.0f) {
        MT5_DrawAnimatedOpaque(model, opacity);
        return;
    }
    GetMatrix(&g_characterModelDrawBaseMatrix);
    PushGraphicsWorkspace();
    DrawAnimatedModelNodeTreeAlpha(((Mt5Object *)(model)), opacity);
    LoadMatrix(&g_characterModelDrawBaseMatrix);
    PopGraphicsWorkspace();
}

void CharacterHandler_DrawSubmitAndScale(void *model, float unused1) {
    if (!g_framePresentationPermission || !model)
        return;
    GetMatrix(&g_characterModelDrawBaseMatrix);
    PushGraphicsWorkspace();
    MT5_DrawNodeTree(((Mt5Object *)(model)));
    LoadMatrix(&g_characterModelDrawBaseMatrix);
    PopGraphicsWorkspace();
}

void CharacterHandler_AlphaDraw(void *model, float opacity) {
    if (!g_framePresentationPermission || !model || opacity == 0.0f)
        return;
    if (opacity == 1.0f) {
        CharacterHandler_DrawSubmitAndScale(model, opacity);
        return;
    }
    GetMatrix(&g_characterModelDrawBaseMatrix);
    PushGraphicsWorkspace();
    MT5_DrawNodeTreeAlpha(((Mt5Object *)(model)), opacity);
    LoadMatrix(&g_characterModelDrawBaseMatrix);
    PopGraphicsWorkspace();
}
#endif

#endif
