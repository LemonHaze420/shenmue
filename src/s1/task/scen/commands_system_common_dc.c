#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/compass_dc.h"
#include "s1/task/time_dc.h"
#include "s1/player_control_dc.h"
#include "s1/motion_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/boot_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/mdlm_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/player_stats_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include <mathf.h>
#if SHENMUE_IS_S1
#include "s1/task/conv_dc.h"
#include "s1/task/tmex_dc.h"
#include "s1/task/qte_dc.h"
#include "s1/task/scen/transitions_dc.h"
#endif
#if SHENMUE_IS_DEMO
#include "s1/task/scen/vm_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/face_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/motion_model_dc.h"
#include "s1/chrd_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/task/char_image_dc.h"
#include <stdio.h>
#include <string.h>
#include "s1/task/char_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/collision_dc.h"
#include "s1/task/effe_parameters_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/mobj_dc.h"
#include "s1/lighting_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/save_format_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/input_dc.h"
#include "s1/task/drwp_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/timing_dc.h"
#include <ctype.h>
#include "s1/task/scrl_dc.h"
#include "s1/task/scnt_dc.h"
#include "platform/dc/ninja_dc.h"
#include "s1/ui_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/map_info_dc.h"
#include "s1/builtin_models_dc.h"
#include "common/matrix_stack_dc.h"
#include "s1/walk3d_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/cloth_model_dc.h"
#include "s1/osage_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/character_components_dc.h"
#include "s1/task/char_map_events_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/navigation_dc.h"
#include "s1/task/obje_dc.h"
#endif
#if SHENMUE_IS_S1
#include "s1/task/scen/sleep_retail_dc.h"
#include "s1/task/cdtt_retail_dc.h"
#include "s1/inventory_retail_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/modu_dc.h"
#include "s1/task/cycle_shutter_retail_dc.h"
#include "s1/lighting_dc.h"
#include "s1/modules/arcade_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/character_control_dc.h"
#include "s1/collision_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/face_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/motion_model_dc.h"
#include "s1/chrd_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/task/char_image_dc.h"
#include <stdio.h>
#include <string.h>
#include "s1/task/char_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/effe_parameters_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/mobj_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/save_format_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/input_dc.h"
#include "s1/task/drwp_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/timing_dc.h"
#include <ctype.h>
#include "s1/task/scrl_dc.h"
#include "s1/task/scnt_dc.h"
#include "platform/dc/ninja_dc.h"
#include "s1/osage_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/walk3d_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/task/char_map_events_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/task/kdan_dc.h"
#include "common/matrix_stack_dc.h"
#include "s1/navigation_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/ewzo_dc.h"
#include "s1/task/scen/vm_dc.h"
#else
#include "s1/task/conv_dc.h"
#endif
#define CONSTRUCT_COLOUR_MODE_VALUE(name) name
#define SYSTEM_MODULE_VALUE(name) name
#include "common/float_bits_dc.h"

static uint32_t ShenDcFloatBits(float value) {
    union {
        float f;
        uint32_t u;
    } bits;
    bits.f = value;
    return bits.u;
}
#define SHEN_DC_FLOAT_BITS(value) ShenDcFloatBits(value)

void SCEN_PrepareCharacterArgumentNullsub(const uint32_t *unused);

#if SHENMUE_IS_S1
void Script_CompareDates(ScenarioContext *context, void *params);

void Script_IncrementDateTimeByNum(ScenarioContext *scenarioContext, void *params);

#else
void Script_CompareDates(ScenarioContext *context, void *params) {
    const GameDateTime *const date = ((const GameDateTime *)(*((const uint32_t *)(params))));
    g_temporaryDateTime.year = date->year;
    g_temporaryDateTime.month = date->month;
    g_temporaryDateTime.day = date->day;
    g_temporaryDateTime.hours = date->hours;
    g_temporaryDateTime.minutes = date->minutes;
    g_temporaryDateTime.seconds = date->seconds;
    RecalculateDayInTheWeek(&g_temporaryDateTime);
    context->stack->accumulator = ((uint8_t)(CompareDates(&g_currentDateTime, &g_temporaryDateTime)));
}

void Script_IncrementDateTimeByNum(ScenarioContext *scenarioContext, void *params) {
    IncrementDateTimeByDays(&(g_currentDateTime), ((int16_t)(*((const uint32_t *)(params)))));
}
#endif

#if SHENMUE_IS_S1
#endif

void Script_ryoSetChara(ScenarioContext *context, void *params) {
    uint32_t argument[2];
#if SHENMUE_IS_S1
    Character *character;
#endif
    argument[0] = *((const uint32_t *)(params));
    SCEN_PrepareCharacterArgumentNullsub(argument);
#if SHENMUE_IS_S1
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    ryoBlockControl();
    CPCT_Toggle(character);
#else
    CPCT_Toggle(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params))));
#endif
    SCEN_WriteAccumulatorWord(context, 1);
}

#if SHENMUE_IS_S1

void Script_GetFightingState(ScenarioContext *context, void *unused) {
    int8_t state;
    state = VFMA_GetFightState();
    SCEN_WriteAccumulatorWord(context, ((int32_t)(state)));
}

#endif

void Script_GetRemainingFrames(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorWord(context, VFMA_GetRemainingFrames());
}

void Script_CheckTaskStatus(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    SCEN_WriteAccumulatorWord(context, VFMA_GetCharacterFightFlags(character));
}

#if SHENMUE_IS_S1

void Script_SetSearchFov(ScenarioContext *scenarioContext, void *params) {
    const uint8_t mode = *((const uint32_t *)(params));
    VFMA_SetFieldOfViewForSearchOrClear(mode);
}

