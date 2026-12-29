#include "common/types_dc.h"
#include "shenmue_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_navigation_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/motion_dc.h"
#include "s1/face_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/mbst_dc.h"
#include "s1/matrix_stack_dc.h"
#if defined(SHENMUE_TARGET_S1_DC_EU) && defined(SHENMUE_S1_SHC)
#include "s1/initialization_dc.h"
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_DEMO
#include "s1/task/came_dc.h"
#include "s1/character_components_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/task/vf_fighting_style_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/cloth_model_dc.h"
#include "s1/osage_dc.h"
#include "s1/motion_primary_dc.h"
#endif
#include "s1/osage_dc.h"
#include "s1/motion_tmnm_dc.h"
#include "platform/dc/matrix_dc.h"
#if SHENMUE_IS_S1
#include "s1/motion_registry_dc.h"
#include "s1/task/scen/retail_dc.h"
#include <string.h>
void CAME_SetFollowRetractionLimit(float value);
#endif
#endif

#if !SHENMUE_IS_DC || !SHENMUE_IS_DEMO
void Script_SetupClothData(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#if SHENMUE_IS_S1
#if MATCHING
    (void)&character;
#endif
#endif
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
#endif
    if (character)
        CLMD_Setup(character, ((uint8_t)(*((const uint32_t *)((const uint32_t *)(rawParams) + 1)))));
}
#endif

void Script_KaidanUtils(ScenarioContext *context, void *rawParams) {
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(CameraStair_QueryGuideCollision(context, ((const uint32_t *)(rawParams))[1], ((const uint32_t *)(rawParams))[2], ((const CameraStairGuideEntry *)(((const uint32_t *)(rawParams))[3])),
            ((const CameraStairEventEntry *)(((const uint32_t *)(rawParams))[4])), ((const uint32_t *)(rawParams))[5]))));
        break;
    case 1:
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
        CAME_SetFollowRetractionLimit(0.0f);
#endif
        break;
    case 2:
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
        SCEN_WriteAccumulatorFloat(context, CameraStair_ApplyGuideFacingCorrection(context, ((const uint32_t *)(rawParams))[1], ((const uint32_t *)(rawParams))[2], ((const CameraStairGuideEntry *)(((const uint32_t *)(rawParams))[3]))));
#endif
        break;
    case 3:
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(CameraStair_BuildDynamicGuideFromSTIR(context, ((const uint32_t *)(rawParams))[1], ((CameraStairDynamicGuide *)(((const uint32_t *)(rawParams))[2])), ((const int32_t *)(rawParams))[3]))));
#endif
        break;
    case 4:
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
        SCEN_WriteAccumulatorFloat(context, CameraStair_ApplyGuideFacingCorrection(context, ((const uint32_t *)(rawParams))[1], 0, ((const CameraStairGuideEntry *)(((const uint32_t *)(rawParams))[2]))));
#endif
        break;
    default:
        break;
    }
}

void Script_ReadModelFormat7(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#if SHENMUE_IS_S1
#if MATCHING
    (void)&character;
#endif
#endif
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
#if SHENMUE_IS_S1
    if (character)
#endif
        mhndApplyCharaHandTarget(character, *((const int32_t *)((const uint32_t *)(rawParams) + 1)), *((HandPoseRecord *const *)((const uint32_t *)(rawParams) + 2)), *((const int32_t *)((const uint32_t *)(rawParams) + 3)));
#endif
}

void Script_InvestigationUtils(ScenarioContext *context, void *rawParams) {
    Character *first;
    Character *second;
    int32_t result;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#if MATCHING
    (void)&first;
    (void)&second;
#endif
#endif
    switch (((const uint32_t *)(rawParams))[0]) {
    case 0:
#if SHENMUE_IS_DC && SHENMUE_IS_S1
        if (*((const uint32_t *)((const uint32_t *)(rawParams) + 1)) || *((const uint32_t *)((const uint32_t *)(rawParams) + 2))) {
            first = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)((const uint32_t *)(rawParams) + 1)));
            second = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)((const uint32_t *)(rawParams) + 2)));
            result = shenResetCamInteractStates(first, second);
        } else
            result = shenApplyTransformsForInteractStates();
