#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_FORK_DC_HPP)
#define SHENMUE_S1_TASK_FORK_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include "common/types_dc.h"
#include "s1/hlib_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/sond_dc.h"
#endif
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct ForkliftDriveProfile {
    int32_t maxSteerFixed16;
    int32_t steerStepFixed16;
    int32_t steerCenterStep;
    float throttleAccelStep;
    float maxForwardSpeed;
    float maxReverseSpeed;
    float brakeStepTightClearance;
    float coastDecayStep;
    float wheelDiameterA;
    float wheelDiameterB;
    float effectiveWheelbase;
};

#if SHENMUE_IS_DEMO
SHEN_INLINE constexpr ForkliftDriveProfile kPlayerForkliftDriveProfile = { 6553,
     327,
     109,
     0.0029f,
     0.18499999f,
     -0.09f,
     -0.008f,
     -0.004f,
     0.4884f,
     0.39072f,
     1.28f};
#else
SHEN_INLINE constexpr ForkliftDriveProfile kPlayerForkliftDriveProfile = {
    6553, 291, 163, 0.0048999996f, 0.3055f, -0.13f, -0.009f, -0.0045f, 0.4884f, 0.39072f, 1.28f};
#endif
extern const ForkliftDriveProfile kDefaultForkliftDriveProfile;
#define COMPONENT_FLMW ((shen_name)(SHEN_NAME4('F', 'L', 'M', 'W')))
#define FORKLIFT_LOAD_IDS ((shen_name)(SHEN_NAME4('F', 'O', 'K', 'N')))
#define kForkliftPlayerId ((shen_name)(SHEN_NAME4('A', 'K', 'I', 'R')))
#define kForkliftHelperLeft ((shen_name)(SHEN_NAME4('H', 'N', 'D', 'L')))
#define kForkliftHelperRight ((shen_name)(SHEN_NAME4('H', 'N', 'D', 'R')))
#define kForkliftNoFollowerId ((uint32_t)(0xffffffffU))
SHEN_INLINE shen_name *const kForkliftNoFollowerList = ((shen_name *)(UINTPTR_MAX));

#if SHENMUE_IS_DEMO

struct ForkliftWork {
    const ForkliftDriveProfile *tuning;
    float forkHeight;
    int32_t steerOffsetAngle;
    float driveSpeed;
    float previousForkHeight;
    float targetForkHeight;
    float goalDriveSpeedStep;
    Vector3 goalPosition;
    Character *carriedLoad;
    Character *visualOwner;
    shen_name ownerCharacter;
    int8_t attachedLoadState;
    SHEN_BYTE retained35;
    int8_t forkHeightLerpDone;
    int8_t stopOnGoalArrival;
    uint8_t goalDriveMode;
    SHEN_BYTE retained39[3];
    float throttleDelta;
    float moveDeltaX;
    float moveDeltaZ;
    float forkHeightStepRate;
    int32_t moveYaw;
    shen_name *followerLoadIds;
    shen_name pendingLoadCandidateId;
    uint8_t forkHeightMoveState;
    SHEN_BYTE retained59;
    int16_t retained5a;
    uint32_t inputMask;
    uint8_t loadActionBlockState;
    int8_t suppressHelperActors;
    uint8_t loadActionPhase;
    SHEN_BYTE retained63;
    shen_name helperActorId0;
    shen_name helperActorId1;
};









#else
enum ForkliftForkHeightMoveState SHEN_ENUM_BASE(uint8_t) { FORK_MOVE_IDLE = 0x0, FORK_MOVE_RAISE_TARGET = 0x1, FORK_MOVE_LOWER_TARGET = 0x2 };

enum ForkliftLoadActionBlockState SHEN_ENUM_BASE(uint8_t) { LOAD_ACTION_CLEAR = 0x0, LOAD_ACTION_SOFT_BLOCK = 0x1, LOAD_ACTION_HARD_BLOCK = 0x2 };

