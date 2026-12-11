#include "shenmue_dc.h"
#define SCENARIO_POINTER(T, v) ((T *)(v))
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/effe_parameters_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/mobj_dc.h"

#include "s1/lighting_dc.h"
#include "s1/collision_dc.h"
#include "s1/face_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/save_format_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/motion_dc.h"
#include "s1/player_control_dc.h"
#include "s1/input_dc.h"
#include "s1/task/drwp_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/timing_dc.h"
#include <ctype.h>
#include "s1/task/scrl_dc.h"
#include "s1/task/scnt_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/ninja_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/ui_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/initialization_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/map_info_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/motion_model_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/builtin_models_dc.h"
#include "common/matrix_stack_dc.h"
#include "s1/walk3d_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/cloth_model_dc.h"
#include "s1/osage_dc.h"
#include "s1/chrd_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/came_dc.h"
#include "s1/character_components_dc.h"
#include "s1/task/char_map_events_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/motion_keyframes_dc.h"
#else
#include "s1/osage_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/inventory_retail_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/walk3d_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/task/char_map_events_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/task/came_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/chrd_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/kdan_dc.h"
#include "common/matrix_stack_dc.h"
#endif
#include "s1/navigation_dc.h"
#endif
#include <string.h>
#include "s1/subtitles_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/ctrl_dc.h"

uint32_t ParseControlPointCodeDigits(uint32_t code);

void Script_SetMaxInterpSpeed(ScenarioContext *context, void *rawParams) {
    g_maxHandRotationBlend = *((const float *)(rawParams));
}

#if SHENMUE_IS_DEMO

void Script_ReturnBooleanFalse(ScenarioContext *context, void *param) {
    context->stack->accumulator = 0;
}
#endif

#if SHENMUE_IS_DEMO

void Script_ReturnFloatZero(ScenarioContext *context, void *param) {
    context->stack->accumulator = 0;
}
#endif

#if SHENMUE_IS_DEMO

void Script_ShowTrialSubtitle(ScenarioContext *context, void *rawParams) {
    TrialSubtitle_Show(((Task *)(*((const uint32_t *)(rawParams)))), ((const float *)(rawParams))[1], ((const float *)(rawParams))[2], ((int16_t)(((const uint32_t *)(rawParams))[3])));
}
#endif

#if SHENMUE_IS_DEMO

void Script_HideTrialSubtitle(ScenarioContext *context, void *rawParams) {
    TrialSubtitle_Hide(((Task *)(*((const uint32_t *)(rawParams)))));
}
#endif

void Script_SetClipperFlag(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    g_clipperGlobalFlag = *((const int32_t *)(rawParams));
#else
    Clipper_SetGlobalFlag(*((const int32_t *)(rawParams)));
#endif
}

void Script_GetCycleManagerDeltaTime(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SCEN_WriteAccumulatorFloat(context, ((float)(*((volatile uint32_t *)(kTimerCounterRegister)))));
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    uint32_t ticks;
    ticks = *((volatile uint32_t *)(kTimerCounterRegister));
    SCEN_WriteAccumulatorFloat(context, ((float)(ticks)));
#endif
}

void Script_GetFrameTime(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SCEN_WriteAccumulatorFloat(context, (*((float *)(rawParams)) - ((float)(*((volatile uint32_t *)(kTimerCounterRegister))))) * 0.08f);
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    uint32_t ticks;
    ticks = *((volatile uint32_t *)(kTimerCounterRegister));
    SCEN_WriteAccumulatorFloat(context, (*((const float *)(rawParams)) - ((float)(ticks))) / 12.5f);
#endif
}

#if SHENMUE_IS_DEMO

void Script_CaptureTrialSaveState(ScenarioContext *context, void *param) {
    S1Save_CaptureTrialState();
}
#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
void Script_CycleManagerUtils(ScenarioContext *context, void *rawParams) {
    uint32_t result;
    result = 0;
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        (g_areaIdCopy) = ((const uint32_t *)(rawParams))[3];
        Setup(((const char *)(((const uint32_t *)(rawParams))[1])), ((const char *)(((const uint32_t *)(rawParams))[2])));
        result = 1;
        break;
    case 1: {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        result = CHID_Find(control->scenarioTask, ((const uint32_t *)(rawParams))[1]) ? 1U : 0U;
        break;
    }
    case 2:
        SetLoadingEnabled(((const int32_t *)(rawParams))[1]);
        result = 1;
        break;
    case 3:
        ReclaimLoadedModels();
        result = 1;
        break;
    case 4:
        ParseForScript(((const uint32_t *)(rawParams))[1], ((const int32_t *)(rawParams))[2]);
        result = 1;
        break;
    case 5:
        result = ((uint32_t)(SetCyclePtrByCharaID(((const uint32_t *)(rawParams))[1])));
        break;
    case 6:
        result = ((uint32_t)(GetNextTaskPointer(((PackSlot *)(((const uint32_t *)(rawParams))[1])))));
        break;
    case 7:
        ReleaseHumanPack(((PackSlot *)(((const uint32_t *)(rawParams))[1])));
        result = 1;
        break;
    case 8:
        gCycleManager = ((const uint32_t *)(rawParams))[1] ? 1 : 0;
        result = 1;
        break;
    case 9:
        result = IsCharacterWalking(((const uint32_t *)(rawParams))[1]);
        break;
    case 10:
        result = ((uint32_t)(GetCharacterAnimation(((const uint32_t *)(rawParams))[1])));
        break;
    case 11:
        result = IsCharacterActionReady(((const uint32_t *)(rawParams))[1]);
        break;
    case 12:
        result = ((uint32_t)(GetCharacterCycleClass(((const uint32_t *)(rawParams))[1])));
        break;
    case 13:
        result = SetScriptContextValue(((const uint32_t *)(rawParams))[1], ((const int32_t *)(rawParams))[2]);
        break;
    case 14:
        result = SetSteeringRegions(((CycleSteeringRegion *)(((const uint32_t *)(rawParams))[1])), ((const uint32_t *)(rawParams))[2]);
        break;
    case 15:
        result = ((uint32_t)(g_nearQueueCycleCount)) + ((uint32_t)(numCharactersSimulated)) + ((uint32_t)(g_promoteListCycleCount)) +
            ((uint32_t)(g_midQueueCycleCount)) + ((uint32_t)(g_farQueueCycleCount)) + ((uint32_t)(g_perFrameNpcWorkCnt));
        break;
    case 16:
        result = ((uint32_t)(numCharactersSimulated < MaxNearNPCs ? numCharactersSimulated : MaxNearNPCs));
        break;
    case 17:
        result = ((uint32_t)(GetEntryScriptContextValue(((const uint32_t *)(rawParams))[1])));
        break;
    case 18:
        ReclaimLoadedModels();
        ReclaimActiveModels();
        result = 1;
        break;
    }
    SCEN_WriteAccumulatorWord(context, result);
}

#endif

void Script_LCDM_Utils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    if (!g_lcdmTaskData)
        return;
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        lcdmInit(((const uint32_t *)(rawParams))[1]);
        break;
    case 1:
        LCDM_SetVibrationPattern(((const uint32_t *)(rawParams))[1]);
        break;
#if SHENMUE_IS_S1
    case 2:
        lcdmRenderButtonCommands(((const int32_t *)(((const uint32_t *)(rawParams))[1])));
        break;
#endif
    }
#endif
}

void Script_SetStaticSceneObjectTransform(ScenarioContext *context, void *arguments) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    const int32_t *const params = ((const int32_t *)(arguments));
    DYNM_SetStaticTransformPosition(((const Vector3 *)(params[1])), params[0]);
    DYNM_SetStaticTransformYaw(params[2], params[0]);
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void Script_CameraFieldOfViewUtils(ScenarioContext *context, void *rawParams) {
    uint32_t result;
    result = ((uint32_t)(rawParams));
    switch (*((const int32_t *)(rawParams))) {
    case 0:
    case 1:
    case 2:
        CAME_SetManualZoomState(*((const int32_t *)(rawParams)));
        result = 0;
        break;
    case 3:
        result = ((uint32_t)(CAME_GetManualZoomState()));
        break;
    case 4:
        result = ((uint32_t)(CAME_GetManualZoomPercent()));
        break;
    }
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(result)));
}

#endif

#if SHENMUE_IS_DEMO

void Script_SetVfSkillFlags(ScenarioContext *context, void *rawParams) {
    const uint32_t *const parameters = ((const uint32_t *)(rawParams));
    SetVfSkillFlags(((int8_t)(parameters[0])), parameters[1]);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/ewzo_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/motion_model_dc.h"
#include <stdio.h>
#include "s1/task/conv_dc.h"
#include "s1/task/tmex_dc.h"
#include "s1/task/scen/vm_dc.h"
#include "s1/task/qte_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/scen/transitions_dc.h"

#if !MATCHING
void TranslateVector(const Vector3 *translation);
#endif
void EnqueueWZOG();
void shenRefreshUI();

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void UI_SetCashOverlayState(uint8_t state);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void SCNC_StartTrack(void *track) {
    ScenarioSequence *const sequence = g_pSCNC;
    sequence->header.track = track;
    sequence->header.sequence = SCNC_FindTrackChunk(track, SCNC_ASEQ);
    sequence->header.camera = SCNC_FindTrackChunk(track, SCNC_ACAM);
    sequence->header.movement = SCNC_FindTrackChunk(track, SCNC_AMOV);
    sequence->header.stringData = SCNC_FindTrackChunk(track, SCNC_ASTR);
    sequence->header.lipData = SCNC_FindTrackChunk(track, SCNC_ALIP);
    sequence->sequenceCursor = ((const uint32_t *)(sequence->header.sequence)) + 4;
    sequence->frameIndex = 0;
    sequence->frameCount = ((const int32_t *)(sequence->header.sequence))[3];
    sequence->updateMode = 0;
    memset(sequence->functionSlots, 0, offsetof(ScenarioSequence, previousCommand) - offsetof(ScenarioSequence, functionSlots));
    sequence->previousCommand = -21;
    sequence->commandState = 0;
    SCNC_ResetActorMotionState();
    g_sequenceCameraKeyCount = 0;
    sequence->header.active = 1;
}
#endif

void Script_shenSeqUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const int32_t *params = (const int32_t *)rawParams;
    const int32_t command = params[0];
    ScenarioSequence *sequence = g_pSCNC;
    int32_t track;
#if MATCHING
    if (command >= 0)
        goto play;
#endif
    switch (command) {
    case -1:
        if (sequence->header.active == 1 && *sequence->sequenceCursor == 0xffffffffU && sequence->frameCount < sequence->frameIndex + 1)
            SCNC_StopTrack(sequence);
        SCEN_WriteAccumulatorWord(context, g_pSCNC ? (int8_t)g_pSCNC->header.active : 0);
        break;
    case -2:
        SCEN_WriteAccumulatorWord(context, (uint32_t)&sequence->selectedTrackIndex);
        break;
    case -3:
        sequence->header.currentTrackIndex = (int16_t)params[1];
        break;
    case -4:
        sequence->updateMode = 1;
        break;
    case -5:
        sequence->updateMode = 0;
        break;
    case -6:
        SCNC_FadeTrackVoices(sequence);
        SCNC_StopTrack(g_pSCNC);
        break;
    case -7:
        SCEN_WriteAccumulatorWord(context, sequence->delayLatched);
        break;
    case -8:
        track = params[1];
        if (track >= 0 && track < 70)
            SCEN_WriteAccumulatorWord(context, g_SCNCTrackSlots[track].enabled);
        break;
    case -9:
        break;
    case -12:
        track = params[1];
        if (track >= 0 && track < 70)
            g_SCNCTrackSlots[track].enabled = params[2] ? 1 : 0;
        break;
    case -10:
        SCEN_WriteAccumulatorWord(context, SCNC_GetActiveFrameStatus());
        break;
    case -11:
        SCEN_WriteAccumulatorWord(context, SCNC_GetActiveFrameCount());
        break;
    default:
#if MATCHING
    play:
#endif
        SCNC_StopTrack(sequence);
        if (command >= 0 && command < 70) {
            track = command; g_pSCNC->header.currentTrackIndex = track;
            g_pSCNC->delayLatched = 0;
            g_pSCNC->frameStatus = 0;
            SCNC_StartTrack(g_SCNCTrackSlots[command].track);
        }
        break;
    }
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    const int32_t *const parameters = ((const int32_t *)(rawParams));
    ScenarioSequence *const sequence = g_pSCNC;
    switch (parameters[0]) {
    case -8:
        sequence->skipRequested = parameters[1];
        return;
    case -7:
        context->stack->accumulator = sequence->delayLatched;
        return;
    case -6:
        SCNC_FadeTrackVoices(sequence);
        SCNC_StopTrack(g_pSCNC);
        return;
    case -5:
        sequence->updateMode = 0;
        return;
    case -4:
        sequence->updateMode = 1;
        return;
    case -3:
        sequence->header.currentTrackIndex = ((int16_t)(parameters[1]));
        return;
    case -2:
        context->stack->accumulator = ((uintptr_t)(&g_SCNCSelectedTrackIndex));
        return;
    case -1:
        if (sequence->header.active == 1 && *sequence->sequenceCursor == 0xffffffffU && sequence->frameCount < sequence->frameIndex + 1)
            SCNC_StopTrack(sequence);
        context->stack->accumulator = g_pSCNC ? ((int8_t)(g_pSCNC->header.active)) : 0;
        return;
    default:
        SCNC_StopTrack(sequence);
        g_pSCNC->header.currentTrackIndex = ((int16_t)(parameters[0]));
        g_pSCNC->delayLatched = 0;
        SCNC_StartTrack(g_SCNCTrackSlots[g_pSCNC->header.currentTrackIndex].track);
        return;
    }
#endif
}

