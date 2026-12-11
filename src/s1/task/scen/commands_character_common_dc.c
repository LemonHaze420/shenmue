#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_image_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
#endif
#include "s1/task/ctrl_dc.h"
#include "s1/task/mdlm_dc.h"
#include "s1/chrd_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_dc.h"
#include "s1/face_dc.h"
#include "s1/collision_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/motion_tmnm_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/compass_dc.h"
#include "s1/boot_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/debug_print_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/conv_dc.h"
#include "s1/task/tmex_dc.h"
#include "s1/task/scen/vm_dc.h"
#include "s1/task/qte_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/scen/transitions_dc.h"
#include "s1/task/scen/sleep_retail_dc.h"
#include "s1/task/cdtt_retail_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/modu_dc.h"
#include "s1/task/cycle_shutter_retail_dc.h"
#include "s1/modules/arcade_dc.h"
#include "s1/character_control_dc.h"
#endif
#if SHENMUE_IS_DEMO
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/effe_parameters_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/mobj_dc.h"
#include "s1/lighting_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/save_format_dc.h"
#include "s1/file_loader_dc.h"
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
#include "s1/initialization_dc.h"
#include "s1/map_info_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/motion_model_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/builtin_models_dc.h"
#include "common/matrix_stack_dc.h"
#include "s1/walk3d_dc.h"
#include "s1/cloth_model_dc.h"
#include "s1/osage_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/came_dc.h"
#include "s1/character_components_dc.h"
#include "s1/task/char_map_events_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/navigation_dc.h"
#include <string.h>
#include "s1/subtitles_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/task/time_dc.h"
#include "s1/face_cache_dc.h"
#include <stdio.h>
#include "common/types_dc.h"
#include "s1/task/char_navigation_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/mbst_dc.h"
#include "s1/matrix_stack_dc.h"
#include "s1/task/vf_fighting_style_dc.h"
#include "s1/motion_primary_dc.h"
#include "platform/dc/matrix_dc.h"
#include "common/math_dc.h"
#endif
#if SHENMUE_IS_S1
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/effe_parameters_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/mobj_dc.h"
#include "s1/lighting_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/save_format_dc.h"
#include "s1/file_loader_dc.h"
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
#include "s1/osage_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/inventory_retail_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/walk3d_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/task/char_map_events_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/task/came_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/kdan_dc.h"
#include "common/matrix_stack_dc.h"
#include "s1/navigation_dc.h"
#include <string.h>
#include "s1/subtitles_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/ewzo_dc.h"
#include "s1/face_cache_dc.h"
#include "s1/motion_model_dc.h"
#include <stdio.h>
#include "common/types_dc.h"
#include "s1/task/char_navigation_dc.h"
#include "s1/task/mbst_dc.h"
#include "s1/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "common/math_dc.h"
#endif

float PickTurnAnimation(Character *character, int32_t yaw, const uint16_t *motionData, uint32_t flags);
int32_t AssignFacingMotion(Character *character, int32_t yaw, float turnRate, uint32_t flags, const uint16_t *motionData);

void Script_SetTaskDataValue(ScenarioContext *context, void *params) {
    Vector3 position;
    Vector3 minimum;
    Vector3 maximum;
    Vector3 anchor = {0.0f, 0.0f, 0.0f};
    Character *character;
    const uint32_t *other;
    const float *first;
    const float *second;
    float anchorX;
    float anchorZ;
    int32_t inside;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    other = (const uint32_t *)params + 3;
    if (*other) {
        Character *const owner = SCEN_FindCharacterByFunctionId(context, *other);
        CHAR_GetLocalPosition(owner, &anchor);
    }
    first = ((const float *const *)params)[1];
    second = ((const float *const *)params)[2];
    anchorX = anchor.x;
    minimum.x = first[0] + anchorX;
    anchorZ = anchor.z;
    minimum.z = first[2] + anchorZ;
    maximum.x = second[0] + anchorX;
    maximum.z = second[2] + anchorZ;
    if (minimum.x > maximum.x) {
        const float value = minimum.x;
        minimum.x = maximum.x;
        maximum.x = value;
    }
    if (minimum.z > maximum.z) {
        const float value = minimum.z;
        minimum.z = maximum.z;
        maximum.z = value;
    }
    CHAR_GetLocalPosition(character, &position);
    if (!(minimum.x > position.x || position.x > maximum.x || position.z < minimum.z || position.z > maximum.z))
        inside = 1;
    else
        inside = 0;
    SCEN_WriteAccumulatorBoolean(context, inside);
}

void Script_CheckTargetWithinAngleRange(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Vector3 delta;
    int32_t difference;
    const TargetAngleRangeParameters *const params = ((const TargetAngleRangeParameters *)(rawParams));
    const Vector3 *const *const target = ((const Vector3 *const *)(&params->targetOffset));
    (&delta)->x = (*target)->x - ((const Vector3 *)(params->originOffset))->x;
    (&delta)->y = (*target)->y - ((const Vector3 *)(params->originOffset))->y;
    (&delta)->z = (*target)->z - ((const Vector3 *)(params->originOffset))->z;
    if (Vector3_CalcMagnitude(&delta) > params->maximumDistance) {
        SCEN_WriteAccumulatorWord(context, 0);
        return;
    }
    difference = (params->direction - Shenmue_Atan2NegatedFixed(delta.x, delta.z)) & 0xffffU;
    if (difference >= 0x8000)
        difference = ((uint16_t)(~difference + 1));
    if (difference < params->maximumAngle)
        SCEN_WriteAccumulatorWord(context, 1);
    else
        SCEN_WriteAccumulatorWord(context, 0);
#else
    const Vector3 *target;
    const Vector3 *origin;
    uint32_t difference;
    float deltaX;
    float deltaY;
    float deltaZ;
    Vector3 delta;
    float distance;
    uint16_t direction;
    int16_t signedDifference;
    const TargetAngleRangeParameters *const params = ((const TargetAngleRangeParameters *)(rawParams));
    origin = ((const Vector3 *)(params->originOffset));
    target = ((const Vector3 *)(params->targetOffset));

    deltaX = target->x - origin->x;
    deltaY = target->y - origin->y;
    deltaZ = target->z - origin->z;
    delta.x = deltaX;
    delta.y = deltaY;
    delta.z = deltaZ;
    distance = Vector3_CalcMagnitude(&delta);
    if (distance > params->maximumDistance) {
        context->stack->accumulator = 0;
        return;
    }
    direction = Shenmue_Atan2Fixed(deltaX, deltaZ);
    signedDifference = ((int16_t)(((uint16_t)(params->direction)) - direction));
    difference = signedDifference < 0 ? ((uint32_t)(-((int32_t)(signedDifference)))) : ((uint32_t)(signedDifference));
    context->stack->accumulator = !(distance > params->maximumDistance) && ((int32_t)(difference)) < params->maximumAngle ? 1U : 0U;
#endif
}

void Script_CheckIsInsideCullVolume(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorBoolean(context, MT5_TestPrimaryClipSphere(*((const Vector3 **)(params)), *((const float *)(((const uint32_t *)(params)) + 1))));
}

