#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/arguments_dc.h"

#include <mathf.h>

void Script_wmptUtils(ScenarioContext *context, void *rawParams) {
    Vector3 position;
    Vector3i rotation;
    uint32_t animationId;
    int32_t animationFrames;
    int32_t wholeFrames;
    Vector3 rootEnd;
    Vector3 rootReference;
    float remainingFrames;
    Vector3 next;
    SCRIPT_ARGS_DECLARE(arguments, context, rawParams);
    SCRIPT_ARGS_INIT(arguments, context, rawParams);
    {
Character *const character = SCEN_FindCharacterByFunctionId(context, SCRIPT_ARGS_WORD(arguments, 0));
    SCRIPT_ARGS_RESULT(arguments, ((uint32_t)(0)));
    if (!character)
        return;

    CHAR_GetPosition(character, &position);

    CHAR_GetWorldRotation(character, &rotation);
    {
MotionInformationPrefix *const motion = MOTN_getMOTM(character);
    if (!motion) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    animationId = SCRIPT_ARGS_WORD(arguments, 2);
    animationFrames = MOTN_GetFrameCountFromAnimId(((uint16_t)(animationId)));
    wholeFrames = ((int32_t)(SHEN_FLOOR(((float)(animationFrames)) / motion->playbackRate)));

    MOTN_ReadRootPositionAtFrame_Vector3Ptr(((uint16_t)(animationId)), motion->basePoseTemplateIndex, ((float)(wholeFrames)) * motion->playbackRate, &rootEnd);
    {
const Vector3 *const target = SCRIPT_ARGS_POINTER(Vector3, arguments, 1);

    if (motion->pendingAnimationId == animationId) {
        int32_t frameCount;
        const float targetX = target->x - position.x;
        const float targetZ = target->z - position.z;
        const float targetDistance = SHEN_SQRT(targetX * targetX + targetZ * targetZ);
        const float rootDistance = SHEN_SQRT(rootEnd.x * rootEnd.x + rootEnd.z * rootEnd.z);
        if (SHEN_FABS(targetDistance - rootDistance) < kMotionTargetDistanceTolerance)
            motion->remainingTargetMotionCycles = 1;
        else
            motion->remainingTargetMotionCycles = ((int32_t)(SHEN_CEIL(targetDistance / rootDistance)));
        MOTN_ReadRootPositionAtStart(((uint16_t)(animationId)), motion->basePoseTemplateIndex, &rootReference);
        frameCount = MOTN_GetFrameCountFromAnimId(((uint16_t)(animationId)));
        {
const int32_t frames = ((int32_t)(((uint32_t)(frameCount)) * ((uint32_t)(motion->remainingTargetMotionCycles))));
        remainingFrames = ((float)(frames));
    
}
} else if (motion->currentAnimationId == animationId) {
        int32_t frameCount;
        if (motion->motionFlags & 2U)
            motion->remainingTargetMotionCycles = ((int32_t)(((uint32_t)(motion->remainingTargetMotionCycles)) - 1U));
        MOTN_ReadRootPositionAtFrame_Vector3Ptr(((uint16_t)(animationId)), motion->basePoseTemplateIndex, motion->cameraPresetMetric, &rootReference);
        frameCount = MOTN_GetFrameCountFromAnimId(((uint16_t)(animationId)));
        {
const int32_t frames = ((int32_t)(((uint32_t)(frameCount)) * ((uint32_t)(motion->remainingTargetMotionCycles))));
        remainingFrames = ((float)(frames)) - motion->cameraPresetMetric;
    
}
} else {
        SCRIPT_ARGS_RESULT(arguments, ((uint32_t)(0)));
        return;
    }
    if (!(remainingFrames > 0.0f)) {
        SCRIPT_ARGS_RESULT(arguments, ((uint32_t)(0)));
        return;
    }
    rootEnd.x *= ((float)(motion->remainingTargetMotionCycles));
    rootEnd.z *= ((float)(motion->remainingTargetMotionCycles));
    rootEnd.x -= rootReference.x;
    rootEnd.z -= rootReference.z;
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    Matrix4x4_preTranslate(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
    Matrix4x4_TransformPoint(&(rootEnd), &(rootEnd));
    Matrix4x4_Pop(1);

    next.x = SHEN_FMA(motion->playbackRate, (target->x - rootEnd.x) / remainingFrames, position.x);
    next.y = position.y;
    next.z = SHEN_FMA(motion->playbackRate, (target->z - rootEnd.z) / remainingFrames, position.z);
    CHAR_SetWorldPosition(character, &next);
    SCRIPT_ARGS_RESULT(arguments, ((int32_t)(remainingFrames - 1.0f)));

}

}

}
}

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/scen_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/motion_sequence_dc.h"

void Script_wmptUtils(ScenarioContext *context, void *params) {
    uint32_t result = 1;
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    const MotionInformationWork *motion;
    SCEN_WriteAccumulatorWord(context, 0);
    if (character) {
        motion = MOTN_getMOTM(character);
        if (!motion) {
            SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        } else {
            if (((const uint32_t *)(params))[2] == motion->pendingAnimId)
                WMPT_Request(character, (const Vector3 *)(((const uint32_t *)(params))[1]), ((const uint32_t *)(params))[2], -1.0f);
            else if (!WMPT_IsActive(character))
                result = 0;
            SCEN_WriteAccumulatorWord(context, result);
        }
    }
}

#endif
