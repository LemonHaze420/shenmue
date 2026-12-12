#include "common/types_dc.h"
#include "shenmue_dc.h"
#include <umachine.h>
#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/initialization_dc.h"
#include "s1/character_components_dc.h"
#include "s1/input_dc.h"
#include "s1/lighting_dc.h"
#include "s1/collision_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/wave_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/motion_dc.h"
#include "s1/player_control_dc.h"
#include "s1/room_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/task/compass_dc.h"
#include "s1/task/cdtt_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/scrl_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/mdlm_dc.h"
#include "s1/task/map_preview_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/effe_registry_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/time_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/ui_dc.h"
#include "s1/task/qte_dc.h"
#include <string.h>

void Script_SetCameraFlags(ScenarioContext * unused, void *params) {
    g_lookAroundAuthorEnabled = *((const int32_t *)(params));
}

void Script_SetCamFactor(ScenarioContext * unused, void *params) {
    g_lookAroundCameraBias = *((const float *)(params));
}

void Script_camSetRotationStepSize(ScenarioContext * unused, void *params) {
    float distance;
    g_camera_rot_step_lock = *((const int32_t *)(params));
    if (g_camera_rot_step_lock < 0)
        g_camera_rot_step_lock = 0;
    else if (g_camera_rot_step_lock > 5)
        g_camera_rot_step_lock = 5;
    distance = ((float)(g_camera_rot_step_lock + 1)) * 0.5f + 0.02f;
    g_lookAroundCameraDistance = 0.45f;
    if (distance >= 0.45f)
        g_lookAroundCameraDistance = distance;
}

void Script_LightUtils(ScenarioContext * unused, void *params) {
    uint32_t index;
    const uint32_t *const words = ((const uint32_t *)(params));
    index = words[0];
    switch (words[1]) {
    case 0:
        SetLightBaseType(index, words[2]);
        break;
    case 1:
        LGHT_TrialColourModeNullsub(index, words[2]);
        break;
    case 2:
        SetRGBStruct(index, ((const Vector4 *)(words[2])));
        break;
    case 3:
        LGHT_TrialIntensityModeNullsub(index, words[2]);
        break;
    case 4:
        SetLightIntensity(index, u32AsFloat((uint32_t)(words[2])));
        break;
    case 5:
        SetLightFalloffRangeByIndex(index, u32AsFloat((uint32_t)(words[2])));
        break;
    case 6:
        SetLightFalloff(index, *((const float *)(words[2])));
        break;
    case 7:
        SetLightDirectionVectorByIndex(index, ((const Vector3 *)(words[2])));
        break;
    case 8:
        SetEffectTransformByIndex(index, ((const Vector3 *)(words[2])));
        break;
    case 9:
        LGHT_TrialDirectionModeNullsub(index, words[2]);
        break;
    case 10:
        SetLightAngleByIndex(index, ((int32_t)(words[2])));
        break;
    case 11:
        SetLightSpecialFlag(index, words[2] != 0);
        break;
    }
}

void Script_lightSetGlobalLightAndKey(ScenarioContext * unused, void *params) {
    Vector3 direction;
    Vector4 colour;
    const float *const values = ((const float *)(params));
    colour.x = values[0];
    colour.y = values[0];
    colour.z = values[0];
    colour.w = values[0];
    lightSetGlobalSceneLighting(&colour);
    direction.x = values[1];
    direction.y = values[2];
    direction.z = values[3];
    SetEffectTransformByIndex(0, &direction);
    colour.x = 1.0f;
    colour.y = values[4];
    colour.z = values[5];
    colour.w = values[6];
    SetRGBStruct(0, &colour);
}

void Script_SetupLightFromTable(ScenarioContext * unused, void *params) {
    LGHT_Parse(*((const uint32_t *)(params)));
}

void Script_cdttLoadScrUtils(ScenarioContext * unused, void *params) {
    const uint32_t mode = *((const uint32_t *)(params));
    if (!mode)
        BeginLoadingScreen();
    else if (mode == 1)
        EndLoadingScreen();
}

void Script_motiLoad(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    context->stack->accumulator = ((uint32_t)(MOTN_AllocateMOTN(((int32_t)(words[0])), words[1], ((const char *)(words[2])))));
}

