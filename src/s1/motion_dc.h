#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_HPP)
#define SHENMUE_S1_MOTION_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include <stdbool.h>
#include <stdint.h>
extern const SHEN_ARRAY(float, 26, kFixedAtanFractionCoefficients);
SHEN_INLINE constexpr float kFixedAtanTwoPi = 6.2831855f;
extern const SHEN_ARRAY(uint16_t, 8, kDefaultTurnAnimationIds);
extern const SHEN_ARRAY(uint32_t, 7, kTurnAnimationYawOffsets);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/math_dc.h"
#include "common/types_dc.h"
#include "platform/dc/motion_file_dc.h"
#include "s1/motion_constraints_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

extern float g_maxHandRotationBlend;

#define MNR_U_U
struct MotionNodeRuntime {
    int8_t nodeId;
    int8_t templateParentOrMode;
    uint8_t flipFlags;
    int8_t flags;
    int8_t childCount;
    int8_t pairedNode;
    uint8_t kind;
    uint8_t keyframeSlot;
    uint8_t pairedKeyframeSlot;
    uint8_t bindFlags;
    Vector3s bindEuler;
    Vector3 effectorPosition;
    MotnKeyframeChannel *translationKeys;
    MotnKeyframeChannel *rotationKeys;
    const Vector3 *bindPosition;
    const Vector3i *bindEulerSource;
    MotionNodeRuntime *children[3];
    float interpolationAmount;
    float timeScale;
    Matrix4x4 *transform;
};




