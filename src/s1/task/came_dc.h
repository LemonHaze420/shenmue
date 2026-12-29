#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CAME_DC_HPP)
#define SHENMUE_S1_TASK_CAME_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include <stdbool.h>
#include <stdint.h>
void CAME_SetTurnYawOffset(int32_t yaw);
int32_t CAME_IsPointInTerrainTriangle(const Vector3 *first, const Vector3 *second, const Vector3 *third, const Vector3 *position);
int32_t CAME_IsPointInTerrainQuad(const Vector3 *first, const Vector3 *second, const Vector3 *third, const Vector3 *fourth, const Vector3 *position);

#endif

#include "common/math_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/char_dc.h"
#include <stdbool.h>
#include <stdint.h>

bool CAME_IsLookAtEnabled();
void CAME_SetLookAtEnabled(int32_t enabled);
void CAME_SetAnalogInputEnabled(int32_t enabled);
int32_t CAME_GetAnalogInputEnabled();
void CAME_ResetFollowBlendForTurn();

struct CameTaskDataPrefix {
    uint32_t flags;
    int32_t authorState;
    CharacterNodePrefix eyeNode;
    CharacterNodePrefix targetNode;
    Vector3 eye;
    Vector3 target;
    int32_t yaw;
    Matrix4x4 view;
    int32_t baseFieldOfView;
    int32_t verticalFieldOfView;
    int32_t horizontalFieldOfView;
    int32_t rollAngle;
    SHEN_BYTE sequenceParameters[0x40];
    float verticalCullTangent;
    float horizontalCullTangent;
    float primaryLodDistance;
    float secondaryLodDistance;
    int32_t pendingState;
    int32_t previousAuthorState;
    Vector3 previousTarget;
    Vector3 previousEye;
    Vector3 eyeBlendFactors;
    Vector3 targetBlendFactors;
};

SHEN_INLINE SHEN_CONSTEXPR const char *kScene80CameraAreas[8] = {"SYPF", "CHAF", "KOTF", "GICF", "HGRF", "HGYF", "HGMF", "HGSF"};
extern int32_t g_tmp_cam_rot_z_adj;
void CAME_SetViewYawOffset(int32_t angle);
void CAME_SetEyeBlendFactors(const Vector3 *factors);
void CAME_SetTargetBlendFactors(const Vector3 *factors);
extern Vector3 g_tmp_interpolated_camrot;
extern float g_cam_shake_prev;
extern float g_cam_shake_curr;
extern float g_cam_shake_damp;
extern int32_t g_CameraZoomState;
extern float g_tmp_cam_factor;
extern int32_t g_Fov_CameraMode;
extern int32_t g_LookAroundViewMode;
extern int32_t g_NeedsCameraUpdate;
extern int32_t g_faceCameraSavedFieldOfView;
void CAME_SetZoomState(int32_t state);
float CAME_GetTemporaryAngleDegrees(bool secondary);
extern int32_t g_cameraOverrideMode;
extern int32_t g_cameraAuthorMode;
extern int32_t g_CameraFOVState;
extern int32_t g_CameraOverrideActiveFlag;
extern int32_t g_cameraFocusMode;
extern int32_t g_faceCameraTransitionFrame;
extern Vector3 g_faceCameraPreviousEye;
extern Vector3 g_faceCameraOuterEye;
extern Vector3 g_faceCameraTransitionStep;
void CAME_UpdateFaceDemoCamera();
void CAME_UpdateFaceDemoControls();
void CAME_AddEyeOffset(float x, float y, float z);
extern Vector3 g_smoothedCameraEye;
extern Vector3 g_smoothedCameraTarget;
extern int32_t g_terrainCameraAdjustmentEnabled;
extern int32_t g_terrainCameraAdjustmentState;
extern const Vector3 *g_terrainCameraTargetAnchor;
extern Vector3 g_terrainCameraTargetStorage;
extern Vector3 g_cameraTerrainOrigin;

struct CameraTerrainVertex {
    Vector3 position;
    SHEN_BYTE retainedc[0xc];
};
struct CameraTerrainMeshPrefix {
    SHEN_BYTE retained0[8];
    CameraTerrainVertex *vertices;
    SHEN_BYTE retainedc[4];
    int32_t columns;
    int32_t rows;
};

