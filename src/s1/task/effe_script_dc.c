#include "shenmue_dc.h"
#define ENUM_VALUE(type, name) name
#include "s1/task/scen/scen_dc.h"
#include "platform/dc/particles_dc.h"
#include "s1/task/effe_emitters_dc.h"
#include "s1/task/effe_particle_test_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/tmex_dc.h"
#include "s1/task/scen/vm_dc.h"
#include "s1/task/qte_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/scen/transitions_dc.h"
#endif
#if SHENMUE_IS_DEMO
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
#include "platform/dc/ninja_dc.h"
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
#include "s1/navigation_dc.h"
#include <string.h>
#include "s1/subtitles_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/face_cache_dc.h"
#include <stdio.h>
#include "s1/task/conv_dc.h"
#include "platform/dc/sdk_dc.h"
#endif
#if SHENMUE_IS_S1
#include "s1/reference_board_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/came_dc.h"
#include "s1/motion_dc.h"
#include "s1/lighting_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include "s1/task/scen/arguments_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/face_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/motion_model_dc.h"
#include "s1/chrd_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/task/char_image_dc.h"
#include <stdio.h>
#include <string.h>
#include "s1/task/char_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/effe_parameters_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/mobj_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/player_stats_dc.h"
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
#include "s1/osage_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/inventory_retail_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/walk3d_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/task/char_map_events_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/kdan_dc.h"
#include "common/matrix_stack_dc.h"
#include "s1/navigation_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/ewzo_dc.h"
#endif