struct MotionInformationPrefix {
    uint32_t motionFlags;
    uint32_t motionStateFlags;
    uint8_t blendMode;
    uint8_t requestedInterpolationMode;
    uint8_t interpolationMode;
    uint8_t primaryNodeState;
    uint8_t secondaryNodeState;
    uint8_t secondaryBlendCountdown;
    uint8_t secondaryNodeCount;
    uint8_t poseEvaluationStage;
    uint8_t secondaryBlendSeed;
    uint8_t poseEvaluationSucceeded;
    uint8_t updateMode;
    SHEN_BYTE retained13;
    uint16_t pendingAnimationId;
    uint16_t currentAnimationId;
    uint16_t requestedAnimationId;
    uint16_t previousAnimationId;
    uint16_t lookupAnimationId;
    uint16_t queuedBlendAnimationId;
    uint16_t secondaryAnimationId;
    int16_t secondaryNodeId;
    uint16_t secondaryLookupAnimationId;
    uint16_t blendFramesRemaining;
    uint16_t blendFramesTotal;
    uint16_t blendFrameCount;
    uint16_t walkBlendAnimationId;
    uint8_t queuedSecondaryBlendSeed;
    uint8_t queuedSecondaryBlendCountdown;
    uint8_t secondaryBlendFrames;
    uint8_t secondaryBlendFramesPrevious;
    SHEN_BYTE retained32[2];
    float handRotationBlend;
    float frameAccumulator;
    float endFrame;
    float startFrame;
    float secondaryBlendTime;
    float secondaryBlendTimeReference;
    SHEN_BYTE retained4c[4];
    float primaryStartFrame;
    float primaryEndFrame;
    float cameraPresetMetric;
    float previousMotionRate;
    float primaryTimeOffset;
    float primaryFrameCount;
    float playbackRate;
    float previousPlaybackRate;
    float previousStartFrame;
    float previousEndFrame;
    float previousFrameTimer;
    float previousFrameReference;
    float previousRootFrameReference;
    float previousFrameOffset;
    SHEN_BYTE retained88[4];
    float secondaryPlaybackRate;
    float secondaryStartFrame;
    float secondaryEndFrame;
    float secondaryFrameOffset;
    float secondaryFrameTimer;
    float secondaryFrameTimerReference;
    float secondaryFrameCount;
    float smoothedFrameDelta;
    float handRotationBlendAmount;
    float interpolationAmount;
    Matrix4x4 *nodeMatrixPool;
    MotionNodeRuntime *previousNodes;
    MotionNodeRuntime *cachedNodes;
    MotionNodeRuntime *blendTargetNodes;
    MotionNodeRuntime *transitionNodes;
    MotionNodeRuntime *secondaryNodes;
    MotionNodeRuntime *sourceNodes;
    void *activeNodesCookie;
    void *blendTargetNodesCookie;
    void *transitionNodesCookie;
    void *secondaryNodesCookie;
    Matrix4x4 rootTransformCache;
    Vector3 rootReferencePosition;
    Vector3 previousRootReferencePosition;
    Vector3 currentRootPosition;
    Vector3 rootBlendScratch;
    Vector3 rootDisplacement;
    Vector3i rootRotation;
    Vector3i previousRootRotation;
    int32_t extractedYaw;
    Vector3i nextRootRotation;
    Vector3 *localTargets[10];
    Vector3 *worldTargets[10];
    Vector3 cachedTargetPositions[10];
    void (*motionCallback)(MotionInformationPrefix *, void *);
    void *motionCallbackUser;
    void (*footPlantingCallback)(MotionInformationPrefix *);
    void *footPlantingCallbackUser;
    int32_t basePoseTemplateIndex;
    int32_t previousBasePoseTemplateIndex;
    int32_t activeBasePoseAnimationIndex;
    int32_t nextBasePoseAnimationIndex;
    int16_t headLookAngleBase;
    uint16_t headLookTimer;
    int16_t lookAtMode;
    int16_t lookAtState;
    uint16_t headLookAngleCommand;
    int16_t headLookAnglePrevious;
    int16_t headLookBlendTimer;
    int16_t previousRootLookYaw;
    Vector3 basePoseAnklePosition[2];
    Vector3 rootOffsetPosition;
    Vector3 previousRootOffsetPosition;
    int32_t soundCommand;
    int32_t trackedNodeIndex;
    MotionNodeConstraintWorkspace *nodeConstraints;
    int32_t rightHandTwistYaw;
    int32_t leftHandTwistYaw;
    uint32_t externalTransformFlags;
    uint32_t externalTransformReserved;
    void *nodeOffsetPairCursor;
    int32_t pendingTurnPitch;
    int32_t pendingTurnYaw;
    int32_t turnEulerParameters[10];
    uint16_t queuedSecondaryAnimationId;
    int16_t queuedSecondaryNodeId;
    float queuedSecondaryStartFrame;
    float queuedSecondaryEndFrame;
    uint32_t queuedSecondaryFlags;
    uint8_t queuedSecondaryBlendFrames;
    SHEN_BYTE retained30d[3];
    uint32_t headLookModeOverride;
    int32_t remainingTargetMotionCycles;
    int16_t savedHeadLookAngles[3];
    int16_t headLookScratch[10];
    int16_t headLookFinalAngle;
    uint16_t contactFlags;
    SHEN_BYTE retained336[2];
    void *clothModelWork;
    int32_t previousFootContactTargetIndex[2];
    Vector3 footTargetCurrent[2];
    Vector3 footTargetDamping[2];
    Vector3 cachedAnklePosition[2];
    float contactTargetRadiusBias;
    uint16_t deferredAnimationId;
    SHEN_BYTE retained392[2];
    Vector3 targetPositions[8];
};
extern MotionInformationPrefix *g_pMotion;


SHEN_INLINE constexpr float kMotionTargetDistanceTolerance = 0.099999994f;
void Script_wmptUtils(ScenarioContext *context, void *rawParams);







struct MotionManagerChannel {
    int32_t mode;
    int32_t value;
};

#define MMW_U
struct MotionManagerWork {
    uint32_t flags;
    MotionManagerChannel channels[2];
    MotionInformationPrefix motion;
    SHEN_BYTE retained408[0x20];
};








































void MOTI_NormalizeHeadLookCommand(MotionInformationPrefix *motion);
void MOTI_ResetHeadLookTransition(MotionInformationPrefix *motion);
void MOTI_SetHeadLookMode(MotionInformationPrefix *motion, int32_t mode);
void MOTI_UpdateRootDisplacement(MotionInformationPrefix *motion);
void MOTI_ApplyPositionOffset(MotionInformationPrefix *motion, float x, float y, float z);

float F16ToF32(int16_t value);