void Script_AuthorUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    const int32_t *const args = ((const int32_t *)(rawParams));
    const int32_t track = args[1];
    if (track < 0 || track >= 70)
        return;
    switch (args[0]) {
    case 0:
        SCNC_LoadTrack(track, ((const char *)(args[2])), ((const char *)(args[3])));
        break;
    case 1:
        SCNC_ReleaseTrack(track);
        break;
    }
#else
    if (!*((const uint32_t *)(rawParams)))
        SCNC_LoadTrack(((const int32_t *)(rawParams))[1], ((const char *)(((const uint32_t *)(rawParams))[2])), ((const char *)(((const uint32_t *)(rawParams))[3])));
    else if (*((const uint32_t *)(rawParams)) == 1)
        SCNC_ReleaseTrack(((const int32_t *)(rawParams))[1]);
#endif
#endif
}

void Script_UpdatePathConstraints(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    int32_t statusBits = 0;
    PathConstraintState state;
    Vector3 relative;
    Vector2 curves[4] = {{1.551724f, -0.073883995f}, {1.1315789f, -0.029767f}, {0.56666696f, 0.008993999f}, {0.066667f, 0.030021999f}};
    Vector3 spheres[4] = {{0.012999999f, 0.0f, 0.009199999f}, {0.012999999f, 0.0f, -0.009199999f}, {0.012999999f, 0.009199999f, 0.0f},
        {0.012999999f, -0.009199999f, 0.0f}};
    float cosine;
    float localZ;
    float sine;
    uint32_t quadrant;
    const uint32_t *params = (const uint32_t *)rawParams;
    const Vector3 *origin;
    Vector3 *position;
    Vector3 *velocity;
    origin = (const Vector3 *)params[2];
    velocity = (Vector3 *)params[1];
    position = (Vector3 *)params[0];
    relative.x = position->x - origin->x;
    relative.y = position->y - origin->y;
    relative.z = position->z - origin->z;
    sine = CalculateFixedSine(params[3]);
    cosine = CalculateFixedCosine(params[3]);
    state.position.x = __builtin_fmaf(cosine, relative.x, relative.z * sine);
    localZ = -(relative.x * sine);
    state.tangent.x = __builtin_fmaf(cosine, relative.z, localZ);
    state.position.y = relative.y;
    *(Vector3 *)&state.tangent.y = *velocity;
    state.time = 0.03333333f;
    if (CalculatePathHeight(&state, &curves[3]) < 0.0009999999f &&
        state.tangent.y * state.tangent.y + state.velocity.x * state.velocity.x + state.velocity.y * state.velocity.y < 9.999999e-05f &&
        state.position.x * state.position.x + state.tangent.x * state.tangent.x < 0.00033123995f) {
        state.velocity.y = 0.0f;
        state.velocity.x = 0.0f;
        state.tangent.y = 0.0f;
        quadrant = (state.position.x < 0.0f ? 1 : 0) + (state.tangent.x < 0.0f ? 2 : 0) + 1;
    } else {
        int32_t iteration;
        for (iteration = 0; iteration < 10; ++iteration) {
            if (!COLS_UpdatePathWithConstraints(&state, &statusBits, curves, spheres))
                break;
        }
        quadrant = 0;
    }
    relative.x = state.position.x * cosine - state.tangent.x * sine;
    relative.z = __builtin_fmaf(sine, state.position.x, state.tangent.x * cosine);
    relative.y = state.position.y;
    position->x = relative.x + origin->x;
    position->y = relative.y + origin->y;
    position->z = relative.z + origin->z;
    velocity->x = state.tangent.y * 0.97999996f;
    velocity->y = state.velocity.x * 0.97999996f;
    velocity->z = state.velocity.y * 0.97999996f;
    SCEN_WriteAccumulatorWord(context, (((uint32_t)statusBits) << 8U) + quadrant);
#endif
}

void Script_AllocSpline(ScenarioContext *context, void *rawParams) {
    AllocSPLI_ForCamera(*((int32_t *)(rawParams)));
}

void Script_shenSetCameraPosAndTarget(ScenarioContext *context, void *arguments) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    CharacterNode *eye;
    CharacterNode *target;
    if (*((const int32_t *)(arguments)) != -1)
        eye = CHAR_GetTransformNode(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(arguments) + 1)));
    else
        eye = nullptr;
    if (*((const int32_t *)(arguments) + 1) != -1)
        target = CHAR_GetTransformNode(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(arguments) + 1)));
    else
        target = nullptr;
    CAME_AttachEyeNode(eye);
    CAME_AttachTargetNode(target);
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    CharacterNodePrefix *eye = nullptr;
    if (((int32_t)(*((const uint32_t *)(arguments)))) != -1)
        eye = CHAR_GetTransformNode(SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(arguments))[1]));
    {
CharacterNodePrefix *target = nullptr;
    if (((int32_t)(((const uint32_t *)(arguments))[1])) != -1)
        target = CHAR_GetTransformNode(SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(arguments))[1]));
    CAME_AttachEyeNode(eye);
    CAME_AttachTargetNode(target);
}
#endif
}

void Script_RunAuthorAndSetState(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    const uint32_t *const parameters = ((const uint32_t *)(rawParams));
    CAME_BuildScriptAuthorSequence(parameters);
    SetNewAuthorGameState(14);
    StartAnimatedCamera(&g_scriptAuthorSequence, SCEN_FindCharacterByFunctionId(context, parameters[8]), SCEN_FindCharacterByFunctionId(context, parameters[9]));
#endif
}

void Script_srchUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const int32_t *operand = ((const int32_t *)(rawParams)) + 1;
    switch (*((const int32_t *)(rawParams))) {
    case 0:
        SRCH_InitEx(((SearchEntry *)(*operand)));
        SCEN_WriteAccumulatorWord(context, 0xffffffffU);
        break;
    case 4:
        SRCH_SetPendingSelectedIdentifier(*operand);
        SCEN_WriteAccumulatorWord(context, 0xffffffffU);
        break;
    case 5:
        SRCH_SetPendingExplicitMapInfoId(*operand);
        SCEN_WriteAccumulatorWord(context, 0xffffffffU);
        break;
    default:
        SCEN_WriteAccumulatorWord(context, SRCH_ExecuteCommand(*((const int32_t *)(rawParams))));
        break;
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    if (!*((const uint32_t *)(rawParams)))
        SRCH_InitEx(((SearchEntry *)(((const uint32_t *)(rawParams))[1])));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(SRCH_ExecuteCommand(*((const int32_t *)(rawParams))))));
#endif
}

void Script_SetNewCameraState(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    CAME_SetZoomState(*((int32_t *)(rawParams)));
#else
    CAME_SetZoomState(*((const int32_t *)(rawParams)));
#endif
}

void Script_CamCtrl(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const int32_t *x = (const int32_t *)rawParams + 1;
    const int32_t *y = (const int32_t *)rawParams + 2;
    const int32_t *z = (const int32_t *)rawParams + 3;
    Vector3 vector;
    switch (*(const int32_t *)rawParams) {
    case 0:
        vector.x = vector.y = vector.z = 0.0f;
        CAME_SetShakeOffset(&vector);
        CAME_SetViewYawOffset(0, 0);
        vector.x = vector.y = vector.z = 1.0f;
        CAME_SetEyeBlendFactors(&vector);
        CAME_SetTargetBlendFactors(&vector);
        break;
    case 1:
        vector.x = *(const float *)x;
        vector.y = *(const float *)y;
        vector.z = *(const float *)z;
        CAME_SetShakeOffset(&vector);
        break;
    case 2:
        CAME_SetViewYawOffset(*x, *y);
        break;
    case 3:
        vector.x = (float)*x / 100.0f;
        vector.y = (float)*y / 100.0f;
        vector.z = (float)*z / 100.0f;
        CAME_SetEyeBlendFactors(&vector);
        break;
    case 4:
        vector.x = (float)*x / 100.0f;
        vector.y = (float)*y / 100.0f;
        vector.z = (float)*z / 100.0f;
        CAME_SetTargetBlendFactors(&vector);
        break;
    case 5:
        SCEN_WriteAccumulatorWord(context, CAME_IsPlayerViewBlocked() ? -1 : 0);
        break;
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    switch (*((const uint32_t *)(rawParams))) {
    case 0: {
        Vector3 one;
        const Vector3 zero = SHEN_ZERO;
        CAME_SetShakeOffset(&zero);
        CAME_SetViewYawOffset(0);
        one.x = 1.0f;
        one.y = 1.0f;
        one.z = 1.0f;
        CAME_SetEyeBlendFactors(&one);
        CAME_SetTargetBlendFactors(&one);
        break;
    }
    case 1: {
        Vector3 offset;
        offset.x = ((const float *)(rawParams))[1];
        offset.y = ((const float *)(rawParams))[2];
        offset.z = ((const float *)(rawParams))[3];
        CAME_SetShakeOffset(&offset);
        break;
    }
    case 2:
        CAME_SetViewYawOffset(((const int32_t *)(rawParams))[1]);
        break;
    case 3:
    case 4: {
        Vector3 factors;
        factors.x = ((float)(((const int32_t *)(rawParams))[1])) / 100.0f;
        factors.y = ((float)(((const int32_t *)(rawParams))[2])) / 100.0f;
        factors.z = ((float)(((const int32_t *)(rawParams))[3])) / 100.0f;
        if (*((const uint32_t *)(rawParams)) == 3)
            CAME_SetEyeBlendFactors(&factors);
        else
            CAME_SetTargetBlendFactors(&factors);
        break;
    }
    }
#endif
}

void Script_SetAnimatedCameraFov(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    int32_t mode;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    mode = *((const int32_t *)(rawParams));
    if (mode == 0)
        CAME_ResetPerspectiveTransitions();
    else if (mode == 1)
        CAME_StartPerspectiveTracking();
    else if (mode == 2)
        CAME_StartMovingPerspective(((const int32_t *)(rawParams))[1], ((const int32_t *)(rawParams))[2]);
#endif
}

void Script_GetTempAngleInDegrees(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SCEN_WriteAccumulatorFloat(context, CAME_GetTemporaryAngleDegrees(*((const uint32_t *)(rawParams))));
#else
    SCEN_WriteAccumulatorFloat(context, CAME_GetTemporaryAngleDegrees((*((const uint32_t *)(rawParams)) & 0xffU) != 0));
#endif
}

void Script_charaSetRenderOpacity(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    Character *character = SCEN_FindCharacterByFunctionId(context, *((uint32_t *)(rawParams)));
    if (character) {
        float *opacity = &character->renderOpacity;
        *opacity = *((float *)((uint8_t *)(rawParams) + 4));
    }
#else
    SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)))->renderOpacity = ((const float *)(rawParams))[1];
#endif
#endif
}

void Script_SetMaxNPCsNear(ScenarioContext *context, void *rawParams) 
#if SHENMUE_IS_S1
{
    SCEN_WriteAccumulatorWord(context, DRWP_SetMaximumCharacters(*((int32_t *)(rawParams))));
}
#else
{
    {
const int32_t previous = g_MaxEntitiesPerType;
    g_MaxEntitiesPerType = ((int32_t)(*((const uint32_t *)(rawParams))));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(previous)));

}
}
#endif