void Script_SetAnimatedSequenceCollisionCheckDisabled(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    SCEN_WriteAccumulatorBoolean(context, (int8_t)g_animatedCameraCollisionCheck);
    switch (*((const int32_t *)(params))) {
    case 0:
        g_animatedCameraCollisionCheck = 0;
        break;
    case 1:
        g_animatedCameraCollisionCheck = 1;
        break;
    }
#else
    int32_t mode;
    context->stack->accumulator = ASEQ_GetCollisionCheck() ? 0xffffffffU : 0U;
    mode = *((const int32_t *)(params));
    if (!mode || mode == 1)
        ASEQ_SetCollisionCheck(mode);
#endif
}

void Script_EVT_SetPosition(ScenarioContext *context, void *params) {
    Vector3 position;
    Character *character;
    const uint32_t *flags;
    const Vector3 *const *source;
    position.x = position.y = position.z = 0.0f;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    flags = (const uint32_t *)params + 1;
    if (*flags & 0x40000000U)
        CHAR_GetPosition(character, &position);
    else
        CHAR_GetLocalPosition(character, &position);
    source = (const Vector3 *const *)((const uint32_t *)params + 2);
    if (*flags & 0x80000000U) {
        if (*flags & 0x20000000U)
            position.x = position.x + (*source)->x;
        if (*flags & 0x10000000U)
            position.y = position.y + (*source)->y;
        if (*flags & 0x08000000U)
            position.z = position.z + (*source)->z;
    } else {
        if (*flags & 0x20000000U)
            position.x = (*source)->x;
        if (*flags & 0x10000000U)
            position.y = (*source)->y;
        if (*flags & 0x08000000U)
            position.z = (*source)->z;
    }
    if (*flags & 0x40000000U)
        CHAR_SetWorldPosition(character, &position);
    else
        CHAR_SetLocalPosition(character, &position);
    CHAR_SetDisplacementHandled(character, 1);
}

void Script_SetMotnFlags(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    if (words[3] & 0x40000000U)
        MOTM_SetWorldTarget(character, ((int32_t)(words[1])), ((const Vector3 *)(words[2])));
    else if (words[3] & 0x1000000U)
        MOTM_SetLocalTarget(character, ((int32_t)(words[1])), ((const Vector3 *)(words[2])));
    else
        MOTM_SetParentTarget(character, ((int32_t)(words[1])), ((const Vector3 *)(words[2])));
}

void Script_EVT_GetPosition(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    const uint32_t *const flags = &words[3];
    const int32_t *const nodeId = ((const int32_t *)(&words[1]));
    Vector3 *const *const position = ((Vector3 *const *)(&words[2]));
    if (*flags & 0x40000000U) {
        if (*nodeId == -1)
            CHAR_GetPosition(character, *position);
        else if (*flags & 0x800000U)
            MOTM_GetLocalEffectorPosition(character, *nodeId, *position);
        else
            mtwkGetCharaBonePosition(character, *nodeId, *position);
    } else if (*flags & 0x1000000U) {
        if (*nodeId == -1)
            CHAR_GetLocalPosition(character, *position);
        else if (*flags & 0x800000U)
            MOTM_GetWorldEffectorPosition(character, *nodeId, *position);
        else
            MOTM_GetWorldNodePosition(character, *nodeId, *position);
    } else if (*nodeId == -1) {
        CHAR_GetLocalPosition(character, *position);
    } else if (*flags & 0x800000U) {
        MOTM_GetParentEffectorPosition(character, *nodeId, *position);
    } else {
        MOTM_GetParentNodePosition(character, *nodeId, *position);
    }
}

void Script_CalculateMatrixRotationFromParams(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *target;
    Character *source;
    target = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    source = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[1]);
#endif
    CalculateMatrixRotationFromParamsHelper(target, source, ((const int32_t *)(rawParams))[2]);
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    fixoSetAttachmentPosition(target, ((Vector3 *)(((const uint32_t *)(rawParams))[3])));
    fixoSetAttachmentRotation(target, ((Vector3i *)(((const uint32_t *)(rawParams))[4])));
#endif
}

void Script_fixoAttachEx(ScenarioContext *context, void *params) {
    Character *const target = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    Character *const owner = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(params))[1]);
    fixoSetCharaPos(target, owner, ((int32_t)(((const uint32_t *)(params))[2])), ((const Vector3 *)(((const uint32_t *)(params))[3])), ((const Vector3i *)(((const uint32_t *)(params))[4])));
}

void Script_fixoClearAttachment(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    fixoClearAttachment(character);
#else
    fixoClearAttachment(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params))));
#endif
}

void Script_fixoSetAttachmentOffset(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
#if SHENMUE_IS_S1
    {
        const uint32_t *const target = &*((const uint32_t *)((const uint32_t *)(rawParams) + 2));
        if (!*((const uint32_t *)((const uint32_t *)(rawParams) + 1)))
            fixoSetAttachmentOffset(character, ((Vector3 *)(*target)), ((Vector3i *)(*((const uint32_t *)((const uint32_t *)(rawParams) + 3)))));
        else
            fixoSetAttachmentOffsetFromNode(character, ((int32_t)(*target)));
    }
#else
    if (*((const uint32_t *)((const uint32_t *)(rawParams) + 1))) {
        fixoSetAttachmentOffsetFromNode(character, *((const int32_t *)((const uint32_t *)(rawParams) + 2)));
        return;
    }
    fixoSetAttachmentOffset(character, ((Vector3 *)(*((const uint32_t *)((const uint32_t *)(rawParams) + 2)))), ((Vector3i *)(*((const uint32_t *)((const uint32_t *)(rawParams) + 3)))));
#endif
#endif
}

void Script_EVT_SetRotation(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(ApplyScriptEulerFlags_uint32_t_uint16_t(character, ((const uint32_t *)(rawParams))[1], ((Vector3i *)(((const uint32_t *)(rawParams))[2])), ((uint16_t *)(((const uint32_t *)(rawParams))[3]))))));
#endif
}

void Script_EVT_SetFacingTowardPoint(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Vector3i rotation;
    Vector3 position;
    Character *character;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    CHAR_GetLocalPosition(character, &position);
    {
        const Vector3 *const *const target = &((const Vector3 *const *)(rawParams))[2];
        Vector3i *const r = &rotation;
        position.x = (*target)->x - position.x;
        position.z = (*target)->z - position.z;
        r->x = r->z = 0;
        r->y = Shenmue_Atan2NegatedFixed(position.x, position.z);
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(ApplyScriptEulerFlags_uint32_t_uint16_t(character, ((const uint32_t *)(rawParams))[1], r, ((uint16_t *)(((const uint32_t *)(rawParams))[3]))))));
    }
#else
    const Vector3 *target;
    Vector3 position;
    Vector3i rotation;
    Character *character;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));

    CHAR_GetLocalPosition(character, &position);
    target = ((Vector3 *)(((const uint32_t *)(rawParams))[2]));
    rotation.x = 0;
    rotation.y = Shenmue_Atan2Fixed(target->x - position.x, target->z - position.z);
    rotation.z = 0;
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(ApplyScriptEulerFlags_uint32_t_uint16_t(character, ((const uint32_t *)(rawParams))[1], &rotation, ((uint16_t *)(((const uint32_t *)(rawParams))[3]))))));
#endif
}