uint16_t Shenmue_ArcTanFixed(float value);
int32_t Shenmue_Atan2Fixed(float first, float direction) ;
uint16_t Shenmue_Atan2DirectFixed(float first, float direction) ;
int32_t MOTI_IsAnimationComplete(MotionInformationPrefix *motion);
uint32_t MOTI_GetSecondaryAnimationEndFlag(MotionInformationPrefix *motion);
void MOTI_InitializeIdleLook(MotionInformationPrefix *motion);
void MOTI_SetPendingAnimation(MotionInformationPrefix *motion, uint16_t animationId);
int32_t MOTN_TryPlaySecondaryMotion(MotionInformationPrefix *motion, uint16_t animationId, int16_t nodeId, float startFrame, int32_t flags);
void MOTN_RequestSecondaryMotionStop(MotionInformationPrefix *motion);
void MOTI_SetPlaybackRate(MotionInformationPrefix *motion, float playbackRate);
void MOTI_SetFlags(MotionInformationPrefix *motion, uint32_t flags);
void MOTI_ClearFlags(MotionInformationPrefix *motion, uint32_t flags);
void MOTI_SetRootRotation(MotionInformationPrefix *motion, const Vector3i *rotation);
void MOTI_SetInterpolationAmount(MotionInformationPrefix *motion, float amount);
void MOTI_TransferPrimaryNodes(MotionInformationPrefix *source, MotionInformationPrefix *destination);
void MOTI_ClearSecondaryNodes(MotionInformationPrefix *motion);
void AllocateMotionNodes(MotionNodeRuntime **nodes, void **cookie, Matrix4x4 **matrices);
void MOTN_FreeNodesAndMatrixPool(MotionNodeRuntime **nodes, void **cookie, Matrix4x4 **matrices);
extern uint32_t g_motionNodeAllocationBytes;
float MOTI_GetInterpolationAmount(MotionInformationPrefix *motion);
void MOTI_GetCurrentRootPosition(MotionInformationPrefix *motion, Vector3 *position);
void MOTI_GetRootDisplacement(MotionInformationPrefix *motion, Vector3 *displacement);
void motCalcDeltaXZFromAnimTime(MotionInformationPrefix *motion, float frame, Vector3 *position);
void MOTN_ReadVfRootPosition(MotionInformationPrefix *motion, float frame, Vector3 *position);
int32_t MOTI_GetExtractedYaw(MotionInformationPrefix *motion);
float MOTI_GetCameraPresetMetric(MotionInformationPrefix *motion);
void MOTI_SetCameraPresetMetric(MotionInformationPrefix *motion, float value);
int32_t MOTM_GetChannelState(Character *character, int32_t index, int32_t *value);
int32_t MOTI_GetAnimationProperties(MotionInformationPrefix *motion, uint8_t *properties);
int32_t MOTN_GetSignedCurrentAnimationId(MotionInformationPrefix *motion);
const SHEN_BYTE *MOTN_GetMarkerData(uint16_t animationId);
const SHEN_BYTE *MOTN_FindAnimationExtraRecord(uint16_t animationId, int32_t tag);
const char *MOTN_GetAnimationName(uint16_t animationId);
int32_t MOTN_GetAnimationProperties(uint16_t animationId, uint8_t *properties);
uint16_t MOTI_GetCurrentAnimationId(MotionInformationPrefix *motion);
MotionNodeRuntime *MOTN_FindNode(int32_t nodeId, MotionNodeRuntime *nodes);
const Matrix4x4 *MOTN_GetNodeTransform(int32_t nodeId, MotionNodeRuntime *nodes);
int32_t MOTN_GetNodePosition(int32_t nodeId, MotionNodeRuntime *nodes, Vector3 *position);
int32_t MOTN_GetNodeCachedPosition(int32_t nodeId, MotionNodeRuntime *nodes, Vector3 *position);
int32_t MOTN_SetNodeCachedPosition(int32_t nodeId, MotionNodeRuntime *nodes, const Vector3 *position);
int32_t MOTI_GetNodeYaw(int32_t nodeId, MotionInformationPrefix *motion);
SHEN_CONST struct MotnAnimationHeader *MOTN_GetDataForAnimId(uint16_t animationId);
int32_t MOTN_GetFrameCountFromAnimId(uint16_t animationId);
int32_t motnGetRootMotionEndMarker(uint16_t animationId);
#define COMPONENT_XMPT ((shen_name)(SHEN_NAME4('X', 'M', 'P', 'T')))
#define COMPONENT_ZMPT ((shen_name)(SHEN_NAME4('Z', 'M', 'P', 'T')))
extern const uint32_t kMoveRequestAnimations[23];

