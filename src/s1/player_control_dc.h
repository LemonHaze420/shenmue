#if !defined(__cplusplus) && !defined(SHENMUE_S1_PLAYER_CONTROL_HPP)
#define SHENMUE_S1_PLAYER_CONTROL_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include "s1/motion_dc.h"
#include "common/types_dc.h"
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "s1/navigation_dc.h"
#include "platform/dc/input_dc.h"
extern int32_t g_requestedPlayerAnimation;
extern int32_t g_playerHoldingStop;
extern int32_t g_navigationHeading;
int32_t CPCT_GetNewYaw();
int32_t CPCT_GetMovementInputActive();
bool ryoIsFinalBlockedAnimation();
bool ryoIsBlockedStartAnimation();
bool ryoIsBlockedEndAnimation();
bool ShouldTransitionToIdleState(LocomotionAnimRequest *request);
int32_t ryoResolveYawDrivenAnim(LocomotionAnimRequest *request, int32_t mode, int32_t yaw);
void ryoPrimeAnimBlendState(LocomotionAnimRequest *request);
int32_t ryoResolveNextLocomotionAnim(LocomotionAnimRequest *request, int32_t animation, int32_t state, int32_t resolved);

int32_t CPCT_GetLastMovementFacingYaw();

#if SHENMUE_IS_S1
void ryoUpdateLocomotionBlendSlot(MotionInformationWork *motion, int32_t state, LocomotionAnimRequest *request);
#endif
void UpdatePlayerContextAction(Character *character, PlayerControlWork *control);
int32_t StartOrContinueContextAction(Character *character, int32_t action, PlayerControlWork *control);
void StopContextAction(Character *character, int32_t action);

struct IdleAnimationRule {
    uint16_t state;
    uint16_t requestAnimationId;
    uint16_t animationId;
    uint16_t retained06;
    float blendFrame;
    uint32_t retained0c;
};

extern const IdleAnimationRule kIdleAnimationRules[2];
extern float g_navigationPathRadius;
extern NavAnchorPoint g_navigationCurrentAnchor;
extern Vector3 g_navigationCachedPathOrigin;
extern Vector3 g_navigationPathPosition;
extern Vector3 g_navigationPathTarget;
extern int32_t g_navigationYawCorrection;
extern int32_t g_navigationHasPath;
extern int32_t g_navigationSmoothedPathYaw;
extern NavAnchorPoint g_navProbeAnchor;
int32_t CPCT_GetIdleTurnActive();
int32_t CPCT_GetTurnVelocity();
bool navIsAnchorWithinYawSector(SHEN_CONST Vector3 *position, int32_t yaw, SHEN_CONST NavAnchorPoint *anchor, int32_t sector);
void navResolveProbeDirection(const Vector3 *position, int32_t yaw, int32_t phase);
NavAnchorPoint *navCollectForwardAnchors(
    const Vector3 *position, int32_t yaw, int32_t targetYaw, const Vector3 *target, float radius, int32_t sector, int32_t phase);
int32_t navSelectPath(const Vector3 *position, int32_t yaw);
int32_t navGetPreviousHitSource();
const Vector3 *navGetSavedProbePosition();
const Vector3 *navGetForwardProbePosition();
extern const int32_t kNavigationYawClamps[11];
extern const int32_t kNavResolveProbeYawOffsets[14];
bool navAnyRegionContainsPoint(const Vector3 *position);
#define CONTEXT_OBJECT_BAG ((shen_name)(SHEN_NAME4('A', 'B', 'A', 'G')))
#define CONTEXT_OBJECT_LIGHT ((shen_name)(SHEN_NAME4('L', 'I', 'G', 'H')))
#define CONTEXT_OBJECT_RAINCOAT ((shen_name)(SHEN_NAME4('R', 'U', 'C', 'O')))
#define CONTEXT_OBJECT_FOLDED_RAINCOAT ((shen_name)(SHEN_NAME4('R', 'U', 'C', 'F')))
extern const Vector3 kContextBagOffset;
extern const Vector3 kContextLanternOffset;
extern const Vector3 kContextRaincoatOffset;
extern const Vector3 kContextRaincoatFoldedOffset;
SHEN_INLINE constexpr Vector3i kContextBagRotation = {0x28e3, 0x38e3, 0};
SHEN_INLINE constexpr Vector3i kContextRaincoatRotation = {0x360b, 0xb999, 0x9c71};
SHEN_INLINE constexpr Vector3i kContextRaincoatFoldedRotation = {0x18e3, 0xc000, 0xa38e};
extern const Vector3i kContextDetachedRotation;

int32_t navGetActiveAnimationFrames();
float navGetInputSpeed();
SHEN_INLINE constexpr float kNavigationStep = 0.29999998f;
extern const Vector3 kNavigationControlOffset;
enum { kNavigationCandidateCapacity = 100 };
extern const int32_t kNavProbeYawOffsetsPositive[13];
extern const int32_t kNavProbeYawOffsetsNegative[13];
extern const int32_t kNavProbeYawOffsetsWide[36];
extern const int32_t kNavProbeYawOffsetsNarrow[5];

struct ResolvedLocomotion {
    int32_t animationId;
    int32_t animationYaw;
    int32_t requestedYawDelta;
    int32_t residualYaw;
};


struct LocomotionFootState {
    int32_t heightOrdering;
    int32_t depthOrdering;
    Vector3 leftWorld;
    Vector3 rightWorld;
    Vector3 leftLocal;
    Vector3 rightLocal;
    Vector3 previousLeft;
    Vector3 previousRight;
    Vector3 leftDelta;
    Vector3 rightDelta;
    float groundHeight;
};




struct LocomotionAnimRequest {
    int32_t animationId;
    int32_t animationState;
    int32_t frameCount;
    float frame;
    int32_t blendSlot;
    int32_t blendOutLatched;
    int32_t requestAnimationId;
    int32_t resolvedAnimationId;
    float blendFrame;
    int32_t forceBlendOut;
    float playRateMultiplier;
    int32_t shouldTransitionToIdle;
    int32_t metadataAnimationId;
    int32_t metadataFlags;
    float metadataPlaybackRate;
    int32_t turnBlendParam;
};
float motComputeBlendedAnimationFrame(const LocomotionAnimRequest *request);



extern const int32_t kPlayerIdleDirectionAnimations[8];
extern const int32_t kFacingTurnAnimations[16];
#if SHENMUE_IS_S1
SHEN_INLINE constexpr int32_t kAdjustedWalkStartAnimations[8] = {9, 9, 10, 11, 4, 15, 16, 9};
SHEN_INLINE constexpr int16_t kAdjustedWalkStartYaw[8] = {0, 0, -8192, -8192, 0, 8192, 8192, 0};
extern const int32_t kWalkStartAnimations[8];
extern const int16_t kWalkStartYaw[8];
#else
SHEN_INLINE constexpr int32_t kAdjustedWalkStartAnimations[8] = {9, 10, 11, 2, 4, 6, 15, 16};
SHEN_INLINE constexpr int16_t kAdjustedWalkStartYaw[8] = {0, 0, 0, -8192, 0, 8192, 0, 0};
#endif
extern const int32_t kPlayerMotionYawOffsets[33];

struct NavigationSweepRequest {
    const Vector3 *position;
    const Vector3 *direction;
    int32_t *hitYaw;
    float radius;
    uint32_t mask;
};