enum ForkliftLoadSequencePhase SHEN_ENUM_BASE(uint8_t) {
    LOAD_SEQ_IDLE = 0x0,
    LOAD_SEQ_RETRY_PICKUP_AT_APPROACH_HEIGHT = 0x1,
    LOAD_SEQ_CARRIED_RAISED_WAIT_DROP = 0x2,
    LOAD_SEQ_DROP_PLACEMENT_CHECK = 0x3
};

enum ForkliftInteractionPendingState SHEN_ENUM_BASE(uint8_t) {
    INTERACT_PENDING_NONE = 0x0,
    INTERACT_PENDING_CANCEL_RETURN = 0x1,
    INTERACT_PENDING_ACTION_RETURN = 0x2
};

enum ForkliftDriveAudioBankSide SHEN_ENUM_BASE(uint8_t) { DRIVE_AUDIO_FORWARD_BANK = 0x0, DRIVE_AUDIO_REVERSE_BANK = 0x1 };

enum ForkliftInteractionState SHEN_ENUM_BASE(uint8_t) { INTERACTION_INACTIVE = 0x0, INTERACTION_ACTIVE = 0x1 };

enum ForkliftDriveUpdateResult SHEN_ENUM_BASE(int16_t) {
    FORK_UPDATE_OK = 0x0,
    FORK_UPDATE_LOADED_ACTION_DENIED0 = 0x1,
    FORK_UPDATE_LOADED_ACTION_DENIED1 = 0x2,
    FORK_UPDATE_LOAD_HARD_BLOCKED = 0x3,
    FORK_UPDATE_FORWARD_IMPACT = 0x4
};

enum ForkliftUtilTargetMode SHEN_ENUM_BASE(int32_t) {
    FLMW_MODE_RETURN_ARG = -21,
    FLMW_MODE_SET_GLOBAL_FLAG = -15,
    FLMW_MODE_CLEAR_GLOBAL_FLAGS = -12,
    FLMW_MODE_GET_GLOBAL_FLAG = -11,
    FLMW_MODE_CLEAR_FOLLOWER_SNAPSHOT = -8
};

enum ForkliftUtilCommand SHEN_ENUM_BASE(int32_t) {
    FORK_CMD_SOUND_CONTROL = -109,
    FORK_CMD_CALC_START_LINE_CROSSING_TIME = -108,
    FORK_CMD_UPDATE_PROXIMITY_STATE = -107,
    FORK_CMD_DISTANCE_TO_POINT_LIST_SQ = -106,
    FORK_CMD_FIND_NEAREST_POINT_INDEX = -104,
    FORK_CMD_GET_REGION_INDEX = -103,
    FORK_CMD_SET_GOAL_SPEED_STEP = -102,
    FORK_CMD_SET_INTERACTION_PROFILE = -101,
    FORK_CMD_CALC_ANGLE_BETWEEN_POINTS = -100,
    FORK_CMD_HIDE_HELPER_ACTORS = -22,
    FORK_CMD_CLEAR_SAVED_LOAD_STATE = -20,
    FORK_CMD_RESTORE_LOAD_STATE = -19,
    FORK_CMD_SAVE_LOAD_STATE = -18,
    FORK_CMD_GET_ATTACHED_LOAD_ID = -17,
    FORK_CMD_ENGINE_BANK_ENABLE = -16,
    FORK_CMD_SET_ENGINE_AUDIO_VOLUME = -14,
    FORK_CMD_GET_THROTTLE_DELTA = -13,
    FORK_CMD_GET_SET_STEER_OFFSET = -10,
    FORK_CMD_SET_INTERACTION_STATE = -9,
    FORK_CMD_RESTORE_FOLLOWER_LOADS = -7,
    FORK_CMD_SNAPSHOT_FOLLOWER_LOADS = -6,
    FORK_CMD_SUPPRESS_ACTION_HOTKEYS = -5,
    FORK_CMD_GET_SET_FORK_HEIGHT = -4,
    FORK_CMD_RESET_DRIVE_INPUTS = -2,
    FORK_CMD_GET_FORK_HEIGHT_INTERP = -1,
    FORK_CMD_ENTER_FORKLIFT_CAMERA_MODE = 3
};