void Script_EffectUtils(ScenarioContext *context, void *rawParameters) {
    uint32_t *p = ((uint32_t *)(rawParameters));
    switch (p[0]) {
    case 0:
        SCEN_WriteAccumulatorWord(context, EFFE_CreateParticleInstance(
            ((const Vector3 *)(p[1])), ((const Vector3 *)(p[2])), ((int32_t)(p[3])), *((const float *)(&p[4])), p[5], ((int32_t)(p[6]))));
        break;
    case 1:
        EFFE_StartInstance(0, ((int32_t)(p[1])));
        break;
    case 2:
        EFFE_StopInstance(0, ((int32_t)(p[1])));
        break;
    case 3:
        EFFE_ReleaseInstance(0, ((int32_t)(p[1])));
        break;
    case 4:
        SCEN_WriteAccumulatorWord(context, EFFE_GetInstanceActive(0, ((int32_t)(p[1]))));
        break;
    case 5:
        EFFE_SetInstancePositionRange(0, ((int32_t)(p[1])), ((const Vector3 *)(p[2])), ((const Vector3 *)(p[3])));
        break;
    case 6:
        EFFE_SetInstanceVelocityRange(0, ((int32_t)(p[1])), ((const Vector3 *)(p[2])), ((const Vector3 *)(p[3])));
        break;
    case 7:
        EFFE_SetInstanceSpawnProbability(0, ((int32_t)(p[1])), *((const float *)(&p[2])));
        break;
    case 8:
        EFFE_SetInstanceDimensions(0, ((int32_t)(p[1])), *((const float *)(&p[2])), *((const float *)(&p[3])));
        break;
    case 9:
        EFFE_SetInstanceColour(0, ((int32_t)(p[1])), 0, p[2], p[3], p[4]);
        break;
    case 10:
        EFFE_SetInstanceParticleScale(0, ((int32_t)(p[1])), *((const float *)(&p[2])));
        break;
    case 11:
        EFFE_SetInstanceDecayStep(((int32_t)(p[1])), ((int32_t)(p[2])));
        break;
    case 12:
        EFFE_SetInstanceDecayScale(((int32_t)(p[1])), ((int32_t)(p[2])));
        break;
    case 13:
        EFFE_SetInstanceIntensity(((int32_t)(p[1])), ((int32_t)(p[2])));
        break;
    case 14:
        EFFE_SetInstanceRadialParameters(((int32_t)(p[1])), *((const float *)(&p[2])), *((const float *)(&p[3])));
        break;
    case 15:
        EFFE_SetInstanceFadeParameters(((int32_t)(p[1])), *((const float *)(&p[2])), *((const float *)(&p[3])));
        break;
    case 16:
        EFFE_SetInstanceFftPhaseScale(((int32_t)(p[1])), *((const float *)(&p[2])));
        break;
    case 17:
        EFFE_SetInstanceFftFalloff(((int32_t)(p[1])), *((const float *)(&p[2])), *((const float *)(&p[3])));
        break;
    case 50:
        EFFE_TranslateInstanceParticles(0, ((int32_t)(p[1])), ((const Vector3 *)(p[2])));
        break;
#if SHENMUE_IS_S1
    case 100:
#if MATCHING
        SCEN_WriteAccumulatorWord(context, ((int32_t (*)(int32_t, int32_t, int32_t))EFFE_InitializeParticleTest)(((int32_t)(p[1])), ((int32_t)(p[2])), ((int32_t)(p[3]))));
#else
        SCEN_WriteAccumulatorWord(context, EFFE_InitializeParticleTest(((int32_t)(p[1])), ((int32_t)(p[2]))));
#endif
        break;
    case 101:
#if MATCHING
        ((void (*)(int32_t))EFFE_StartParticleTests)(((int32_t)(p[1])));
#else
        EFFE_StartParticleTests();
#endif
        break;
    case 102:
#if MATCHING
        ((void (*)(int32_t))EFFE_StopParticleTests)(((int32_t)(p[1])));
#else
        EFFE_StopParticleTests();
#endif
        break;
    case 103:
#if MATCHING
        ((void (*)(int32_t))EFFE_ReleaseParticleTests)(((int32_t)(p[1])));
#else
        EFFE_ReleaseParticleTests();
#endif
        break;
    case 105:
#if MATCHING
        ((void (*)(int32_t, const Vector3 *))EFFE_SetParticleTestPosition)(((int32_t)(p[1])), ((const Vector3 *)(p[2])));
#else
        EFFE_SetParticleTestPosition(((const Vector3 *)(p[1])));
#endif
        break;
    case 106:
#if MATCHING
        ((void (*)(int32_t, int32_t, int32_t, int32_t))EFFE_SetParticleTestRotation)(((int32_t)(p[1])), p[2], p[3], p[4]);
#else
        EFFE_SetParticleTestRotation(((int32_t)(p[1])), p[2], p[3]);
#endif
        break;
    case 107:
#if MATCHING
        ((void (*)(int32_t, float))EFFE_SetParticleTestProbability)(((int32_t)(p[1])), *((const float *)(&p[2])));
#else
        EFFE_SetParticleTestProbability(*((const float *)(&p[2])));
#endif
        break;
    case 108:
#if MATCHING
        ((void (*)(int32_t, float, float))EFFE_SetParticleTestDimensions)(((int32_t)(p[1])), *((const float *)(&p[2])), *((const float *)(&p[3])));
#else
        EFFE_SetParticleTestDimensions(*((const float *)(&p[2])), *((const float *)(&p[3])));
#endif
        break;
    case 109:
        EFFE_SetParticleTestColour(((int32_t)(p[1])), ((int32_t)(p[2])), ((int32_t)(p[3])), ((int32_t)(p[4])), ((int32_t)(p[5])));
        break;
    case 110:
#if MATCHING
        ((void (*)(int32_t, float, float))EFFE_SetParticleTestFade)(((int32_t)(p[1])), *((const float *)(&p[2])), *((const float *)(&p[3])));
#else
        EFFE_SetParticleTestFade(*((const float *)(&p[2])), *((const float *)(&p[3])));
#endif
        break;
    case 111:
#if MATCHING
        ((void (*)(int32_t, float, float))EFFE_SetParticleTestSpread)(((int32_t)(p[1])), *((const float *)(&p[2])), *((const float *)(&p[3])));
#else
        EFFE_SetParticleTestSpread(*((const float *)(&p[2])), *((const float *)(&p[3])));
#endif
        break;
    case 112:
        EFFE_SetParticleTestSourcePosition(((int32_t)(p[1])), ((int32_t)(p[2])), ((const Vector3 *)(p[3])));
        break;
    case 113:
        EFFE_SetParticleTestVelocity(((int32_t)(p[1])), ((int32_t)(p[2])), ((const Vector3 *)(p[3])));
        break;
#else
    case 100:
        SCEN_WriteAccumulatorWord(context, EFFE_InitializeParticleTest());
        break;
    case 101:
        EFFE_SetParticleTestPosition(((int32_t)(p[1])), ((const Vector3 *)(p[2])));
        break;
    case 102:
        EFFE_SetParticleTestRotation(((int32_t)(p[1])), p[2], p[3], p[4]);
        break;
#endif
    }
}