extern int32_t g_turnModeYaw;
extern int16_t g_turnModeYawFraction;
extern int32_t g_smoothedAnimationYaw;
extern uint8_t g_turnYawResolveMode;
extern uint8_t g_navStrafeBlocked;
extern int16_t g_turnHoldFrameCount;
extern int16_t g_turnFrameCount;
extern int8_t g_angleWrapPolicy;
extern int32_t g_navHasNoLegalFacing;
extern float g_navigationInputSpeed;
extern float g_navigationPathDistance;
extern int32_t g_navigationProbeYawDelta;
extern int32_t g_navigationTurnProbeYaw;
extern int32_t g_navigationSpeedWasLimited;
extern int32_t g_navigationPreviousHitSource;
extern int32_t g_navigationPositiveYawOffset;
extern int32_t g_navigationNegativeYawOffset;
extern int32_t g_navigationSavedBaseYaw;
extern float g_navigationRecomputedSpeed;
extern float g_navigationLateralDistance;
extern float g_navigationProbeDistance;
extern Vector3 g_navigationSavedProbePosition;
extern Vector3 g_navigationForwardProbePosition;
float navGetTurnProbeSpeedLimit(const Vector3 *probe, int32_t yaw);
float navTraceMovement(const NavigationSweepRequest *request);
int32_t navGetRetainedTurnYaw();
bool CPCT_CanStrafeFromIdle();
void ryoUpdateMovementStateInternal(PlayerControlWork *control, InputSlot *input);
bool CPCT_ProbeOffsetFacing(const Vector3 *position, int32_t yaw, Vector3 *output, float distance);
bool cpctValidateAndSetYawDeltaFromEntityPosition(PlayerControlWork *control);
bool navFindNarrowLegalFacing(const Vector3 *position, int32_t yaw, int32_t *output);
int32_t navFindLegalFacing(const Vector3 *position, int32_t yaw, int32_t mode);
bool navIsPlayerProbeValid(const Vector3 *position, float radius);
int32_t navGetPathFacingYaw();
int32_t navGetPathTurnYaw();
float navGetPathDistance();
extern int32_t g_navigationPathTurnYaw;
extern int32_t g_navigationPathYaw;
extern int32_t g_navigationCandidateCount;
extern NavAnchorPoint *g_navigationCandidates[kNavigationCandidateCapacity];
extern int32_t g_minimumYawDeltaNegative;
extern int32_t g_bestYawDeltaPositive;
extern NavAnchorPoint g_navClearanceAnchor;
extern int32_t g_navigationRegionBypass;
int32_t navGetRegionBypass();
int32_t navIsPhysicalProbeClear(const Vector3 *position, float radius);
int32_t navTestCollisionAtPoint(const Vector3 *position, const uint8_t *mask, float radius);
bool navIsProbeHeightAllowed(float height);
bool navIsPointWithinAnchorShell(SHEN_CONST Vector3 *position, SHEN_CONST NavAnchorPoint *anchor, float minimum, float maximum);
NavAnchorPoint *navFindNearestAnchor(const Vector3 *position);
NavAnchorPoint *navSelectBestAnchorByYawDelta(const Vector3 *position, int32_t yaw);
void navComputeProbePointFromYaw(const Vector3 *position, int32_t yaw, Vector3 *output, float distance);
NavAnchorPoint *navProbeClearancePattern(const Vector3 *position, int32_t yaw, int32_t mode, float distance);
NavAnchorPoint *navBuildAnchorCandidatesFromProbePattern(const Vector3 *position, int32_t yaw, int32_t mode);
void navSeedNearestAnchor(const Vector3 *position);
void navGatherNearbyAnchorsFromAreas(const Vector3 *position, int32_t yaw);
extern int16_t g_blockedDirectionFrames;
extern float g_locomotionSpeed;
extern int32_t g_previousPlayerYaw;
extern int32_t g_playerYawVelocity;
extern int32_t g_resolvedAnimationYaw;
extern int32_t g_navTemporaryYaw;
extern int32_t g_navCachedDeltaYaw;
extern int32_t g_targetPlayerYaw;
int32_t CPCT_UseRestrictedSpeedBlend(PlayerControlWork *control);
void CPCT_ResetMovementInputState();
void CPCT_CommitRetainedTurn();
void CPCT_ClearInputTurnOffsets();
void CPCT_ResetSpeedBlend();
int32_t cpctGetNavYawRecomputeEnabled();
bool ryoCanMove();
void ryoUpdateTurnAnimWithYaw(Character *character);
void PlayerMovementInputStateController(InputSlot *input);
void ryoUpdateYawVelocity(int32_t yaw);
bool ryoRequestAnimWithTest(int32_t animation);
int32_t ryoUpdateAnimById(int32_t animation);
ResolvedLocomotion *ryoResolveTurnAnimFromRequestedYaw(int32_t mode, int32_t requestedYaw);
int32_t navAdvancePath(Vector3 *position, int32_t *yaw, int32_t *delta, float speed);
void FindNearestControlPointForPos(const Vector3 *position, int32_t yaw, const Vector3 *projected);
void ryoUpdateAnimPlayRateFromState();
void ryoDriveMotionAndTranslation(Character *character, InputSlot *input);
extern LocomotionFootState g_locomotionFeet;
extern int32_t g_locomotionTrackedNode;
extern int32_t g_blendFrameIterations;
extern int32_t g_turnPhaseTracking;
extern ResolvedLocomotion g_facingMotionSelection;
int32_t CPCT_SelectWalkStart(int32_t *difference);
int32_t CPCT_SelectRunTurnAnimation(int32_t difference);
int32_t CPCT_SelectBackwardWalkTurn(int32_t difference);
int32_t CPCT_SelectBackwardRunTurn(int32_t difference);
int32_t CPCT_SelectAdjustedWalkStart(int32_t *difference);
int32_t shenGetYawTarget(Character *character, int32_t mode, int32_t previous);
int32_t navChooseTurnWrapPolicy(int32_t mode);
extern int32_t g_lastNonHoldMovementState;
extern int32_t g_lastMovementFacingYaw;
bool cpctUpdateFacingFromNavAndYawDelta(PlayerControlWork *control, int32_t animation);
int32_t ryoIsNavigationTransitionActive();
#if SHENMUE_IS_S1
extern uint16_t g_turnDirectionMask;
extern Vector3 g_previousTurnNavigationPosition;
extern int32_t g_deltaYaw;
void CPCT_SetStartAnimationSpeed(float speed, float window);
float CPCT_GetStartAnimationSpeed();
bool cpctGetCurrFrmCnt();
float CPCT_GetSpeedScale();
bool navIsBehindProbeBlocked(int32_t mode, int32_t yawOffset, float radius);
int32_t navGetCollisionFacingDifference(SHEN_CONST CollisionQuery *shape);
float CPCT_UpdateSpeedBlend(MotionInformationWork *motion);
void cpctUpdateStartAnimSpeedAndMovementFlags(MotionInformationWork *motion);
void shenGetAndSetPositionFor(Character *character, MotionInformationWork *motion);
int32_t navUpdateSteeringAndResolveFacing(const Vector3 *position, int32_t yaw);
uint32_t CPCT_IsDirectionInput(int32_t direction);
bool cpctLookYawUsesMovementInput();
bool cpctLookPitchUsesMovementInput();
int32_t CPCT_SelectDirectionalWalkStart(int32_t difference);
void ryoUpdatePlayerClearance(MotionInformationWork *motion);
void ryoPublishTurnYawOffset(int32_t yaw);
#endif

void ryoUpdateEntityPositionForNavigation(Character *character);
float ryoComputeSpeed01FromYawAndClearance(int32_t mode, const Vector3 *probe, int32_t probeYaw, int32_t baseYaw);
void navUpdateMovementConstraintFlags();
extern Vector3 g_navigationNextPosition;
extern int32_t g_navigationPathState;
extern int32_t g_navigationTurnConstraintActive;
extern int32_t g_navigationSpeedConstraintActive;
int32_t navGetPathState();
int32_t navGetTurnConstraintActive();
int32_t navGetSpeedConstraintActive();
int32_t navGetScriptControlState();

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/types_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "common/math_dc.h"

