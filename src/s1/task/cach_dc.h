#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CACH_HPP)
#define SHENMUE_S1_TASK_CACH_HPP
#include "shenmue_dc.h"
#include "common/math_dc.h"
#include "common/types_dc.h"

#define TASK_CACH ((shen_name)(SHEN_NAME4('C', 'A', 'C', 'H')))
SHEN_INLINE constexpr float kCachTargetPullDistance = 0.39999998f;
SHEN_INLINE constexpr float kCachTargetMaximumDimension = 0.85f;
SHEN_INLINE constexpr float kCachTargetMinimumHeight = 0.09f;
SHEN_INLINE constexpr float kCachTargetFlatDimension = 0.36f;
SHEN_INLINE constexpr float kCachTargetViewRadiusOffset = 0.1f;
SHEN_INLINE constexpr float kCachTargetMinimumViewRadius = 0.3f;
SHEN_INLINE constexpr float kCachTargetViewHeightScale = 0.19999999f;

struct CachQuadraticCurve {
    Vector3 acceleration;
    Vector3 velocity;
    Vector3 position;
};

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include <stddef.h>

#define kCachHiddenPosition 99999.99f
SHEN_INLINE constexpr float kCachEulerSingularLimit = 0.999999f;
#define kCachExaminationReachDurationScale 0.7f
#define kCachHeldCurveMiddle 0.29999998f
SHEN_INLINE constexpr float kCachLiftedTakeTimeScale = 0.79999995f;
SHEN_INLINE constexpr float kCachLiftedReturnTimeScale = 0.19999999f;
SHEN_INLINE constexpr float kCachLiftedEyeDepthScale = 1.1999999f;
SHEN_INLINE constexpr float kCachHeldViewDepthAdjust = 0.05f;
SHEN_INLINE constexpr float kCachHandHeightOffset = -1.4f;
SHEN_INLINE constexpr float kCachHeldViewDepthScale = 1.0999999f;
SHEN_INLINE constexpr float kCachHeldReleaseLateralOffset = 0.02f;
SHEN_INLINE constexpr float kCachHeldReleaseHeightOffset = 0.03f;
SHEN_INLINE constexpr float kCachFramedEnterPitchThreshold = 37.5f;
SHEN_INLINE constexpr float kCachFramedReturnPitchDelay = 12.5f;
SHEN_INLINE constexpr float kCachFramedWideDepthOffset = -0.06999999f;
SHEN_INLINE constexpr float kCachFramedDepthOffset = -0.049999997f;
SHEN_INLINE constexpr float kCachPartCurveStep = 0.19999999f;
#if SHENMUE_IS_DEMO
SHEN_INLINE constexpr float kCachHandPlacementInset = 0.015f;
SHEN_INLINE constexpr float kCachHingedHandStep = -0.04f;
#endif
SHEN_INLINE constexpr float kCachHandTargetInset = 0.1f;
#define kCachHandTargetDepth 0.19999999f
#define kCachHandTargetDrop 0.35f
#define kCachTakenHandInset 0.01f
SHEN_INLINE constexpr float kCachTakenTargetDepth = 0.15f;
SHEN_INLINE constexpr float kCachTakenLateralScale = 0.07f;
#define kCachTakenTargetHeight 0.03f
#define kCachTakenNearDepth 0.10499999f
#if SHENMUE_IS_DEMO
SHEN_INLINE constexpr float kCachLiftedGripDepth = -0.034999996f;
SHEN_INLINE constexpr float kCachLiftedIntermediateHeight = 0.05999999f;
#endif
struct CachModelBounds {
    Vector3 minimum;
    Vector3 maximum;
};






#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/hlib_dc.h"
#include "common/math_dc.h"
#include <stddef.h>

struct CachHandPlacement {
    Vector3 position;
    Vector3 step;
};
#else
#pragma once
#include "s1/hlib_dc.h"
#include "common/math_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#endif

struct CachAttachmentRecord {
    PackModel *modelOwner;
    Vector3 position;
    Vector3i rotation;
};

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
struct CachHandPlacement {
    Vector3 position;
    Vector3 step;
};
#endif