#define SCENARIO_SCNF_SLOT(index, handler) int32_t handler(ScenarioContext *, void *);
#include "s1/task/scenario_dispatch_dc.def"
#undef SCENARIO_SCNF_SLOT

int32_t SCNF_RequestBinarySelector(ScenarioContext *context, void *params) {
    int32_t started;
    const uint32_t *const words = ((const uint32_t *)(params));
    started = UI_ICSpBeginBinarySelector(words[0], words[1], words[2], words[3], words[4]);
    if (((uint8_t)(started)))
        return 0;
    context->stack->accumulator = 0xffffffffU;
    return 0x10000;
}

int32_t SCNF_GetBinarySelectorResult(ScenarioContext *context, void * unused) {
    if (!((uint8_t)(UI_ICSpBinarySelectorComplete())))
        return 0;
    context->stack->accumulator = ((uint16_t)(UI_ICSpGetSelectedHelpToken()));
    return 0x10000;
}

int32_t SCNF_ReservedActionSelectorBegin(ScenarioContext * unused, void * unused1) {
    return 0x10000;
}

int32_t SCNF_ReservedActionSelectorEnd(ScenarioContext * unused, void * unused1) {
    return 0x10000;
}

int32_t SCNF_ReservedHelpSelectorBegin(ScenarioContext * unused, void * unused1) {
    return 0x10000;
}

int32_t SCNF_ReservedHelpSelectorEnd(ScenarioContext * unused, void * unused1) {
    return 0x10000;
}

int32_t SCNF_ReservedAlternateHelpSelectorBegin(ScenarioContext * unused, void * unused1) {
    return 0x10000;
}

int32_t SCNF_ReservedAlternateHelpSelectorEnd(ScenarioContext * unused, void * unused1) {
    return 0x10000;
}

int32_t SCNF_ReservedHelpMessageBegin(ScenarioContext * unused, void * unused1) {
    return 0x10000;
}

int32_t SCNF_ReservedHelpMessageEnd(ScenarioContext * unused, void * unused1) {
    return 0x10000;
}

int32_t SCNF_ReservedCassetteBegin(ScenarioContext * unused, void * unused1) {
    return 0x10000;
}

int32_t SCNF_ReservedCassetteEnd(ScenarioContext * unused, void * unused1) {
    return 0x10000;
}

#define SCENARIO_SHENMUE_SLOT(index, handler) void handler(ScenarioContext *, void *);
#include "s1/task/scenario_dispatch_dc.def"
#undef SCENARIO_SHENMUE_SLOT
#define SCENARIO_DOOR_SLOT(index, handler) void handler(ScenarioContext *, void *);
#include "s1/task/scenario_dispatch_dc.def"
#undef SCENARIO_DOOR_SLOT

void Script_SetFrameClock(ScenarioContext * unused, void *params) {
    CAME_SetTwoCharacterParameterOffset(*((const float *)(params)));
}

void SPLW_Allocate(Character *character) {
    SplineWalkWork *const work = ((SplineWalkWork *)(AllocateHeapMemoryMODL(character, COMPONENT_SPLW, sizeof(SplineWalkWork), SPLW_Callback)));
    CHAR_SetComponentActive(character, COMPONENT_SPLW, 0);
    work->owner = character;
    work->sample.path = nullptr;
    work->sample.frame = 0.0f;
    work->sample.speed = 0.0f;
    work->sample.remaining = 0.0f;
}

void Script_splwSetPosition(ScenarioContext *context, void *params) {
    Vector3 position;
    Character *character;
    SplineWalkWork *work;
    const uint32_t *path;
    const float *frame;
    float length;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    work = ((SplineWalkWork *)(GetHeapMemoryForMODL(character, COMPONENT_SPLW)));
    path = &((const uint32_t *)(params))[1];
    length = SPLN_GetLength(((const void *)(*path)));
    frame = &((const float *)(params))[2];
    if (!(*frame < 0.0f || length < *frame)) {
        work->sample.path = ((const void *)(*path));
        work->sample.frame = *frame;
        work->sample.speed = ((const float *)(params))[3];
        work->sample.remaining = ((const float *)(params))[4];
        SPLN_EvaluatePosition(&work->sample, &position);
        CHAR_SetWorldPosition(character, &position);
        CHAR_SetComponentActive(character, COMPONENT_SPLW, 1);
        SCEN_WriteAccumulatorBoolean(context, 1);
    } else {
        SCEN_WriteAccumulatorBoolean(context, 0);
    }
}