#else
        result = shenResetCamInteractStates(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)((const uint32_t *)(rawParams) + 1))), SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)((const uint32_t *)(rawParams) + 2))));
#endif
        break;
    case 1:
#if SHENMUE_IS_DC && SHENMUE_IS_S1
        result = CACH_BeginTargetMode(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)((const uint32_t *)(rawParams) + 1))), 0xffffU);
#else
        result = CACH_BeginTargetMode(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)((const uint32_t *)(rawParams) + 1))));
#endif
        break;
    case 2:
#if defined(SHENMUE_S1_SHC)
        result = CACH_RequestTargetRelease();
#else
        result = CACH_RequestTargetTransition(2);
#endif
        break;
    case 3:
#if defined(SHENMUE_S1_SHC)
        result = CACH_RequestTargetReturn();
#else
        result = CACH_RequestTargetTransition(3);
#endif
        break;
    case 4:
        result = CACH_UpdateTargetModeStateMachine();
        break;
    case 5:
        result = CACH_UpdateInterpolatedTargetSpeed();
        break;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    case 6:
        result = CACH_BeginTargetMode(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)((const uint32_t *)(rawParams) + 1))), ((uint16_t)(*((const uint32_t *)((const uint32_t *)(rawParams) + 2)))));
        break;
#endif
    case 11:
#if SHENMUE_IS_DC && SHENMUE_IS_S1
        if (*((const uint32_t *)((const uint32_t *)(rawParams) + 2)) == 60)
            result = CACH_BeginInteractionMode(((void *)(*((const uint32_t *)((const uint32_t *)(rawParams) + 1)))), ((int32_t)(*((const uint32_t *)((const uint32_t *)(rawParams) + 2)))));
        else
            result = CACH_BeginInteractionMode(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)((const uint32_t *)(rawParams) + 1))), ((int32_t)(*((const uint32_t *)((const uint32_t *)(rawParams) + 2)))));
#else
        result = CACH_BeginInteractionMode(*((const uint32_t *)((const uint32_t *)(rawParams) + 2)) == 60 ? ((void *)(*((const uint32_t *)((const uint32_t *)(rawParams) + 1)))) : ((void *)(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)((const uint32_t *)(rawParams) + 1))))), ((int32_t)(*((const uint32_t *)((const uint32_t *)(rawParams) + 2)))));
#endif
        break;
    case 12:
        result = CACH_RequestInteractionExit();
        break;
    case 13:
        result = CACH_PollInteractionMode();
        break;
    case 14:
        result = CACH_LoadSpecialAssets(((const SpecialAssetScriptRecord *)(*((const uint32_t *)((const uint32_t *)(rawParams) + 1)))));
        break;
    case 15:
        result = CACH_UpdateSpecialAssetInput();
        break;
    case 16:
        result = CACH_SetSpecialAssetList(((void *)(*((const uint32_t *)((const uint32_t *)(rawParams) + 1)))));
        break;
    case 21:
        CACH_QueueSoundCommands(*((const uint32_t *)((const uint32_t *)(rawParams) + 1)), *((const uint32_t *)((const uint32_t *)(rawParams) + 2)));
        result = 0;
        break;
    default:
        result = -1;
        break;
    }
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(result)));
}

void Script_BeginClipTween(ScenarioContext *context, void *rawParams) {
    FaceClipControllerState *clip;
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#if SHENMUE_IS_S1
    if (!(character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)))))
        return;
    if (!MOTM_HasComponent(character))
        return;
    if (!(clip = ((FaceClipControllerState *)(CLIP_GetWork(character)))))
        return;
#else
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    if (!MOTM_HasComponent(character))
        return;
#endif
#endif
#if !SHENMUE_IS_S1
    clip = ((FaceClipControllerState *)(CLIP_GetWork(character)));
    if (!clip)
        return;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    if (((const uint32_t *)(rawParams))[1])
        CLIP_BeginRotationTween(clip, ((const uint32_t *)(rawParams))[2], ((const int32_t *)(rawParams))[3]);
    else
        CLIP_StopRotationTween(clip);