struct CameraControlState {
    Character *chara;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    CharacterNodePrefix *savedLink;
#else
    CharacterNode *savedLink;
#endif
    Vector3 savedPosition;
    Vector3i savedRotation;
    Matrix4x4 gripTransform;
    Vector3 anchorPosition;
    Vector3i anchorRotation;
    Vector3 savedEye;
    Vector3 savedTarget;
    Vector3 eye;
    Vector3 boundsCenter;
    Vector3 viewEye;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    Vector2 analogDelta;
    Vector3 handBase;
    SHEN_BYTE retainedc8[0x0c];
#else
    Vector3 analogDelta;
    Vector3 handBase;
    SHEN_BYTE reserved_0d4[0x0c];
#endif
    Vector3i referenceRotation;
    Vector3 gripOffset[3];
    Vector3i gripRotation;
    int32_t swayPhase[3];
    Vector3 halfExtents;
    Vector3 gripExtents;
    Vector3 handTargetLeft;
    Vector3 handTargetRight;
    Vector3i armRotationLeft;
    Vector3i armRotationRight;
    Vector3i handBaseRotationLeft;
    Vector3i handBaseRotationRight;
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
    Vector3i armHoldRotation[2];
    Vector3i handHoldRotation[2];
#endif
    Vector3 handPointLeft;
    Vector3 handPointRight;
    Vector3i armJointRotationLeft;
    Vector3i armJointRotationRight;
    Vector3 destination;
    Vector3 camera0Position;
    Vector3i armMidRotationLeft;
    Vector3i armMidRotationRight;
    Vector3i armEndRotationLeft;
    Vector3i armEndRotationRight;
    float reach;
    int32_t yaw;
    float yawSine;
    float yawCosine;
    float savedPlayerOpacity;
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
    int32_t targetFov;
    int32_t previousFov;
#endif
    float speedCurrent;
    float speedVelocity;
    float speedMinimum;
    float speedMaximum;
    int32_t newShenState;
    int32_t gameState;
    int16_t mode;
    int16_t inputMode;
    int16_t investigateMode;
    uint8_t helpToken;
    uint8_t helpButton;
};

struct CachContextState {
    Character *chara;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    Mt5Object *primaryTransform;
    Mt5Object *secondaryTransform;
#else
    void *primaryTransform;
    void *secondaryTransform;
#endif
    Vector3 previousEye;
    Vector3 previousTarget;
    Vector3 eyePosition;
    Vector3 targetPosition;
    Vector3 cameraAux;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    Vector2 analogDelta;
    Vector3 modelBoundsCenterWorld;
    Vector3 appliedPosition;
    Vector3 secondaryAppliedPosition;
    int32_t primaryAppliedYaw;
    int32_t secondaryAppliedYaw;
#else
    Vector3 analogDelta;
    Vector3 modelBoundsCenterWorld;
    Vector3 appliedPosition;
    float secondaryTranslationScalar;
    SHEN_BYTE reserved_07c[4];
    Vector3 target;
#endif
    Vector3 eye;
    Vector3 acceleration;
    Vector3 halfExtents;
    Vector3 acceleration3;
    Vector3 smoothedInput;
    int32_t partAngleOffset[2];
    Vector3 handTargetLeft;
    Vector3 handTargetRight;
    Vector3i armRotationLeft;
    Vector3i armRotationRight;
    Vector3i handBaseRotationLeft;
    Vector3i handBaseRotationRight;
    CachHandPlacement hand[2];
    Vector3i armJointRotationLeft;
    Vector3i armJointRotationRight;
    Vector3i handRotation[2];
    Vector3i armEndRotationLeft;
    Vector3i armEndRotationRight;
    Matrix4x4 primaryAuthoredTransform;
    Matrix4x4 secondaryAuthoredTransform;
    int32_t yaw;
    float yawSine;
    float yawCosine;
    float savedPlayerOpacity;
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
    int32_t examineFov;
    int32_t savedFov;
#endif
    CachAttachmentRecord attachments[2];
    Vector3 attachmentRootPosition;
    Vector3i attachmentRootRotation;
    float attachmentOpacity;
    Vector3 lastCurvePosition;
    Vector3 lastAcceleratedTarget;
    int32_t previousAuthorState;
    int32_t gameState;
    int16_t state;
    int16_t interactionType;
    int16_t observeMode;
    uint8_t previousHelpTokenId;
    int8_t previousButtonId;
};

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
SHEN_INLINE constexpr int8_t kExamineReachPoseType40[57] = {0, 5, -10, 0, 5, -10, 0, 2, -5, 0, 0, -60, 0, 0, -35, 0, 0, -35, 0, 0, 15, 0, 0, -50, 0, 0, -40, 0,
    0, -40, 0, 0, 20, 0, 0, -55, 0, 0, -55, 0, 0, -55, 0, 0, 20, 0, -5, -65, 0, -5, -70, 0, -5, -40, 0, 0, 10};

