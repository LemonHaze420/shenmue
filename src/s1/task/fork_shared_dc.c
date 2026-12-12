#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/fork_rider_dc.h"
#include "s1/task/fork_dc.h"
#include "s1/task/came_dc.h"
#include "s1/motion_dc.h"
#include <mathf.h>
#if SHENMUE_IS_DEMO
#include "s1/collision_dc.h"
#endif
#include "platform/dc/sdk_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/math_dc.h"

ForkliftWork *FLMW_GetWork(Character *character) {
    ForkliftWork *work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW))));
    return work;
}

void flmwApplyMotionDeltaToActor(Character *character) {
    Vector3 position;
    const ForkliftWork *const work = FLMW_GetWork(character);
    CHAR_SetLocalYaw(character, work->moveYaw);

    CHAR_GetLocalPosition(character, &position);
    position.x += work->moveDeltaX;
    position.z += work->moveDeltaZ;
    CHAR_SetLocalPosition(character, &position);
}

void flmwDetachChildChainPreserveWorldYaw(Character *character, ForkliftWork *work) {
    CharacterNode *node;
    int32_t yaw;
    Vector3 position;
    CHAR_GetPosition(character, &position);
    yaw = charaGetWorldYaw(character);
    node = CHAR_GetTransformNode(character);
    node->child = nullptr;
    CHAR_SetWorldPosition(character, &position);
    CHAR_SetWorldYaw(character, yaw);
}

int32_t flmwDistanceToGoal(Character *character, ForkliftWork *work, float *distance) {
    Vector3 position;
    CHAR_GetLocalPosition(character, &position);
    *distance = CalculatePlanarDistanceBetweenPoints(&position, &work->goalPosition);
    if (!(*distance > 1.0f))
        return 0;
    return 1;
}
#endif

void Script_vehiUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    int32_t result = -1;
    Character *character;
    if (((int32_t)(words[0])) <= 8 || ((int32_t)(words[0])) >= 12)
        character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, words[1]);
    switch (words[0]) {
    case 0:
        result = vehiAttachRiderToVehicle(character, CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, words[2]), ((int32_t)(words[3])));
        break;
    case 1:
        result = vehiDetachRiderFromVehicle(character);
        break;
    case 2:
        result = vehiSetRiderPoseMode(character, ((int32_t)(words[2])));
        break;
    case 3:
        result = vehiStartFollowPathFromScript(character, ((const Vector2 *)(words[2])), ((int32_t)(words[3])), ((int32_t)(words[4])));
        break;
    case 4:
        result = vehiSetMaximumSpeed(character, ((const float *)(words))[2]);
        break;
    case 5:
        result = vehiSetRideMotion(character, ((int32_t)(words[2])), words[3]);
        break;
    case 6:
        result = vehiSetDriveState(character, ((int32_t)(words[2])), ((const float *)(words))[3]);
        break;
    case 7:
        result = vehiGetDriveState(character);
        break;
    case 8:
        result = vehiSetCenterConstraint(character, ((int32_t)(words[2])));
        break;
    case 9:
        if (g_vehicleStayMountedOnStop)
            result = 0;
        break;
    case 10:
        if (g_vehicleMountAnimationActive)
            result = 0;
        break;
    case 11:
        *((float *)(words[1])) = vehiGetGauge();
        result = 0;
        break;
    case 12:
        result = vehiSetGaugeDecayTier(character, words[2]);
        LGHT_SetSelectionCapacity(0x18);
        break;
    case 13:
        result = vehiGetLienTransform(character, ((Vector3 *)(words[2])), ((Vector3i *)(words[3])));
        break;
    case 14:
        result = vehiRequestRideExit(character);
        break;
    case 15:
        result = vehiGetRoadEdgePosition(character, ((Vector3 *)(words[2])));
        break;
    case 16:
        result = vehiGetRoadEdgeContact(character);
        break;
    case 17:
        result = vehiGetShadowTransform(character, ((Vector3 *)(words[2])), ((Vector3i *)(words[3])));
        break;
    }
    SCEN_WriteAccumulatorWord(context, result);
#else
    int32_t mode;
    Character *character;
    int32_t result;
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    mode = ((int32_t)(words ? words[0] : 0));
    character = nullptr;
    if (mode < 9 || mode > (SHENMUE_IS_S1 ? 11 : 10)) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        character = CHID_Find(control->scenarioTask, (words ? words[1] : 0));
    }
    result = -1;
    switch (mode) {
    case 0: {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        result = vehiAttachRiderToVehicle(character, CHID_Find(control->scenarioTask, (words ? words[2] : 0)), ((int32_t)(words ? words[3] : 0)));
        break;
    }
    case 1:
        result = vehiDetachRiderFromVehicle(character);
        break;
    case 2:
        result = vehiSetRiderPoseMode(character, ((int32_t)(words ? words[2] : 0)));
        break;
    case 3:
        result = vehiStartFollowPathFromScript(character, ((const Vector2 *)(words ? words[2] : 0)), ((int32_t)(words ? words[3] : 0)), ((int32_t)(words ? words[4] : 0)));
        break;
    case 4:
        result = vehiSetMaximumSpeed(character, u32AsFloat(words ? words[2] : 0));
        break;
    case 5:
        result = vehiSetRideMotion(character, ((int32_t)(words ? words[2] : 0)), (words ? words[3] : 0));
        break;
    case 6:
        result = vehiSetDriveState(character, ((int32_t)(words ? words[2] : 0)), u32AsFloat(words ? words[3] : 0));
        break;
    case 7:
        result = vehiGetDriveState(character);
        break;
    case 8:
        result = vehiSetCenterConstraint(character, ((int32_t)(words ? words[2] : 0)));
        break;
    case 9:
        if (g_vehicleStayMountedOnStop)
            result = 0;
        break;
    case 10:
        if (g_vehicleMountAnimationActive)
            result = 0;
        break;
    }
    if (context && context->stack)
        context->stack->accumulator = ((uint32_t)(result));
#endif
}

