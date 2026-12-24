#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/face_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/motion_dc.h"
#include "s1/model_loader_dc.h"

typedef struct FaceLookState {
    SHEN_BYTE blink[10];
    int16_t retained0a;
    int16_t retained0c;
    uint8_t lookFlags;
    SHEN_BYTE retained0f;
    Vector3 lookTarget;
    Mt5Object *leftEye;
    Mt5Object *rightEye;
    SHEN_BYTE retained24[4];
    int32_t leftEyeYaw;
    int32_t leftEyeRoll;
    SHEN_BYTE retained30[4];
    int32_t rightEyeYaw;
    int32_t rightEyeRoll;
    SHEN_BYTE retained3c[4];
    int32_t leftEyeTargetYaw;
    int32_t leftEyeTargetRoll;
    SHEN_BYTE retained48[4];
    int32_t rightEyeTargetYaw;
    int32_t rightEyeTargetRoll;
    SHEN_BYTE retained54[4];
    int32_t leftEyeYawStep;
    int32_t leftEyeRollStep;
    SHEN_BYTE retained60[4];
    int32_t rightEyeYawStep;
    int32_t rightEyeRollStep;
    int32_t pitchLimits[2];
    int32_t leftYawMaximum;
    int32_t leftYawMinimum;
    int32_t rightYawMaximum;
    int32_t rightYawMinimum;
    int16_t lookBlendFrames;
    int16_t lookBlendFrame;
} FaceLookState;

void FACE_SetLookTarget(Character *character, const Vector3 *target, int16_t frames, uint8_t mode) {
    FaceWork *face;
    FaceLookState *look;
    if (!character)
        return;
    face = ((FaceWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FACE))));
    if (!face)
        return;
    look = (FaceLookState *)&face->u;
    look->lookFlags = mode | 0x80U;
    look->lookBlendFrames = frames;
    look->lookBlendFrame = 0;
    look->lookTarget.x = target->x;
    look->lookTarget.y = target->y;
    look->lookTarget.z = target->z;
    if (!mode) {
        look->lookFlags = 0x80;
        look->lookTarget.x = 0.0f;
        look->lookTarget.y = 0.0f;
        look->lookTarget.z = 0.0f;
        look->leftEyeTargetYaw = 0;
        look->leftEyeTargetRoll = 0;
        look->rightEyeTargetYaw = 0;
        look->rightEyeTargetRoll = 0;
    }
    FACE_ComputeLookTarget(character, look);
}

