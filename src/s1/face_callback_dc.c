#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/face_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/kuti_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/startup_assets_dc.h"
int strcasecmp(const char *, const char *);
#include <string.h>

void FACE_Callback(Character *character, void *payload) {
#if SHENMUE_IS_S1
    char *modelName;
#endif
#if SHENMUE_IS_S1
    char *tableName;
#endif
    FaceWork *const face = ((FaceWork *)(payload));
    FaceClipControllerState *clip;
#if SHENMUE_IS_S1
    enum { emptyDialogueSlot = 0x81 };
#else
    enum { emptyDialogueSlot = 0x101 };
#endif
#if SHENMUE_IS_S1
    modelName = nullptr;
    tableName = nullptr;
    switch (IMGM_GetSelectedModelName(character) & 0x00ffffffU) {
    case SHEN_NAME4('Y', 'K', 'B', '\0'):
    case SHEN_NAME4('Y', 'K', 'C', '\0'):
    case SHEN_NAME4('Y', 'K', 'E', '\0'):
        modelName = "YKB_F.MT5";
        tableName = "YKB_FTBL.BIN";
        break;
    case SHEN_NAME4('Y', 'K', 'D', '\0'):
    case SHEN_NAME4('Y', 'K', 'F', '\0'):
        modelName = "YKD_F.MT5";
        tableName = "YKD_FTBL.BIN";
        break;
    case SHEN_NAME4('F', 'U', 'B', '\0'):
    case SHEN_NAME4('F', 'U', 'K', '\0'):
        modelName = "FUK_F.MT5";
        tableName = "FUK_FTBL.BIN";
        break;
    case SHEN_NAME4('F', 'U', 'C', '\0'):
    case SHEN_NAME4('F', 'U', 'D', '\0'):
        modelName = "FUC_F.MT5";
        tableName = "FUC_FTBL.BIN";
        break;
    }
    if (modelName && strcasecmp(face->faceName, modelName)) {
        strcpy(face->faceName, modelName);
        strcpy(face->faceTableName, tableName);
        facemot(face);
    }
    if (face->eyeMode && face->model && face->model != g_faceModelCache[face->cacheIndex].modelRoot)
        face->eyeMode = 0;
    if (!face->eyeMode || !face->model || face->model != g_faceModelCache[face->cacheIndex].modelRoot) {
        FaceClipControllerState *clip;
        face->u.u.blinkDirty = 0;
        clip = ((FaceClipControllerState *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLIP))));
        clip->faceMorphPending = 0;
        return;
    }
#else
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo == character) {
        if (IMGM_GetSelectedModelName(character) == SHEN_NAME4('M', 'D', 'K', 'Y')) {
            if (!g_faceFlags) {
                g_faceFlags = 1;
                strcpy(face->faceName, g_defaultFaceModelNames[1]);
                strcpy(face->faceTableName, g_defaultFaceTableNames[1]);
                facemot(face);
            }
        } else if (g_faceFlags) {
            g_faceFlags = 0;
            strcpy(face->faceName, g_defaultFaceModelNames[0]);
            strcpy(face->faceTableName, g_defaultFaceTableNames[0]);
            facemot(face);
        }
    }
    if (!face->eyeMode || !face->model)
        return;
#endif
    clip = ((FaceClipControllerState *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLIP))));
#if SHENMUE_IS_S1
#else
#endif
    switch (face->lookFlags & 0x7fU) {
    case 1:
        if (g_activeDialogueSlot == emptyDialogueSlot) {
            face->dialogueSlot = emptyDialogueSlot;
        } else if (face->dialogueSlot != g_activeDialogueSlot) {
            face->dialogueSlot = g_activeDialogueSlot;
            if (g_activeDialogueSlot != clip->characterSlot)
                FACE_SetLookTarget(character, &g_activeDialoguePosition, 8, 1);
        } else {
            FACE_ComputeLookTarget(character, (struct FaceLookState *)&face->u);
        }
        break;
    case 2:
        FACE_ComputeLookTarget(character, (struct FaceLookState *)&face->u);
        break;
    }
    if (face->lookFlags & 0x80U)
        FACE_AdvanceLookAtState((struct FaceLookState *)&face->u);
    switch (face->u.u.blinkState) {
    case 0:
        if (!face->u.u.blinkDirty) {
            if (!face->u.u.blinkShape) {
                face->u.u.blinkFrame = ((int16_t)(((uint16_t)(face->u.u.blinkFrame)) + 1U));
                if (face->u.u.blinkFrame >= face->u.u.blinkInterval) {
                    face->u.u.blinkInterval = ((int16_t)((RandomInt() & 3U) * 10U + 60U));
                    face->u.u.blinkFrame = 0;
                }
            }
            if (!face->u.u.blinkFrame) {
                face->u.u.blinkDirty = 1;
                face->u.u.blinkShape = (face->u.u.blinkShape + 1U) & 1U;
                face->u.u.blinkDuration = face->u.u.blinkShape ? 2 : 4;
            }
        }
        break;
    case 1:
        face->u.u.blinkState = 4;
        face->u.u.blinkDirty = 1;
        face->u.u.blinkShape = 1;
        break;
    case 2:
        face->u.u.blinkState = 4;
        face->u.u.blinkDirty = 1;
        face->u.u.blinkShape = 0;
        break;
    case 3:
        face->u.u.blinkState = 5;
        face->u.u.blinkDirty = 1;
        face->u.u.blinkShape = 1;
        break;
    }
    if (clip->faceMorphPending == 1 || face->u.u.blinkDirty == 1) {
#if SHENMUE_IS_S1
#else
const FaceMotionStartupProgram *program;
#endif
#if SHENMUE_IS_S1
        FaceMotionStartupProgram *program;
#endif
        int32_t eyeFrame;
        int32_t mouthFrame;
        g_faceCalcContext.channelRigs = ((FtblChannelRigRecord *)(g_faceTableBindings[face->cacheIndex][0]));
#if SHENMUE_IS_S1
        program = &(g_faceMotionPrograms[face->programIndex]);
#else
        program = g_faceHighPolyMapChunk ? &(g_faceMapMotionPrograms[face->programIndex]) : &(g_faceMotionPrograms[face->programIndex]);
#endif
        g_faceCalcContext.program = ((const SHEN_BYTE *)(program->program));
        g_faceCalcContext.eyeChannels = program->eyeChannels;
        g_faceCalcContext.mouthChannels = program->mouthChannels;
        g_faceCalcContext.blendFrameCount = 12;
        face->frameCount = 4;
        eyeFrame = face->eyeFrame + (face->u.u.blinkShape ? face->retained50 : face->retained4e);
        mouthFrame = face->eyeFrame + (clip->alternatingShape ? clip->visemeIndex : clip->reserved1a);
        FACE_Calc(eyeFrame, mouthFrame, face, &g_faceCalcContext, g_faceRestPositions[face->cacheIndex]);
        FACE_PrecomputeBlendDeltasForVariant(face, clip, ((int8_t)(face->u.u.blinkMode)));
    }
    if (
#if SHENMUE_IS_S1
        g_faceBlendStates[face->cacheIndex].vertices &&
#endif
        (face->u.u.blinkDirty == 2 || clip->faceMorphPending == 2)) {
        const uint8_t result = FACE_AccumulateOrFinalizeBlends(face, clip, &g_faceBlendStates[face->cacheIndex]);
        if (result & 1U)
            clip->faceMorphPending = 0;
        if (result & 2U)
            face->u.u.blinkDirty = ((int8_t)(face->u.u.blinkMode)) > 1 ? 3 : 0;
    }
}

#endif