void flmwAttachLoadActor(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Vector3 position;
    int32_t yaw;
    Character *const character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[0]);
    ForkliftWork *const work = FLMW_GetWork(character);
    if (work->attachedLoadState == 0) {
        work->attachedLoadState = 1;
        work->carriedLoad = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)((const uint32_t *)(rawParams) + 1)));
        {
            CharacterNode *const loadNode = CHAR_GetTransformNode(work->carriedLoad);
            CharacterNode *const characterNode = CHAR_GetTransformNode(character);
            CHAR_GetPosition(work->carriedLoad, &position);
            yaw = MOTM_GetWorldYaw(work->carriedLoad);
            loadNode->child = characterNode;
        }
        CHAR_SetWorldPosition(work->carriedLoad, &position);
        CHAR_SetWorldYaw(work->carriedLoad, yaw);
        if (CCOW_HasComponent(work->carriedLoad))
            ccowDisableCharaFlags(work->carriedLoad, 7);
        SCEN_WriteAccumulatorBoolean(context, 1);
    } else {
        SCEN_WriteAccumulatorBoolean(context, 0);
    }
#else
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    Character *const character = SCEN_FindCharacterByFunctionId(context, (words ? words[0] : 0));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW))));
    if (work->attachedLoadState != -1 || work->forkHeight > 0.0f) {
        if (context && context->stack)
            context->stack->accumulator = ((uint32_t)(((uint32_t)(0))));
        return;
    }
    work->attachedLoadState = SHENMUE_IS_S1 ? 1 : 0;
    work->carriedLoad = SCEN_FindCharacterByFunctionId(context, (words ? words[1] : 0));
    {
    CharacterNodePrefix *const loadNode = CHAR_GetTransformNode(work->carriedLoad);
    loadNode->transformLink = CHAR_GetTransformNode(character);
    {
const Vector3 local = {0.0f, 0.0f, -1.5f};
    CHAR_SetLocalPosition(work->carriedLoad, &local);
    CHAR_SetWorldYaw(work->carriedLoad, 0);
    if (CCOW_HasComponent(work->carriedLoad))
        ccowDisableCharaFlags(work->carriedLoad, 7);
    if (context && context->stack)
        context->stack->accumulator = ((uint32_t)(((uint32_t)(0xffffffffU))));
    
}
}
#endif
}

void flmwFinalizeLoadDetach(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    ForkliftWork *const work = FLMW_GetWork(character);
    if (work->attachedLoadState == 1) {
        if (CCOW_HasComponent(work->carriedLoad))
            ccowEnableCharaFlags(work->carriedLoad, 7);
        work->attachedLoadState = 0;
        flmwDetachChildChainPreserveWorldYaw(work->carriedLoad, work);
        SCEN_WriteAccumulatorBoolean(context, 1);
    } else {
        SCEN_WriteAccumulatorBoolean(context, 0);
    }
#else
    Vector3 position;
    int32_t yaw;
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    Character *const character = SCEN_FindCharacterByFunctionId(context, (words ? words[0] : 0));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW))));
    if (work->attachedLoadState != (SHENMUE_IS_S1 ? 1 : 0)) {
        if (context && context->stack)
            context->stack->accumulator = ((uint32_t)(((uint32_t)(0))));
        return;
    }
    if (CCOW_HasComponent(work->carriedLoad))
        ccowEnableCharaFlags(work->carriedLoad, 7);
    work->attachedLoadState = SHENMUE_IS_S1 ? 0 : -1;

    CHAR_GetPosition(work->carriedLoad, &position);
    yaw = charaGetWorldYaw(work->carriedLoad);
    CHAR_GetTransformNode(work->carriedLoad)->transformLink = nullptr;
    CHAR_SetWorldPosition(work->carriedLoad, &position);
    CHAR_SetWorldYaw(work->carriedLoad, yaw);
    if (context && context->stack)
        context->stack->accumulator = ((uint32_t)(((uint32_t)(0xffffffffU))));
#endif
}

void forkSetForkHeightTarget(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Character *const character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[0]);
    ForkliftWork *const work = FLMW_GetWork(character);
    work->forkHeightLerpDone = ((int8_t)(((const uint32_t *)(rawParams))[1]));
    work->previousForkHeight = work->forkHeight;
    if (((const uint32_t *)(rawParams))[1] == 0)
        work->targetForkHeight = 0.0009999999f;
    else if (((const uint32_t *)(rawParams))[1] == 1)
        work->targetForkHeight = 1.5f;
    else if (((const uint32_t *)(rawParams))[1] == 2)
        work->targetForkHeight = 1.8f;
    if (work->forkHeight == work->targetForkHeight) {
        work->forkHeightLerpDone = -1;
        SCEN_WriteAccumulatorBoolean(context, 0);
    } else {
        SCEN_WriteAccumulatorBoolean(context, 1);
    }
#else
    bool pending;
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    Character *const character = SCEN_FindCharacterByFunctionId(context, (words ? words[0] : 0));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW))));
    work->forkHeightLerpDone = ((int8_t)((words ? words[1] : 0)));
    work->previousForkHeight = work->forkHeight;
    switch ((words ? words[1] : 0)) {
    case 0:
        work->targetForkHeight = SHENMUE_IS_S1 ? 0.0009999999f : 0.0f;
        break;
    case 1:
        work->targetForkHeight = 1.5f;
        break;
    case 2:
        work->targetForkHeight = 1.8f;
        break;
    }
    pending = work->forkHeight != work->targetForkHeight;
    if (!pending)
        work->forkHeightLerpDone = -1;
    if (context && context->stack)
        context->stack->accumulator = ((uint32_t)(pending ? ((uint32_t)(0xffffffffU)) : ((uint32_t)(0))));
#endif
}

