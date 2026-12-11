#include "shenmue_dc.h"
#include "s1/task/fork_dc.h"
#include "s1/task/fork_rider_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include <stdbool.h>
#include <stdint.h>
#include <mathf.h>
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/came_dc.h"
#include "s1/input_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/collision_dc.h"
#include "platform/dc/sdk_dc.h"

void flmwAttachLoadActor(ScenarioContext *context, void *rawParams);
void flmwFinalizeLoadDetach(ScenarioContext *context, void *rawParams);
void forkSetForkHeightTarget(ScenarioContext *context, void *rawParams);
void forkUpdateForkHeightLerp(ScenarioContext *context, void *rawParams);
void forkAttachLoadActor(ScenarioContext *context, void *rawParams);
void forkAdjustCharacterMovementBasedOnDistance(ScenarioContext *context, void *rawParams);
void forkSetForkHeightStepRate(ScenarioContext *context, void *rawParams);
void flmwTriggerInteraction(ScenarioContext *context, void *rawParams);
void forkSetSoundBankDetails(ScenarioContext *context, void *rawParams);
void flmwSetFollowerLoadIdList(ScenarioContext *context, void *rawParams);
void flmwFreeFollowerLoadIds(ScenarioContext *context, void *rawParams);
void flmwSetInputMask(ScenarioContext *context, void *rawParams);
void flmwForkliftUtils(ScenarioContext *context, void *rawParams);
void flmwHandleScriptInteractionState(ScenarioContext *context, void *rawParams);

VehicleRiderGlobals g_vehicleRiderGlobals = SHEN_ZERO;
uint8_t g_bicycleControlFlags[12] = {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0};
int32_t g_vehicleCoastState = 0;
float g_vehicleCoastSpeed = 0.0f;
int32_t g_vehicleMountAnimationActive = 0;
int32_t g_vehicleStayMountedOnStop = 0;

int32_t g_bCameraVehicleFlag = 0;
int32_t g_vehicleGlobalFlagGate = 0;

void flmwSetMotionDeltaFromThrottleAndSteer(ScenarioContext *unused0, Character *character, float speed, int32_t steer) {
    Vector3 position;
    int32_t yaw;
    float radius;
    int32_t turn;
    Vector2 direction;
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, COMPONENT_FLMW)));

    CHAR_GetLocalPosition(character, &position);
    work->throttleDelta = speed;
    yaw = CHAR_GetLocalYaw(character);
    radius = SHEN_FABS(work->tuning->effectiveWheelbase / TanFixed(steer));
    turn = ArcTan2Fixed(speed, radius);
    if (steer < 0)
        yaw += turn;
    else if (steer > 0)
        yaw -= turn;

    CalculateFixedSinCos(((uint32_t)(yaw)), &direction);
    work->moveDeltaX = -direction.x * work->throttleDelta;
    work->moveDeltaZ = -direction.y * work->throttleDelta;
    CHAR_GetPosition(character, &position);
    position.x += work->moveDeltaX;
    position.z += work->moveDeltaZ;
    if (((int8_t)(work->goalDriveMode)) < 2) {
        CollisionQuery playerShape;
        CollisionQuery movingShape;
        const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));

        if (CCOW_GetCharacterShape(map->ryo, nullptr, &playerShape) && CCOW_GetCharacterShape(character, &position, &movingShape) &&
            COLS_TestShapeIntersection(&movingShape, &playerShape)) {
            work->throttleDelta = 0.0f;
            work->moveDeltaX = 0.0f;
            work->moveDeltaZ = 0.0f;
            work->moveYaw = CHAR_GetLocalYaw(character);
            return;
        }
    }
    work->moveYaw = yaw;
}

void flmwApplyMotionDeltaToActor(Character *character) {
    Vector3 position;
    const ForkliftWork *const work = ((const ForkliftWork *)(GetHeapMemoryForMODL(character, COMPONENT_FLMW)));
    if (work->throttleDelta != 0.0f)
        CHAR_SetLocalYaw(character, work->moveYaw);

    CHAR_GetLocalPosition(character, &position);
    position.x += work->moveDeltaX;
    position.z += work->moveDeltaZ;
    CHAR_SetLocalPosition(character, &position);
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/collision_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/inventory_retail_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/char_hand_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/task/char_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

uint8_t g_flmwPlayerDriveActive = 0;
uint8_t g_flmwForwardInputPressed = 0;
uint8_t g_flmwPlayerForkProximityFrames = 0;
uint8_t g_flmwSpacingAssistActive = 0;
int16_t g_ryoVehicleAlphaSteps = 0;
int16_t g_flmwGlobalAicaBankId = 0;
uint8_t g_flmwNoLoadFootprintMathFnMask[32] = SHEN_ZERO;
ForkliftLoadSnapshot g_flmwFollowerLoadSnapshots[20] = SHEN_ZERO;
Vector3 g_flmwSavedForkliftPosition = SHEN_ZERO;
Vector3 g_flmwSavedLoadPosition = SHEN_ZERO;
shen_name g_flmwSavedLoadId = SHEN_ZERO;
int32_t g_flmwSavedForkliftYaw = 0;
int32_t g_flmwSavedLoadYaw = 0;
int16_t g_flmwSavedLoadSequencePhase = 0;
int32_t g_vehicleMountAnimationActive = 1;
int32_t g_vehicleStayMountedOnStop = 0;

int32_t g_bCameraVehicleFlag = 0;

int32_t GetVehicleCameraMode() {
    return g_bCameraVehicleFlag;
}

int32_t flmwGetVehicleAlphaSteps() {
    return g_ryoVehicleAlphaSteps;
}

int32_t FLMW_IsWatchInteractionActive() {
    return ((int8_t)(g_flmwPlayerDriveActive));
}

void ResetForkliftInputState() {
    g_flmwPlayerDriveActive = 0;
    g_flmwSpacingAssistActive = 0;
}

ForkliftWork *FLMW_GetWork(Character *character) {
    ForkliftWork *work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW))));
    return work;
}

void AllocFLMW(Character *character) {
    int32_t index;
    ForkliftWork *const work = ((ForkliftWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW), sizeof(ForkliftWork), FLMW_Callback)));
    work->tuning = &kDefaultForkliftDriveProfile;
    work->forkHeight = 0.0009999999f;
    work->steerOffsetAngle = 0;
    work->driveSpeed = 0.0f;
    work->carriedLoad = nullptr;
    work->visualOwner = nullptr;
    SHEN_NAME_VALUE(work->ownerCharacter) = 0;
    work->attachedLoadState = 0;
    work->throttleDelta = 0.0f;
    work->forkHeightStepRate = 0.03333333f;
    work->forkHeightLerpDone = -1;
    work->stopOnGoalArrival = 0xff;
    work->followerLoadIds = kForkliftNoFollowerList;
    work->pendingLoadCandidateId = ((shen_name)(kForkliftNoFollowerId));
    work->forkHeightMoveState = 0;
    work->loadActionBlockState = 0;
    work->inputMask = UINT32_MAX;
    work->loadSequencePhase = 0;
    work->reverseSoundBankId = -1;
    work->forwardSoundBankId = -1;
    work->retained8c = 0;
    work->activeDriveAudioBank = 0;
    work->steerLimit = work->tuning->maxSteerFixed16;
    work->steerStep = work->tuning->steerStepFixed16;
    work->goalDriveSpeedStep = 0.0f;
    work->sourcePositionX = 0.0f;
    work->sourcePositionZ = 0.0f;
    work->sourceYaw = 0;
    work->interactionProfile = 0;
    work->sideMode = 0;
    work->engineEnabledFrames = 0;
    g_flmwPlayerDriveActive = 0;
    g_flmwForwardInputPressed = 0;
    g_flmwSpacingAssistActive = 0;
    g_flmwPlayerForkProximityFrames = 0;
    g_flmwGlobalAicaBankId = -1;
    work->shadowCallback = CHAR_SetShadowCallback(character, flmwProcessShadowCallback);
    for (index = 0; index < 32; ++index)
        g_flmwNoLoadFootprintMathFnMask[index] = 0xff;
    g_flmwNoLoadFootprintMathFnMask[0] &= 0xdf;
}

void FLMW_Callback(Character *character, void *payload) {
    const ForkliftWork *const work = ((const ForkliftWork *)(payload));
    Mt5Object *const model = ((Mt5Object *)(character->model));
    Mt5Object *const forks = shenGetNodeByChildIdx(model, 3);
    Mt5Object *const steeringLink = shenGetNodeByChildIdx(model, 154);
    Mt5Object *const wheelB = shenGetNodeByChildIdx(model, 8);
    Mt5Object *const wheelA = shenGetNodeByChildIdx(model, 18);
    Mt5Object *const steeringWheel = shenGetNodeByChildIdx(model, 23);
    forks->position.y = work->forkHeight;
    steeringLink->rotation.z = 2 * work->steerOffsetAngle;
    wheelA->rotation.y = -work->steerOffsetAngle;
    steeringWheel->rotation.y = -work->steerOffsetAngle;
    wheelB->rotation.x -= (int32_t)(work->throttleDelta / (work->tuning->wheelDiameterA * 3.1399999f) * 65536.0f);
    wheelA->rotation.x -= (int32_t)(work->throttleDelta / (work->tuning->wheelDiameterB * 3.1399999f) * 65536.0f);
    steeringWheel->rotation.x = wheelA->rotation.x;
}

void flmwProcessShadowCallback(Character *character) {
    const ForkliftWork *work;
    if (!character)
        return;
    work = FLMW_GetWork(character);
    if (!work->shadowCallback)
        return;
    shenGetNodeByChildIdx(((Mt5Object *)(character->shadowModel)), 3)->position.y = work->forkHeight;
    work->shadowCallback(character);
}

float flmwGetMaximumForwardSpeed(ForkliftWork *work) {
    if (SHEN_NAME_VALUE(work->ownerCharacter) == SHEN_NAME_VALUE(kForkliftDriverTake))
        return 0.2963f;
    if (SHEN_NAME_VALUE(work->ownerCharacter) == SHEN_NAME_VALUE(kForkliftDriverHtsi))
        return 0.28699997f;
    if (SHEN_NAME_VALUE(work->ownerCharacter) == SHEN_NAME_VALUE(kForkliftDriverYohi))
        return 0.2593f;
    return 0.2778f;
}

void flmwDetachChildChainPreserveWorldYaw(Character *character) {
    int32_t yaw;
    Vector3 position;
    CHAR_GetPosition(character, &position);
    yaw = charaGetWorldYaw(character);
    CHAR_GetTransformNode(character)->child = nullptr;
    CHAR_SetWorldPosition(character, &position);
    CHAR_SetWorldYaw(character, yaw);
}

void flmwApplyOwnerPosRot(Character *character, ForkliftWork *work) {
    Vector3 position;
    CharacterNode *const owner = CHAR_GetTransformNode(work->visualOwner);
    CharacterNode *const parent = CHAR_GetTransformNode(character);

    CHAR_GetPosition(work->visualOwner, &position);
    owner->child = parent;
    CHAR_SetWorldPosition(work->visualOwner, &position);
    CHAR_SetLocalYaw(work->visualOwner, 0);
    CHAR_SetWorldYaw(work->visualOwner, charaGetWorldYaw(character));
}
#endif

void flmwRaiseForkHeightTowardTarget(ScenarioContext *unused0, ForkliftWork *work, float height) {
    float current = work->forkHeight;
    if (height > current) {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
        current += work->forkHeightStepRate;
        if (work->attachedLoadState == 0)
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
        float step = work->forkHeightStepRate;
        if (g_framePresentationPermission > 0)
            step *= 1.1875f;
        else if (g_framePresentationPermission == 0)
            step *= 0.0625f;
        current += step;
        if (work->attachedLoadState == 1)
#endif
            CHAR_SetLocalHeight(work->carriedLoad, current);
    } else {
        current = height;
        work->forkHeightLerpDone = -1;
    }
    work->forkHeight = current;
}