void Script_SetShadowRange(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    lightSetShadowRange(*((float *)(rawParams)));
    SCEN_WriteAccumulatorFloat(context, lightGetShadowRange());
#else
    lightSetShadowRange(*((const float *)(rawParams)));
    SCEN_WriteAccumulatorFloat(context, lightGetShadowRange());
#endif
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void Script_shenGetNode(context, rawParams)
ScenarioContext *context;
void *rawParams;
{
    Character *character;
    Mt5Object *model;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    {
        Mt5Object **const slot = ((Mt5Object **)(&character->model));
        model = *slot;
    }
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(shenGetNodeByChildIdx(model, *((const int32_t *)((const uint32_t *)(rawParams) + 1))))));
}
#else
void Script_shenGetNode(ScenarioContext *context, void *rawParams) {
    Character *character;
    Mt5Object *node;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    node = shenGetNodeByChildIdx(((Mt5Object *)(character->attachmentControl)), ((const int32_t *)(rawParams))[1]);
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(node)));
}
#endif

void Script_SetPackTaskFlags(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    CharacterIdTransform *row = CHRD_GetLocalPosition(*((int32_t *)(rawParams)));
    PackSlot *slot = PACK_GetReadyPack();
    row->collisionData = PACK_GetCollisionData(slot);
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    CharacterNodePrefix *node;
    node = CHRD_GetLocalPosition(((int16_t)(*((const int32_t *)(rawParams)))));
    node->mapQuery = PACK_GetCollisionData(PACK_GetReadyPack());
#endif
}

void Script_scenUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    ScenarioFunctionWork *work = g_scenarioFunctionWork;
    const uint32_t *p3 = (const uint32_t *)rawParams + 3;
    const uint32_t *p2 = (const uint32_t *)rawParams + 2;
    const uint32_t *p1 = (const uint32_t *)rawParams + 1;
    uint32_t event[2];
    switch (*(const uint32_t *)rawParams) {
    case 0:
        SCNT_InitWrapper_s1();
        break;
    case 1:
        CreateScenSequenceCharacters_s1();
        break;
    case 2:
        UpdateScenTaskTimer_s1();
        break;
    case 6:
        if (*p1 == 1)
            work->u.flagBytes[3] |= 1U;
        if (!*p1)
            g_scenarioFunctionWork->u.flagBytes[3] &= 0xfeU;
        break;
    case 7:
        RequestScenRuntimeObject(*p1, *p2);
        break;
    case 8:
        ResetScenScriptRuntimeState_s1();
        break;
    case 9:
        SetScenRuntimeObjectRange(*p1, *p2, *p3, ((const uint32_t *)rawParams)[4]);
        break;
    case 10:
        SetScenRuntimeObjectRadius(*p1, *(const float *)p2);
        break;
    case 11:
    case 13:
    case 15:
        SCEN_WriteAccumulatorWord(context, GetScenarioFlagOrStat(*(const uint32_t *)rawParams, *p1));
        break;
    case 12:
    case 14:
    case 16:
        SetScenarioFlagOrStat(*(const uint32_t *)rawParams, *p1, *p2);
        break;
    case 17:
        SCEN_WriteAccumulatorWord(context, QueryScenRuntimeObject(0, *p1, 0));
        break;
    case 18:
        SCEN_WriteAccumulatorWord(context, QueryScenRuntimeObject(*p1, *p2, 0));
        break;
    case 19:
        SCEN_WriteAccumulatorWord(context, QueryScenRuntimeObject(*p1, *p2, *p3));
        break;
    case 20:
        SCEN_WriteAccumulatorWord(context, SetScenRuntimeObjectUtilityState(*p1, *p2));
        break;
    case 21:
        SCEN_WriteAccumulatorWord(context, (work->u.flags & 0x00800000U) != 0);
        break;
    case 22:
        ResetScenRuntimeState_s1();
        break;
    case 23:
        while (SCNF_DequeueRelationEvent(event)) {
        }
        break;
    case 24:
        SCEN_WriteAccumulatorWord(context, StoreScenRuntimeObjectText(*p1));
        break;
    case 25:
        SCEN_WriteAccumulatorBoolean(context, 0);
        break;
    case 26:
        SCEN_WriteAccumulatorBoolean(context, SCNF_GetConversationCueFlag());
        break;
    case 27:
        SCEN_SetConversationRequestsEnabled(*p1);
        break;
    case 28:
        SCEN_WriteAccumulatorBoolean(context, SCNF_HasFocusedInteraction());
        break;
    case 29:
        g_scenFocusState = 0;
        break;
    case 30:
        g_scenInteractionMode = *p1;
        break;
    }
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    SCRIPT_ARGS_DECLARE(arguments, context, rawParams);
    uint32_t command;
    SCRIPT_ARGS_INIT(arguments, context, rawParams);
    command = SCRIPT_ARGS_WORD(arguments, 0);
    switch (command) {
    case 0:
        g_scenarioFunctionWork->active = 0;
        if (g_scenarioFunctionWork->activeObject && (g_scenarioFunctionWork->activeObject->u.runtimeFlagBytes[3] & 2U)) {
            SCNT_DisableSubtitles(g_scenarioFunctionWork->scenarioTask);
            g_scnfPausedCueTicks = *((volatile uint32_t *)(kTimerCounterRegister)) - g_scnfCueStartTicks;
            g_scenarioFunctionWork->pendingDeltaReset = 1;
        }
        return;
    case 1:
        CreateScenSequenceCharacters();
        return;
    case 2:
        g_scenarioFunctionWork->active = 1;
        if (g_scenarioFunctionWork->pendingDeltaReset) {
            g_scnfCueStartTicks = *((volatile uint32_t *)(kTimerCounterRegister)) - g_scnfPausedCueTicks;
            g_scenarioFunctionWork->pendingDeltaReset = 0;
        }
        return;
    case 6:
        if (SCRIPT_ARGS_WORD(arguments, 1) == 1)
            g_scenarioFunctionWork->u.flagBytes[3] |= 1U;
        if (!SCRIPT_ARGS_WORD(arguments, 1))
            g_scenarioFunctionWork->u.flagBytes[3] &= 0xfeU;
        return;
    case 7:
        RequestScenRuntimeObject(SCRIPT_ARGS_WORD(arguments, 1), ((int16_t)(SCRIPT_ARGS_WORD(arguments, 2))));
        return;
    case 8:
        ResetScenScriptRuntimeState();
        return;
    case 9:
        SetScenRuntimeObjectRange(SCRIPT_ARGS_WORD(arguments, 1), SCRIPT_ARGS_SIGNED(arguments, 2),
            SCRIPT_ARGS_SIGNED(arguments, 3), ((uint16_t)(SCRIPT_ARGS_WORD(arguments, 4))));
        return;
    case 10:
        SetScenRuntimeObjectRadius(SCRIPT_ARGS_WORD(arguments, 1), SCRIPT_ARGS_SCALAR(arguments, 2));
        return;
    case 11:
    case 13:
    case 15: {
        ScenExprValue expression = {0};
    expression.type = ((int8_t)((command - 11) / 2 + 2));
    expression.retained01 = 0;
    expression.value = ((int16_t)(SCRIPT_ARGS_WORD(arguments, 1)));
        SCEN_WriteAccumulatorWord(context, ResolveScenExprValue(&expression));
        return;
    }
    case 12:
    case 14:
    case 16: {
        ScenExprValue expression = {0};
    expression.type = ((int8_t)((command - 12) / 2 + 2));
    expression.retained01 = 0;
    expression.value = ((int16_t)(SCRIPT_ARGS_WORD(arguments, 1)));
        CommitScenExprValue(&expression, SCRIPT_ARGS_SIGNED(arguments, 2));
        return;
    }
    case 17:
        SCEN_WriteAccumulatorWord(context, QueryScenRuntimeObject(0, SCRIPT_ARGS_WORD(arguments, 1), 0));
        return;
    case 18:
        SCEN_WriteAccumulatorWord(context, QueryScenRuntimeObject(SCRIPT_ARGS_WORD(arguments, 1), SCRIPT_ARGS_WORD(arguments, 2), 0));
        return;
    case 19:
        SCEN_WriteAccumulatorWord(context, QueryScenRuntimeObject(SCRIPT_ARGS_WORD(arguments, 1), SCRIPT_ARGS_WORD(arguments, 2), SCRIPT_ARGS_SIGNED(arguments, 3)));
        return;
    case 20:
        SCEN_WriteAccumulatorWord(context, SetScenRuntimeObjectUtilityState(SCRIPT_ARGS_WORD(arguments, 1), SCRIPT_ARGS_SIGNED(arguments, 2)));
        return;
    case 21:
        SCEN_WriteAccumulatorWord(context, (g_scenarioFunctionWork->u.flagBytes[2] >> 7U) & 1U);
        return;
    case 22:
        ResetScenRuntimeState();
        return;
    case 23: {
        uint32_t event[2];
        while (SCNF_DequeueRelationEvent(event)) {
        }
        return;
    }
    case 24:
        SCEN_WriteAccumulatorWord(context, StoreScenRuntimeObjectText(SCRIPT_ARGS_WORD(arguments, 1)));
        return;
    case 25:
        SCEN_WriteAccumulatorBoolean(context, ((int8_t)(g_scenInteractionInput.playerInputMode)));
        return;
    case 26:
        SCEN_WriteAccumulatorBoolean(context, SCNF_GetConversationCueFlag());
        return;
    case 27:
        SCEN_SetConversationRequestsEnabled(SCRIPT_ARGS_SIGNED(arguments, 1));
        return;
    }
#endif
}