void forkUpdateForkHeightLerp(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    ForkliftWork *const work = FLMW_GetWork(character);
    if (work->forkHeightLerpDone < 0) {
        work->forkHeight = work->targetForkHeight;
        SCEN_WriteAccumulatorBoolean(context, 0);
    } else {
        if (work->forkHeight == work->targetForkHeight)
            work->forkHeightLerpDone = -1;
        else if (work->targetForkHeight > work->previousForkHeight)
            flmwRaiseForkHeightTowardTarget(context, work, work->targetForkHeight);
        else
            flmwLowerForkHeightTowardTarget(context, work, work->targetForkHeight);
        if (work->forkHeightLerpDone >= 0) {
            SCEN_WriteAccumulatorBoolean(context, 1);
        } else {
            work->forkHeight = work->targetForkHeight;
            SCEN_WriteAccumulatorBoolean(context, 0);
        }
    }
#else
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    Character *const character = SCEN_FindCharacterByFunctionId(context, (words ? words[0] : 0));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW))));
    if (work->forkHeightLerpDone < 0) {
        work->forkHeight = work->targetForkHeight;
        if (context && context->stack)
            context->stack->accumulator = ((uint32_t)(((uint32_t)(0))));
        return;
    }
    if (work->forkHeight == work->targetForkHeight)
        work->forkHeightLerpDone = -1;
    else if (work->targetForkHeight > work->previousForkHeight)
        flmwRaiseForkHeightTowardTarget(context, work, work->targetForkHeight);
    else
        flmwLowerForkHeightTowardTarget(context, work, work->targetForkHeight);
    if (work->forkHeightLerpDone < 0) {
        work->forkHeight = work->targetForkHeight;
        if (context && context->stack)
            context->stack->accumulator = ((uint32_t)(((uint32_t)(0))));
    } else {
        if (context && context->stack)
            context->stack->accumulator = ((uint32_t)(((uint32_t)(0xffffffffU))));
    }
#endif
}

#if SHENMUE_IS_DEMO
void forkSetForkHeightStepRate(ScenarioContext *context, void *rawParams) {
#else
void Script_forkSetForkHeightStepRate(ScenarioContext *context, void *rawParams) {
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    {
Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, COMPONENT_FLMW)));
    work->forkHeightStepRate = ((const uint32_t *)(rawParams))[2] == 0 ? ((const float *)(rawParams))[1] : 0.05f;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
}
#endif
}

void forkAttachLoadActor(ScenarioContext *context, void *rawParams) {
    float distance;
    const uint32_t *const words = ((const uint32_t *)(rawParams));

#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    ForkliftWork *const work = FLMW_GetWork(character);
    work->goalPosition.x = ((const Vector3 *)(words[1]))->x;
    work->goalPosition.z = ((const Vector3 *)(words[1]))->z;
    work->goalDriveMode = ((uint8_t)(words[3]));
    if ((int8_t)work->goalDriveMode == 10) {
        work->goalDriveSpeedStep = ((const float *)(words))[2];
        work->driveSpeed = 0.0f;
    } else if ((int8_t)work->goalDriveMode != 11) {
        work->driveSpeed = ((const float *)(words))[2];
    }
    work->stopOnGoalArrival = ((int8_t)(words[4]));
    SCEN_WriteAccumulatorBoolean(context, flmwDistanceToGoal(character, work, &distance));
#else
    Character *const character = SCEN_FindCharacterByFunctionId(context, (words ? words[0] : 0));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW))));
    const Vector3 *const goal = ((const Vector3 *)(words ? words[1] : 0));
    work->goalPosition.x = goal->x;
    work->goalPosition.z = goal->z;
    work->goalDriveMode = ((uint8_t)((words ? words[3] : 0)));
    work->goalDriveSpeedStep = u32AsFloat(words ? words[2] : 0);
    if (work->goalDriveMode == 0)
        work->driveSpeed = u32AsFloat(words ? words[2] : 0);
    work->stopOnGoalArrival = ((int8_t)((words ? words[4] : 0)));

    if (context && context->stack)
        context->stack->accumulator = ((uint32_t)(flmwDistanceToGoal(character, work, &distance) ? ((uint32_t)(0xffffffffU)) : ((uint32_t)(0))));
#endif
}

void forkSetSoundBankDetails(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    ForkliftWork *const work = FLMW_GetWork(SCEN_FindCharacterByFunctionId(context, words[0]));
    if (!work->visualOwner)
        return;
    if (CCOW_HasComponent(work->visualOwner))
        ccowEnableCharaFlags(work->visualOwner, 7);
    flmwDetachChildChainPreserveWorldYaw(work->visualOwner, work);
    if (work->ownerCharacter == kForkliftPlayerId) {
        CHAR_GetTransformNode(SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->helperActorId0)))->child = nullptr;
        CHAR_GetTransformNode(SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->helperActorId1)))->child = nullptr;
        work->helperActorId1 = 0;
        work->helperActorId0 = 0;
        CAME_SetHeightClampBlend(1.0f, 0);
        if (work->forwardSoundBankId >= 0)
            ReleaseEnvironmentAicaBank(work->forwardSoundBankId);
        if (work->reverseSoundBankId >= 0)
            ReleaseEnvironmentAicaBank(work->reverseSoundBankId);
        work->reverseSoundBankId = -1;
        work->forwardSoundBankId = -1;
        g_flmwPlayerDriveActive = 0;
        g_flmwForwardInputPressed = 0;
    }
    work->visualOwner = nullptr;
    work->ownerCharacter = 0;
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    {
Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, COMPONENT_FLMW)));
    if (!work->visualOwner)
        return;
    if (CCOW_HasComponent(work->visualOwner))
        ccowEnableCharaFlags(work->visualOwner, 7);
    {
CharacterNodePrefix *const node = CHAR_GetTransformNode(work->visualOwner);
    Vector3 position;
    CHAR_GetPosition(work->visualOwner, &position);
    {
const int32_t yaw = MOTM_GetWorldYaw(character);
    node->transformLink = nullptr;
    CHAR_SetWorldPosition(work->visualOwner, &position);
    CHAR_SetWorldYaw(work->visualOwner, yaw);
    if (work->ownerCharacter == kForkliftPlayerId) {
        CHAR_GetTransformNode(SCEN_FindCharacterByFunctionId(context, (work->helperActorId0)))->transformLink = nullptr;
        CHAR_GetTransformNode(SCEN_FindCharacterByFunctionId(context, (work->helperActorId1)))->transformLink = nullptr;
        work->helperActorId1 = 0;
        work->helperActorId0 = 0;
    }
    work->visualOwner = nullptr;
    work->ownerCharacter = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
}
#endif
}