#endif

void Script_SetGameStateTo(ScenarioContext *scenarioContext, void *params) {
    SetNewAuthorGameState(*((const int32_t *)(params)));
}

void Script_SetCameraFieldOfView(ScenarioContext *scenarioContext, void *params) {
    CAME_SetBaseFieldOfView(*((const int32_t *)(params)));
    CAME_SetFieldOfView(*((const int32_t *)(params)));
}

void Script_seqEnterEvtCam(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    uint32_t camera[3];
    camera[0] = *((const uint32_t *)(params));
    camera[1] = 0;
    camera[2] = 0;
    if (((const uint32_t *)(params))[1])
        camera[1] = ((uint32_t)(SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(params))[1])));
    if (((const uint32_t *)(params))[2])
        camera[2] = ((uint32_t)(SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(params))[2])));
#else
    uint32_t camera[3] = {0};
    camera[0] = *((const uint32_t *)(params));
    camera[1] = ((uint32_t)(SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(params))[1])));
    camera[2] = ((uint32_t)(SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(params))[2])));
#endif
    CAME_SetSequenceParameters(3, camera);
    SetNewAuthorGameState(6);
}

void Script_IsInEventCam(ScenarioContext *context, void *unused) 
{
    SCEN_WriteAccumulatorWord(context, ASEQ_IsCameraActive());
}

void Script_seqSetPlayRoot(ScenarioContext *scenarioContext, void *params) {
    ASEQ_SetBaseTransform(*((const Vector3 **)(params)), *((const Vector3i **)((const uint32_t *)(params) + 1)));
}

void Script_UpdateGameState_Camera(ScenarioContext *scenarioContext, void *params) {
    CAME_SetSequenceParameters(2, params);
    SetNewAuthorGameState(16);
}

void Script_seqGetCamInterpActive(ScenarioContext *context, void *unused) 
#if SHENMUE_IS_S1
{
    SCEN_WriteAccumulatorWord(context, CAME_GetCameraInterpolationActive());
}
#else
{
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(isCameraInterpolationActive)));
}
#endif

#if SHENMUE_IS_S1

void Script_GetScriptedCameraState(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(CAME_GetScriptedCameraState())));
}

#endif

#if SHENMUE_IS_S1
void Script_SetCameraSettings(ScenarioContext *context, void *params) {
    float previous = 0.0f;
    const float *const value = ((const float *)(params)) + 1;
    switch (*((const uint32_t *)(params))) {
    case 0:
        if (*value < 0.0f) {
            previous = CAME_SetPlayerFollowDistance(0.0f);
            CAME_SetPlayerFollowDistance(previous);
        } else {
            previous = CAME_SetPlayerFollowDistance(*value);
        }
        break;
    case 1:
        if (*value < 0.0f) {
            previous = CAME_SetPlayerFollowHeight(0.0f);
            CAME_SetPlayerFollowHeight(previous);
        } else {
            previous = CAME_SetPlayerFollowHeight(*value);
        }
        break;
    case 2:
        if (*value < 0.0f) {
            previous = CAME_SetPlayerFollowAngle(0.0f);
            CAME_SetPlayerFollowAngle(previous);
        } else {
            previous = CAME_SetPlayerFollowAngle(*value);
        }
        break;
    case 3:
        CAME_FollowDistanceNullsub(((float)(*((const int32_t *)(value)))) / 30.0f);
        break;
    case 4:
        CAME_FollowTargetNullsub(*((const int32_t *)(value)));
        break;
    case 6:
        CAME_SetFollowBlendRate(((float)(*((const int32_t *)(value)))) / 100.0f);
        break;
    }
    SCEN_WriteAccumulatorFloat(context, previous);
}
#else
void Script_SetCameraSettings(ScenarioContext *context, void *params) {
    float (*setter)(float);
    float previous;
    
    setter = nullptr;
    switch (*((const uint32_t *)(params))) {
    case 0:
        setter = CAME_SetPlayerFollowDistance;
        break;
    case 1:
        setter = CAME_SetPlayerFollowHeight;
        break;
    case 2:
        setter = CAME_SetPlayerFollowAngle;
        break;
    case 3:
        CAME_FollowDistanceNullsub(((float)(((int32_t)(*((const uint32_t *)(params) + 1))))) / 30.0f, 0);
        previous = 0.0f;
        break;
    case 4:
        CAME_FollowTargetNullsub(((int32_t)(*((const uint32_t *)(params) + 1))));
        previous = 0.0f;
        break;
    case 5:
        CAME_SetFollowViewSide(((int32_t)(*((const uint32_t *)(params) + 1))));
        previous = 0.0f;
        break;
    case 6:
        CAME_SetFollowBlendRate(((float)(((int32_t)(*((const uint32_t *)(params) + 1))))) / 100.0f);
        previous = 0.0f;
        break;
    }
    if (setter) {
        const float value = SHEN_DC_BITS_FLOAT(*((const uint32_t *)(params) + 1));
        if (value < 0.0f) {
            previous = setter(0.0f);
            setter(previous);
        } else {
            previous = setter(value);
        }
    }
    SCEN_WriteAccumulatorFloat(context, previous);
}

#endif