#define kForkliftDriverTake ((shen_name)(SHEN_NAME4('T', 'A', 'K', 'E')))
#define kForkliftDriverHtsi ((shen_name)(SHEN_NAME4('H', 'T', 'S', 'I')))
#define kForkliftDriverYohi ((shen_name)(SHEN_NAME4('Y', 'O', 'H', 'I')))

struct ForkliftWork {
    const ForkliftDriveProfile *tuning;
    void (*shadowCallback)(Character *);
    float forkHeight;
    int32_t steerOffsetAngle;
    float driveSpeed;
    float previousForkHeight;
    float targetForkHeight;
    Vector3 goalPosition;
    Character *carriedLoad;
    Character *visualOwner;
    shen_name ownerCharacter;
    int8_t attachedLoadState;
    int8_t forkHeightLerpDone;
    int8_t stopOnGoalArrival;
    uint8_t goalDriveMode;
    uint8_t interactionProfile;
    uint8_t sideMode;
    SHEN_BYTE retained3a[2];
    float throttleDelta;
    float moveDeltaX;
    float moveDeltaZ;
    float forkHeightStepRate;
    int32_t moveYaw;
    float goalDriveSpeedStep;
    float sourcePositionX;
    float sourcePositionZ;
    int32_t sourceYaw;
    shen_name *followerLoadIds;
    shen_name pendingLoadCandidateId;
    shen_name attachedLoadId;
    uint32_t inputMask;
    shen_name helperActorId0;
    shen_name helperActorId1;
    int16_t cameraBlendStep;
    uint8_t followerLoadNearCab;
    uint8_t manualCameraProbe;
    uint8_t forkHeightMoveState;
    uint8_t loadActionBlockState;
    uint8_t loadSequencePhase;
    uint8_t interactionPendingState;
    int16_t forwardSoundBankId;
    int16_t reverseSoundBankId;
    int32_t steerLimit;
    int32_t steerStep;
    uint8_t retained8c;
    uint8_t suppressActionHotkeys;
    uint8_t activeDriveAudioBank;
    uint8_t interactionState;
    uint8_t steerRecenterMode;
    uint8_t forwardBankVolumeCache;
    uint8_t reverseBankVolumeCache;
    uint8_t engineEnabledFrames;
};
















float MapProbe_UpdateIntersectionStateAtPoint(const Vector3 *position);
ForkliftWork *FLMW_GetWork(Character *character);
void flmwProcessShadowCallback(Character *character);
void flmwDetachChildChainPreserveWorldYaw(Character *character, ForkliftWork *work);
void flmwApplyOwnerPosRot(Character *character, ForkliftWork *work);
extern uint8_t g_flmwPlayerDriveActive;
extern uint8_t g_flmwForwardInputPressed;
extern uint8_t g_flmwPlayerForkProximityFrames;
extern uint8_t g_flmwSpacingAssistActive;
extern int16_t g_ryoVehicleAlphaSteps;
extern int16_t g_flmwGlobalAicaBankId;
extern uint8_t g_flmwNoLoadFootprintMathFnMask[32];
struct ForkliftLoadSnapshot {
    Vector3 position;
    int32_t yaw;
};