SHEN_INLINE constexpr int8_t kExamineGraspPose[57] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -80, 0, 0, -70, 0, 0, -60, 0, 0, 0, 0, 0, -80, 0, 0, -70, 0, 0, -55, 0,
    0, 0, 0, 0, -80, 0, 0, -50, 0, 0, -45, 0, 0, 0, 0, -10, -60, 0, -15, -45, 0, 0, -5, 0, 0, 0};

SHEN_INLINE constexpr int8_t kExamineGraspPoseType40[57] = {-15, 0, -20, -15, 0, -20, -7, 0, -10, 0, 0, -60, 0, 0, -45, 0, 0, -45, 0, 0, 20, 0, 0, -50, 0, 0,
    -50, 0, 0, -50, 0, 0, 25, 0, 0, -55, 0, 0, -55, 0, 0, -55, 0, 0, 20, 0, -5, -65, 0, -5, -70, 0, -5, -40, 0, 0, 10};

extern const int8_t kExamineReachPose[57];
SHEN_INLINE constexpr int8_t kTargetPoseDefault[57] = {0, 0, 0, -10, 30, 0, -10, 20, -5, 0, 0, -5, 0, 0, -10, 0, 0, 10, 0, 0, 10, 0, 0, -5, 0, 0, -10, 0, 0, 10,
    0, 0, 10, 0, 0, -5, 0, 0, -10, 0, 0, 10, 0, 0, 10, 0, 0, -5, 0, 0, -10, 0, 0, 10, 0, 0, 10};

extern const int8_t kExamineReachPoseType0[57];

SHEN_INLINE constexpr int8_t kExamineReachPoseType1[57] = {-10, 0, 0, -10, 0, -10, -20, 20, -20, 0, 0, -60, 0, 0, -60, 0, 0, 10, 0, 0, 0, 0, 0, -60, 0, 0, -60,
    0, 0, 10, 0, 0, 0, 0, 0, -50, 0, 0, -20, 0, 0, 5, 0, 0, 0, 0, 0, -10, 0, 0, -10, 0, 0, -10, 0, 0, 0};

SHEN_INLINE constexpr int8_t kExamineGraspPoseType0[57] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -8, 0, 0, -30, 0, 0, -20, 0, 0, 0, 0, 0, 5, 0, 0, -33, 0, 0, -20, 0,
    0, 0, 0, 0, -25, 0, 0, -20, 0, 0, -15, 0, 0, 0, 0, -5, -50, 0, -10, -30, 0, -10, -15, 0, 0, 0};
SHEN_INLINE constexpr int8_t kTargetPoseMode8[57] = {0, 0, -10, 0, -10, 0, 30, -10, 5, 0, 0, -10, 0, 0, -10, 0, 0, 5, 0, 0, 0, 0, 0, -10, 0, 0, -10, 0, 0, 5, 0,
    0, 0, 0, 0, -10, 0, 0, -10, 0, 0, 5, 0, 0, 0, 0, 0, -10, 0, 0, -10, 0, 0, 5, 0, 0, 0};
SHEN_INLINE constexpr int8_t kTargetGripPoseDefault[57] = {0, -15, -20, -10, 10, -10, -10, 0, -5, 0, 0, -55, 0, 5, -55, 5, 5, -40, 0, 0, 15, 0, 0, -55, 0, 0,
    -55, 0, 0, -40, 0, 0, 18, 0, 0, -50, 0, 0, -50, 0, 0, -30, 0, 0, 15, 0, 0, -35, 0, -5, -35, -10, 0, -35, 0, 0, 10};
