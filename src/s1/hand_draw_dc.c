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
        CHAR_RotateHierarchyXYZ(rotation->x, rotation->y, rotation->z);
    }
    return flags;
}

uint32_t HND_DrawPrimaryModel(HandModelWork *hand, float opacity) {
    Mt5Object *const model = hand->primaryRoot;
    if (!model)
        return 0;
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

void Recursive_RenderShadowCasters(Matrix4x4 *matrices, ShadowCaster *caster) {
    ShadowVolume *const volume = &caster->volume;
    const Vector3 *normals = ((const Vector3 *)(caster->sourceNormals));
    const Vector3 *source = ((const Vector3 *)(caster->sourceVertices));
    Vector3 *vertices = ((Vector3 *)(volume->vertices));
    ShadowFace *faces = ((ShadowFace *)(volume->faces));
#if SHENMUE_IS_S1
    int32_t index;
    if (caster->nodeId == -65)
        index = 0;
    else
        index = (&g_shadowMatrixIndices[0])[caster->nodeId];
    LoadMatrix(matrices + index);
    if (index == 0)
        Matrix4x4_RotateAroundZ_Wrapper(0x4000);
#else
    const int32_t matrixIndex = caster->nodeId == -65 ? 0 : (&g_shadowMatrixIndices[0])[caster->nodeId];
    int32_t index;
    LoadMatrix(matrices + matrixIndex);
    if (matrixIndex == 0)
        Matrix4x4_RotateAroundZ_Wrapper(0x4000);
#endif
    for (index = 0; index < volume->vertexCount; ++index)
        Matrix4x4_TransformPoint(source++, vertices++);
    for (index = 0; index < volume->faceCount; ++index)
        Matrix4x4_Transform(normals++, &(faces++)->normal);
    GetPreviousMatrix(nullptr);
    g_shadowCasterList[0] = volume;
    DrawShadowVolumes(g_shadowCasterList, &g_moveShadow);
    if (caster->child)
        Recursive_RenderShadowCasters(matrices, ((ShadowCaster *)(caster->child)));
    if (caster->sibling)
        Recursive_RenderShadowCasters(matrices, ((ShadowCaster *)(caster->sibling)));
}

void HND_DrawArmShadow(Character *character, int32_t side) {
    Vector3 position;
    Vector3 point;
    Vector3 direction;
    int32_t index;
    Matrix4x4 *matrices = HND_GetJointMatrices(character, side);
    if (!matrices)
        return;

    CHAR_GetPosition(character, &position);
    g_shadowStrength = 128;
    g_moveShadow.flags &= ~1U;
    g_shadowLength = 50.0f;
    for (index = 0; index < 32; ++index) {
        int32_t draw;
        uint32_t type;
        if (!(CHAR_GetLightMask(character) & (1 << index)) || GetLightEnabled(index) != 1)
            continue;

        type = GetLightBaseType(index);
        if (type == 2) {
            GetLightDirection(index, &point);
            Matrix4x4_Transform(&point, &point);
            njUnitVector(&point);
            g_shadowLightDirection.x = -point.x;
            g_shadowLightDirection.y = -point.y;
            g_shadowLightDirection.z = -point.z;
            g_moveShadow.flags &= ~1U;
            draw = 1;
        } else if (type == 3 || type == 4) {
            float distance;
            GetLightPosition(index, &point);
            direction.x = point.x - position.x;
            direction.y = point.y - position.y;
            direction.z = point.z - position.z;
            distance = SHEN_SQRT(SHEN_FMA(direction.z, direction.z, SHEN_FMA(direction.x, direction.x, direction.y * direction.y)));
            if (distance > CHAR_GetLightRadius(character)) {
                draw = 0;
            } else {
                Matrix4x4_Transform(&direction, &direction);
                njUnitVector(&direction);
                g_shadowLightDirection.x = direction.x;
                g_shadowLightDirection.y = direction.y;
                g_shadowLightDirection.z = direction.z;
                draw = 1;
            }
        } else {
            draw = 0;
        }
        if (draw) {
            ShadowCaster *const casters = g_armShadowCasters;
            Matrix4x4_Push(nullptr);
            Recursive_RenderShadowCasters(matrices, casters);
            Matrix4x4_Pop(1);
        }
    }
}

#endif
