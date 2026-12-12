#include "shenmue_dc.h"
#include "s1/event_camera_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/came_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#else
#include "s1/task/scen/scen_dc.h"
#endif

ScriptAuthorCameraSequence g_scriptAuthorSequence = SHEN_ZERO;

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

void Script_RunAuthorAndSetState(ScenarioContext *context, void *rawParams) {
    const uint32_t *const parameters = ((const uint32_t *)(rawParams));
    CAME_BuildScriptAuthorSequence(parameters);
    SetNewAuthorGameState(14);
    StartAnimatedCamera(&g_scriptAuthorSequence, SCEN_FindCharacterByFunctionId(context, parameters[8]), SCEN_FindCharacterByFunctionId(context, parameters[9]));
}

#endif