extern CameraTerrainVertex *g_cameraTerrainGrid;
extern int32_t g_cameraTerrainGridDimension;
extern Vector2 g_cameraTerrainExtents;
extern const CameraTerrainMeshPrefix *g_cameraTerrainMesh;
extern int32_t isScriptedCameraActive;
extern int32_t isPerspectiveTransitionActive;
extern int32_t g_developerCameraEnabled;
extern int32_t g_developerCameraCapturePending;
extern int32_t g_dCameraState;
extern CharacterIterator g_developerCameraCharacterIterator;
void DeveloperCamera_SetEnabled(int32_t enabled);
int32_t DeveloperCamera_NextCharacter();
void DeveloperCamera_RetireCharacter(Character *character);
int32_t IsDeveloperCameraEnabled();
int32_t DeveloperCamera_BlocksGameCamera();
void DeveloperCamera_SetScenarioHidden(int32_t hidden);
void CAME_InitializeTerrainAdjustment(int32_t enabled);
void CAME_SetTerrainTarget(int32_t state, const Vector3 *target);
void CAME_ApplyTerrainAdjustment();
float CAME_GetTerrainHeight(const Vector3 *position);
int32_t CAME_QueryTerrainGridTriangle(Vector3 *triangle, const Vector3 *position);
int32_t CAME_QueryTerrainMeshTriangle(const CameraTerrainMeshPrefix *mesh, Vector3 *triangle, const Vector3 *position);
void CAME_ResetPerspectiveTransitions();
uint32_t CAME_HasPerspectiveTransitions();
extern float CameraDistanceFromPlayer;
extern float CameraHeightAbovePlayer;
extern float CameraHeightAbovePlayer_MAX;
extern float CameraYAngle;
float CAME_SetPlayerFollowDistance(float distance);
float CAME_GetPlayerFollowDistance();
float CAME_SetPlayerFollowHeight(float height);
float CAME_GetPlayerFollowHeight();
float CAME_SetPlayerFollowAngle(float angle);
extern int32_t g_bIsConversationCamInactive;
extern int32_t g_CameraCollisionEnabled;
extern int32_t g_cam_frm_counter;
extern int32_t g_playerFollowUpdateState;
#define CAMERA_REVERSE_BLEND_REGION ((shen_name)(SHEN_NAME4('C', 'A', 'M', '1')))
#define CAMERA_HEIGHT_BIAS_REGION ((shen_name)(SHEN_NAME4('C', 'A', 'M', '3')))
extern float g_followCameraFacingBlend;
extern int32_t playerFacingAngle;
extern float g_followCameraCollisionDistance;
extern float g_CameraRetractionLimit;
extern int32_t g_followCameraFacingMode;
extern float g_followCameraTargetBlendRate;
extern float g_followCameraProbeDistance;
extern float g_CameraBlendProgress;
extern float g_CameraBlendSpeed;
extern int32_t g_followCameraFadeFrames;
extern int32_t g_cam1_intersect_status;
extern Vector3 g_tmp_velocity_vec_0;
extern Vector3 g_tmp_velocity_vec;
void CAME_UpdateCam1Region(const Vector3 *position);
void CAME_SetCam1RegionState(int32_t state);
int32_t CAME_GetCam1RegionState();
void CAME_ComputeThirdPersonPose(Character *character, Vector3 *eye, Vector3 *target, int32_t mode);
void CAME_CalculateFollowOffset(Vector3 *offset);
void CAME_ComputeLocalFollowEye(Vector3 *eye);
int32_t CAME_GetFollowFacingYaw();
float CAME_GetFollowHeightBias(const Vector3 *position);
void CAME_RestorePlayerOpacity();
void CAME_SmoothFollowPoint(const Vector3 *desired, Vector3 *current, Vector3 *velocity);
bool CAME_IsAutomaticHeightEnabled();
int32_t CAME_TestFollowSegment(const Vector3 *start, const Vector3 *end, float radius);
int32_t CAME_ClampCameraSegment(const Vector3 *start, const Vector3 *end, Vector3 *output, const uint8_t *mask, int32_t checkCharacters, float radius);
void CAME_ClampCameraSegmentForPlayer(const Vector3 *start, const Vector3 *end, Vector3 *output, float radius);
void CAME_ResetFollowViewSide();
void CAME_SetFollowViewSide(int32_t side);
void CAME_SetFollowFacingMode(int32_t mode);
void CAME_SetFollowRetractionLimit(float limit);
void CAME_SetFollowFacingBlend(float blend);
void CAME_ClearReverseFollowView();
void CAME_BeginFollowFade();
void RotateAroundYAndTransformWorldCoords(const Vector3 *offset, Vector3 *output, const Vector3 *anchor, int32_t yaw);
void UpdateThirdPersonCamera();
void ryoApplyCameraSmoothingAndCollisionTrans();
extern int32_t g_VF_camera_active;
extern uint32_t g_combatCameraAvailability;
#include "s1/task/conv_dc.h"
typedef ConversationVectorSmoothingState CameraPointSmoothingWork;
extern Vector3 g_combatCameraEye;
extern Vector3 g_combatCameraTarget;
extern CameraPointSmoothingWork g_combatCameraEyeSmoothing;
extern CameraPointSmoothingWork g_combatCameraTargetSmoothing;
extern VFMADataPrefix *g_combatCameraWork;
extern Vector3 g_combatCameraFramingOffset;
extern int16_t g_combatCameraPitch;
extern int16_t g_combatCameraYaw;
extern int32_t g_combatCameraFocusFrames;
extern int32_t g_combatCameraInterveningFrames;
extern int32_t g_combatCameraDuelFrames;
extern int32_t g_combatCameraCollisionFrames;
extern int32_t g_combatCameraOrbitHoldFrames;
extern int16_t g_combatCameraOrbitYaw;
extern int32_t g_combatCameraOrbitDirection;
void UpdateCombatCamera();
extern const Vector3 kCombatCameraRegionAnchors[3];
void CAME_ClampCombatTargetStep(Vector3 *position, const Vector3 *previous);
void CAME_RotateCombatOffset(int32_t angle, float *x, float *z);
void CAME_SelectCombatRegionAnchor(const Vector3 *position, Vector3 *anchor);
int32_t CAME_ClampCombatSegment(const Vector3 *start, const Vector3 *end, Vector3 *output, float radius);
void CAME_SetPointForwardAcceleration(CameraPointSmoothingWork *work, float acceleration);
void CAME_SmoothPoint(CameraPointSmoothingWork *work, Vector3 *point);
void shenTransitionToCam3();

struct CameraTrackedPointWork {
    float deadZone;
    float stopDistanceRatio;
    float speedLimitRatio;
    float forwardAcceleration;
    float reverseAcceleration;
    SHEN_BYTE retained14[4];
    float damping;
    float finalBlendSlope;
    float finalBlendBase;
    float finalBlendMinimum;
    Vector3 requested;
    Vector3 smoothed;
    Vector3 velocity;
    Vector3 position;
};

struct CameraParameterAssignment {
    float *parameter;
    float value;
};

extern const float kTwoCharacterMotionParameters[4][6];
SHEN_INLINE constexpr float kTwoCharacterFinalBlendParameters[2][3] = {{0.79999995f, 0.24f, 0.16f}, {0.39999998f, 0.32f, 0.24f}};
SHEN_INLINE constexpr uint32_t kTwoCharacterPresetValueBits[5][9] = {
    {0x3ea3d70aU, 0x3ea3d70aU, 0x3eccccccU, 0x3e75c28fU, 0x415c0000U, 0x3dc49ba5U, 0x3e23d70aU, 0x3ea3d70aU, 0x40333333U},
    {0x3f23d70aU, 0x3f23d70aU, 0x3f4cccccU, 0x3ef5c28fU, 0x41dc0000U, 0x3c83126eU, 0x00000000U, 0x3eccccccU, 0x404cccccU},
    {0x3f23d70aU, 0x3f23d70aU, 0x3f4cccccU, 0x3ef5c28fU, 0x41dc0000U, 0x3c83126eU, 0x3fccccccU, 0x3e75c28fU, 0x40199999U},
    {0x3f23d70aU, 0x3f23d70aU, 0x3f4cccccU, 0x3ef5c28fU, 0x41dc0000U, 0x3c83126eU, 0xbeccccccU, 0x3ea3d70aU, 0x40199999U},
    {0x3ea3d70aU, 0x3ea3d70aU, 0x3eccccccU, 0x3e75c28fU, 0x415c0000U, 0x3dc49ba5U, 0x3e23d70aU, 0x3ea3d70aU, 0x40200000U}};
struct CameraTwoCharacterGeometryProfile {
    float minimumFloorHeight;
    float maximumDistance;
    float maximumVerticalDistance;
    float maximumEyeTargetHeight;
};

SHEN_INLINE constexpr CameraTwoCharacterGeometryProfile kTwoCharacterGeometryProfiles[5] = {
    { 0.0f,  4.0f,  16.0f,  6.0f},
    { 4.8999996f,  32.0f,  16.0f,  6.0f},
    { 2.5f,  28.0f,  12.0f,  6.0f},
    { 0.0f,  32.0f,  16.0f,  6.0f},
    { 3.6999998f,  32.0f,  16.0f,  6.0f}};
