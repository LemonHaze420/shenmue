#include "shenmue_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_DEMO
#include "s1/task/trwv_dc.h"
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_trwv_dc.h"
#include "s1/task/effe_trwv_assets_dc.h"
#include "s1/task/effe_trwv_query_dc.h"
#include "s1/task/effe_trwv_bow_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/char_dc.h"
#include "s1/model_loader_dc.h"

void Script_MT5Loader_TRWV_TRWAVE(ScenarioContext *context, void *rawParams) {
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(InitTransformedWaveform(((Vector3 *)(((const uint32_t *)(rawParams))[1])), ((char *)(((const uint32_t *)(rawParams))[2])), ((char *)(((const uint32_t *)(rawParams))[3])),
            ((char *)(((const uint32_t *)(rawParams))[4])), ((char *)(((const uint32_t *)(rawParams))[5])), ((const float *)(rawParams))[6], ((const uint32_t *)(rawParams))[7]))));
        break;
    case 1:
        TRWV_StartWaveform(((const int32_t *)(rawParams))[1]);
        break;
    case 2:
        TRWV_StopWaveform(((const int32_t *)(rawParams))[1]);
        break;
    case 3:
        FreeEffects(((const int32_t *)(rawParams))[1]);
        break;
    case 5:
        TRWV_SetWavePosition(((const int32_t *)(rawParams))[1], ((Vector3 *)(((const uint32_t *)(rawParams))[2])));
        break;
    case 9:
        TRWV_SetWaveShapeAndVelocity(((const int32_t *)(rawParams))[1], ((const float *)(rawParams))[2], ((const float *)(rawParams))[3], ((const float *)(rawParams))[4]);
        break;
    case 10:
        TRWV_SetTilingExtents(((const int32_t *)(rawParams))[1], ((const float *)(rawParams))[2], ((const float *)(rawParams))[3], ((const int32_t *)(rawParams))[4], ((const int32_t *)(rawParams))[5],
            ((const int32_t *)(rawParams))[6], ((const int32_t *)(rawParams))[7]);
        break;
    case 11:
        TRWV_SetLightDirection(((const int32_t *)(rawParams))[1], 0, ((const float *)(rawParams))[2], ((const float *)(rawParams))[3], ((const float *)(rawParams))[4]);
        break;
    case 12:
        TRWV_SetYaw(((const int32_t *)(rawParams))[1], ((const int32_t *)(rawParams))[2]);
        break;
    case 13:
        TRWV_SetWaveShape(((const int32_t *)(rawParams))[1], ((const float *)(rawParams))[2], ((const float *)(rawParams))[3]);
        break;
    case 14:
        TRWV_SetWaveVelocity(((const int32_t *)(rawParams))[1], ((const float *)(rawParams))[2], ((const float *)(rawParams))[3]);
        break;
    case 15:
        TRWV_SetVelocityFile(((const int32_t *)(rawParams))[1], ((char *)(((const uint32_t *)(rawParams))[2])), ((char *)(((const uint32_t *)(rawParams))[3])));
        break;
    case 16:
        TRWV_SetStripOffsets(((const int32_t *)(rawParams))[1], ((const int32_t *)(rawParams))[2], ((const int32_t *)(rawParams))[3]);
        break;
    case 17:
        TRWV_SetVertexFile(((const int32_t *)(rawParams))[1], ((char *)(((const uint32_t *)(rawParams))[2])), ((char *)(((const uint32_t *)(rawParams))[3])));
        break;
    case 18:
        SCEN_WriteAccumulatorFloat(context, TRWV_QueryWaveHeight(((const int32_t *)(rawParams))[1], ((Vector3 *)(((const uint32_t *)(rawParams))[2]))));
        break;
    case 19:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(TRWV_QueryPitch(((Vector3 *)(((const uint32_t *)(rawParams))[1])), ((Vector3 *)(((const uint32_t *)(rawParams))[2])), ((Vector3 *)(((const uint32_t *)(rawParams))[3]))))));
        break;
    case 20:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(TRWV_QueryRoll(((const uint32_t *)(rawParams))[1], ((Vector3 *)(((const uint32_t *)(rawParams))[2])), ((Vector3 *)(((const uint32_t *)(rawParams))[3]))))));
        break;
    case 21:
        TRWV_SetStripDivisions(((const int32_t *)(rawParams))[1], ((const int32_t *)(rawParams))[2], ((const int32_t *)(rawParams))[3]);
        break;
    case 22:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(TRWV_UpdateWaveFlag(((const int32_t *)(rawParams))[1], ((const uint32_t *)(rawParams))[2], ((const int32_t *)(rawParams))[3]))));
        break;
    case 23:
        TRWV_SetLocalOffset(((const int32_t *)(rawParams))[1], ((Vector3 *)(((const uint32_t *)(rawParams))[2])));
        break;
    case 24:
        TRWV_SetColour(((const int32_t *)(rawParams))[1], ((const uint32_t *)(rawParams))[2], ((const uint32_t *)(rawParams))[3], ((const uint32_t *)(rawParams))[4], ((const uint32_t *)(rawParams))[5]);
        break;
    case 200:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(TRWV_LoadBowSprayEmitters(((const int32_t *)(rawParams))[1], ((Vector3 *)(((const uint32_t *)(rawParams))[2])), ((char *)(((const uint32_t *)(rawParams))[3])), ((char *)(((const uint32_t *)(rawParams))[4]))))));
        break;
    case 201:
        TRWV_LoadBowSprayEmitters(((const int32_t *)(rawParams))[1], ((Vector3 *)(((const uint32_t *)(rawParams))[2])), "model/object", "shibu.pvr");
        break;
    case 202:
    case 203:
        TRWV_FreeBowSprayEmitters(((const int32_t *)(rawParams))[1]);
        break;
    case 210:
        TRWV_SetBowSprayColour(((const int32_t *)(rawParams))[1], ((const uint32_t *)(rawParams))[2], ((const uint32_t *)(rawParams))[3], ((const uint32_t *)(rawParams))[4], ((const uint32_t *)(rawParams))[5]);
        break;
    case 300:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(TRWV_LoadShoreModels(
            ((const int32_t *)(rawParams))[1], ((char *)(((const uint32_t *)(rawParams))[2])), ((char *)(((const uint32_t *)(rawParams))[3])), ((char *)(((const uint32_t *)(rawParams))[4])), ((char *)(((const uint32_t *)(rawParams))[5]))))));
        break;
    case 310:
        TRWV_LoadShoreAlpha(((const int32_t *)(rawParams))[1], ((char *)(((const uint32_t *)(rawParams))[2])), ((char *)(((const uint32_t *)(rawParams))[3])));
        break;
    case 311:
        TRWV_SetShoreOffsets(((const int32_t *)(rawParams))[1], ((const int32_t *)(rawParams))[2], ((const int32_t *)(rawParams))[3]);
        break;
    case 312:
        TRWV_BuildShoreStripUVs(((const int32_t *)(rawParams))[1], ((const int32_t *)(rawParams))[2], ((const int32_t *)(rawParams))[3]);
        break;
    case 400:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(TRWV_LoadRippleModel(
            ((const int32_t *)(rawParams))[1], ((char *)(((const uint32_t *)(rawParams))[2])), ((char *)(((const uint32_t *)(rawParams))[3])), ((char *)(((const uint32_t *)(rawParams))[4])), ((char *)(((const uint32_t *)(rawParams))[5]))))));
        break;
    case 401:
        TRWV_StartRipples(((const int32_t *)(rawParams))[1]);
        break;
    case 402:
        TRWV_StopRipples(((const int32_t *)(rawParams))[1]);
        break;
    case 403:
        TRWV_ReleaseRippleModel(((const int32_t *)(rawParams))[1]);
        break;
    case 500:
    case 1000: {
        Character *const character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[2]);
#if SHENMUE_IS_S1
        void **const model = &character->model;
        TRWV_AttachNode(((const int32_t *)(rawParams))[1], (Mt5Object *)*model);
#else
        CharacterAttachmentControl **const model = &character->attachmentControl;
        TRWV_AttachNode(((const int32_t *)(rawParams))[1], (Mt5Object *)*model);
#endif
        break;
    }
    default:
        break;
    }
}

#endif