extern ForkliftLoadSnapshot g_flmwFollowerLoadSnapshots[20];
extern Vector3 g_flmwSavedForkliftPosition;
extern Vector3 g_flmwSavedLoadPosition;
extern shen_name g_flmwSavedLoadId;
extern int32_t g_flmwSavedForkliftYaw;
extern int32_t g_flmwSavedLoadYaw;
extern int16_t g_flmwSavedLoadSequencePhase;
float flmwGetMaximumForwardSpeed(ForkliftWork *work);
void flmwUpdateForkliftProximityState(ScenarioContext *context);
void flmwApplyForkliftSpacingAssist(ScenarioContext *context, Character *character);
void flmwUpdateAuthoredCameraBlend(ScenarioContext *context, ForkliftWork *work);
float normalizeDifference(const float *first, const float *second);
float flmwDistanceToPointListSquared(Character *character, const Vector2 *points);
uint32_t FindNearestPointIndex(Character *character, int32_t route, int32_t volume, const Vector2 *points);
int32_t flmwGetRegionIndex(Character *character);
int32_t CalculateAngleBetweenPoints(Character *character, int32_t current, int32_t count, const Vector2 *points);
void flmwUpdateGlobalSoundFromForkliftState(ScenarioContext *context);
void flmwSetActorVisibility(ScenarioContext *context, uint32_t id, int32_t visible);
void CAME_SetAnalogInputEnabled(int32_t enabled);
void CAME_SetOverrideActive(int32_t active);
void CAME_SetConversationInactive(int32_t inactive);
float CAME_SetDistanceOffset(float distance);
void CAME_SetHeightClampBlend(float scale, uint8_t enabled);
float CAME_SetPlayerFollowHeight(float height);
float CAME_SetPlayerFollowAngle(float angle);
float CAME_SetPlayerFollowDistance(float distance);
void CAME_SetFieldOfView(int32_t fieldOfView);
void CAME_ResetFollowCameraNullsub();
void LGHT_SetSelectionCapacity(uint32_t count);
#endif
void AllocFLMW(Character *character);
void FLMW_Callback(Character *character, void *work);
void flmwRaiseForkHeightTowardTarget(ScenarioContext *context, ForkliftWork *work, float height);
void flmwLowerForkHeightTowardTarget(ScenarioContext *context, ForkliftWork *work, float height);
int32_t flmwDistanceToGoal(Character *character, ForkliftWork *work, float *distance);
void flmwSetMotionDeltaFromThrottleAndSteer(ScenarioContext *context, Character *character, float speed, int32_t steer);
void flmwApplyMotionDeltaToActor(Character *character);
void flmwSelectLoadCandidateInForkChannel(ScenarioContext *context, Character *character);

#if SHENMUE_IS_DEMO
int32_t flmwGetSideClearance(ScenarioContext *context, Character *character);
#else
int32_t flmwGetSideClearance(Character *character);
#endif

int16_t flmwUpdateDriveLiftAndCarryState(ScenarioContext *context, Character *character);
void flmwUpdateMotionAndHelpers(ScenarioContext *context, Character *character);
int32_t forkAttachSelectedLoad(ScenarioContext *context, Character *character, ForkliftWork *work);
void forkliftDetach(ForkliftWork *work);
int32_t forkCheckPlacementAndRelease(ScenarioContext *context, Character *character, ForkliftWork *work);
int32_t forkCheckRyoAgainstFollowerLoads(ScenarioContext *context, Character *character, ForkliftWork *work);
void flmwSendPlayerSoundCommand(ForkliftWork *work, uint32_t command);
void flmwHandleInteractionState(ScenarioContext *context, Character *character);

extern int32_t g_bCameraVehicleFlag;
extern int32_t g_vehicleGlobalFlagGate;
int32_t GetVehicleCameraMode();
int32_t GetVehicleCameraYaw();
void InitializeMapVehicleState();
#if SHENMUE_IS_S1
int32_t FLMW_IsWatchInteractionActive();
void ResetForkliftInputState();
int32_t flmwGetVehicleAlphaSteps();
void flmwAttachLoadActor(ScenarioContext *context, void *rawParams);
void flmwFinalizeLoadDetach(ScenarioContext *context, void *rawParams);
void forkSetForkHeightTarget(ScenarioContext *context, void *rawParams);
void forkUpdateForkHeightLerp(ScenarioContext *context, void *rawParams);
void forkAttachLoadActor(ScenarioContext *context, void *rawParams);
void forkAdjustCharacterMovementBasedOnDistance(ScenarioContext *context, void *rawParams);
void flmwTriggerInteraction(ScenarioContext *context, void *rawParams);
void forkSetSoundBankDetails(ScenarioContext *context, void *rawParams);
void flmwSetFollowerLoadIdList(ScenarioContext *context, void *rawParams);
void flmwFreeFollowerLoadIds(ScenarioContext *context, void *rawParams);
void flmwSetInputMask(ScenarioContext *context, void *rawParams);
void flmwForkliftUtils(ScenarioContext *context, void *rawParams);
void flmwHandleScriptInteractionState(ScenarioContext *context, void *rawParams);
#endif

#endif

#endif