void flmwSetFollowerLoadIdList(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    ForkliftWork *const work = FLMW_GetWork(SCEN_FindCharacterByFunctionId(context, words[0]));
    uint32_t replaced = 0;
    int32_t count = replaced;
    int32_t index;
    shen_name *ids;
    do
        ++count;
    while (words[count] != kForkliftNoFollowerId);
    if (work->followerLoadIds != ((shen_name *)(kForkliftNoFollowerId))) {
        HLib_FreeTaskDataDefault(((TaskData *)(work->followerLoadIds)));
        ++replaced;
    }
    ids = ((shen_name *)(HLib_AllocHeapMemBlock(((uint32_t)(count)) * sizeof(shen_name), SHEN_NAME_VALUE(FORKLIFT_LOAD_IDS))));
    work->followerLoadIds = ids;
    {
    const uint32_t *source = &words[1];
    for (index = 0; index < count - 1; ++index)
        ids[index] = ((shen_name)(*source++));
    }
    ids[count - 1] = ((shen_name)(kForkliftNoFollowerId));
    SCEN_WriteAccumulatorWord(context, replaced);
#else
    int32_t terminator;
    bool replaced;
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    Character *const character = SCEN_FindCharacterByFunctionId(context, (words ? words[0] : 0));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW))));
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    terminator = 0;
    do {
        ++terminator;
    } while (params[terminator] != kForkliftNoFollowerId);
    replaced = work->followerLoadIds != kForkliftNoFollowerList;
    if (replaced)
        HLib_FreeTaskDataDefault(((TaskData *)(work->followerLoadIds)));
    {
    shen_name *const ids = ((shen_name *)(HLib_AllocHeapMemBlock(((uint32_t)(terminator)) * sizeof(shen_name), SHEN_NAME_VALUE(FORKLIFT_LOAD_IDS))));
    work->followerLoadIds = ids;
    {
    int32_t index = 0;
    for (; index < terminator - 1; ++index)
        ids[index] = ((shen_name)(params[index + 1]));
    }
    ids[terminator - 1] = ((shen_name)(kForkliftNoFollowerId));
    if (context && context->stack)
        context->stack->accumulator = ((uint32_t)(replaced));
    }
#endif
}

void flmwFreeFollowerLoadIds(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    ForkliftWork *const work = FLMW_GetWork(character);
    if (work->followerLoadIds != ((shen_name *)(kForkliftNoFollowerId))) {
        HLib_FreeTaskDataDefault(((TaskData *)(work->followerLoadIds)));
        work->followerLoadIds = ((shen_name *)(kForkliftNoFollowerId));
    }
#else
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    Character *const character = SCEN_FindCharacterByFunctionId(context, (words ? words[0] : 0));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW))));
    if (work->followerLoadIds != kForkliftNoFollowerList) {
        HLib_FreeTaskDataDefault(((TaskData *)(work->followerLoadIds)));
    }
#endif
}

void flmwSetInputMask(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)rawParams));
    ForkliftWork *const work = FLMW_GetWork(character);
    work->inputMask = ~((const uint32_t *)(rawParams))[1];
#else
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    Character *const character = SCEN_FindCharacterByFunctionId(context, (words ? words[0] : 0));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW))));
    work->inputMask = ~(words ? words[1] : 0);
#endif
}

void flmwForkliftUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    switch (((int32_t)((const uint32_t *)(rawParams))[0])) {
    case FLMW_MODE_RETURN_ARG:
        SCEN_WriteAccumulatorFloat(context, ((const float *)(rawParams))[1]);
        return;
    case FLMW_MODE_SET_GLOBAL_FLAG:
        g_flmwPlayerDriveActive = 1;
        return;
    case FLMW_MODE_CLEAR_GLOBAL_FLAGS:
        g_flmwPlayerDriveActive = 0;
        g_flmwForwardInputPressed = 0;
        return;
    case FLMW_MODE_GET_GLOBAL_FLAG:
        SCEN_WriteAccumulatorWord(context, g_flmwPlayerDriveActive);
        return;
    case FLMW_MODE_CLEAR_FOLLOWER_SNAPSHOT:
        {
            uint32_t index;
            for (index = 0; index < sizeof(g_flmwFollowerLoadSnapshots) / sizeof(g_flmwFollowerLoadSnapshots[0]); ++index)
                g_flmwFollowerLoadSnapshots[index].position.y = -1000.0f;
        }
        return;
    }
    {
    Character *const character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[0]);
    ForkliftWork *const work = FLMW_GetWork(character);
    switch (((int32_t)((const uint32_t *)(rawParams))[1])) {
    case FORK_CMD_SOUND_CONTROL:
        if (((const uint32_t *)(rawParams))[2] == 0) {
            g_flmwGlobalAicaBankId = ((int16_t)(ExecuteAICACommand_Wrapper(0x402)));
            if (g_flmwGlobalAicaBankId >= 0)
                shenExecuteAICACommand(0x10a5, g_flmwGlobalAicaBankId, 0x7f);
        } else if (((const uint32_t *)(rawParams))[2] == 1) {
            if (g_flmwGlobalAicaBankId >= 0)
                ReleaseEnvironmentAicaBank(g_flmwGlobalAicaBankId);
            g_flmwGlobalAicaBankId = -1;
        } else if (((const uint32_t *)(rawParams))[2] == 2) {
            flmwUpdateGlobalSoundFromForkliftState(context);
        } else if (((const uint32_t *)(rawParams))[2] == 3) {
            if (g_flmwGlobalAicaBankId >= 0)
                shenExecuteAICACommand(0x10a5, g_flmwGlobalAicaBankId, ((const uint32_t *)(rawParams))[3]);
        } else if (((const uint32_t *)(rawParams))[2] == 4) {
            if (work->forwardSoundBankId >= 0 && work->reverseSoundBankId >= 0) {
                shenExecuteAICACommand(0xa6, work->forwardSoundBankId, 4);
                shenExecuteAICACommand(0xa6, work->reverseSoundBankId, 0);
            }
        }
        return;
    case FORK_CMD_CALC_START_LINE_CROSSING_TIME:
        SCEN_WriteAccumulatorFloat(context, normalizeDifference(((const float *)((const uint32_t *)(rawParams))[2]), ((const float *)((const uint32_t *)(rawParams))[3])));
        return;
    case FORK_CMD_UPDATE_PROXIMITY_STATE:
        flmwUpdateForkliftProximityState(context);
        return;
    case FORK_CMD_DISTANCE_TO_POINT_LIST_SQ:
        SCEN_WriteAccumulatorFloat(context, flmwDistanceToPointListSquared(character, ((const Vector2 *)((const uint32_t *)(rawParams))[2])));
        return;
    case FORK_CMD_FIND_NEAREST_POINT_INDEX:
        SCEN_WriteAccumulatorWord(context, FindNearestPointIndex(character, ((int32_t)((const uint32_t *)(rawParams))[2]), ((int32_t)((const uint32_t *)(rawParams))[3]), ((const Vector2 *)((const uint32_t *)(rawParams))[4])));
        return;
    case FORK_CMD_GET_REGION_INDEX:
        SCEN_WriteAccumulatorWord(context, ((int32_t)(((int8_t)(flmwGetRegionIndex(character))))));
        return;
    case FORK_CMD_SET_GOAL_SPEED_STEP:
        work->goalDriveSpeedStep = ((const float *)(((const uint32_t *)(rawParams))))[2];
        return;
    case FORK_CMD_SET_INTERACTION_PROFILE:
        work->interactionProfile = ((uint8_t)(((const uint32_t *)(rawParams))[2]));
        return;
    case FORK_CMD_CALC_ANGLE_BETWEEN_POINTS:
        SCEN_WriteAccumulatorWord(context, CalculateAngleBetweenPoints(character, ((int32_t)((const uint32_t *)(rawParams))[2]), ((int32_t)((const uint32_t *)(rawParams))[3]), ((const Vector2 *)((const uint32_t *)(rawParams))[4])));
        return;
    case FORK_CMD_HIDE_HELPER_ACTORS:
        flmwSetActorVisibility(context, SHEN_NAME_VALUE(work->helperActorId0), 0);
        flmwSetActorVisibility(context, SHEN_NAME_VALUE(work->helperActorId1), 0);
        return;
    case FORK_CMD_CLEAR_SAVED_LOAD_STATE:
        g_flmwSavedLoadSequencePhase = -1;
        return;
    case FORK_CMD_RESTORE_LOAD_STATE:
        if (g_flmwSavedLoadSequencePhase < 0) {
            work->loadSequencePhase = 0;
            work->forkHeight = 0.0009999999f;
            SCEN_WriteAccumulatorWord(context, ((uint32_t)(0)));
        } else {
            CHAR_SetWorldPosition(character, &g_flmwSavedForkliftPosition);
            CHAR_SetWorldYaw(character, g_flmwSavedForkliftYaw);
            work->loadSequencePhase = ((uint8_t)(g_flmwSavedLoadSequencePhase));
            work->forkHeight = work->loadSequencePhase == 0 ? 0.0009999999f : work->loadSequencePhase == 2 ? 1.8f : 1.5f;
            if (SHEN_NAME_VALUE(g_flmwSavedLoadId)) {
                Character *const load = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(g_flmwSavedLoadId));
                CHAR_SetWorldPosition(load, &g_flmwSavedLoadPosition);
                CHAR_SetWorldYaw(load, g_flmwSavedLoadYaw);
                work->pendingLoadCandidateId = g_flmwSavedLoadId;
                forkAttachSelectedLoad(context, character, work);
            }
            SCEN_WriteAccumulatorWord(context, ((uint32_t)(1)));
        }
        return;
    case FORK_CMD_SAVE_LOAD_STATE:
        CHAR_GetPosition(character, &g_flmwSavedForkliftPosition);
        g_flmwSavedLoadId = work->attachedLoadId;
        g_flmwSavedForkliftYaw = charaGetWorldYaw(character);
        g_flmwSavedLoadSequencePhase = ((int8_t)(work->loadSequencePhase));
        if (work->carriedLoad) {
            CHAR_GetPosition(work->carriedLoad, &g_flmwSavedLoadPosition);
            g_flmwSavedLoadYaw = charaGetWorldYaw(work->carriedLoad);
        }
        return;
    case FORK_CMD_GET_ATTACHED_LOAD_ID:
        SCEN_WriteAccumulatorWord(context, SHEN_NAME_VALUE(work->attachedLoadId));
        return;
    case FORK_CMD_ENGINE_BANK_ENABLE:
        if (((int32_t)((const uint32_t *)(rawParams))[2]) >= 0) {
            int32_t volume;
            work->engineEnabledFrames = ((uint8_t)(((const uint32_t *)(rawParams))[2]));
            volume = work->engineEnabledFrames ? 0x14 : 0;
            shenExecuteAICACommand(0x40a5, work->forwardSoundBankId, volume);
            shenExecuteAICACommand(0x40a5, work->reverseSoundBankId, volume);
        } else {
            SCEN_WriteAccumulatorWord(context, ((int32_t)(((int8_t)(work->engineEnabledFrames)))));
        }
        return;
    case FORK_CMD_SET_ENGINE_AUDIO_VOLUME:
        if (work->forwardSoundBankId >= 0)
            shenExecuteAICACommand(0x10a5, work->forwardSoundBankId, ((const uint32_t *)(rawParams))[2]);
        if (work->reverseSoundBankId >= 0)
            shenExecuteAICACommand(0x10a5, work->reverseSoundBankId, ((const uint32_t *)(rawParams))[2]);
        return;
    case FORK_CMD_GET_THROTTLE_DELTA:
        SCEN_WriteAccumulatorFloat(context, work->throttleDelta);
        return;
    case FORK_CMD_GET_SET_STEER_OFFSET: {
        const int32_t previous = work->steerOffsetAngle;
        if (((const uint32_t *)(rawParams))[2])
            work->steerOffsetAngle = ((int32_t)((const uint32_t *)(rawParams))[2]);
        SCEN_WriteAccumulatorWord(context, previous);
        return;
    }
    case FORK_CMD_SET_INTERACTION_STATE:
        work->interactionState = ((uint8_t)(((const uint32_t *)(rawParams))[2]));
        return;
    case FORK_CMD_RESTORE_FOLLOWER_LOADS:
        if (work->followerLoadIds != ((shen_name *)(kForkliftNoFollowerId))) {
            int32_t index;
            Vector3 position;
            for (index = 0; SHEN_NAME_VALUE(work->followerLoadIds[index]) != kForkliftNoFollowerId; ++index) {
                const ForkliftLoadSnapshot *snapshot = &(g_flmwFollowerLoadSnapshots[index]);
                position.y = snapshot->position.y;
                if (position.y > -300.0f) {
                    Character *const load = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->followerLoadIds[index]));
                    position.x = snapshot->position.x;
                    position.z = snapshot->position.z;
                    CHAR_SetWorldPosition(load, &position);
                    CHAR_SetWorldYaw(load, snapshot->yaw);
                    CHAR_SetVisibilityEnabled(load, 1);
                    CHAR_SetMotionFlags(load, 0, 1);
                }
            }
        }
        return;
    case FORK_CMD_SNAPSHOT_FOLLOWER_LOADS:
        if (work->followerLoadIds != ((shen_name *)(kForkliftNoFollowerId))) {
            int32_t index;
            for (index = 0; SHEN_NAME_VALUE(work->followerLoadIds[index]) != kForkliftNoFollowerId; ++index) {
                ForkliftLoadSnapshot *snapshot;
                Character *const load = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->followerLoadIds[index]));
                snapshot = &(g_flmwFollowerLoadSnapshots[index]);
                if (load == work->carriedLoad) {
                    snapshot->position.y = -500.0f;
                } else {
                    CHAR_GetPosition(load, &snapshot->position);
                    snapshot->yaw = charaGetWorldYaw(load);
                }
            }
        }
        return;
    case FORK_CMD_SUPPRESS_ACTION_HOTKEYS:
        work->suppressActionHotkeys = ((uint8_t)(((const uint32_t *)(rawParams))[2]));
        return;
    case FORK_CMD_GET_SET_FORK_HEIGHT: {
        const float previous = work->forkHeight;
        if (u32AsFloat(((const uint32_t *)(rawParams))[2]) >= 0.0f)
            work->forkHeight = u32AsFloat(((const uint32_t *)(rawParams))[2]);
        SCEN_WriteAccumulatorFloat(context, previous);
        return;
    }
    case FORK_CMD_RESET_DRIVE_INPUTS:
        work->driveSpeed = 0.0f;
        work->throttleDelta = 0.0f;
        work->steerOffsetAngle = 0;
        return;
    case FORK_CMD_GET_FORK_HEIGHT_INTERP:
        SCEN_WriteAccumulatorWord(context, ((int32_t)(((int8_t)(work->followerLoadNearCab)))));
        return;
    case FORK_CMD_ENTER_FORKLIFT_CAMERA_MODE:
        work->manualCameraProbe = 0;
        work->cameraBlendStep = 0;
        work->followerLoadNearCab = 0;
        g_ryoVehicleAlphaSteps = work->cameraBlendStep;
        CAME_SetPlayerPositionBlendRate(0.25f);
        ApplyPendingGameState(0);
        CAME_SetPlayerFollowHeight(2.32f);
        CAME_SetPlayerFollowAngle(1.1f);
        CAME_SetPlayerFollowDistance(4.3f);
        CAME_SetFieldOfView(0x2aaa);
        CAME_ResetFollowCameraNullsub();
        CAME_SetConversationInactive(0);
        flmwSetActorVisibility(context, SHEN_NAME_VALUE(work->helperActorId0), 0);
        flmwSetActorVisibility(context, SHEN_NAME_VALUE(work->helperActorId1), 0);
        return;
    }
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    {
    {
Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, COMPONENT_FLMW)));
    work->suppressHelperActors = ((int8_t)(((const uint32_t *)(rawParams))[1]));
    CHAR_SetMotionFlags(SCEN_FindCharacterByFunctionId(context, work->helperActorId0), 0, ((const uint32_t *)(rawParams))[1] == 0);
    CHAR_SetMotionFlags(SCEN_FindCharacterByFunctionId(context, work->helperActorId1), 0, ((const uint32_t *)(rawParams))[1] == 0);
    
}
}
#endif
}

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
int32_t CalculateAngleBetweenPoints(Character *character, int32_t current, int32_t count, const Vector2 *points) {
    Vector2 segment;
    Vector2 toPoint;
    Vector3 position;
    const Vector2 *point;
    const Vector2 *previous;
    const int32_t last = count - 1;
    float segmentLength;
    float pointLength;
    float alignment;
    if (!current) {
        previous = &points[last];
        point = points;
    } else {
        previous = &points[current - 1];
        point = &points[current];
    }
    segment.x = point->x - previous->x;
    segment.y = point->y - previous->y;
    CHAR_GetLocalPosition(character, &position);
    toPoint.x = point->x - position.x;
    toPoint.y = point->y - position.z;
    alignment = SHEN_FMA(segment.x, toPoint.x, segment.y * toPoint.y);
    segmentLength = SHEN_SQRT(SHEN_FMA(segment.x, segment.x, segment.y * segment.y));
    pointLength = SHEN_SQRT(SHEN_FMA(toPoint.x, toPoint.x, toPoint.y * toPoint.y));
    if (0.001f > segmentLength)
        segmentLength = 0.001f;
    if (0.001f > pointLength)
        pointLength = 0.001f;
    alignment = alignment / (segmentLength * pointLength);
    if (alignment > 0.7071f && 1.0f > alignment)
        return current;
    if (current == last)
        return 0;
    return current + 1;
}