void Script_LODUtils(ScenarioContext *context, void *params) {
    float previous;
    const uint32_t *const words = ((const uint32_t *)(params));

    switch (*((const uint32_t *)(params))) {
    case 0:
        previous = CAME_GetPrimaryLodDistance();
        CAME_SetPrimaryLodDistance(*((const float *)(words) + 1));
        break;
    case 1:
        previous = CAME_GetPrimaryLodDistance();
        break;
    case 2:
        previous = CAME_GetSecondaryLodDistance();
        CAME_SetSecondaryLodDistance(*((const float *)(words) + 1));
        break;
    case 3:
        previous = CAME_GetSecondaryLodDistance();
        break;
#if SHENMUE_IS_S1
    case 4:
        previous = CAME_GetTertiaryLodDistance();
        CAME_SetTertiaryLodDistance(*((const float *)(words) + 1));
        break;
    case 5:
        previous = CAME_GetTertiaryLodDistance();
        break;
#endif
    }
    SCEN_WriteAccumulatorFloat(context, previous);
}

void Script_convCtrlCamApply(ScenarioContext *scenarioContext, void *params) {
#if SHENMUE_IS_S1
    CONV_SetCameraPositionLocked(*((const int32_t *)(params)));
#else
    const int32_t mode = *((const int32_t *)(params));
    if (g_Conv.cameraPositionLocked == 1 && !mode && g_Conv.conversationCameraOverrideActive)
        SetNewAuthorGameState(9);
    g_Conv.cameraPositionLocked = ((uint8_t)(mode));
#endif
}

void Script_convSetCamInactiveFlag(ScenarioContext *scenarioContext, void *params) {
#if SHENMUE_IS_S1
    CAME_SetConversationInactive(*((const int32_t *)(params)));
#else
    CAME_SetFollowControlMode(*((const int32_t *)(params)));
#endif
}

void Script_SetCameraCollisionEnabled(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorBoolean(context, CAME_IsCollisionEnabled());
    switch (*((const int32_t *)(params))) {
    case 0:
    case 1:
    case 2:
        CAME_SetCollisionEnabled(*((const int32_t *)(params)));
        break;
    }
}

void Script_GetAuthorState_And_SetCamPos(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(CAME_GetAuthorGameState())));
    if (*((const uint32_t *)(params)))
        CAME_GetEyePosition(((Vector3 *)(*((const uint32_t *)(params)))));
    if (((const uint32_t *)(params))[1])
        CAME_GetTargetPosition(((Vector3 *)(((const uint32_t *)(params))[1])));
}

#if SHENMUE_IS_S1

void Script_NoOp_228(ScenarioContext *scenarioContext, void *params) {
    CONV_ReservedControl(*((const uint32_t *)(params)));
}

#endif

void Script_SetCamShake(ScenarioContext *scenarioContext, void *params) {
    const float *const values = ((const float *)(params));
    CAME_SetShakeParameters(values[0], values[1], values[2]);
}

#if SHENMUE_IS_S1

void Script_unused01_260(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorWord(context, 0);
}

void Script_NoOp_273(ScenarioContext *scenarioContext, void *params) {
    CAME_ReservedParameter(*((const float *)(params)));
}

void Script_EventCamReader(ScenarioContext *context, void *parameters) {
    uintptr_t values[4];
    values[0] = ((const uint32_t *)(parameters))[0];
    values[1] = 0;
    values[2] = 0;
    values[3] = 0;
    if (((const uint32_t *)(parameters))[1])
        values[1] = ((uintptr_t)(SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(parameters))[1])));
    if (((const uint32_t *)(parameters))[2])
        values[2] = ((uintptr_t)(SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(parameters))[2])));
    if (((const uint32_t *)(parameters))[3])
        values[3] = ((uintptr_t)(SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(parameters))[3])));
    SCEN_WriteAccumulatorWord(context, EventCam_Spline_ReadFCVKey(((int32_t)(values[0])), ((Character *)(values[1])), ((Character *)(values[2])),
        ((Character *)(values[2]))));
}

void Script_SetCharacterDrawSelector(ScenarioContext *scenarioContext, void *params) {
    CHAR_SetDrawSelector(*((const int32_t *)(params)));
}

void Script_UpdateTaskCollisionCache(ScenarioContext *context, void *parameters) {
    SCEN_WriteAccumulatorWord(context, COLS_UpdateTaskCollisionCache(*((const int32_t *)(parameters)), ((const int32_t *)(parameters))[1], ((const Vector3 *)(((const int32_t *)(parameters))[2]))));
}

void Script_unused01_229(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorWord(context, SCEN_ReservedStatusQuery(*((uint32_t *)(params))));
}

void Script_NoOp_214(ScenarioContext *scenarioContext, void *params) {
    SCEN_ReservedPairRequest(*((const uint32_t *)(params)), ((const float *)(params))[1], ((const float *)(params))[2], ((const uint32_t *)(params))[3]);
}

void Script_NoOp_215(ScenarioContext *scenarioContext, void *params) {
    SCEN_ReservedIdRequest(*((const uint32_t *)(params)));
}

void Script_GetBatteryLifePair(ScenarioContext *context, void *params) {
    switch (*((const uint32_t *)(params))) {
    case 0:
        SetBatteryConsumption(((int32_t)(((const uint32_t *)(params))[1])), ((int32_t)(((const uint32_t *)(params))[2])));
        break;
    case 1:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(((int32_t)(((int16_t)(GetBatteryLifePercentage(((int8_t)(((const uint32_t *)(params))[1]))))))))));
        break;
    }
}

void Script_GetCurrentDrawMode(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(SetCharacterDrawMode(*((const uint32_t *)(params)), *((const int32_t *)((const uint32_t *)(params) + 1))))));
}

void Script_SetLightingSelectionCapacity(ScenarioContext *scenarioContext, void *params) {
    LGHT_SetSelectionCapacity(*((const uint32_t *)(params)));
}

void Script_GetSceneID(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(g_sceneId)));
}

void Script_SetClampedParameterValue(ScenarioContext *scenarioContext, void *params) {
    DYNM_SetSceneScale(*((const float *)((const uint32_t *)(params) + 1)), ((int16_t)(*((const uint32_t *)(params)))));
}