int32_t ApplyScriptEulerFlags_uint32_t_uint16_t(Character *character, uint32_t flags, const Vector3i *source, const uint16_t *motionData) {
    Vector3i rotation = {0, 0, 0};
    Vector3i *const value = &rotation;
    const int32_t *const offset = (const int32_t *)source;
    if (flags & 0x40000000U)
        CHAR_GetWorldRotation(character, value);
    else
        CHAR_GetLocalRotation(character, value);
    if (flags & 0x80000000U) {
        if (flags & 0x20000000U)
            value->x += offset[0];
        if (flags & 0x10000000U)
            value->y += offset[1];
        if (flags & 0x08000000U)
            value->z += offset[2];
    } else {
        if (flags & 0x20000000U)
            value->x = offset[0];
        if (flags & 0x10000000U)
            value->y = offset[1];
        if (flags & 0x08000000U)
            value->z = offset[2];
    }
    if (flags & 0x04200000U) {
        PickTurnAnimation(character, value->y, motionData, flags);
        return offset[1];
    }
    if (flags & 0x40000000U) {
        CHAR_SetWorldRotation(character, value);
        if (MOTM_HasComponent(character))
            MOTI_SetRootRotation(MOTN_getMOTM(character), value);
    } else {
        CHAR_SetLocalRotation(character, value);
        if (MOTM_HasComponent(character))
            MOTI_SetRootRotation(MOTN_getMOTM(character), value);
    }
    return 0;
}

float PickTurnAnimation(Character *character, int32_t yaw, const uint16_t *motionData, uint32_t flags) {
    float degrees;
    float frames;
    const uint16_t *const defaults = kDefaultTurnAnimationIds;
#if SHENMUE_IS_S1
    const uint16_t sector = ((uint16_t)(((uint16_t)(((uint32_t)(yaw)) - ((uint32_t)(MOTM_GetLocalYaw(character))) + 0x1000U)) >> 13U)) & 7U;
#else
    const uint16_t sector = ((uint16_t)(((uint16_t)(((uint32_t)(yaw)) - cpctGetAccumYaw(character) + 0x1000U)) >> 13U)) & 7U;
#endif
    if (!sector) {
        if (flags & 0x200000U)
            frames = ((float)(MOTN_GetFrameCountFromAnimId(!motionData ? ((int16_t)(defaults[7])) : ((int16_t)(motionData[7])))));
        else
            frames = ((float)(MOTN_GetFrameCountFromAnimId(89)));
#if SHENMUE_IS_S1
        yaw -= MOTM_GetLocalYaw(character);
#else
        yaw -= cpctGetAccumYaw(character);
#endif
        degrees = ((float)(yaw)) / 182.04443f;
    } else {
        const uint16_t *selection;
        MOTI_SetPendingAnimation(MOTN_getMOTM(character), *(selection = motionData ? &motionData[sector - 1] : &defaults[sector - 1]));
        frames = ((float)(MOTN_GetFrameCountFromAnimId(((int16_t)(*selection)))));
#if SHENMUE_IS_S1
        yaw -= ((uint16_t)(MOTM_GetLocalYaw(character) + kTurnAnimationYawOffsets[sector - 1]));
#else
        yaw -= ((uint16_t)(cpctGetAccumYaw(character) + kTurnAnimationYawOffsets[sector - 1]));
#endif
        degrees = ((float)(yaw)) / 182.04443f;
    }
    {
    const float turn = 360.0f;
    if (!(180.0f > degrees))
        degrees = degrees - turn;
    else if (!(-180.0f < degrees))
        degrees = degrees + turn;
    }
    return degrees / frames;
}

void Script_mtwkGetSetRotation(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    Vector3i *const *const rotation = ((Vector3i *const *)(&((const uint32_t *)(params))[1]));
    const uint32_t *const flags = &((const uint32_t *)(params))[2];
    if (*flags & 0x40000000U) {
        if (*flags & 0x2000000U) {
            (*rotation)->x = 0;
            (*rotation)->y = ((uint16_t)(MOTM_GetWorldYaw(character)));
            (*rotation)->z = 0;
        } else {
            CHAR_GetWorldRotation(character, *rotation);
            (*rotation)->x &= 0xffff;
            (*rotation)->y &= 0xffff;
            (*rotation)->z &= 0xffff;
        }
    } else if (*flags & 0x2000000U) {
        (*rotation)->x = 0;
        (*rotation)->y = ((uint16_t)(MOTM_GetLocalYaw(character)));
        (*rotation)->z = 0;
    } else {
        CHAR_GetLocalRotation(character, *rotation);
        (*rotation)->x &= 0xffff;
        (*rotation)->y &= 0xffff;
        (*rotation)->z &= 0xffff;
    }
}

void Script_MoveObjectToObject(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Vector3 position;
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Vector3i rotation;
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    CharacterNode *parentNode;
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Character *object;
    CharacterNode *node;
    object = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    node = CHAR_GetTransformNode(object);

    CHAR_GetPosition(object, &position);
    CHAR_GetWorldRotation(object, &rotation);
    {
        const int32_t *const parentId = &*((const int32_t *)((const uint32_t *)(rawParams) + 1));
        if (*parentId == -1)
            parentNode = nullptr;
        else if (*parentId >= 0 && *parentId < 32)
            parentNode = &CHRD_GetLocalPosition(*parentId)->node;
        else
            parentNode = CHAR_GetTransformNode(SCEN_FindCharacterByFunctionId(context, *parentId));
    }
    node->child = parentNode;
    CHAR_SetWorldPosition(object, &position);
    CHAR_SetWorldRotation(object, &rotation);
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *object;
    CharacterNodePrefix *node;
    Vector3 position;
    Vector3i rotation;
    object = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    node = CHAR_GetTransformNode(object);
    CHAR_GetPosition(object, &position);
    CHAR_GetWorldRotation(object, &rotation);
    {
const int32_t parent = *((const int32_t *)((const uint32_t *)(rawParams) + 1));
    CharacterNodePrefix *parentNode = nullptr;
    if (parent != -1)
        parentNode = parent >= 0 && parent < 32 ? CHRD_GetLocalPosition(((int16_t)(parent))) :
                                                  CHAR_GetTransformNode(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)((const uint32_t *)(rawParams) + 1))));
    node->transformLink = parentNode;
    CHAR_SetWorldPosition(object, &position);
    CHAR_SetWorldRotation(object, &rotation);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
}
#endif
}

void Script_SetCycleManagerData(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    CharacterIdTransform *row;
    row = CHRD_GetLocalPosition(*((const int32_t *)(rawParams)));
    {
        const Vector3 *const *const position = &((const Vector3 *const *)(rawParams))[1];
        row->node.position.x = (*position)->x;
        row->node.position.y = (*position)->y;
        row->node.position.z = (*position)->z;
    }
    {
        const Vector3i *const *const rotation = &((const Vector3i *const *)(rawParams))[2];
        row->node.rotation.x = (*rotation)->x;
        row->node.rotation.y = (*rotation)->y;
        row->node.rotation.z = (*rotation)->z;
    }
    row->layer = ((const int32_t *)(rawParams))[3];
    row->collisionData = COLS_FindQuerySet(((const uint32_t *)(rawParams))[4]);
#elif SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    CharacterNodePrefix *node;
    node = CHRD_GetLocalPosition(((int16_t)(*((const uint32_t *)(rawParams)))));
    node->localPosition = *((Vector3 *)(((const uint32_t *)(rawParams))[1]));
    node->localRotation = *((Vector3i *)(((const uint32_t *)(rawParams))[2]));
    node->layer = ((const int32_t *)(rawParams))[3];
    node->mapQuery = COLS_FindQuerySet(((const uint32_t *)(rawParams))[4]);
#endif
}