#endif
}

void Script_ConfigureClipFlags(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
    FaceClipControllerState *clip;
#if SHENMUE_IS_S1
    if (!(character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)))))
        return;
    if (!MOTM_HasComponent(character))
        return;
    if ((clip = ((FaceClipControllerState *)(CLIP_GetWork(character)))))
#else
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    if (!MOTM_HasComponent(character))
        return;
    clip = ((FaceClipControllerState *)(CLIP_GetWork(character)));
    if (clip)
#endif
        FACE_ConfigureClip(clip, ((int8_t)(((const uint32_t *)(rawParams))[1])), ((uint8_t)(((const uint32_t *)(rawParams))[2])));
#endif
}

void Script_motnUtils(ScenarioContext *context, void *rawParams) {
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
        MBST_SetCapacity(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mbstTask, ((const int32_t *)(rawParams))[1]);
#endif
    break;
    case 1: {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
        Character *const character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[1]);
        if (character)
            MOTM_SetBudgeted(character, ((const int32_t *)(rawParams))[2]);
#endif
        break;
    }
    case 2: {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
        Character *const character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[1]);
        if (!character)
            SCEN_WriteAccumulatorWord(context, 0);
        else
            SCEN_WriteAccumulatorWord(context, ((uint32_t)(MOTM_IsBudgeted(character))));
#endif
        break;
    }
    default:
        break;
    }
}

void Script_RotateNodeUtils(ScenarioContext *context, void *rawParams) {
    Vector3 delta;
#if defined(SHENMUE_TARGET_S1_DC_EU) && defined(SHENMUE_S1_SHC)
    Vector3 scale;
#define ROTATE_NODE_SCALE (&scale)
#else
#define ROTATE_NODE_SCALE ((const Vector3 *)(params[1]))
#endif
    Vector3i rotation = SHEN_ZERO;
    Vector3i *const angles = &rotation;
    Character *character;
#if SHENMUE_IS_S1
    MotionInformationWork *motion;
#else
    MotionInformationPrefix *motion;
#endif
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    character = SCEN_FindCharacterByFunctionId(context, params[0]);
    if (!character)
        return;
#if defined(SHENMUE_TARGET_S1_DC_EU) && defined(SHENMUE_S1_SHC)
    scale = *(const Vector3 *)params[1];
    if (g_framePresentationPermission == 2) {
        scale.x /= 0.0625f;
        scale.y /= 0.0625f;
        scale.z /= 0.0625f;
    } else if (g_framePresentationPermission >= 0) {
        scale.x /= 1.1875f;
        scale.y /= 1.1875f;
        scale.z /= 1.1875f;
    }
    if (g_framePresentationPermission == 1) {
        scale.x *= 0.0625f;
        scale.y *= 0.0625f;
        scale.z *= 0.0625f;
    } else if (g_framePresentationPermission >= 0) {
        scale.x *= 1.1875f;
        scale.y *= 1.1875f;
        scale.z *= 1.1875f;
    }
#endif
    if (!(motion = MOTN_getMOTM(character))) {
        SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        return;
    }
    MOTI_GetRootDisplacement(motion, &delta);
    if (params[2]) {
        int32_t *yaw;
#if MATCHING
        (void)&yaw;
#endif
        CHAR_GetLocalRotation(character, angles);
        PushUnitMatrix();
        yaw = &angles->y;
        MATRIX_CALL(RotateAroundY_Wrapper)(-*yaw);
        MATRIX_CALL(TransformPoint)(&delta, &delta);
        (&delta)->x = (&delta)->x * ROTATE_NODE_SCALE->x;
        (&delta)->y = (&delta)->y * ROTATE_NODE_SCALE->y;
        (&delta)->z = (&delta)->z * ROTATE_NODE_SCALE->z;
        MATRIX_CALL(Pop)(1);
        PushUnitMatrix();
        MATRIX_CALL(RotateAroundY_Wrapper)(*yaw);
        MATRIX_CALL(TransformPoint)(&delta, &delta);
        MATRIX_CALL(Pop)(1);
        CHAR_SetWorldDisplacement(character, &delta);
    } else {
        (&delta)->x = (&delta)->x * ROTATE_NODE_SCALE->x;
        (&delta)->y = (&delta)->y * ROTATE_NODE_SCALE->y;
        (&delta)->z = (&delta)->z * ROTATE_NODE_SCALE->z;
        CHAR_AddAccumulatedDisplacement(character, &delta);
    }
}
#undef ROTATE_NODE_SCALE