void Script_SetEFPT(ScenarioContext *context, void *rawParameters) {
    const uint32_t *const p = ((const uint32_t *)(rawParameters));
    uint32_t instance;
    switch (p[0]) {
    case 0:
        instance = EFFE_CreateEfptInstance(((const Vector3 *)(p[1])), ((const Vector3 *)(p[2])), ((int32_t)(p[3])), *((const float *)(&p[4])), p[5], 0.0f,
            ((const char *)(p[6])), ((const char *)(p[7])));
        goto created;
    case 1:
        EFFE_StartInstance(1, ((int32_t)(p[1])));
        break;
    case 2:
        EFFE_StopInstance(1, ((int32_t)(p[1])));
        break;
    case 3:
        EFFE_ReleaseInstance(1, ((int32_t)(p[1])));
        break;
    case 4:
        SCEN_WriteAccumulatorWord(context, EFFE_GetInstanceActive(1, ((int32_t)(p[1]))));
        break;
    case 5:
        EFFE_SetInstancePositionRange(1, ((int32_t)(p[1])), ((const Vector3 *)(p[2])), ((const Vector3 *)(p[3])));
        break;
    case 6:
        EFFE_SetInstanceVelocityRange(1, ((int32_t)(p[1])), ((const Vector3 *)(p[2])), ((const Vector3 *)(p[3])));
        break;
    case 7:
        EFFE_SetInstanceSpawnProbability(1, ((int32_t)(p[1])), *((const float *)(&p[2])));
        break;
    case 8:
        EFFE_SetInstanceSize(1, ((int32_t)(p[1])), *((const float *)(&p[2])));
        break;
    case 9:
        EFFE_SetInstanceParticleScale(1, ((int32_t)(p[1])), *((const float *)(&p[2])));
        break;
    case 10:
        instance = EFFE_CreateEfptInstance(((const Vector3 *)(p[1])), ((const Vector3 *)(p[2])), ((int32_t)(p[3])), *((const float *)(&p[4])), p[5],
            *((const float *)(&p[6])), ((const char *)(p[7])), ((const char *)(p[8])));
    created:
        SCEN_WriteAccumulatorWord(context, instance);
        break;
    case 11:
        EFFE_SetInstanceColour(1, ((int32_t)(p[1])), p[2], p[3], p[4], p[5]);
        break;
    case 12:
        break;
    case 13:
        break;
    case 14:
        break;
    case 15:
        break;
    case 16:
        break;
    case 17:
        break;
    case 18:
        EFFE_SetEfptFloor(((int32_t)(p[1])), *((const float *)(&p[2])));
        break;
    case 50:
        EFFE_TranslateInstanceParticles(1, ((int32_t)(p[1])), ((const Vector3 *)(p[2])));
        break;
    }
}

void Script_sakuraUtils(ScenarioContext *context, void *rawParameters) {
    const uint32_t *const p = ((const uint32_t *)(rawParameters));
    switch (p[0]) {
    case 0:
        SCEN_WriteAccumulatorWord(context, EFFE_CreateSakuraInstance(
            ((const Vector3 *)(p[1])), ((const Vector3 *)(p[2])), ((int32_t)(p[3])), *((const float *)(&p[4])), p[5]));
        break;
    case 1:
        EFFE_StartInstance(2, ((int32_t)(p[1])));
        break;
    case 2:
        EFFE_StopInstance(2, ((int32_t)(p[1])));
        break;
    case 3:
        EFFE_ReleaseInstance(2, ((int32_t)(p[1])));
        break;
    case 4:
        SCEN_WriteAccumulatorWord(context, EFFE_GetInstanceActive(2, ((int32_t)(p[1]))));
        break;
    case 5:
        EFFE_SetInstancePositionRange(2, ((int32_t)(p[1])), ((const Vector3 *)(p[2])), ((const Vector3 *)(p[3])));
        break;
    case 6:
        EFFE_SetInstanceVelocityRange(2, ((int32_t)(p[1])), ((const Vector3 *)(p[2])), ((const Vector3 *)(p[3])));
        break;
    case 7:
        EFFE_SetInstanceSpawnProbability(2, ((int32_t)(p[1])), *((const float *)(&p[2])));
        break;
    case 8:
        EFFE_SetInstanceSize(2, ((int32_t)(p[1])), *((const float *)(&p[2])));
        break;
    case 9:
        break;
    case 10:
        EFFE_SetInstanceParticleScale(2, ((int32_t)(p[1])), *((const float *)(&p[2])));
        break;
    case 13:
        EFFE_SetInstanceDimensions(2, ((int32_t)(p[1])), *((const float *)(&p[2])), *((const float *)(&p[3])));
        break;
    case 14:
        break;
    case 15:
        EFFE_LoadSakuraResource();
        break;
    case 50:
        EFFE_TranslateInstanceParticles(2, ((int32_t)(p[1])), ((const Vector3 *)(p[2])));
        break;
    }
}