void Script_EV_PAK_AFS_Utils(ScenarioContext *context, void *rawParams) {
    const EventPackAfsParameters *const params = ((const EventPackAfsParameters *)(rawParams));
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const uint32_t *args = (const uint32_t *)rawParams;
    PackSlot *slot;
    PackOwner *owner;
    switch (args[0]) {
    case 0:
        switch (args[1]) {
        case 0:
            if (PACK_FindSlotByName(SCENARIO_POINTER(const char, args[3])))
                SCEN_WriteAccumulatorBoolean(context, 0);
            else
                SCEN_WriteAccumulatorBoolean(context, PACK_QueueLoosePackage(SCENARIO_POINTER(const char, args[2]), SCENARIO_POINTER(const char, args[3])) != 0);
            break;
        case 2:
            SCEN_WriteAccumulatorBoolean(context, PACK_HasValidPack() != 0);
            break;
        case 4:
            PACK_CancelLoadingRead();
            break;
        case 5:
            SCEN_WriteAccumulatorBoolean(context, PACK_FindSlotByName(SCENARIO_POINTER(const char, args[2])) != 0);
            break;
        case 6:
            PACK_LoadFile(PACK_FindSlotByName(SCENARIO_POINTER(const char, args[2])));
            break;
        case 7:
            PACK_Drain();
            break;
        case 8:
            if (PACK_FindAfsEntrySlot(SCENARIO_POINTER(PackOwner, args[2]), args[3], args[4])) {
                SCEN_WriteAccumulatorBoolean(context, 0);
            } else {
                if (PACK_GetLoadingSlot())
                    SCEN_WriteAccumulatorBoolean(context, 0);
                PACK_LoadHumanByIndex(SCENARIO_POINTER(PackOwner, args[2]), args[3], args[4]);
                SCEN_WriteAccumulatorBoolean(context, 1);
            }
            break;
        case 9:
            slot = PACK_FindSlotByName(SCENARIO_POINTER(const char, args[2]));
            SCEN_WriteAccumulatorWord(context, (uintptr_t)PACK_GetMapIndices(slot));
            break;
        case 10:
            PACK_SetCallbackBudget(args[2]);
            break;
        case 11:
            SCEN_WriteAccumulatorWord(context, PACK_GetCallbackBudget());
            break;
        }
        break;
    case 1:
        switch (args[1]) {
        case 0:
            owner = PACK_ReadAFS(SCENARIO_POINTER(const char, args[2]), SCENARIO_POINTER(const char, args[3]));
            break;
        case 1:
            owner = (PackOwner *)PACK_FreeOwnerADFSData(SCENARIO_POINTER(void, args[2]));
            break;
        default:
            return;
        }
        SCEN_WriteAccumulatorWord(context, (uintptr_t)owner);
        break;
    case 2:
        switch (args[1]) {
        case 0:
            SCEN_WriteAccumulatorWord(context, PACK_IsCacheEnabled());
            break;
        case 1:
            PACK_SetCacheEnabled(args[2]);
            break;
        case 2:
            PACK_SetReadyPack(PACK_FindSlotByName(SCENARIO_POINTER(const char, args[2])));
            break;
        case 3:
            slot = PACK_FindSlotByName(SCENARIO_POINTER(const char, args[2]));
            SCEN_WriteAccumulatorBoolean(context, slot && PACK_GetReadyPack() == slot);
            break;
        }
        break;
    case 3:
        if (args[1] == 0)
            COLS_ReloadMapChunk();
        break;
    }
#else

    if (params->mode == 0) {
        switch (params->operation) {
        case 0: {
            const char *const root = SCENARIO_POINTER(const char, params->offset2);
            const char *const package = SCENARIO_POINTER(const char, params->offset);
            if (PACK_FindSlotByName(package)) {
                context->stack->accumulator = 0;
                return;
            }
            context->stack->accumulator = PACK_QueueFile(root, package, 0) ? 0xffffffffU : 0U;
            return;
        }
        case 2:
            context->stack->accumulator = PACK_HasValidPack() ? 0xffffffffU : 0;
            return;
        case 4:
            PACK_CancelLoadingRead();
            return;
        case 5:
            context->stack->accumulator = PACK_FindSlotByName(SCENARIO_POINTER(const char, params->offset2)) ? 0xffffffffU : 0U;
            return;
        case 6:
            PACK_FreeSlot(PACK_FindSlotByName(SCENARIO_POINTER(const char, params->offset2)));
            return;
        case 7:
            PACK_Drain();
            return;
        case 8: {
            PackOwner *const owner = SCENARIO_POINTER(PackOwner, params->offset2);
            if (PACK_FindAfsEntrySlot(owner, ((int32_t)(params->offset)), ((int32_t)(params->value)))) {
                context->stack->accumulator = 0;
                return;
            }
            if (PACK_GetLoadingSlot()) {
                SCEN_WriteAccumulatorBoolean(context, 0);
            }
            PACK_LoadHumanByIndex(owner, params->offset, ((uint32_t)(params->value)));
            context->stack->accumulator = 0xffffffffU;
            return;
        }
        case 9: {
            PackSlot *const slot = PACK_FindSlotByName(SCENARIO_POINTER(const char, params->offset2));
            context->stack->accumulator = ((uintptr_t)(PACK_GetMapIndices(slot)));
            return;
        }
        case 10:
            PACK_SetCallbackBudget(((int32_t)(params->offset2)));
            return;
        case 11:
            context->stack->accumulator = ((uint32_t)(PACK_GetCallbackBudget()));
            return;
        default:
            return;
        }
    }
    if (params->mode == 1) {
        switch (params->operation) {
        case 0: {
            PackOwner *const owner = PACK_ReadAFS(SCENARIO_POINTER(const char, params->offset2), SCENARIO_POINTER(const char, params->offset));
            context->stack->accumulator = ((uintptr_t)(owner));
            return;
        }
        case 1:
            context->stack->accumulator = ((uint32_t)(PACK_FreeOwnerADFSData(SCENARIO_POINTER(void, params->offset2))));
            return;
        default:
            return;
        }
    }
    if (params->mode == 2) {
        switch (params->operation) {
        case 0:
            context->stack->accumulator = ((uint32_t)(PACK_IsCacheEnabled()));
            return;
        case 1:
            PACK_SetCacheEnabled(((int32_t)(params->offset2)));
            return;
        case 2:
            PACK_SetReadyPack(PACK_FindSlotByName(SCENARIO_POINTER(const char, params->offset2)));
            return;
        case 3: {
            PackSlot *const slot = PACK_FindSlotByName(SCENARIO_POINTER(const char, params->offset2));
            context->stack->accumulator = slot && PACK_GetReadyPack() == slot ? 0xffffffffU : 0U;
            return;
        }
        default:
            return;
        }
    }
#endif
}

void Script_GetConversationDetails(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        SCEN_WriteAccumulatorWord(context, (uint8_t)shenGetPlayerGameState());
        break;
    case 1:
        UI_ResetConversationDetailsState();
        break;
    case 2:
        if ((uint8_t)shenGetPlayerGameState() == 5)
            UI_SetCashOverlayState(5);
        break;
    case 3:
        if ((uint8_t)shenGetPlayerGameState() == 3)
            UI_RequestActionMenuClose(5);
        break;
    case 4:
        UI_SetIconMenuEnabled(1);
        break;
    case 5:
        UI_SetIconMenuEnabled(0);
        break;
    case 6:
        UI_ResetForCPCT();
        break;
    case 7:
        UI_CloseConversationUIAndReturnToFreeRoam();
        break;
    case 8:
        if (((const int32_t *)(rawParams))[1] != -1)
            UI_ICLISetSharedItemPreview(((const int32_t *)(rawParams))[1]);
        else
            UI_ICLIResetSharedItemMenu();
        break;
    case 9:
        SCEN_WriteAccumulatorWord(context, UI_ICLISharedItemMenuIsActive());
        break;
    case 10:
        EnqueueTMEX();
        break;
    case 11:
        DestroyTMEX();
        break;
    case 12:
        SCEN_WriteAccumulatorWord(context, (int8_t)TMEX_GetPresentationState());
        break;
    case 13:
        UI_StopPlayingCassettes();
        break;
    }
#else
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(((uint8_t)(UI_GetInputMode())))));
        break;
    case 1:
        UI_ResetConversationDetailsState();
        break;
    case 2:
        UI_ICMoWaitCloseAnimation();
        break;
    case 3:
        if (((uint8_t)(UI_GetInputMode())) == 3) {
            g_actionMenuWork.state = 5;
        }
        break;
    case 4:
        g_iconMenuEnabled = 1;
        break;
    case 5:
        g_iconMenuEnabled = 0;
        break;
    case 6:
        UI_ResetForCPCT();
        break;
    case 7:
        UI_CloseConversationUIAndReturnToFreeRoam();
        break;
    default:
        break;
    }
#endif
}

#if SHENMUE_IS_S1

void Script_NoOp_056(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_057(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_058(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

#endif

#if !MATCHING
uint8_t EV_IsQteIdle();
int16_t EV_ConsumeQteResult();
void EVT_AT_ResultQTE();
void EVT_AT_QTE(uint16_t expectedStatus, int16_t timeoutFrames, int8_t promptMode, uint8_t bonusFrames, int32_t unused);
void UI_QteSessionControl(uint8_t mode);
#endif

int32_t SCNF_UIUtils(ScenarioContext *context, void *params) {
    if (((const int32_t *)(params))[5] == -1) {
        SCEN_WriteAccumulatorWord(context, EV_IsQteIdle() ? 0xffffU : ((uint16_t)(EV_ConsumeQteResult())));
    } else if (((const int32_t *)(params))[5] > 0) {
        EVT_AT_ResultQTE();
    } else {
        EVT_AT_QTE(((uint16_t)(*((const uint32_t *)(params)))), ((int16_t)(((const uint32_t *)(params))[1])), ((int8_t)(((const uint32_t *)(params))[2])), ((uint8_t)(((const uint32_t *)(params))[3])), ((int32_t)(((const uint32_t *)(params))[4])));
        return 0;
    }
    return 0x10000;
}

int32_t SCNF_GetQteOverlayResultIfIdle(ScenarioContext *context, void *params) {
    if (((uint8_t)(EV_IsQteIdle()))) {
        SCEN_WriteAccumulatorWord(context, ((uint16_t)(EV_ConsumeQteResult())));
        return 0x10000;
    }
    return 0;
}

void Script_SetQteOverlayTimeoutTuning(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    UI_QteSessionControl(*((const uint8_t *)(rawParams)));
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
    const int32_t *const params = ((const int32_t *)(rawParams));
    switch (params[1]) {
    case 0:
        UI_QteSessionControl(((uint8_t)(params[0])));
        break;
    case 1:
        UI_SetQteTimeoutBoost(0);
        break;
    case 2:
        UI_SetQteTimeoutStepFrames(((int16_t)(params[0])));
        break;
    case 3:
        UI_SetQteTimeoutPendingBonusFrames(((int16_t)(params[0])));
        break;
    case 4:
        UI_SetQteTimeoutMaximumFrames(((int16_t)(params[0])));
        break;
    }
#endif
}

void Script_cassetteUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SCEN_WriteAccumulatorWord(context, ConsumeCassetteUtilityResult());
#else
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(ConsumeCassetteUtilityResult(true))));
#endif
}

void Script_SetOwnedItemMenuFlagIfOwned(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const uint32_t *item = ((const uint32_t *)(rawParams)) + 1;
    const uint32_t *value = ((const uint32_t *)(rawParams)) + 2;
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        SetOwnedItemMenuAttribute(*item, (*value & 2U) ? 1 : 0);
        break;
    case 1:
        SCEN_WriteAccumulatorWord(context, ((uint8_t)(SetOwnedItemMenuAttribute(*item, *value))));
        break;
    }
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    SetTrialInventoryItemAttribute(((uint8_t)(*((const uint32_t *)(rawParams)))), ((int16_t)(((const uint32_t *)(rawParams))[1])));
#endif
}

void Script_GetCassetteFlags(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    if (((const uint32_t *)(rawParams))[3])
        AddCassetteTapeCount(((uint8_t)(*((const uint32_t *)(rawParams)))), ((uint8_t)(((const uint32_t *)(rawParams))[1])));
    else
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(AddInventoryItemCount(((uint16_t)(*((const uint32_t *)(rawParams)))), ((uint8_t)(((const uint32_t *)(rawParams))[1]))))));
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(AddTrialInventoryItem(((uint8_t)(*((const uint32_t *)(rawParams)))), ((int16_t)(((const uint32_t *)(rawParams))[1])), ((int16_t)(((const uint32_t *)(rawParams))[2]))))));
#endif
}

void Script_GetCassetteFlags_0(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    if (((const uint32_t *)(rawParams))[2])
        RemoveCassetteTapeCount(((uint8_t)(*((const uint32_t *)(rawParams)))), ((uint8_t)(((const uint32_t *)(rawParams))[1])));
    else
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(RemoveInventoryItemCount(((uint16_t)(*((const uint32_t *)(rawParams)))), ((uint8_t)(((const uint32_t *)(rawParams))[1]))))));
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(RemoveTrialInventoryItem(((uint8_t)(*((const uint32_t *)(rawParams)))), ((int16_t)(((const uint32_t *)(rawParams))[1]))))));
#endif
}

void Script_GetOwnedItemCount(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    if (((const uint32_t *)(rawParams))[1])
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(((int32_t)(((int16_t)(GetCassetteTapeCount(((uint8_t)(*((const uint32_t *)(rawParams))))))))))));
    else
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(GetInventoryItemCount(((uint16_t)(*((const uint32_t *)(rawParams))))))));
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(((int32_t)(((int8_t)(GetTrialInventoryItemCount(((uint8_t)(*((const uint32_t *)(rawParams))))))))))));
#endif
}

void Script_shenCashUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    UI_ICMoShowCurrentBalance(*((const int32_t *)(rawParams)));
#else
    if (!rawParams)
        return;
    UI_ICMoShowCurrentBalance(*((const uint8_t *)(rawParams)) != 0);
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void Script_StepUtils(context, rawParams)
ScenarioContext *context;
void *rawParams;
{
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(((int32_t)(SCEN_GetCurrentScenarioStep() % 10)))));
        break;
    case 1:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(((int32_t)(SCEN_GetCurrentScenarioStep() / 10)))));
        break;
    case 2:
        SCEN_SetCurrentScenarioStep(((const uint32_t *)(rawParams))[1]);
        break;
    }
}
#else
void Script_StepUtils(ScenarioContext *context, void *rawParams) {
    if (*((const uint32_t *)(rawParams)) == 0)
        SCEN_WriteAccumulatorWord(context, floatAsU32(SCEN_GetCurrentScenarioStep()));
    else if (*((const uint32_t *)(rawParams)) == 1)
        SCEN_SetCurrentScenarioStep(((const float *)(rawParams))[1]);
}
#endif