void flmwLowerForkHeightTowardTarget(ScenarioContext *unused0, ForkliftWork *work, float height) {
    float current = work->forkHeight;
    if (current > height) {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
        current -= work->forkHeightStepRate;
        if (work->attachedLoadState == 0)
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
        float step = work->forkHeightStepRate;
        if (g_framePresentationPermission > 0)
            step *= 1.1875f;
        else if (g_framePresentationPermission == 0)
            step *= 0.0625f;
        current -= step;
        if (work->attachedLoadState == 1)
#endif
            CHAR_SetLocalHeight(work->carriedLoad, current);
    } else {
        current = height;
        work->forkHeightLerpDone = -1;
    }
    work->forkHeight = current;
}

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
int32_t flmwDistanceToGoal(Character *character, ForkliftWork *work, float *distance) {
    float x;
    float z;
    Vector3 position;
    CHAR_GetLocalPosition(character, &position);
    x = position.x - work->goalPosition.x;
    z = position.z - work->goalPosition.z;
    *distance = SHEN_SQRT(x * x + z * z);
    return *distance > 1.0f;
}

int32_t GetVehicleCameraMode() {
    return g_bCameraVehicleFlag;
}

int32_t GetVehicleCameraYaw() {
    return g_vehicleRiderGlobals.yaw;
}

void InitializeMapVehicleState() {
    g_bCameraVehicleFlag = 0;
    g_vehicleGlobalFlagGate = 1;
}

int32_t forkAttachSelectedLoad(ScenarioContext *context, Character *character, ForkliftWork *work) {
    Vector3 position;
    int32_t yaw;
    CharacterNodePrefix *loadNode;
    CharacterNodePrefix *vehicleNode;
    if ((work->pendingLoadCandidateId) == kForkliftNoFollowerId)
        return 0;
    work->attachedLoadState = 0;
    work->carriedLoad = SCEN_FindCharacterByFunctionId(context, (work->pendingLoadCandidateId));
    loadNode = CHAR_GetTransformNode(work->carriedLoad);
    vehicleNode = CHAR_GetTransformNode(character);

    CHAR_GetPosition(work->carriedLoad, &position);
    yaw = MOTM_GetWorldYaw(work->carriedLoad);
    loadNode->transformLink = vehicleNode;
    CHAR_SetWorldPosition(work->carriedLoad, &position);
    CHAR_SetWorldYaw(work->carriedLoad, yaw);
    if (CCOW_HasComponent(work->carriedLoad))
        ccowDisableCharaFlags(work->carriedLoad, 7);
    return 1;
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t flmwDistanceToGoal(Character *character, ForkliftWork *work, float *distance) {
    Vector3 position;
    CHAR_GetLocalPosition(character, &position);
    *distance = CalculatePlanarDistanceBetweenPoints(&position, &work->goalPosition);
    return *distance > 1.0f;
}

void flmwSetMotionDeltaFromThrottleAndSteer(ScenarioContext *unused0, Character *character, float speed, int32_t steer) {
    Vector3 position;
    int32_t yaw;
    Vector2 direction;
    ForkliftWork *work;
    if (g_framePresentationPermission > 0)
        speed *= 1.1875f;
    else if (g_framePresentationPermission == 0)
        speed *= 0.0625f;
    work = FLMW_GetWork(character);

    CHAR_GetLocalPosition(character, &position);
    work->throttleDelta = speed;
    yaw = CHAR_GetLocalYaw(character);
    work->sourcePositionX = position.x;
    work->sourcePositionZ = position.z;
    work->sourceYaw = yaw;
    if (steer) {
        const float radius = SHEN_FABS(work->tuning->effectiveWheelbase / TanFixed(steer));
        const int32_t turn = ArcTan2Fixed(speed, radius);
        if (steer < 0)
            yaw += turn;
        else if (steer > 0)
            yaw -= turn;
    }

    CalculateFixedSinCos(((uint32_t)(yaw)), &direction);
    work->moveDeltaX = -(direction.x * work->throttleDelta);
    work->moveDeltaZ = -(direction.y * work->throttleDelta);
    position.x += work->moveDeltaX;
    position.z += work->moveDeltaZ;
    work->moveYaw = yaw;
    if (yaw & 0x8000)
        work->moveYaw |= 0xffff0000U;
    else
        work->moveYaw &= 0xffff;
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

static constexpr uint32_t kRaceForkliftNames[5] = {SHEN_NAME4('F', 'R', 'K', '0'), SHEN_NAME4('F', 'R', 'K', '1'), SHEN_NAME4('F', 'R', 'K', '2'),
    SHEN_NAME4('F', 'R', 'K', '3'), SHEN_NAME4('F', 'R', 'K', '4')};
enum { kButtonUp = 0x1000 };
enum { kButtonRight = 0x8000 };
enum { kButtonLeft = 0x4000 };
enum { kButtonA = 0x0400 };
enum { kButtonB = 0x0200 };

void SetForkliftHelperVisibility(ScenarioContext *context, const ForkliftWork *work, int32_t visible);
static void SendForkliftSoundParameters(const ForkliftWork *work, int16_t channelVolume, int16_t bankVolume);
static void CheckFollowerLoadsNearCab(ScenarioContext *context, Character *character);
static void BuildForkliftBox(CollisionQuery *query, const Vector3 *position, const Vector3 *points);
static void BuildLoadFootprint(CollisionQuery *query, Character *character, const Vector3 *position);
static bool ForkliftMapFootprintHit(const ForkliftWork *work, const CollisionQuery *query);
static void UpdateForkliftObstacleAndLoads(ScenarioContext *context, Character *character, ForkliftWork *work);
static float ForkliftClearance(const Vector3 *position, int32_t yaw, int32_t *hitYaw, float radius);
static void PlayForkliftContactSound(ForkliftWork *work, uint32_t command);
static void PlayForkliftObstacleSound(ForkliftWork *work);
static bool ForkliftShapeHitsMap(const SteeringShapeXZ *shape);
static void BuildForkliftShape(Character *character, SteeringShapeXZ *shape);

static void SendForkliftSoundParameters(const ForkliftWork *work, int16_t channelVolume, int16_t bankVolume) {
    shenExecuteAICACommand(0x10a0, 4, channelVolume);
    shenExecuteAICACommand(0x10a5, work->forwardSoundBankId, bankVolume);
    shenExecuteAICACommand(0x10a5, work->reverseSoundBankId, bankVolume);
}

void flmwHandleInteractionState(ScenarioContext *context, Character *character) {
    int16_t result;
    ForkliftWork *work;
    constexpr int16_t items[5] = {43, 44, 45, 46, 47};
    result = 0;
    work = FLMW_GetWork(character);
    if (work->interactionProfile) {
        const uint16_t held = g_inputState.slots[0].pressedPriority;
        if ((held & 4U) && work->interactionState) {
            work->interactionState = 0;
            UI_ICLISetSharedItemPreview(48);
            SetForkliftHelperVisibility(context, work, 0);
            shenExecuteAICACommand(0x10a0, 4, 0);
        }
        if (!UI_ICLISharedItemMenuIsActive()) {
            work->interactionState = 1;
            SetNewAuthorGameState(0);
            SetForkliftHelperVisibility(context, work, 1);
            shenExecuteAICACommand(0x10a0, 4, 127);
        }
    }
    if (!PAUS_GetMenuPauseState() && work->interactionState) {
        uint16_t pressed = g_inputState.slots[0].pressedPriority;
        if (work->suppressActionHotkeys || !work->inputMask)
            pressed = 0;
        if ((pressed & 4U) && !work->interactionPendingState) {
            int16_t index = 0;
            do {
                if (GetInventoryItemCount(items[index]) & 0xffU)
                    break;
            } while (++index < 5);
            if (index < 5) {
                UI_ICLISetSharedItemPreview(items[index]);
                work->interactionPendingState = 2;
                SetForkliftHelperVisibility(context, work, 0);
                SendForkliftSoundParameters(work, 0, 63);
            }
        }
        if ((pressed & 2U) && !work->interactionPendingState) {
            UI_ICONRequestSystemMenu();
            work->interactionPendingState = 1;
            SetForkliftHelperVisibility(context, work, 0);
            SendForkliftSoundParameters(work, 0, 63);
        }
        if (work->interactionPendingState) {
            if (work->interactionPendingState == 1) {
                if (shenGetPlayerGameState() == 7) {
                    UI_SetDefaultHelp(23, 0);
                    work->interactionPendingState = 0;
                    SetNewAuthorGameState(0);
                    SetForkliftHelperVisibility(context, work, 1);
                    SendForkliftSoundParameters(work, 127, 116);
                }
            } else if (!UI_ICLISharedItemMenuIsActive()) {
                UI_SetDefaultHelp(23, 0);
                work->interactionPendingState = 0;
                SetNewAuthorGameState(0);
                SetForkliftHelperVisibility(context, work, 1);
                SendForkliftSoundParameters(work, 127, 116);
            }
        } else {
            result = flmwUpdateDriveLiftAndCarryState(context, character);
            flmwUpdateMotionAndHelpers(context, character);
        }
    }
    SCEN_WriteAccumulatorWord(context, result);
}

static void CheckFollowerLoadsNearCab(ScenarioContext *context, Character *character) {
    Vector3 position;
    Vector3 loadPosition;
    Vector3 input;
    Vector3 relative;
    int32_t yaw;
    int32_t index;
    ForkliftWork *const work = FLMW_GetWork(character);
    CHAR_GetLocalPosition(character, &position);
    yaw = CHAR_GetLocalYaw(character);
    work->followerLoadNearCab = 0;
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(-yaw);
    for (index = 0; SHEN_NAME_VALUE(work->followerLoadIds[index]) != kForkliftNoFollowerId; ++index) {
        Character *const load = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->followerLoadIds[index]));
        CHAR_GetLocalPosition(load, &loadPosition);
        input.x = position.x - loadPosition.x;
        input.z = position.z - loadPosition.z;
        Matrix4x4_TransformPoint(&input, &relative);
        if (relative.x > -1.2f && 1.2f > relative.x && relative.z < 6.0f && relative.z > 0.0f && !work->attachedLoadState)
            work->followerLoadNearCab = 1;
    }
    Matrix4x4_Pop(1);
}

void flmwSelectLoadCandidateInForkChannel(ScenarioContext *context, Character *character) {
    Vector3 position;
    Vector3 loadPosition;
    Vector3 input;
    Vector3 channel[2];
    Vector3 relative;
    Vector3 otherPosition;
    int32_t yaw;
    int32_t index;
    int32_t other;
    ForkliftWork *const work = FLMW_GetWork(character);

    CHAR_GetLocalPosition(character, &position);
    yaw = CHAR_GetLocalYaw(character);
    work->pendingLoadCandidateId = ((shen_name)(kForkliftNoFollowerId));
    work->loadActionBlockState = 0;
    if (work->forkHeight == 0.001f || work->forkHeight == 1.5f) {
        PushUnitMatrix();
        Matrix4x4_RotateAroundY_Wrapper(-yaw);
        channel[0].x = -0.4f;
        channel[0].z = 1.0f;
        channel[1].x = 0.4f;
        channel[1].z = 1.95f;
        index = 0;
        while (SHEN_NAME_VALUE(work->followerLoadIds[index]) != kForkliftNoFollowerId) {
            Character *const load = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->followerLoadIds[index]));
            CHAR_GetLocalPosition(load, &loadPosition);
            input.x = position.x - loadPosition.x;
            input.y = position.y;
            input.z = position.z - loadPosition.z;
            Matrix4x4_TransformPoint(&input, &relative);
            if (relative.x > channel[0].x && relative.x < channel[1].x && relative.z < 2.65f && relative.z > 1.95f &&
                !(work->forkHeight + -0.01f > loadPosition.y) && !(loadPosition.y > work->forkHeight + 0.01f)) {
                work->loadActionBlockState = 1;
            } else if (((relative.x > -1.2499999f && relative.x <= channel[0].x) || (relative.x >= channel[1].x && relative.x < 1.2499999f)) &&
                relative.z < 2.45f && channel[0].z < relative.z && !(work->forkHeight + -0.01f > loadPosition.y) &&
                !(loadPosition.y > work->forkHeight + 0.01f)) {
                work->loadActionBlockState = 1;
            } else if (relative.x > channel[0].x && relative.x < channel[1].x && channel[0].z < relative.z &&
                channel[1].z > relative.z && !(work->forkHeight + -0.01f > loadPosition.y) && !(loadPosition.y > work->forkHeight + 0.01f)) {
                other = 0;
                while (SHEN_NAME_VALUE(work->followerLoadIds[other]) != kForkliftNoFollowerId) {
                    if (index != other) {
                        Character *const load = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->followerLoadIds[other]));
                        CHAR_GetPosition(load, &otherPosition);
                        if (CalculatePlanarMagnitude(otherPosition.x - loadPosition.x, otherPosition.z - loadPosition.z) < 0.8f &&
                            loadPosition.y < otherPosition.y) {
                            work->loadActionBlockState = 2;
                            break;
                        }
                    }
                    ++other;
                }
                if (!work->loadActionBlockState) {
                    work->pendingLoadCandidateId = work->followerLoadIds[index];
                    break;
                }
            }
            ++index;
        }
        Matrix4x4_Pop(1);
    }
}

