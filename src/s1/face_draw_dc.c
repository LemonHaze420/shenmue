#include "shenmue_dc.h"
#include "s1/face_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#include "s1/task/kuti_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/vfma_base_dc.h"
#endif

int32_t g_clipperGlobalFlag = 0;
#if SHENMUE_IS_DEMO
uint8_t g_faceLookLimitFlag = 0;
#endif

void FACE_DrawGeometry(FaceWork *face, float opacity) {
    Mt5Object *eye;
    ((BuiltInModel *)(face->head->mesh))->vertices = ((BuiltInModelVertex *)(face->vertices));
    eye = face->leftEye;
    eye->rotation.x = 0;
    eye->rotation.y = face->leftEyeYaw;
    eye->rotation.z = face->leftEyeRoll;
    eye = face->rightEye;
    eye->rotation.x = 0;
    eye->rotation.y = face->rightEyeYaw;
    eye->rotation.z = face->rightEyeRoll;
    if (opacity == 1.0f)
        MT5_DrawOrdinaryOpaque(face->model);
    else if (opacity != 0.0f)
        MT5_DrawOrdinaryTransparent(face->model, opacity);
}

uint32_t FACE_DrawBodyNode(Mt5Object *node, float opacity) {
    uint32_t usesFace;
    FaceWork *const face = ((FaceWork *)(g_pCurrentFaceActor));
    FaceClipControllerState *const clip = ((FaceClipControllerState *)(g_pFACE));
    usesFace = face && (face->eyeMode & 1U) ? 1U : 0U;
    if (node->kind == -67) {
        if (usesFace && face->model)
            FACE_DrawGeometry(face, opacity);
    } else if (node->kind == -68) {
        if (!usesFace &&
#if SHENMUE_IS_S1
            !g_bIsFighting &&
#else
            !g_faceLookLimitFlag &&
#endif
            clip && clip->channelTag == -68 && (clip->automaticLipSync || clip->activeLipCues || !clip->morphComplete) && clip->clip &&
            clip->channelIndex < 3) {
            const KutiScratchBank *const bank = ((const KutiScratchBank *)(((const SHEN_BYTE *)((&g_kutiScratchBanks[0]))) +
                ((int8_t)(((int8_t)(clip->channelIndex)) * sizeof(KutiScratchBank)))));
            ((BuiltInModel *)(node->mesh))->vertices = ((BuiltInModelVertex *)(bank->pools[0]));
        }
    } else if (node->kind == -69) {
        if (clip && clip->rotationState)
            node->rotation.y = ((int32_t)(clip->rotationY));
        return 0;
    }
    return usesFace;
}

#endif