extern int32_t g_twoCharacterGeometryProfile;
extern Character *g_twoCharacterSubjects[2];
extern MotionInformationPrefix *g_twoCharacterMotions[2];
extern uint32_t g_twoCharacterSubjectFlags[2];
extern uint32_t g_twoCharacterSubjectAuxiliaryFlags[2];
extern CameraTrackedPointWork g_twoCharacterSubjectPoints[2];
extern CameraTrackedPointWork g_twoCharacterEye;
extern CameraTrackedPointWork g_twoCharacterTarget;
extern float g_twoCharacterParameters[21];
extern CameraParameterAssignment g_twoCharacterParameterPresets[5][10];
extern int32_t g_twoCharacterHalfFieldOfView;
extern uint32_t g_twoCharacterCameraFlags;
extern int32_t g_twoCharacterResetFrames;
extern int32_t g_twoCharacterPreset;
extern int32_t g_twoCharacterTargetPreset;
extern int32_t g_twoCharacterYaw;
extern float g_twoCharacterYawVelocity;
extern int32_t g_twoCharacterYawHoldFrames;
void CAME_BindTwoCharacterSubjects(Character *first, Character *second);
void CAME_InitializeTrackedCharacterPoint(CameraTrackedPointWork *work, Character *character);
void CAME_ConfigureTrackedPointMotion(CameraTrackedPointWork *work, const float *parameters);
void CAME_ConfigureTrackedPointFinalBlend(CameraTrackedPointWork *work, const float *parameters);
void CAME_InitializeTwoCharacterTracking();
void CAME_InitializeTwoCharacterParameters();
void CAME_ResetTwoCharacterPreset(int32_t preset);
void CAME_SetTwoCharacterParameterOffset(float value);
void CAME_UpdateTwoCharacterPreset();
void CAME_UpdateTwoCharacterYaw();
float CAME_GetTwoCharacterViewScale();
void CAME_RotateTwoCharacterOffset(Vector3 *offset, int32_t yaw);
void CAME_ComputeTwoCharacterPose();
void CAME_UpdateTwoCharacterSubjects();
void CAME_SmoothTrackedPoint(CameraTrackedPointWork *work, int32_t collision);
void CAME_SmoothTwoCharacterSubjects();
void CAME_SmoothTwoCharacterCameraPoints();
void CAME_FinalizeTrackedPoint(CameraTrackedPointWork *work, int32_t collision);
void CAME_FinalizeTwoCharacterCameraPoints();
void CAME_InitializeTwoCharacterCamera();
void CAME_UpdateTwoCharacterCamera();
void CAME_FollowDistanceNullsub(float distance, int32_t mode);
void CAME_FollowTargetNullsub(int32_t mode);
void CAME_SetCombatCameraActive(int32_t active);
void CAME_SetCombatCameraAvailability(uint32_t availability);
int32_t IsCombatCameraActive();
float CAME_GetPlayerFollowAngle();
void CAME_InitializePlayerFollow();

struct CameraPlayerState {
    Vector3 position;
    Vector3 headAnchor;
    Vector3 motionDelta;
    int32_t animationState;
    int32_t yaw;
    int32_t previousYawDelta;
    Character *owner;
    CharacterNodePrefix *node;
};

extern CameraPlayerState g_playerCameraState;
extern int32_t g_camera_rot_step_lock;
extern int32_t useAnalogInput;
extern uint8_t rawAnalogInputValue;
extern int16_t g_curr_look_around_frms;
extern int32_t g_look_around_angle_x;
extern int32_t g_look_around_angle_y;
extern int32_t g_playerCameraAngles_0;
extern int32_t g_playerCameraAngles_1;
extern int32_t g_ctrlLookAtEnabled;
extern int32_t g_ctrl_set_lookat;
extern float g_lookAroundCameraBias;
extern float g_lookAroundCameraDistance;
extern Vector3 g_lookAroundHeadAnchor;
extern float g_curr_look_around_factor;
extern int32_t g_ctrlLookAtYaw;
extern int32_t g_ctrlLookAtPitch;
extern int32_t g_ctrlLookAtAppliedYaw;
extern int32_t g_ctrlLookAtAppliedPitch;
extern Vector3 g_ctrlLookAtPoint;
extern int32_t g_turnYawOffsetActive;
extern int32_t g_turnYawOffsetFromAccum;
int32_t CAME_GetPlayerFacingYaw();
int32_t CAME_UpdatePlayerState(CameraPlayerState *state);
float CAME_GetDirectionAngles(const Vector3 *direction, int32_t *yaw, int32_t *pitch);
void CAME_BlendVectors(Vector3 *output, const Vector3 *first, const Vector3 *second, float weight);
int32_t ApplyAnalogStickRotationSmoothing(int32_t angle, int32_t target, int32_t frames);
void ctrlSeedLookAtFromHeadAngles();
int32_t CAME_IsLookAroundPoseBlocked();
int32_t ctrlUpdateCameraLookAtVectors();
void ctrlResetCharaLookAtPositionIfNeeded(int32_t updated);
int32_t CAME_GetDampingMode();
int32_t CAME_ShouldApplyDamping();
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
#include <stdbool.h>
#include <stdint.h>

extern Vector3 g_combatCameraEye;
extern Vector3 g_combatCameraTarget;
extern Vector3 g_combatCameraEyeStep;
extern Vector3 g_combatCameraTargetStep;
extern int32_t g_combat_cam_coli_hit_flag;
extern int32_t g_combat_cam_range_bias_frms;
extern int32_t g_combat_cam_duel_low_angle_frms;
extern Vector3 g_combat_cam_collision_offset_smooth;
extern int32_t g_combat_cam_focus_blend_frms;
extern Vector3 g_combat_cam_offset_smooth;
extern int32_t g_combat_cam_collision_lift_frms;

struct CameState {
    uint32_t flags;
    int32_t authorState;
    CharacterIdTransform eyeNode;
    CharacterIdTransform targetNode;
    Vector3 eye;
    Vector3 target;
    int32_t yaw;
    Matrix4x4 view;
    int32_t baseFieldOfView;
    int32_t verticalFieldOfView;
    int32_t horizontalFieldOfView;
    int32_t rollAngle;
    SHEN_BYTE sequenceParameters[0x40];
    float verticalCullTangent;
    float horizontalCullTangent;
    float primaryLodDistance;
    float secondaryLodDistance;
    float tertiaryLodDistance;
    int32_t pendingState;
    int32_t previousAuthorState;
    Vector3 previousEye;
    Vector3 previousTarget;
    Vector3 eyeBlendFactors;
    Vector3 targetBlendFactors;
};

void CAME_CopyViewMatrix(Matrix4x4 *matrix);
#endif