int32_t forkAttachSelectedLoad(ScenarioContext *context, Character *character, ForkliftWork *work) {
    Vector3 position;
    int32_t yaw;
    CharacterNode *load;
    CharacterNode *parent;
    if (SHEN_NAME_VALUE(work->pendingLoadCandidateId) == kForkliftNoFollowerId)
        return 0;
    work->attachedLoadState = 1;
    work->carriedLoad = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->pendingLoadCandidateId));
    work->attachedLoadId = work->pendingLoadCandidateId;
    load = CHAR_GetTransformNode(work->carriedLoad);
    parent = CHAR_GetTransformNode(character);

    CHAR_GetPosition(work->carriedLoad, &position);
    yaw = MOTM_GetWorldYaw(work->carriedLoad);
    load->child = parent;
    CHAR_SetWorldPosition(work->carriedLoad, &position);
    CHAR_SetWorldYaw(work->carriedLoad, yaw);
    if (CCOW_HasComponent(work->carriedLoad))
        ccowDisableCharaFlags(work->carriedLoad, 7);
    return 1;
}
#endif

void forkliftDetach(ForkliftWork *work) {
    Vector3 position;
    int32_t yaw;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    if (work->forkHeight == 0.0f && CCOW_HasComponent(work->carriedLoad))
        ccowEnableCharaFlags(work->carriedLoad, 7);
    work->attachedLoadState = -1;
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
    if (CCOW_HasComponent(work->carriedLoad))
        ccowEnableCharaFlags(work->carriedLoad, 7);
    work->attachedLoadState = 0;
#endif

    CHAR_GetPosition(work->carriedLoad, &position);
    position.y = work->forkHeight;
    yaw = charaGetWorldYaw(work->carriedLoad);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    CHAR_GetTransformNode(work->carriedLoad)->transformLink = nullptr;
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
    CHAR_GetTransformNode(work->carriedLoad)->child = nullptr;
#endif
    CHAR_SetWorldPosition(work->carriedLoad, &position);
    CHAR_SetWorldYaw(work->carriedLoad, yaw);
    work->carriedLoad = nullptr;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SHEN_NAME_VALUE(work->attachedLoadId) = 0;
#endif
    work->driveSpeed = 0.0f;
}

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
int32_t forkCheckPlacementAndRelease(ScenarioContext *context, Character *character, ForkliftWork *work) {
    int32_t yaw;
    Vector3 offset;
    int32_t result = 0;
    Vector3 position;
    CHAR_GetPosition(character, &position);
    yaw = charaGetWorldYaw(character);
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));

    {
        Vector3 input;
        input.x = 0.0f;
        input.y = 0.0f;
        input.z = -1.5f;
        Matrix4x4_TransformPoint(&input, &(offset));
    }
    Matrix4x4_Pop(1);
    position.x += offset.x;
    position.z += offset.z;
    if (work->followerLoadIds != kForkliftNoFollowerList) {
        int32_t index;
        for (index = 0; (work->followerLoadIds[index]) != kForkliftNoFollowerId; ++index) {
            Vector3 loadPosition;
            Character *const load = SCEN_FindCharacterByFunctionId(context, (work->followerLoadIds[index]));

            CHAR_GetPosition(load, &loadPosition);
            if (loadPosition.y == 0.0f && CalculatePlanarMagnitude(position.x - loadPosition.x, position.z - loadPosition.z) < 1.5f)
                result = 1;
        }
    }
    return result;
}

int32_t forkCheckRyoAgainstFollowerLoads(ScenarioContext *context, Character *character, ForkliftWork *work) {
    Vector3 position;
    Vector3 loadPosition;
    Vector3 input;
    Vector3 offset;
    int32_t yaw;
    int32_t result = 0;
    CHAR_GetPosition(character, &position);
    yaw = charaGetWorldYaw(character);
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(yaw);
    input.x = input.y = 0.0f;
    input.z = -1.5f;
    Matrix4x4_TransformPoint(&input, &(offset));
    Matrix4x4_Pop(1);
    position.x += offset.x;
    position.z += offset.z;
    if (work->followerLoadIds != ((shen_name *)(UINTPTR_MAX))) {
        int32_t index;
        for (index = 0; (work->followerLoadIds[index]) != kForkliftNoFollowerId; ++index) {
            Character *const load = SCEN_FindCharacterByFunctionId(context, (work->followerLoadIds[index]));

            CHAR_GetPosition(load, &loadPosition);
            if (loadPosition.y == 0.0f) {
                const float distance = CalculatePlanarMagnitude(position.x - loadPosition.x, position.z - loadPosition.z);
                if (0.8f < distance && distance < 1.5f)
                    result = 1;
            }
        }
    }
    return result;
}

void flmwSendPlayerSoundCommand(ForkliftWork *work, uint32_t command) {
    if (work->ownerCharacter == kForkliftPlayerId)
        shenExecuteAICACommand(command, 0, 0);
}

void flmwHandleInteractionState(ScenarioContext *context, Character *character) {
    int16_t result = 0;
    if (!PAUS_GetMenuPauseState()) {
        result = flmwUpdateDriveLiftAndCarryState(context, character);
        flmwUpdateMotionAndHelpers(context, character);
    }
    SCEN_WriteAccumulatorWord(context, result);
}

int32_t flmwGetSideClearance(ScenarioContext *unused0, Character *character) {
    Vector3 offset;
    Vector2 direction;
    float firstZ;
    float firstX;
    CollisionQuery query;
    int32_t yaw;
    Vector3 opposite;
    float secondZ;
    float secondX;
    Vector3 position;
    CHAR_GetLocalPosition(character, &position);
    offset.x = -1.5f;
    offset.y = 0.0f;
    offset.z = 0.0f;

    CalculateFixedSinCos(((uint32_t)(CHAR_GetLocalYaw(character))), &direction);
    firstZ = offset.z * direction.y - offset.x * direction.x;
    firstX = SHEN_FMA(direction.x, offset.z, offset.x * direction.y);

    query.mode = CQ_Circle;
    query.shape.circle.radius = 1.5f;
    query.shape.circle.center.x = position.x + firstX;
    query.shape.circle.center.y = position.z + firstZ;
    if (!((int8_t)(ExecuteMathFnWrapper(((const CollisionLineQuery *)(&query)), nullptr))))
        return 1;
    yaw = CHAR_GetLocalYaw(character);
    CalculateFixedSinCos(0U - ((uint32_t)(yaw)), &direction);
    opposite.x = 1.5f;
    opposite.y = 0.0f;
    opposite.z = 0.0f;
    secondZ = opposite.z * direction.y - opposite.x * direction.x;
    secondX = SHEN_FMA(direction.x, opposite.z, opposite.x * direction.y);
    query.shape.circle.center.x = position.x + secondX;
    query.shape.circle.center.y = position.z + secondZ;
    return !((int8_t)(ExecuteMathFnWrapper(((const CollisionLineQuery *)(&query)), nullptr))) ? 2 : 0;
}

void flmwSelectLoadCandidateInForkChannel(ScenarioContext *context, Character *character) {
    Vector3 position;
    int32_t yaw;
    int32_t index;
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, COMPONENT_FLMW)));

    CHAR_GetLocalPosition(character, &position);
    yaw = CHAR_GetLocalYaw(character);
    work->pendingLoadCandidateId = (shen_name)(kForkliftNoFollowerId);
    work->loadActionBlockState = 0;
    if (work->forkHeight != 0.0f && work->forkHeight != 1.5f)
        return;
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(0U - ((uint32_t)(yaw)))));
    {
constexpr float channelLeft = -0.39999998f;
    constexpr float channelRight = 0.39999998f;
    constexpr float channelFar = 1.9499999f;
    constexpr float blockingFar = 2.4499998f;
    for (index = 0; (work->followerLoadIds[index]) != kForkliftNoFollowerId; ++index) {
        Vector3 loadPosition;
        Vector3 difference;
        Vector3 local;
        float height;
        int32_t other;
        Character *const load = SCEN_FindCharacterByFunctionId(context, (work->followerLoadIds[index]));

        CHAR_GetLocalPosition(load, &loadPosition);
        difference.x = position.x - loadPosition.x;
        difference.y = 0.0f;
        difference.z = position.z - loadPosition.z;

        Matrix4x4_TransformPoint(&difference, &local);
        if (local.x > channelLeft && channelRight > local.x && blockingFar > local.z && local.z > channelFar && work->forkHeight == loadPosition.y)
            work->loadActionBlockState = 1;
        if (((local.x > -1.15f && !(local.x > channelLeft)) || (!(channelRight > local.x) && 1.15f > local.x)) && blockingFar > local.z && local.z > 1.0f &&
            work->forkHeight == loadPosition.y)
            work->loadActionBlockState = 1;
        if (!(local.x > channelLeft && channelRight > local.x && local.z > 1.0f && channelFar > local.z))
            continue;
        height = work->forkHeight;
        if (height + -0.01f > loadPosition.y || loadPosition.y > height + 0.01f)
            continue;
        for (other = 0; (work->followerLoadIds[other]) != kForkliftNoFollowerId; ++other) {
            Vector3 otherPosition;
            float distance;
            Character *otherLoad;
            if (index == other)
                continue;
            otherLoad = SCEN_FindCharacterByFunctionId(context, (work->followerLoadIds[other]));

            CHAR_GetPosition(otherLoad, &otherPosition);
            distance = CalculatePlanarMagnitude(otherPosition.x - loadPosition.x, otherPosition.z - loadPosition.z);
            if (0.79999995f > distance && otherPosition.y > loadPosition.y) {
                work->loadActionBlockState = 1;
                break;
            }
        }
        if (!work->loadActionBlockState) {
            work->pendingLoadCandidateId = work->followerLoadIds[index];
            break;
        }
    }
    Matrix4x4_Pop(1);

}
}

