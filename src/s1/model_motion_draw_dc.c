#include "shenmue_dc.h"
#include "s1/model_loader_dc.h"

#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT) || SHENMUE_IS_DEMO

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#endif

#define MOTM_MATRIX(name) Matrix4x4_##name

Matrix4x4 g_motionDrawBaseMatrix = SHEN_ZERO;

void MOTM_DrawHuman(void *model, float opacity) {
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
#endif
    if (!model || opacity == 0.0f)
        return;
    if (opacity != 1.0f) {
        MOTM_DrawPlayerHuman(model, opacity);
        return;
    }
    GetMatrix(&g_motionDrawBaseMatrix);
    ResetGraphicsWorkspace();
    MOTM_DrawNodeTree(((Mt5Object *)(model)));
    LoadMatrix(&g_motionDrawBaseMatrix);
}

void MOTM_DrawNodeNullsub(Mt5Object *node, float opacity) {
    (void)node;
    (void)opacity;
}

#if SHENMUE_IS_DEMO
void MOTM_NoOp_4(void) {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void MOTM_NoOp_2(void) {
}
#endif

void MOTM_DrawNodeTree(Mt5Object *node) {
    uint32_t flags;
    if (node->sibling) {
        PushGraphicsWorkspace();
        Matrix4x4_Push(nullptr);
    }
    if (node->transform) {
        LoadMatrix(&g_motionDrawBaseMatrix);
        MOTM_MATRIX(Multiply)(node->transform);
    } else {
        Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
        if (node->rotation.z)
            MOTM_MATRIX(RotateAroundZ_Wrapper)(((uint16_t)(node->rotation.z)));
        if (node->rotation.y)
            MOTM_MATRIX(RotateAroundY_Wrapper)(((uint16_t)(node->rotation.y)));
        if (node->rotation.x)
            MOTM_MATRIX(RotateAroundX_Wrapper)(((uint16_t)(node->rotation.x)));
    }
    flags = 0;
    if (node->kind < kMotionSpecialNodeBase)
        flags = kMotionNodeDrawCallbacks[kMotionSpecialNodeBase - node->kind](node, 1.0f);
    if (!(flags & MNDF_SkipMesh) && node->mesh)
        DrawLitModel(node->mesh);
    if (node->child && !(flags & MNDF_SkipChild))
        MOTM_DrawNodeTree(node->child);
    if (node->sibling) {
        MOTM_MATRIX(Pop)(1);
        PopGraphicsWorkspace();
        if (!(flags & MNDF_SkipSibling))
            MOTM_DrawNodeTree(node->sibling);
    }
}

void MOTM_NoOp_0(void) {
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void MOTM_NoOp_3(void) {
}
#endif

void MOTM_DrawNodeTreeAlpha(Mt5Object *node, float opacity) {
    uint32_t flags;
    if (node->sibling) {
        PushGraphicsWorkspace();
        Matrix4x4_Push(nullptr);
    }
    if (node->transform) {
        LoadMatrix(&g_motionDrawBaseMatrix);
        MOTM_MATRIX(Multiply)(node->transform);
    } else {
        Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
        if (node->rotation.z)
            MOTM_MATRIX(RotateAroundZ_Wrapper)(((uint16_t)(node->rotation.z)));
        if (node->rotation.y)
            MOTM_MATRIX(RotateAroundY_Wrapper)(((uint16_t)(node->rotation.y)));
        if (node->rotation.x)
            MOTM_MATRIX(RotateAroundX_Wrapper)(((uint16_t)(node->rotation.x)));
    }
    flags = 0;
    if (node->kind < kMotionSpecialNodeBase)
        flags = kMotionNodeDrawCallbacks[kMotionSpecialNodeBase - node->kind](node, opacity);
    if (!(flags & MNDF_SkipMesh) && node->mesh)
        DrawLitModelAlpha(node->mesh, opacity);
    if (node->child && !(flags & MNDF_SkipChild))
        MOTM_DrawNodeTreeAlpha(node->child, opacity);
    if (node->sibling) {
        MOTM_MATRIX(Pop)(1);
        PopGraphicsWorkspace();
        if (!(flags & MNDF_SkipSibling))
            MOTM_DrawNodeTreeAlpha(node->sibling, opacity);
    }
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const MotionNodeDrawCallback kMotionNodeDrawCallbacks[15] = {((MotionNodeDrawCallback)(MOTM_DrawNodeNullsub)), HND_DrawBodyNode, HND_DrawBodyNode,
    FACE_DrawBodyNode, FACE_DrawBodyNode, FACE_DrawBodyNode, hmdlDrawSkinnedNode, hmdlDrawSkinnedNode, hmdlDrawSkinnedNode, hmdlDrawSkinnedNode,
    hmdlDrawSkinnedNode, hmdlDrawSkinnedNode, hmdlDrawSkinnedNode, hmdlDrawSkinnedNode, hmdlDrawSkinnedNode};
#endif
#endif