struct CameraOrbitWork {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    Vector3 orbit;
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
    Vector2 orbit;
#endif
    int32_t yaw;
    int32_t pitch;
    int32_t targetYaw;
    int32_t targetPitch;
    int32_t interpolationEnabled;
    float interpolationState;
};

extern CameraOrbitWork g_tmp_cam_fstep_0;
extern CameraOrbitWork g_cam_target_orbit_state;

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
extern uint32_t g_playerCameraBlendFlags;
extern int16_t g_playerCameraBlendInputX;
extern int16_t g_playerCameraBlendInputY;
extern CameraOrbitWork g_playerCameraEyeOrbit;
extern CameraOrbitWork g_playerCameraTargetOrbit;
extern Vector3 g_playerCameraBlendOffset;
extern int32_t g_playerCameraBlendInputMode;
extern int32_t g_playerCameraBlendYawOffset;
extern int32_t g_playerCameraBlendPitchOffset;
extern int32_t g_playerCameraBlendFieldOfView;
extern int32_t g_playerCameraBlendState;
void CAME_RequestPlayerBlend(float x, float y, float z, int32_t inputMode, int32_t yaw, int32_t pitch, int32_t fieldOfView);
extern float g_playerCameraRecoveryScale;
extern Vector3 GCameraPos;
extern int32_t g_cam_input_base_yaw;
extern int32_t g_cam_input_pitch;
void CalculateCameraAngle(CameraOrbitWork *orbit, const Vector3 *position);
void InterpolateAnalogStickValues(CameraOrbitWork *orbit, const Vector3 *anchor, Vector3 *output, float distance);
void HandleCameraForAuthorState();
extern float smoothed_cam_rots[32];
extern float filtered_cam_rots[32];
float CAME_NormalizeOrbitVector(Vector3 *vector);
void RotateAndNormalise(CameraOrbitWork *orbit, const Vector3 *anchor, int32_t yaw, int32_t pitch, int32_t mode, Vector3 *output);
void MaintainHorizontalDistance(Vector3 *point, const Vector3 *origin, float distance);
extern Vector3 g_tmp_interpolated_cam_pos;
extern Vector3 targetCameraStepPosition;
extern Vector3 g_lookAroundTargetPosition;
void camBeginDampedAnalogControl();
void camCtrlUpdateTargetFromInputAndDistance(float weight);
void camCtrlBlendCameraAngles(int32_t x, int32_t y, float weight, float scale, int32_t *yaw, int32_t *pitch);
void SmoothCameraMovement(int32_t incremental, int32_t mode);
int32_t CAME_IsCollisionEnabled();
void CAME_SetCollisionEnabled(int32_t enabled);

struct CameraCollisionProbe {
    const Vector3 *start;
    const Vector3 *direction;
    uint32_t *hitRecord;
    float radius;
    uint32_t flags;
};

float RaycastIntoScene(const CameraCollisionProbe *probe);
float CAME_TraceFollowCollision(const CameraCollisionProbe *probe);
void CAME_QueryFollowCollision(CollisionQuery *query, const uint8_t *mask);
void CAME_TraceFollowMap(CollisionQuery *query, int32_t *hitKind);
int32_t CAME_TraceFollowCharacters(CollisionQuery *query, int32_t *hitKind);
float HandleColi(int32_t angle, float radius);
void camHandleDamping();
void CAME_ResetTargetOrbit();
extern float distanceDampingFactor;
extern float previousDistanceFactor;
void UpdateCameraDistanceDamping(Character *character, float proximity, float scale);
void CAME_SetDistanceDamping(float previous, float distance);
void FallbackCameraUpdate();
void CAME_GetSmoothedInputAngles(int16_t *x, int16_t *y);
void CAME_UpdatePlayerBlendAngles(float pressure);
void CAME_UpdatePlayerBlendVisibility();
void UpdateCameraPositionAndRotation();
extern Vector3 g_followCameraDesiredEye;
extern Vector3 g_CameraLookDirection;
extern int32_t g_cameraTargetYaw;
extern int32_t g_cameraTargetPitch;
extern int16_t g_rawAnalogMagnitudeFixed;
extern int16_t g_lookAroundRadialAccumulator;
extern int32_t g_cameraControlYaw;
int32_t CAME_GetControlYaw();
void CAME_GetInputLookAngles(int32_t *yaw, int32_t *pitch);
void CAME_GetAnalogLookOffset(Vector3 *output, float pressure);
void camCtrlCalcNewLookAtPoint(Vector3 *output);
void CAME_GetFollowDesiredEye(Vector3 *eye);
void CAME_GetFollowDesiredTarget(Vector3 *target);
void RecalculateCameraTargetYawAndPitch();
extern float g_lookAroundOrbitStep;
extern float g_lookAroundTargetStep;
extern int32_t g_lookAroundAuthorActive;
extern int32_t g_lookAroundAuthorEnabled;
extern int32_t g_lookAroundYawLimit;
extern int32_t g_lookAroundPitchLimit;
extern int32_t g_lookAroundAuthorState;
int32_t CAME_BeginAuthorControl();
void CAME_ResetAuthorControl();
int32_t GetHasAuthorState();
int32_t CAME_CanUseLookAround();
extern Vector3 g_manualCameraEye;
extern Vector3 g_manualCameraTarget;
extern Vector3 g_manualCameraSideStep;
extern int32_t g_manualCameraFieldOfView;
extern int32_t g_manualCameraZoomState;
void CAME_InitializeManualTargetView();
void CAME_UpdateManualTargetView();
void CAME_SetManualZoomState(int32_t state);
int32_t CAME_GetManualZoomState();
int32_t CAME_GetManualZoomPercent();
void CAME_ResetLookAroundState();
uint8_t GetLookingAroundFactor();
float CAME_UpdateAnalogPressure(int32_t mode);
void UpdateLookAroundAnalogInput();
PadCaptureEntry *CAME_GetCombatPad();
void CAME_InitializeLookAround();
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
extern int32_t g_look_around_angle_x;
extern int32_t g_look_around_angle_y;
extern int32_t g_playerCameraAngles_0;
extern int32_t g_playerCameraAngles_1;
void CAME_ResetTargetOrbit();
extern CameState g_cameState;
float CAME_GetPrimaryLodDistance();
float CAME_GetSecondaryLodDistance();
float CAME_GetTertiaryLodDistance();
void CAME_SetPrimaryLodDistance(float distance);
void CAME_SetSecondaryLodDistance(float distance);
void CAME_SetTertiaryLodDistance(float distance);
void CAME_SetFollowBlendRate(float rate);
float CAME_GetHorizontalCullTangent();
float CAME_GetVerticalCullTangent();
extern uint8_t g_cameraStateWriteDisabled;
typedef struct CameraTempRotation {
    int32_t zAdjust;
    Vector3 interpolated;
} CameraTempRotation;
extern CameraTempRotation g_tmpCamRot;
extern float g_cam_shake_prev;
extern float g_cam_shake_curr;
extern float g_cam_shake_damp;
extern int32_t g_Fov_CameraMode;
extern int32_t g_CameraZoomState;
extern int32_t g_LookAroundViewMode;
extern int32_t g_temp_angle_deg;
extern int32_t g_temp_angle_deg2;
#endif