int16_t flmwUpdateDriveLiftAndCarryState(ScenarioContext *context, Character *character) {
    uint32_t mask;
    InputSlot *input;
    uint16_t held;
    uint16_t pressed;
    uint8_t throttle;
    uint8_t brake;
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, COMPONENT_FLMW)));
    MotionInformationPrefix *motion;
    mask = work->inputMask;
    input = &(g_inputState.slots[0]);
    held = ((uint16_t)(input->held & mask));
    pressed = ((uint16_t)(input->pressedPriority & mask));
    throttle = ((uint8_t)(input->triggers[0] & (mask >> 24)));
    brake = ((uint8_t)(input->triggers[1] & (mask >> 16)));
    motion = MOTN_getMOTM(work->visualOwner);
    if (pressed & 4U) {
        work->suppressHelperActors = ((int8_t)(((uint8_t)(work->suppressHelperActors)) + 1U));
        if (work->suppressHelperActors > 2) {
            Character *left;
            Character *right;
            work->suppressHelperActors = 0;
            left = SCEN_FindCharacterByFunctionId(context, (work->helperActorId0));
            CHAR_SetMotionFlags(left, 0, 1);
            right = SCEN_FindCharacterByFunctionId(context, (work->helperActorId1));
            CHAR_SetMotionFlags(right, 0, 1);
        }
        switch (work->suppressHelperActors) {
        case 0:
            ApplyPendingGameState(1);
            break;
        case 1:
            CAME_SetFieldOfView(0x2aaa);
            ApplyPendingGameState(0);
            CAME_SetPlayerFollowDistance(3.0f);
            CAME_SetPlayerFollowHeight(2.8f);
            CAME_SetPlayerFollowAngle(1.8f);
            CAME_SetFollowBlendRate(1.0f);
            CAME_SetOverrideActive(0);
            break;
        case 2:
            ApplyPendingGameState(0);
            CAME_SetPlayerFollowDistance(3.7399998f);
            CAME_SetPlayerFollowHeight(3.4199998f);
            CAME_SetPlayerFollowAngle(0.54999995f);
            CAME_SetFollowBlendRate(1.0f);
            CAME_SetOverrideActive(0);
            break;
        }
    }
    if (!work->suppressHelperActors)
        CAME_RequestPlayerBlend(0.0f, 0.14999999f, 0.19999999f, 1, 0, 0xeee, 0x3999);
    if (held & 0x8000U) {
        int32_t minimum;
        work->steerOffsetAngle = ((int32_t)(((uint32_t)(work->steerOffsetAngle)) - ((uint32_t)(work->tuning->steerStepFixed16))));
        minimum = ((int32_t)(0U - ((uint32_t)(work->tuning->maxSteerFixed16))));
        if (work->steerOffsetAngle < minimum)
            work->steerOffsetAngle = minimum;
    }
    if (held & 0x4000U) {
        work->steerOffsetAngle = ((int32_t)(((uint32_t)(work->steerOffsetAngle)) + ((uint32_t)(work->tuning->steerStepFixed16))));
        if (work->steerOffsetAngle > work->tuning->maxSteerFixed16)
            work->steerOffsetAngle = work->tuning->maxSteerFixed16;
    }
    if ((pressed & 0x200U) && work->throttleDelta == 0.0f) {
        const int32_t clearance = flmwGetSideClearance(context, character);
        if (clearance) {
            CAME_SetAnalogInputEnabled(1);
            CAME_SetOverrideActive(0);
            ApplyPendingGameState(0);
            CAME_SetPlayerFollowDistance(3.1f);
            CAME_SetPlayerFollowHeight(1.3f);
            CAME_SetPlayerFollowAngle(1.1999999f);
            return ((int16_t)(clearance));
        }
    }
    if (throttle) {
        if ((held & 0x2000U) && work->driveSpeed > 0.0f) {
            work->driveSpeed += work->tuning->coastDecayStep;
        } else if (held & 0x2000U) {
            const float target = (((float)(throttle)) / 255.0f) * work->tuning->maxReverseSpeed;
            if (work->driveSpeed > target)
                work->driveSpeed -= work->tuning->throttleAccelStep * (((float)(throttle >> 3)) / 32.0f);
            else
                work->driveSpeed -= work->tuning->coastDecayStep;
        } else {
            const float target = (((float)(throttle)) / 255.0f) * work->tuning->maxForwardSpeed;
            if (target > work->driveSpeed)
                work->driveSpeed = SHEN_FMA(((float)(throttle >> 3)) / 32.0f, work->tuning->throttleAccelStep, work->driveSpeed);
            else
                work->driveSpeed += work->tuning->coastDecayStep;
        }
    } else if (work->driveSpeed > 0.0f) {
        work->driveSpeed += work->tuning->coastDecayStep;
        if (0.0f > work->driveSpeed)
            work->driveSpeed = 0.0f;
    } else if (0.0f > work->driveSpeed) {
        work->driveSpeed -= work->tuning->coastDecayStep;
        if (work->driveSpeed > 0.0f)
            work->driveSpeed = 0.0f;
    }
    if (brake) {
        const float step = (((float)(brake)) / 255.0f) * work->tuning->brakeStepTightClearance;
        if (work->driveSpeed > 0.0f) {
            work->driveSpeed += step;
            if (0.0f > work->driveSpeed)
                work->driveSpeed = 0.0f;
        } else if (0.0f > work->driveSpeed) {
            work->driveSpeed -= step;
            if (work->driveSpeed > 0.0f)
                work->driveSpeed = 0.0f;
        }
    }
    if (work->driveSpeed > work->tuning->maxForwardSpeed)
        work->driveSpeed = work->tuning->maxForwardSpeed;
    if (work->tuning->maxReverseSpeed > work->driveSpeed)
        work->driveSpeed = work->tuning->maxReverseSpeed;
    if (!(work->inputMask & 0xff000000U) && work->driveSpeed > 0.0f) {
        work->driveSpeed = 0.0f;
        work->throttleDelta = 0.0f;
        work->moveDeltaZ = 0.0f;
        work->moveDeltaX = 0.0f;
    }
    if (!(work->inputMask & 0x00ff0000U) && 0.0f > work->driveSpeed) {
        work->driveSpeed = 0.0f;
        work->throttleDelta = 0.0f;
        work->moveDeltaZ = 0.0f;
        work->moveDeltaX = 0.0f;
    }
    if (work->followerLoadIds != kForkliftNoFollowerList)
        flmwSelectLoadCandidateInForkChannel(context, character);
    if ((pressed & 0x400U) && !work->forkHeightMoveState && !work->loadActionBlockState) {
        switch (work->loadActionPhase) {
        case 0:
            if (forkAttachSelectedLoad(context, character, work)) {
                work->targetForkHeight = 1.8f;
                work->forkHeightMoveState = 1;
                work->loadActionPhase = 2;
            } else {
                work->targetForkHeight = 1.5f;
                work->forkHeightMoveState = 1;
                ++work->loadActionPhase;
            }
            break;
        case 1:
            forkAttachSelectedLoad(context, character, work);
            work->targetForkHeight = 1.8f;
            work->forkHeightMoveState = 1;
            ++work->loadActionPhase;
            break;
        case 2:
            if (!forkCheckRyoAgainstFollowerLoads(context, character, work)) {
                work->targetForkHeight = 1.5f;
                work->forkHeightMoveState = 2;
                ++work->loadActionPhase;
            }
            break;
        case 3:
            if (forkAttachSelectedLoad(context, character, work) || forkCheckPlacementAndRelease(context, character, work)) {
                work->targetForkHeight = 1.8f;
                work->forkHeightMoveState = 1;
                work->loadActionPhase = 2;
            } else {
                work->targetForkHeight = 0.0f;
                work->forkHeightMoveState = 2;
                work->loadActionPhase = 0;
            }
            break;
        }
        if (work->forkHeightMoveState)
            MOTI_SetPendingAnimation(motion, 0xf057);
    }
    if (work->forkHeightMoveState == 1) {
        const float target = work->targetForkHeight;
        if (target > work->forkHeight) {
            flmwRaiseForkHeightTowardTarget(context, work, target);
        } else {
            work->forkHeight = target;
            work->forkHeightMoveState = 0;
            MOTI_SetPendingAnimation(motion, 0xf05b);
        }
    } else if (work->forkHeightMoveState == 2) {
        const float target = work->targetForkHeight;
        if (work->forkHeight > target) {
            flmwLowerForkHeightTowardTarget(context, work, target);
        } else {
            work->forkHeight = target;
            work->forkHeightMoveState = 0;
            MOTI_SetPendingAnimation(motion, 0xf05b);
            if (!work->attachedLoadState) {
                if (work->forkHeight == 0.0f) {
                    forkliftDetach(work);
                } else if (work->forkHeight == 1.5f) {
                    shen_name *cursor;
                    int32_t index;
                    Vector3 carried;
                    CHAR_GetPosition(work->carriedLoad, &carried);
                    cursor = work->followerLoadIds;
                    index = 0;
                    while ((work->followerLoadIds[index]) != kForkliftNoFollowerId) {
                        Character *const other = SCEN_FindCharacterByFunctionId(context, *cursor);
                        if (other != work->carriedLoad) {
                            float distance;
                            Vector3 position;
                            CHAR_GetPosition(other, &position);
                            distance = CalculatePlanarMagnitude(position.x - carried.x, position.z - carried.z);
                            if (0.79999995f > distance && carried.y > position.y) {
                                forkliftDetach(work);
                                break;
                            }
                        }
                        ++index;
                        ++cursor;
                    }
                }
                flmwSendPlayerSoundCommand(work, 0xe05a9);
            }
        }
    }
    if (work->driveSpeed != 0.0f && work->steerOffsetAngle && work->moveDeltaZ != 0.0f) {
        int32_t increment;
        float step = ((float)(work->tuning->steerCenterStep)) / 182.04443f;
        if (work->driveSpeed > 0.049999997f) {
            const float speed = 0.0f > work->driveSpeed ? -work->driveSpeed : work->driveSpeed;
            const float scale = (speed / 0.01f) * 0.12f;
            step *= scale;
        }
        increment = TruncateToInt32(step * 8192.0f / 45.0f) & 0xffff;
        if (0.0f > ((float)(work->steerOffsetAngle))) {
            work->steerOffsetAngle = ((int32_t)(((uint32_t)(work->steerOffsetAngle)) + increment));
            if (work->steerOffsetAngle > 0)
                work->steerOffsetAngle = 0;
        }
        if (work->steerOffsetAngle > 0) {
            work->steerOffsetAngle = ((int32_t)(((uint32_t)(work->steerOffsetAngle)) - increment));
            if (work->steerOffsetAngle < 0)
                work->steerOffsetAngle = 0;
        }
    }
    return 0;
}

