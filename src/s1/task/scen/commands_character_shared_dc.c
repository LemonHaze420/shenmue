#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/motion_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/face_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/face_cache_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/motion_model_dc.h"
#include "s1/chrd_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/task/char_image_dc.h"
#include <stdio.h>
#include <string.h>
#endif
#include "s1/task/char_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/ctrl_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/effe_parameters_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/mobj_dc.h"
#include "s1/lighting_dc.h"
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
#include "s1/task/came_dc.h"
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
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
#include "s1/collision_dc.h"
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
uint32_t MOTI_IsSteeringBlocked(MotionInformationWork *motion);
#endif

void Script_SetMaxCharaSearchExtent(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    if (*((const uint32_t *)(rawParams)) == 0)
        SRCH_SetFallbackCharacterSearchExtent(((const float *)(rawParams))[1]);
    else
        SRCH_SetPrimaryCharacterSearchExtent(((const float *)(rawParams))[1]);
#endif
}

void Script_charaSetupXForm(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    MOTM_GetModelNodePosition(character, ((const int32_t *)(rawParams))[1], ((Vector3 *)(((const uint32_t *)(rawParams))[2])));
#endif
}

void Script_CewpFind(ScenarioContext *unused0, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    CHAR_RetireGroup(*((const uint32_t *)(rawParams)), *((const int32_t *)((const uint32_t *)(rawParams) + 1)));
#endif
}

void Script_LoadCharacterDefinition(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    uint32_t tag[2];
    uint32_t *name = tag;
    *name = *((uint32_t *)(rawParams));
    *((uint8_t *)(name) + 4) = 0;
    CHRD_InitializeMapChunk((const shen_name *)(name), g_entryPoint);
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    shen_name tag;
    tag = *((const uint32_t *)(rawParams));
    CHRD_InitializeMapChunk(&tag, g_entryPoint);
#endif
}

void Script_charaPosRotUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    Mt5Object *node;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
#else
    Mt5Object *node;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
#if SHENMUE_IS_S1
    if (!character)
        return;
    node = shenGetNodeByChildIdx(((Mt5Object *)(character->model)), ((const int32_t *)(rawParams))[1]);
    if (!node)
        return;
#else
    node = shenGetNodeByChildIdx(((Mt5Object *)(character->attachmentControl)), ((const int32_t *)(rawParams))[1]);
    if (!node) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    }
#endif
    if (((Vector3 *)(((const uint32_t *)(rawParams))[2]))) {
        switch (((const uint32_t *)(rawParams))[4]) {
        case 0:
            node->position.x = ((Vector3 *)(((const uint32_t *)(rawParams))[2]))->x;
            node->position.y = ((Vector3 *)(((const uint32_t *)(rawParams))[2]))->y;
            node->position.z = ((Vector3 *)(((const uint32_t *)(rawParams))[2]))->z;
            break;
        case 1:
            node->position.x = node->position.x + ((Vector3 *)(((const uint32_t *)(rawParams))[2]))->x;
            node->position.y = node->position.y + ((Vector3 *)(((const uint32_t *)(rawParams))[2]))->y;
            node->position.z = node->position.z + ((Vector3 *)(((const uint32_t *)(rawParams))[2]))->z;
            break;
        case 2:
            ((Vector3 *)(((const uint32_t *)(rawParams))[2]))->x = node->position.x;
            ((Vector3 *)(((const uint32_t *)(rawParams))[2]))->y = node->position.y;
            ((Vector3 *)(((const uint32_t *)(rawParams))[2]))->z = node->position.z;
            break;
        case 3:
            node->scale.x = ((Vector3 *)(((const uint32_t *)(rawParams))[2]))->x;
            node->scale.y = ((Vector3 *)(((const uint32_t *)(rawParams))[2]))->y;
            node->scale.z = ((Vector3 *)(((const uint32_t *)(rawParams))[2]))->z;
            break;
        }
    }
    if (((Vector3i *)(((const uint32_t *)(rawParams))[3]))) {
        switch (((const uint32_t *)(rawParams))[4]) {
        case 0:
            node->rotation.x = ((Vector3i *)(((const uint32_t *)(rawParams))[3]))->x;
            node->rotation.y = ((Vector3i *)(((const uint32_t *)(rawParams))[3]))->y;
            node->rotation.z = ((Vector3i *)(((const uint32_t *)(rawParams))[3]))->z;
            break;
        case 1:
            node->rotation.x = ((int32_t)(((uint32_t)(node->rotation.x)) + ((uint32_t)(((Vector3i *)(((const uint32_t *)(rawParams))[3]))->x))));
            node->rotation.y = ((int32_t)(((uint32_t)(node->rotation.y)) + ((uint32_t)(((Vector3i *)(((const uint32_t *)(rawParams))[3]))->y))));
            node->rotation.z = ((int32_t)(((uint32_t)(node->rotation.z)) + ((uint32_t)(((Vector3i *)(((const uint32_t *)(rawParams))[3]))->z))));
            break;
        case 2:
            ((Vector3i *)(((const uint32_t *)(rawParams))[3]))->x = node->rotation.x;
            ((Vector3i *)(((const uint32_t *)(rawParams))[3]))->y = node->rotation.y;
            ((Vector3i *)(((const uint32_t *)(rawParams))[3]))->z = node->rotation.z;
            break;
        }
    }