void Script_InitSakuraEffectTasks_0(ScenarioContext *unused0, void *unused1) {
    uint32_t rangeIndex;
    EFFE_InitializeSakuraScene();
}

void Script_refbSetActive(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    REFB_SetEnabled(*((uint32_t *)(rawParams)));
#else
    REFB_SetEnabled(*((const uint32_t *)(rawParams)));
#endif
#endif
}

void Script_charaSetRefboardFlagTo(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    REFB_SetMode(character, *((const int32_t *)((const uint32_t *)(rawParams) + 1)));
#endif
}

void Script_SetVector4ByOffset(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    REFB_SetDefaultColour(*((const Vector4 **)(rawParams)));
#else
    REFB_SetDefaultColour(((const Vector4 *)(*((const uint32_t *)(rawParams)))));
#endif
#endif
}

void Script_SetCharaRefBoardPos(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    REFB_SetColour(character, *((const Vector4 *const *)((const uint32_t *)(rawParams) + 1)));
#endif
}

#if SHENMUE_IS_S1

void Script_SetRefBoardValues(ScenarioContext *context, void *parameters) {
    int32_t angle;
    Character *const character = *((const int32_t *)(parameters)) ? SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(parameters))) : nullptr;
    const uint32_t *const source = &((const uint32_t *)(parameters))[2];
    angle = *source ? **((const int32_t *const *)(source)) : 0;
    SetRefBoardValues(character, ((int32_t)(((const uint32_t *)(parameters))[1])), angle);
}

#endif

void Script_EffectUtils_0(ScenarioContext *context, void *rawParameters) {
    const uint32_t *const p = ((const uint32_t *)(rawParameters));
    uint32_t instance;
    switch (p[0]) {
    case 0:
        instance = EFFE_CreateGenericInstance(((const Vector3 *)(p[1])), ((const Vector3 *)(p[2])), ((int32_t)(p[3])),
            ((const float *)p)[4], p[5], -1.0f, ((const char *)(p[6])), ((const char *)(p[7])));
        goto created;
    case 1:
        EFFE_StartInstance(3, ((int32_t)(p[1])));
        break;
    case 2:
        EFFE_StopInstance(3, ((int32_t)(p[1])));
        break;
    case 3:
        EFFE_ReleaseInstance(3, ((int32_t)(p[1])));
        break;
    case 4:
        SCEN_WriteAccumulatorWord(context, EFFE_GetInstanceActive(3, ((int32_t)(p[1]))));
        break;
    case 5:
        EFFE_SetInstancePositionRange(3, ((int32_t)(p[1])), ((const Vector3 *)(p[2])), ((const Vector3 *)(p[3])));
        break;
    case 6:
        EFFE_SetInstanceVelocityRange(3, ((int32_t)(p[1])), ((const Vector3 *)(p[2])), ((const Vector3 *)(p[3])));
        break;
    case 7:
        EFFE_SetInstanceSpawnProbability(3, ((int32_t)(p[1])), *((const float *)(&p[2])));
        break;
    case 8:
        EFFE_SetInstanceDimensions(3, ((int32_t)(p[1])), *((const float *)(&p[2])), *((const float *)(&p[3])));
        break;
    case 9:
        EFFE_SetInstanceParticleScale(3, ((int32_t)(p[1])), *((const float *)(&p[2])));
        break;
    case 10:
        instance = EFFE_CreateGenericInstance(((const Vector3 *)(p[1])), ((const Vector3 *)(p[2])), ((int32_t)(p[3])),
            ((const float *)p)[4], p[5], *((const float *)(&p[8])), ((const char *)(p[6])), ((const char *)(p[7])));
    created:
        SCEN_WriteAccumulatorWord(context, instance);
        break;
    case 50:
        EFFE_TranslateInstanceParticles(2, ((int32_t)(p[1])), ((const Vector3 *)(p[2])));
        break;
    }
}

void Script_effeInitTexture2D(ScenarioContext *unused0, void *unused1) {
    size_t index;
    ReleaseParticleChannelTextures();
}