void flmwUpdateMotionAndHelpers(ScenarioContext *context, Character *character) {
    Vector3 position;
    int32_t yaw;
    CollisionQuery quad;
    Vector3 corners[4];
    Vector3 point;
    int32_t index;
    ForkliftWork *const work = ((ForkliftWork *)(GetHeapMemoryForMODL(character, COMPONENT_FLMW)));
    int32_t steering;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    steering = 0.0f > work->driveSpeed ? work->steerOffsetAngle : ((int32_t)(((uint32_t)(work->steerOffsetAngle)) * 12U)) / 16;
    flmwSetMotionDeltaFromThrottleAndSteer(context, character, work->driveSpeed, ((int32_t)(0U - ((uint32_t)(steering)))));

    CHAR_GetPosition(character, &position);
    yaw = charaGetWorldYaw(character);
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));

    quad.mode = CQ_Quad;
    quad.shape.polygon.count = 4;

    point.x = -0.59999996f;
    point.y = 0.0f;
    point.z = -1.9f;
    for (index = 0; index < 4; ++index) {
        if (index == 1)
            point.x = 0.59999996f;
        else if (index == 2)
            point.z = 1.0999999f;
        else if (index == 3)
            point.x = -0.59999996f;
        Matrix4x4_TransformPoint(&(point), &(corners[index]));
        quad.shape.polygon.vertices[index].x = (position.x + corners[index].x) + work->moveDeltaX;
        quad.shape.polygon.vertices[index].y = (position.z + corners[index].z) + work->moveDeltaZ;
    }
    if (((int8_t)(ExecuteMathFnWrapper(((const CollisionLineQuery *)(&quad)), nullptr)))) {
        int32_t index;
        for (index = 0; index < 4; ++index)
            quad.shape.polygon.vertices[index].y = position.z + corners[index].z;
        if (!((int8_t)(ExecuteMathFnWrapper(((const CollisionLineQuery *)(&quad)), nullptr)))) {
            work->driveSpeed = 0.0f;
            work->throttleDelta = -work->throttleDelta;
            work->moveDeltaZ = -work->moveDeltaZ;
        } else {
            int32_t index;
            for (index = 0; index < 4; ++index) {
                quad.shape.polygon.vertices[index].x = position.x + corners[index].x;
                quad.shape.polygon.vertices[index].y = (position.z + corners[index].z) + work->moveDeltaZ;
            }
            if (!((int8_t)(ExecuteMathFnWrapper(((const CollisionLineQuery *)(&quad)), nullptr)))) {
                work->driveSpeed = 0.0f;
                work->throttleDelta = -work->throttleDelta;
                work->moveDeltaX = -work->moveDeltaX;
            } else {
                work->driveSpeed = 0.0f;
                work->throttleDelta = -work->throttleDelta;
                work->moveDeltaX = -work->moveDeltaX;
                work->moveDeltaZ = -work->moveDeltaZ;
            }
        }
    }
    if (work->followerLoadIds != kForkliftNoFollowerList) {
        shen_name *cursor;
        int32_t index;
        CHAR_GetPosition(character, &position);
        cursor = work->followerLoadIds;
        index = 0;
        while ((work->followerLoadIds[index]) != kForkliftNoFollowerId) {
            Character *const load = SCEN_FindCharacterByFunctionId(context, *cursor);
            if (load != work->carriedLoad) {
                CollisionQuery other;
                CollisionQuery probe;
                Vector3 offset;
                float height;
                Vector3 loadPosition;
                CHAR_GetPosition(load, &loadPosition);

                other.mode = CQ_Circle;
                other.shape.circle.radius = 0.84999996f;
                other.shape.circle.center.x = loadPosition.x;
                other.shape.circle.center.y = loadPosition.z;

                probe.mode = CQ_Circle;
                probe.shape.circle.radius = 0.9f;

                {
                    Vector3 input;
                    input.x = 0.0f;
                    input.y = 0.0f;
                    input.z = 0.099999994f;
                    Matrix4x4_TransformPoint(&input, &(offset));
                }
                probe.shape.circle.center.x = (position.x + offset.x) + work->moveDeltaX;
                probe.shape.circle.center.y = (position.z + offset.z) + work->moveDeltaZ;
                if (COLS_TestShapeIntersection(&probe, &other)) {
                    work->throttleDelta = 0.0f;
                    work->moveDeltaZ = 0.0f;
                    work->moveDeltaX = 0.0f;
                }
                height = work->forkHeight;
                if ((height > 0.0f && 1.5f > height) || (height > 1.5f && loadPosition.y > 0.0f) || (height == 1.5f && !work->attachedLoadState) ||
                    (height == 0.0f && !work->attachedLoadState)) {
                    probe.mode = CQ_Circle;
                    probe.shape.circle.radius = 0.84999996f;
                    {
                        Vector3 input;
                        input.x = 0.0f;
                        input.y = 0.0f;
                        input.z = -1.4f;
                        Matrix4x4_TransformPoint(&input, &(offset));
                    }
                    probe.shape.circle.center.x = (position.x + offset.x) + work->moveDeltaX;
                    probe.shape.circle.center.y = (position.z + offset.z) + work->moveDeltaZ;
                    if (COLS_TestShapeIntersection(&probe, &other)) {
                        work->throttleDelta = 0.0f;
                        work->moveDeltaZ = 0.0f;
                        work->moveDeltaX = 0.0f;
                    }
                }
            }
            ++index;
            ++cursor;
        }
    }
    Matrix4x4_Pop(1);
    if (!work->suppressHelperActors) {
        if ((work->helperActorId0)) {
            Vector3 rim;
            Vector3i leftRotation;
            Vector3 rightPosition;
            Vector3i rightRotation;
            Character *left;
            Character *right;
            PushUnitMatrix();
            Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(work->steerOffsetAngle)));

            {
                Vector3 input;
                input.x = 0.14999999f;
                input.y = 0.0f;
                input.z = 0.0f;
                Matrix4x4_TransformPoint(&input, &(rim));
            }
            Matrix4x4_RotateAroundX_Wrapper(0xe38);
            Matrix4x4_TransformPoint(&rim, &position);
            Matrix4x4_Pop(1);
            left = SCEN_FindCharacterByFunctionId(context, (work->helperActorId0));
            position.y += 1.3f;
            position.z += 0.0704f;
            CHAR_SetLocalPosition(left, &position);
            leftRotation.x = 0x438e;
            leftRotation.y = 0xe71c;
            leftRotation.z = 0;
            CHAR_SetLocalRotation(left, &leftRotation);
            right = SCEN_FindCharacterByFunctionId(context, (work->helperActorId1));
            rightPosition.x = 0.2729f;
            rightPosition.y = 1.0999999f;
            rightPosition.z = -0.0587f;
            CHAR_SetLocalPosition(right, &rightPosition);
            rightRotation.x = 0xcaaa;
            rightRotation.y = 0x7c71;
            rightRotation.z = 0;
            CHAR_SetLocalRotation(right, &rightRotation);
        }
    } else if ((work->helperActorId0)) {
        Character *const left = SCEN_FindCharacterByFunctionId(context, (work->helperActorId0));
        Character *const right = SCEN_FindCharacterByFunctionId(context, (work->helperActorId1));
        CHAR_SetMotionFlags(left, 0, 0);
        CHAR_SetMotionFlags(right, 0, 0);
    }
    flmwApplyMotionDeltaToActor(character);
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t forkCheckPlacementAndRelease(ScenarioContext *context, Character *character, ForkliftWork *work) {
    Vector3 position;
    Vector3 input;
    Vector3 points[3];
    Vector3 loadPosition;
    CollisionQuery forks;
    CollisionQuery shape;
    int32_t blocked = 0;
    int32_t index;
    if (work->followerLoadIds != ((shen_name *)(-1)) && !work->attachedLoadState) {
        CHAR_GetPosition(character, &position);
        PushUnitMatrix();
        Matrix4x4_RotateAroundY_Wrapper(charaGetWorldYaw(character));
        input.x = -0.4f;
        input.y = 0.0f;
        input.z = -1.85f;
        Matrix4x4_TransformPoint(&input, &points[0]);
        input.x = 0.4f;
        Matrix4x4_TransformPoint(&input, &points[1]);
        input.x = -0.4f;
        input.z = -0.9f;
        Matrix4x4_TransformPoint(&input, &points[2]);
        Matrix4x4_Pop(1);
        BuildForkliftBox(&forks, &position, points);
        for (index = 0; SHEN_NAME_VALUE(work->followerLoadIds[index]) != kForkliftNoFollowerId; ++index) {
            if (SHEN_NAME_VALUE(work->attachedLoadId) != SHEN_NAME_VALUE(work->followerLoadIds[index])) {
                Character *const load = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->followerLoadIds[index]));
                CHAR_GetPosition(load, &loadPosition);
                if (0.0109999991f > loadPosition.y) {
                    BuildLoadFootprint(&shape, load, &loadPosition);
                    if (COLS_TestShapeIntersection(&forks, &shape))
                        blocked = 1;
                }
            }
        }
    }
    return blocked;
}

int32_t forkCheckRyoAgainstFollowerLoads(ScenarioContext *context, Character *unused0, ForkliftWork *work) {
    Vector3 carried;
    Vector3 position;
    CollisionQuery carriedShape;
    CollisionQuery shape;
    int32_t blocked = 0;
    int32_t index;
    if (work->attachedLoadState && work->followerLoadIds != ((shen_name *)(-1))) {
        CHAR_GetPosition(work->carriedLoad, &carried);
        BuildLoadFootprint(&carriedShape, work->carriedLoad, &carried);
        for (index = 0; SHEN_NAME_VALUE(work->followerLoadIds[index]) != kForkliftNoFollowerId; ++index) {
            if (SHEN_NAME_VALUE(work->attachedLoadId) != SHEN_NAME_VALUE(work->followerLoadIds[index])) {
                Character *const load = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->followerLoadIds[index]));
                CHAR_GetPosition(load, &position);
                if (1.49f > position.y) {
                    BuildLoadFootprint(&shape, load, &position);
                    if (COLS_TestShapeIntersection(&carriedShape, &shape)) {
                        const float distance = CalculatePlanarMagnitude(carried.x - position.x, carried.z - position.z);
                        if (distance > 0.6f) {
                            PlayForkliftContactSound(work, 0x704a9);
                            blocked = 1;
                        }
                    }
                }
            }
        }
    }
    return blocked;
}

