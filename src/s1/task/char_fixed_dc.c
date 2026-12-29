#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
Matrix4x4 g_transformComposeScratch = SHEN_ZERO;

void Matrix4x4_TransformMatrixAndCalculateEulerAngles(const Matrix4x4 *transform, Vector3 *position, Vector3i *rotation) {
    Matrix4x4 saved;
    GetMatrix(&saved);
    LoadMatrix(transform);
    TranslateCurrent(position->x, position->y, position->z);
    CHAR_RotateHierarchyXYZ(rotation->x, rotation->y, rotation->z);
    GetMatrix(&g_transformComposeScratch);
    LoadMatrix(&saved);
    position->x = g_transformComposeScratch.rows[3].x;
    position->y = g_transformComposeScratch.rows[3].y;
    position->z = g_transformComposeScratch.rows[3].z;
    Matrix4x4_ExtractEulerAngles(&g_transformComposeScratch, rotation);
}
#endif

void FIXO_Allocate(Character *character) {
    FixedObjectWork *const work = ((FixedObjectWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_FIXO), sizeof(FixedObjectWork), nullptr)));
    work->state = 0;
    work->flags = 0;
    work->attachmentPosition.x = 0.0f;
    work->attachmentPosition.y = 0.0f;
    work->attachmentPosition.z = 0.0f;
    work->attachmentRotation.x = 0;
    work->attachmentRotation.y = 0;
    work->attachmentRotation.z = 0;
    SetHeapMemoryDrawCallback(character, SHEN_NAME_VALUE(COMPONENT_FIXO), FIXO_Callback);
}

void FIXO_Callback(Character *character, void *payload) {
    const Matrix4x4 *source;
    Matrix4x4 fallback;
    Vector3 position;
    Vector3i rotation;
    FixedObjectWork *const work = ((FixedObjectWork *)(payload));
    if (!work->state)
        return;

    if (work->state == 2) {
        source = ((const Matrix4x4 *)(work->sourceNodeOrMatrix));
    } else {
        source = nullptr;
        if (work->state == 1 && MOTM_HasComponent(work->owner))
            source = GetTransformForFACE_ForSpecificChara(work->owner, ((int32_t)(work->sourceNodeOrMatrix)));
        if (!source) {
#if SHENMUE_IS_S1
            PushUnitMatrix();
#else
            Matrix4x4_Push(nullptr);
            njUnitMatrix(nullptr);
#endif
            TransformCharacterHierarchyZYX(CHAR_GetTransformNode(work->owner));
            GetMatrix(&fallback);
            Matrix4x4_Pop(1);
            source = &fallback;
        }
    }

    if ((int16_t)work->flags & 1) {
        Matrix4x4_Push(source);
        TranslateCurrent(work->position.x, work->position.y, work->position.z);
        CHAR_RotateHierarchyXYZ(work->rotation.x, work->rotation.y, work->rotation.z);
        TranslateCurrent(work->offsetPosition.x, work->offsetPosition.y, work->offsetPosition.z);
        CHAR_RotateHierarchyXYZ(work->offsetRotation.x, work->offsetRotation.y, work->offsetRotation.z);
        GetMatrix(&fallback);
        GetTranslation(&position);
        Matrix4x4_Pop(1);
        Matrix4x4_ExtractEulerAngles(&fallback, &rotation);
    } else {
        position = work->position;
        rotation = work->rotation;
        Matrix4x4_TransformMatrixAndCalculateEulerAngles(source, &(position), &(rotation));
    }
    if (work->owner)
        character->renderOpacity = work->owner->renderOpacity;
    CHAR_SetWorldPosition(character, &position);
    CHAR_SetWorldRotation(character, &rotation);
#if SHENMUE_IS_DEMO
    if (((const Mt5Object *)(character->attachmentControl))->kind == 0x41)
        CHAR_UpdateAttachedModelPose(character);
#endif
}

#endif
