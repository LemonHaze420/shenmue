#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"
#include "s1/model_loader_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

void fixoSetCharaPos(Character *target, Character *owner, int32_t nodeId, const Vector3 *position, const Vector3i *rotation) {
    FixedObjectWork *const work = ((FixedObjectWork *)(GetHeapMemoryForMODL(target, SHEN_NAME_VALUE(COMPONENT_FIXO))));
    if (MOTM_HasComponent(owner) && GetTransformForFACE_ForSpecificChara(owner, nodeId)) {
        work->state = 1;
        work->sourceNodeOrMatrix = ((uintptr_t)(nodeId));
    } else {
        work->state = 3;
    }
    work->owner = owner;
    work->position = *position;
    work->rotation.x = rotation->x;
    work->rotation.y = rotation->y;
    work->rotation.z = rotation->z;
    work->attachmentPosition = *position;
    work->attachmentRotation.x = rotation->x;
    work->attachmentRotation.y = rotation->y;
    work->attachmentRotation.z = rotation->z;
}

void fixoClearAttachment(Character *character) {
    FixedObjectWork *work = ((FixedObjectWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIXO))));
    Vector3i *rotation;
    work->state = 0;
    rotation = &work->attachmentRotation;
    work->flags = 0;
    work->attachmentPosition.x = work->attachmentPosition.y = work->attachmentPosition.z = 0.0f;
    rotation->x = rotation->y = rotation->z = 0;
}

void fixoSetAttachmentPosition(Character *character, const Vector3 *position) {
    FixedObjectWork *const work = ((FixedObjectWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIXO))));
    work->position.x -= work->attachmentPosition.x;
    work->position.y -= work->attachmentPosition.y;
    work->position.z -= work->attachmentPosition.z;
    work->attachmentPosition.x = position->x;
    work->attachmentPosition.y = position->y;
    work->attachmentPosition.z = position->z;
    work->position.x += work->attachmentPosition.x;
    work->position.y += work->attachmentPosition.y;
    work->position.z += work->attachmentPosition.z;
}

void fixoSetAttachmentRotation(Character *character, const Vector3i *rotation) {
    FixedObjectWork *const work = ((FixedObjectWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIXO))));
    work->rotation.x -= work->attachmentRotation.x;
    work->rotation.y -= work->attachmentRotation.y;
    work->rotation.z -= work->attachmentRotation.z;
    work->attachmentRotation.x = rotation->x;
    work->attachmentRotation.y = rotation->y;
    work->attachmentRotation.z = rotation->z;
    work->rotation.x += work->attachmentRotation.x;
    work->rotation.y += work->attachmentRotation.y;
    work->rotation.z += work->attachmentRotation.z;
}

#if SHENMUE_IS_S1
Character *FIXO_GetOwner(Character *character) {
    const FixedObjectWork *const work = ((const FixedObjectWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIXO))));
    return work->owner;
}
#endif

int32_t fixoGetState(Character *character) {
    uint8_t state = 0;
    FixedObjectWork *const work = ((FixedObjectWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIXO))));
    if (work)
        state = work->state;
    return state;
}

void fixoGetAttachmentPosition(Character *character, Vector3 *position) {
    FixedObjectWork *const work = ((FixedObjectWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIXO))));
    position->x = work->attachmentPosition.x;
    position->y = work->attachmentPosition.y;
    position->z = work->attachmentPosition.z;
}

void fixoGetAttachmentRotation(Character *character, Vector3i *rotation) {
    FixedObjectWork *const work = ((FixedObjectWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIXO))));
    rotation->x = work->attachmentRotation.x;
    rotation->y = work->attachmentRotation.y;
    rotation->z = work->attachmentRotation.z;
}

void fixoSetAttachmentOffset(Character *character, const Vector3 *position, const Vector3i *rotation) {
    Matrix4x4 transform;
    FixedObjectWork *const work = ((FixedObjectWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIXO))));
    PushUnitMatrix();
    Matrix4x4_RotateAroundX_Wrapper(-rotation->x);
    Matrix4x4_RotateAroundY_Wrapper(-rotation->y);
    Matrix4x4_RotateAroundZ_Wrapper(-rotation->z);
    Matrix4x4_preTranslate(-position->x, -position->y, -position->z);

    GetMatrix(&transform);
    GetTranslation(&work->offsetPosition);
    Matrix4x4_Pop(1);
    Matrix4x4_ExtractEulerAngles(&transform, &work->offsetRotation);
    work->flags |= 1U;
}

bool fixoSetAttachmentOffsetFromNode(Character *character, int32_t nodeKind) {
    Vector3 position;
    Vector3i rotation;
    Matrix4x4 transform;
#if SHENMUE_IS_S1
    Mt5Object *const root = ((Mt5Object *)(character->model));
#else
    Mt5Object *const root = ((Mt5Object *)(character->attachmentControl));
#endif
    Mt5Object *const node = shenGetNodeByChildIdx(root, nodeKind);
    if (!node)
        return false;
    PushUnitMatrix();

    MT5_GetNodeMatrix(&transform, root, node);
    LoadMatrix(&transform);

    GetTranslation(&position);
    Matrix4x4_Pop(1);

    Matrix4x4_ExtractEulerAngles(&transform, &rotation);
    fixoSetAttachmentOffset(character, &position, &rotation);
    return true;
}

#endif
