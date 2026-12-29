#include "shenmue_dc.h"
#include "s1/task/char_hand_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#include "common/matrix_stack_dc.h"
#include "s1/task/char_dc.h"
#include "s1/shadow_volume_dc.h"
#include "s1/lighting_dc.h"
#include <mathf.h>
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"

ShadowVolume *g_shadowCasterList[2] = SHEN_ZERO;
void *g_handNodeRight = nullptr;
void *g_handNodeLeft = nullptr;

uint32_t HND_DrawBodyNode(Mt5Object *node, float opacity) {
    uint32_t flags = 0;
    if (node->kind == -66 && g_handNodeLeft) {
        {
            HandModelWork *const hand = ((HandModelWork *)(g_handNodeLeft));
            if (hand->renderMode > 0 && HND_DrawPrimaryModel(hand, opacity))
                flags = 3;
        }
        {
            HandModelWork *const hand = ((HandModelWork *)(g_handNodeLeft));
            if (hand->renderMode < 0 && HND_DrawSecondaryModel(hand, opacity))
                flags = 3;
        }
    }
    if (node->kind == -65 && g_handNodeRight) {
        {
            HandModelWork *const hand = ((HandModelWork *)(g_handNodeRight));
            if (hand->renderMode > 0 && HND_DrawPrimaryModel(hand, opacity))
                flags = 3;
        }
        {
            HandModelWork *const hand = ((HandModelWork *)(g_handNodeRight));
            if (hand->renderMode < 0 && HND_DrawSecondaryModel(hand, opacity))
                flags = 3;
        }
    }
    if (!flags) {
        const Vector3i *const rotation = &node->rotation;
        Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
    }
    return flags;
}

uint32_t HND_DrawPrimaryModel(HandModelWork *hand, float opacity) {
    Mt5Object *const model = hand->primaryRoot;
    if (model) {
        ((BuiltInModel *)(model->mesh))->vertices = hand->animation.deformedVertices;
        Matrix4x4_Push(nullptr);
        PushGraphicsWorkspace();
#if SHENMUE_IS_S1
        if (opacity > 0.999999f)
            MT5_DrawOrdinaryOpaque(model);
        else if (opacity > 1e-06f)
            MT5_DrawOrdinaryTransparent(model, opacity);
#else
        if (opacity == 1.0f)
            MT5_DrawOrdinaryOpaque(model);
        else if (opacity != 0.0f)
            MT5_DrawOrdinaryTransparent(model, opacity);
#endif
        Matrix4x4_Pop(1);
        PopGraphicsWorkspace();
        return 1;
    }
    return 0;
}

uint32_t HND_DrawSecondaryModel(HandModelWork *hand, float opacity) {
    Mt5Object *const model = hand->secondaryRoot;
    if (model) {
        Matrix4x4_Push(nullptr);
        PushGraphicsWorkspace();
#if SHENMUE_IS_S1
        if (opacity > 0.999999f)
            MT5_DrawOrdinaryOpaque(model);
        else if (opacity > 1e-06f)
            MT5_DrawOrdinaryTransparent(model, opacity);
#else
        if (opacity == 1.0f)
            MT5_DrawOrdinaryOpaque(model);
        else if (opacity != 0.0f)
            MT5_DrawOrdinaryTransparent(model, opacity);
#endif
        Matrix4x4_Pop(1);
        PopGraphicsWorkspace();
        return 1;
    }
    return 0;
}

const SHEN_ARRAY(int8_t, 40, g_shadowMatrixIndices) = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
#include "s1/hand_shadow_dc.inc"
#endif
#endif
