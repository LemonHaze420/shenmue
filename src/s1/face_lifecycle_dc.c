#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/face_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/startup_assets_dc.h"
int strcasecmp(const char *left, const char *right);
#include <string.h>

void FACE_Allocate(Character *character, const char *faceName) {
#if SHENMUE_IS_S1
    int32_t index;
#endif
    FaceWork *const face = ((FaceWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_FACE), sizeof(FaceWork), FACE_Callback)));
    strcpy(face->faceName, faceName);
    strncpy(face->faceTableName, faceName, 3);
    strcat(face->faceTableName, "_FTBL.BIN");
    FACE_InitializeWork(face);
#if SHENMUE_IS_S1
    for (index = 0; index < 8; ++index) {
        if (!strcasecmp(faceName, kFaceDialogueModels[index])) {
            const FmotProgramHeader *header;
            int32_t bytes;
            FaceMotionStartupProgram *program;
            char filename[20];
            strcpy(filename, kFaceDialoguePrograms[index]);
            bytes = shenOpenFile("", filename);
            program = &(g_faceMotionPrograms[4]);
            shenLoadFile("", filename, program->program, bytes);
            header = ((const FmotProgramHeader *)(program->program));
            program->eyeChannels = ((SHEN_BYTE *)(program->program)) + header->eyeChannelTableOffset;
            program->mouthChannels = ((SHEN_BYTE *)(program->program)) + header->mouthChannelTableOffset;
            program->keyRecordCount = header->keyRecordCount;
            break;
        }
    }
#endif
}

FaceWork *FACE_GetWork(Character *character) {
    return ((FaceWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FACE))));
}

void FACE_InitializeWork(FaceWork *face) {
    face->model = nullptr;
    face->head = nullptr;
    face->eyeMode = 0;
    face->cacheIndex = 8;
    face->flags32 = 0;
    face->programIndex = 1;
    face->eyeFrame = 0;
    face->frameCount = 0;
    face->state38 = 0;
    face->state3c = 0;
    face->state40 = 0;
#if SHENMUE_IS_S1
    face->dialogueSlot = 0x81;
#else
    face->dialogueSlot = 0x101;
#endif
    face->flags33 = 0;
    face->u.u.blinkState = 0;
    face->u.u.blinkDirty = 0;
    face->u.u.blinkShape = 0;
    face->u.u.blinkMode = 0;
    face->u.u.blinkFrame = 0;
    face->u.u.blinkDuration = 3;
    face->u.u.blinkInterval = ((int16_t)((RandomInt() & 3U) * 10U + 60U));
    face->retained4e = 0;
    face->retained50 = 1;
    face->lookFlags = 1;
    face->lookTarget.x = 0.0f;
    face->lookTarget.y = 0.0f;
    face->lookTarget.z = 0.0f;
    face->leftEye = nullptr;
    face->rightEye = nullptr;
    face->leftEyeYaw = 0;
    face->leftEyeRoll = 0;
    face->rightEyeYaw = 0;
    face->rightEyeRoll = 0;
    face->leftEyeTargetYaw = 0;
    face->leftEyeTargetRoll = 0;
    face->rightEyeTargetYaw = 0;
    face->rightEyeTargetRoll = 0;
    face->leftEyeYawStep = 0;
    face->leftEyeRollStep = 0;
    face->rightEyeYawStep = 0;
    face->rightEyeRollStep = 0;
    face->pitchMaximum = 0;
    face->pitchMinimum = 0;
    face->leftYawMaximum = 0;
    face->leftYawMinimum = 0;
    face->rightYawMaximum = 0;
    face->rightYawMinimum = 0;
    face->lookBlendFrames = 0;
    face->lookBlendFrame = 0;
}

void FACE_SetExpressionState(FaceWork *face, int32_t mode, int32_t pattern, int32_t frames) {
#if SHENMUE_IS_S1
    frames = ((int16_t)(frames));
    if (frames < 1)
        frames = 1;
#endif
    if (!face || face->cacheIndex == 8)
        return;
    if (face->model != g_faceModelCache[face->cacheIndex].modelRoot) {
        face->model = nullptr;
        face->head = nullptr;
        face->eyeMode = 0;
    }
    if (face->model) {
        face->eyeMode = ((uint8_t)(mode));
        face->frameCount = ((int16_t)(frames));
        face->eyeFrame = ((int16_t)(((uint32_t)(pattern)) * 6U));
#if SHENMUE_IS_S1
        face->u.blink.dirty = 0;
#endif
    }
}

void FACE_ApplyScriptMorph(character, channel, morph, timing)
Character *character;
int16_t channel;
int16_t morph;
int32_t timing;
{
    FaceWork *face;
    FaceClipControllerState *clip;
    FaceBlinkControl *blink;
    if (!character)
        return;
    face = ((FaceWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FACE))));
    clip = ((FaceClipControllerState *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLIP))));
#if SHENMUE_IS_S1
    if (((int16_t)(timing)) < 1)
        timing = 1;
#endif
    if (!face || !clip)
        return;
    face->frameCount = ((int16_t)(timing));
    face->eyeFrame = ((int16_t)(((uint32_t)(channel)) * 6U));
    clip->blendDuration = ((int16_t)(timing));
    if (morph == -1) {
        clip->startState = 1;
        clip->visemeIndex = 1;
    } else {
        clip->startState = 2;
        clip->visemeIndex = morph;
    }
    blink = &face->u.blink;
    if (((int8_t)(blink->mode)) > 1)
        return;
    if (!blink->dirty)
        blink->duration = ((int16_t)(timing));
    blink->dirty = 1;
}

void FACE_SetBlinkState(FaceBlinkControl *blink, uint8_t mode, int16_t duration, uint8_t flags) {
    int16_t interval;
    if (!blink)
        return;
#if SHENMUE_IS_S1
    if (duration < 1)
        duration = 1;
#endif
    blink->state = mode;
    blink->dirty = 1;
    blink->frame = 0;
    blink->duration = duration;
    interval = (int16_t)((RandomInt() & 3U) * 10U + 60U);
    blink->interval = interval;
    blink->mode = flags;
    if (!mode)
        blink->duration = 3;
}

#if SHENMUE_IS_DEMO
void FACE_UpdateExpression(Character *character, int32_t mode, int32_t pattern, int32_t frames) {
    FaceWork *const face = FACE_GetWork(character);
    FACE_SetExpressionState(face, mode, pattern, frames);
}

void FACE_SetLcgState(Character *character, int32_t mode, int32_t interval, int32_t flags) {
    FaceWork *const face = FACE_GetWork(character);
    if (face)
        FACE_SetBlinkState(&face->u.blink, ((uint8_t)(mode)), ((int16_t)(interval)), ((uint8_t)(flags)));
}

#endif

void FACE_SetLookTarget(Character *character, int32_t mode, const Vector3 *target, int32_t frames) {
    FaceWork *face;
    if (!character)
        return;
    face = FACE_GetWork(character);
    if (!face)
        return;
    face->lookFlags = ((uint8_t)(mode)) | 0x80U;
    face->lookBlendFrames = ((int16_t)(frames));
    face->lookBlendFrame = 0;
    face->lookTarget = *target;
    if (!((uint8_t)(mode))) {
        face->lookFlags = 0x80;
        face->lookTarget.x = 0.0f;
        face->lookTarget.y = 0.0f;
        face->lookTarget.z = 0.0f;
        face->leftEyeTargetYaw = 0;
        face->leftEyeTargetRoll = 0;
        face->rightEyeTargetYaw = 0;
        face->rightEyeTargetRoll = 0;
    }
    FACE_ComputeLookTarget(character, face);
}

#endif