void Script_SetGlobalSceneSlotValue34(ScenarioContext *scenarioContext, void *params) {
    DYNM_SetRenderParameter(((int32_t)(*((const uint32_t *)(params) + 1))), ((int16_t)(*((const uint32_t *)(params)))));
}

void Script_Set_LoD_NPCDisplayRadius(ScenarioContext *scenarioContext, void *params) {
    switch (*((const int32_t *)(params))) {
    case 0:
        CAME_ExecuteLodSnapshotCommand(4);
        CAME_ExecuteLodSnapshotCommand(2);
        break;
    case 1:
        CAME_ExecuteLodSnapshotCommand(5);
        CAME_ExecuteLodSnapshotCommand(3);
        break;
    case 2:
        CAME_ExecuteLodSnapshotCommand(2);
        break;
    case 3:
        CAME_ExecuteLodSnapshotCommand(3);
        break;
    case 4:
        CAME_ExecuteLodSnapshotCommand(4);
        break;
    case 5:
        CAME_ExecuteLodSnapshotCommand(5);
        break;
    }
}

void Script_unused01_254(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorWord(context, 0);
}

void Script_IsPlayerAllowed(ScenarioContext *context, void *unused) {
    uint32_t result;
    if (ShouldRun() && SRCH_ExecuteCommand(3) < 0 && SRCH_ExecuteCommand(6) == 0 && camCtrlGetState() <= 0 && ((uint8_t)(UI_GetInputMode())) &&
        !((uint8_t)(GetNotebookHelpOverrideActive())) && ((uint8_t)(UI_IsActionMenuInactive())) && !SAVE_GetScreenFlag() &&
        FILM_IsUncovered(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask) && !SCNF_GetConversationBusyFlags())
        result = 0xffffffffU;
    else
        result = 0;
    SCEN_WriteAccumulatorWord(context, result);
}

void Script_SetEmulatorFlags(ScenarioContext *context, void *params) {
    EmulatorSessionContext *const session = GetEmulatorSession();
    switch (*((const uint32_t *)(params))) {
    case 0:
        session->credits = ((int32_t)(((const uint32_t *)(params))[1]));
        break;
    case 1:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(session->credits)));
        break;
    case 2:
        {
            uint32_t result;
            if (DecodeArcadeScoreBcd((const uint8_t *)&session->lastScoreBcd) >= 10000000U)
                result = 1;
            else
                result = 0;
            SCEN_WriteAccumulatorWord(context, result);
        }
        break;
    case 3:
        SCEN_WriteAccumulatorWord(context, session->flags);
        break;
    }
}

void Script_GetGlobalFlag(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorWord(context, GetVideoRefreshRate());
}


void Script_GetCycleManagerState(ScenarioContext *context, void *params) {
    Vector3 position;
    int32_t yaw;
    uint32_t published;

    published = GetShopExitTransform(&position, &yaw);
    if (published) {
        *((Vector3 *)(*((const uint32_t *)(params)))) = position;
        ((Vector3i *)(*((const uint32_t *)(params) + 1)))->x = 0;
        ((Vector3i *)(*((const uint32_t *)(params) + 1)))->y = yaw;
        ((Vector3i *)(*((const uint32_t *)(params) + 1)))->z = 0;
    }
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(published)));
}

void Script_InitINSHForScene(ScenarioContext *context, void *params) {
    const shen_name area = *((const shen_name *)(params));
    Vector3 position;
    int32_t yaw;
    uint32_t result;
    position = *((const Vector3 *)(((const uint32_t *)(params))[1]));
    yaw = ((const Vector3i *)(((const uint32_t *)(params))[2]))->y;
    result = ResolveShopExitForArea(area, &position, &yaw);
    *((Vector3 *)(((const uint32_t *)(params))[1])) = position;
    ((Vector3i *)(((const uint32_t *)(params))[2]))->x = 0;
    ((Vector3i *)(((const uint32_t *)(params))[2]))->y = yaw;
    ((Vector3i *)(((const uint32_t *)(params))[2]))->z = 0;
    SCEN_WriteAccumulatorWord(context, result);
}

#endif

void Script_SetHomeArea(ScenarioContext *scenarioContext, void *params) {
    const uint32_t *const words = ((const uint32_t *)(*((const uint32_t *)(params))));
    CPCT_SetSleepSchedule(((int16_t)(words[0])), ((int16_t)(words[1])), ((int16_t)(words[2])), ((int16_t)(words[3])), ((int32_t)(words[4])),
        ((shen_name)(words[5])), ((int32_t)(words[6])));
}

void Script_SetShouldSleepFlag(ScenarioContext *scenarioContext, void *params) {
    SetShouldSleepFlag(*((const uint32_t *)(params)));
}

void Script_GetCPCTFlags(ScenarioContext *context, void *params) {
    switch (*((const int32_t *)(params))) {
    case 0:
        SCEN_WriteAccumulatorBoolean(context, CPCT_GetScriptToggle());
        break;
    case 1:
        SCEN_WriteAccumulatorBoolean(context, 1);
        CPCT_EnableScriptToggle();
        break;
    case 2:
    default:
        SCEN_WriteAccumulatorBoolean(context, 0);
        CPCT_DisableScriptToggle();
        break;
    }
}

#if SHENMUE_IS_S1

