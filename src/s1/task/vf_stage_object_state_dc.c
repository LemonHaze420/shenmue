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
void vfSetStageObjectRotation(VFStageIndex index, uint32_t x, uint32_t y, uint32_t z) {
    VFStageObject *object = &(*g_vfStageObjectsByIndex[index]);
    object->rotation.x = ((int32_t)(x & 0xffffU));
    object->rotation.y = ((int32_t)(y & 0xffffU));
    object->rotation.z = ((int32_t)(z & 0xffffU));
    CHAR_SetWorldRotation(object->u10.currentCharacter, &object->rotation);
}

void vfSetStageObjectControlFlags(VFStageIndex index, uint32_t flags) {
    g_vfStageObjectsByIndex[index]->flags |= flags;
}

void vfSetStageObjectFlags(VFStageIndex index, uint32_t flags) {
    VFStageObject *object = g_vfStageObjectsByIndex[index];
    object->flags |= flags;
}

void vfUpdateAdvanceAllStageObjects() {
    VFStageObject *object;
    Matrix4x4_Push(nullptr);
    object = g_vfStageObjects;
    if (object) {
    next:
        vfAdvanceStageObject(object);
        object = object->next;
        if (object)
            goto next;
    }
    Matrix4x4_Pop(1);
}

void vfSetStageObjectHit(int32_t index, Character *character) {
    VFStageObject *object = &(*g_vfStageObjectsByIndex[index]);
    object->u8.velocity.x = 0.0f;
    object->u8.velocity.y = 0.0f;
    object->u8.velocity.z = 0.0f;
    vfResetStageObjectAcceleration(object);
    object->u3.controlFlags &= 0xfffffd84U;
    if (character) {
        if (object->u2.definition->u1.flags & 0x40U) {
            int32_t angle;
            Vector3 position;
            CHAR_GetPosition(character, &position);
            angle = Shenmue_Atan2Fixed(position.z - object->position.z, position.x - object->position.x);
            if (!((((uint32_t)(-angle)) - ((uint32_t)(object->rotation.y))) & 0x8000U))
                object->u3.controlFlags |= 0x200U;
            object->u6.cachedRotation = object->rotation.x;
        }
        object->u12.hitCharacter = character;
        object->u3.controlFlags |= 1U;
    }
}

void vfSetStageObjectVelocity(int32_t index, float x, float y, float z) {
    g_vfStageObjectsByIndex[index]->u8.velocity.x = x;
    g_vfStageObjectsByIndex[index]->u8.velocity.y = y;
    g_vfStageObjectsByIndex[index]->u8.velocity.z = z;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void VF_NoOp_31() {
}
#endif

#endif