int16_t flmwUpdateDriveLiftAndCarryState(ScenarioContext *context, Character *character) {
    uint16_t buttons;
    uint16_t pressed;
#if MATCHING
    volatile uint8_t forwardTrigger;
    volatile uint8_t reverseTrigger;
#else
    uint8_t forwardTrigger;
    uint8_t reverseTrigger;
#endif
    uint8_t stick;
    float forwardClearance;
    float reverseClearance;
    ForkliftWork *const fork = FLMW_GetWork(character);
    const uint32_t mask = fork->inputMask;
    buttons = ((uint16_t)(g_inputState.slots[0].held & mask));
    pressed = ((uint16_t)(g_inputState.slots[0].pressedPriority & mask));
    forwardTrigger = ((uint8_t)(g_inputState.slots[0].triggers[0] & (mask >> 24)));
    reverseTrigger = ((uint8_t)(g_inputState.slots[0].triggers[1] & (mask >> 16)));
    g_flmwForwardInputPressed = 0;
    if ((buttons & 0xff3fU) == kButtonUp && (pressed & 0xff3fU) == kButtonUp) {
        PlayForkliftContactSound(fork, fork->engineEnabledFrames ? 0x504a9U : 0x904a9U);
        g_flmwForwardInputPressed = 1;
    }
    if (pressed & kButtonB)
        fork->manualCameraProbe ^= 1U;
    flmwUpdateAuthoredCameraBlend(context, fork);

    stick = ((uint8_t)(g_inputState.slots[0].leftStickX));
    if ((fork->inputMask & 0xc000U) == 0)
        stick = 0x80;
    if (stick > 0x80 || (buttons & kButtonRight) != 0) {
        if (stick == 0x80)
            fork->steerRecenterMode = 1;
        else
            fork->steerRecenterMode = 0;
        fork->steerOffsetAngle -= fork->steerStep;
        if (fork->steerOffsetAngle < -fork->steerLimit)
            fork->steerOffsetAngle = -fork->steerLimit;
    } else if (stick < 0x80 || (buttons & kButtonLeft) != 0) {
        if (stick == 0x80)
            fork->steerRecenterMode = 1;
        else
            fork->steerRecenterMode = 0;
        fork->steerOffsetAngle += fork->steerStep;
        if (fork->steerOffsetAngle > fork->steerLimit)
            fork->steerOffsetAngle = fork->steerLimit;
    } else if (!fork->steerRecenterMode) {
        if (fork->steerOffsetAngle < 0) {
            fork->steerOffsetAngle += 2 * fork->tuning->steerCenterStep;
            if (fork->steerOffsetAngle > 0)
                fork->steerOffsetAngle = 0;
        }
        if (fork->steerOffsetAngle > 0) {
            fork->steerOffsetAngle -= 2 * fork->tuning->steerCenterStep;
            if (fork->steerOffsetAngle < 0)
                fork->steerOffsetAngle = 0;
        }
    }

    if (!fork->interactionProfile) {
        Vector3 position;
#if MATCHING
        volatile int32_t steerYaw;
#else
        int32_t steerYaw;
#endif
        int32_t spread;
        int32_t leftYaw;
        const float sideRadius = 0.6f;
        float centerProbe;
        float leftProbe;
        float rightProbe;
        float rearSteerProbe;
        TransformCharacterHierarchyZYX(CHAR_GetTransformNode(character));
        CHAR_GetLocalPosition(character, &position);
        steerYaw = CHAR_GetLocalYaw(character) + fork->steerOffsetAngle;
        centerProbe = ForkliftClearance(&position, steerYaw, nullptr, 0.9f);
        spread = fork->steerOffsetAngle >> 1;
        if (spread < 0)
            spread = -spread;
        if (spread < 455)
            spread = 455;
        leftYaw = steerYaw - spread;
        steerYaw = spread + steerYaw;
        leftProbe = ForkliftClearance(&position, leftYaw, nullptr, sideRadius);
        rightProbe = ForkliftClearance(&position, steerYaw, nullptr, sideRadius);
        forwardClearance = (centerProbe + leftProbe + rightProbe) * 0.33333332f;
        {
            const float straightProbe = ForkliftClearance(&position, CHAR_GetLocalYaw(character), nullptr, 0.7f);
            if ((fork->steerOffsetAngle < -0xe38 || fork->steerOffsetAngle > 0xe38) && forwardClearance > straightProbe)
                forwardClearance = straightProbe;
        }
        if (fork->throttleDelta > 0.24f) {
        } else if (fork->throttleDelta > 0.19999999f) {
        } else if (fork->throttleDelta > 0.14999999f) {
        } else if (fork->throttleDelta > 0.099999995f) {
        }
        if (2.0f > forwardClearance || (fork->attachedLoadState == 1 && 2.5f > forwardClearance))
            forwardClearance = -1.0f;
        steerYaw = CHAR_GetLocalYaw(character) + 0x8000;
        reverseClearance = ForkliftClearance(&position, steerYaw, nullptr, 0.7f);
        steerYaw = steerYaw - fork->steerOffsetAngle;
        rearSteerProbe = ForkliftClearance(&position, steerYaw, nullptr, 0.7f);
        if (reverseClearance > rearSteerProbe)
            reverseClearance = rearSteerProbe;
        if (fork->steerOffsetAngle && 1.8f > ForkliftClearance(&position, CHAR_GetLocalYaw(character) - fork->steerOffsetAngle, nullptr, 0.6f))
            reverseClearance = -1.0f;
        if (1.3f > reverseClearance)
            reverseClearance = -1.0f;
        if (0.0f > forwardClearance && 0.0f > reverseClearance) {
            if (flmwGetSideClearance(character) & 1U)
                reverseClearance = 1.0f;
            else
                forwardClearance = 1.5f;
        }
    } else {
        reverseClearance = 10.0f;
        forwardClearance = reverseClearance;
    }

    if (forwardTrigger) {
        if (((float)(forwardTrigger)) / 255.0f * fork->tuning->maxForwardSpeed * (forwardClearance / 10.0f) > fork->driveSpeed) {
            if (fork->forkHeightMoveState != FORK_MOVE_LOWER_TARGET || !fork->attachedLoadState)
                fork->driveSpeed = SHEN_FMA(((float)(forwardTrigger >> 3)) / 32.0f, fork->tuning->throttleAccelStep, fork->driveSpeed);
        } else {
            fork->driveSpeed += 5.0f > forwardClearance ? fork->tuning->brakeStepTightClearance : fork->tuning->coastDecayStep;
            if (0.0f > fork->driveSpeed || 0.0f > forwardClearance) {
                if (fork->driveSpeed > 0.15f) {
                    fork->driveSpeed = 0.0f;
                    return FORK_UPDATE_FORWARD_IMPACT;
                }
                fork->driveSpeed = 0.0f;
            }
        }
    } else if (fork->driveSpeed > 0.0f) {
        fork->driveSpeed += 5.0f > forwardClearance ? fork->tuning->brakeStepTightClearance : fork->tuning->coastDecayStep;
        if (0.0f > fork->driveSpeed || 0.0f > forwardClearance) {
            if (fork->driveSpeed > 0.15f) {
                fork->driveSpeed = 0.0f;
                return FORK_UPDATE_FORWARD_IMPACT;
            }
            fork->driveSpeed = 0.0f;
        }
    }

    if (reverseTrigger) {
        if (fork->driveSpeed > ((float)(reverseTrigger)) / 255.0f * fork->tuning->maxReverseSpeed * (reverseClearance / 10.0f)) {
            if (fork->forkHeightMoveState != FORK_MOVE_LOWER_TARGET || !fork->attachedLoadState)
                fork->driveSpeed -= fork->tuning->throttleAccelStep * (((float)(reverseTrigger >> 3)) / 32.0f);
        } else {
            fork->driveSpeed -= 3.0f > reverseClearance ? fork->tuning->brakeStepTightClearance : fork->tuning->coastDecayStep;
            if (fork->driveSpeed > 0.0f || 0.0f > reverseClearance)
                fork->driveSpeed = 0.0f;
        }
    } else if (0.0f > fork->driveSpeed) {
        fork->driveSpeed -= 3.0f > reverseClearance ? fork->tuning->brakeStepTightClearance : fork->tuning->coastDecayStep;
        if (fork->driveSpeed > 0.0f || 0.0f > reverseClearance)
            fork->driveSpeed = 0.0f;
    }

    if (forwardTrigger && reverseTrigger) {
        if (fork->driveSpeed > 0.0f) {
            fork->driveSpeed += fork->tuning->brakeStepTightClearance;
            if (0.0f > fork->driveSpeed)
                fork->driveSpeed = 0.0f;
        } else {
            fork->driveSpeed -= fork->tuning->brakeStepTightClearance;
            if (fork->driveSpeed > 0.0f)
                fork->driveSpeed = 0.0f;
        }
    }
    if (fork->driveSpeed > fork->tuning->maxForwardSpeed)
        fork->driveSpeed = fork->tuning->maxForwardSpeed;
    if (fork->tuning->maxReverseSpeed > fork->driveSpeed)
        fork->driveSpeed = fork->tuning->maxReverseSpeed;
    if ((fork->inputMask & 0xff000000U) == 0 && fork->driveSpeed > 0.0f) {
        fork->driveSpeed = 0.0f;
        fork->throttleDelta = 0.0f;
        fork->moveDeltaZ = 0.0f;
        fork->moveDeltaX = 0.0f;
    }
    if ((fork->inputMask & 0x00ff0000U) == 0 && 0.0f > fork->driveSpeed) {
        fork->driveSpeed = 0.0f;
        fork->throttleDelta = 0.0f;
        fork->moveDeltaZ = 0.0f;
        fork->moveDeltaX = 0.0f;
    }
    if (fork->followerLoadIds != kForkliftNoFollowerList) {
        CheckFollowerLoadsNearCab(context, character);
        flmwSelectLoadCandidateInForkChannel(context, character);
    }

    if ((pressed & kButtonA) && fork->forkHeightMoveState == FORK_MOVE_IDLE) {
        if (fork->loadActionBlockState) {
            PlayForkliftContactSound(fork, 0x804a9U);
            if (fork->loadActionBlockState == LOAD_ACTION_HARD_BLOCK) {
                fork->driveSpeed = 0.0f;
                return FORK_UPDATE_LOAD_HARD_BLOCKED;
            }
        } else if (fork->engineEnabledFrames != 2 && fork->attachedLoadState == 1) {
            fork->driveSpeed = 0.0f;
            return ((int16_t)(((int8_t)(fork->engineEnabledFrames)) + 1));
        } else {
            switch (fork->loadSequencePhase) {
            case LOAD_SEQ_IDLE:
                if (forkAttachSelectedLoad(context, character, fork)) {
                    fork->targetForkHeight = 1.8f;
                    fork->forkHeightMoveState = FORK_MOVE_RAISE_TARGET;
                    fork->loadSequencePhase = LOAD_SEQ_CARRIED_RAISED_WAIT_DROP;
                } else {
                    fork->targetForkHeight = 1.5f;
                    fork->forkHeightMoveState = FORK_MOVE_RAISE_TARGET;
                    ++fork->loadSequencePhase;
                }
                break;
            case LOAD_SEQ_RETRY_PICKUP_AT_APPROACH_HEIGHT:
                forkAttachSelectedLoad(context, character, fork);
                fork->targetForkHeight = 1.8f;
                fork->forkHeightMoveState = FORK_MOVE_RAISE_TARGET;
                ++fork->loadSequencePhase;
                break;
            case LOAD_SEQ_CARRIED_RAISED_WAIT_DROP:
                if (((0.01f > fork->driveSpeed && fork->driveSpeed > -0.01f) || !fork->attachedLoadState) &&
                    !forkCheckRyoAgainstFollowerLoads(context, character, fork)) {
                    fork->targetForkHeight = 1.5f;
                    fork->forkHeightMoveState = FORK_MOVE_LOWER_TARGET;
                    ++fork->loadSequencePhase;
                }
                break;
            case LOAD_SEQ_DROP_PLACEMENT_CHECK:
                if ((0.01f > fork->driveSpeed && fork->driveSpeed > -0.01f) || !fork->attachedLoadState) {
                    if (forkAttachSelectedLoad(context, character, fork) || forkCheckPlacementAndRelease(context, character, fork)) {
                        fork->targetForkHeight = 1.8f;
                        fork->forkHeightMoveState = FORK_MOVE_RAISE_TARGET;
                        fork->loadSequencePhase = LOAD_SEQ_CARRIED_RAISED_WAIT_DROP;
                    } else {
                        fork->targetForkHeight = 0.001f;
                        fork->forkHeightMoveState = FORK_MOVE_LOWER_TARGET;
                        fork->loadSequencePhase = LOAD_SEQ_IDLE;
                    }
                }
                break;
            }
            if (fork->forkHeightMoveState)
                PlayForkliftContactSound(fork, fork->forkHeightMoveState == FORK_MOVE_RAISE_TARGET ? 0x1304a9U : 0x1104a9U);
        }
    }

    if (fork->forkHeightMoveState == FORK_MOVE_RAISE_TARGET) {
        if (fork->targetForkHeight > fork->forkHeight) {
            flmwRaiseForkHeightTowardTarget(context, fork, fork->targetForkHeight);
        } else {
            fork->forkHeight = fork->targetForkHeight;
            fork->forkHeightMoveState = FORK_MOVE_IDLE;
            PlayForkliftContactSound(fork, 0x604a9U);
        }
    } else if (fork->forkHeightMoveState == FORK_MOVE_LOWER_TARGET) {
        if (fork->forkHeight > fork->targetForkHeight) {
            flmwLowerForkHeightTowardTarget(context, fork, fork->targetForkHeight);
        } else {
            fork->forkHeight = fork->targetForkHeight;
            fork->forkHeightMoveState = FORK_MOVE_IDLE;
            PlayForkliftContactSound(fork, 0x404a9U);
            if (fork->attachedLoadState == 1) {
                if (!(fork->forkHeight > 0.001f)) {
                    forkliftDetach(fork);
                    PlayForkliftContactSound(fork, 0xa04a9U);
                } else if (!(fork->forkHeight + -0.01f > 1.5f) && !(1.5f > fork->forkHeight + 0.01f)) {
                    Vector3 carried;
                    int32_t index;
                    CHAR_GetPosition(fork->carriedLoad, &carried);
                    for (index = 0; SHEN_NAME_VALUE(fork->followerLoadIds[index]) != kForkliftNoFollowerId; ++index) {
                        Vector3 loadPosition;
                        Character *const load = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(fork->followerLoadIds[index]));
                        if (fork->carriedLoad == load)
                            continue;
                        CHAR_GetPosition(load, &loadPosition);
                        if (0.79999995f > CalculatePlanarMagnitude(loadPosition.x - carried.x, loadPosition.z - carried.z) && carried.y > loadPosition.y) {
                            forkliftDetach(fork);
                            PlayForkliftContactSound(fork, 0xa04a9U);
                            break;
                        }
                    }
                }
            }
        }
    }

    if ((fork->driveSpeed > 0.001f || -0.001f > fork->driveSpeed) && fork->steerOffsetAngle) {
        if (0.0f > ((float)(fork->steerOffsetAngle))) {
            fork->steerOffsetAngle += fork->tuning->steerCenterStep;
            if (fork->steerOffsetAngle > 0)
                fork->steerOffsetAngle = 0;
        }
        if (fork->steerOffsetAngle > 0) {
            fork->steerOffsetAngle -= fork->tuning->steerCenterStep;
            if (fork->steerOffsetAngle < 0)
                fork->steerOffsetAngle = 0;
        }
    }
    fork->steerLimit = ((uint16_t)(((int32_t)((fork->tuning->maxForwardSpeed - fork->driveSpeed) * 20.0f / fork->tuning->maxForwardSpeed * 8192.0f / 45.0f)))) + 2912;
    fork->steerStep = ((uint16_t)(((int32_t)((fork->tuning->maxForwardSpeed - fork->driveSpeed) * 0.9f / fork->tuning->maxForwardSpeed * 8192.0f / 45.0f)))) + 236;
    return FORK_UPDATE_OK;
}