extern int32_t isCameraInterpolationActive;
extern int32_t cameraInterpStepsRemaining;
extern Vector3 cameraDirectionUnitVector;
extern Vector3 cameraStartPosition;
extern int32_t initialHorizontalFov;
extern float halfViewHeightWorld;
extern float totalViewHeightWorld;
extern float viewHeightIncrementPerStep;
extern float horizontalCamDistance;
extern int32_t initialPerspectiveFov;
extern float initialCameraDistance;

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
int32_t CAME_GetFieldOfView();
int32_t CAME_GetBaseFieldOfView();
int32_t CAME_GetRollAngle();
CharacterNodePrefix *CAME_GetEyeNode();
void camCtrlStartPerspective(int32_t fieldOfView, int32_t frames);
void UpdateAuthorPerspectiveTransition();
void CAME_UpdateMovingPerspectiveTransition();
void CAME_ApplyPerspectiveTransitions();
void CAME_StartPerspectiveTracking();
void CAME_StartMovingPerspective(int32_t fieldOfView, int32_t frames);
Task *CAME_Init(int16_t queue);
void CAME_Callback(TaskData *taskData);
void CAME_PublishView(void *taskData);
void CAME_SetShakeOffset(const Vector3 *offset);
void CAME_ApplyShake();
void CAME_SetShakeParameters(float previous, float current, float damping);
void CAME_SetFieldOfView(int32_t angle);
void CAME_SetBaseFieldOfView(int32_t angle);
void CAME_SetOverrideActive(int32_t active);
int32_t CAME_GetOverrideActive();
int32_t CAME_GetAuthorGameState();
void SetNewAuthorGameState(int32_t state);
float CAME_GetPrimaryLodDistance();
void CAME_SetPrimaryLodDistance(float distance);
float CAME_GetSecondaryLodDistance();
void CAME_SetSecondaryLodDistance(float distance);
float CAME_GetHorizontalCullTangent();
float CAME_GetVerticalCullTangent();
enum { CameraSequenceMoving = 0x10000000U };
enum { kCameraPlayerControlRequest = 0x10001 };
SHEN_INLINE constexpr float kCameraControlDistanceThreshold = 0.049999997f;
extern uint8_t g_cameraStateWriteDisabled;
extern uint32_t g_animatedCameraFlags;
extern int32_t g_cameraVerticalInputSign;
extern int32_t g_cameraSequenceHold;
CameTaskDataPrefix *CAME_GetTaskData();
void CAME_UpdateAuthorState(CameTaskDataPrefix *state);
int32_t CAME_IsCameraMoveActive();
bool CAME_IsProtectedAuthorState(int32_t state);
int32_t CAME_HasScriptedCameraControl();
void CAME_CopyViewMatrix(Matrix4x4 *matrix);
void CAME_SetSequenceHold(int32_t hold);
void CAME_SetRollAngle(int32_t mode);
void CAME_SetSequenceParameters(int32_t count, const void *parameters);
void CAME_SetCameraMoveActive(int32_t active);
void CAME_SelectPlayerControlRequest(uint32_t request);
void CAME_SetPlayerControlForDistance(float distance);
void CAME_FollowViewNullsub(const Vector3 *eye, const Vector3 *target);
void CAME_RestorePlayerFollow();