SHEN_INLINE constexpr int8_t kTargetGripPoseMode8[57] = {0, 0, -25, 0, -5, -15, 30, 15, 0, 0, 0, -60, 0, 5, -50, 0, 0, -40, 0, 0, 0, 0, 0, -60, 0, 0, -50, 0, 0,
    -40, 0, 0, 0, 0, 0, -60, -5, 0, -50, 0, 0, -40, 0, 0, 0, 0, 0, -60, 0, 0, -50, -10, -15, -40, 0, 0, 0};

SHEN_INLINE constexpr int8_t kExamineGraspPoseType1[57] = {-10, 0, 0, -10, 0, -10, -20, 0, -20, 0, 0, -60, 0, 0, -60, 0, 0, -10, 0, 0, 0, 0, 0, -60, 0, 0, -60,
    0, 0, -10, 0, 0, 0, 0, 0, -50, 0, 0, -20, 0, 0, 0, 0, 0, 0, 0, 0, -10, 0, 0, -10, 0, 0, -10, 0, 0, 0};

#pragma pack(push, 1)
#endif

struct SpecialAssetScriptRecord {
    int32_t stringIndex;
    Vector3 position;
    Vector3i rotation;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
SHEN_INLINE constexpr float kCachSwayAmplitude = 0.005f;
SHEN_ATTR(gnu::used)
SHEN_INLINE constexpr Vector3s kTargetPoseDefault[19] = {{0, 0, 0}, {-1820, 5461, 0}, {-1820, 3640, -910}, {0, 0, -910}, {0, 0, -1820}, {0, 0, 1820}, {0, 0, 1820},
    {0, 0, -910}, {0, 0, -1820}, {0, 0, 1820}, {0, 0, 1820}, {0, 0, -910}, {0, 0, -1820}, {0, 0, 1820}, {0, 0, 1820}, {0, 0, -910}, {0, 0, -1820}, {0, 0, 1820},
    {0, 0, 1820}};
SHEN_ATTR(gnu::used)
SHEN_INLINE constexpr Vector3s kTargetGripPoseDefault[19] = {{0, -2730, -3640}, {-1820, 1820, -1820}, {-1820, 0, -910}, {0, 0, -10012}, {0, 910, -10012},
    {910, 910, -7281}, {0, 0, 2730}, {0, 0, -10012}, {0, 0, -10012}, {0, 0, -7281}, {0, 0, 3276}, {0, 0, -9102}, {0, 0, -9102}, {0, 0, -5461}, {0, 0, 2730},
    {0, 0, -6371}, {0, -910, -6371}, {-1820, 0, -6371}, {0, 0, 1820}};
SHEN_ATTR(gnu::used)
SHEN_INLINE constexpr Vector3s kTargetPoseMode8[19] = {{0, 0, -1820}, {0, -1820, 0}, {5461, -1820, 910}, {0, 0, -1820}, {0, 0, -1820}, {0, 0, 910}, {0, 0, 0},
    {0, 0, -1820}, {0, 0, -1820}, {0, 0, 910}, {0, 0, 0}, {0, 0, -1820}, {0, 0, -1820}, {0, 0, 910}, {0, 0, 0}, {0, 0, -1820}, {0, 0, -1820}, {0, 0, 910},
    {0, 0, 0}};
SHEN_ATTR(gnu::used)
SHEN_INLINE constexpr Vector3s kTargetGripPoseMode8[19] = {{0, 0, -4551}, {0, -910, -2730}, {5461, 2730, 0}, {0, 0, -10922}, {0, 910, -9102}, {0, 0, -7281},
    {0, 0, 0}, {0, 0, -10922}, {0, 0, -9102}, {0, 0, -7281}, {0, 0, 0}, {0, 0, -10922}, {-910, 0, -9102}, {0, 0, -7281}, {0, 0, 0}, {0, 0, -10922},
    {0, 0, -9102}, {-1820, -2730, -7281}, {0, 0, 0}};
extern Task *g_cachTask;
extern int16_t g_cachModeFlags;
extern Vector3i g_cachSwayPhases;
#else
#pragma pack(pop)

extern void *g_camera;
extern int16_t g_cameraGlobalState;

extern void *g_cameraControl;

extern void *g_cameraTargetEntity;
extern void *g_shenmueCamera0;

void CACH_Callback(TaskData *taskData);
void CACH_Related(CachContextState *cameraContext);
void CACH_Enqueue();
void CACH_Shutdown();
Task *CACH_GetTask();
int32_t camCtrlGetState();
bool CACH_ValidateLifecycle();
int32_t shenResetCamInteractStates(Character *entity, Character *cameraEntity);
int32_t shenApplyTransformsForInteractStates();
int32_t CACH_BeginTargetMode(Character *target, uint16_t requestedMode);
int32_t CACH_UpdateTargetModeStateMachine();
int32_t CACH_UpdateInterpolatedTargetSpeed();
enum { kCachDefaultExamineFov = 0x2aaa };
SHEN_INLINE constexpr float kCachExaminationInputScale = 0.0052079996f;
SHEN_INLINE constexpr float kCachExaminationEyeOffsetScale = 0.6666f;
SHEN_INLINE constexpr float kCachExaminationFovInputScale = 0.0078125f;
SHEN_INLINE constexpr float kCachExaminationSettleEpsilon = 0.0001f;
SHEN_INLINE constexpr float kCachPartViewMinimumDistance = 0.25f;
SHEN_INLINE constexpr float kCachPartViewMaximumDistance = 0.65f;
SHEN_INLINE constexpr float kCachPartPoseDurationScale = 0.84999996f;
SHEN_INLINE constexpr float kCachHandPlacementInset = 0.015f;
SHEN_INLINE constexpr float kCachSlidingHandStep = -0.02f;
SHEN_INLINE constexpr float kCachHingedHandStep = -0.04f;
SHEN_INLINE constexpr float kCachSlidingLeanUpperLimit = 0.79999995f;
SHEN_INLINE constexpr float kCachHeldAuxiliaryDistanceScale = 0.75f;
SHEN_INLINE constexpr float kCachLiftedGripDepth = -0.034999996f;
SHEN_INLINE constexpr float kCachLiftedIntermediateHeight = 0.05999999f;
SHEN_INLINE constexpr float kCachHingedReleaseFrames = 2.9999998f;
extern int16_t g_cachModeFlags;
extern void *g_cameraAnchorA;
extern void *g_cacheTemporaryCharacter;
extern void *g_cacheData;
extern void *g_cameraAnchorB;
extern uint32_t g_globalSoundCommand;
extern uint32_t g_soundCommand;
#endif

extern Vector3 g_cachSwayEye;
extern Vector3 g_cachSwayTarget;
extern float g_quadraticCurveRemaining;
extern float g_quadraticCurveProgress;
extern CachQuadraticCurve g_cachCurveStart;
extern CachQuadraticCurve g_cachCurveEnd;
extern CachQuadraticCurve g_cachCurveAnchorA;
extern CachQuadraticCurve g_cachCurveAnchorB;
extern Vector3i g_cachArmRotationA;
extern Vector3i g_cachArmRotationB;
extern Vector3i g_cachHandRotationA;
extern Vector3i g_cachHandRotationB;

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
extern void *g_cameraControl;
extern void *g_camera;
extern void *g_cacheData;
extern void *g_cacheTemporaryCharacter;
extern void *g_shenmueCamera0;
extern void *g_cameraTargetEntity;
extern void *g_cameraAnchorA;
extern void *g_cameraAnchorB;
extern void *g_specialAssetType;
extern uint32_t g_soundCommand;
extern uint32_t g_globalSoundCommand;
extern int16_t g_cameraGlobalState;
extern uint8_t g_faceCacheUpdateState;
extern uint8_t g_faceCacheStartupState;
void CACH_Init();
void CACH_Enqueue();
void CACH_Callback(TaskData *taskData);
void CACH_Related(void *context);
void UpdateHandMotData();
void CACH_NormalizeEulerAngles(Vector3i *rotation);
void CACH_ExtractEulerAngles(Vector3i *rotation);
void ExpandExaminationBounds(Mt5Object *node, CachModelBounds *bounds);
uint32_t PickExaminationTransforms(Mt5Object *node, float accumulatedX, float centerX);
int32_t InitializeExaminationTarget(Character *target);
void BeginHeldExamination(Character *target);
void BeginSlidingOrHingedExamination(Character *target);
void BeginLiftedExamination(Character *target);
void BeginTakenExamination(Character *target);
void BeginFramedExamination(Character *target);
void BeginPositionExamination(const Vector3 *position);
int32_t PollHeldExamination();
int32_t PollSlidingOrHingedExamination();
void PlaceSlidingOrHingedExaminationHands();
void PlaceHandsForSlidingOrHingedRelease();
void PlaceLiftedExaminationHands();
void PlaceHandsForLiftedRelease();
void CaptureLiftedPartTransformRecursive(Mt5Object *node, Matrix4x4 *primary);
void CaptureLiftedExaminationGrip();
#else
void ExpandExaminationBounds(Mt5Object *node, CachModelBounds *bounds);
uint32_t PickExaminationTransforms(Mt5Object *node, float accumulatedX, float centerX);
void CACH_NormalizeEulerAngles(Vector3i *rotation);
void CACH_ApplyCompositeHandRotation(HandModelWork *hand, int32_t x, int32_t y, int32_t z);
void CACH_ExtractEulerAngles(Vector3i *rotation);
void CACH_OffsetCharacterPosition(Character *character, const Vector3 *delta);
void Matrix4x4_ComposeFromRotation(Vector3i *rotation);
void CACH_GetCompositeHandRotation(HandModelWork *hand, Vector3i *rotation);
void CACH_AttachHandsToTarget(Character *target);
void SyncCurrentPositionAndRotationFromCamera();
void ResolveCompositeTransformEuler(Character *character, HandModelWork *hand, Vector3i *handRotation, Vector3i *composite);
void CACH_RebaseHandRotation(Character *character, HandModelWork *hand, const Vector3i *armRotation, Vector3i *handRotation);
void camCtrlUpdateMatrixStack();
void ApplyRelativePositionToEntity(Character *character, HandModelWork *hand, const Vector3 *position);
void SetCachCurveMiddlePoint(float amount, CachQuadraticCurve *curve);
void FitCachQuadraticCurve(const Vector3 *sampleTimes, CachQuadraticCurve *curve);
void EvaluateCachCurve(float frame, Vector3 *output, const CachQuadraticCurve *curve);
int32_t AdvanceQuadraticCurve(float targetProgress, float stepSize);
int32_t CACH_GetSignedAngleDifference(int32_t target, int32_t current);
void shenStartObserveMode();
void FitPositionExaminationCurves();
int32_t AdjustFieldOfView();
void EndPositionExaminationObserve();
int32_t camCtrlRecalcPerspectiveFov();
int32_t camCtrlUpdateAccelTerm();
void camCtrlUpdateAcceleration();
float CACH_GetReturnInputDelta(float value);
void CACH_ApplyExaminationViewOffset(Vector3 *output, const Vector3 *base, float lateral, float vertical, float depth);
int32_t InitializeExaminationTarget(Character *target);
void UpdateHandMotData();
void camCtrlSetAnchorNodeTo(const int8_t *pose, float blendFrames, Character *target);
void ApplySceneSplineAndRotationSetup();
int32_t AdjustCameraViewAndFoV();
void PlaceSlidingExaminationHands();
void PlaceHingedExaminationHands();
void PlaceHandsForSlidingRelease();
void PlaceHandsForHingedRelease();
int32_t camCtrlResetForLooped();
void CaptureSlidingGrip();
int32_t ApplyRelativeSmoothedCameraPos();
void Matrix4x4_UpdateTransformMatrices_Recursive(Mt5Object *node, Matrix4x4 *primary, Matrix4x4 *secondary);
void UpdateCameraPosAndRot();
int32_t SlideExaminationPart();
int32_t SlideExaminationPartBack();
int32_t SwingExaminationPart();
int32_t SwingExaminationPartBack();
void ManipulateTransformationMatrix(float x, float y, float z);
void UpdateWithCurve();
int32_t CalculateAndAdjustVectorsForCameraFieldOfView();
void shenEndObserveMode();
void CACH_UpdateSavedSearchView(Vector3 *eye, Vector3 *target);
void CACH_SaveActiveInteraction();
void BeginHeldExamination(Character *target);
void BeginSlidingExamination(Character *target);
void BeginHingedExamination(Character *target);
void BeginLiftedExamination(Character *target);
void BeginTakenExamination(Character *target);
void BeginFramedExamination(Character *target);
void BeginPositionExamination(const Vector3 *position);
void PlaceHeldExaminationHands();
void PlaceHandsForHeldRelease();
int32_t StepHeldExaminationHands();
void FitHeldExaminationViewCurves();
int32_t Camera_UpdateRailProgress();
void FitHeldExaminationReturnCurves();
int32_t AdvanceHeldExaminationReturn();
void PlaceLiftedExaminationHands();
void PlaceHandsForLiftedRelease();
void CaptureLiftedExaminationGrip();
void CaptureLiftedPartTransformRecursive(Mt5Object *node, Matrix4x4 *primary);
#endif

void UpdateLiftedExaminationTransforms();
void FitLiftedExaminationViewCurves();
int32_t AdvanceLiftedExaminationEnter();
void FinishLiftedExaminationEnter();
void FitLiftedExaminationReturnCurves();
int32_t AdvanceLiftedExaminationReturn();

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
int32_t PollLiftedExamination();
int32_t PollTakenExamination();
#endif

void PlaceTakenExaminationHands();
void PlaceHandsForTakenRelease();
void FitTakenExaminationViewCurves();
int32_t AdvanceTakenExaminationEnter();
void FitTakenExaminationReturnCurves();
int32_t AdvanceTakenExaminationReturn();
void PlaceFramedExaminationHands();

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void Matrix4x4_ComposeFromRotation(Vector3i *rotation);
void PlaceHandsForFramedRelease();
int32_t AdvanceFramedExaminationEnter();
int32_t AdvanceFramedExaminationReturn();
void FitFramedTakeCurves();
void FitFramedReturnCurves();
int32_t PollFramedExamination();
int32_t PollPositionExamination();
void CACH_ApplyCompositeHandRotation(HandModelWork *hand, int32_t x, int32_t y, int32_t z);
void camCtrlSetAnchorNodeTo(const Vector3s *pose, float blendFrames, Character *target);
void CACH_GetCompositeHandRotation(HandModelWork *hand, Vector3i *rotation);
void ApplyRelativePositionToEntity(Character *character, HandModelWork *hand, const Vector3 *position);
void SyncCurrentPositionAndRotationFromCamera();
void CACH_DetachHandsFromTarget();
void CACH_OffsetCharacterPosition(Character *character, const Vector3 *delta);
int32_t camCtrlResetForLooped();
int32_t ApplyRelativeSmoothedCameraPos();
void Matrix4x4_UpdateTransformMatrices_Recursive(Mt5Object *node, Matrix4x4 *primary, Matrix4x4 *secondary);
void CaptureSlidingGrip();
void UpdateCameraPosAndRot();
int32_t AdvanceSlidingOrHingedExaminationEnter();
int32_t AdvanceSlidingOrHingedExaminationReturn();
int32_t CACH_GetSignedAngleDifference(int32_t target, int32_t current);
void ResolveCompositeTransformEuler(Character *character, HandModelWork *hand, Vector3i *handRotation, Vector3i *composite);
void CACH_RebaseHandRotation(Character *character, HandModelWork *hand, const Vector3i *armRotation, Vector3i *handRotation);
void camCtrlUpdateMatrixStack();
int32_t StepHeldExaminationHands();
int32_t Camera_UpdateRailProgress();
int32_t AdvanceHeldExaminationReturn();
void PlaceHeldExaminationHands();
void PlaceHandsForHeldRelease();
void FitHeldExaminationViewCurves();
void FitHeldExaminationReturnCurves();
void ApplySceneSplineAndRotationSetup();
int32_t AdjustCameraViewAndFoV();
void UpdateWithCurve();
int32_t CalculateAndAdjustVectorsForCameraFieldOfView();
void CACH_UpdateSavedSearchView(Vector3 *eye, Vector3 *target);
void CACH_SaveActiveInteraction();
void camCtrlUpdateAcceleration();
int32_t camCtrlUpdateAccelTerm();
void SetCachCurveMiddlePoint(float amount, CachQuadraticCurve *curve);
void FitCachQuadraticCurve(const Vector3 *sampleTimes, CachQuadraticCurve *curve);
void EvaluateCachCurve(float frame, Vector3 *output, const CachQuadraticCurve *curve);
int32_t AdvanceQuadraticCurve(float targetProgress, float stepSize);
void shenStartObserveMode();
void shenEndObserveMode();
void FitPositionExaminationCurves();
int32_t AdjustFieldOfView();
void EndPositionExaminationObserve();
int32_t camCtrlRecalcPerspectiveFov();
int32_t shenResetCamInteractStates(Character *entity, Character *cameraEntity);
int32_t CACH_BeginTargetMode(Character *target);
int32_t CACH_RequestTargetTransition(int16_t mode);
int32_t CACH_UpdateTargetModeStateMachine();
int32_t CACH_UpdateInterpolatedTargetSpeed();
int32_t CACH_BeginInteractionMode(void *targetOrPosition, int32_t type);
int32_t CACH_PollInteractionMode();
int32_t CACH_LoadSpecialAssets(const SpecialAssetScriptRecord records[2]);
int32_t CACH_UpdateSpecialAssetInput();
int32_t CACH_RequestInteractionExit();
int32_t CACH_SetSpecialAssetList(void *list);
void CACH_QueueSoundCommands(uint32_t globalCommand, uint32_t soundCommand);
#else
void PlaceHandsForFramedRelease();
void FitFramedTakeCurves();
int32_t AdvanceFramedExaminationEnter();
void FitFramedReturnCurves();
int32_t AdvanceFramedExaminationReturn();
int32_t PollHeldExamination();
int32_t PollSlidingExamination();
int32_t PollHingedExamination();
int32_t PollLiftedExamination();
int32_t PollTakenExamination();
int32_t PollFramedExamination();
int32_t PollPositionExamination();
int32_t CACH_BeginInteractionMode(void *targetOrPosition, int32_t type);
int32_t CACH_PollInteractionMode();
int32_t CACH_LoadSpecialAssets(const SpecialAssetScriptRecord records[2]);
int32_t CACH_UpdateSpecialAssetInput();
int32_t CACH_RequestTargetTransition(int16_t mode);
int32_t CACH_RequestInteractionExit();
int32_t CACH_SetSpecialAssetList(void *list);
void CACH_QueueSoundCommands(uint32_t globalCommand, uint32_t soundCommand);
void AssignHNDP();
void CACH_Init();
#endif

extern void *g_specialAssetType;
void Matrix4x4_ApplyViewTransformAndInverse(Character *arm, HandModelWork *anchor, const Vector3i *rotation);
void BuildTargetReleaseCurves();
void CalculateMatrixEulerAngles();
void TransformMatrixCoordinatesAndCalculateEulerAngles();
void HandFingerMidpoint(HandModelWork *anchor, Vector3 *midpoint);
void ApplyFingerPositionToEntity(Character *arm, HandModelWork *anchor, const Vector3 *target);
int32_t UpdateCameraAlongCurve();
void ApplyPosAndEulerAnglesForNodes();
void shenStartInvestigateMode();
void CalculateQuadraticCurves();
void ResetCurve();
void BuildTargetTransitionCurveB();
void CaptureTargetGrip();
int32_t AdvanceTargetReach();
int32_t UpdateAccelerationCurve();
float CACH_GetInputDelta(float previous, int32_t input);
int32_t UpdateCurveAndApply();
void ConvertTargetSpeedToEuler(Vector3i *rotation);
#if SHENMUE_IS_S1
void CACH_ApplyTargetViewOffset(Vector3 *output, const Vector3 *base, float lateral, float vertical, float depth);
void ConfigureTargetModeCamera(const Vector3 *eye, const Vector3 *target, int32_t baseFieldOfView);
#endif
void BuildTargetTransitionCurveA();
void BlendEulerAngles(Vector3i *angles, const Vector3i *target, float amount);
void Vector3_RotateVectorWithinLimits(const Vector3i *reference, Vector3i *angles);
#if !SHENMUE_IS_DC || SHENMUE_IS_S1
bool SettleTargetModeInput();
void InitializeTargetTransitionSpeed(CameraControlState *control);
int32_t CameraSpeedPercentage(const CameraControlState *control);
int32_t AdjustCameraPositionAndOrientationBasedOnDistance();
int32_t AdvanceCameraRailCurveForFieldOfView();
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void InitializeTargetMode();
#elif !SHENMUE_IS_DC || SHENMUE_IS_S1
void InitializeTargetMode(uint16_t requestedMode);
#endif

void TransformMatrixWithStruct(Mt5Object *node);
void ExpandExaminationBoundsWithin(Mt5Object *node, CachModelBounds *bounds, const CachModelBounds *box);

#endif