void flmwUpdateMotionAndHelpers(ScenarioContext *context, Character *character) {
    Vector3 rim;
    Vector3 position;
    Vector3i angles;
    ForkliftWork *const work = FLMW_GetWork(character);
    TransformCharacterHierarchyZYX(CHAR_GetTransformNode(character));
    {
        int32_t steer;
        if (work->driveSpeed >= 0.0f)
            steer = (work->steerOffsetAngle * 12) / 16;
        else
            steer = work->steerOffsetAngle;
        flmwSetMotionDeltaFromThrottleAndSteer(context, character, work->driveSpeed, -steer);
    }
    if (!work->interactionProfile)
        UpdateForkliftObstacleAndLoads(context, character, work);
    if (work->followerLoadNearCab || work->manualCameraProbe) {
        Vector3i *const rotation = &angles;
        if (SHEN_NAME_VALUE(work->helperActorId0)) {
            int32_t turn;
            int32_t scale;
            HandModelWork *hand;
            Character *left;
            PushUnitMatrix();
            Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(work->steerOffsetAngle * 2)));
            position.x = 0.0f;
            position.y = 0.0f;
            position.z = -0.18f;
            Matrix4x4_TransformPoint(&position, &rim);
            Matrix4x4_RotateAroundX_Wrapper(0x2aaa);
            Matrix4x4_TransformPoint(&rim, &position);
            Matrix4x4_Pop(1);
            left = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->helperActorId0));
            position.x -= 0.03f;
            position.y += 1.2f;
            position.z += 0.02f;
            CHAR_SetLocalPosition(left, &position);
            scale = work->steerOffsetAngle;
            if (scale < 0)
                turn = -scale;
            else
                turn = scale;
            rotation->x = -turn + 0x438e;
            rotation->y = 0xe71c;
            rotation->z = 0;
            CHAR_SetLocalRotation(left, rotation);
            hand = HND_GetLeftWork(left);
            if (work->steerOffsetAngle < 0)
                scale = 3;
            else
                scale = 4;
            HND_SetRootRotation(hand, -(work->steerOffsetAngle * scale), 0, 0);
            if (CAME_GetAuthorGameState() != 0x11)
                CHAR_SetMotionFlags(left, 0, 0);
        }
        if (SHEN_NAME_VALUE(work->helperActorId1)) {
            Character *const right = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->helperActorId1));
            rim.x = 0.2729f;
            rim.y = 1.1f;
            rim.z = -0.0587f;
            CHAR_SetLocalPosition(right, &rim);
            rotation->x = 0xcaaa;
            rotation->y = 0x7c71;
            rotation->z = 0;
            CHAR_SetLocalRotation(right, rotation);
            if (CAME_GetAuthorGameState() != 0x11)
                CHAR_SetMotionFlags(right, 0, 0);
        }
    }
    if (work->forwardSoundBankId >= 0 && work->reverseSoundBankId >= 0) {
        float scaled;
        int16_t bias;
        int32_t forward;
        int32_t reverse;
        int32_t raw;
        float throttle;
        float product;
        const ForkliftDriveProfile *tuning;
        if (!work->inputMask) {
            scaled = 127.0f;
            bias = 0;
        } else {
            scaled = 123.0f;
            bias = 4;
        }
        throttle = work->throttleDelta;
        tuning = work->tuning;
        product = throttle * scaled;
        raw = ((int32_t)(product / tuning->maxForwardSpeed));
        if (raw < 0)
            forward = -raw;
        else
            forward = raw;
        forward += bias;
        raw = ((int32_t)(product / tuning->maxReverseSpeed));
        if (raw < 0)
            reverse = -raw;
        else
            reverse = raw;
        reverse += bias;
        if (throttle >= 0.0f) {
            if (work->activeDriveAudioBank) {
                PlayForkliftContactSound(work, 0xe04a9);
                shenExecuteAICACommand(0xa6, work->reverseSoundBankId, 0);
            }
            if (forward != ((int8_t)(work->forwardBankVolumeCache))) {
                shenExecuteAICACommand(0xa6, work->forwardSoundBankId, forward);
                work->forwardBankVolumeCache = ((uint8_t)(forward));
            }
            work->activeDriveAudioBank = 0;
            work->reverseBankVolumeCache = 0;
        } else {
            if (!work->activeDriveAudioBank) {
                PlayForkliftContactSound(work, 0xd04a9);
                shenExecuteAICACommand(0xa6, work->forwardSoundBankId, 0);
            }
            if (reverse != ((int8_t)(work->reverseBankVolumeCache))) {
                shenExecuteAICACommand(0xa6, work->reverseSoundBankId, reverse);
                work->reverseBankVolumeCache = ((uint8_t)(reverse));
            }
            work->activeDriveAudioBank = 1;
            work->forwardBankVolumeCache = 0;
        }
    }
    flmwApplyMotionDeltaToActor(character);
    if (work->interactionProfile)
        flmwApplyForkliftSpacingAssist(context, character);
}

static void BuildForkliftBox(CollisionQuery *query, const Vector3 *position, const Vector3 *points) {
    query->mode = CQ_Parallelogram;
    query->shape.parallelogram.origin.x = position->x + points[0].x;
    query->shape.parallelogram.origin.y = position->z + points[0].z;
    query->shape.parallelogram.edgeA.x = (position->x + points[1].x) - query->shape.parallelogram.origin.x;
    query->shape.parallelogram.edgeA.y = (position->z + points[1].z) - query->shape.parallelogram.origin.y;
    query->shape.parallelogram.edgeB.x = (position->x + points[2].x) - query->shape.parallelogram.origin.x;
    query->shape.parallelogram.edgeB.y = (position->z + points[2].z) - query->shape.parallelogram.origin.y;
}

static void BuildLoadFootprint(CollisionQuery *query, Character *character, const Vector3 *position) {
    Vector3 input;
    Vector3 points[3];
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(charaGetWorldYaw(character));
    input.x = input.z = -0.75f;
    input.y = 0.0f;
    Matrix4x4_TransformPoint(&input, &points[0]);
    input.x = 0.75f;
    Matrix4x4_TransformPoint(&input, &points[1]);
    input.x = -0.75f;
    input.z = 0.75f;
    Matrix4x4_TransformPoint(&input, &points[2]);
    Matrix4x4_Pop(1);
    BuildForkliftBox(query, position, points);
}

static bool ForkliftMapFootprintHit(const ForkliftWork *work, const CollisionQuery *query) {
    const uint8_t *const mask = work->attachedLoadState ? nullptr : g_flmwNoLoadFootprintMathFnMask;
    if (!COLS_QueryMapShape(query, mask))
        return false;
    return COLS_ResolveSelectedCollisionFunction()[-1] >= 0;
}

static void UpdateForkliftObstacleAndLoads(ScenarioContext *context, Character *character, ForkliftWork *work) {
    int32_t index;
    bool blocked;
    CollisionQuery carried;
    CollisionQuery shape;
    CollisionQuery body;
    CollisionQuery forks;
    Vector3 position;
    Vector3 input;
    Vector3 points[3];
    CHAR_GetPosition(character, &position);
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(work->moveYaw);
    charaGetWorldYaw(character);
    position.x += work->moveDeltaX;
    position.z += work->moveDeltaZ;
    input.x = -0.6f;
    input.y = 0.0f;
    input.z = -1.9f;
    Matrix4x4_TransformPoint(&input, &points[0]);
    input.x = 0.6f;
    Matrix4x4_TransformPoint(&input, &points[1]);
    input.x = -0.6f;
    input.z = 1.1f;
    Matrix4x4_TransformPoint(&input, &points[2]);
    BuildForkliftBox(&carried, &position, points);
    blocked = ForkliftMapFootprintHit(work, &carried);
    if (work->attachedLoadState == 1) {
        CHAR_GetLocalPosition(work->carriedLoad, &input);
        Matrix4x4_TransformPoint(&input, &position);
        CHAR_GetPosition(character, &input);
        position.x = position.x + input.x + work->moveDeltaX;
        position.z = position.z + input.z + work->moveDeltaZ;
        Matrix4x4_Push(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(CHAR_GetLocalYaw(work->carriedLoad));
        input.z = -0.8f;
        input.x = -0.8f;
        input.y = 0.0f;
        Matrix4x4_TransformPoint(&input, &points[0]);
        input.x = 0.8f;
        Matrix4x4_TransformPoint(&input, &points[1]);
        input.x = -0.8f;
        input.z = 0.8f;
        Matrix4x4_TransformPoint(&input, &points[2]);
        Matrix4x4_Pop(1);
        BuildForkliftBox(&carried, &position, points);
        if (ForkliftMapFootprintHit(work, &carried))
            blocked = true;
    }
    CHAR_GetPosition(character, &position);
    position.x += work->moveDeltaX;
    position.z += work->moveDeltaZ;
    input.x = -0.6f;
    input.y = 0.0f;
    input.z = -0.75f;
    Matrix4x4_TransformPoint(&input, &points[0]);
    input.x = 0.6f;
    Matrix4x4_TransformPoint(&input, &points[1]);
    input.x = -0.6f;
    input.z = 1.2f;
    Matrix4x4_TransformPoint(&input, &points[2]);
    BuildForkliftBox(&body, &position, points);
    input.x = -0.4f;
    input.z = -1.85f;
    Matrix4x4_TransformPoint(&input, &points[0]);
    input.x = 0.4f;
    Matrix4x4_TransformPoint(&input, &points[1]);
    input.x = -0.4f;
    input.z = -0.9f;
    Matrix4x4_TransformPoint(&input, &points[2]);
    BuildForkliftBox(&forks, &position, points);
    if (work->followerLoadIds != kForkliftNoFollowerList) {
        for (index = 0; SHEN_NAME_VALUE(work->followerLoadIds[index]) != kForkliftNoFollowerId; ++index) {
            Vector3 loadPosition;
            Character *const load = SCEN_FindCharacterByFunctionId(context, SHEN_NAME_VALUE(work->followerLoadIds[index]));
            CHAR_GetPosition(load, &loadPosition);
            if (work->carriedLoad != load) {
                BuildLoadFootprint(&shape, load, &loadPosition);
                if (work->attachedLoadState == 1 && ((work->forkHeight > 1.49f && loadPosition.y > 1.49f) || work->forkHeight < 1.51f) &&
                    COLS_TestShapeIntersection(&carried, &shape))
                    blocked = true;
                if (COLS_TestShapeIntersection(&body, &shape))
                    blocked = true;
                if (((work->forkHeight > 0.001f && work->forkHeight < 1.5f) || (work->forkHeight > 1.5f && loadPosition.y > 0.0109999991f) ||
                        (work->forkHeight == 1.5f && work->attachedLoadState == 1) || (work->forkHeight == 0.001f && work->attachedLoadState == 1)) &&
                    COLS_TestShapeIntersection(&forks, &shape))
                    blocked = true;
            }
        }
    }
    Matrix4x4_Pop(1);
    if (blocked) {
        PlayForkliftObstacleSound(work);
        work->driveSpeed = 0.0f;
        work->moveDeltaZ = 0.0f;
        work->moveDeltaX = 0.0f;
        work->moveYaw = charaGetWorldYaw(character);
    }
}

void flmwSetActorVisibility(ScenarioContext *context, uint32_t id, int32_t visible) {
    Character *character;
    Task *task;
    if (!id)
        return;
    character = SCEN_FindCharacterByFunctionId(context, id);
    task = CHAR_GetOwnerTask(character);
    CHAR_SetVisibilityEnabled(character, visible);
    CHAR_SetMotionFlags(character, 0, visible);
    HLib_DelayTask(task, ((uint32_t)(visible)));
}

void SetForkliftHelperVisibility(ScenarioContext *context, const ForkliftWork *work, int32_t visible) {
    flmwSetActorVisibility(context, SHEN_NAME_VALUE(work->helperActorId0), visible);
    flmwSetActorVisibility(context, SHEN_NAME_VALUE(work->helperActorId1), visible);
}

int32_t flmwGetSideClearance(Character *character) {
    int32_t yaw;
    uint32_t result;
    int32_t index;
    Vector3 position;
    CHAR_GetPosition(character, &position);
    yaw = charaGetWorldYaw(character);
    result = 0;
    for (index = 0; index < g_MOBJ_num_entries; ++index) {
        Vector3 current;
        const MobjCycle *const cycle = g_MOBJ_pData[index].ctx;
        current = cycle->pos;
        if (CalculatePlanarMagnitude(position.x - current.x, position.z - current.z) < 5.0f && cycle->obj) {
            Vector3 local;
            PushUnitMatrix();
            Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(-yaw)));
            current.x -= position.x;
            current.z -= position.z;

            Matrix4x4_TransformPoint(&current, &local);
            Matrix4x4_Pop(1);
            if (SHEN_FABS(local.x) < 1.3999999f)
                result |= local.z < 0.0f ? 1U : 2U;
        }
    }
    return result;
}

static float ForkliftClearance(const Vector3 *position, int32_t yaw, int32_t *hitYaw, float radius) {
    Vector3 direction;
    NavigationSweepRequest request;
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(yaw);
    direction.x = 0.0f;
    direction.y = 0.0f;
    direction.z = -1.0f;
    Matrix4x4_TransformPoint(&direction, &direction);
    Matrix4x4_Pop(1);
    request.position = position;
    request.direction = &direction;
    request.hitYaw = hitYaw;
    request.radius = radius;
    request.mask = 4;
    return navTraceMovement(&request);
}