extern int32_t g_cameraFollowControlMode;
extern int32_t g_cameraFollowTargetMode;
extern int32_t g_numFramesActive;
extern float g_cameraDeltaTimeRampStep;
extern float g_cameraFollowBlendRate;
extern float distanceFromRyoForCamera;
extern float MaxCameraDistanceOffset;
#define g_cameraOverrideFlipDirectionActive g_playerDiagonalWalkStartsEnabled
extern int32_t g_cameraOverrideFlipDirectionActive;
int32_t ReturnCurrentFixed16Angle();
void CAME_ManualPitchNullsub(int32_t pitch);
void CAME_ManualYawNullsub(int32_t yaw);
void CAME_GetEyePosition(Vector3 *position);
void CAME_GetTargetPosition(Vector3 *position);
void CAME_SetEyePosition(const Vector3 *position);
void CAME_SetTargetPosition(const Vector3 *position);
void CAME_AttachEyeNode(CharacterNodePrefix *parent);
void CAME_AttachTargetNode(CharacterNodePrefix *parent);
int32_t CAME_GetVerticalInputSign();
int32_t CAME_GetPendingGameState();
void ApplyPendingGameState(int32_t state);
int32_t CAME_SetFollowControlMode(int32_t mode);
int32_t CAME_SetFollowTargetMode(int32_t mode);
void CAME_SetDistanceOffset(float distance);
float CAME_GetDistanceOffset();
void CAME_SetFollowBlendRate(float rate);
void CAME_StartFollowBlend(float rate, int32_t frames);
float CAME_UpdateFollowBlendRate();
void CAME_SetConversationInactive(int32_t inactive);
void ResetPlayerNavigationCamera();
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
extern int32_t isScriptedCameraActive;
extern int32_t isPerspectiveTransitionActive;
extern int32_t g_developerCameraEnabled;
extern int32_t g_developerCameraCapturePending;
extern int32_t g_dCameraState;
extern int32_t g_CameraFOVState;
extern uint8_t g_cameraSequenceHold;
extern Vector3 g_smoothedCameraEye;
extern Vector3 g_smoothedCameraTarget;
SHEN_INLINE constexpr float kCameraPlanarDirectionEpsilon = 1.1920929e-07f;
SHEN_INLINE constexpr float kCameraYawDirectionEpsilon = 0.0009999999f;
#if !defined(SHENMUE_S1_SHC)
SHEN_INLINE SHEN_CONSTEXPR const char *kScene80CameraAreas[11] = {"SYPF", "CHAF", "KOTF", "GICF", "HGRF", "HGYF", "HGMF", "HGSF", "HGCF", "HGOF", "HGNF"};
#endif
extern int8_t g_bIsConversationCamInactive;
extern int8_t g_CameraOverrideActiveFlag;
enum { CameraSequenceMoving = 0x10000000U };
extern uint32_t g_animatedCameraFlags;
typedef struct CameraAnimatedFlagBits {
    uint32_t bit31 : 1;
    uint32_t lookAroundIdle : 1;
    uint32_t bit29 : 1;
    uint32_t sequenceMoving : 1;
    uint32_t lookAtSettled : 1;
    uint32_t headAnchorRaw : 1;
    uint32_t low : 26;
} CameraAnimatedFlagBits;
extern float distanceFromRyoForCamera;
extern float MaxCameraDistanceOffset;
Task *CAME_Init(int16_t queue);
void CAME_Callback(TaskData *parameter);
void CAME_PublishView(void *parameter);
void CAME_ApplyShake();
void CAME_SetFieldOfView(int32_t angle);
void UpdateLookAroundAnalogInput();
int32_t DeveloperCamera_BlocksGameCamera();
int32_t IsDeveloperCameraEnabled();
void UpdateDeveloperCameraController();
int32_t IsCombatCameraActive();
void UpdateThirdPersonCamera();
void ryoApplyCameraSmoothingAndCollisionTrans();
void shenTransitionToCam3();
void UpdateCombatCamera();
void HandleDynamicInteractionState();
void CAME_InitializeTwoCharacterCamera();
void CAME_UpdateTwoCharacterCamera();
void camCtrlStartPerspective(int32_t fieldOfView, int32_t frames);
void UpdateAuthorPerspectiveTransition();
void FallbackCameraUpdate();
void UpdateCameraPositionAndRotation();
void CAME_UpdateZoom();
int32_t CAME_ShouldApplyDamping();
void camHandleDamping();
void CAME_ApplyPerspectiveTransitions();
int32_t GetHasAuthorState();
void HandleCameraForAuthorState();
void CAME_InitializeLookAround();
void CAME_InitializePlayerFollow();
void DeveloperCamera_SetEnabled(int32_t enabled);
extern CharacterIterator g_developerCameraCharacterIterator;
int32_t DeveloperCamera_NextCharacter();
void DeveloperCamera_RetireCharacter(Character *character);
void DeveloperCamera_SetScenarioHidden(int32_t hidden);
void convCamInit();
void CAME_UpdateAuthorState(CameState *state);
bool CAME_IsProtectedAuthorState(int32_t state);
void CAME_EndScriptedCamera();
int32_t CAME_GetPendingGameState();
void CAME_SetConversationInactive(int32_t inactive);
void CAME_SetOverrideActive(int32_t active);
int32_t CAME_GetOverrideActive();
extern int8_t g_CameraCollisionEnabled;
int32_t CAME_IsCollisionEnabled();
void CAME_SetCollisionEnabled(int32_t enabled);
void CAME_SetSequenceParameters(int32_t count, const void *parameters);
int32_t CAME_GetAuthorGameState();
int32_t CAME_GetRollAngle();
void CAME_SetRollAngle(int32_t angle);
int32_t CAME_GetBaseFieldOfView();
void CAME_SetBaseFieldOfView(int32_t angle);
int32_t CAME_GetFieldOfView();
#if defined(SHENMUE_S1_SHC)
int32_t CAME_GetVerticalFieldOfView(void);
#endif
void CAME_GetEyePosition(Vector3 *position);
void CAME_GetTargetPosition(Vector3 *position);
void CAME_SetEyePosition(const Vector3 *position);
void CAME_AddEyeOffset(float x, float y, float z);
void CAME_SetTargetPosition(const Vector3 *position);
int32_t CAME_IsCameraMoveActive();
int32_t ReturnCurrentFixed16Angle();
float CAME_SetDistanceOffset(float distance);
void CAME_ResetFollowCameraNullsub();
void CAME_NoOp_2(float value);
extern Vector3 g_faceCameraPreviousEye;
extern Vector3 g_faceCameraOuterEye;
extern Vector3 g_faceCameraTransitionStep;
extern int32_t g_faceCameraTransitionFrame;
extern int32_t g_cameraOverrideMode;
void CAME_UpdateFaceDemoControls();
extern int32_t g_faceCameraSavedFieldOfView;
extern int32_t g_faceCameraZoomFieldOfView;
enum { kCameraZoomDefaultFieldOfView = 0xe38 };
enum { kCameraZoomView11FieldOfView = 0x11c7 };
enum { kCameraZoomView9FieldOfView = 0x105b };
void CAME_SetZoomState(int32_t state);
float CAME_GetTemporaryAngleDegrees(uint8_t secondary);
void CAME_ResetPerspectiveTransitions();
uint32_t CAME_HasPerspectiveTransitions();
void CAME_UpdateMovingPerspectiveTransition();
void CAME_StartPerspectiveTracking();
void CAME_StartMovingPerspective(int32_t fieldOfView, int32_t frames);
void CAME_SetShakeOffset(const Vector3 *offset);
void CAME_SetShakeParameters(float previous, float current, float damping);
void CAME_SetViewYawOffset(int32_t reserved, int32_t angle);
void CAME_SetEyeBlendFactors(const Vector3 *factors);
void CAME_SetTargetBlendFactors(const Vector3 *factors);
void CAME_AttachEyeNode(CharacterNode *parent);
void CAME_AttachTargetNode(CharacterNode *parent);
void SetNewAuthorGameState(int32_t state);
void ApplyPendingGameState(int32_t state);
void CAME_RestorePlayerFollow();
int32_t CAME_IsPlayerViewBlocked();
#define CAMERA_FIGHT_REPLAY_AREA ((shen_name)(SHEN_NAME4('G', 'M', 'C', 'T')))
extern int32_t g_twoCharacterReplayAttackFrames;
extern const Vector3 kTwoCharacterReplayEye;
extern const Vector3 kTwoCharacterReplayAnchor;
SHEN_INLINE constexpr float kTwoCharacterReplayRangeScale = 1.1999999f;
extern Vector3 g_twoCharacterReplayEye;
extern Vector3 g_twoCharacterReplayTarget;
#define CAMERA_REVERSE_BLEND_REGION ((shen_name)(SHEN_NAME4('C', 'A', 'M', '1')))
extern int8_t g_followCameraInsideCam1;
extern int8_t g_followCameraCam1ExitAllowed;
#define kPlayerFollowInitialDistance 3.1f
#define kPlayerFollowInitialHeight 1.3f
#define kPlayerFollowInitialAngle 1.2f
extern int32_t g_VF_camera_active;
extern int32_t g_combatCameraAvailability;
extern float CameraDistanceFromPlayer;
extern float CameraHeightAbovePlayer;
extern float g_followCameraCollisionDistance;
extern float CameraHeightAbovePlayer_MAX;
extern float CameraYAngle;
extern int8_t g_playerFollowYawRecoveryFrames;
extern int8_t g_playerFollowSkipYawReset;
extern int8_t g_cameraHeightClampEnabled;
extern int8_t g_cam1_intersect_status;
extern int8_t g_cameraHeightClampFrames;
extern int32_t g_numFramesActive;
extern float g_cameraDeltaTimeRampStep;
extern float g_CameraRetractionLimit;
void CAME_SetFollowRetractionLimit(float limit);
extern float g_cameraHeightClampBlend;
extern float g_followCameraTargetBlendRate;
extern float g_CameraBlendProgress;
extern float g_CameraBlendSpeed;
extern int32_t playerFacingAngle;
extern int16_t g_playerFollowVehicleYaw;
extern int32_t g_cam_frm_counter;
extern uint8_t g_conversationCameraFollowOverride;
extern int8_t g_conversationCameraControlState;
void CAME_FollowDistanceNullsub(float distance);
void CAME_FollowTargetNullsub(int32_t mode);
void CAME_SetCombatCameraActive(int32_t active);
void CAME_SetCombatCameraAvailability(int32_t availability);
float CAME_SetPlayerFollowDistance(float distance);
float CAME_GetPlayerFollowDistance();
float CAME_SetPlayerFollowHeight(float height);
float CAME_GetPlayerFollowHeight();
float CAME_SetPlayerFollowAngle(float angle);
float CAME_GetPlayerFollowAngle();
void CAME_SetHeightClampBlend(float scale, uint8_t enabled);
void CAME_UpdateFollowFacingYaw(Character *character, int32_t smooth);
void CAME_UpdateCam1Region(const Vector3 *position);
struct CameraCollisionProbe {
    const Vector3 *start;
    const Vector3 *direction;
    uint32_t retained08;
    float radius;
};