uint32_t FindNearestPointIndex(Character *character, int32_t route, int32_t volume, const Vector2 *points) {
    Vector3 position;
    const Vector2 *point = points;
    int32_t second;
    int32_t index;
    int32_t nearest;
    float secondDistance;
    float nearestDistance;
    CHAR_GetLocalPosition(character, &position);
    second = 1;
    index = 1;
    nearest = 1;
    secondDistance = 1000000.0f;
    nearestDistance = 1000000.0f;
    while (10000.0f > point->x) {
        const float dx = point->x - position.x;
        const float dz = point->y - position.z;
        const float distance = SHEN_FMA(dx, dx, dz * dz);
        if (nearestDistance > distance) {
            second = nearest;
            nearest = index;
            secondDistance = nearestDistance;
            nearestDistance = distance;
        } else if (secondDistance > distance) {
            secondDistance = distance;
            second = index;
        }
        ++point;
        ++index;
    }
    if (nearest == 1) {
        ++point;
        {
        const float dx = point->x - position.x;
        const float dz = point->y - position.z;
        if (secondDistance > SHEN_FMA(dx, dx, dz * dz))
            second = nearest - 1;
        }
    } else if (nearest == index - 1) {
        point += 2;
        {
        const float dx = point->x - position.x;
        const float dz = point->y - position.z;
        if (secondDistance > SHEN_FMA(dx, dx, dz * dz))
            second = nearest + 1;
        }
    }
    return ((uint32_t)((route << 24) | (volume << 16) | (nearest << 8) | second));
}

