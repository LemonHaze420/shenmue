#include "s1/motion_model_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_dc.h"

void MOTN_ClearModelTransforms(Mt5Object *model) {
    if (!model)
        return;
    model->transform = nullptr;
    if (model->child)
        MOTN_ClearModelTransforms(model->child);
    if (model->sibling)
        MOTN_ClearModelTransforms(model->sibling);
}

#if SHENMUE_IS_DEMO

void MOTM_AccumulateModelNodePosition(Mt5Object *model, int32_t nodeId, Vector3 *position) {
    for (;;) {
        njTranslate(nullptr, model->position.x, model->position.y, model->position.z);
        if (model->kind == nodeId)
            GetTranslation(position);
        Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(model->rotation.z)));
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(model->rotation.y)));
        Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(model->rotation.x)));
        if (model->child)
            MOTM_AccumulateModelNodePosition(model->child, nodeId, position);
        if (!model->sibling)
            break;
        model = model->sibling;
    }
}

void MOTM_GetModelNodePosition(Character *character, int32_t nodeId, Vector3 *position) {
    Vector3i rotation;
    Mt5Object *const model = ((Mt5Object *)(character->attachmentControl));
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    CHAR_GetLocalPosition(character, position);

    CHAR_GetLocalRotation(character, &rotation);
    njTranslate(nullptr, position->x, position->y, position->z);
    Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(rotation.z)));
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(rotation.y)));
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(rotation.x)));
    MOTM_AccumulateModelNodePosition(model, nodeId, position);
    Matrix4x4_Pop(1);
}

#endif

#endif