void Script_splwGetState(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorBoolean(context, CHAR_IsComponentActive(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params))), COMPONENT_SPLW));
}

void SPLW_Callback(Character *character, void *payload) {
    float speed;
    Vector3 position;
    Vector3 previous;
    int32_t yaw;
    SplineWalkWork *const work = ((SplineWalkWork *)(payload));
    speed = work->sample.speed;
    if (work->sample.remaining != 0.0f) {
        const float magnitude = speed < 0.0f ? -speed : speed;
        const float remaining = work->sample.remaining - magnitude;
        if (remaining < 0.0f) {
            work->sample.remaining = 0.0f;
            CHAR_SetComponentActive(character, COMPONENT_SPLW, 0);
        } else {
            work->sample.remaining = remaining;
        }
    }

    CHAR_GetPosition(character, &previous);

    SPLN_EvaluatePosition(&work->sample, &position);
    yaw = Shenmue_Atan2Fixed(position.x - previous.x, position.z - previous.z);
    CHAR_SetWorldYaw(character, yaw);
    CHAR_SetWorldPosition(character, &position);
}

void Script_mdlmRequestCommand(ScenarioContext * unused, void *params) {
    const uint32_t command = *((const uint32_t *)(params));
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    MDLM_RequestCommandNullsub(control->modelLoaderTask, command);
}

void Script_motiSetHeadLookLimits(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    if (!character)
        return;
    {
MotionInformationPrefix *const motion = MOTN_getMOTM(character);
    if (motion) {


        motion->headLookAnglePrevious = ((int16_t)(words[1]));
        motion->headLookBlendTimer = ((int16_t)(words[2]));
    } else {
        MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    }

}
}

void Script_roomLoad(ScenarioContext * unused, void * unused1) {
    ROOM_Load();
    {
MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    MapPreviewWork *const work = ((MapPreviewWork *)(HLib_GetTaskDataForTask(control->unknownTask)));
    {
    struct Vector3 initialValue2 = {0};
    initialValue2.x = 0.0f;
    initialValue2.y = 0.0f;
    initialValue2.z = 0.0f;
    work->position = initialValue2;
}
    work->yaw = 0;
    work->retained14 = 0;
    work->retained10 = 0;
    work->enabled = 0;
    work->draw = 0;

}
}

void Script_roomRequest(ScenarioContext * unused, void *params) {
    MapControlData *control;
    const uint32_t *const words = ((const uint32_t *)(params));
    control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    {
MapPreviewWork *const work = ((MapPreviewWork *)(HLib_GetTaskDataForTask(control->unknownTask)));

    if (u32AsFloat((uint32_t)(words[4])) == 0.0f) {
        ROOM_Generate(words[1], ((int32_t)(words[2])), ((int32_t)(words[3])));
    } else {
        Vector2 first = {0};
    first.x = u32AsFloat((uint32_t)(words[4]));
    first.y = u32AsFloat((uint32_t)(words[5]));
        {
Vector2 second = {0};
    second.x = u32AsFloat((uint32_t)(words[6]));
    second.y = u32AsFloat((uint32_t)(words[7]));
        ROOM_GenerateWithExclusion(words[1], ((int32_t)(words[2])), ((int32_t)(words[3])), &first, &second);
    
}
}
    work->enabled = 1;
    control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    HLib_ResumeTask(control->unknownTask);

}
}

void Script_roomSetReference(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    MapPreviewWork *const work = ((MapPreviewWork *)(HLib_GetTaskDataForTask(control->unknownTask)));
    work->draw = ((int32_t)(words[1]));
    work->position = *((const Vector3 *)(words[2]));
    work->yaw = ((int32_t)(words[3]));
    work->retained10 = ((uintptr_t)(ROOM_GetQuery()));
    context->stack->accumulator = work->retained10;
}

void Script_roomStoreHandle(ScenarioContext * unused, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    MapPreviewWork *const work = ((MapPreviewWork *)(HLib_GetTaskDataForTask(control->unknownTask)));
    CHRD_GetLocalPosition(((int16_t)(words[1])))->mapQuery = ((void *)(work->retained10));
}