float normalizeDifference(const float *start, const float *finish) {
    float finishOffset = *finish + 64.6f;
    if (finishOffset < 0.0f)
        finishOffset = -64.6f - *finish;
    {
    float startOffset = -*start + -64.6f;
    if (startOffset < 0.0f)
        startOffset = *start + 64.6f;
    {
    float total = finishOffset + startOffset;
    if (total < 1e-06f)
        total = 9.9999994e-08f;
    return (startOffset / total) * 0.033333328f;
}
}
}
#endif

void flmwTriggerInteraction(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Vector3 position;
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    int32_t yaw;
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Character *const character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[0]);
    ForkliftWork *const work = FLMW_GetWork(character);
    if (work->visualOwner)
        return;
    work->ownerCharacter = ((shen_name)(((const uint32_t *)(rawParams))[1]));
    work->visualOwner = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[1]);
    if (CCOW_HasComponent(work->visualOwner))
        ccowDisableCharaFlags(work->visualOwner, 7);
    flmwApplyOwnerPosRot(character, work);
    work->helperActorId0 = 0;
    work->helperActorId1 = 0;
    if (((const uint32_t *)(rawParams))[1] != kForkliftPlayerId)
        return;
    g_flmwPlayerDriveActive = 1;
    work->tuning = &kPlayerForkliftDriveProfile;
    work->goalDriveMode = 3;
    work->forkHeightStepRate = 0.016666666f;
    CAME_SetAnalogInputEnabled(0);
    CAME_SetConversationInactive(0);
    SetNewAuthorGameState(9);
    SetNewAuthorGameState(0);
    CAME_SetDistanceOffset(2.0f);
    ApplyPendingGameState(0);
    work->interactionState = 1;
    work->steerRecenterMode = 0;
    work->helperActorId0 = kForkliftHelperLeft;
    work->helperActorId1 = kForkliftHelperRight;
    work->cameraBlendStep = 0;
    work->followerLoadNearCab = 0;
    work->manualCameraProbe = 0;
    {
    Character *const left = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->helperActorId0));
    CharacterNode *const leftNode = CHAR_GetTransformNode(left);
    CharacterNode *const parent = CHAR_GetTransformNode(character);

    CHAR_GetPosition(character, &position);
    yaw = MOTM_GetWorldYaw(character);
    leftNode->child = parent;
    CHAR_SetWorldPosition(left, &position);
    CHAR_SetWorldYaw(left, yaw);
    CHAR_SetMotionFlags(SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->helperActorId0)), 0, 0);
    {
    Character *const right = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->helperActorId1));
    CHAR_GetTransformNode(right)->child = parent;
    CHAR_SetWorldPosition(right, &position);
    CHAR_SetWorldYaw(right, yaw);
    CHAR_SetMotionFlags(SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->helperActorId1)), 0, 0);
    CAME_SetHeightClampBlend(1.0f, 1);
    work->forwardSoundBankId = ((int16_t)(ExecuteAICACommand_Wrapper(0x402)));
    work->reverseSoundBankId = ((int16_t)(ExecuteAICACommand_Wrapper(0x401)));
    shenExecuteAICACommand(0x10a5, work->forwardSoundBankId, 0x74);
    shenExecuteAICACommand(0x10a5, work->reverseSoundBankId, 0x74);
    work->interactionPendingState = 0;
    work->suppressActionHotkeys = 0;
    }
    }
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    {
    {
    {
Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, COMPONENT_FLMW)));
    if (work->visualOwner)
        return;
    work->ownerCharacter = ((shen_name)(((const uint32_t *)(rawParams))[1]));
    work->visualOwner = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(rawParams))[1]);
    if (CCOW_HasComponent(work->visualOwner))
        ccowDisableCharaFlags(work->visualOwner, 7);
    {
CharacterNodePrefix *const visualNode = CHAR_GetTransformNode(work->visualOwner);
    CharacterNodePrefix *const vehicleNode = CHAR_GetTransformNode(character);
    Vector3 position;
    CHAR_GetPosition(work->visualOwner, &position);
    visualNode->transformLink = vehicleNode;
    CHAR_SetWorldPosition(work->visualOwner, &position);
    CHAR_SetLocalYaw(work->visualOwner, 0);
    CHAR_SetWorldYaw(work->visualOwner, charaGetWorldYaw(character));
    work->helperActorId0 = 0;
    work->helperActorId1 = 0;
    if (work->ownerCharacter != kForkliftPlayerId)
        return;
    work->tuning = &kPlayerForkliftDriveProfile;
    work->goalDriveMode = 3;
    work->forkHeightStepRate = 0.024999999f;
    CAME_SetAnalogInputEnabled(0);
    CAME_SetOverrideActive(0);
    ApplyPendingGameState(1);
    work->suppressHelperActors = 0;
    work->helperActorId0 = kForkliftHelperLeft;
    work->helperActorId1 = kForkliftHelperRight;
    {
Character *const left = SCEN_FindCharacterByFunctionId(context, (work->helperActorId0));
    CharacterNodePrefix *const leftNode = CHAR_GetTransformNode(left);
    CharacterNodePrefix *const parent = CHAR_GetTransformNode(character);
    CHAR_GetPosition(character, &position);
    {
const int32_t yaw = MOTM_GetWorldYaw(character);
    leftNode->transformLink = parent;
    CHAR_SetWorldPosition(left, &position);
    CHAR_SetWorldYaw(left, yaw);
    CHAR_SetMotionFlags(SCEN_FindCharacterByFunctionId(context, (work->helperActorId0)), 0, 1);
    {
Character *const right = SCEN_FindCharacterByFunctionId(context, (work->helperActorId1));
    CHAR_GetTransformNode(right)->transformLink = parent;
    CHAR_SetWorldPosition(right, &position);
    CHAR_SetWorldYaw(right, yaw);
    CHAR_SetMotionFlags(SCEN_FindCharacterByFunctionId(context, (work->helperActorId1)), 0, 1);
    
}

}

}

}

}
}
    }
#endif
}