void Script_GetChidPositionAndRotation(ScenarioContext *unused, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
#if SHENMUE_IS_S1
    const CharacterIdTransform *const node = CHRD_GetLocalPosition(((int32_t)(words[0])));
    ((Vector3 *)(words[1]))->x = node->node.position.x;
    ((Vector3 *)(words[1]))->y = node->node.position.y;
    ((Vector3 *)(words[1]))->z = node->node.position.z;
    ((Vector3i *)(words[2]))->x = node->node.rotation.x;
    ((Vector3i *)(words[2]))->y = node->node.rotation.y;
    ((Vector3i *)(words[2]))->z = node->node.rotation.z;
#else
    const CharacterNodePrefix *const node = CHRD_GetLocalPosition(((int16_t)(words[0])));
    *((Vector3 *)(words[1])) = node->localPosition;
    *((Vector3i *)(words[2])) = node->localRotation;
#endif
}

void Script_CEWPRelated(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    CharacterNode *const parent = CHAR_GetTransformNode(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams))))->child;
    if (!parent)
        SCEN_WriteAccumulatorWord(context, 0xffffffffU);
    else {
        int32_t index;
        if ((index = CHRD_GetTransformIndex(parent)) >= 0)
            SCEN_WriteAccumulatorWord(context, ((uint32_t)(index)));
        else {
            Character *const parentCharacter = CHAR_FromTransformNode(parent);
            if (!parentCharacter)
                SCEN_WriteAccumulatorWord(context, 0xffffffffU);
            else {
                const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                SCEN_WriteAccumulatorWord(context, ((uint32_t)(SCEN_PromoteCharacterIndexNode(control->scenarioTask, parentCharacter))));
            }
        }
    }
#else
    Character *character;
    CharacterNodePrefix *parent;
    int32_t result;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    parent = CHAR_GetTransformNode(character)->transformLink;
    result = -1;
    if (parent) {
        result = CHRD_GetTransformIndex(parent);
        if (result < 0) {
            Character *const parentCharacter = CHAR_FromTransformNode(parent);
            if (parentCharacter) {
                const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                result = SCEN_PromoteCharacterIndexNode(control->scenarioTask, parentCharacter);
            }
        }
    }
    SCEN_WriteAccumulatorWord(context, result);
#endif
}

void Script_charaDisplay(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    switch (*((const uint32_t *)((const uint32_t *)(params) + 1))) {
    case CDM_Query:
        SCEN_WriteAccumulatorBoolean(context, CHAR_HasMotionFlags(character, 3));
        break;
    case CDM_Show:
        CHAR_SetMotionFlags(character, 3, 1);
        SCEN_WriteAccumulatorBoolean(context, 1);
        break;
    case CDM_Hide:
        CHAR_SetMotionFlags(character, 3, 0);
        SCEN_WriteAccumulatorBoolean(context, 0);
        break;
    }
}

void Script_charaSetClipAngle(ScenarioContext *context, void *rawParams) {
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
    float value;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
#endif
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
    value = *((const float *)((const uint32_t *)(rawParams) + 1));
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    {
        const float *angle = (const float *)rawParams;
        ++angle;
        if (*angle < 0.0f) {
            SCEN_WriteAccumulatorFloat(context, CHAR_GetClipAngle(character));
            return;
        }
        CHAR_SetClipAngle(character, *angle);
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    CHAR_SetClipAngle(character, value);
#endif
}

void Script_scenToggleActiveFor(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(params))[0]);
    CHAR_SetShadowEnabled(character, *((const int32_t *)((const uint32_t *)(params) + 1)));
}

void Script_scenToggleVisibleFor(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    Task *task;
    if (!character)
        return;
    task = CHAR_GetOwnerTask(character);
    SCEN_WriteAccumulatorBoolean(context, CHAR_IsVisible(character));
    switch (*((const uint32_t *)((const uint32_t *)(params) + 1))) {
    case 0:
        CHAR_SetVisibilityEnabled(character, 0);
        HLib_DelayTask(task, 0);
        break;
    case 1:
        CHAR_SetVisibilityEnabled(character, 1);
        HLib_ResumeTask(task);
        break;
    }
#else
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    {
    Task *const task = CHAR_GetOwnerTask(character);
    context->stack->accumulator = CHAR_IsVisible(character) ? 0xffffffffU : 0U;
    if (!*((const uint32_t *)((const uint32_t *)(params) + 1))) {
        SetCharacterVisibility(character, 0);
        HLib_DelayTask(task, 0);
    } else if (*((const uint32_t *)((const uint32_t *)(params) + 1)) == 1) {
        SetCharacterVisibility(character, 1);
        HLib_ResumeTask(task);
    }
}
#endif
}