void Script_SetLookPointDetails(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    if (character)
        SetLookPointDetails(character, ((int32_t)(words[1])), ((const Vector3 *)(words[2])), ((int32_t)(words[3])));
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1

void Script_motiLoad(ScenarioContext *context, void *params) {
    uint32_t handle;

    if (strcmp("M_MOBJ.BIN", ((const char *)(((const uint32_t *)(params))[2]))) == 0 || strcmp("M_MDOR.BIN", ((const char *)(((const uint32_t *)(params))[2]))) == 0)
        handle = MOTN_LoadFromDirectory("misc", ((const char *)(((const uint32_t *)(params))[2])));
    else
        handle = MOTN_AllocateMOTN(((int32_t)(((const uint32_t *)(params))[0])), ((const uint32_t *)(params))[1], ((const char *)(((const uint32_t *)(params))[2])));
    SCEN_WriteAccumulatorWord(context, handle);
}

#endif

void Script_HandleLookPoint(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_S1
    MotionInformationWork *motion;
    Character *character;
    uint32_t result = 0;
    character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[0]);
    SCEN_WriteAccumulatorWord(context, result);
    if (!character)
        return;
    if (!(motion = MOTN_getMOTM(character))) {
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        goto done;
    }
    if (((const int32_t *)(rawParams))[1] >= 0) {
        result = MOTI_SelectLookPointAnimation(motion, ((const Vector3 *)(((const uint32_t *)(rawParams))[2])), 0);
        motion->rootAngleFlags &= ~1U;
        motion->rootAngleFlags &= ~2U;
        motion->rootAngleFlags &= ~0x2000U;
        Script_SetLookPointDetails(context, rawParams);
        motion->motionControlLock = 1;
    } else {
        motion->motionControlLock = 0;
        MOTN_RequestSecondaryMotionStop(motion);
        motion->rootAngleFlags &= ~1U;
        motion->rootAngleFlags &= ~2U;
        motion->rootAngleFlags &= ~0x2000U;
        Script_SetLookPointDetails(context, rawParams);
    }
    SCEN_WriteAccumulatorWord(context, result);
done:;
#else
    uint32_t result;
    Character *character;
    MotionInformationPrefix *motion;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(0)));
    if (!character)
        return;
    motion = MOTN_getMOTM(character);
    if (!motion) {
        MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    result = 0;
    if (((const int32_t *)(rawParams))[1] >= 0)
        result = MOTI_SelectLookPointAnimation(motion, ((const Vector3 *)(((const uint32_t *)(rawParams))[2])), 0);
    else {
        MOTI_StopLookPointMotion(motion);
    }
    motion->motionStateFlags &= 0xffffdffcU;
    Script_SetLookPointDetails(context, rawParams);
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(result)));
#endif
}

void Script_HandleLookPointAnimationUpdate(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_S1
    MotionInformationWork *motion;
    Character *character;
    uint32_t result = 0;
    character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[0]);
    SCEN_WriteAccumulatorWord(context, result);
    if (!character)
        return;
    if (!(motion = MOTN_getMOTM(character))) {
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        goto done;
    }
    if (((const int32_t *)(rawParams))[1] >= 0) {
        result = MOTI_SelectLookPointAnimation(motion, ((const Vector3 *)(((const uint32_t *)(rawParams))[2])), 1);
        motion->rootAngleFlags &= ~1U;
        motion->rootAngleFlags &= ~2U;
        motion->rootAngleFlags &= ~0x2000U;
        Script_SetLookPointDetails(context, rawParams);
        motion->motionControlLock = 1;
    } else {
        MOTN_RequestSecondaryMotionStop(motion);
        motion->motionControlLock = 0;
        motion->rootAngleFlags &= ~1U;
        motion->rootAngleFlags &= ~2U;
        motion->rootAngleFlags &= ~0x2000U;
        Script_SetLookPointDetails(context, rawParams);
    }
    SCEN_WriteAccumulatorWord(context, result);