void Script_SetActionSelectorHUDElementVisibility(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_S1
    HUD_SetDefaultPromptsSuppressed(*((const uint32_t *)(rawParams)));
#else
    g_disableClockAndActionSelector = *((const uint8_t *)(rawParams));
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1

void Script_wazaUtils(context, rawParams)
ScenarioContext *context;
void *rawParams;
{
    const uint32_t *value = (const uint32_t *)rawParams + 2;
    const uint32_t *item = (const uint32_t *)rawParams + 1;
    switch (*(const uint32_t *)rawParams) {
    case 0:
        EnqueueWZOG();
        break;
    case 1:
        shenRefreshUI();
        break;
    case 2:
        UpdateMoveSkill(0, *item, *value, ((const uint32_t *)rawParams)[3]);
        break;
    case 3:
        UpdateMoveSkill(1, *item, *value, 1);
        break;
    case 4:
        EnqueueEWZO(0x80, 0, 0);
        break;
    case 5:
        EnqueueEWZO(0x81, 0, 0);
        break;
    case 6:
        SCEN_WriteAccumulatorWord(context, (int16_t)UpdateMoveSkill(2, *item, *value, 1));
        break;
    case 7:
        EnqueueEWZO(0x82, 0, 0);
        break;
    }
}

#endif

void Script_lightSetGlobalSceneLighting(ScenarioContext *context, void *rawParams) {
    lightSetGlobalSceneLighting(((const Vector4 *)(*((const uint32_t *)(rawParams)))));
}

#if SHENMUE_IS_S1

void Script_lightSetSlotEnabled(ScenarioContext *context, void *params) {
    if (((const uint32_t *)(params))[1] == UINT32_MAX)
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(GetLightEnabled(*((const uint32_t *)(params))))));
    else
        lightSetSlotEnabled(*((const uint32_t *)(params)), ((const uint32_t *)(params))[1]);
}

void Script_LightUtils(ScenarioContext *context, void *params) {
    const uint32_t *words = (const uint32_t *)params;
    const uint32_t *value = (const uint32_t *)params + 2;
    switch (words[1]) {
    case 0:
        SetLightBaseType(*words, *value);
        break;
    case 1:
        LGHT_TrialColourModeNullsub(*words, *value);
        break;
    case 2:
        SetRGBStruct(*words, *(const Vector4 *const *)value);
        break;
    case 3:
        LGHT_TrialIntensityModeNullsub(*words, *value);
        break;
    case 4:
        SetLightIntensity(*words, *(const float *)value);
        break;
    case 5:
        SetLightFalloffRangeByIndex(*words, *(const float *)value);
        break;
    case 6:
        SetLightFalloffByRef(*words, *(const float *const *)value);
        break;
    case 7:
        SetLightDirectionVectorByIndex(*words, *(const Vector3 *const *)value);
        break;
    case 8:
        SetEffectTransformByIndex(*words, *(const Vector3 *const *)value);
        break;
    case 9:
        LGHT_TrialDirectionModeNullsub(*words, *value);
        break;
    case 10:
        SetLightAngleByIndex(*words, *(const int32_t *)value);
        break;
    case 11:
        SetLightSpecialFlag(*words, *value);
        break;
    }
}

#endif

void Script_lightResetSlotToDefaults(ScenarioContext *context, void *rawParams) {
    lightResetSlotToDefaults(*((const uint32_t *)(rawParams)));
}

void Script_shenSetLightingMode(ScenarioContext *context, void *rawParams) {
    shenSetLightingMode(*((const int32_t *)(rawParams)));
}

void Script_lightResetAndEnableDefaultSlot(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SetLightSpecialFlag(*((const uint32_t *)(rawParams)), *((const uint32_t *)((const uint8_t *)(rawParams) + 4)));
#else
    ((void (*)(uint32_t, uint32_t))(lightEnableDefaultSlot))(*((const uint32_t *)(rawParams)), *((const uint32_t *)((const uint8_t *)(rawParams) + 4)));
#endif
}

void Script_lightDirLightEnable(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    lightEnableDirLight(*((const uint32_t *)(rawParams)), *((const Vector3 **)((const uint8_t *)(rawParams) + 4)));
#else
    lightEnableDirLight(*((const uint32_t *)(rawParams)), ((const Vector3 *)(*((const uint32_t *)((const uint32_t *)(rawParams) + 1)))));
#endif
}

void Script_lightEnablePointLightAt(ScenarioContext *context, void *rawParams) {
#if !SHENMUE_IS_S1
    if (!rawParams)
        return;
#endif
#if SHENMUE_IS_S1
    lightEnablePointLightAt(*((const uint32_t *)(rawParams)), *((const Vector3 **)((const uint8_t *)(rawParams) + 4)));
#else
    lightEnablePointLightAt(*((const uint32_t *)(rawParams)), ((const Vector3 *)(((const uint32_t *)(rawParams))[1])));
#endif
}

void Script_lightSpotLightEnable(ScenarioContext *context, void *rawParams) {
#if !SHENMUE_IS_S1
    if (!rawParams)
        return;
#endif
    lightEnableSpotLight(*((const uint32_t *)(rawParams)), ((const Vector3 *)(((const uint32_t *)(rawParams))[1])), ((const Vector3 *)(((const uint32_t *)(rawParams))[2])));
}

#if SHENMUE_IS_S1

void Script_lightSetGlobalLightAndKey(ScenarioContext *context, void *params) {
    Vector4 ambient;
    Vector3 direction;
    ambient.x = *((const float *)(params));
    ambient.y = *((const float *)(params));
    ambient.z = *((const float *)(params));
    ambient.w = *((const float *)(params));
    lightSetGlobalSceneLighting(&ambient);
    direction.x = ((const float *)(params))[1];
    direction.y = ((const float *)(params))[2];
    direction.z = ((const float *)(params))[3];
    SetEffectTransformByIndex(0, &direction);
    ambient.x = 1.0f;
    ambient.y = ((const float *)(params))[4];
    ambient.z = ((const float *)(params))[5];
    ambient.w = ((const float *)(params))[6];
    SetRGBStruct(0, &ambient);
}

#endif

void Script_lightCreatePoint(ScenarioContext *context, void *params) {
    float *const *slot = (float *const *)((const uint32_t *)params + 1);
    Vector4 ambient;
    ambient.x = **slot;
    ambient.y = **slot;
    ambient.z = **slot;
    ambient.w = **slot;
    lightSetGlobalSceneLighting(&ambient);
    **slot = 1.0f;
    lightEnablePointLightAt(*(const uint32_t *)params, (const Vector3 *)(*slot + 8));
    SetRGBStruct(*(const uint32_t *)params, (const Vector4 *)*slot);
    SetLightIntensity(*(const uint32_t *)params, (*slot)[4]);
    SetLightFalloffRangeByIndex(*(const uint32_t *)params, (*slot)[5]);
    SetLightFalloffByRef(*(const uint32_t *)params, *slot + 6);
}

void Script_ClearInputFlags(ScenarioContext *context, void *param) {
    Input_QueueStartPress();
}

#if SHENMUE_IS_S1

void Script_SetupLightFromTable(ScenarioContext *context, void *params) {
    LGHT_Parse(*((const uint32_t *)(params)));
}

#endif

void Script_lightUtils(ScenarioContext *context, void *params) {
    uint32_t index;
    uint32_t type;
    index = *((const uint32_t *)(params));
    type = ((const uint32_t *)(params))[1];
    lightResetSlotToDefaults(index);
    SetLightBaseType(index, type);
    if (type == 2 || type == 3 || type == 4) {
        float falloff[2];
        Vector4 colour;
        const float *const values = ((const float *)(((const uint32_t *)(params))[2]));
        colour.x = 1.0f;
        colour.y = values[0];
        colour.z = values[1];
        colour.w = values[2];
        SetRGBStruct(index, &colour);
        SetLightIntensity(index, values[3]);
        if (type == 2) {
            SetEffectTransformByIndex(index, ((const Vector3 *)(values + 4)));
        } else if (type == 3) {
            SetLightDirectionVectorByIndex(index, ((const Vector3 *)(values + 4)));
            SetLightFalloffRangeByIndex(index, values[7]);
            falloff[0] = values[8];
            falloff[1] = 8.0f;
            SetLightFalloffByRef(index, falloff);
        } else {
            SetEffectTransformByIndex(index, ((const Vector3 *)(values + 4)));
            SetLightDirectionVectorByIndex(index, ((const Vector3 *)(values + 7)));
            falloff[0] = values[11];
            falloff[1] = 8.0f;
            SetLightFalloffByRef(index, falloff);
            SetLightAngleByIndex(index, ((const int32_t *)(values))[12]);
        }
    }
    lightEnableSlot(index);
}

void Script_SetShadowFlags(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    switch (((const uint32_t *)(rawParams))[1]) {
    case 0:
        lightDisableMaskBit(character, ((const uint32_t *)(rawParams))[2]);
        break;
    case 1:
        lightEnableMaskBit(character, ((const uint32_t *)(rawParams))[2]);
        break;
    case 2:
        lightSetMaskCount(character, ((const int32_t *)(rawParams))[2]);
        break;
    case 3:
        lightSetRadius(character, ((const float *)(rawParams))[2]);
        break;
    case 4:
        lightSetShadowMode(0);
        break;
    case 5:
        lightSetShadowMode(1);
        break;
    case 6:
        lightSetShadowBlackness(((const float *)(rawParams))[2]);
        break;
    }
#endif
}

void Script_GetCurrentEntryPoint(ScenarioContext *context, void *param) {
    SCEN_WriteAccumulatorWord(context, g_entryPoint);
}

void Script_SetStaticSceneObjectTransformSource(ScenarioContext *context, void *arguments) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SCEN_WriteAccumulatorBoolean(context, DYNM_GetStaticTransformSource(*((const int32_t *)(arguments))));
    DYNM_SetStaticTransformSource(((const int32_t *)(arguments))[1], *((const int32_t *)(arguments)));
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    const int32_t *const params = ((const int32_t *)(arguments));
    DYNM_SetStaticTransformSource(params[1], params[0]);
#endif
}

void Script_mapmSetRenderFlag(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SCEN_WriteAccumulatorBoolean(context, DYNM_GetRenderEnabled(*((const int32_t *)(rawParams))));
    DYNM_SetRenderEnabled(((const int32_t *)(rawParams))[1], *((const int32_t *)(rawParams)));
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    SCRIPT_ARGS_DECLARE(arguments, context, rawParams);
    SCRIPT_ARGS_INIT(arguments, context, rawParams);
    DYNM_SetRenderEnabled(SCRIPT_ARGS_SIGNED(arguments, 1), SCRIPT_ARGS_SIGNED(arguments, 0));
#endif
}

void Script_InsertObjectIntoXFormStack(ScenarioContext *context, void *arguments) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SCEN_WriteAccumulatorBoolean(context, DYNM_GetStaticTransformEnabled(*((const int32_t *)(arguments))));
    DYNM_SetStaticTransformEnabled(((const int32_t *)(arguments))[1], *((const int32_t *)(arguments)));
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    const int32_t *const params = ((const int32_t *)(arguments));
    DYNM_SetStaticTransformEnabled(params[1], params[0]);
#endif
}

void Script_SetDynamicMapTransform(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    DYNM_SetMapPosition(((const Vector3 *)(((const uint32_t *)(rawParams))[1])), *((const int32_t *)(rawParams)));
    DYNM_SetMapYaw(((const int32_t *)(rawParams))[2], *((const int32_t *)(rawParams)));
#endif
}