#endif
}

void Script_charaHasMotionwork(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorBoolean(context, MOTM_HasComponent(character));
#endif
}

void Script_charaVisUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorBoolean(context, CHAR_IsMapOcclusionBypassed(character));
    switch (*((const uint32_t *)((const uint32_t *)(rawParams) + 1))) {
    case 0:
        CHAR_SetWithinVisibleDistance(character, 0);
        break;
    case 1:
        CHAR_SetWithinVisibleDistance(character, 1);
        break;
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    SCRIPT_ARGS_DECLARE(arguments, context, rawParams);
    Character *character;
    SCRIPT_ARGS_INIT(arguments, context, rawParams);
    character = SCEN_FindCharacterByFunctionId(context, SCRIPT_ARGS_WORD(arguments, 0));
    SCRIPT_ARGS_RESULT(arguments, CHAR_IsVisible(character) ? ((uint32_t)(0xffffffffU)) : ((uint32_t)(0)));
    if (SCRIPT_ARGS_WORD(arguments, 1) == 0 || SCRIPT_ARGS_WORD(arguments, 1) == 1)
        CHAR_SetWithinVisibleDistance(character, SCRIPT_ARGS_SIGNED(arguments, 1));
#endif
}

void Script_SetCCOW_Flags(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    CCOW_SetProximityState(character, ((const uint32_t *)(rawParams))[1], ((const uint32_t *)(rawParams))[2], ((const float *)(rawParams))[3]);
#endif
}

void Script_facemotUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    int8_t result;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    result = -1;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    if (character) {
        switch (*((const uint32_t *)((const uint32_t *)(rawParams) + 1))) {
        case 0:
            if (MOTM_HasComponent(character)) {
                FaceWork *const face = FACE_GetWork(character);
                if (face) {
                    result = ((int8_t)(facemot(face)));
                    if (result == 8)
                        result = -1;
                }
            }
            break;
        case 1:
            result = ((int8_t)(HND_LoadModels(character)));
            if (result < 1)
                result = -1;
            break;
        }
    }
#else
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    result = -1;
    if (!*((const uint32_t *)((const uint32_t *)(rawParams) + 1))) {
        if (MOTM_HasComponent(character)) {
            FaceWork *const face = FACE_GetWork(character);
            if (face) {
                result = ((int8_t)(facemot(face)));
                if (result == 8)
                    result = -1;
            }
        }
    } else if (*((const uint32_t *)((const uint32_t *)(rawParams) + 1)) == 1) {
        result = ((int8_t)(HND_LoadModels(character)));
        if (result < 1)
            result = -1;
    }
#endif
#if SHENMUE_IS_S1
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(((int32_t)(result)))));
#else
    SCEN_WriteAccumulatorWord(context, result);
#endif
#endif
}

