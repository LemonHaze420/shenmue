#include "shenmue_dc.h"
#include "s1/event_camera_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/came_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scen/commands_camera_dc.inc"
#else
#include "s1/task/scen/scen_dc.h"
#endif

ScriptAuthorCameraSequence g_scriptAuthorSequence = SHEN_ZERO;

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void CAME_BuildScriptAuthorSequence(const uint32_t *parameters) {
    Vector3 position;
    ScriptAuthorCameraSequence *sequence = &g_scriptAuthorSequence;
    sequence->flags = parameters[0] | ASF_USE_ZANGLE_ANIMATION;
    if (!parameters[2]) {
        sequence->flags |= ASF_USE_CURRENT_POSITION_1;
    } else {
        sequence->eyeX.values[0] = ((const Vector3 *)parameters[2])->x;
        sequence->eyeY.values[0] = ((const Vector3 *)parameters[2])->y;
        sequence->eyeZ.values[0] = ((const Vector3 *)parameters[2])->z;
    }
    if (!parameters[3]) {
        CAME_GetEyePosition(&position);
        sequence->eyeX.values[1] = position.x;
        sequence->eyeY.values[1] = position.y;
        sequence->eyeZ.values[1] = position.z;
    } else {
        sequence->eyeX.values[1] = ((const Vector3 *)parameters[3])->x;
        sequence->eyeY.values[1] = ((const Vector3 *)parameters[3])->y;
        sequence->eyeZ.values[1] = ((const Vector3 *)parameters[3])->z;
    }
    if (!parameters[4]) {
        sequence->flags |= ASF_USE_CURRENT_POSITION_2;
    } else {
        sequence->targetX.values[0] = ((const Vector3 *)parameters[4])->x;
        sequence->targetY.values[0] = ((const Vector3 *)parameters[4])->y;
        sequence->targetZ.values[0] = ((const Vector3 *)parameters[4])->z;
    }
    if (!parameters[5]) {
        CAME_GetTargetPosition(&position);
        sequence->targetX.values[1] = position.x;
        sequence->targetY.values[1] = position.y;
        sequence->targetZ.values[1] = position.z;
    } else {
        sequence->targetX.values[1] = ((const Vector3 *)parameters[5])->x;
        sequence->targetY.values[1] = ((const Vector3 *)parameters[5])->y;
        sequence->targetZ.values[1] = ((const Vector3 *)parameters[5])->z;
    }
    if (parameters[6])
        sequence->flags |= ASF_UNIT_COEFFICIENT_1 | ASF_UNIT_COEFFICIENT_2;

    sequence->eyeX.keyCount = 2;
    sequence->eyeY.keyCount = 2;
    sequence->eyeZ.keyCount = 2;
    sequence->eyeX.times[0] = 0.0f;
    sequence->eyeY.times[0] = 0.0f;
    sequence->eyeZ.times[0] = 0.0f;
    sequence->eyeX.slopes[0] = 0.0f;
    sequence->eyeY.slopes[0] = 0.0f;
    sequence->eyeZ.slopes[0] = 0.0f;
    sequence->eyeX.times[1] = ((const float *)parameters)[1];
    sequence->eyeY.times[1] = ((const float *)parameters)[1];
    sequence->eyeZ.times[1] = ((const float *)parameters)[1];
    sequence->eyeX.slopes[1] = 0.0f;
    sequence->eyeY.slopes[1] = 0.0f;
    sequence->eyeZ.slopes[1] = 0.0f;

    sequence->targetX.keyCount = 2;
    sequence->targetY.keyCount = 2;
    sequence->targetZ.keyCount = 2;
    sequence->targetX.times[0] = 0.0f;
    sequence->targetY.times[0] = 0.0f;
    sequence->targetZ.times[0] = 0.0f;
    sequence->targetX.slopes[0] = 0.0f;
    sequence->targetY.slopes[0] = 0.0f;
    sequence->targetZ.slopes[0] = 0.0f;
    sequence->targetX.times[1] = ((const float *)parameters)[1];
    sequence->targetY.times[1] = ((const float *)parameters)[1];
    sequence->targetZ.times[1] = ((const float *)parameters)[1];
    sequence->targetX.slopes[1] = 0.0f;
    sequence->targetY.slopes[1] = 0.0f;
    sequence->targetZ.slopes[1] = 0.0f;

    sequence->roll.keyCount = 2;
    sequence->roll.times[0] = 0.0f;
    sequence->roll.values[0] = 0.0f;
    sequence->roll.slopes[0] = 0.0f;
    sequence->roll.times[1] = ((const float *)parameters)[1];
    sequence->roll.values[1] = 0.0f;
    sequence->roll.slopes[1] = 0.0f;

    if (parameters[7]) {
        sequence->flags |= ASF_USE_FOV_ANIMATION | ASF_USE_CURRENT_PERSPECTIVE;
        sequence->fov.keyCount = 2;
        sequence->fov.times[0] = 0.0f;
        sequence->fov.values[0] = 0.0f;
        sequence->fov.slopes[0] = 0.0f;
        sequence->fov.times[1] = ((const float *)parameters)[1];
        sequence->fov.values[1] = ((const float *)parameters)[7];
        sequence->fov.slopes[1] = 0.0f;
    }
}
#else
void CAME_BuildScriptAuthorSequence(const uint32_t *parameters) {
    float duration;
    int32_t index;
    Vector3 position;
    ScriptAuthorCameraSequence *sequence = &(g_scriptAuthorSequence);
    sequence->flags = parameters[0] | ASF_USE_ZANGLE_ANIMATION;
    if (!parameters[2]) {
        sequence->flags |= ASF_USE_CURRENT_POSITION_1;
    } else {
        const Vector3 *const position = ((const Vector3 *)(parameters[2]));
        sequence->channels[0].values[0] = position->x;
        sequence->channels[1].values[0] = position->y;
        sequence->channels[2].values[0] = position->z;
    }
    if (parameters[3])
        position = *((const Vector3 *)(parameters[3]));
    else
        CAME_GetEyePosition(&position);
    sequence->channels[0].values[1] = position.x;
    sequence->channels[1].values[1] = position.y;
    sequence->channels[2].values[1] = position.z;
    if (!parameters[4]) {
        sequence->flags |= ASF_USE_CURRENT_POSITION_2;
    } else {
        const Vector3 *const target = ((const Vector3 *)(parameters[4]));
        sequence->channels[3].values[0] = target->x;
        sequence->channels[4].values[0] = target->y;
        sequence->channels[5].values[0] = target->z;
    }
    if (parameters[5])
        position = *((const Vector3 *)(parameters[5]));
    else
        CAME_GetTargetPosition(&position);
    sequence->channels[3].values[1] = position.x;
    sequence->channels[4].values[1] = position.y;
    sequence->channels[5].values[1] = position.z;
    if (parameters[6])
        sequence->flags |= ASF_UNIT_COEFFICIENT_1 | ASF_UNIT_COEFFICIENT_2;
    duration = (*(const float *)&(parameters[1]));
    for (index = 0; index < 7; ++index) {
        ScriptAuthorCameraChannel *channel = &(sequence->channels[index]);
        channel->keyCount = 2;
        channel->times[0] = 0.0f;
        channel->times[1] = duration;
        channel->slopes[0] = 0.0f;
        channel->slopes[1] = 0.0f;
    }
    sequence->channels[6].values[0] = 0.0f;
    sequence->channels[6].values[1] = 0.0f;
    if (parameters[7]) {
        ScriptAuthorCameraChannel *channel;
        sequence->flags |= ASF_USE_FOV_ANIMATION | ASF_USE_CURRENT_PERSPECTIVE;
        channel = &(sequence->channels[7]);
        channel->keyCount = 2;
        channel->times[0] = 0.0f;
        channel->times[1] = duration;
        channel->values[0] = 0.0f;
        channel->values[1] = (*(const float *)&(parameters[7]));
        channel->slopes[0] = 0.0f;
        channel->slopes[1] = 0.0f;
    }
}
#endif

void Script_RunAuthorAndSetState(ScenarioContext *context, void *rawParams) {
    const uint32_t *const parameters = ((const uint32_t *)(rawParams));
    CAME_BuildScriptAuthorSequence(parameters);
    SetNewAuthorGameState(14);
    StartAnimatedCamera(&g_scriptAuthorSequence, SCEN_FindCharacterByFunctionId(context, parameters[8]), SCEN_FindCharacterByFunctionId(context, parameters[9]));
}

#endif