void Script_maprLoadRes(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const uint32_t *operand = ((const uint32_t *)(rawParams)) + 1;
    uint32_t fragmented;
    uint32_t largest;
    uint32_t total;
    switch (*((const uint32_t *)(rawParams))) {
    case 6:
        ReadMAPR(((const char *)(*operand)), ((const char *)(((const uint32_t *)(rawParams))[2])), ((const int32_t *)(rawParams))[3]);
        break;
    case 7:
        DYNM_ReleaseMapSlot(((int32_t)(*operand)));
        kmGetFreeTextureMem(((KMUINT32 *)(&total)), ((KMUINT32 *)(&largest)));
        HLib_GetHeapStats(&total, &largest, &fragmented);
        break;
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    if (*((const uint32_t *)(rawParams)) == 6) {
        ReadMAPR(((const char *)(((const uint32_t *)(rawParams))[1])), ((const char *)(((const uint32_t *)(rawParams))[2])), ((const int32_t *)(rawParams))[3]);
    } else if (*((const uint32_t *)(rawParams)) == 7) {
        uint32_t total;
        uint32_t largest;
        uint32_t fragmented;
        KMUINT32 textureTotal;
        KMUINT32 textureLargest;
        DYNM_ReleaseMapSlot(((const int32_t *)(rawParams))[1]);

        kmGetFreeTextureMem(&textureTotal, &textureLargest);
        HLib_GetHeapStats(&total, &largest, &fragmented);
    }
#endif
}

void Script_SetDynamicMapStaticSceneMode(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SCEN_WriteAccumulatorBoolean(context, DYNM_GetStaticSceneMode(*((const int32_t *)(rawParams))));
    DYNM_SetStaticSceneMode(((const int32_t *)(rawParams))[1], *((const int32_t *)(rawParams)));
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    SCRIPT_ARGS_DECLARE(arguments, context, rawParams);
    SCRIPT_ARGS_INIT(arguments, context, rawParams);
    DYNM_SetStaticSceneMode(SCRIPT_ARGS_SIGNED(arguments, 1), SCRIPT_ARGS_SIGNED(arguments, 0));
#endif
}

void Script_SetDynamicMapDebugDrawFlag(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    DYNM_SetDebugDrawFlag(*((const int32_t *)((const uint8_t *)(rawParams) + 4)), *((const int32_t *)(rawParams)));
#else
    DYNM_SetDebugDrawFlag(*((const int32_t *)((const uint32_t *)(rawParams) + 1)), *((const int32_t *)(rawParams)));
#endif
#endif
}

void Script_mapmSetCamFlags(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        DYNM_SetAllClipCellsReady(((const int32_t *)(rawParams))[1]);
        break;
    case 1:
        SCEN_WriteAccumulatorBoolean(context, DYNM_GetClipCellsReady(((const int32_t *)(rawParams))[1]));
        DYNM_SetClipCellsReady(((const int32_t *)(rawParams))[2], ((const int32_t *)(rawParams))[1]);
        break;
    case 2:
        SCEN_WriteAccumulatorBoolean(context, DYNM_GetOcclusionEnabled(((const int32_t *)(rawParams))[1]));
        DYNM_SetOcclusionEnabled(((const int32_t *)(rawParams))[2], ((const int32_t *)(rawParams))[1]);
        break;
    }
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    SCRIPT_ARGS_DECLARE(arguments, context, rawParams);
    SCRIPT_ARGS_INIT(arguments, context, rawParams);
    switch (SCRIPT_ARGS_WORD(arguments, 0)) {
    case 0:
        DYNM_SetAllClipCellsReady(SCRIPT_ARGS_SIGNED(arguments, 1));
        break;
    case 1:
        DYNM_SetClipCellsReady(SCRIPT_ARGS_SIGNED(arguments, 2), SCRIPT_ARGS_SIGNED(arguments, 1));
        break;
    case 2:
        DYNM_SetOcclusionEnabled(SCRIPT_ARGS_SIGNED(arguments, 2), SCRIPT_ARGS_SIGNED(arguments, 1));
        break;
    }
#endif
}

void Script_skyCtrlLuminance(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        SCEN_WriteAccumulatorBoolean(context, SCRL_GetLuminanceEnabled());
        SCRL_SetLuminanceEnabled(((const uint32_t *)(rawParams))[1]);
        break;
    case 1:
        SCEN_WriteAccumulatorBoolean(context, SCRL_GetLuminanceEnabled());
        SCRL_SetLuminanceChannels(((const uint32_t *)(rawParams))[1], ((const uint32_t *)(rawParams))[2], ((const uint32_t *)(rawParams))[3]);
        break;
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    SCRIPT_ARGS_DECLARE(arguments, context, rawParams);
    SCRIPT_ARGS_INIT(arguments, context, rawParams);
    if (SCRIPT_ARGS_WORD(arguments, 0) == 0)
        SCRL_SetLuminanceEnabled(SCRIPT_ARGS_WORD(arguments, 1));
#endif
}

void Script_PREP_Related(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const int32_t *const args = ((const int32_t *)(rawParams));
    if (args[0] == -1) {
        switch (args[1]) {
        case 1:
            DYNM_PrepareAllMapLighting();
            break;
        case 0:
            DYNM_ClearAllMapPreparation();
            break;
        case -1:
            DYNM_EnsureAllMapPreparationStorage();
            break;
        default:
            DYNM_ClearAllAllocatedMapPreparation();
            break;
        }
    } else {
        switch (args[1]) {
        case 1:
            DYNM_PrepareMapLighting(args[0]);
            break;
        case 0:
            DYNM_ClearMapPreparation(args[0]);
            break;
        case -1:
            DYNM_EnsureMapPreparationStorage(args[0]);
            break;
        default:
            DYNM_ClearAllocatedMapPreparation(args[0]);
            break;
        }
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    int32_t index;
    int32_t operation;
    index = *((const int32_t *)(rawParams));
    operation = ((const int32_t *)(rawParams))[1];
    if (index == -1) {
        switch (operation) {
        case -1:
            PACK_EnsureAllMapPreparationStorage();
            return;
        case 0:
            DYNM_ClearAllMapPreparation();
            return;
        case 1:
            DYNM_PrepareAllMapLighting();
            return;
        default:
            DYNM_ClearAllAllocatedMapPreparation();
            return;
        }
    }
    switch (operation) {
    case -1:
        PACK_EnsureMapPreparationStorage(((int16_t)(index)));
        return;
    case 0:
        DYNM_ClearMapPreparation(index);
        return;
    case 1:
        DYNM_PrepareMapLighting(index);
        return;
    default:
        DYNM_ClearAllocatedMapPreparation(index);
        return;
    }
#endif
}

void Script_FreeTaskData(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    HND_UnregisterMotion(*((void **)(rawParams)));
#else
    HND_UnregisterMotion(((void *)(*((const uint32_t *)(rawParams)))));
#endif
#endif
}

void Script_EVT_ApplyRot(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    OBJE_ApplyPivotedReflection(*((Matrix4x4 **)(rawParams)), *((Vector3i **)((uint8_t *)(rawParams) + 4)));
#else
    OBJE_ApplyPivotedReflection(((Matrix4x4 *)(*((const uint32_t *)(rawParams)))), ((Vector3i *)(*((const uint32_t *)((const uint32_t *)(rawParams) + 1)))));
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void Script_SetEffectParams(ScenarioContext *context, void *rawParams) {
    const uint32_t *value = (const uint32_t *)rawParams + 1;
    switch (*(const uint32_t *)rawParams) {
    case 0:
        EFFE_SetScriptWordParameter0(*value);
        break;
    case 1:
        EFFE_SetScriptWordParameter1(*value);
        break;
    case 2:
        EFFE_SetScriptMaximumIntensity(*(const Vector4 *const *)value);
        break;
    case 3:
        EFFE_SetScriptVectorParameter0(*(const Vector3 *const *)value);
        break;
    case 4:
        EFFE_SetScriptVectorParameter1(*(const Vector3 *const *)value);
        break;
    case 5:
        EFFE_SetScriptScalarParameter0(*(const float *)value);
        break;
    case 6:
        EFFE_SetScriptScalarParameter1(*(const float *)value);
        break;
    case 7:
        EFFE_SetScriptScalarParameter2(*(const float *)value);
        break;
    }
}
#else
void Script_SetEffectParams(ScenarioContext *context, void *rawParams) {
    uint32_t mode;
    uint32_t value;
    mode = *((const uint32_t *)(rawParams));
    value = ((const uint32_t *)(rawParams))[1];
    switch (mode) {
    case 0:
    case 1:
        EFFE_SetScriptWordParameter(mode, value);
        break;
    case 2:
        EFFE_SetScriptVector4Parameter(mode, (const Vector4 *)(value));
        break;
    case 3:
    case 4:
        EFFE_SetScriptVector3Parameter(mode, (const Vector3 *)(value));
        break;
    case 5:
    case 6:
    case 7:
        EFFE_SetScriptScalarParameter(mode, u32AsFloat(value));
        break;
    default:
        break;
    }
}
#endif

void Script_TranslateRotateScale_Wrapper(ScenarioContext *context, void *arguments) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Matrix4x4_Push(nullptr);
    {
        const Vector3 *const *const position = ((const Vector3 *const *)(((const uint32_t *)(arguments)) + 2));
        if (*position)
            TranslateVector(*position);
    }
    {
        const Vector3i *const *const rotation = ((const Vector3i *const *)(((const uint32_t *)(arguments)) + 3));
        if (*rotation) {
            const Vector3i *const angles = *rotation;
            {
                const int32_t *const z = &angles->z;
                if (*z)
                    Matrix4x4_RotateAroundZ_Wrapper(*z);
            }
            {
                const int32_t *const y = &angles->y;
                if (*y)
                    Matrix4x4_RotateAroundY_Wrapper(*y);
            }
            if (angles->x)
                Matrix4x4_RotateAroundX_Wrapper(angles->x);
        }
    }
    {
        const Vector3 *const *const scale = ((const Vector3 *const *)(((const uint32_t *)(arguments)) + 4));
        if (*scale) {
            const Vector3 *const factors = *scale;
            Matrix4x4_Scale(factors->x, factors->y, factors->z);
        }
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    const Vector3 *position;
    const Vector3i *rotation;
    const Vector3 *scale;
    Matrix4x4_Push(nullptr);
    position = ((const Vector3 *)(((const uint32_t *)(arguments))[2]));
    if (position)
        Matrix4x4_preTranslate(position->x, position->y, position->z);
    rotation = ((const Vector3i *)(((const uint32_t *)(arguments))[3]));
    if (rotation) {
        if (rotation->z)
            Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(rotation->z)));
        if (rotation->y)
            Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(rotation->y)));
        if (rotation->x)
            Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(rotation->x)));
    }
    scale = ((const Vector3 *)(((const uint32_t *)(arguments))[4]));
    if (scale)
        Matrix4x4_Scale(scale->x, scale->y, scale->z);
#endif

    DrawBuiltInModel_int32_t_float(*((const int32_t *)(arguments)), ((const float *)(arguments))[1]);
    Matrix4x4_Pop(1);
}

void Script_SetLampState(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Character *character;
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[1]);
    if (!*((const uint32_t *)(rawParams)))
        LAMP_SetEnabled(character, ((const int32_t *)(rawParams))[2]);
    else if (*((const uint32_t *)(rawParams)) == 1)
        LAMP_SetIntensity(character, ((const int32_t *)(rawParams))[2]);
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    LAMP_SetEnabled(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams))), ((const int32_t *)(rawParams))[1]);
#endif
}

void Script_ReallocateUNFO(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    ReallocateUNFO(*((int32_t *)(rawParams)));
#else
    ReallocateUNFO(*((const int32_t *)(rawParams)));
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void Script_RequestFightAnimation(ScenarioContext *context, void *rawParams) {
    Character *character;
    MotionInformationWork *motion;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(0)));
    if (character) {
#if MATCHING
        *(&motion) = MOTN_getMOTM(character);
#else
        motion = MOTN_getMOTM(character);
#endif
        if (!motion)
            SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        else
            SCEN_WriteAccumulatorWord(context, ((uint32_t)(MOTN_TryPlaySecondaryMotion(motion, ((uint16_t)(((const uint32_t *)(rawParams))[1])),
                ((int16_t)(((const uint32_t *)(rawParams))[3])), ((const float *)(rawParams))[2], ((const int32_t *)(rawParams))[4]))));
    }
}
#else
void Script_RequestFightAnimation(ScenarioContext *context, void *rawParams) {
    MotionInformationWork *motion;
    Character *character;
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(0)));
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    if (!character)
        return;
    {
MotionInformationPrefix *const motion = MOTN_getMOTM(character);
    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(MOTN_TryPlaySecondaryMotion(
        motion, ((uint16_t)(((const uint32_t *)(rawParams))[1])), ((int16_t)(((const uint32_t *)(rawParams))[3])), ((const float *)(rawParams))[2], ((const int32_t *)(rawParams))[4]))));

}
}
#endif

void Script_srchSetDistanceTarget(ScenarioContext *context, void *rawParams) {
    g_searchTargetDistance = *((const float *)(rawParams));
}

void Script_ReadMOTNPositionAtFrame(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
    Vector3 *output;
#if SHENMUE_IS_S1
    MotionInformationWork *motion;
#else
    MotionInformationPrefix *motion;
#endif
#if SHENMUE_IS_S1
    const uint32_t *args = (const uint32_t *)rawParams;
    Vector3 **slot;
    character = SCEN_FindCharacterByFunctionId(context, *args);
    slot = (Vector3 *const *)(args + 3);
    (*slot)->x = 0.0f;
    (*slot)->y = 0.0f;
    (*slot)->z = 0.0f;
    if (character) {
#if MATCHING
        *(&motion) = MOTN_getMOTM(character);
#else
        motion = MOTN_getMOTM(character);
#endif
        if (!motion)
            SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        else
            MOTN_ReadRootPositionAtFrame_Vector3Ptr(((uint16_t)(args[1])), motion->basePoseTemplateIndex, ((const float *)(args))[2], *slot);
    }
#else
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    output = ((Vector3 *)(((const uint32_t *)(rawParams))[3]));
    output->x = 0.0f;
    output->y = 0.0f;
    output->z = 0.0f;
    if (!character)
        return;
    motion = MOTN_getMOTM(character);
    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    MOTN_ReadRootPositionAtFrame_Vector3Ptr(((uint16_t)(((const uint32_t *)(rawParams))[1])), motion->basePoseTemplateIndex, ((const float *)(rawParams))[2], output);
#endif
#endif
}