int32_t CHAR_SCNFApplyFacingTowardPoint(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    Vector3 position;
    uint32_t yaw;
    uint32_t *const words = ((uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    CHAR_GetLocalPosition(character, &position);
    {
    const Vector3 *const *const target = ((const Vector3 *const *)(&words[1]));
    position.x = (*target)->x - position.x;
    position.z = (*target)->z - position.z;
    yaw = Shenmue_Atan2NegatedFixed(position.x, position.z) & 0xffffU;
    }
    ((float *)(words))[3] = PickTurnAnimation(character, yaw, ((const uint16_t *)(words[2])), words[5]);
    words[4] = yaw;
    return AssignFacingMotion(character, words[4], ((float *)(words))[3], words[5], ((const uint16_t *)(words[2])));
#else
    Vector3 position;
    uint16_t yaw;
    float rate;
    uint32_t *const words = ((uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);

    CHAR_GetLocalPosition(character, &position);
    {
    const Vector3 *const target = ((const Vector3 *)(words[1]));
    yaw = Shenmue_Atan2Fixed(target->x - position.x, target->z - position.z);
    rate = PickTurnAnimation(character, yaw, ((const uint16_t *)(words[2])), words[5]);
    ((float *)words)[3] = rate;
    words[4] = yaw;
    return AssignFacingMotion(character, words[4], ((const float *)words)[3], words[5], ((const uint16_t *)(words[2])));
}
#endif
}

int32_t CHAR_SCNFAssignStand(ScenarioContext *context, void *params) {
    float rate;
    uint32_t *const words = ((uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    rate = PickTurnAnimation(character, ((uint16_t)(words[1])), ((const uint16_t *)(words[2])), words[5]);
    ((float *)words)[3] = rate;
    words[4] = ((uint16_t)(words[1]));
    return AssignFacingMotion(character, words[4], ((const float *)words)[3], words[5], ((const uint16_t *)(words[2])));
}

int32_t CHAR_SCNFApplyFacing(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    return AssignFacingMotion(character, words[4], ((const float *)words)[3], words[5], ((const uint16_t *)(words[2])));
}

int32_t AssignFacingMotion(Character *character, int32_t yaw, float turnRate, uint32_t flags, const uint16_t *motionData) {
#if SHENMUE_IS_S1
    MotionInformationWork *const motion = MOTN_getMOTM(character);
#else
    MotionInformationPrefix *const motion = MOTN_getMOTM(character);
#endif
    CHAR_SetLocalYaw(character, ((uint16_t)(((uint32_t)(CHAR_GetLocalYaw(character))) + (((uint32_t)((int32_t)(turnRate * 8192.0f / 45.0f))) & 0xffffU))));
    if (!MOTI_IsAnimationComplete(motion))
        return 0;
    CHAR_SetLocalYaw(character, yaw);
    if (flags & 0x200000U)
        MOTI_SetPendingAnimation(MOTN_getMOTM(character), motionData ? motionData[7] : kDefaultTurnAnimationIds[7]);
    else
        MOTI_SetPendingAnimation(MOTN_getMOTM(character), 89);
    return 0x10000;
}

void Script_SetCharaFlags(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);

#if SHENMUE_IS_S1
    const uint32_t *const mode = &words[1];
    const uint32_t *const part = &words[2];
    const uint32_t *const value = &words[3];
    switch (*mode) {
    case 100:
        switch (*part) {
        case 0:
            CHAR_SetShadowPosition(character, ((const Vector3 *)(*value)));
            break;
        case 1:
            CHAR_SetShadowScale(character, ((const Vector3 *)(*value)));
            break;
        case 2:
            CHAR_SetShadowYaw(character, ((int32_t)(*value)));
            break;
        }
        break;
    case 101:
        CHAR_SetStoredShadowHeightEnabled(character, ((int32_t)(*part)));
        if (*part)
            CHAR_SetShadowHeight(character, *((const float *)(value)));
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    default:
        CHAR_SetShadowMode(character, ((int32_t)(*mode)));
        break;
    }
    SCEN_WriteAccumulatorBoolean(context, CHAR_GetShadowMode(character));
#else
    if (character) {
        if (words[1] == 100) {
            if (!words[2])
                CHAR_SetShadowPosition(character, ((const Vector3 *)(words[3])));
            else if (words[2] == 1)
                CHAR_SetShadowScale(character, ((const Vector3 *)(words[3])));
            else if (words[2] == 2)
                CHAR_SetShadowYaw(character, ((int32_t)(words[3])));
        } else if (words[1] == 101) {
            CHAR_SetStoredShadowHeightEnabled(character, ((int32_t)(words[2])));
            if (words[2])
                CHAR_SetShadowHeight(character, ((const float *)(words))[3]);
        } else {
            CHAR_SetShadowMode(character, ((int32_t)(words[1])));
        }
    }
    context->stack->accumulator = character && !character->shadowMode ? 0U : 0xffffffffU;
#endif
}

void Script_SetCPAMFlags(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(params))[0]);
    CPAM_SetEnabled(character, *((const int32_t *)((const uint32_t *)(params) + 1)));
}

#if SHENMUE_IS_S1

void Script_SetupTransformMatrixForMotionTask(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    if (!character)
        return;
    {
    Character *source;
    if (words[2])
        source = SCEN_FindCharacterByFunctionId(context, words[2]);
    else
        source = nullptr;
    SetupTransformMatrixForMotionTask(
        character, ((int32_t)(words[1])), source, ((int32_t)(words[3])), ((const Vector3 *)(words[4])), ((const Vector3i *)(words[5])));
}
}

#endif

void Script_scenToggleCharaFlag(ScenarioContext *unused, void *params) {
    MAPCTRL_SetCollisionMaskBit(*((const int32_t *)((const uint32_t *)(params) + 1)), *((const int32_t *)((const uint32_t *)(params) + 2)));
}

void Script_mapEvUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    const uint32_t *const id = &words[1];
    Character *const character = SCEN_FindCharacterByFunctionId(context, *id);
    {
        const uint32_t *const mask = &words[3];
        switch (words[0]) {
        case 0x4d450000U:
            MEVW_SetCharacterEventMask(character, *mask, ((const int32_t *)(words))[4]);
            return;
        case 0x4d450001U:
            SCEN_WriteAccumulatorWord(context, ((uint32_t)(MEVW_GetCharacterEventMask(character, *mask))));
            return;
        case 0x4d450002U:
            SCEN_WriteAccumulatorWord(context, ((uint32_t)(MEVW_GetCurrentEvent(character))));
            return;
        default:
            return;
        }
    }
#endif
}

void Script_mapEvGetCurrentEvt(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(MEVW_GetCurrentEvent(character))));
#endif
}

void Script_scenSetAssignCVWK(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
#if SHENMUE_IS_S1
    if (!((const uint32_t *)(params))[1])
        CHAR_SetEventGroup(character, ((const uint32_t *)(params))[2]);
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(CHAR_GetLayer(character))));
#else
    if (!((const uint32_t *)(params))[1] && character)
        character->layer = ((int32_t)(((const uint32_t *)(params))[2]));
    context->stack->accumulator = ((uint32_t)(CHAR_GetLayer(character)));
#endif
}

void Script_SetOrGetWOCCValue(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    if (((const int32_t *)(params))[1] >= 0)
        ccowSetLevel(character, ((const int32_t *)(params))[1]);
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(ccowGetLevel(character))));
}

void Script_ccowSetDistanceInteractLimits(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    ccowSetDistanceInteractLimits(character, ((const float *)(params))[1], ((const float *)(params))[2], ((const int32_t *)(params))[3]);
}

void Script_get_WOCC_0(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    SCEN_WriteAccumulatorWord(context, ccowGetInteractionFlags(character) & 1U);
    ccowClearInteractionFlags(character, 1U);
}

void Script_ccowUtils(ScenarioContext *context, void *params) {
    int32_t result;
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    result = 0;
    switch (*((const uint32_t *)((const uint32_t *)(params) + 1))) {
    case 1:
        ccowEnableCharaFlags(character, 7);
        break;
    case 2:
        ccowDisableCharaFlags(character, 7);
        break;
    case 3:
        ccowEnableCharaFlags(character, 2);
        break;
    case 4:
        ccowDisableCharaFlags(character, 2);
        break;
    case 5:
        ccowEnableCharaFlags(character, 4);
        break;
    case 6:
        ccowDisableCharaFlags(character, 4);
        break;
    case 7:
        result = ccowHasAnyCharaFlags(character, 4);
        break;
    case 8:
        result = ccowHasAnyCharaFlags(character, 2);
        break;
#if SHENMUE_IS_S1
    case 9:
        ccowEnableCharaFlags(character, 0x2000U);
        break;
    case 10:
        ccowDisableCharaFlags(character, 0x2000U);
        break;
#endif
    }
    SCEN_WriteAccumulatorBoolean(context, result);
}

void Script_ccowSetHeightMode(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    switch (*((const uint32_t *)((const uint32_t *)(params) + 1))) {
    case 0:
        break;
    case 1:
        ccowEnableCharaFlags(character, 0x80);
        break;
    case 2:
        ccowDisableCharaFlags(character, 0x80);
        break;
    }
}