#include "s1/navigation_dc.h"
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
int32_t navIsRegionBypassActive();
void navGetPlayerPosition(Vector3 *position);
int32_t navGetCameraVerticalDirection();
struct PlayerCollisionCache {
    SHEN_CONST CollisionQuery *shape;
    int16_t source;
    int16_t result;
};

extern PlayerCollisionCache g_playerCollisionCache;
#endif

struct PlayerMotionMetadata {
    uint32_t animationId;
    uint32_t flags;
    float playbackRate;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
SHEN_INLINE constexpr PlayerMotionMetadata kPlayerMotionMetadataSets[3][33] = {
    {{ 903,  0x0,  1.0f}, { 1068,  0x0,  1.0f},
        { 1043,  0x0,  1.0f}, { 1069,  0x0,  1.0f},
        { 1071,  0x0,  1.0f}, { 1074,  0x0,  1.0f},
        { 1072,  0x0,  1.0f}, { 1073,  0x0,  1.0f},
        { 1374,  0x0,  1.2857143f}, { 593,  0x0,  1.0f},
        { 603,  0x0,  1.0f}, { 604,  0x0,  1.0f},
        { 605,  0x0,  1.0f}, { 606,  0x0,  1.0f},
        { 609,  0x0,  1.0f}, { 608,  0x0,  1.0f},
        { 607,  0x0,  1.0f}, { 623,  0x0,  1.0f},
        { 623,  0x80,  1.0f}, { 724,  0x0,  1.1999999f},
        { 66,  0x80,  1.0f}, { 1307,  0x0,  1.0f},
        { 1309,  0x0,  1.0f}, { 55,  0x0,  1.0f},
        { 56,  0x0,  1.0f}, { 59,  0x0,  1.0f},
        { 1310,  0x0,  1.0f}, { 1308,  0x0,  1.0f},
        { 1407,  0x0,  1.0f}, { 107,  0x0,  1.0f},
        { 115,  0x80,  1.0f}, { 108,  0x80,  1.0f},
        { 39,  0x0,  1.0f}},
    {{ 1193,  0x0,  1.0f}, { 1068,  0x0,  1.0f},
        { 1043,  0x0,  1.0f}, { 1069,  0x0,  1.0f},
        { 1071,  0x0,  1.0f}, { 1074,  0x0,  1.0f},
        { 1072,  0x0,  1.0f}, { 1073,  0x0,  1.0f},
        { 1195,  0x80,  1.3f}, { 593,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 593,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 606,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 593,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 623,  0x0,  1.0f},
        { 623,  0x80,  1.0f}, { 724,  0x0,  1.1999999f},
        { 66,  0x80,  1.0f}, { 1307,  0x0,  1.0f},
        { 1309,  0x0,  1.0f}, { 55,  0x0,  1.0f},
        { 56,  0x0,  1.0f}, { 59,  0x0,  1.0f},
        { 1310,  0x0,  1.0f}, { 1308,  0x0,  1.0f},
        { 1407,  0x0,  1.0f}, { 107,  0x0,  1.0f},
        { 115,  0x80,  1.0f}, { 108,  0x80,  1.0f},
        { 1192,  0x0,  1.0f}},
    {{ 1193,  0x0,  1.0f}, { 1068,  0x0,  1.0f},
        { 1043,  0x0,  1.0f}, { 1069,  0x0,  1.0f},
        { 1071,  0x0,  1.0f}, { 1074,  0x0,  1.0f},
        { 1072,  0x0,  1.0f}, { 1073,  0x0,  1.0f},
        { 1194,  0x80,  1.3f}, { 593,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 593,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 606,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 593,  0x0,  1.0f},
        { 593,  0x0,  1.0f}, { 623,  0x0,  1.0f},
        { 623,  0x80,  1.0f}, { 724,  0x0,  1.1999999f},
        { 66,  0x80,  1.0f}, { 1307,  0x0,  1.0f},
        { 1309,  0x0,  1.0f}, { 55,  0x0,  1.0f},
        { 56,  0x0,  1.0f}, { 59,  0x0,  1.0f},
        { 1310,  0x0,  1.0f}, { 1308,  0x0,  1.0f},
        { 1407,  0x0,  1.0f}, { 107,  0x0,  1.0f},
        { 115,  0x80,  1.0f}, { 108,  0x80,  1.0f},
        { 1192,  0x0,  1.0f}}};
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
SHEN_INLINE constexpr PlayerMotionMetadata kPlayerMotionMetadataSets[3][33] = {
    {{903, 0x0, 1.0f}, {1068, 0x0, 1.0f}, {1043, 0x0, 1.0f}, {1069, 0x0, 1.0f}, {1071, 0x0, 1.0f}, {1074, 0x0, 1.0f}, {1072, 0x0, 1.0f}, {1073, 0x0, 1.0f},
        {1374, 0x0, 1.2857143f}, {593, 0x0, 1.0f}, {603, 0x0, 1.0f}, {604, 0x0, 1.0f}, {605, 0x0, 1.0f}, {606, 0x0, 1.0f}, {609, 0x0, 1.0f}, {608, 0x0, 1.0f},
        {607, 0x0, 1.0f}, {623, 0x0, 1.0f}, {623, 0x80, 1.0f}, {724, 0x0, 1.1999999f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f},
        {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x80, 1.0f}, {870, 0x80, 1.0f},
        {870, 0x0, 1.0f}},
    {{1193, 0x0, 1.0f}, {1068, 0x0, 1.0f}, {1043, 0x0, 1.0f}, {1069, 0x0, 1.0f}, {1071, 0x0, 1.0f}, {1074, 0x0, 1.0f}, {1072, 0x0, 1.0f}, {1073, 0x0, 1.0f},
        {1195, 0x80, 1.2857143f}, {593, 0x0, 1.0f}, {603, 0x0, 1.0f}, {604, 0x0, 1.0f}, {605, 0x0, 1.0f}, {606, 0x0, 1.0f}, {609, 0x0, 1.0f}, {608, 0x0, 1.0f},
        {607, 0x0, 1.0f}, {623, 0x0, 1.0f}, {623, 0x80, 1.0f}, {1418, 0x0, 1.1999999f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f},
        {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x80, 1.0f}, {870, 0x80, 1.0f},
        {870, 0x0, 1.0f}},
    {{1193, 0x0, 1.0f}, {1068, 0x0, 1.0f}, {1043, 0x0, 1.0f}, {1069, 0x0, 1.0f}, {1071, 0x0, 1.0f}, {1074, 0x0, 1.0f}, {1072, 0x0, 1.0f}, {1073, 0x0, 1.0f},
        {1194, 0x80, 1.2857143f}, {593, 0x0, 1.0f}, {603, 0x0, 1.0f}, {604, 0x0, 1.0f}, {605, 0x0, 1.0f}, {606, 0x0, 1.0f}, {609, 0x0, 1.0f}, {608, 0x0, 1.0f},
        {607, 0x0, 1.0f}, {623, 0x0, 1.0f}, {623, 0x80, 1.0f}, {724, 0x0, 1.1999999f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f},
        {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x0, 1.0f}, {870, 0x80, 1.0f}, {870, 0x80, 1.0f},
        {870, 0x0, 1.0f}}};
#endif

struct AnimBlendEntry {
    int32_t animationId;
    float frames;
    float blendRate;
    float rootMotionZ;
    float frameOffset;
    float startFrame;
    float blendStartLeft;
    float blendStartRight;
    float blendEndThreshold;
    float end2;
    float end3;
    float endBlendCutoff;
    float endFrame;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct PlayerSleepSchedule {
    uint8_t flags;
    SHEN_BYTE retained01;
    int16_t promptStartMinutes;
    int16_t promptEndMinutes;
    int16_t transitionStartMinutes;
    int16_t transitionEndMinutes;
    SHEN_BYTE retained0a[2];
    shen_name area;
    int32_t scene;
    int32_t entry;
};

#define PLAYER_SLEEP_AREA ((shen_name)(SHEN_NAME4('S', 'Y', '0', '1')))
extern PlayerSleepSchedule g_playerSleepSchedule;
extern uint32_t g_playerControlInitializationFlags;
extern int32_t g_playerControlInitializeSleepSchedule;
struct PlayerControlWork {
    uint8_t controlMode;
    uint8_t previousAutoRotateYawDelta;
    uint8_t inputYawDelta8;
    uint8_t previousInputYawLow;
    uint8_t previousInputYawHigh;
    uint8_t numActiveFrames;
    uint16_t pressedPriority;
    uint16_t heldInput;
    SHEN_BYTE retained00a[2];
    int32_t desiredFacingYaw;
    int32_t cameraAccumulatedYaw;
    uint16_t flags;
    SHEN_BYTE retained016[2];
    uint32_t retainedInput;
    int32_t controlGate;
    uint32_t state;
    PlayerMotionMetadata motionMetadata[33];
    float turnIntensitySmoothed;
    float turnBurstAccum;
    Vector3 retainedPosition;
    int32_t retained1c4;
    int32_t retained1c8;
    PlayerSleepSchedule *sleepSchedule;
    uint16_t idleLoopFrames;
    uint16_t idleLoopTarget;
    uint8_t savedBlendValid;
    SHEN_BYTE retained1d5;
    uint8_t savedBlendMode;
    uint8_t savedBlendFrameCount;
    int8_t cameraStickX;
    int8_t cameraStickY;
    uint8_t stateFlags;
    uint8_t scriptState;
    int32_t desiredYaw;
    int32_t navProbeYawLastStable;
    int32_t yawOffset;
    int32_t committedTurnAccumYaw;
    int16_t action;
    uint8_t contextActionState;
    int8_t scriptControlState;
    SHEN_BYTE retained1f0;
    int8_t modeState;
    SHEN_BYTE retained1f2[2];
    int32_t retained1f4;
    int32_t retained1f8;
    float startAnimationSpeed;
    float speedAdjustWindow;
    float speedTime;
    uint8_t resetSpeedBlend;
    uint8_t applyDeferredTranslation;
    SHEN_BYTE retained20a[2];
    Vector3 deferredTranslation;
    uint32_t retained218;
    uint32_t currentMode;
    int32_t blockedCanControl;
    uint8_t isRunning;
    uint8_t wasRunning;
    uint8_t turnCommitCanMove;
    uint8_t retained227;
    int32_t turnAngleAdjustment;
    int32_t turnAdjustSmoothed;
    int32_t turnVelocity;
    uint8_t hasNavProbeYawTarget;
    SHEN_BYTE retained235;
    int16_t tatehizaState;
    int32_t idleTurnActive;
    int32_t facingYaw;
    InputSlot *inputSource;
    uint8_t allowTurnInPlace;
    uint8_t currentFrameCount;
    SHEN_BYTE retained246[2];
    int32_t idleTurnCounter;
    uint8_t enableNavYawRecompute;
    uint8_t facingProbeClear;
    SHEN_BYTE retained24e[2];
    int32_t newYaw;
    int32_t facingYawDelta;
    int32_t lateralSnapYaw;
    int8_t idleTurnMode;
    uint8_t idleTurnIntensity;
    uint8_t idleTurnTimer;
    SHEN_BYTE retained25f;
    uint32_t ticks;
    int32_t navProbeYaw;
    uint16_t yawBlendBackTimer;
    uint16_t yawDriftTimer;
    uint8_t footPlantingEnabled;
    uint8_t walkVolumeGraceFrames;
    uint8_t movementInputActive;
};

extern PlayerControlWork *g_pControlPadController;
extern MotionInformationPrefix *g_playerMotion;
extern Character *g_playerCharacter;
extern uint8_t g_playerCameraControlMode;
int32_t navGetCameraControlMode();
int32_t ryoGetControlMode();
void CPCT_SetMotionMetadataAnimation(Character *character, int32_t index, uint32_t animation);
void navSetControlMode(int8_t mode);
int32_t navGetDesiredYaw();
void navGetPlayerPosition(Vector3 *position);
int32_t navGetMovementAnimationFrames();
int32_t navGetFacingYaw();
InputSlot *navGetInput();
int32_t navIsMovementBlendActive();
extern CharacterNodePrefix *g_playerRootNode;
void navBindPlayerCharacter(Character *character);
extern int32_t g_navigationMovementEnabled;
extern float g_animPlayRate;
void navSetMovementEnabled(int32_t enabled);
void SetPlayerAnimationRate(float rate);
void CPCT_InitializeNavigation(Character *character);
void CPCT_SelectAnimationSet(int32_t mode);
void CPCT_SetMotionMetadata(Character *character, const PlayerMotionMetadata *metadata);
uint32_t cpctGetMotionAnimation(int32_t index);
void ConfigureBlendAnimation(int32_t slot, int32_t animation, float blendRate, float frameOffset);
void SetupRyoBlendAnimations(int32_t primary, int32_t secondary);
void MOTN_FootPlantingCallback(MotionInformationPrefix *motion);
int32_t MOTN_IsFootPlantingExcludedAnimation(MotionInformationPrefix *motion);
int32_t CPCT_IsFootPlantingEnabled(Character *character);
extern float g_ryoLeftFootGroundHeight;
extern float g_ryoRightFootGroundHeight;
extern float g_ryoLeftFootHeightAdjustment;
extern float g_ryoRightFootHeightAdjustment;
void cewpUpdatePlayerYaw(Character *character);
void ryoSetInitialControl(Character *character, PlayerControlWork *control);
void CPCT_Allocate(Character *character);
void CPCT_Callback(Character *character, void *payload);
void CPCT_UpdateSleepSchedule(Character *character, PlayerControlWork *control);
void CPCT_BeginSleepFade();
void CPCT_UpdateWalkVolumeGrace(PlayerControlWork *control);
extern uint8_t g_playerMovementReleaseFrames;
extern uint8_t g_playerTriggerReleaseFrames;
extern int32_t g_playerDiagonalWalkStartsEnabled;
int32_t CPCT_TestRequestedObjectClearance(Character *candidate, int32_t parameter);
int32_t CPCT_IsRequestedObjectClear(Character *character);
void CPCT_ProcessRequestedFlag(Character *character, PlayerControlWork *control);
void CPCT_RequestInteraction(Character *character, PlayerControlWork *control);
int32_t CPCT_GetInputFacingYaw(PlayerControlWork *control, int32_t baseYaw);
int32_t CPCT_UpdateInputFacing(Character *character, PlayerControlWork *control);
void CPCT_UpdateMovementIntensity(Character *character, PlayerControlWork *control);
float CPCT_UpdateSpeedBlend(MotionInformationPrefix *motion);
int32_t CPCT_IsLeftFootLeading(const Vector3 *position, const Vector3 *left, const Vector3 *right, int32_t yaw);
void CPCT_RequestMovementStop(Character *character, PlayerControlWork *control, int32_t mode);
void CPCT_ClearMovementAndStop(Character *character, PlayerControlWork *control);
int32_t CPCT_SelectRunStart(int32_t difference);
void CPCT_RequestMovementStart(Character *character, PlayerControlWork *control, int32_t mode);
void CPCT_UpdateIdleInput(Character *character, PlayerControlWork *control);
void CPCT_UpdateTurnAnimation(Character *character, PlayerControlWork *control, int32_t mode, int32_t command);
void CPCT_UpdateStopAnimation(Character *character, PlayerControlWork *control);
void CPCT_UpdateMovementInput(Character *character, PlayerControlWork *control);
void CPCT_UpdateOtherAnimation(Character *character, PlayerControlWork *control);
void CPCT_UpdateMode0(Character *character, PlayerControlWork *control);
void CPCT_PrepareFacingConstraintNullsub(const Vector3 *position, int32_t target);
int32_t CPCT_ResolveFacingConstraintNullsub(Character *character, const Vector3 *position, int32_t yaw, int32_t cameraYaw);
void CPCT_UpdateTriggerIdle(Character *character, PlayerControlWork *control);
void CPCT_UpdateTriggerMovement(Character *character, PlayerControlWork *control);
void CPCT_UpdateManualCameraTarget(Character *character, PlayerControlWork *control);
void CPCT_UpdateManualFacing(Character *character, PlayerControlWork *control, InputSlot *input);
void CPCT_UpdateMode1(Character *character, PlayerControlWork *control, InputSlot *input);
void ryoRequestYawRecalculation();
bool ryoUpdateTatehizaStateAndControlLock(Character *character, PlayerControlWork *control, const InputSlot *input);
void CPCT_ClearHorizontalDisplacement(Character *character);
void CPCT_SetWalkVolumeFlag(int32_t enabled);
void CPCT_SetRunVolumeFlag(int32_t enabled);
void CPCT_UpdateIdleTurnTimer(PlayerControlWork *control);
#define COLLISION_PROPERTY_WALK ((shen_name)(SHEN_NAME4('W', 'A', 'L', 'K')))
extern int32_t g_cameraAccumulatedYawSample;
void CPCT_PrepareMotionFlags(Character *character);
int32_t navHasActivePathTraversal();
void CPCT_UpdateWalkVolume(Character *character);
int32_t ryoGetCurrentTurnMode();
void ryoGetYaw_0(Character *character, PlayerControlWork *control);
void CPCT_UpdateNavigationCamera();
void UpdatePlayerPositionHistory(Character *character);
int32_t CPCT_CanRecomputeNavigationYaw(PlayerControlWork *control);
float navProbeDesiredYaw(int32_t yaw, int32_t previousYaw, float radius);
float navGetLastProbeDistance();
int32_t ryoIsIdleRootVariant();
float navGetLateralDistance();
bool CPCT_IsIdleTurnModeActive(PlayerControlWork *control);
extern int32_t g_previousPlayerAnimationState;
extern float g_playerAnimationRateScale;
float ryoUpdateCachedStates();
int32_t ComputeLateralClearanceYaw(PlayerControlWork *control, float maxSpeed, int32_t yaw);
int32_t ryoComputeTurnAngleAdjust(PlayerControlWork *control, int32_t yaw, bool firstGear);
void ryoUpdateControllerInputPhase1(Character *character, PlayerControlWork *control);
void ryoUpdateControllerInputPhase2(Character *character, PlayerControlWork *control);
void ryoUpdateLocomotionSpeedScalar(Character *character);
int32_t CPCT_GetRootFacingDifference();
int32_t CPCT_GetTurnAccumulationLimit(int32_t side);
int32_t CPCT_GetLookTurnLimit(int32_t side);
void CPCT_PublishLookTurn(PlayerControlWork *control);
int32_t cpctGetFlagSetActive();
bool CPCT_IsRunRequested();
void ryoUpdateMovementInputState(PlayerControlWork *control, InputSlot *input);
bool navIsBehindProbeBlocked(int32_t mode, int32_t yawOffset, float radius);
extern uint16_t g_turnDirectionMask;
extern Vector3 g_previousTurnNavigationPosition;
extern int32_t g_navigationManualSpeedToggle;
int32_t navUpdateSteeringAndResolveFacing(const Vector3 *position, int32_t yaw, int32_t probeYaw);
void shenGetAndSetPositionFor(Character *character, MotionInformationPrefix *motion);
void ryoTransformWorldToPlayerYawSpace(const Vector3 *point, Vector3 *output);
float ryoComputeYawOffsProbeWithIntersection(const Vector3 *point, int32_t yaw, float distance);
void ryoUpdatePlayerClearance(MotionInformationPrefix *motion);
uint32_t CPCT_GetMotionMetadataFlags(int32_t index);
float CPCT_GetMotionMetadataRate(int32_t index);
void ryoUpdateLocomotionBlendSlot(MotionInformationPrefix *motion, int32_t state, LocomotionAnimRequest *request);
int32_t navSelectIdleAnimation(int32_t *blendOut);
int32_t getNextAnimState_Internal(int32_t animation);
void cpctUpdateStartAnimSpeedAndMovementFlags(MotionInformationPrefix *motion);
extern const float kNavigationYawWeights[11];

int32_t navAdvanceNamedPath(Vector3 *position, int32_t *yaw, float speed);
extern float g_navigationPathStep;
int32_t navAdvancePath(Vector3 *position, int32_t *yaw, int32_t *pitch, float speed);
void ryoUpdatePlayerControllerFrame(Character *character, PlayerControlWork *control, InputSlot *input);
void ryoUpdateFollower(Character *character, InputSlot *input);
void cpctSetDefaultIdle(PlayerControlWork *control);
void CPCT_InitializeSleepSchedule(PlayerControlWork *control);
void CPCT_InitializeSleepFlags(PlayerControlWork *control);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
extern AnimBlendEntry g_animBlendTable[7];
extern int32_t g_currentAnimBlendIndex;
extern float g_animPlayRate;
extern Vector3 g_playerNavigationPosition;
extern int32_t g_currentPlayerYaw;
extern int32_t g_navSteeringClampIndex;
extern const NavNamedPoint *g_currentControlPoint;
extern int32_t g_forcedControlMode;
extern NavNamedPoint g_currentControlPointWorld;
extern int32_t g_currentTurnMode;
extern int32_t g_playerYawAngularSmoothed;
extern int32_t g_playerYawAngularTarget;
extern int32_t g_playerTurnStep;
extern int32_t g_navigationTurnEnabled;
extern int32_t g_turningPhase;
extern uint16_t g_blockedDirectionMask;
extern int32_t g_navigationAnimationState;
extern int32_t g_movementBlockedFrames;
extern int32_t g_navigationProbeResetPending;
extern int32_t g_navigationRootPositionPending;
void ryoCalcCurrentYaw();
void ryoBeginNavigationControl();
void ryoUpdateTurnModeEx();
int32_t getNextAnimState_Internal(int32_t animation);
void CPCT_SaveMotionBlend(Character *character, PlayerControlWork *control, MotionInformationWork *motion);
void CPCT_RestoreMotionBlend(Character *character, PlayerControlWork *control, MotionInformationWork *motion);
void CPCT_ApplyMotionResetFlags(Character *character, MotionInformationWork *motion);
void ConfigureBlendAnimation(int32_t slot, int32_t animation, float blendRate, float frameOffset);
void SetupRyoBlendAnimations(int32_t primary, int32_t secondary);
void SetPlayerAnimationRate(float rate);
void navInitializeSteeringProbes();
void navResetSteeringProbeState(const Vector3 *position, int32_t yaw);
void ClearForcedControlPoint();
void ResetTurnSmoothing();
void ryoResetTurnMode();
int32_t ryoUpdateTurnMode(Character *character);
void cewpUpdatePlayerYaw(Character *character);

struct PlayerControlWork {
    uint8_t controlMode;
    uint8_t previousAutoRotateYawDelta;
    uint8_t inputYawDelta8;
    uint8_t previousInputYawLow;
    uint8_t previousInputYawHigh;
    uint8_t numActiveFrames;
    uint16_t pressedPriority;
    uint16_t heldInput;
    SHEN_BYTE retained00a[2];
    int32_t desiredFacingYaw;
    int32_t cameraAccumulatedYaw;
    uint16_t flags;
    uint16_t retained016;
    uint32_t retainedInput;
    int32_t controlGate;
    uint32_t state;
    PlayerMotionMetadata motionMetadata[33];
    float turnIntensitySmoothed;
    float turnBurstAccum;
    uint16_t idleLoopFrames;
    uint16_t idleLoopTarget;
    uint8_t savedBlendValid;
    uint8_t savedBlendMode;
    uint8_t savedBlendFrameCount;
    int8_t cameraStickX;
    int8_t cameraStickY;
    int8_t stateFlags;
    int8_t scriptState;
    SHEN_BYTE retained1c3;
    int32_t desiredYaw;
    int32_t navProbeYawLastStable;
    int32_t autoRotateYawDelta;
    int32_t inputYawDelta;
    int16_t action;
    uint8_t contextActionState;
    int8_t scriptControlState;
    SHEN_BYTE retained1d8;
    int8_t modeState;
    SHEN_BYTE retained1da[2];
    int32_t yawOffset;
    int32_t committedTurnAccumYaw;
    float startAnimationSpeed;
    float speedAdjustWindow;
    float speedTime;
    uint8_t resetSpeedBlend;
    uint8_t applyDeferredTranslation;
    SHEN_BYTE retained1f2[2];
    uint32_t currentMode;
    int32_t blockedCanControl;
    uint8_t isRunning;
    uint8_t wasRunning;
    uint8_t turnCommitCanMove;
    SHEN_BYTE retained1ff;
    int32_t turnAngleAdjustment;
    int32_t turnAdjustSmoothed;
    int32_t turnVelocity;
    uint8_t hasNavProbeYawTarget;
    SHEN_BYTE retained20d;
    int16_t tatehizaState;
    int32_t idleTurnActive;
    int32_t secondaryYawOffset;
    InputSlot *inputSource;
    uint8_t allowTurnInPlace;
    int8_t currentFrameCount;
    SHEN_BYTE retained21e[2];
    int32_t idleTurnCounter;
    uint8_t enableNavYawRecompute;
    uint8_t facingProbeClear;
    SHEN_BYTE retained226[2];
    int32_t newYaw;
    int32_t facingYawDelta;
    int32_t lateralSnapYaw;
    int8_t idleTurnMode;
    int8_t idleTurnIntensity;
    uint8_t idleTurnTimer;
    SHEN_BYTE retained237;
    uint32_t ticks;
    int32_t navProbeYaw;
    int16_t yawBlendBackTimer;
    int16_t yawDriftTimer;
    uint8_t footPlantingEnabled;
    uint8_t movementInputActive;
    uint8_t fightOnly;
    uint8_t lookRunMode;
    int32_t blockedResolveTurnAccumYaw;
    float resolvedMovementSpeed;
    uint8_t triggerHigh;
    uint8_t lookYawUsesMovementInput;
    uint8_t lookPitchUsesMovementInput;
    uint8_t pressedPriorityDown;
    uint8_t runOverride;
    SHEN_BYTE retained255[3];
    int8_t ticksHeld;
    int8_t busy;
    uint8_t loadHoldActive;
    uint8_t sleepPromptPending;
    int16_t walkVolumeGraceFrames;
    SHEN_BYTE retained25e[2];
    uint32_t inputMode;
    float speedScale;
    uint32_t areaId;
};

void ryoHoldSearchInput();
extern PlayerControlWork *g_pControlPadController;
extern MotionInformationWork *g_playerMotion;
extern Character *g_playerCharacter;
extern CharacterNode *g_playerRootNode;
extern float g_playerNavigationClearanceRadius;
extern int32_t g_previousPlayerNodeYaw;
extern int32_t g_playerNodeYaw;
extern int32_t g_playerMovementState;
extern int32_t g_previousPlayerAnimationState;
extern int32_t g_ryoCurrentAnimationState;
extern int32_t g_inputStateHoldFrames;
extern uint16_t g_directionChordMask;
extern uint16_t g_directionChordState;
extern int8_t g_turnInputLockoutFrames;
extern int8_t g_snapFailCounter;
extern uint8_t g_debugAnimationFlag;
extern uint8_t g_playerLookRunSwapMode;
extern int32_t g_cpctLoadHoldInputLatched;
extern int32_t g_navigationCollisionCacheSkip;
extern int32_t g_navigationHitCacheValid;
extern int32_t g_navigationMapCollisionEnabled;
extern int32_t g_navigationCharacterCollisionEnabled;
extern int32_t g_ryoFootPlantHeightsValid;
extern float g_ryoLeftFootGroundHeight;
extern float g_ryoRightFootGroundHeight;
extern float g_ryoFootVerticalOffset;
extern float g_ryoLeftFootHeightAdjustment;
extern float g_ryoRightFootHeightAdjustment;
extern float g_ryoLeftFootPreviousRawHeight;
extern float g_ryoRightFootPreviousRawHeight;
extern float g_ryoLeftFootSolvedHeight;
extern float g_ryoRightFootSolvedHeight;
int32_t CPCT_IsFootPlantingEnabled(Character *character);
int32_t MOTN_IsFootPlantingExcludedAnimation(MotionInformationWork *motion);
extern uint32_t g_currentAnimationId;
extern int32_t g_ryoIdleAnimationIterations;
extern int16_t g_ryoIdleTurnInPlaceCounter;
extern int16_t g_ryoIdleResetCounter;
extern int16_t g_playerAnimationActiveFrames;
extern uint8_t g_areaIdleCountBlocked;
extern int32_t g_areaIdleFrameCounterIndex;
extern int32_t g_navStateCurrent;
extern int32_t g_navigationMovementEnabled;
extern int8_t g_playerCameraControlMode;
extern uint8_t g_tmexValHigh;
extern uint8_t g_cpctOperandEnabled;
extern const shen_name kPlayerSleepPromptScenarioNames[4];
extern uint8_t g_cpctScheduledOperandEnabled;
extern int32_t g_cpctScheduledOperandActive;
int32_t cpctGetScheduledOperandEnabled();
extern int32_t g_cpctInputUpdatePending;
extern uint32_t g_cpctLastOperand;
extern uint32_t g_cpctScheduledOperand;
extern InputSlot g_filteredPlayerInput;
void cpctSetDefaultIdle(PlayerControlWork *control);
void CPCT_Allocate(Character *character);
void CPCT_Callback(Character *character, void *payload);
void navBindPlayerCharacter(Character *character);
Character *CPCT_Toggle(Character *character);
void ryoSetInitialControl(Character *character, PlayerControlWork *control);
void navSetControlMode(int8_t mode);
int32_t navGetCameraControlMode();
int32_t navGetFacingYaw();
int32_t navGetDesiredYaw();
void CPCT_SetMotionMetadata(Character *character, const PlayerMotionMetadata *metadata);
uint32_t cpctGetMotionAnimation(int32_t index);
uint32_t CPCT_GetMotionMetadataFlags(int32_t index);
float CPCT_GetMotionMetadataRate(int32_t index);
void CPCT_FilterInputState(InputSlot *input, int32_t mode);
void CPCT_FilterPlayerInput(int32_t mode);
void CPCT_UpdateInputMode(PlayerControlWork *control);
void CPCT_ClearCameraHeightFlag();
void CPCT_SelectAnimationSet(int32_t mode);
uint32_t cpctGetRequestedAnimationId(MotionInformationWork *motion);
int32_t navSelectIdleAnimation(int32_t *blendOut);
void ProcessRequestedAnimation(MotionInformationWork *motion, PlayerControlWork *control, int32_t index);
void CPCT_InitializeNavigation(Character *character);
extern float g_ryoContextMotionSpeed;
extern uint8_t g_previousSleepMenuStatus;
bool CPCT_CanTriggerSleepEvent(PlayerControlWork *control, int32_t mode);
void CPCT_BeginSleepFade();
void CPCT_UpdateSleepSchedule(Character *character, PlayerControlWork *control);
int32_t CPCT_ControlRequestedRuntimeObject(int32_t mode);
int32_t CPCT_ControlScheduledRuntimeObject(int32_t mode, int32_t index);
void RequestTMEXState(int32_t mode);
void CPCT_PreparePlayerCollisionCache();
void UpdatePlayerAnimationState();
int32_t ComputeNextRyoStateFromAnim(uint32_t animation);
InputSlot *navGetInput();
int32_t CPCT_IsLookInputRequested();
int32_t navGetCurrentState();
void ProcessTMEXState(PlayerControlWork *control);
void SCEN_UpdateTimedTransitionScheduler();
void CPCT_Process(PlayerControlWork *control);
void ryoRequestNewMode(int32_t mode);
int32_t ryoGetRequestedMode();
void ProcessRequests(int32_t request);
bool motiCheckLocomotionState(const MotionInformationWork *motion);
void CPCT_UpdateLoadHoldInputLatch(PlayerControlWork *control);
void navSetLoadHold(int32_t enabled);
void navSkipNextCollisionCacheUpdate();
InputSlot *cpctRefreshInputFromPad(PlayerControlWork *control, PadCaptureEntry *pad);
void UpdateContextActionRootMotionTarget(Character *character);
void CPCT_UpdateAuthorSearchControl(PlayerControlWork *control);
int32_t UpdateRyoIdleAnimationWithRootMotion(Character *character, PlayerControlWork *control, int32_t *blendOut);
int32_t ryoCanAcceptMovementInput();
int32_t CPCT_IsSearchOrInteractionInputActive();
int32_t CPCT_CanApplyDeferredTranslation(MotionInformationWork *motion);
void navSynchronizeRootPosition(Character *character, MotionInformationWork *motion);
#define COLLISION_PROPERTY_WALK ((shen_name)(SHEN_NAME4('W', 'A', 'L', 'K')))
int32_t CPCT_GetTatehizaState();
bool ryoUpdateTatehizaStateAndControlLock(Character *character, PlayerControlWork *control, const InputSlot *input);
void CPCT_ClearPitchAndRoll(Character *character);
void CPCT_PrepareMotionFlags(Character *character);
int32_t navHasActivePathTraversal();
void CPCT_UpdateWalkVolume(Character *character, PlayerControlWork *control);
int32_t CPCT_TestRequestedObjectClearance(Character *candidate, int32_t parameter);
int32_t CPCT_IsRequestedObjectClear(Character *character);
int32_t CPCT_ConsumeRequestedObject();
void CPCT_ProcessRequestedFlag(Character *character, PlayerControlWork *control);
extern int32_t g_cameraAccumulatedYawSample;
int32_t CPCT_GetInputFacingYaw(PlayerControlWork *control, int32_t baseYaw);
int32_t ryoGetCurrentTurnMode();
void ryoGetYaw_0(Character *character, PlayerControlWork *control);
int32_t cpctGetFlagSetActive();
int32_t navGetMovementAnimationFrames();
int32_t ryoIsIdleRootVariant();
int32_t navGetMovementYawOffset();
float navGetLateralDistance();
bool CPCT_IsIdleTurnModeActive(PlayerControlWork *control);
uint32_t navGetControlSignal();
int32_t navGetMovementBaseYaw();
float ryoUpdateCachedStates();
int32_t ComputeLateralClearanceYaw(PlayerControlWork *control, float maxSpeed, int32_t yaw);
int32_t navGetPreviousHitKind();
void navGetOffsetPoint(const Vector3 *position, int32_t yaw, Vector3 *output, float distance);
bool CEWP_SegmentBlocked(const Vector3 *start, const Vector3 *end);
int32_t navTestCollisionSegment(const Vector3 *start, const Vector3 *end, const uint8_t *mask);
int32_t navTestCollisionCache(SHEN_CONST CollisionQuery *query, uint32_t flags, SHEN_CONST CollisionQuery **hit);
int32_t navTestCharacterCollision(SHEN_CONST CollisionQuery *query, SHEN_CONST CollisionQuery **hit);
int32_t navTestAuxiliaryCollision(SHEN_CONST CollisionQuery *query, SHEN_CONST CollisionQuery **hit);
int32_t navTestMapCollisionQuery(SHEN_CONST CollisionQuery *query, SHEN_CONST uint8_t *mask);
extern int32_t g_navigationPreviousHitKind;
extern int32_t g_navigationMovementBaseYaw;
extern float g_playerAnimationRateScale;
int32_t ryoComputeTurnAngleAdjust(PlayerControlWork *control, int32_t yaw, bool firstGear);
extern int32_t g_navigationMovementYawOffset;
void ryoUpdateControllerInputPhase1(Character *character, PlayerControlWork *control);
int32_t CPCT_CanRecomputeNavigationYaw(PlayerControlWork *control);
float navProbeDesiredYaw(int32_t yaw, int32_t previousYaw, float radius);
float navGetLastProbeDistance();
float ryoComputeNavAngleDeltaAtYaw(const Vector3 *probe, int32_t yaw, int32_t *difference, float radius);
void ryoUpdateControllerInputPhase2(Character *character, PlayerControlWork *control);
void ryoUpdateLocomotionSpeedScalar(Character *character);
void ryoUpdateMovementInputState(PlayerControlWork *control, InputSlot *input);
void CPCT_UpdateNavigationCamera();
void CPCT_UpdateMovementIntensity(Character *character, PlayerControlWork *control);
void CPCT_RequestInteraction(Character *character, PlayerControlWork *control);
void CPCT_UpdateIdleTurnTimer(PlayerControlWork *control);
void ryoRequestYawRecalculation();
void ryoUpdatePlayerControllerFrame(Character *character, PlayerControlWork *control, InputSlot *input);
void ryoUpdateFollower(Character *character, InputSlot *input);
int32_t ryoGetControlMode();
int32_t navGetForcedControlMode();
const NavNamedPoint *navGetForcedControlPoint();
void ryoBlockControl();
void ryoReleaseControlBlock();
void ryoSetScriptControlState(int32_t state);
bool navIsSpecialControlActive();
void ryoSetContextActionsEnabled(int32_t enabled);
bool CPCT_IsRunRequested();
bool navIsMovementBlendActive();
void ryoSetCrouchInputEnabled(int32_t enabled);
void CPCT_SetFootPlantingEnabled(Character *character, int32_t enabled);
int32_t cpctIsTatehizaStateActive();
void navUpdateRyoNavYaw(Character *character);
bool navSetSleepArea(uint32_t area);
void navMoveToHome();
void navSetMovementEnabled(int32_t enabled);
int32_t navGetMovementEnabled();
void ryoSetStateFlags(int32_t flags);
int32_t ryoGetStateFlags();
void ryoSetScriptState(int32_t state);
void CPCT_SetWalkVolumeFlag(int32_t enabled);
void CPCT_SetRunVolumeFlag(int32_t enabled);
void CPCT_SetMotionMetadataAnimation(Character *character, int32_t index, uint32_t animation);
void cpctEnableOperand();
void cpctDisableOperand();
int32_t cpctGetOperandEnabled();
void CPCT_SetLastOperand(uint32_t operand);
bool cpctIsCurrentOperand(uint32_t identifier);
bool cpctIsPreviousOperand(uint32_t identifier);
bool ShouldRun();
void navDisableRegionFilterBypass();
void navEnableRegionFilterBypass();
int32_t navGetCameraStickX();
int32_t navGetCameraStickY();
int32_t navGetCameraFacingYaw();
#endif

uint16_t CPCT_GetScriptToggle();
void CPCT_EnableScriptToggle();
void CPCT_DisableScriptToggle();
void CPCT_SetSleepSchedule(
    int16_t promptHour, int16_t promptMinute, int16_t transitionHour, int16_t transitionMinute, int32_t scene, shen_name area, int32_t entry);

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void SetShouldSleepFlag(int32_t mode);
Character *CPCT_Toggle(Character *character);
int32_t CPCT_QuantizeDirectionInput(int32_t value);
InputSlot *cpctRefreshInputFromPad(PlayerControlWork *control, PadCaptureEntry *pad);
void CPCT_ClearInputState();
void CPCT_ClearCameraHeightFlag();
int32_t CPCT_CanApplyDeferredTranslation(MotionInformationPrefix *motion);
void navSynchronizeRootPosition(Character *character, MotionInformationPrefix *motion);
extern InputSlot g_filteredPlayerInput;
extern uint8_t g_playerLookRunSwapMode;
extern const shen_name kPlayerScheduledScenarioNames[2];
extern uint8_t g_cpctOperandEnabled;
extern int32_t g_cpctInputUpdatePending;
extern int32_t g_cpctRequestedOperandPreviousLock;
extern uint8_t g_cpctScheduledOperandEnabled;
extern int32_t g_cpctScheduledOperandActive;
extern uint32_t g_cpctScheduledOperand;
extern int32_t g_cpctScheduledOperandPreviousLock;
void ryoSetStateFlags(int32_t flags);
void ryoSetScriptState(int32_t state);
void ryoSetScriptControlState(int32_t state);
bool navIsSpecialControlActive();
void ryoSetContextActionsEnabled(int32_t enabled);
void ryoSetCrouchInputEnabled(int32_t enabled);
void CPCT_SetFootPlantingEnabled(Character *character, int32_t enabled);
void cpctSetLastOperand(uint32_t identifier);
void cpctEnableOperand();
void cpctDisableOperand();
int32_t cpctGetOperandEnabled();
int32_t cpctGetScheduledOperandEnabled();
int32_t CPCT_ControlRequestedRuntimeObject(int32_t mode);
int32_t CPCT_ControlScheduledRuntimeObject(int32_t mode, int32_t index);
extern int32_t g_navigationMovementYawOffset;
extern int32_t g_navigationMovementBaseYaw;
float ryoComputeNavAngleDeltaAtYaw(const Vector3 *probe, int32_t yaw, int32_t *difference, float radius);
extern float g_navigationRootMovementLength;
extern int32_t g_navigationPreviousHitKind;
extern int32_t g_navigationProbeResetPending;
extern int32_t g_navigationRootPositionPending;
void ryoCalcCurrentYaw();
void navResetSteeringProbeState(const Vector3 *position, int32_t yaw);
void ClearForcedControlPoint();
NavNamedPoint *navFindNamedPoint(const Vector3 *position);
extern NavNamedPoint g_navigationSelectedNamedPoint;
int32_t navIsCollisionCharacter(Character *character);
int32_t navTestCharacterCollision(SHEN_CONST CollisionQuery *query);
int32_t navTestAuxiliaryCollision(SHEN_CONST CollisionQuery *query);
int32_t navTestCollisionSegment(const Vector3 *start, const Vector3 *end, const uint8_t *mask);
bool CEWP_SegmentBlocked(const Vector3 *start, const Vector3 *end);

extern Vector3 g_navigationSavedPathOrigin;
extern Vector3 g_navigationPathNextTarget;
extern int32_t g_navigationPathTraversalActive;
extern NavNamedPoint *g_navigationPathTraversalPoint;
extern Vector3 g_navigationPathTraversalOrigin;
extern int32_t g_navigationPathTraversalYaw;
extern float g_navigationPathTraversalDistance;
extern NavAnchorPoint g_navigationControlAnchor;
int32_t navGetPreviousHitKind();
float navGetProbeDistance();
bool cpctGetCurrFrmCnt();
float CPCT_GetSpeedScale();
uint32_t navGetControlSignal();
int32_t navGetNavigationHeading();
int32_t navPathSelectionNullsub();
int32_t navGetMovementYawOffset();
int32_t navGetMovementBaseYaw();
extern float g_playerNavigationClearanceRadius;
void navRefreshAuxiliaryCollisionShapes();
void navCollectCycleCollisionShapes(const Vector3 *position, int32_t yaw, float minimumRadius, float clearance, float radius, float distance);
void navCollectCharacterCollisionShapes(const Vector3 *position, int32_t yaw, float minimumRadius, float clearance, float radius, float distance);
void navGetOffsetPoint(const Vector3 *position, int32_t yaw, Vector3 *output, float distance);
bool navIsNavigationControlBlocked();
int32_t navGetCameraStickX();
int32_t navGetCameraStickY();
extern int32_t g_playerFacingOverrideState;
int32_t navGetFacingOverrideState();
int32_t navGetPlayerWorldYaw();
int32_t navResolveCharacterFacingYaw(Character *character, int32_t mode);
extern int32_t g_playerMovementState;
extern int32_t g_ryoCurrentAnimationState;
extern int32_t g_inputStateHoldFrames;
extern uint16_t g_directionChordMask;
extern uint16_t g_directionChordState;
extern uint8_t g_debugAnimationFlag;
extern uint32_t g_cpctLastOperand;
extern AnimBlendEntry g_animBlendTable[7];
extern int32_t g_currentAnimBlendIndex;
extern int32_t g_currentAnimationId;
extern int32_t g_ryoIdleAnimationIterations;
extern int16_t g_ryoIdleTurnInPlaceCounter;
extern int16_t g_ryoIdleResetCounter;
extern int16_t g_playerAnimationActiveFrames;
int32_t ComputeNextRyoStateFromAnim(uint32_t animation);
void UpdatePlayerAnimationState();
extern int32_t g_navigationTurnEnabled;
extern Vector3 g_playerNavigationPosition;
extern int32_t g_currentPlayerYaw;
extern int32_t g_navLookAheadAnchorCached;
extern int32_t g_navStateCurrent;
extern int32_t g_navMetricCurrent;
extern int32_t g_navSteeringClampIndex;
extern float g_navigationSpeedScale;
extern float g_navigationTargetSpeedScale;
extern float g_navigationSpeedBlendStep;
extern int32_t g_navigationMovementGate;
extern int32_t g_turningPhase;
extern uint16_t g_blockedDirectionMask;
extern int32_t g_navigationAnimationState;
extern int32_t g_movementBlockedFrames;
extern int32_t g_currentTurnMode;
extern int32_t g_playerYawAngularSmoothed;
extern int32_t g_playerYawAngularTarget;
extern int32_t g_playerTurnStep;
extern const NavNamedPoint *g_currentControlPoint;
extern NavNamedPoint g_currentControlPointWorld;
extern int32_t g_deltaYaw;
int32_t navGetForcedControlMode();
const NavNamedPoint *navGetForcedControlPoint();
bool motiCheckLocomotionState(const MotionInformationPrefix *motion);
void CPCT_SetStartAnimationSpeed(float speed, float window);
float CPCT_GetStartAnimationSpeed();
extern int32_t g_forcedControlMode;
int32_t ryoUpdateTurnMode(Character *character);
void ResetTurnSmoothing();
void ryoResetTurnMode();
void ryoUpdateTurnModeEx();
void ryoBeginNavigationControl();
bool cpctIsCurrentOperand(uint32_t identifier);
extern Vector3 g_playerPositionHistory[32];
extern int32_t g_playerYawHistory[32];
extern int32_t g_playerHistoryCursor;
bool ShouldRun();
void navRequestSpecialControl(uint32_t request);
uint32_t navGetSpecialControlRequest();
void ryoReleaseControlBlock();
void ryoBlockControl();
void navUpdateRyoNavYaw(Character *character);
void CPCT_Process(PlayerControlWork *control);
void ProcessRequests(int32_t request);
void ProcessRequestedAnimation(MotionInformationPrefix *motion, const PlayerControlWork *control, int32_t index);
void ResetPlayerPositionHistory(Character *character);
int32_t cpctIsTatehizaStateActive();
bool navHasTatehizaState();
int32_t filmGetTaskFlag();
#endif

#endif