done:;
#else
    uint32_t result;
    Character *character;
    MotionInformationPrefix *motion;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(0)));
    if (!character)
        return;
    motion = MOTN_getMOTM(character);
    if (!motion) {
        MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    result = 0;
    if (((const int32_t *)(rawParams))[1] >= 0)
        result = MOTI_SelectLookPointAnimation(motion, ((const Vector3 *)(((const uint32_t *)(rawParams))[2])), 1);
    else {
        MOTI_StopLookPointMotion(motion);
    }
    motion->motionStateFlags &= 0xffffdffcU;
    Script_SetLookPointDetails(context, rawParams);
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(result)));
#endif
}

void Script_tmnmUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_S1
    Character *character;
    TmnmWork *work;
    character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[0]);
    if (!character)
        return;
    work = TMNM_GetWork(character);
    if (((const uint32_t *)(rawParams))[1])
        TMNM_BindSequence(work, ((Mt5Object *)(character->model)), ((const TmnmSequenceHeader *)(MOTN_GetDataForAnimId(((uint16_t)(((const uint32_t *)(rawParams))[1]))))));
    if (!(((const float *)(rawParams))[2] < 0.0f))
        work->startFrame = ((const float *)(rawParams))[2];
    if (!(((const float *)(rawParams))[3] < 0.0f))
        work->endFrame = ((const float *)(rawParams))[3];
    if (!(((const float *)(rawParams))[4] < 0.0f))
        work->frame = ((const float *)(rawParams))[4];
    if (((const float *)(rawParams))[5] < -32767.0f)
        work->frameStep = ((const float *)(rawParams))[5];
    if (((const int32_t *)(rawParams))[6] >= 0)
        work->flags = ((const int32_t *)(rawParams))[6] ? ((uint16_t)(work->flags | ((const uint32_t *)(rawParams))[6])) : 0;
#else
    Character *character;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    if (character)
        TMNM_SetParameters(
            character, ((const uint32_t *)(rawParams))[1], ((const float *)(rawParams))[2], ((const float *)(rawParams))[3], ((const float *)(rawParams))[4], ((const float *)(rawParams))[5], ((const int32_t *)(rawParams))[6]);
#endif
}

void Script_motmUtilsEx(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_S1
    Character *character;
    MotionInformationWork *motion;
    uint32_t result = 0;
    if (((const uint32_t *)(rawParams))[0] == 5U)
        result = ((uint32_t)(MOTN_GetFrameCountFromAnimId(((uint16_t)(((const uint32_t *)(rawParams))[2])))));
    else if (((const uint32_t *)(rawParams))[0] == 7U)
        result = ((uint32_t)(MOTN_GetAnimationFlag(((uint16_t)(((const uint32_t *)(rawParams))[2])))));
    else {
        character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[1]);
        if (!character) {
            SCEN_WriteAccumulatorWord(context, 0);
            return;
        }
        if (!(motion = MOTN_getMOTM(character))) {
            SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
#if MATCHING
            goto done;
#else
            return;
#endif
        }
        switch (((const uint32_t *)(rawParams))[0]) {
        case 0:
            motion->blendMode = ((uint8_t)(((const uint32_t *)(rawParams))[2]));
            break;
        case 1:
            result = ((uint32_t)(((int32_t)(((int8_t)(motion->blendMode))))));
            break;
        case 2:
            result = ((uint32_t)(MOTN_GetFrameCountFromAnimId(((uint16_t)(MOTN_GetSignedCurrentAnimationId(motion))))));
            break;
        case 3:
            result = ((uint16_t)(MOTN_GetSignedCurrentAnimationId(motion)));
            break;
        case 4:
            result = ((uint32_t)(MOTI_GetCameraPresetMetric(motion)));
            break;
        case 6:
            motion->pendingTurnEulerDelta.y = ((const int32_t *)(rawParams))[2];
            break;
        case 8:
            result = motion->motionFlags & 4U;
            break;
        case 9:
            result = ((uint32_t)(((int32_t)(((int16_t)(motion->headLookTimer))))));
            break;
        case 10:
            result = motion->motionFlags & 0x10000U;
            break;
        case 11:
            motion->rootAngleFlags |= 0x200000U;
            break;
        case 12:
            motion->rootAngleFlags &= ~0x200000U;
            break;
        case 13:
            if (motion->interpolationMode == 4) {
                motion->forcedFrameTime = MOTI_GetTransitionFrame(motion);
#if defined(SHENMUE_S1_SHC)
                if (((motion->motionFlags & 0x80000U) ? 1 : 0) != MOTN_HasMirrorRecord(motion->lookupAnimId))
#else
                if (((motion->motionFlags & 0x80000U) ? 1 : 0) != ((int32_t)(MOTN_FindAnimationExtraRecord(motion->lookupAnimId, 19))))
#endif
                    motion->motionFlags |= 0x80U;
                motion->pendingAnimId = motion->lookupAnimId;
                result = 1;
            } else
                result = 0;
            break;
        case 14:
            motion->rootTransformBlend = ((const float *)(rawParams))[2];
            break;
        }
    }
    SCEN_WriteAccumulatorWord(context, result);
    return;