struct CharacterMoveRequestWork {
    Vector3 targetPosition;
    int32_t state;
    int32_t targetYaw;
    uint32_t animationFlags;
    const uint32_t *motionTable;
    float residualX;
    float residualZ;
};
struct MotionSequenceWork {
    Vector3 targetPosition;
    int32_t state;
    int32_t targetYaw;
    uint32_t animationFlags;
    uint32_t direction;
    SHEN_BYTE retained1c[4];
    int32_t yawDelta;
};







extern uint32_t g_cubicSequenceDirection;
extern int16_t g_cubicSequenceYaw;
void ManageStateEndAnimations(Character *character, int32_t *state, Vector3 *target, int32_t targetYaw, uint32_t animationFlags, const uint32_t *motionTable,
    float *residualX, float *residualZ);

void SetupAnimationSequence(
    Character *character, int32_t *state, Vector3 *target, int32_t targetYaw, uint32_t animationFlags, uint32_t *direction, int32_t *yawDelta);
void charaSubmitMoveRequest(Character *character, const Vector3 *target, int32_t targetYaw, uint32_t animationFlags, const uint32_t *motionTable);
bool charaHasMoveRequest(Character *character);
void charaSetupMotionSequence(Character *character, const Vector3 *target, int32_t targetYaw, uint32_t animationFlags);
bool charaHasMotionSequence(Character *character);
void ApplyMoveRequestRootPosition(Character *character, MotionInformationPrefix *motion);
int16_t SelectMoveRequestTurnAnimation(int16_t yaw, const uint32_t *table, uint32_t *selection);
void SelectMoveRequestStartAnimation(int16_t yaw, const uint32_t *table, uint32_t *selection);
int32_t PlanMoveRequestStep(
    MotionInformationPrefix *motion, int16_t yaw, const uint32_t *table, uint32_t *selection, float *blend, Vector3 *residual, float distance);
void ScaleMoveRequestStep(MotionInformationPrefix *motion, Vector3 *step, uint32_t animation);
void ApplyMoveRequestStep(Character *character, const Vector3 *step);
void ManageMotionAnimations(Character *character);
float PickTurnAnimation(Character *character, int32_t yaw, const uint16_t *motionData, uint32_t flags);
int32_t AssignFacingMotion(Character *character, int32_t yaw, float turnRate, uint32_t flags, const uint16_t *motionData);
int32_t CHAR_SCNFApplyFacingTowardPoint(ScenarioContext *context, void *params);
int32_t CHAR_SCNFAssignStand(ScenarioContext *context, void *params);
int32_t CHAR_SCNFApplyFacing(ScenarioContext *context, void *params);

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
extern float g_maxHandRotationBlend;
void MOTN_ReadVfRootPosition(MotionInformationWork *motion, float frame, Vector3 *position);
void motCalcDeltaXZFromAnimTime(MotionInformationWork *motion, float frame, Vector3 *position);
const SHEN_BYTE *MOTN_FindFrameMarker(uint16_t animation, float first, float last, int32_t occurrence);
#if defined(SHENMUE_S1_SHC)
int32_t MOTN_HasMirrorRecord(uint16_t animationId);
#endif
void MOTI_ApplyPositionOffset(MotionInformationWork *motion, float x, float y, float z);
uint16_t Shenmue_ArcTanFixed(float value);
uint16_t Shenmue_Atan2DirectFixed(float first, float direction);
#if defined(SHENMUE_S1_SHC)
int32_t Shenmue_Atan2NegatedFixed(float first, float direction);
#else
uint16_t Shenmue_Atan2NegatedFixed(float first, float direction);
#endif
int32_t Shenmue_Atan2Fixed(float first, float direction);

#endif

#endif
