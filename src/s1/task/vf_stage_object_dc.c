#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "s1/task/vf_stage_utils_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/motion_dc.h"
#include "s1/matrix_stack_dc.h"
#include <mathf.h>
#include <string.h>
void vfCreateStageObject(VFStageIndex index, Character *character, int32_t animation) {
    VFStageObject *const object = ((VFStageObject *)(HLib_AllocHeapMemBlock(sizeof(VFStageObject), SHEN_NAME4('V', 'O', 'B', 'J'))));
    if (object) {
        memset(object, 0, sizeof(*object));
        g_vfStageObjectsByIndex[index] = object;
        object->next = g_vfStageObjects;
        g_vfStageObjects = object;
        object->u.index = ((uint8_t)(index));
        if (ccowHasAnyCharaFlags(character, 0x80U))
            object->savedCollisionFlags |= 0x80U;
        if (ccowHasAnyCharaFlags(character, 2U))
            object->savedCollisionFlags |= 2U;
        if (ccowHasAnyCharaFlags(character, 4U))
            object->savedCollisionFlags |= 4U;
        if (ccowHasAnyCharaFlags(character, 1U))
            object->savedCollisionFlags |= 1U;
        ccowEnableCharaFlags(character, 0x80U);
        ccowDisableCharaFlags(character, 7U);
        object->u2.definition = g_vfStageAnimationSlots[animation];
        object->u10.currentCharacter = character;
        object->otherCharacter2 = character;
        CHAR_SetMotionFlags(character, 3, 1);
        CHAR_GetPosition(character, &object->position);
        CHAR_GetWorldRotation(character, &object->rotation);
    }
}

void vfAssignStageObjectByChara(VFStageIndex index, Character *character, uint32_t flags) {
    VFStageObject *object = &(*g_vfStageObjectsByIndex[index]);
    object->flags |= flags;
    ccowEnableCharaFlags(character, 0x80U);
    ccowDisableCharaFlags(character, 7U);
    object->u11.secondaryCharacter = character;
    CHAR_SetMotionFlags(character, 3, 0);
}

void vfSetStageObjectPosition(VFStageIndex index, float x, float y, float z) {
    VFStageObject *object = &(*g_vfStageObjectsByIndex[index]);
    object->position.x = x;
    object->position.y = y;
    object->position.z = z;
    CHAR_SetWorldPosition(object->u10.currentCharacter, &object->position);
}

#endif