void Script_ccowUnknown(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    if (!*((const uint32_t *)(rawParams))) {
        SCEN_WriteAccumulatorFloat(context, CCOW_ProcessGlobalGroundDropLimit(((const int32_t *)(rawParams))[1], ((const float *)(rawParams))[2]));
    } else {
        Character *character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
        SCEN_WriteAccumulatorFloat(context, CCOW_ProcessGroundDropLimit(character, ((const int32_t *)(rawParams))[1], ((const float *)(rawParams))[2]));
    }
#endif
}

void Script_UpdateCCOWCandidateObjects(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(CCOW_ControlCandidateObjects(character, ((int32_t)(((const uint32_t *)(params))[1])), ((const uint32_t *)(params))[2]))));
}

#if SHENMUE_IS_S1

void Script_KaidanSetY(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(params))[0]);
    ccowSetGroundYOffset(character, *((const float *)(((const uint32_t *)(params)) + 1)));
}

#endif

void Script_hmdlApplyScale(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    Character *character;
    if (!(character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)))))
        return;
    if (MOTM_HasComponent(character))
        return;
    CHAR_SetScale(character, *((const Vector3 *const *)((const uint32_t *)(params) + 1)));
#else
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    CHAR_SetScale(character, ((const Vector3 *)(((const uint32_t *)(params))[1])));
#endif
}

void Script_FaceEx(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
#if SHENMUE_IS_S1
    Character *character;
    if (!(character = SCEN_FindCharacterByFunctionId(context, words[0])))
        return;
    if (MOTM_HasComponent(character)) {
        FaceWork *face;
        if ((face = FACE_GetWork(character)))
            FACE_SetExpressionState(face, ((int32_t)(words[1])), ((int32_t)(words[2])), ((int32_t)(words[3])));
    }
#else
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    if (MOTM_HasComponent(character) && FACE_GetWork(character))
        FACE_UpdateExpression(character, ((int32_t)(words[1])), ((int32_t)(words[2])), ((int32_t)(words[3])));
#endif
}

void Script_FACE(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *character;
#if SHENMUE_IS_S1
    if (!(character = SCEN_FindCharacterByFunctionId(context, words[0])))
        return;
#else
    character = SCEN_FindCharacterByFunctionId(context, words[0]);
#endif
    if (MOTM_HasComponent(character))
        FACE_ApplyScriptMorph(character, ((int32_t)(words[1])), ((int32_t)(words[2])), ((int32_t)(words[3])));
}

void Script_CharHandlers(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
#if SHENMUE_IS_S1
    if (!character)
        return;
#endif
    if (((const int32_t *)(params))[1] == -1)
        mhndStartIdleHandProgram(character);
    else if (((const int32_t *)(params))[1] == -2)
        MHND_Initialize(character);
    else if (((const int32_t *)(params))[1] == -3)
        SCEN_WriteAccumulatorWord(context, mhndGetPoseStatus(character, ((const int32_t *)(params))[2]));
    else
        mhndApplyCharaHandPose(character, ((const int32_t *)(params))[1], ((const int32_t *)(params))[2], ((const int32_t *)(params))[3]);
}

void Script_SetImageModuleTaskDataFlag(ScenarioContext *context, void *params) {
    Character *character;
#if SHENMUE_IS_S1
    if ((character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)))) != nullptr)
        IMGM_SetRequestedImage(character, *((const int32_t *)((const uint32_t *)(params) + 1)));
#else
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    {
    ImageModuleWork *const image = ((ImageModuleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_IMGM))));
    image->requestedImage = ((uint8_t)(((const uint32_t *)(params))[1]));
    }
#endif
}

void Script_FACE_LCG(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    Character *character;
    if (!(character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)))))
        return;
    if (MOTM_HasComponent(character)) {
        FaceWork *const face = FACE_GetWork(character);
        if (face)
            FACE_SetBlinkState(&face->u.blink, ((uint8_t)(((const uint32_t *)(params))[1])), ((int16_t)(((const uint32_t *)(params))[2])), ((uint8_t)(((const uint32_t *)(params))[3])));
    }
#else
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    if (MOTM_HasComponent(character) && FACE_GetWork(character))
        FACE_SetLcgState(character, ((int32_t)(((const uint32_t *)(params))[1])), ((int32_t)(((const uint32_t *)(params))[2])), ((int32_t)(((const uint32_t *)(params))[3])));
#endif
}

void Script_FaceLookAtTargetUtils(ScenarioContext *context, void *params) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Vector3 zero;
    Character *character;
    zero.x = zero.y = zero.z = 0.0f;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    if (character) {
        const uint32_t *const target = &((const uint32_t *)(params))[2];
        switch (((const uint32_t *)(params))[1]) {
        case 0:
            FACE_SetLookTarget(character, 0, &zero, 16);
            break;
        case 1:
            FACE_SetLookTarget(character, 1, &zero, ((int32_t)(*target)));
            break;
        case 2:
            FACE_SetLookTarget(character, 2, ((const Vector3 *)(*target)), ((int32_t)(((const uint32_t *)(params))[3])));
            break;
        }
    }
#else
    Vector3 zero;
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    memset(&(zero), 0, sizeof(zero));
    switch (((const uint32_t *)(params))[1]) {
    case 0:
        FACE_SetLookTarget(character, 0, &zero, 16);
        break;
    case 1:
        FACE_SetLookTarget(character, 1, &zero, ((int32_t)(((const uint32_t *)(params))[2])));
        break;
    case 2:
        FACE_SetLookTarget(character, 2, ((const Vector3 *)(((const uint32_t *)(params))[2])), ((int32_t)(((const uint32_t *)(params))[3])));
        break;
    }
#endif
}

void Script_LoadHandMot(ScenarioContext *context, void *params) {
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(HND_RegisterMotion(((int32_t)(*((const uint32_t *)(params)))), ((shen_name)(((const uint32_t *)(params))[1])), ((const char *)(((const uint32_t *)(params))[2]))))));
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

void Script_ConfigHandMotionIK(ScenarioContext *context, void *params) {
    HandModelWork *const hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(params)))), ((int32_t)(((const uint32_t *)(params))[1])));
    if (hand) {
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

void Script_SetHandRootRotation(ScenarioContext *context, void *params) {
    Vector3i rotation;
    HandModelWork *const hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(params)))), ((int32_t)(((const uint32_t *)(params))[1])));
    if (hand) {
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
    HandModelWork *const hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(params)))), ((int32_t)(((const uint32_t *)(params))[1])));
    if (hand)
        HND_GetComposedRootRotation(hand, ((Vector3i *)(((const uint32_t *)(params))[2])));
}

void Script_SetHandEulerRotationMasked(ScenarioContext *context, void *params) {
    Vector3i rotation;
    HandModelWork *const hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(params)))), ((int32_t)(((const uint32_t *)(params))[1])));
    if (hand) {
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

void Script_SetHandMotionTargetChara(ScenarioContext *context, void *params) {
    HandModelWork *hand;
    if (!(hand = FindScenarioHand(context, ((shen_name)(*((const uint32_t *)(params)))), ((int32_t)(((const uint32_t *)(params))[1])))))
        return;
    HND_SetGripTarget(hand, SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(params))[2]));
}