void forkAdjustCharacterMovementBasedOnDistance(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    Vector3 position;
    Vector3 relative;
    Vector2 rotation;
    float distance;
    Vector2 *const sinCos = &rotation;
    int32_t direction;
    int32_t maximum;
    int32_t minimum;
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
    ForkliftWork *const work = FLMW_GetWork(character);

    CHAR_GetLocalPosition(character, &position);
    position.x = position.x - work->goalPosition.x;
    position.z = position.z - work->goalPosition.z;
    CalculateFixedSinCos(((uint32_t)(-CHAR_GetLocalYaw(character))), sinCos);
    relative.z = position.z * sinCos->y - position.x * sinCos->x;
    relative.x = SHEN_FMA(sinCos->x, position.z, position.x * sinCos->y);
    direction = ArcTan2Fixed(relative.x, relative.z);
    maximum = work->tuning->maxSteerFixed16;
    if ((int8_t)work->goalDriveMode == 10 || (int8_t)work->goalDriveMode == 11) {
        if (work->sideMode && g_flmwPlayerForkProximityFrames) {
            work->driveSpeed = 0.0f;
        } else {
            work->driveSpeed += work->goalDriveSpeedStep;
            if (work->goalDriveSpeedStep > 0.0f) {
                const float maximumSpeed = flmwGetMaximumForwardSpeed(work);
                if (work->driveSpeed > maximumSpeed)
                    work->driveSpeed = maximumSpeed;
            } else if (work->goalDriveSpeedStep < 0.0f) {
                const float minimumSpeed = 0.18519999f;
                if (work->driveSpeed < minimumSpeed)
                    work->driveSpeed = minimumSpeed;
            }
        }
    }
    minimum = -maximum;
    if (work->driveSpeed >= 0.0f) {
        if (direction > 0x8000) {
            if (direction <= 0xc71c) {
                if (work->steerOffsetAngle > minimum)
                    work->steerOffsetAngle -= work->tuning->steerStepFixed16;
                else
                    work->steerOffsetAngle = minimum;
            } else {
                work->steerOffsetAngle = -((0x10000 - direction) / 2);
            }
        } else if (direction >= 0x38e3) {
            if (work->steerOffsetAngle < maximum)
                work->steerOffsetAngle += work->tuning->steerStepFixed16;
            else
                work->steerOffsetAngle = maximum;
        } else {
            work->steerOffsetAngle = direction / 2;
        }
    } else if (direction > 0x8000) {
        if (direction >= 0x9c71) {
            if (work->steerOffsetAngle > minimum)
                work->steerOffsetAngle -= work->tuning->steerStepFixed16;
            else
                work->steerOffsetAngle = minimum;
        } else {
            work->steerOffsetAngle = -((direction - 0x8000) / 2);
        }
    } else if (direction < 0x638e) {
        if (work->steerOffsetAngle < maximum)
            work->steerOffsetAngle += work->tuning->steerStepFixed16;
        else
            work->steerOffsetAngle = maximum;
    } else {
        work->steerOffsetAngle = (0x8000 - direction) / 2;
    }

    flmwDistanceToGoal(character, work, &distance);
    flmwSetMotionDeltaFromThrottleAndSteer(context, character, work->driveSpeed, -work->steerOffsetAngle);
    flmwApplyMotionDeltaToActor(character);
    if (work->interactionProfile)
        flmwApplyForkliftSpacingAssist(context, character);
    else if (work->ownerCharacter == kForkliftPlayerId)
        flmwUpdateAuthoredCameraBlend(context, work);
    if (distance > 1.0f) {
        SCEN_WriteAccumulatorBoolean(context, 1);
    } else {
        if (work->stopOnGoalArrival) {
            work->throttleDelta = 0.0f;
            work->driveSpeed = 0.0f;
        }
        SCEN_WriteAccumulatorBoolean(context, 0);
    }
#else
    Vector3 position;
    float x;
    float z;
    Vector2 rotation;
    float relativeZ;
    float relativeX;
    int32_t maximum;
    float distance;
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    Character *const character = SCEN_FindCharacterByFunctionId(context, (words ? words[0] : 0));
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW))));

    CHAR_GetLocalPosition(character, &position);
    x = position.x - work->goalPosition.x;
    z = position.z - work->goalPosition.z;

    CalculateFixedSinCos(((uint32_t)(-CHAR_GetLocalYaw(character))), &rotation);
    relativeZ = z * rotation.y - x * rotation.x;
    relativeX = SHEN_FMA(rotation.x, z, x * rotation.y);
    {
const int32_t direction = Shenmue_Atan2Fixed(-relativeX, -relativeZ);
    maximum = work->tuning->maxSteerFixed16;
    if (work->driveSpeed < 0.0f) {
        if (direction <= 0x8000) {
            if (direction > 0x638d)
                work->steerOffsetAngle = (0x8000 - direction) / 2;
            else if (work->steerOffsetAngle >= maximum)
                work->steerOffsetAngle = maximum;
            else
                work->steerOffsetAngle += work->tuning->steerStepFixed16;
        } else if (direction < 0x9c71) {
            work->steerOffsetAngle = -((direction - 0x8000) / 2);
        } else if (work->steerOffsetAngle <= -maximum) {
            work->steerOffsetAngle = -maximum;
        } else {
            work->steerOffsetAngle -= work->tuning->steerStepFixed16;
        }
    } else if (direction <= 0x8000) {
        if (direction < 0x38e3)
            work->steerOffsetAngle = direction / 2;
        else if (work->steerOffsetAngle < maximum)
            work->steerOffsetAngle += work->tuning->steerStepFixed16;
        else
            work->steerOffsetAngle = maximum;
    } else if (direction > 0xc71c) {
        work->steerOffsetAngle = -((0x10000 - direction) / 2);
    } else if (work->steerOffsetAngle > -maximum) {
        work->steerOffsetAngle -= work->tuning->steerStepFixed16;
    } else {
        work->steerOffsetAngle = -maximum;
    }

    flmwDistanceToGoal(character, work, &distance);
    flmwSetMotionDeltaFromThrottleAndSteer(context, character, work->driveSpeed, -work->steerOffsetAngle);
    flmwApplyMotionDeltaToActor(character);
    if (distance > 1.0f) {
        if (context && context->stack)
            context->stack->accumulator = ((uint32_t)(((uint32_t)(0xffffffffU))));
    } else {
        if (work->stopOnGoalArrival == 0)
            work->driveSpeed = 0.0f;
        if (context && context->stack)
            context->stack->accumulator = ((uint32_t)(((uint32_t)(0))));
    }

}
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void flmwHandleScriptInteractionState(ScenarioContext *context, void *rawParams);
#endif

void Script_flmwHandleInteractionState(ScenarioContext *context, void *rawParams) {
    flmwHandleScriptInteractionState(context, rawParams);
}