void Script_cpctSetLastOperand(ScenarioContext * unused, void *params) {
    g_cpctLastOperand = *((const uint32_t *)(params));
}

void Script_TrialTimeQuery(ScenarioContext *context, void * unused) {
    context->stack->accumulator = TIME_TrialReservedQuery() ? 0xffffffffU : 0U;
}

void Script_lightSetSlotEnabled(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    if (words[1] == 0xffffffffU)
        context->stack->accumulator = GetLightEnabled(words[0]);
    else
        lightSetSlotEnabled(words[0], words[1]);
}

void Script_LoadTrialSubtitle(ScenarioContext *context, void *params) {
    context->stack->accumulator = ((uintptr_t)(TrialSubtitle_Load(((const char *)(*((const uint32_t *)(params)))))));
}

void Script_DebugTrap(ScenarioContext * unused, void * unused1) {
    trapa(0x30);
}

void Script_TrialReservedEffectRequest(ScenarioContext * unused, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    EFFE_TrialReservedRequest(words[0], words[1], u32AsFloat((uint32_t)(words[2])), u32AsFloat((uint32_t)(words[3])), words[4]);
}

void Script_TrialReservedMapRequest(ScenarioContext * unused, void *params) {
    MAPCTRL_TrialReservedRequest(*((const uint32_t *)(params)));
}

#define SCENARIO_PRESERVE_SLOT(index)                                                                                                                          \
    void Script_NoOp_##index(ScenarioContext *unusedContext, void *unusedParams) {                                                                                                      \
    }
#include "s1/task/scenario_dispatch_dc.def"
#undef SCENARIO_PRESERVE_SLOT

void Script_TrialReservedMotionScale(ScenarioContext * unused, void * unused1) {
}

void Script_TrialReservedCameraState(ScenarioContext * unused, void * unused1) {
}

void Script_TrialReservedSceneId(ScenarioContext * unused, void * unused1) {
}

void Script_TrialReservedGachapon(ScenarioContext * unused, void * unused1) {
}

void Script_TrialReservedTimedTransition(ScenarioContext * unused, void * unused1) {
}

void DSWK_Nullsub(ScenarioContext * unused, void * unused1) {
}