void Script_SetCharaMotionPlaybackRate(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    if (!character)
        return;
#if SHENMUE_IS_S1
    {
    MotionInformationWork *motion;
#else
    {
    MotionInformationPrefix *motion;
#endif
    if ((motion = MOTN_getMOTM(character)) == nullptr) {
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        return;
    }
    {
#if MATCHING
        const float *const rate = ((const float *)(&((const uint32_t *)(*(&params)))[1]));
#else
        const float *const rate = ((const float *)(&((const uint32_t *)(params))[1]));
#endif
        motion->playbackRate = *rate;
#if SHENMUE_IS_S1
        motion->secondaryPlaybackRate = *rate;
#else
        motion->smoothedFrameDelta = *rate;
#endif
    }
}
}

void Script_PlayCharaMotion(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    MotionInformationWork *motion;
    if (!character)
        return;
    if (!(motion = MOTN_getMOTM(character))) {
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    } else {
        const float *value;
        MOTI_SetPendingAnimation(motion, ((uint16_t)(words[1])));
        motion->playbackRate = ((const float *)(words))[5];
        value = ((const float *)(&words[2]));
        if (*value > 0.0f)
            motion->scriptStartFrame = *value;
        else
            motion->scriptStartFrame = 0.0f;
        value = ((const float *)(&words[3]));
        if (*value > 0.0f) {
            motion->scriptEndFrame = *value;
        } else if (*value == 0.0f) {
            motion->scriptStartFrame = 0.0f;
            motion->scriptEndFrame = 0.0f;
        } else {
            motion->scriptEndFrame = 0.0f;
        }
        value = ((const float *)(&words[4]));
        if (*value > 0.0f)
            motion->forcedFrameTime = *value;
        else
            motion->forcedFrameTime = -1.0f;
    }
#else
    float first;
    float second;
    float third;
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    if (!character)
        return;
    {
    MotionInformationPrefix *motion;
    if ((motion = MOTN_getMOTM(character)) == nullptr) {
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        return;
    }
    MOTI_SetPendingAnimation(motion, ((uint16_t)(words[1])));
    motion->playbackRate = ((const float *)(words))[5];
    {
float *start = &(motion->frameAccumulator);
    float *end = &(motion->endFrame);
    float *forced = &(motion->startFrame);
    first = ((const float *)(words))[2];
    (*start) = first > 0.0f ? first : 0.0f;
    second = ((const float *)(words))[3];
    if (second > 0.0f) {
        (*end) = second;
    } else {
        if (second == 0.0f)
            (*start) = 0.0f;
        (*end) = 0.0f;
    }
    third = ((const float *)(words))[4];
    (*forced) = third > 0.0f ? third : -1.0f;

}
}
#endif
}

void Script_motmToggleFlags(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    if (!character)
        return;
#if SHENMUE_IS_S1
    {
    MotionInformationWork *motion;
#else
    {
    MotionInformationPrefix *motion;
#endif
    if ((motion = MOTN_getMOTM(character)) == nullptr) {
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    } else {
        switch (((const uint32_t *)(params))[1]) {
        case 0:
            break;
        case 1:
            MOTI_SetFlags(motion, ((const uint32_t *)(params))[2]);
            break;
        case 2:
            MOTI_ClearFlags(motion, ((const uint32_t *)(params))[2]);
            break;
        }
    }
}
}

void Script_IsCharaMotionFinished(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    SCEN_WriteAccumulatorWord(context, 0);
    if (!character)
        return;
#if SHENMUE_IS_S1
    {
    MotionInformationWork *motion;
#else
    {
    MotionInformationPrefix *motion;
#endif
    if ((motion = MOTN_getMOTM(character)) == nullptr) {
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    } else {
        SCEN_WriteAccumulatorWord(context, MOTI_IsAnimationComplete(motion));
    }
}
}

void Script_charaToggleMotEnabled(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(params))[0]);
    if (character)
        MOTM_SetActive(character, *((const int32_t *)((const uint32_t *)(params) + 1)));
}

void Script_GetCharaMotionRemainingFramesScaled(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    SCEN_WriteAccumulatorFloat(context, 0.0f);
    if (!character)
        return;
#if SHENMUE_IS_S1
    {
    MotionInformationWork *motion;
#else
    {
    MotionInformationPrefix *motion;
#endif
    if ((motion = MOTN_getMOTM(character)) == nullptr) {
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    } else {
        SCEN_WriteAccumulatorFloat(context, MOTI_GetCameraPresetMetric(motion));
    }
}
}

void Script_SetCharaLookAtPosition(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    if (character)
        SetCharaLookAtPosition(character, ((int32_t)(words[1])), ((const Vector3 *)(words[2])), ((int32_t)(words[3])));
}

void Script_SetLookPointDetails(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    if (character)
        SetLookPointDetails(character, ((int32_t)(words[1])), ((const Vector3 *)(words[2])), ((int32_t)(words[3])));
}

void Script_SetMotnFlag(ScenarioContext *context, void *params) {
#if SHENMUE_IS_S1
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    MotionInformationWork *motion;
    if (character) {
        if (!(motion = MOTN_getMOTM(character)))
            SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        else {
            motion->motionFlags |= 0x4000U;
            switch (*((const int32_t *)((const uint32_t *)(params) + 1))) {
            case 0:
                motion->activeBasePoseAnimIndex = 3;
                break;
            case 1:
                motion->activeBasePoseAnimIndex = 7;
                break;
            case 2:
                motion->activeBasePoseAnimIndex = 0;
                break;
            case 3:
                motion->activeBasePoseAnimIndex = 5;
                break;
            case -1:
            default:
                motion->motionFlags &= ~0x4000U;
                motion->activeBasePoseAnimIndex = 0;
                motion->headLookCurrentYaw = 0;
                motion->lookAtState = 0;
                motion->lookAtFlags = 0;
                break;
            }
        }
    }
#else
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    if (!character)
        return;
    {
    MotionInformationPrefix *motion;
    if ((motion = MOTN_getMOTM(character)) == nullptr) {
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        return;
    }
    motion->motionFlags |= 0x4000U;
    {
int32_t *basePose = &(motion->activeBasePoseAnimationIndex);
    switch (((int32_t)(*((const uint32_t *)((const uint32_t *)(params) + 1))))) {
    case 0:
        (*basePose) = 3;
        break;
    case 1:
        (*basePose) = 7;
        break;
    case 2:
        (*basePose) = 0;
        break;
    case 3:
        (*basePose) = 5;
        break;
    default:
        motion->motionFlags &= ~0x4000U;
        (*basePose) = 0;
        motion->headLookAngleBase = 0;
        motion->lookAtMode = 0;
        motion->headLookScratch[3] = 0;
        break;
    }

}
}
#endif
}

void Script_tmnmCheckState(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
#if SHENMUE_IS_S1
    if (!character) {
        context->stack->accumulator = 0;
        return;
    }
#endif
    if (character) {
        const TmnmWork *const work = TMNM_GetWork(character);
#if SHENMUE_IS_S1
        context->stack->accumulator = work->state == 2 ? 1U : 0U;
#else
        context->stack->accumulator = work->state == 2 ? 0xffffffffU : 0U;
#endif
    }
}

void Script_tmnmReset(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    if (character) {
        TmnmWork *const work = TMNM_GetWork(character);
        work->state = 0;
    }
}

void Script_scenCharaSubmitMoveTargetRequest(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    if (character)
        charaSubmitMoveRequest(character, ((const Vector3 *)(((const uint32_t *)(rawParams))[1])), ((const int32_t *)(rawParams))[2], ((const uint32_t *)(rawParams))[3],
#if SHENMUE_IS_S1
            ((const uint32_t *)(((const uint32_t *)(rawParams))[4])), -1.0f, 0);
#else
            ((const uint32_t *)(((const uint32_t *)(rawParams))[4])));
#endif
#endif
}

#if SHENMUE_IS_S1

void Script_charaSubmitMoveRequestEx(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    if (character)
        charaSubmitMoveRequest(character, ((const Vector3 *)(words[1])), ((int32_t)(words[2])), ((int32_t)(words[3])), ((const uint32_t *)(words[4])),
            ((const float *)(words))[5], 0);
}

#endif

void Script_IsMoveTargetRequestActive(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
    uint32_t result;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    if (character)
        result = charaHasMoveRequest(character);
    else
        result = 0;
    SCEN_WriteAccumulatorWord(context, result);
#endif
}

#if SHENMUE_IS_S1

void Script_GetCharaPos(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    if (character) {
        const int32_t mode = *((const int32_t *)((const uint32_t *)(params) + 1));
        if (!mode || mode == 1)
            charaCancelMoveRequest(character, mode);
    }
}

void Script_SetCharaMoveTargetEx(ScenarioContext *context, void *params) {
    uint32_t mode;
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    if (!character)
        return;
    mode = words[6];
    if (((int32_t)(mode)) < 0 && ((int32_t)(mode)) >= 7)
        return;
    if (mode == 1)
        charaSubmitMoveRequest(character, ((const Vector3 *)(words[1])), 0, 0, ((const uint32_t *)(words[4])), ((const float *)(words))[5], 1);
    else if (mode == 2)
        charaSubmitMoveRequest(character, ((const Vector3 *)(words[1])), ((int32_t)(words[2])), ((int32_t)(words[3])), nullptr, ((const float *)(words))[5], 2);
    else if (mode == 3)
        charaSubmitMoveRequest(character, ((const Vector3 *)(words[1])), ((int32_t)(words[2])), ((int32_t)(words[3])), ((const uint32_t *)(words[4])), ((const float *)(words))[5], 3);
    else
        charaSubmitMoveRequest(character, ((const Vector3 *)(words[1])), ((int32_t)(words[2])), ((int32_t)(words[3])), ((const uint32_t *)(words[4])), ((const float *)(words))[5], mode);
}

void Script_SetCharaXMPTMode(ScenarioContext *context, void *params) {
    uint32_t result;
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    if (character) {
        const int32_t mode = *((const int32_t *)((const uint32_t *)(params) + 1));
        if (mode < 0 || mode >= 7) {
            SCEN_WriteAccumulatorWord(context, 0);
            return;
        }
        result = charaIsActiveMode(character, mode);
    } else
        result = 0;
    SCEN_WriteAccumulatorWord(context, result);
}

#endif

void Script_SetCharaMoveTarget(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    if (character)
#if SHENMUE_IS_S1
        charaSubmitMoveRequest(character, ((const Vector3 *)(((const uint32_t *)(rawParams))[1])), ((const int32_t *)(rawParams))[2], ((const uint32_t *)(rawParams))[3], nullptr, -1.0f, 5);
#else
        charaSetupMotionSequence(character, ((const Vector3 *)(((const uint32_t *)(rawParams))[1])), ((const int32_t *)(rawParams))[2], ((const uint32_t *)(rawParams))[3]);
#endif
#endif
}

#if SHENMUE_IS_S1

void Script_SubmitCharaMoveTarget(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    if (character)
        charaSubmitMoveRequest(
            character, ((const Vector3 *)(words[1])), ((int32_t)(words[2])), ((int32_t)(words[3])), nullptr, ((const float *)(words))[4], 5);
}

#endif

void Script_GetCharaMoveStatus(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Character *character;
    uint32_t result;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    if (!character)
        result = 0;
    else
        result = charaIsActiveMode(character, 5);
    SCEN_WriteAccumulatorWord(context, result);
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    Character *character;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(character && charaHasMotionSequence(character) ? ((uint32_t)(1)) : ((uint32_t)(0)))));
#endif
}