void Script_faceGetFilename(ScenarioContext *unused0, void *unused1) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    FACE_ResetModelCache();
#endif
}

void Script_faceUpdateFor(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    if ((character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)rawParams))) == nullptr)
        return;
#else
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
#if SHENMUE_IS_S1
    if (!character)
        return;
#endif
#endif
    switch (((const uint32_t *)(rawParams))[1]) {
    case 0:
        if (MOTM_HasComponent(character)) {
#if defined(SHENMUE_S1_SHC)
            FaceWork *face;
            if ((face = FACE_GetWork(character)) && face->faceName) {
                const int8_t index = FACE_FindCacheSlotByModelName(face->faceName, 0);
#else
            FaceWork *const face = FACE_GetWork(character);
            if (face) {
                const uint8_t index = FACE_FindCacheSlotByModelName(face->faceName);
#endif

                if (index != 8)
                    FACE_ReleaseCacheReference(face, 0, index);
            }
        }
        break;
    case 1:
        HND_ReleaseModels(character);
        break;
    }
#endif
}

HandModelWork *FindScenarioHand(ScenarioContext *context, shen_name characterId, int32_t side) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Character *character;
    HandModelWork *hand;
    if ((character = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(characterId))) == nullptr)
        hand = nullptr;
    else if (side)
        hand = HND_GetRightWork(character);
    else
        hand = HND_GetLeftWork(character);
    return hand;
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    Character *const character = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(characterId));
    return side ? HND_GetRightWork(character) : HND_GetLeftWork(character);
#endif
}

void Script_ResetHandMotion(ScenarioContext *context, void *params) {
    HandModelWork *hand;
    if ((hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(params)))), ((int32_t)(((const uint32_t *)(params))[2]))))) {
        HND_ResetMotion(hand, ((int8_t)(((const uint32_t *)(params))[1])), ((int16_t)(((const uint32_t *)(params))[3])), 1);
        HND_SetRootRotation(hand, 0, 0, 0);
    }
}

void Script_SetNewHandMotion(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    HandModelWork *hand;
    if ((hand = FindScenarioHand(context, ((shen_name)(words[0])), ((int32_t)(words[1])))))
        HND_SetNewData(hand, ((int16_t)(words[2])), ((int16_t)(words[3])), ((int16_t)(words[4])), ((int16_t)(words[5])), ((uint8_t)(words[6])),
            ((const float *)(words))[7], ((int16_t)(words[8])));
}

void Script_GetHandControlBit3(ScenarioContext *context, void *rawParams) {
    HandModelWork *hand;
    if ((hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(rawParams)))), *((const int32_t *)((const uint32_t *)(rawParams) + 1))))) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(HND_IsPlaybackComplete(hand))));
#else
        SCEN_WriteAccumulatorWord(context, ((uint32_t)((((uint32_t)(hand->control)) >> 3U) & 1U)));
#endif
    }
}

void Script_ConfigHandMotionIK(ScenarioContext *context, void *params) {
    HandModelWork *hand;
    if ((hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(params)))), ((int32_t)(((const uint32_t *)(params))[1]))))) {
        const uint32_t *const value = &((const uint32_t *)(params))[3];
        switch (((const uint32_t *)(params))[2]) {
        case 0:
            HND_SetControlFlags(hand, ((int16_t)(*value)), ((uint8_t)(((const uint32_t *)(params))[4])));
            break;
        case 1:
            HND_SetFrameStep(hand, *((const float *)(value)));
            break;
        }
    }
}

void Script_handSetFor(ScenarioContext *context, void *rawParams) {
    HandModelWork *hand;
    if ((hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(rawParams)))), ((const int32_t *)(rawParams))[1])))
        HND_GetRootRotation(hand, ((Vector3i *)(((const uint32_t *)(rawParams))[2])));
}