SHEN_ARRAY(ShenmueScenarioFunction, kShenmueScenarioFunctionCount, ShenmueScriptFuncs) = {
    Script_sprintf, Script_scenSetMapEvTbl, Script_scenCreateTask, Script_srchControl,
    Script_scenCheckCharaExist, Script_ryoSetChara, Script_PrintDebugString, Script_SetTaskExecutionSuspended,
    Script_AddCharacterHandler, Script_MathUtils, Script_SetTaskDataValue, Script_CheckTargetWithinAngleRange,
    Script_fixoSetAttachmentOffset, Script_vfTransitionToInactive, Script_SetGameStateTo, Script_NoOp_15,
    Script_SetCameraFieldOfView, Script_seqEnterEvtCam, Script_IsInEventCam, Script_seqSetPlayRoot,
    Script_GetCurrentFrameCount, Script_AllocSpline, Script_UpdateGameState_Camera, Script_seqGetCamInterpActive,
    Script_EVT_SetPosition, Script_EVT_GetPosition, Script_CalculateMatrixRotationFromParams, Script_fixoClearAttachment,
    Script_mtwkGetSetRotation, Script_EVT_SetRotation, Script_EVT_SetFacingTowardPoint, Script_charaDisplay,
    Script_scenToggleCharaFlag, Script_mapEvUtils, Script_mapEvGetCurrentEvt, Script_scenSetAssignCVWK,
    Script_SetOrGetWOCCValue, Script_clmdSetFlags, Script_GetCurrentEntryPoint, Script_hmdlApplyScale,
    Script_PlayCharaMotion, Script_IsCharaMotionFinished, Script_RotateNodeUtils, Script_GetCharaMotionRemainingFramesScaled,
    Script_SetCharaLookAtPosition, Script_ryoControl, Script_filmCheckOrSetTransitionUtil, Script_set_val_to_1,
    Script_shenRequestGameModuleTransition, Script_GetControllerInput, Script_GetInputData, Script_ccowSetDistanceInteractLimits,
    Script_get_WOCC_0, Script_vfUtils, SCN_Enqueue_VFGI, Script_handGetNamed,
    Script_NoOp_56, Script_NoOp_57, Script_NoOp_58, Script_cassetteUtils,
    Script_SetOwnedItemMenuFlagIfOwned, Script_GetCassetteFlags, Script_GetCassetteFlags_0, Script_GetOwnedItemCount,
    Script_motmToggleFlags, Script_cpctFlagUtil, Script_charaToggleMotEnabled, Script_MoveObjectToObject,
    Script_shenSetCameraPosAndTarget, Script_ptmvControlTrailFollow, Script_ccowUtils, Script_sakuraUtils,
    Script_InitSakuraEffectTasks_0, Script_SetFogColour, Script_GetFogColour, Script_SetFogEnabled,
    Script_LineWalkUtils, Script_SetMapControlTaskFlag, Script_SetCharaMotionPlaybackRate, Script_FloatUtils,
    Script_shenSeqUtils, Script_scenUtils, Script_CPCTRelated, Script_SetHomeArea,
    Script_SetShouldSleepFlag, Script_GetCPCTFlags, Script_SetNewDateTimeWrapper, Script_CompareDates,
    Script_SetNewDateTime, Script_ReturnTimeDate, Script_TrialTimeQuery, Script_IncrementDateTimeByNum,
    Script_SetDateAndTime_Wrapper, Script_ccowSetHeightMode, Script_handSetFloatsFor, Script_shenGetStats,
    Script_SetStats, Script_vfSetup, Script_shenSetLightingMode, Script_lightResetSlotToDefaults,
    Script_lightSetGlobalSceneLighting, Script_lightSetSlotEnabled, Script_LightUtils, Script_lightResetAndEnableDefaultSlot,
    Script_lightDirLightEnable, Script_lightEnablePointLightAt, Script_lightSpotLightEnable, Script_SetCycleManagerData,
    Script_executeAicaCommand, Script_ShowUIMessageFromID, Script_SetCameraSettings, Script_SetFogFlags,
    Script_SetMotnFlags, Script_LODUtils, Script_charaSetClipAngle, Script_SetCurrentScrollEnabled,
    Script_facemotUtils, Script_FaceEx, Script_splwSetPosition, Script_splwGetState,
    Script_motmGetCharaFlags, Script_flmwAttachLoadActor, Script_flmwFinalizeLoadDetach, Script_forkSetForkHeightTarget,
    Script_forkUpdateForkHeightLerp, Script_forkAttachLoadActor, Script_forkAdjustCharacterMovementBasedOnDistance, Script_forkSetForkHeightStepRate,
    Script_forkSetSoundBankDetails, Script_CharHandlers, Script_SetClipperFlag, Script_faceSetGeneratedLipCues,
    Script_motiLoad, Script_NoOp_133, Script_NoOp_134, Script_ptmvSetFollowTuning,
    Script_GetFightingStats, SCN_GetIsFighting, Script_InterpolateAndScaleAngles, Script_NoOp_139,
    Script_SetImageModuleTaskDataFlag, Script_ComputeBoneMidpoint, Script_cuffUtils, Script_CreateNPCImageModule,
    Script_CEWPRelated, Script_scenToggleActiveFor, Script_CopyAndModifyChid, Script_mdlmRequestCommand,
    Script_FACE_LCG, Script_NoOp_149, Script_ProcessSubtitleText, Script_GetTaskData_0,
    Script_mapmSetRenderFlag, Script_FaceLookAtTargetUtils, Script_ScenDataUtil, Script_ReallocateUNFO,
    Script_motmSetBlendFrames, Script_SetMotnFlag, Script_motiSetHeadLookLimits, SCN_SetFightBattleType,
    Script_convCtrlCamApply, Script_RequestFightAnimation, Script_SetRyoMotionDetails, Script_NoOp_163,
    Script_NoOp_164, Script_ReturnBooleanFalse, Script_NoOp_166, Script_ReturnFloatZero,
    Script_scenToggleVisibleFor, Script_shenCashUtils, Script_SetICval, Script_NoOp_171,
    Script_convSetCamInactiveFlag, Script_SetAnimatedSequenceCollisionCheckDisabled, Script_SetDynamicMapTransform, Script_GULLProgram_Utils,
    Script_NoOp_176, Script_CheckIsInsideCullVolume, Script_convGetIsActive, Script_UpdateCCOWCandidateObjects,
    Script_SpriteUtils, Script_GetConversationDetails, Script_vfToggleBattleState, Script_GetRemainingFrames,
    Script_vfConfigureFormationGroup, Script_CheckTaskStatus, Script_maprLoadRes, Script_FGTM_Utils,
    Script_SetStaticSceneObjectTransformSource, Script_InsertObjectIntoXFormStack, Script_SetStaticSceneObjectTransform, Script_CewpFind,
    Script_LoadCharacterDefinition, Script_shenGetTaskBase, Script_NoOp_176, Script_vfStageAssignRingBoundary,
    Script_ReadModelFormat7, Script_lightSetGlobalLightAndKey, Script_SetCameraCollisionEnabled, Script_SetPackTaskFlags,
    Script_GetDataFromFightProgram, Script_charaPosRotUtils, Script_LoadVoiceFile, Script_HandleLookPoint,
    Script_SetCCOW_Flags, Script_SetVfSkillFlags, Script_GetMotionFlag200, Script_cpctGetCurrControlMode,
    Script_GetCurrentControlPointCode, Script_ParseDigitsForInt, Script_navSetCurrentPos, Script_cpctStateUtils,
    Script_HasMotionRootAngleFlags2003, Script_RunAuthorAndSetState, Script_ShowTrialSubtitle, Script_HideTrialSubtitle,
    Script_SetCamShake, Script_CPCT_related_0, Script_GetAuthorState_And_SetCamPos, Script_NoOp_219,
    Script_NoOp_220, Script_LoadHandMot, Script_FreeTaskData, Script_ResetHandMotion,
    Script_roomLoad, Script_roomRequest, Script_roomSetReference, Script_roomStoreHandle,
    Script_TrialReservedMapRequest, Script_LoadTrialSubtitle, Script_fixoAttachEx, Script_SetNewHandMotion,
    Script_GetHandControlBit3, Script_ConfigHandMotionIK, Script_handSetFor, Script_SetHandRootRotation,
    Script_tmnmUtils, Script_NoOp_237, Script_NoOp_237, Script_ccowUnknown,
    Script_charaHasMotionwork, Script_TELMUtils, Script_GetHighestIntersectionAtLocalPoint, Script_LoadSND_Wrapper,
    Script_lightCreatePoint, Script_MotStepUtil, Script_walk3D, Script_charaVisUtils,
    Script_ReinitFightState, Script_fightingStyle, Script_tmnmCheckState, Script_tmnmReset,
    Script_cpctSetLastOperand, Script_faceUpdateFor, Script_WaveUtils, Script_motnUtils,
    Script_EffectUtils, Script_SetDynamicMapStaticSceneMode, Script_SetDynamicMapDebugDrawFlag, Script_CameraFieldOfViewUtils,
    Script_WaveMode, Script_refbSetActive, Script_BeginClipTween, Script_NoOp_263,
    Script_NoOp_264, Script_ConfigureClipFlags, Script_NoOp_266, Script_SetVector4ByOffset,
    Script_EffectUtils_0, Script_ScreenToWorldAssign, Script_EVT_ApplyRot, Script_SetupLightFromTable,
    Script_SetFightProgramStateBytes, Script_SetFrameClock, Script_lightUtils, Script_FACE,
    Script_SetEFPT, Script_SetShadowRange, Script_srchUtils, Script_vfStageObjectUtils,
    Script_SetShadowFlags, Script_GetLightPosition, Script_StartOrFreeSEQ, Script_NoOp_237,
    Script_NoOp_237, Script_NoOp_237, Script_NoOp_237, Script_SetEffectParams,
    Script_mapmSetCamFlags, Script_SetCharaFlags, Script_NoOp_290, Script_NoOp_291,
    Script_camSetRotationStepSize, Script_MapQueryCallback, Script_SetMaxCharaSearchExtent, Script_srchSetDistanceTarget,
    Script_ProcessFogFromTable, Script_GetHandPosition, Script_charaSetupXForm, Script_vfSetupAreaMasks,
    Script_DebugTrap, Script_PTTMRelated, Script_SetHandMotionTargetChara, Script_osageSetTarget,
    Script_faceGetFilename, Script_GetChidPositionAndRotation, Script_InitializeOsag, Script_ClearAccumulatorIfArgumentZero,
    Script_SetScrollU, Script_UpdatePathConstraints, Script_CaptureTrialSaveState, Script_ctrlProcessReqScene,
    Script_SetSequenceAudioVolume, Script_InvestigationUtils, Script_charaSetRenderOpacity, Script_vehiUtils,
    Script_EV_PAK_AFS_Utils, Script_patrolUtils, Script_AuthorUtils, Script_osagUtil,
    Script_GetCameraInputDetails, Script_NoOp_321, Script_SetupClothData, Script_uiUtils,
    Script_TranslateRotateScale_Wrapper, Script_ASEQGlobalFloat, Script_InitMOTMGlobalState, Script_UpdateCharaSelectionScene,
    Script_NoOp_328, Script_timeSetUpdateEnabled, Script_shenSetCurrentDate, Script_cdttUtil,
    Script_wmptUtils, Script_SetMotnFlag_0, Script_GetDateTimeUpdateHistory, Script_SetMaxInterpSpeed,
    Script_LCDM_Utils, Script_ReadMOTNPositionAtFrame, Script_EDTKUtils, Script_SetCameraFlags,
    Script_NoOp_340, Script_NoOp_341, Script_SetMITKFlags, Script_CtrlTimeLimit,
    Script_scenCharaGetMotAnimId, Script_Execute3DSoundCommand_Wrapper, Script_TrialReservedEffectRequest, Script_SetCharaRefBoardPos,
    Script_ProcessSubtitle, Script_GetEngineInfo, Script_effeInitTexture2D, Script_SetCPAMFlags,
    Script_motmUtilsEx, Script_flmwTriggerInteraction, Script_flmwHandleInteractionState, Script_MT5Loader_TRWV_TRWAVE,
    Script_SetOsageFlags, Script_scenCharaSubmitMoveTargetRequest, Script_CycleManagerUtils, Script_SetMaxNPCsNear,
    Script_flmwSetFollowerLoadIdList, Script_flmwFreeFollowerLoadIds, Script_SetLampState, Script_charaSetRefboardFlagTo,
    Script_SetLookPointDetails, Script_LoadSND, Script_IsMoveTargetRequestActive, Script_GameUtils,
    Script_PREP_Related, Script_SetNewCameraState, Script_shenGetNode, Script_CamCtrl,
    Script_GetSetWeatherSettings, Script_WeatherTaskUtil, Script_WeatherUtils_0, Script_Weather_WindUtils,
    Script_WeatherUtils_ForFIXC, Script_WeatherUtils, Script_sicnUtils, Script_GetCycleManagerDeltaTime,
    Script_GetFrameTime, Script_SetCharaMoveTarget, Script_GetCharaMoveStatus, Script_GetHighScoreValue,
    Script_SetHighScoreValue, Script_KaidanUtils, Script_NoOp_386, Script_flmwSetInputMask,
    Script_StepUtils, Script_SetMapFlags, Script_IncrementQTEMinigameRand16, MODU_Script_shenRequestGameModule,
    Script_SetQteOverlayTimeoutTuning, Script_SetAnimatedCameraFov, Script_Ambient1SoundUtils, Script_ambSoundUtils,
    Script_ForkliftUtils, Script_SetCamFactor, Script_SetActionSelectorHUDElementVisibility, Script_GetTempAngleInDegrees,
    nullptr, Script_dynamicStuff, Script_ExitCharaSelector, Script_cdttLoadScrUtils,
    MMTK_ScriptMemoToggle, Script_shenClearFreeState, Script_HandleLookPointAnimationUpdate, Script_skyCtrlLuminance,
    Script_ClearInputFlags, Script_ConversationUtils, Script_TrialReservedMotionScale, Script_TrialReservedCameraState,
    Script_TrialReservedSceneId, Script_TrialReservedGachapon, Script_TrialReservedTimedTransition
};

