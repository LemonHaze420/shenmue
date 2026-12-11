#include "s1/character_model_position_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

void MT5_GetNodePosition(Mt5Object *model, int32_t nodeId, Vector3 *position) {
    for (;;) {
        njTranslate(nullptr, model->position.x, model->position.y, model->position.z);
        if (model->kind == nodeId)
            GetTranslation(position);
        Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(model->rotation.z)));
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(model->rotation.y)));
        Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(model->rotation.x)));
        if (model->child)
            MT5_GetNodePosition(model->child, nodeId, position);
        if (!model->sibling)
            return;
        model = model->sibling;
    }
}

void CHAR_GetModelNodeWorldPosition(Character *character, int32_t nodeId, Vector3 *position) {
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
    MT5_GetNodePosition(model, nodeId, position);
    Matrix4x4_Pop(1);
}

#endif