void Script_ryoSleepUtils(ScenarioContext *context, void *params) {
    switch (((const uint32_t *)(params))[0]) {
    case 0:
        SCEN_WriteAccumulatorWord(context, g_characterControlFlags ? 0xffffffffU : 0U);
        break;
    case 1:
        SAVE_RestorePlayerHomePosition();
        break;
    case 2:
        SAVE_SetHomeSnapshotRestoreEnabled(((const uint32_t *)(params))[1] ? 1U : 0U);
        break;
    case 3:
        switch (((const uint32_t *)(params))[1]) {
        case 0:
            SCEN_WriteAccumulatorWord(context, SAVE_GetHomeAuxiliaryByte(((int32_t)(((const uint32_t *)(params))[2]))));
            break;
        case 1:
            SCEN_WriteAccumulatorWord(context, SAVE_GetHomeAuxiliaryByte(((int32_t)(((const uint32_t *)(params))[2]))));
            SAVE_SetHomeAuxiliaryByte(((int32_t)(((const uint32_t *)(params))[2])), ((uint8_t)(((const uint32_t *)(params))[3])));
            break;
        case 2:
            SCEN_WriteAccumulatorFloat(context, SAVE_GetHomeAuxiliaryFloat(((int32_t)(((const uint32_t *)(params))[2]))));
            break;
        case 3:
            SCEN_WriteAccumulatorFloat(context, SAVE_GetHomeAuxiliaryFloat(((int32_t)(((const uint32_t *)(params))[2]))));
            SAVE_SetHomeAuxiliaryFloat(((int32_t)(((const uint32_t *)(params))[2])), ((const float *)(params))[3]);
            break;
        }
        break;
    }
}

#endif

void Script_filmCheckOrSetTransitionUtil(ScenarioContext *context, void *params) {
    Task *const task = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask;
    if (*((const uint32_t *)(params)) == 0xffffffffU) {
        SCEN_WriteAccumulatorWord(context, FILM_IsColourFadeActive(task));
    } else {
        ColourBlendPair colours;
        colours.interpolationFrames = *((const uint32_t *)(params));
        colours.colourA.red = ((uint8_t)(((const uint32_t *)(params))[1]));
        colours.colourA.green = ((uint8_t)(((const uint32_t *)(params))[2]));
        colours.colourA.blue = ((uint8_t)(((const uint32_t *)(params))[3]));
        colours.colourA.alpha = ((uint8_t)(((const uint32_t *)(params))[4]));
        colours.colourB.red = ((uint8_t)(((const uint32_t *)(params))[5]));
        colours.colourB.green = ((uint8_t)(((const uint32_t *)(params))[6]));
        colours.colourB.blue = ((uint8_t)(((const uint32_t *)(params))[7]));
        colours.colourB.alpha = ((uint8_t)(((const uint32_t *)(params))[8]));
#if SHENMUE_IS_S1
        ConstructColours(task, &colours, CONSTRUCT_COLOUR_MODE_VALUE(ApplyImmediately));
#else
        RegisterFadeForTask(task, &colours);
#endif
    }
}

#if SHENMUE_IS_S1

void Script_ConstructColourPair(ScenarioContext *context, void *params) {
    Task *const task = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask;
    ColourBlendPair colours;
    if (*((const uint32_t *)(params)) == 0xffffffffU) {
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(FILM_IsColourFadeActive(task))));
        return;
    }
    colours.interpolationFrames = *((const uint32_t *)(params));
    colours.colourA.red = ((uint8_t)(((const uint32_t *)(params))[2]));
    colours.colourA.green = ((uint8_t)(((const uint32_t *)(params))[3]));
    colours.colourA.blue = ((uint8_t)(((const uint32_t *)(params))[4]));
    colours.colourA.alpha = ((uint8_t)(((const uint32_t *)(params))[5]));
    colours.colourB.red = ((uint8_t)(((const uint32_t *)(params))[6]));
    colours.colourB.green = ((uint8_t)(((const uint32_t *)(params))[7]));
    colours.colourB.blue = ((uint8_t)(((const uint32_t *)(params))[8]));
    colours.colourB.alpha = ((uint8_t)(((const uint32_t *)(params))[9]));
    switch (((const uint32_t *)(params))[1]) {
    case 0:
        ConstructColours(task, &colours, ApplyImmediately);
        break;
    case 1:
        ConstructColours(task, &colours, UseTemporaryClearColour);
        break;
    case 2:
        ConstructColours(task, &colours, CopyTemporaryClearColour);
        break;
    }
}

#endif

void Script_set_val_to_1(ScenarioContext *scenarioContext, void *params) {
#if SHENMUE_IS_S1
    if (((int32_t *)(params))[1] <= 1) {
        ((int32_t *)(params))[1] = 1;
        ((uint32_t *)(params))[0] += 2;
    }
    FILM_SetExtent(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask, ((int32_t *)(params))[0], ((int32_t *)(params))[1]);
#else
    const MapControlData *control;
    Task *task;
    uint32_t flags;
    uint32_t *const words = ((uint32_t *)(params));
    if (((int32_t)(words[1])) < 2) {
        words[1] = 1;
        words[0] += 2;
    }
    flags = words[0];
    control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    task = control->filmTask;
    {
TrialFilmTaskData *const work = ((TrialFilmTaskData *)(HLib_GetTaskDataForTask(task)));
    work->extentStep = 64.0f / ((float)(((int32_t)(words[1]))));
    work->extentIncreasing = (flags & 1U) != 0;
    if (flags & 2U)
        work->extent = work->extentIncreasing ? 64.0f : 0.0f;
    HLib_ResumeTask(task);
#endif

#if SHENMUE_IS_S1
#else
}
#endif
}

#if SHENMUE_IS_S1

void Script_aicaGetOrSetState(ScenarioContext *context, void *params) {
    uint32_t result;
    if (*((const uint32_t *)(params)) > 7)
        result = SOND_ConsumeAicaEvent();
    else
        result = SOND_AccessAicaMemory(*((const uint32_t *)(params)));
    SCEN_WriteAccumulatorWord(context, result);
}