SHEN_ARRAY(DoorScenarioFunction, kDoorScenarioFunctionCount, DSWKFunctions) = {
    DSWK_BindTablesAndInitState, DSWK_DoorUtils, DSWK_RebindDoorSystemTables, DSWK_Nullsub,
    DSWK_Nullsub
};

SHEN_ARRAY(LegacyScenarioFunction, kLegacyScenarioFunctionCount, LegacyFunctions) = {SHEN_ARRAY_BEGIN LegacyReturnZero SHEN_ARRAY_END};
SHEN_ARRAY(GeneralScenarioFunction, kGeneralScenarioFunctionCount, GeneralPurposeFuncs) = {
    SHEN_ARRAY_BEGIN GeneralNoOp, GeneralMemset, GeneralMemcpy, GeneralStrcpy, GeneralGetDebugLogFlag SHEN_ARRAY_END};
SHEN_ARRAY(SCNFScenarioFunction, kSCNFScenarioFunctionCount, SCNF_Functions) = {SHEN_ARRAY_BEGIN
#define SCENARIO_SCNF_SLOT(index, handler) handler,
#include "s1/task/scenario_dispatch_dc.def"
#undef SCENARIO_SCNF_SLOT
        SHEN_ARRAY_END};

int32_t SCEN_MatchMapQueryWord(MapQueryRecordPredicate *predicate, const void *record) {
    const MapQueryWordPredicate *const words = ((const MapQueryWordPredicate *)(predicate));
    return *words->word == *((const uint32_t *)(record));
}