#if MATCHING
done:;
#endif
#else
    uint32_t mode;
    Character *character;
    uint32_t result;
    mode = *((const uint32_t *)(rawParams));
    if (mode == 5U) {
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(MOTN_GetFrameCountFromAnimId(((uint16_t)(((const uint32_t *)(rawParams))[2]))))));
        return;
    }
    if (mode == 7U) {
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(MOTN_GetAnimationFlag(((uint16_t)(((const uint32_t *)(rawParams))[2]))))));
        return;
    }
    character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[1]);
    if (!character) {
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(0)));
        return;
    }
    {
MotionInformationPrefix *const motionPointer = MOTN_getMOTM(character);
    if (!motionPointer) {
        MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    {
MotionInformationPrefix *motion = motionPointer;
    const uint16_t currentAnimation = motion->currentAnimationId;
    uint32_t *stateFlags = &(motion->motionStateFlags);
    int32_t *pendingTurnYaw = &(motion->pendingTurnYaw);
    result = 0;
    switch (mode) {
    case 0:
        motion->blendMode = ((uint8_t)(((const uint32_t *)(rawParams))[2]));
        break;
    case 1:
        result = ((uint32_t)(((int32_t)(((int8_t)(motion->blendMode))))));
        break;
    case 2:
        result = ((uint32_t)(MOTN_GetFrameCountFromAnimId(currentAnimation)));
        break;
    case 3:
        result = currentAnimation;
        break;
    case 4:
        result = ((uint32_t)(MOTI_GetCameraPresetMetric(&(*motion))));
        break;
    case 6:
        (*pendingTurnYaw) = ((const int32_t *)(rawParams))[2];
        break;
    case 8:
        result = motion->motionFlags & 4U;
        break;
    case 9:
        result = ((uint32_t)(((int32_t)(((int16_t)(motion->headLookTimer))))));
        break;
    case 10:
        result = motion->motionFlags & 0x10000U;
        break;
    case 11:
        (*stateFlags) |= 0x200000U;
        break;
    case 12:
        (*stateFlags) &= ~0x200000U;
        break;
    default:
        break;
    }
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(result)));

}

}
#endif
}

void Script_MotStepUtil(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    uint32_t value;
#if MATCHING
    (void)&value;
    (void)&context;
    (void)&rawParams;
#endif
    value = *((const uint32_t *)((const uint32_t *)(rawParams) + 1));
    STEP_SetParameter(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams))), ((StepParameter)(((uint8_t)(value >> 8)))), ((uint8_t)(value)));
#else
    Character *character;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    STEP_SetParameter(character, ((StepParameter)(((uint8_t)(*((const uint32_t *)((const uint32_t *)(rawParams) + 1)) >> 8)))), ((uint8_t)(*((const uint32_t *)((const uint32_t *)(rawParams) + 1)))));
#endif
#endif
}