void Script_SetHandRootRotation(ScenarioContext *context, void *params) {
    Vector3i rotation;
    HandModelWork *hand;
    if ((hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(params)))), ((int32_t)(((const uint32_t *)(params))[1]))))) {
        Vector3i *const r = &rotation;
        HND_GetRootRotation(hand, r);
        {
        const uint32_t *const flags = &((const uint32_t *)(params))[2];
        const Vector3i *const *const source = ((const Vector3i *const *)(&((const uint32_t *)(params))[3]));
        if (*flags & 1U)
            r->x = (*source)->x;
        if (*flags & 4U)
            r->y = (*source)->y;
        if (*flags & 16U)
            r->z = (*source)->z;
        if (*flags & 2U)
            r->x += (*source)->x;
        if (*flags & 8U)
            r->y += (*source)->y;
        if (*flags & 32U)
            r->z += (*source)->z;
        HND_SetRootRotation(hand, r->x, r->y, r->z);
        }
    }
}

#if SHENMUE_IS_S1

void Script_RotateAllAxisWrapper(ScenarioContext *context, void *params) {
    HandModelWork *hand;
    if ((hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(params)))), ((int32_t)(((const uint32_t *)(params))[1])))))
        HND_GetComposedRootRotation(hand, ((Vector3i *)(((const uint32_t *)(params))[2])));
}

void Script_SetHandEulerRotationMasked(ScenarioContext *context, void *params) {
    Vector3i rotation;
    HandModelWork *hand;
    if ((hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(params)))), ((int32_t)(((const uint32_t *)(params))[1]))))) {
        Vector3i *const r = &rotation;
        HND_GetComposedRootRotation(hand, r);
        {
        const uint32_t *const flags = &((const uint32_t *)(params))[2];
        const Vector3i *const *const source = ((const Vector3i *const *)(&((const uint32_t *)(params))[3]));
        if (*flags & 1U)
            r->x = (*source)->x;
        if (*flags & 4U)
            r->y = (*source)->y;
        if (*flags & 16U)
            r->z = (*source)->z;
        if (*flags & 2U)
            r->x += (*source)->x;
        if (*flags & 8U)
            r->y += (*source)->y;
        if (*flags & 32U)
            r->z += (*source)->z;
        HND_SetComposedRootRotation(hand, r->x, r->y, r->z);
        }
    }
}

#endif

void Script_handGetNamed(ScenarioContext *context, void *params) {
    HandModelWork *hand;
    if (!(hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(params)))), ((int32_t)(((const uint32_t *)(params))[1])))))
        return;
    HND_GetJointPosition(hand, ((const uint32_t *)(params))[2], ((Vector3 *)(((const uint32_t *)(params))[3])));
}

void Script_handSetFloatsFor(ScenarioContext *context, void *params) {
    HandModelWork *hand;
    if (!(hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(params)))), ((int32_t)(((const uint32_t *)(params))[1])))))
        return;
    HND_SetJointAngles(hand, ((const Vector3i *)(((const uint32_t *)(params))[2])), ((int16_t)(((const uint32_t *)(params))[3])));
}

void Script_GetHandPosition(ScenarioContext *context, void *rawParams) {
    HandModelWork *hand;
    if ((hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(rawParams)))), *((const int32_t *)((const uint32_t *)(rawParams) + 1)))))
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(HND_GetFrame(hand))));
}

void Script_SetHandMotionTargetChara(ScenarioContext *context, void *params) {
    HandModelWork *hand;
    if (!(hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(params)))), ((int32_t)(((const uint32_t *)(params))[1])))))
        return;
    HND_SetGripTarget(hand, SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(params))[2]));
}

void Script_scenCharaGetMotAnimId(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    MotionInformationWork *motion;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
#else
    MotionInformationPrefix *motion;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(0)));
    if (!character)
        return;
    motion = MOTN_getMOTM(character);
#if SHENMUE_IS_S1
    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    } else {
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(((uint16_t)(MOTN_GetSignedCurrentAnimationId(motion))))));
    }
#else
    if (motion) {
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(((uint16_t)(MOTN_GetSignedCurrentAnimationId(motion))))));
    } else {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    }
#endif
#endif
}