void Script_MapQueryCallback(ScenarioContext *context, void *rawParams) {
    if (*((const uint32_t *)(rawParams)) == kScenarioMapQueryPoint) {
        MapQueryWordPredicate predicate = {0};
    predicate.header.accept = SCEN_MatchMapQueryWord;
    predicate.word = ((const uint32_t *)(rawParams)) + 3;
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(COLS_QueryPointProperties(((const float *)(rawParams))[1], ((const float *)(rawParams))[2], &predicate.header, ((void *)(((const uint32_t *)(rawParams))[4]))))));
    }
}

void Script_WaveUtils(ScenarioContext *context, void *rawParams) {
    const uint32_t *const p = ((const uint32_t *)(rawParams));
    switch (p[0]) {
    case 0:
        Wave_LoadGrid(((const char *)(p[1])), ((const char *)(p[2])), ((const char *)(p[3])), p[4]);
        break;
    case 1:
        Wave_UpdateGrid(u32AsFloat((uint32_t)(p[1])), p[2], p[3], p[4]);
        break;
    case 2:
        Wave_DrawGrid(((const Vector3 *)(p[1])));
        break;
    case 3:
        Wave_SetPlacement(((const Vector3 *)(p[1])), p[2], p[3]);
        break;
    case 4:
        context->stack->accumulator = ((uint32_t)floatAsU32(Wave_GetHeight(((const Vector3 *)(p[1])))));
        break;
    case 5:
        Wave_SetEnabled(p[1]);
        break;
    case 6:
        context->stack->accumulator = Wave_LoadOverlay(
            ((const char *)(p[1])), ((const char *)(p[2])), u32AsFloat(p[3]), ((int16_t)(p[4])), ((int16_t)(p[5])), ((int16_t)(p[6])));
        break;
    case 7:
        Wave_SetTransition(p[1], ((const Vector3 *)(p[2])));
        break;
    case 8:
        context->stack->accumulator = ((uintptr_t)(Wave_CreateRecord(((const char *)(p[1])), ((const char *)(p[2])), ((const char *)(p[3])), p[4], p[5], p[6],
            u32AsFloat((uint32_t)(p[7])), p[8], u32AsFloat((uint32_t)(p[9])), ((int16_t)(p[10])), ((int16_t)(p[11])), ((int16_t)(p[12])), ((int16_t)(p[13])),
            ((int16_t)(p[14])), ((int16_t)(p[15])))));
        break;
    case 9:
        Wave_ReleaseRecord(((TrwvWaveRecord *)(p[1])));
        break;
    }
}

void Script_WaveMode(ScenarioContext *context, void *rawParams) {
    const int32_t previous = Wave_GetMode();
    const int32_t mode = *((const int32_t *)(rawParams));
    if (mode == 0)
        Wave_SetMode(0);
    else if (mode == 1)
        Wave_SetMode(1);
    context->stack->accumulator = ((uint32_t)(previous));
}

#endif