void Script_ExecuteAicaCommand(ScenarioContext *context, void *params) {
    if (*((const uint32_t *)(params)))
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(ReserveEnvironmentAicaBank(*((const uint32_t *)(params) + 1)))));
    else
        ReleaseEnvironmentAicaBank(((int32_t)(*((const uint32_t *)(params) + 1))));
}

#endif

void Script_ProcessSubtitle(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(CVWK_OpenVoiceWithFlags(*((const char **)(params)), 1))));
#else
    context->stack->accumulator = ((uint32_t)(CVWK_OpenVoice(((const char *)(*((const uint32_t *)(params)))), 0, 1)));
#endif
}

void Script_convGetIsActive(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorBoolean(context, CVWK_IsSlotActive(*((const CVWKRuntimeSlot **)(params))));
}

#if SHENMUE_IS_S1

void Script_NoOp_346(ScenarioContext *scenarioContext, void *params) {
    SCEN_ReservedDisplayRequest(*((const uint32_t *)(params)), ((const uint32_t *)(params))[1], ((const float *)(params))[2], ((const float *)(params))[3],
        ((const uint32_t *)(params))[4]);
}

void Script_StartNozomiBikeSeq(ScenarioContext *scenarioContext, void *parameters) {
    const uint32_t *const words = ((const uint32_t *)(parameters));
    if (words[0])
        SOND_PlayCdAudio(words[1], ((int32_t)(words[2])));
    else
        SOND_StopCdAudio();
}

#endif

void Script_shenRequestGameModuleTransition(ScenarioContext *scenarioContext, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
#if SHENMUE_IS_S1
    CDTT_RecordLeavingArea();
#endif
    LoadGameModule(((const int32_t *)(words))[0] < 0 ? SYSTEM_MODULE_VALUE(Credits) : SYSTEM_MODULE_VALUE(Map), ((int32_t)(words[0])), words[1], words[2]);
}

#if SHENMUE_IS_S1

void Script_shenRequestGameModule(ScenarioContext *scenarioContext, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    LoadGameModule(((SystemModule)(words[0])), ((int32_t)(words[1])), words[2], words[3]);
}

void Script_PlayerStatsUtils(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorWord(context, SetPlayerStats(((const uint32_t *)(params))));
}

void Script_GetOrResetScenarioStepUniqueItemCount(ScenarioContext *context, void *params) {
    uint32_t count;
    switch (*((const uint32_t *)(params))) {
    case 0:
        ResetPlayerRecentItems();
        count = 0;
        break;
    case 1:
        count = ((uint32_t)(((int32_t)(GetScenarioStepUniqueItemCount()))));
        break;
    default:
        return;
    }
    SCEN_WriteAccumulatorWord(context, count);
}

void Script_saveDisplayUtils(ScenarioContext *context, void *params) {
    switch (*((const uint32_t *)(params))) {
    case 0:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(SAVE_OpenDisplayModule(4))));
        break;
    case 1:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(SAVE_GetDisplayModuleState())));
        break;
    case 2:
    case 3:
        SAVE_SetTemporarySceneInfo(((int32_t)(((const uint32_t *)(params))[1])), ((const uint32_t *)(params))[2], ((const uint32_t *)(params))[3]);
        break;
    }
}

void Script_UpdateForSaveData(ScenarioContext *context, void *params) {
    int32_t index;
    index = ((int32_t)(((const uint32_t *)(params))[1]));
    switch (*((const uint32_t *)(params))) {
    case 0:
        MODU_SetActivityFlag(index);
        break;
    case 1:
        MODU_ClearActivityFlag(index);
        break;
    case 2:
        SCEN_WriteAccumulatorWord(context, MODU_GetActivityFlag(index));
        break;
    case 3:
        SAVE_SetGameCounter(index, ((const uint32_t *)(params))[2]);
        break;
    case 4:
        SCEN_WriteAccumulatorWord(context, SAVE_GetGameCounter(index));
        break;
    }
}

#endif

void Script_LoadVoiceFile(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorBoolean(context, CVRS_BankUtility(*((const int32_t *)(params)), *((const char **)((const uint32_t *)(params) + 1))));
}

void Script_SetNewDateTimeWrapper(ScenarioContext *scenarioContext, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    TIME_ApplyDateRange(((GameDateTime *)(words[0])), ((const GameDateTime *)(words[1])), words[2]);
}

#if SHENMUE_IS_S1

void Script_CompareDates(ScenarioContext *context, void *params) 
{
    SCEN_WriteAccumulatorWord(context, ((uint8_t)(TIME_CompareWithCurrentDate(*((GameDateTime **)(params))))));
}

#endif

void Script_SetNewDateTime(ScenarioContext *scenarioContext, void *params) {
    SetNewDateTime(&(*((GameDateTime *)(*((const uint32_t *)(params))))));
}

void Script_ReturnTimeDate(ScenarioContext *scenarioContext, void *params) {
    shenGetCurrentDateTime(((GameDateTime *)(*((const uint32_t *)(params)))));
}

#if SHENMUE_IS_S1

void Script_unused01_090(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorBoolean(context, ((uint32_t)(TIME_TrialReservedQuery())) & 0xff);
}

void Script_IncrementDateTimeByNum(ScenarioContext *scenarioContext, void *params) {
    TIME_IncrementCurrentDateByDays(*((const int32_t *)(params)));
}

#endif

void Script_shenSetCurrentDate(ScenarioContext *scenarioContext, void *params) {
    TIME_UpdateDateTime(((const GameDateTime *)(*((const uint32_t *)(params)))), 0);
}