void FACE_ComputeLookTarget(Character *character, FaceLookState *look) {
    int32_t frames;
#if SHENMUE_IS_S1
    if (!character || !look)
        return;
    if (!GetTransformForFACE_ForSpecificChara(character, 5) || !look->leftEye)
        return;
#else
    if (!look)
        return;
    if (!GetTransformForFACE_ForSpecificChara(character, 5))
        return;
#endif
    if (look->lookFlags & 0x7fU) {
        Vector3 delta;
        Vector3 target;
        Vector3 eye;
        Vector3 translated;
#if MATCHING
        Mt5Object *volatile eyeNode;
#else
        Mt5Object *eyeNode;
#endif
        Vector3 *position;
        Vector3 *targetPointer;
        Vector3 *deltaPointer;
        int32_t anchorYaw;
        eyeNode = look->leftEye;
        Matrix4x4_Push(nullptr);
        LoadMatrix(GetTransformForFACE_ForSpecificChara(character, 5));
        GetTranslation(&eye);
        position = &eyeNode->position;
        Matrix4x4_preTranslate(position->x, position->y, position->z);
        GetTranslation(&translated);
        Matrix4x4_Pop(1);
        eye.y = translated.y;
        anchorYaw = -MOTI_GetNodeYaw(5, MOTN_getMOTM(character));
        targetPointer = &target;
        deltaPointer = &delta;
        targetPointer->x = look->lookTarget.x;
        targetPointer->y = look->lookTarget.y;
        targetPointer->z = look->lookTarget.z;
        deltaPointer->y = eye.y - targetPointer->y;
        deltaPointer->z = targetPointer->z - eye.z < 0.0f ? eye.z - targetPointer->z : targetPointer->z - eye.z;
#if SHENMUE_IS_S1
        look->leftEyeTargetYaw = ((int32_t)(ArcTan2Fixed(deltaPointer->y, deltaPointer->z)));
        look->rightEyeTargetYaw = ((int32_t)(ArcTan2Fixed(deltaPointer->y, deltaPointer->z)));
#else
        look->leftEyeTargetYaw = Shenmue_Atan2Fixed(deltaPointer->y, deltaPointer->z);
        look->rightEyeTargetYaw = Shenmue_Atan2Fixed(deltaPointer->y, deltaPointer->z);
#endif
        deltaPointer->x = targetPointer->x - eye.x;
        deltaPointer->z = targetPointer->z - eye.z;
#if SHENMUE_IS_S1
        look->leftEyeTargetRoll = Shenmue_Atan2NegatedFixed(deltaPointer->x, deltaPointer->z) + anchorYaw;
        look->rightEyeTargetRoll = anchorYaw + Shenmue_Atan2NegatedFixed(deltaPointer->x, deltaPointer->z);
#else
        look->leftEyeTargetRoll = Shenmue_Atan2Fixed(-deltaPointer->x, -deltaPointer->z) + anchorYaw;
        look->rightEyeTargetRoll = anchorYaw + Shenmue_Atan2Fixed(-deltaPointer->x, -deltaPointer->z);
#endif
        look->leftEyeTargetRoll &= 0xffff;
        look->rightEyeTargetRoll &= 0xffff;
    }
    frames = look->lookBlendFrames - look->lookBlendFrame;
#if SHENMUE_IS_S1
    if (((int16_t)(frames)) < 1)
#else
    if (!((int16_t)(frames)))
#endif
        frames = 1;
    if (look->leftEyeTargetYaw & 0x8000) {
        look->leftEyeTargetYaw |= ((int32_t)(0xffff0000U));
        look->rightEyeTargetYaw |= ((int32_t)(0xffff0000U));
    }
    if (look->leftEyeTargetRoll & 0x8000)
        look->leftEyeTargetRoll |= ((int32_t)(0xffff0000U));
    if (look->rightEyeTargetRoll & 0x8000)
        look->rightEyeTargetRoll |= ((int32_t)(0xffff0000U));
    if (look->leftEyeTargetYaw > look->pitchLimits[0]) {
        look->leftEyeTargetYaw = look->pitchLimits[0];
        look->rightEyeTargetYaw = look->pitchLimits[0];
    } else if (look->leftEyeTargetYaw < look->pitchLimits[1]) {
        look->leftEyeTargetYaw = look->pitchLimits[1];
        look->rightEyeTargetYaw = look->pitchLimits[1];
    }
    if (look->leftEyeTargetRoll > look->leftYawMaximum)
        look->leftEyeTargetRoll = look->leftYawMaximum;
    else if (look->leftEyeTargetRoll < look->leftYawMinimum)
        look->leftEyeTargetRoll = look->leftYawMinimum;
    if (look->rightEyeTargetRoll > look->rightYawMaximum)
        look->rightEyeTargetRoll = look->rightYawMaximum;
    else if (look->rightEyeTargetRoll < look->rightYawMinimum)
        look->rightEyeTargetRoll = look->rightYawMinimum;
    look->leftEyeYawStep = (look->leftEyeTargetYaw - look->leftEyeYaw) / ((int16_t)(frames));
    look->leftEyeRollStep = (look->leftEyeTargetRoll - look->leftEyeRoll) / ((int16_t)(frames));
    look->rightEyeYawStep = (look->rightEyeTargetYaw - look->rightEyeYaw) / ((int16_t)(frames));
    look->rightEyeRollStep = (look->rightEyeTargetRoll - look->rightEyeRoll) / ((int16_t)(frames));
}

void FACE_AdvanceLookAtState(FaceLookState *look) {
    if (++look->lookBlendFrame <= look->lookBlendFrames) {
        look->leftEyeYaw = ((int32_t)(((uint32_t)(look->leftEyeYaw)) + look->leftEyeYawStep));
        look->leftEyeRoll = ((int32_t)(((uint32_t)(look->leftEyeRoll)) + look->leftEyeRollStep));
        look->rightEyeYaw = ((int32_t)(((uint32_t)(look->rightEyeYaw)) + look->rightEyeYawStep));
        look->rightEyeRoll = ((int32_t)(((uint32_t)(look->rightEyeRoll)) + look->rightEyeRollStep));
    } else {
        if ((look->lookFlags & 0x7fU) != 2)
            look->lookFlags &= 0x7fU;
        look->lookBlendFrame = look->lookBlendFrames;
        look->leftEyeYaw = look->leftEyeTargetYaw;
        look->leftEyeRoll = look->leftEyeTargetRoll;
        look->rightEyeYaw = look->rightEyeTargetYaw;
        look->rightEyeRoll = look->rightEyeTargetRoll;
    }
    if (g_faceLookLimitFlag & 1U) {
        if (look->leftEyeYaw > look->pitchLimits[0]) {
            look->leftEyeYaw = look->pitchLimits[0];
            look->rightEyeYaw = look->pitchLimits[0];
        } else if (look->leftEyeYaw < look->pitchLimits[1]) {
            look->leftEyeYaw = look->pitchLimits[1];
            look->rightEyeYaw = look->pitchLimits[1];
        }
        if (look->leftEyeRoll > look->leftYawMaximum)
            look->leftEyeRoll = look->leftYawMaximum;
        else if (look->leftEyeRoll < look->leftYawMinimum)
            look->leftEyeRoll = look->leftYawMinimum;
        if (look->rightEyeRoll > look->rightYawMaximum)
            look->rightEyeRoll = look->rightYawMaximum;
        else if (look->rightEyeRoll < look->rightYawMinimum)
            look->rightEyeRoll = look->rightYawMinimum;
    }
}

#endif