void Script_ryoControl(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const uint32_t *params = (const uint32_t *)rawParams + 1;
    Character *character;
    switch (*(const uint32_t *)rawParams) {
    case 0:
        ryoBlockControl();
        break;
    case 1:
        ryoReleaseControlBlock();
        break;
    case 2:
        SCEN_WriteAccumulatorBoolean(context, ShouldRun());
        break;
    case 3:
        ryoSetScriptControlState(0);
        break;
    case 4:
        ryoSetScriptControlState(1);
        break;
    case 5:
        navDisableRegionFilterBypass();
        break;
    case 6:
        navEnableRegionFilterBypass();
        break;
    case 7:
        ryoRequestNewMode(params[0]);
        break;
    case 8:
        SCEN_WriteAccumulatorBoolean(context, !navIsSpecialControlActive());
        break;
    case 9:
        ryoSetContextActionsEnabled(params[0]);
        break;
    case 10:
        SCEN_WriteAccumulatorBoolean(context, CPCT_IsRunRequested());
        break;
    case 11:
        SCEN_WriteAccumulatorBoolean(context, navIsMovementBlendActive());
        break;
    case 12:
        if (params[0] == 1)
            CAME_RestorePlayerFollow();
        break;
    case 13:
        ryoSetCrouchInputEnabled(params[0]);
        break;
    case 14:
        character = SCEN_FindCharacterByFunctionId(context, params[0]);
        if (character)
            CPCT_SetFootPlantingEnabled(character, ((const uint32_t *)rawParams)[2]);
        break;
    case 15:
        SCEN_WriteAccumulatorWord(context, cpctIsTatehizaStateActive());
        break;
    case 16:
        character = SCEN_FindCharacterByFunctionId(context, params[0]);
        if (character)
            navUpdateRyoNavYaw(character);
        break;
    case 17:
        SCEN_WriteAccumulatorBoolean(context, navSetSleepArea(params[0]));
        break;
    case 18:
        navMoveToHome();
        break;
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    SCRIPT_ARGS_DECLARE(arguments, context, rawParams);
    SCRIPT_ARGS_INIT(arguments, context, rawParams);
    switch (SCRIPT_ARGS_WORD(arguments, 0)) {
    case 0:
        ryoBlockControl();
        return;
    case 1:
        ryoReleaseControlBlock();
        return;
    case 2:
        SCRIPT_ARGS_RESULT(arguments, ShouldRun() ? ((uint32_t)(0xffffffffU)) : ((uint32_t)(0)));
        return;
    case 3:
        ryoSetScriptControlState(0);
        return;
    case 4:
        ryoSetScriptControlState(1);
        return;
    case 5:
        navDisableRegionFilterBypass();
        return;
    case 6:
        navEnableRegionFilterBypass();
        return;
    case 7:
        navRequestSpecialControl(SCRIPT_ARGS_WORD(arguments, 1));
        return;
    case 8:
        SCRIPT_ARGS_RESULT(arguments, navIsSpecialControlActive() ? ((uint32_t)(0)) : ((uint32_t)(0xffffffffU)));
        return;
    case 9:
        ryoSetContextActionsEnabled(SCRIPT_ARGS_SIGNED(arguments, 1));
        return;
    case 10:
        SCRIPT_ARGS_RESULT(arguments, CPCT_IsRunRequested() ? ((uint32_t)(0xffffffffU)) : ((uint32_t)(0)));
        return;
    case 11:
        SCRIPT_ARGS_RESULT(arguments, navIsMovementBlendActive() ? ((uint32_t)(0xffffffffU)) : ((uint32_t)(0)));
        return;
    case 12:
        if (SCRIPT_ARGS_WORD(arguments, 1) == 0 || SCRIPT_ARGS_WORD(arguments, 1) == 1)
            g_cameraOverrideFlipDirectionActive = ((int32_t)(SCRIPT_ARGS_WORD(arguments, 1)));
        return;
    case 13:
        ryoSetCrouchInputEnabled(SCRIPT_ARGS_SIGNED(arguments, 1));
        return;
    case 14: {
        Character *const character = SCEN_FindCharacterByFunctionId(context, SCRIPT_ARGS_WORD(arguments, 1));
        if (character)
            CPCT_SetFootPlantingEnabled(character, SCRIPT_ARGS_SIGNED(arguments, 2));
        return;
    }
    case 15:
        SCRIPT_ARGS_RESULT(arguments, cpctIsTatehizaStateActive());
        return;
    case 16: {
        Character *const character = SCEN_FindCharacterByFunctionId(context, SCRIPT_ARGS_WORD(arguments, 1));
        if (character)
            navUpdateRyoNavYaw(character);
        return;
    }
    default:
        return;
    }
#endif
}

void Script_cpctFlagUtil(ScenarioContext *context, void *rawParams) 
#if SHENMUE_IS_S1
{
    if (*(int *)rawParams == 2) {
        CPCT_SetWalkVolumeFlag(0);
        CPCT_SetRunVolumeFlag(1);
        return;
    }
    CPCT_SetWalkVolumeFlag(*(int *)rawParams);
    CPCT_SetRunVolumeFlag(0);
}
#else
{
    int32_t mode;
    mode = *((const int32_t *)(rawParams));
    CPCT_SetWalkVolumeFlag(mode == 2 ? 0 : mode);
    CPCT_SetRunVolumeFlag(mode == 2 ? 1 : 0);
}
#endif

void Script_CPCTRelated(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    Character *const character = SCEN_FindCharacterByFunctionId(context, params[0]);
    CPCT_SetMotionMetadataAnimation(character, ((const int32_t *)(params))[1], params[2]);
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    Character *character;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    CPCT_SetMotionMetadataAnimation(character, ((const int32_t *)(rawParams))[1], ((const uint32_t *)(rawParams))[2]);
#endif
}

void Script_CPCT_related_0(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    uint32_t result;
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    result = 0;
    switch (*((const uint32_t *)(rawParams))) {
    case 1:
        cpctEnableOperand();
        break;
    case 2:
        CPCT_SetLastOperand(((const uint32_t *)(rawParams))[1]);
        break;
    case 3:
        result = ((uint32_t)(SCEN_IsExplicitlyRequested(((const uint32_t *)(rawParams))[1])));
        break;
    default:
        cpctDisableOperand();
        break;
    }
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(result)));
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    if (*((const uint32_t *)(rawParams)))
        cpctEnableOperand();
    else
        cpctDisableOperand();
#endif
}

void Script_SpriteUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        SCRL_ReadSprite(((const char *)(((const uint32_t *)(rawParams))[1])), ((const char *)(((const uint32_t *)(rawParams))[2])));
        break;
    case 1:
        SCRL_ReadSpriteSlot(((const char *)(((const uint32_t *)(rawParams))[1])), ((const char *)(((const uint32_t *)(rawParams))[2])), ((const int32_t *)(rawParams))[3]);
        break;
    case 2:
        LoadSCRL1(((const int32_t *)(rawParams))[1], ((const int32_t *)(rawParams))[2]);
        break;
    case 3:
        ControlSkyTextureFlags(((const int32_t *)(rawParams))[2], ((const int32_t *)(rawParams))[3], ((const int32_t *)(rawParams))[1]);
        break;
#if SHENMUE_IS_S1
    case 4:
        SCRL_SetVerticalOffset(((int16_t)(((const uint32_t *)(rawParams))[1])));
        break;
    case 5:
        SCRL_SetHorizontalOffset(((int16_t)(((const uint32_t *)(rawParams))[1])));
        break;
#else
    case 4:
        SCRL_SetVerticalOffset(((const int32_t *)(rawParams))[1]);
        break;
    case 5:
        SCRL_SetHorizontalOffset(((const int32_t *)(rawParams))[1]);
        break;
#endif
    }
#endif
}

void Script_SetScrollU(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    SCRL_SetScreenTint(*((const uint32_t *)(rawParams)), *((const uint32_t *)((const uint8_t *)(rawParams) + 4)));
#endif
}

void Script_executeAicaCommand(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_S1
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    SOND_ExecuteAICACommand(params[0], params[1], ((const int32_t *)(params))[2]);
#else
    if (!rawParams)
        return;
    shenExecuteAICACommand(*((const uint32_t *)(rawParams)), ((const uint32_t *)(rawParams))[1], ((const int32_t *)(rawParams))[2]);
#endif
}

void Script_Ambient1SoundUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    uint32_t channel;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    channel = ((const uint32_t *)(rawParams))[1];
    switch (*((const uint32_t *)(rawParams))) {
        int32_t current;
    case 0:
        ExecuteAicaCommand(1, 0x9a0, 25);
        shenExecuteAICACommand(channel, 0, 0);
        SOND_ResetAmbientChannels();
        break;
    case 1:
        ExecuteAicaCommand(1, 0x9a0, 50);
        shenExecuteAICACommand(channel, 0, 0);
        SOND_ResetCewpChannels();
        break;
    case 2:
        if (channel < 17)
            SOND_SetAmbientChannel(1, ((int32_t)(channel)));
        else
            for (current = 16; current; --current)
                SOND_SetAmbientChannel(1, current);
        break;
    case 3:
        SOND_SetAmbientChannel(0, ((int32_t)(channel)));
        break;
    }
#else
    shenExecuteAICACommand(((const uint32_t *)(rawParams))[1], 0, 0);
    SOND_ResetAmbientChannels();
#endif
#endif
}

void Script_ambSoundUtils(ScenarioContext *context, void *rawParams) {
#if !SHENMUE_IS_S1
    if (!rawParams)
        return;
#endif
    ConfigureAmbientSound(*((const int32_t *)(rawParams)), ((const int32_t *)(rawParams))[1], ((const void *)(((const uint32_t *)(rawParams))[2])), ((const float *)(rawParams))[3], ((const float *)(rawParams))[4],
        ((const float *)(rawParams))[5], ((const uint32_t *)(rawParams))[6], ((const void *)(((const uint32_t *)(rawParams))[7])));
}

void Script_Execute3DSoundCommand_Wrapper(ScenarioContext *context, void *rawParams) {
    Execute3DSoundCommand(
        *((const uint32_t *)(rawParams)), ((const uint32_t *)(rawParams))[1], ((const Vector3 *)(((const uint32_t *)(rawParams))[2])), ((const float *)(rawParams))[3], ((const float *)(rawParams))[4], ((const uint32_t *)(rawParams))[5]);
}

void Script_ShowUIMessageFromID(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(CVWK_OpenVoiceWithFlags(*((const char **)(rawParams)), 0))));
#else
    CVWKRuntimeSlot *slot;
    slot = ProcessSubtitleFile(((const char *)(*((const uint32_t *)(rawParams)))), 0, 0, nullptr);
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(((uintptr_t)(slot)))));
#endif
}

void Script_StartOrFreeSEQ(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    shenForceClearCurrentSubtitles(((CVWKRuntimeSlot *)(*((const uint32_t *)(rawParams)))));
#endif
}