void Script_MathUtils(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    const uint32_t *const words = ((const uint32_t *)(params));
    const uint32_t *const first = words + 1;
    const uint32_t *const second = words + 2;
    switch (words[0]) {
    case 0:
        SCEN_WriteAccumulatorFloat(context, *((const float *)(first)) + *((const float *)(second)));
        break;
    case 1:
        SCEN_WriteAccumulatorFloat(context, *((const float *)(first)) - *((const float *)(second)));
        break;
    case 2:
        SCEN_WriteAccumulatorFloat(context, *((const float *)(first)) * *((const float *)(second)));
        break;
    case 3:
        SCEN_WriteAccumulatorFloat(context, *((const float *)(first)) / *((const float *)(second)));
        break;
    case 4:
        SCEN_WriteAccumulatorBoolean(context, *((const float *)(second)) < *((const float *)(first)));
        break;
    case 5:
        SCEN_WriteAccumulatorBoolean(context, *((const float *)(first)) < *((const float *)(second)));
        break;
    case 6:
        SCEN_WriteAccumulatorBoolean(context, !(*((const float *)(first)) < *((const float *)(second))));
        break;
    case 7:
        SCEN_WriteAccumulatorBoolean(context, !(*((const float *)(second)) < *((const float *)(first))));
        break;
    case 8:
        SCEN_WriteAccumulatorFloat(context, ((float)(((int32_t)(*first)))));
        break;
    case 9:
        SCEN_WriteAccumulatorWord(context, ((int32_t)(*((const float *)(first)))));
        break;
    case 10:
        SCEN_WriteAccumulatorFloat(context, SinFixed(((int32_t)(*first))));
        break;
    case 11:
        SCEN_WriteAccumulatorFloat(context, CosFixed(((int32_t)(*first))));
        break;
    case 12:
        SCEN_WriteAccumulatorFloat(context, SHEN_SQRT(((const float *)(words))[1]));
        break;
    case 13:
        SCEN_WriteAccumulatorFloat(context, SHEN_FABS(((const float *)(words))[1]));
        break;
    case 14:
        SCEN_WriteAccumulatorFloat(context, CalculatePlanarMagnitude(*((const float *)(first)), *((const float *)(second))));
        break;
    case 15: {
        Vector3 difference;
        difference.x = ((const Vector3 *)(*first))->x - ((const Vector3 *)(*second))->x;
        difference.y = ((const Vector3 *)(*first))->y - ((const Vector3 *)(*second))->y;
        difference.z = ((const Vector3 *)(*first))->z - ((const Vector3 *)(*second))->z;
        SCEN_WriteAccumulatorFloat(context, Vector3_CalcMagnitude(&difference));
        break;
    }
    case 16:
        SCEN_WriteAccumulatorFloat(context, RandomFloat() * *((const float *)(first)));
        break;
    case 17: {
        const Vector3 *const origin = ((const Vector3 *)(*first));
        Vector3 *const point = ((Vector3 *)(words[3]));
        PushUnitMatrix();
        Matrix4x4_preTranslate(origin->x, origin->y, origin->z);
        Matrix4x4_RotateAroundY_Wrapper(((int32_t)(*second)));
        Matrix4x4_TransformPoint(point, point);
        Matrix4x4_Pop(1);
        break;
    }
    }
#else
    float result;
    const uint32_t *const words = ((const uint32_t *)(params));
    const float *const first = ((const float *)(words)) + 1;
    const float *const second = ((const float *)(words)) + 2;

    switch (words[0]) {
    case 0:
        result = *first + *second;
        break;
    case 1:
        result = *first - *second;
        break;
    case 2:
        result = *first * *second;
        break;
    case 3:
        result = *first / *second;
        break;
    case 4:
        SCEN_WriteAccumulatorBoolean(context, *second < *first);
        return;
    case 5:
        SCEN_WriteAccumulatorBoolean(context, *first < *second);
        return;
    case 6:
        SCEN_WriteAccumulatorBoolean(context, !(*first < *second));
        return;
    case 7:
        SCEN_WriteAccumulatorBoolean(context, !(*second < *first));
        return;
    case 8:
        result = ((float)(((int32_t)(words[1]))));
        break;
    case 9:
        SCEN_WriteAccumulatorWord(context, ((int32_t)(*first)));
        return;
    case 10:
        result = SinFixed(((int32_t)(words[1])));
        break;
    case 11:
        result = CosFixed(((int32_t)(words[1])));
        break;
    case 12:
        result = ((const float *)(words))[1];
        result = SHEN_SQRT(result);
        break;
    case 13:
        result = ((const float *)(words))[1];
        result = SHEN_FABS(result);
        break;
    case 14:
        result = CalculatePlanarMagnitude(*first, *second);
        break;
    case 15: {
        Vector3 difference;
        difference.x = ((const Vector3 *)(words[1]))->x - ((const Vector3 *)(words[2]))->x;
        difference.y = ((const Vector3 *)(words[1]))->y - ((const Vector3 *)(words[2]))->y;
        difference.z = ((const Vector3 *)(words[1]))->z - ((const Vector3 *)(words[2]))->z;
        result = Vector3_CalcMagnitude(&difference);
        break;
    }
    case 16:
        result = RandomFloat() * *first;
        break;
    default:
        return;
    }
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(result)));
#endif
}