void flmwUpdateAuthoredCameraBlend(ScenarioContext *context, ForkliftWork *work) {
    if (work->followerLoadNearCab || work->manualCameraProbe) {
        CAME_SetPlayerPositionBlendRate(1.0f);
        if (work->cameraBlendStep < 20) {
            const float step = (float)work->cameraBlendStep;
            ++work->cameraBlendStep;
            CAME_SetPlayerFollowDistance(4.2999997f - step * 0.21499997f);
            CAME_SetPlayerFollowHeight(2.32f - step * 0.058f);
            CAME_SetFieldOfView(CAME_GetFieldOfView() + 182);
        } else {
            ApplyPendingGameState(1);
            flmwSetActorVisibility(context, SHEN_NAME_VALUE(work->helperActorId0), 1);
            flmwSetActorVisibility(context, SHEN_NAME_VALUE(work->helperActorId1), 1);
            CAME_RequestPlayerBlend(0.0f, 0.0f, 0.19999999f, 1, 0, 0x71c, 0x3999);
        }
    } else {
        CAME_SetPlayerPositionBlendRate(0.25f);
        ApplyPendingGameState(0);
        CAME_SetPlayerFollowHeight(2.32f);
        CAME_SetPlayerFollowAngle(1.0999999f);
        CAME_SetPlayerFollowDistance(4.2999997f);
        CAME_SetFieldOfView(0x2aaa);
        CAME_ResetFollowCameraNullsub();
        CAME_SetConversationInactive(0);
        CAME_SetCollisionEnabled(1);
        flmwSetActorVisibility(context, SHEN_NAME_VALUE(work->helperActorId0), 0);
        flmwSetActorVisibility(context, SHEN_NAME_VALUE(work->helperActorId1), 0);
        if (work->cameraBlendStep)
            --work->cameraBlendStep;
    }
    g_ryoVehicleAlphaSteps = work->cameraBlendStep;
}

static void PlayForkliftContactSound(ForkliftWork *work, uint32_t command) {
    if (work->ownerCharacter == kForkliftPlayerId)
        shenExecuteAICACommand(command, 0, 0);
}

static void PlayForkliftObstacleSound(ForkliftWork *work) {
    if (work->throttleDelta > 0.04f || work->throttleDelta < -0.02f)
        PlayForkliftContactSound(work, 0x1004a9);
}

void flmwApplyForkliftSpacingAssist(ScenarioContext *context, Character *character) {
    SteeringShapeXZ center;
    SteeringShapeXZ shape;
    uint32_t names[5] = {SHEN_NAME4('F', 'R', 'K', '0'), SHEN_NAME4('F', 'R', 'K', '1'), SHEN_NAME4('F', 'R', 'K', '2'), SHEN_NAME4('F', 'R', 'K', '3'),
        SHEN_NAME4('F', 'R', 'K', '4')};
    uint32_t overlapped;
    ForkliftWork *work;
    int32_t index;
    BuildForkliftShape(character, &center);
    work = FLMW_GetWork(character);
    if (work->sideMode)
        center.push_resistance = 0xff;
    else
        center.push_resistance = 0x7f;
    overlapped = 0;
    for (index = 0; index < 5; ++index) {
        Character *const other = SCEN_FindCharacterByFunctionId(context, names[index]);
        if (other == character)
            continue;
        BuildForkliftShape(other, &shape);
        if (FLMW_GetWork(other)->sideMode)
            shape.push_resistance = 0xff;
        else
            shape.push_resistance = 0x7f;
        overlapped |= shenResolveSteeringShapeOverlapXZ(&center, &shape);
    }
    if (overlapped) {
        CHAR_SetLocalPosition(character, &center.center);
        if (!g_flmwSpacingAssistActive) {
            PlayForkliftContactSound(work, 0xb04a9);
            g_flmwSpacingAssistActive = 1;
        }
    } else if (work->ownerCharacter == kForkliftPlayerId) {
        g_flmwSpacingAssistActive = 0;
    }
}

void flmwUpdateForkliftProximityState(ScenarioContext *context) {
    SteeringShapeXZ shape;
    uint32_t names[5] = {SHEN_NAME4('F', 'R', 'K', '0'), SHEN_NAME4('F', 'R', 'K', '1'), SHEN_NAME4('F', 'R', 'K', '2'), SHEN_NAME4('F', 'R', 'K', '3'),
        SHEN_NAME4('F', 'R', 'K', '4')};
    int32_t index;
    for (index = 0; index < 5; ++index) {
        Character *const character = SCEN_FindCharacterByFunctionId(context, names[index]);
        ForkliftWork *const work = FLMW_GetWork(character);
        TransformCharacterHierarchyZYX(CHAR_GetTransformNode(character));
        BuildForkliftShape(character, &shape);
        if (ForkliftShapeHitsMap(&shape)) {
            if (((int8_t)(work->sideMode)) > 60)
                continue;
            if (index)
                ++work->sideMode;
            else
                work->sideMode = 30;
            PlayForkliftObstacleSound(work);
            work->driveSpeed = 0.0f;
            work->throttleDelta = 0.0f;
            work->moveDeltaZ = 0.0f;
            work->moveDeltaX = 0.0f;
            shape.center.x = work->sourcePositionX;
            shape.center.y = 0.0f;
            shape.center.z = work->sourcePositionZ;
            shape.yaw = work->sourceYaw;
            CHAR_SetLocalPosition(character, &shape.center);
            CHAR_SetLocalYaw(character, shape.yaw);
        } else if (index) {
            work->sideMode = 0;
        } else if (work->sideMode) {
            --work->sideMode;
        }
        if (!index)
            g_flmwPlayerForkProximityFrames = work->sideMode;
    }
}

static bool ForkliftShapeHitsMap(const SteeringShapeXZ *shape) {
    CollisionQuery query;
    bool result;
    query.mode = CQ_Parallelogram;
    query.shape.parallelogram.origin.x = shape->quad_corners[0].x;
    query.shape.parallelogram.origin.y = shape->quad_corners[0].z;
    query.shape.parallelogram.edgeA.x = shape->quad_corners[3].x - shape->quad_corners[0].x;
    query.shape.parallelogram.edgeA.y = shape->quad_corners[3].z - shape->quad_corners[0].z;
    query.shape.parallelogram.edgeB.x = shape->quad_corners[1].x - shape->quad_corners[0].x;
    query.shape.parallelogram.edgeB.y = shape->quad_corners[1].z - shape->quad_corners[0].z;
    result = false;
    if (COLS_QueryMapShape(&query, MAPCTRL_GetCollisionMask()))
        result = true;
    return result;
}

static void BuildForkliftShape(Character *character, SteeringShapeXZ *shape) {
    Vector3 position;
    OrientedSteeringQuadParams params;
    CHAR_GetLocalPosition(character, &position);
    shape->center.x = position.x;
    shape->center.y = position.y;
    shape->center.z = position.z;
    shape->yaw = ((int16_t)(charaGetWorldYaw(character)));
    shape->radius = 0.0f;
    params.center = &shape->center;
    params.yaw = shape->yaw;
    params.half_width = 1.45f;
    params.half_depth = 0.55f;
    params.yaw_offset = 0.39999998f;
    params.out_corners = shape->quad_corners;
    ApplyRotationMatrix(&params);
}

int32_t flmwGetRegionIndex(Character *character) {
    Vector3 position;
    int32_t index;
    const float *bound;
    static const uint32_t bounds[9][4] = {{0xc28b3333U, 0x42cb6666U, 0xc2813333U, 0x42dd6666U}, {0xc2f00000U, 0x42b40000U, 0xc2c80000U, 0x42c80000U},
        {0xc2a00000U, 0x42200000U, 0xc28c0000U, 0x42480000U}, {0xc1a00000U, 0x428c0000U, 0xc1200000U, 0x42a00000U},
        {0x41f00000U, 0x42a00000U, 0x42200000U, 0x42b40000U}, {0x42480000U, 0x42dc0000U, 0x428c0000U, 0x42f00000U},
        {0x41200000U, 0x43160000U, 0x41a00000U, 0x432a0000U}, {0x00000000U, 0x42dc0000U, 0x41200000U, 0x42f00000U},
        {0xc2813333U, 0x42cb6666U, 0xc26e6666U, 0x42dd6666U}};

    CHAR_GetLocalPosition(character, &position);
    bound = (const float *)bounds;
    index = 0;
    do {
        if (!(position.x < bound[0] || position.x > bound[2] || position.z < bound[1] || position.z > bound[3]))
            return index;
        ++index;
        bound += 4;
    } while (index < 9);
    return -1;
}

void flmwUpdateGlobalSoundFromForkliftState(ScenarioContext *context) {
    Vector3 source;
    Vector3 current;
    Vector3 position;
    uint32_t names[5] = {SHEN_NAME4('F', 'R', 'K', '0'), SHEN_NAME4('F', 'R', 'K', '1'), SHEN_NAME4('F', 'R', 'K', '2'), SHEN_NAME4('F', 'R', 'K', '3'), SHEN_NAME4('F', 'R', 'K', '4')};
    Character *nearest;
    Character *candidate;
    float closest;
    float distance;
    int32_t index;
    int32_t volume;
    CHAR_GetLocalPosition(SCEN_FindCharacterByFunctionId(context, names[0]), &source);
    closest = 1000000.0f;
    for (index = 1; index < 5; ++index) {
        candidate = SCEN_FindCharacterByFunctionId(context, names[index]);
        CHAR_GetLocalPosition(candidate, &current);
        distance = CalculateDistanceSquaredBetweenPoints(&source, &current);
        if (distance < closest) {
            position.x = current.x;
            position.y = current.y;
            position.z = current.z;
            nearest = candidate;
            closest = distance;
        }
    }
    volume = ((int32_t)((FLMW_GetWork(nearest)->throttleDelta * 123.0f) / 0.30549997f));
    if (volume < 0)
        volume = -volume;
    Execute3DSoundCommand(UINT32_MAX, g_flmwGlobalAicaBankId, &position, 5.0f, 20.0f, volume + 4);
}

float flmwDistanceToPointListSquared(Character *character, const Vector2 *points) {
    float closest;
    Vector3 position;
    CHAR_GetLocalPosition(character, &position);
    closest = 1000000.0f;
    for (; points->x < 10000.0f; ++points) {
        const float x = points->x - position.x;
        const float z = points->y - position.z;
        const float distance = SHEN_FMA(x, x, z * z);
        if (distance < closest)
            closest = distance;
    }
    return closest;
}
#endif

void Script_flmwAttachLoadActor(ScenarioContext *context, void *rawParams) {
    flmwAttachLoadActor(context, rawParams);
}

void Script_flmwFinalizeLoadDetach(ScenarioContext *context, void *rawParams) {
    flmwFinalizeLoadDetach(context, rawParams);
}

void Script_forkSetForkHeightTarget(ScenarioContext *context, void *rawParams) {
    forkSetForkHeightTarget(context, rawParams);
}

void Script_forkUpdateForkHeightLerp(ScenarioContext *context, void *rawParams) {
    forkUpdateForkHeightLerp(context, rawParams);
}

void Script_forkAttachLoadActor(ScenarioContext *context, void *rawParams) {
    forkAttachLoadActor(context, rawParams);
}

void Script_forkAdjustCharacterMovementBasedOnDistance(ScenarioContext *context, void *rawParams) {
    forkAdjustCharacterMovementBasedOnDistance(context, rawParams);
}

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void Script_forkSetForkHeightStepRate(ScenarioContext *context, void *rawParams) {
    forkSetForkHeightStepRate(context, rawParams);
}
#endif

void Script_flmwTriggerInteraction(ScenarioContext *context, void *rawParams) {
    flmwTriggerInteraction(context, rawParams);
}

void Script_forkSetSoundBankDetails(ScenarioContext *context, void *rawParams) {
    forkSetSoundBankDetails(context, rawParams);
}

void Script_flmwSetFollowerLoadIdList(ScenarioContext *context, void *rawParams) {
    flmwSetFollowerLoadIdList(context, rawParams);
}

void Script_flmwFreeFollowerLoadIds(ScenarioContext *context, void *rawParams) {
    flmwFreeFollowerLoadIds(context, rawParams);
}

void Script_flmwSetInputMask(ScenarioContext *context, void *rawParams) {
    flmwSetInputMask(context, rawParams);
}

void Script_ForkliftUtils(ScenarioContext *context, void *rawParams) {
    flmwForkliftUtils(context, rawParams);
}

void Script_flmwHandleInteractionState(ScenarioContext *context, void *rawParams) {
    flmwHandleScriptInteractionState(context, rawParams);
}

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && !(SHENMUE_IS_DEMO)
const ForkliftDriveProfile kDefaultForkliftDriveProfile = {
    7281, 218, 364, 0.005f, 0.099999994f, -0.08f, -0.03f, -0.007999999f, 0.48839998f, 0.39071998f, 1.28f};
#endif