#define CAMERA_HEIGHT_BIAS_REGION ((shen_name)(SHEN_NAME4('C', 'A', 'M', '3')))
void CAME_CalculateFollowOffset(Vector3 *offset);
void RotateAroundYAndTransformWorldCoords(const Vector3 *offset, Vector3 *output, const Vector3 *anchor, int32_t yaw);
float CAME_TraceFollowCollision(const CameraCollisionProbe *probe);
void CAME_QueryFollowCollision(CollisionQuery *query, const uint8_t *mask);
void CAME_TraceFollowMap(CollisionQuery *query, int32_t *hitKind);
int32_t CAME_TraceFollowCharacters(CollisionQuery *query, int32_t *hitKind);
int32_t CAME_TraceFollowAuxiliary(CollisionQuery *query, int32_t *hitKind);
int32_t CAME_GetHeightClampEnabled();
void CAME_ComputeThirdPersonPose(Character *character, Vector3 *eye, Vector3 *target);
int32_t CONV_RestoreCharacterSimulation();
struct CameraPlayerState {
    Vector3 position;
    Vector3 headAnchor;
    Vector3 motionDelta;
    int32_t animationState;
    int32_t yaw;
    int32_t previousYawDelta;
    Character *owner;
    CharacterNode *node;
};

SHEN_INLINE constexpr float kLookAroundHeadHeightOffset = 0.12f;
extern CameraPlayerState g_playerCameraState;
extern int32_t g_lookAroundEnabled;
void CAME_SetLookAroundEnabled(int32_t enabled);
extern int32_t g_lookAroundAuthorActive;
extern int32_t g_lookAroundAuthorEnabled;
extern int32_t g_camera_rot_step_lock;
extern int32_t useAnalogInput;
extern uint8_t rawAnalogInputValue;
extern int16_t g_curr_look_around_frms;
extern int32_t g_lookAroundYawLimit;
extern int32_t g_lookAroundPitchLimit;
extern int32_t g_ctrlLookAtEnabled;
extern int32_t g_ctrl_set_lookat;
extern float g_lookAroundCameraBias;
extern int32_t g_turnYawOffsetActive;
extern int32_t g_turnYawOffsetFromAccum;
extern Vector3 g_lookAroundHeadAnchor;
extern int32_t g_ctrlLookAtYaw;
extern int32_t g_ctrlLookAtPitch;
extern int32_t g_ctrlLookAtAppliedYaw;
extern int32_t g_ctrlLookAtAppliedPitch;
extern Vector3 g_ctrlLookAtPoint;
extern int32_t g_cameraVerticalInputSign;
extern float g_curr_look_around_factor;
int32_t CAME_CanUseLookAround();
int32_t CAME_IsLookAroundInputActive();
int32_t CAME_GetDampingMode();
int32_t ctrlUpdateCameraLookAtVectors();
int32_t ApplyAnalogStickRotationSmoothing(int32_t angle, int32_t target, int32_t frames);
#if defined(SHENMUE_S1_SHC)
void CAME_SetLookAtEnabled(int32_t enabled);
#endif
void ctrlSeedLookAtFromHeadAngles();
int32_t CAME_IsLookAroundPoseBlocked();
int32_t CAME_GetVerticalInputSign();
float CAME_GetDirectionAngles(const Vector3 *direction, int32_t *yaw, int32_t *pitch);
float CAME_NormalizeOrbitVector(Vector3 *vector);
void InterpolateAnalogStickValues(CameraOrbitWork *orbit, const Vector3 *anchor, Vector3 *output, float distance);
int32_t CAME_BeginAuthorControl();
void CAME_ResetAuthorControl();
SHEN_INLINE constexpr float kCameraControlDistanceThreshold = 0.049999997f;
void CAME_BlendVectors(Vector3 *output, const Vector3 *first, const Vector3 *second, float weight);
extern float smoothed_cam_rots[32];
extern float filtered_cam_rots[32];
extern int32_t g_cameraTargetYaw;
extern int32_t g_cameraTargetPitch;
extern int16_t g_rawAnalogMagnitudeFixed;
extern Vector3 g_lookAroundEyeVelocity;
extern Vector3 g_lookAroundTargetVelocity;
void CAME_GetFollowDesiredEye(Vector3 *eye);
void CAME_GetFollowDesiredTarget(Vector3 *target);
void RecalculateCameraTargetYawAndPitch();
void CalculateCameraAngle(CameraOrbitWork *orbit, const Vector3 *position);
void *VFMA_GetActiveTaskData();
extern int32_t g_tmp_interp_count;
extern int32_t g_tmp_interp_count_0;
void camCtrlCalcNewLookAtPoint(Vector3 *output);
extern int16_t g_lookAroundRadialAccumulator;
int32_t CAME_GetInputLookPitch();
extern uint8_t g_bNegativeCamBlend;
int8_t CAME_GetNegativeCamBlend();
extern Vector3 targetCameraStepPosition;
extern Vector3 g_lookAroundPreviousEye;
extern Vector3 g_lookAroundPreviousTarget;
extern Vector3 g_lookAroundFilteredEye;
extern Vector3 g_lookAroundFilteredTarget;
void CAME_LimitVerticalStep(Vector3 *point, const Vector3 *filtered, Vector3 *previous);
bool CAME_IsNormalOrZero(const Vector3 *point);
void camBeginDampedAnalogControl();
void camCtrlUpdateTargetFromInputAndDistance(float weight);
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void SmoothCameraMovement(int32_t incremental);
#else
void SmoothCameraMovement(int32_t incremental, int32_t mode);
#endif
void RotateAndNormalise(CameraOrbitWork *orbit, const Vector3 *anchor, int32_t yaw, int32_t pitch, int32_t mode, Vector3 *output);
extern int32_t g_lookAroundAuthorState;
extern Vector3 g_tmp_interpolated_cam_pos;
extern Vector3 g_lookAroundTargetPosition;
extern Vector3 GCameraPos;
extern int32_t g_cam_input_base_yaw;
extern int32_t g_cam_input_pitch;
extern float g_lookAroundOrbitStep;
extern float g_lookAroundTargetStep;
extern uint32_t g_playerCameraBlendFlags;
extern int16_t g_playerCameraBlendInputX;
extern int16_t g_playerCameraBlendInputY;
extern int32_t g_playerCameraBlendInputMode;
extern int32_t g_playerCameraBlendYawOffset;
extern int32_t g_playerCameraBlendPitchOffset;
extern CameraOrbitWork g_playerCameraEyeOrbit;
extern CameraOrbitWork g_playerCameraTargetOrbit;
extern Vector3 g_playerCameraBlendOffset;
extern int32_t g_playerCameraBlendFieldOfView;
extern int32_t g_playerCameraBlendState;
extern float g_playerCameraRecoveryScale;
extern float g_playerCameraPositionBlendRate;
void CAME_SetPlayerPositionBlendRate(float rate);
extern float distanceDampingFactor;
extern float previousDistanceFactor;
void CAME_SetDistanceDamping(float previous, float distance);
void UpdateCameraDistanceDamping(Character *character, float proximity, float scale);
void CAME_UpdatePlayerBlendVisibility();
void CAME_GetSmoothedInputAngles(int16_t *x, int16_t *y);
void CAME_UpdatePlayerBlendAngles(float pressure);
void CAME_RequestPlayerBlend(float x, float y, float z, int32_t inputMode, int32_t yaw, int32_t pitch, int32_t fieldOfView);
void CAME_GetAnalogLookOffset(Vector3 *output, float pressure);
void camCtrlBlendCameraAngles(int32_t x, int32_t y, float weight, float scale, int32_t *yaw, int32_t *pitch);
void CAME_SetCameraMoveActive(int32_t active);
int32_t CAME_GetFollowFacingYaw();
void ctrlResetCharaLookAtPositionIfNeeded(int32_t updated);
void CAME_ResetLookAroundState();
void CAME_SetAnalogInputEnabled(int32_t enabled);
int32_t CAME_GetAnalogInputEnabled();
uint8_t GetLookingAroundFactor();
float CAME_UpdateAnalogPressure(int32_t mode);
int32_t CAME_GetPlayerFacingYaw();
int32_t CAME_UpdatePlayerState(CameraPlayerState *state);
PadCaptureEntry *CAME_GetCombatPad();
SHEN_INLINE constexpr float kPlayerFollowStepIncrease = 0.031999998f;
extern int8_t g_followCameraOwnsPlayerInput;
extern Vector3 g_followCameraDesiredEye;
extern Vector3 g_CameraLookDirection;
extern Vector3 g_tmp_velocity_vec_0;
extern Vector3 g_tmp_velocity_vec;
void CAME_StartFollowBlendRamp(float rate, int32_t frames);
float CAME_UpdateFollowBlendRate();
void CAME_SmoothFollowPoint(const Vector3 *desired, Vector3 *current, Vector3 *velocity, const Vector3 *acceleration);
void MaintainHorizontalDistance(Vector3 *point, const Vector3 *origin, float distance);
int32_t CAME_IsAnalogPressureActive();
void CAME_SetCameraFlags(int32_t value);
int32_t CAME_GetCameraFlags();
void CAME_SetLookAroundCameraBias(float bias);
void CAME_SetRotationStepSize(int32_t step);
int32_t CAME_GetScriptedCameraState();
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
extern Vector3 g_developerCameraEye;
extern Vector3 g_developerCameraTarget;
extern int32_t g_developerCameraViewYaw;
extern int32_t g_developerCameraCapturedYaw;
struct DeveloperCameraView {
    Vector3 eye;
    Vector3 target;
    int32_t roll;
    int32_t fieldOfView;
};
extern DeveloperCameraView g_developerCameraSavedView;
extern int32_t g_developerCameraMode;
extern int32_t g_developerCameraPitchStep;
extern int32_t g_developerCameraYawStep;
extern float g_developerCameraDolly;
extern float g_developerCameraLift;
extern float g_developerCameraStrafe;
extern float g_developerCameraPan;
extern int32_t g_developerCameraGuideMode;
extern int32_t g_developerCameraSavedSequenceFrame;
extern char g_developerCameraCharacterName[5];
extern float g_developerCameraGuideHeight;
extern float g_developerCameraGuideVelocity;
extern int32_t g_developerCameraSelectionAccumulator;
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_DEVELOPER_CAMERA_OWNER)
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
const char *const kDeveloperCameraModeNames[10] = {
#else
SHEN_INLINE SHEN_CONSTEXPR const char *kDeveloperCameraModeNames[10] = {
#endif
    "ABS", "REL-FACE", "LOC-FACE", "REL-FACE-POLE", "LOC-FACE-POLE", "REL-STEP", "LOC-STEP", "REL-STEP-POLE", "LOC-STEP-POLE", "ABS"};
#endif
void DeveloperCamera_CaptureView();
void DeveloperCamera_MakePlayerRelative(Vector3 *eye, Vector3 *target);
void DeveloperCamera_GetWorldView(Vector3 *eye, Vector3 *target);
void DeveloperCamera_ClearText();
void DeveloperCamera_PreviousCharacter();
const char *DeveloperCamera_GetCharacterName(const CharacterIterator *iterator);
void DeveloperCamera_CaptureNullsub(int32_t mode, const Vector3 *eye, const Vector3 *target, int32_t roll, int32_t fov);
void UpdateDeveloperCameraController();

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void CAME_SetSequenceHold(int32_t hold);
int32_t CAME_GetCameraInterpolationActive();
void CAME_ReservedParameter(float unused);

#endif

#if defined(SHENMUE_S1_SHC)
struct PlayerCameraBlend {
    Vector3 offset;
    int32_t inputMode;
    int32_t yaw;
    int32_t pitch;
    int32_t fieldOfView;
};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
struct LookAroundCollisionProbe {
    const Vector3 *start;
    const Vector3 *direction;
    int32_t *hitRecord;
    float radius;
    uint32_t flags;
};
#endif

#endif