void Script_motmGetCharaFlags(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
#if SHENMUE_IS_S1
    if (((const uint32_t *)(rawParams))[2]) {
        if (!character)
            SCEN_WriteAccumulatorWord(context, 0);
        else
            SCEN_WriteAccumulatorWord(context, MOTM_GetPoseEvaluationStage(character));
    } else if (character)
        MOTM_SetPoseEvaluationStage(character, ((const int32_t *)(rawParams))[1]);
#else
    if (!character) {
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(0)));
    } else if (((const uint32_t *)(rawParams))[2]) {
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(MOTM_GetPoseEvaluationStage(character))));
    } else {
        MOTM_SetPoseEvaluationStage(character, ((uint8_t)(((const uint32_t *)(rawParams))[1])));
    }
#endif
#endif
}

void Script_motmSetBlendFrames(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    MotionInformationWork *motion;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
#else
    MotionInformationPrefix *motion;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    if (!character)
        return;
    motion = MOTN_getMOTM(character);
    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    motion->blendFrameCount = ((int16_t)(*((const uint32_t *)((const uint32_t *)(rawParams) + 1))));
#endif
}

void Script_SetRyoMotionDetails(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    MotionInformationWork *motion;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
#else
    MotionInformationPrefix *motion;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    if (!character)
        return;
    motion = MOTN_getMOTM(character);
    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    MOTN_RequestSecondaryMotionStop(motion);
#endif
}

void Script_GetMotionFlag200(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    const MotionInformationWork *motion;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
#else
    const MotionInformationPrefix *motion;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(1)));
    if (!character)
        return;
    motion = MOTN_getMOTM(character);
#if SHENMUE_IS_S1
    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    } else {
        SCEN_WriteAccumulatorWord(context, MOTI_IsSteeringBlocked(((MotionInformationWork *)(motion))));
    }
#else
    if (motion) {
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(motion->motionFlags & 0x200U)));
    } else {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    }
#endif
#endif
}

void Script_HasMotionRootAngleFlags2003(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    const MotionInformationWork *motion;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
#else
    const MotionInformationPrefix *motion;
#endif
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    uint32_t result = 0;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorWord(context, result);
    if (!character)
        return;
    motion = MOTN_getMOTM(character);
    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    } else {
        if ((motion->rootAngleFlags & 1U) && (motion->rootAngleFlags & 2U) && (motion->rootAngleFlags & 0x2000U))
            result = 1;
        SCEN_WriteAccumulatorWord(context, result);
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(0)));
    if (!character)
        return;
    motion = MOTN_getMOTM(character);
    if (motion) {
#if SHENMUE_IS_S1
#else
        SCEN_WriteAccumulatorWord(context, ((uint32_t)((motion->motionStateFlags & 3U) == 3U)));
#endif
    } else {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    }
#endif
}

void Script_SetMotnFlag_0(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    MotionInformationWork *motion;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
#else
    MotionInformationPrefix *motion;
#endif
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    int32_t index;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    if (!character)
        return;
    motion = MOTN_getMOTM(character);
    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    switch (*((const uint32_t *)((const uint32_t *)(rawParams) + 1))) {
    case 3:
        index = 1;
        break;
    case 6:
        index = 2;
        break;
    case 11:
        index = 3;
        break;
    case 17:
        index = 4;
        break;
    case 21:
        index = 5;
        break;
    case 26:
        index = 6;
        break;
    case 33:
        index = 7;
        break;
    default:
        return;
    }
    motion->trackedNodeIndex = index;
#endif
}

#if SHENMUE_IS_DEMO
void SCEN_NoOp_5(void) {
}
#endif

#if SHENMUE_IS_DEMO
void SCEN_NoOp_6(void) {
}
#endif

void Script_SetClipperFlag(ScenarioContext *context, void *rawParams) {
    g_clipperGlobalFlag = *(const int32_t *)rawParams;
}

void Script_faceSetGeneratedLipCues(ScenarioContext *context, void *rawParams) {
    Character *character = SCEN_FindCharacterByFunctionId(context, (uint32_t)g_clipperGlobalFlag);
    CHAR_SetClipComponent(character, (const FaceLipCue *)*(const uint32_t *)rawParams);
}