void Script_SetSequenceAudioVolume(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const uint32_t *const args = ((const uint32_t *)(rawParams));
    if (((uint8_t)(GetVoicePlaybackEnabled()))) {
        const int32_t *const value = ((const int32_t *)(args + 2));
        CVWKRuntimeSlot *const *const slot = ((CVWKRuntimeSlot *const *)(args + 1));
        switch (args[0]) {
        case 0:
            CVWK_SetVolume(*slot, *value);
            break;
        case 1:
            CVWK_SetPan(*slot, *value);
            break;
        }
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    if (*((const uint32_t *)(rawParams)) == 0)
        CVWK_SetVolume(((CVWKRuntimeSlot *)(((const uint32_t *)(rawParams))[1])), ((const int32_t *)(rawParams))[2]);
    else if (*((const uint32_t *)(rawParams)) == 1)
        CVWK_SetPan(((CVWKRuntimeSlot *)(((const uint32_t *)(rawParams))[1])), ((const int32_t *)(rawParams))[2]);
#endif
}

void Script_LoadSND_Wrapper(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    SND_LoadSND(g_sceneId, ((const char *const *)(rawParams)));
#endif
}

void Script_LoadSND(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        SetAudioScene(g_sceneId, ((const uint32_t *)(rawParams))[1], ((const char *)(((const uint32_t *)(rawParams))[2])));
        break;
    case 1:
        SOND_RequestBankLoad(((const int32_t *)(rawParams))[1], ((const char *)(((const uint32_t *)(rawParams))[2])), ((const uint32_t *)(rawParams))[3]);
        break;
    case 2:
        SCEN_WriteAccumulatorBoolean(context, SOND_IsBankLoadPending());
        break;
    case 3:
        SOND_SelectSceneDirectory();
        break;
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    SCRIPT_ARGS_DECLARE(arguments, nullptr, rawParams);
    SCRIPT_ARGS_INIT(arguments, nullptr, rawParams);
    switch (SCRIPT_ARGS_WORD(arguments, 0)) {
    case 0:
        SetAudioScene(g_sceneId, SCRIPT_ARGS_WORD(arguments, 1), SCRIPT_ARGS_POINTER(const char, arguments, 2));
        break;
    case 1:
        SOND_RequestBankLoad(SCRIPT_ARGS_SIGNED(arguments, 1), SCRIPT_ARGS_POINTER(const char, arguments, 2), SCRIPT_ARGS_WORD(arguments, 3));
        break;
    case 2: {
        SCRIPT_ARGS_DECLARE(resultArguments, context, rawParams);
        SCRIPT_ARGS_INIT(resultArguments, context, rawParams);
        SCRIPT_ARGS_RESULT(resultArguments, SOND_IsBankLoadPending() ? ((uint32_t)(0xffffffffU)) : ((uint32_t)(0)));
        break;
    }
    case 3:
        SOND_SelectSceneDirectory();
        break;
    }
#endif
}

void Script_shenGetStats(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SCEN_WriteAccumulatorWord(context, GetPlayerSimpleStat(*((uint32_t *)(rawParams))));
#else
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(GetPlayerSimpleStat(*((const uint32_t *)(rawParams))))));
#endif
}

void Script_SetStats(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SetPlayerSimpleStat(*((const uint32_t *)(rawParams)), *((const uint32_t *)((const uint8_t *)(rawParams) + 4)));
#else
    SetPlayerSimpleStat(*((const uint32_t *)(rawParams)), *((const uint32_t *)((const uint32_t *)(rawParams) + 1)));
#endif
}

void Script_GetHighScoreValue(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    SCEN_WriteAccumulatorWord(context, SAVE_GetArcadeHighScore(*((uint32_t *)(rawParams))));
#else
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(SAVE_GetArcadeHighScore(*((const uint32_t *)(rawParams))))));
#endif
#endif
}

void Script_SetHighScoreValue(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    SAVE_SetArcadeHighScore(*((const uint32_t *)(rawParams)), *((const uint32_t *)((const uint8_t *)(rawParams) + 4)));
#else
    SAVE_SetArcadeHighScore(*((const uint32_t *)(rawParams)), *((const uint32_t *)((const uint32_t *)(rawParams) + 1)));
#endif
#endif
}

void Script_ctrlProcessReqScene(ScenarioContext *context, void *param) {
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
    S1Save_RestoreTrialState();
#endif

    LoadGameModule(Map, g_sceneId, g_areaId, g_entryPoint);
}

void Script_SetMapFlags(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    MAPCTRL_SetRuntimeFlag(*((const int32_t *)(rawParams)), *((const int32_t *)((const uint8_t *)(rawParams) + 4)));
#endif
}

void Script_SetCurrentScrollEnabled(ScenarioContext *context, void *rawParams) {
    g_bSkyEnabled = ((int32_t)(*((const uint32_t *)(rawParams))));
}

void Script_SetDateAndTime_Wrapper(ScenarioContext *context, void *params) {
    SetDateAndTime(*((const int32_t *)(params)), ((const int32_t *)(params))[1], ((const int32_t *)(params))[2], ((const int32_t *)(params))[3],
        ((const uint32_t *)(params))[4]);
}

void Script_GetDateTimeUpdateHistory(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    TIME_WriteUpdateHistory(*((uint8_t **)(rawParams)));
#else
    TIME_WriteUpdateHistory(((uint8_t *)(*((const uint32_t *)(rawParams)))));
#endif
}

void Script_dynamicStuff(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    int32_t count;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
    const char *modelName;
    Mt5Object *model;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    modelName = ((const char *)(((const uint32_t *)(rawParams))[1]));
    count = ((const int32_t *)(rawParams))[2];
    if (!modelName) {
        IMGM_Release(character);
        MHND_Disable(character);
    } else {
        const int32_t previousTemplate = IMGM_GetBasePoseId(character);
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
#if SHENMUE_IS_S1
    model = *((Mt5Object **)(((uintptr_t)(character)) + offsetof(Character, model)));
    if (model)
        hmdlNormalizeNodeCommandHeaders(model);
#else
    model = *((Mt5Object **)(((uintptr_t)(character)) + offsetof(Character, attachmentControl)));
    if (model)
        hmdlNormalizeNodeCommandHeaders(model);
#endif
#endif
}

void Script_ProcessSubtitleText(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_S1
    SCNT_ShowSubtitleText(SCEN_GetContextTask(context), 0, ((const char *)(*((const uint32_t *)(rawParams)))), 2);
#else
    SCNT_ShowSubtitleText(context && context->task ? context->task->task : nullptr, 0, ((const char *)(*((const uint32_t *)(rawParams)))), 2);
#endif
}

void Script_GetTaskData_0(ScenarioContext *context, void *param) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Task *const scenario = SCEN_GetContextTask(context);
    if (SCNT_SubtitlePageIsActive(scenario)) {
        SCNT_AdvanceSubtitlePage(scenario);
        SCEN_WriteAccumulatorBoolean(context, 1);
    } else {
        SCNT_DisableSubtitles(scenario);
        SCEN_WriteAccumulatorBoolean(context, 0);
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    Task *const scenario = context->task->task;
    if (SCNT_SubtitlePageIsActive(scenario)) {
        SCNT_AdvanceSubtitlePage(scenario);
        context->stack->accumulator = 0xffffffffU;
    } else {
        SCNT_DisableSubtitles(scenario);
        context->stack->accumulator = 0;
    }
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void Script_ScenDataUtil(ScenarioContext *context, void *rawParams) {
    uint32_t command = ((const uint32_t *)rawParams)[1];
    uint8_t *data = (uint8_t *)((const uint32_t *)rawParams)[0];
    const uint32_t *value = (const uint32_t *)rawParams + 3;
    const int32_t index = ((const int32_t *)rawParams)[2];
    uint16_t *halfword = (uint16_t *)data + index;
    uint32_t *word = (uint32_t *)data + index;
    uint8_t *byte = data + index;
    switch (command) {
    case 1:
        SCEN_WriteAccumulatorWord(context, *byte);
        break;
    case 2:
        SCEN_WriteAccumulatorWord(context, *halfword);
        break;
    case 4:
        SCEN_WriteAccumulatorWord(context, *word);
        break;
    case 5:
        SCEN_WriteAccumulatorFloat(context, *(const float *)word);
        break;
    case 8:
        SCEN_WriteAccumulatorWord(context, (uint32_t)SCEN_GetActiveInfoAddress(context, *(const int32_t *)word));
        break;
    case 11:
        *byte = (uint8_t)*value;
        break;
    case 12:
        *halfword = (uint16_t)*value;
        break;
    case 14:
        *word = *value;
        break;
    case 15:
        *(float *)word = *(const float *)value;
        break;
    case 18:
        *word = *value;
        break;
    }
}
#else
void Script_ScenDataUtil(ScenarioContext *context, void *rawParams) {
    SHEN_BYTE *data;
    ptrdiff_t index;
    uint32_t value;
    data = ((SHEN_BYTE *)(*((const uint32_t *)(rawParams))));
    if (!data)
        return;

    index = ((int32_t)(((const uint32_t *)(rawParams))[2]));
    value = ((const uint32_t *)(rawParams))[3];
    switch (((const uint32_t *)(rawParams))[1]) {
    case 1:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(((uint8_t)(data[index])))));
        break;
    case 2:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(((uint16_t *)(data))[index])));
        break;
    case 4:
    case 5:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(((uint32_t *)(data))[index])));
        break;
    case 8: {
        const int32_t offset = ((int32_t *)(data))[index];
        const SHEN_BYTE *const pointer = ((const SHEN_BYTE *)(context->task->activeInfo)) + offset;
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(((uintptr_t)(pointer)))));
        break;
    }
    case 11:
        data[index] = ((SHEN_BYTE)(value));
        break;
    case 12:
        ((uint16_t *)(data))[index] = ((uint16_t)(value));
        break;
    case 14:
    case 15:
    case 18:
        ((uint32_t *)(data))[index] = value;
        break;
    default:
        break;
    }
}
#endif

void Script_shenGetTaskBase(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    rawParams = (void *)FindDiscFileLocation(*((const char *const *)(rawParams)), *((const char *const *)((const uint32_t *)(rawParams) + 1)));
    SCEN_WriteAccumulatorWord(context, (uint32_t)rawParams);
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(FindDiscFileLocation(((const char *const *)(rawParams))[0], ((const char *const *)(rawParams))[1]))));
#endif
}

void Script_GetHighestIntersectionAtLocalPoint(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    SCEN_WriteAccumulatorFloat(context, MapProbe_UpdateIntersectionStateAtPoint(((Vector3 *)(*((const uint32_t *)(rawParams))))));
#endif
}

void Script_ASEQGlobalFloat(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    if (*((float *)(rawParams)) == 0.0f)
        SCEN_ResetAnimatedSequencePlayDistance();
    else
        SCEN_SetAnimatedSequencePlayDistance(*((float *)(rawParams)));
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    float value;
    value = *((const float *)(rawParams));
    if (value != 0.0f)
        SCEN_SetAnimatedSequencePlayDistance(value);
    else
        SCEN_ResetAnimatedSequencePlayDistance();
#endif
}

void Script_GetEngineInfo(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    uint32_t value;
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        value = g_vblankCounter;
        break;
    case 1:
        value = g_frameCounter;
        break;
    case 2:
        value = g_frameRateVblankInterval;
        break;
    case 3:
        value = Shenmue_nPauseState;
        break;
    case 4:
        value = g_frameDebugTextEnabled;
        break;
    case 5:
        value = g_sceneId;
        break;
    case 6:
        value = g_areaId;
        break;
    case 7:
        value = g_entryPoint;
        break;
    }
    SCEN_WriteAccumulatorWord(context, value);
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(g_vblankCounter)));
        break;
    case 1:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(g_frameCounter)));
        break;
    case 2:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(g_frameRateVblankInterval)));
        break;
    case 3:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(Shenmue_nPauseState)));
        break;
    case 4:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(g_frameDebugTextEnabled)));
        break;
    case 5:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(g_sceneId)));
        break;
    case 6:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(g_areaId)));
        break;
    case 7:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(g_entryPoint)));
        break;
    }
#endif
}

void Script_shenClearFreeState(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    if (*((const uint32_t *)(rawParams)))
        PAUS_ClearFreeState();
    else
        PAUS_SetFreeState();
#endif
}

void Script_walk3D(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    uint32_t command;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    const uint32_t *const parameters = ((const uint32_t *)(rawParams));
    command = parameters[0];
    if (command >= kWalk3DScriptCommandBase && command < kWalk3DScriptCommandBase + 7U)
        kWalk3DScriptHandlers[parameters[0] - kWalk3DScriptCommandBase](context, parameters + 1);
#endif
}

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const SHEN_ARRAY(Vector2, 4, kPathConstraintCurves) = {
    SHEN_ARRAY_BEGIN{1.551724f, -0.073883995f}, {1.1315789f, -0.029767f}, {0.56666696f, 0.008993999f}, {0.066667f, 0.030021999f} SHEN_ARRAY_END};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const SHEN_ARRAY(Vector3, 4, kPathConstraintSpheres) = {SHEN_ARRAY_BEGIN{0.012999999f, 0.0f, 0.009199999f}, {0.012999999f, 0.0f, -0.009199999f},
    {0.012999999f, 0.009199999f, 0.0f}, {0.012999999f, -0.009199999f, 0.0f} SHEN_ARRAY_END};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const Walk3DScriptHandler kWalk3DScriptHandlers[] = {
    W3DW_ScriptSetupPath, W3DW_ScriptActivate, W3DW_ScriptGetState, W3DW_ScriptEditPathPoint, W3DW_ScriptDisable, W3DW_ScriptEnable, W3DW_ScriptResetSegment};
#endif