void Script_FloatUtils(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    const float *const first = ((const float *)(params)) + 1;
    const float *const second = ((const float *)(params)) + 2;
    switch (((const uint32_t *)(params))[0]) {
    case 0:
        SCEN_WriteAccumulatorBoolean(context, *first > *second);
        break;
    case 1:
        SCEN_WriteAccumulatorBoolean(context, *first < *second);
        break;
    case 2:
        SCEN_WriteAccumulatorBoolean(context, !(*first < *second));
        break;
    case 3:
        SCEN_WriteAccumulatorBoolean(context, !(*first > *second));
        break;
    case 4:
        SCEN_WriteAccumulatorWord(context, ((int32_t)(*first)));
        break;
    case 5:
        SCEN_WriteAccumulatorWord(context, Shenmue_Atan2Fixed(*first, *second));
        break;
    case 6:
        SCEN_WriteAccumulatorWord(context, ((int32_t)(RandomFloat() * ((float)(*((const int32_t *)(first)))))));
        break;
    }
#else
    float first;
    float second;
    const uint32_t *const words = ((const uint32_t *)(params));
    first = *((const float *)(params) + 1);
    second = *((const float *)(params) + 2);
    switch (words[0]) {
    case 0:
        SCEN_WriteAccumulatorBoolean(context, second < first);
        break;
    case 1:
        SCEN_WriteAccumulatorBoolean(context, first < second);
        break;
    case 2:
        SCEN_WriteAccumulatorBoolean(context, !(first < second));
        break;
    case 3:
        SCEN_WriteAccumulatorBoolean(context, !(second < first));
        break;
    case 4:
        SCEN_WriteAccumulatorWord(context, ((int32_t)(first)));
        break;
    case 5:
        SCEN_WriteAccumulatorWord(context, Shenmue_Atan2Fixed(first, second));
        break;
    case 6:
        SCEN_WriteAccumulatorWord(context, ((int32_t)(RandomFloat() * ((float)(((int32_t)(first)))))));
        break;
    }
#endif
}

#if SHENMUE_IS_S1

void Script_NoOp_176(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

#endif

void Script_AddCharacterHandler(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_S1
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    Character *character;
    uint32_t name[2];
    character = CHAR_AddMapCharacter(((int32_t)(params[0])));
    if (!character) {
        SCEN_WriteAccumulatorWord(context, 0);
        return;
    }
    {
        uint32_t *const buffer = name;
        const uint32_t *const id = params + 2;
        if (!*id) {
            do {
                sprintf(((char *)(buffer)), kGeneratedCharacterNameFormat, g_generatedCharacterId);
                if (++g_generatedCharacterId >= 1000)
                    g_generatedCharacterId = 0;
            } while (SCEN_FindCharacterByFunctionId(context, *buffer));
        } else
            *buffer = *id;
        CHID_Init(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, *buffer, character);
        IMGM_Allocate(character);
        {
            const uint32_t *const model = params + 1;
            if (*model)
                IMGM_CreateSingle(character, ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->modelLoaderTask, ((const char *)(*model)));
        }
        SCEN_WriteAccumulatorWord(context, *buffer);
    }
#else
    Character *character;
    const MapControlData *control;
    uint32_t characterId;
    const char *modelName;
    character = CHAR_AddMapCharacter(*((const int32_t *)(rawParams)));
    characterId = ((const uint32_t *)(rawParams))[2];
    if (!characterId) {
        char name[8];
        do {
            sprintf(name, kGeneratedCharacterNameFormat, g_generatedCharacterId);
            ++g_generatedCharacterId;
            if (g_generatedCharacterId >= 1000)
                g_generatedCharacterId = 0;
            memcpy(&characterId, name, sizeof(characterId));
        } while (SCEN_FindCharacterByFunctionId(context, characterId));
    }
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    CHID_Init(control->scenarioTask, characterId, character);
    IMGM_Allocate(character);
    modelName = ((const char *)(((const uint32_t *)(rawParams))[1]));
    if (modelName) {
        const MapControlData *const currentControl = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        IMGM_CreateSingle(character, currentControl->modelLoaderTask, modelName);
    }
    SCEN_WriteAccumulatorWord(context, characterId);
#endif
}

void Script_SetMapControlTaskFlag(ScenarioContext *context, void *params) {
    Character *character;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    CHAR_RequestRetirement(character, *((const int32_t *)((const uint32_t *)(params) + 1)));
}

void Script_CreateNPCImageModule(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    int32_t count;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
    const char *modelName;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    modelName = ((const char *)(((const uint32_t *)(rawParams))[1]));
    count = ((const int32_t *)(rawParams))[2];
    if (!modelName) {
        IMGM_Release(character);
        MHND_Disable(character);
    } else {
        const int32_t previousTemplate = IMGM_GetBasePoseId(character);
#if SHENMUE_IS_S1
        CLMD_RestoreVertexBindings(character);
#endif
        IMGM_Create(character, ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->modelLoaderTask, modelName, count);
        if (MOTM_HasComponent(character)) {
            if (IMGM_GetBasePoseId(character) != previousTemplate)
                MOTM_Reinitialize(character);
            CLMD_Flag(character);
#if SHENMUE_IS_S1
            OSAG_Refresh(character);
#else
            OSAG_Allocate(character);
#endif
        }
    }
#endif
}

#if SHENMUE_IS_S1

void Script_NoOp_147(ScenarioContext *scenarioContext, void *params) {
    MDLM_RequestCommandNullsub(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->modelLoaderTask, *((const uint32_t *)(params)));
}

#endif

void Script_ClearAccumulatorIfArgumentZero(ScenarioContext *context, void *params) {
    switch (*((const uint32_t *)(params))) {
    case 0: {
        const int32_t previous = Compass_IsEnabled();
        if (*((const int32_t *)((const uint32_t *)(params) + 1)))
            Compass_Enable();
        else
            Compass_Disable();
        SCEN_WriteAccumulatorBoolean(context, previous);
        break;
    }
    }
}

#endif