#if SHENMUE_IS_S1

void Script_GetSetMotionScale(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    SCEN_WriteAccumulatorFloat(context, 1.0f);
    if (!character)
        return;
    {
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    if (!motion) {
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    } else {
        if (words[1] == 1)
            motion->currentMotionScale = ((const float *)(words))[2];
        else if (words[1] == 3)
            motion->targetMotionScale = ((const float *)(words))[2];
        if (words[1] == 0 || words[1] == 1)
            SCEN_WriteAccumulatorFloat(context, motion->currentMotionScale);
        else if (words[1] == 2 || words[1] == 3)
            SCEN_WriteAccumulatorFloat(context, motion->targetMotionScale);
    }
}
}

void Script_motiSetAngFlags(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    if (!character)
        return;
    {
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    if (!motion) {
        const MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    } else if (words[1] == 1) {
        motion->rootAngleFlags |= 0x1000000U;
    } else if (words[1] == 0) {
        motion->rootAngleFlags &= ~0x1000000U;
    }
}
}

void Script_SetBaseMotionScale(ScenarioContext *context, void *params) {
    MotionInformationWork *motion;
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    if (!character)
        return;
    if (!(motion = MOTN_getMOTM(character))) {
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        return;
    }
    motion->baseMotionScale = *((const float *)(((const uint32_t *)(params)) + 1));
    if (motion->baseMotionScale > 1.0f)
        motion->baseMotionScale = 1.0f;
    else if (motion->baseMotionScale < 0.0f)
        motion->baseMotionScale = 0.0f;
}

void Script_motDetailFlagUtil(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    if (character) {
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    if (!motion)
        SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    else if (((const uint32_t *)(params))[1])
        SCEN_WriteAccumulatorWord(context, motion->contactIKEnabled);
    else
        motion->contactIKEnabled = ((const uint32_t *)(params))[2];
}
}

#endif

void Script_CopyAndModifyChid(ScenarioContext *unused, void *params) {
    MDLM_RemoveRecord(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->modelLoaderTask, ((const char *)(*((const uint32_t *)(params)))));
}

void Script_clmdSetFlags(ScenarioContext *context, void *params) {
    Character *character;
    if (!(character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)))))
        return;
    CHAR_SetAttachedControlFlags(character, ((uint8_t)(((const uint32_t *)(params))[1])), ((int32_t)(((const uint32_t *)(params))[2])));
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const SHEN_ARRAY(uint16_t, 8, kDefaultTurnAnimationIds) = {670, 672, 674, 677, 684, 682, 680, 89};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const SHEN_ARRAY(uint32_t, 7, kTurnAnimationYawOffsets) = {8192, 16384, 24576, 32768, 40960, 49152, 57344};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void UI_SetCashOverlayState(uint8_t state) {
    g_cashOverlayState = state;
}
#endif
