#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CONV_HPP)
#define SHENMUE_S1_TASK_CONV_HPP

#include "shenmue_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "common/math_dc.h"
#include <stdbool.h>
#include <stdint.h>
void convSetComputeBetweenTwoEntities(int32_t enabled);
struct ScntConversationCue {
    uint8_t size;
    uint8_t kind;
    uint8_t variant;
    uint8_t flags;
    float durationSeconds;
    Character *actor0;
    Character *actor1;
};

struct ConversationCameraSlotFilterEntry {
    uint8_t reserved;
    uint8_t domain;
    uint8_t index;
    uint8_t count;
};

SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 16, kConvCamSlotFilterShortTransition) = {SHEN_ARRAY_BEGIN{0, 0, 4, 16}, {0, 0, 9, 16},
    {0, 0, 11, 16}, {0, 1, 5, 16}, {0, 1, 8, 16}, {0, 1, 11, 16}, {0, 1, 15, 16}, {0, 1, 16, 16}, {0, 1, 18, 16}, {0, 1, 19, 16}, {0, 1, 20, 16},
    {0, 1, 21, 16}, {0, 1, 22, 16}, {0, 1, 23, 16}, {0, 1, 24, 16}, {0, 1, 25, 16} SHEN_ARRAY_END};
extern const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 13, kConvCamSlotFilterNoMapRuntimeFlag);
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 6, kConvCamSlotFilterUnused2) = {
    SHEN_ARRAY_BEGIN{0, 1, 15, 6}, {0, 1, 16, 6}, {0, 1, 25, 6}, {0, 1, 29, 6}, {0, 1, 30, 6}, {0, 1, 31, 6} SHEN_ARRAY_END};
extern const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 17, kConvCamSlotFilterTwoEntityConversation);
extern const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 5, kConvCamSlotFilterShortOrMultiParticipantConversation);
extern const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 14, kConvCamSlotFilterAnchorAMac2Class0);
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 8, kConvCamSlotFilterMac2Class1) = {
    SHEN_ARRAY_BEGIN{0, 1, 0, 8}, {0, 1, 2, 8}, {0, 1, 12, 8}, {0, 1, 17, 8}, {0, 1, 18, 8}, {0, 1, 19, 8}, {0, 1, 20, 8}, {0, 1, 23, 8} SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 4, kConvCamSlotFilterMac2Class2) = {
    SHEN_ARRAY_BEGIN{0, 1, 0, 4}, {0, 1, 17, 4}, {0, 1, 20, 4}, {0, 1, 23, 4} SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 4, kConvCamSlotFilterMac2Class3) = {
    SHEN_ARRAY_BEGIN{0, 1, 2, 4}, {0, 1, 12, 4}, {0, 1, 18, 4}, {0, 1, 19, 4} SHEN_ARRAY_END};
extern const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 32, kConvCamSlotFilterAnchorAMac2Class4);
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 29, kConvCamSlotFilterMac2Class5) = {SHEN_ARRAY_BEGIN{0, 1, 0, 29}, {0, 1, 1, 29},
    {0, 1, 2, 29}, {0, 1, 3, 29}, {0, 1, 4, 29}, {0, 1, 5, 29}, {0, 1, 6, 29}, {0, 1, 7, 29}, {0, 1, 8, 29}, {0, 1, 12, 29}, {0, 1, 13, 29}, {0, 1, 14, 29},
    {0, 1, 15, 29}, {0, 1, 16, 29}, {0, 1, 17, 29}, {0, 1, 18, 29}, {0, 1, 19, 29}, {0, 1, 20, 29}, {0, 1, 21, 29}, {0, 1, 22, 29}, {0, 1, 23, 29},
    {0, 1, 24, 29}, {0, 1, 25, 29}, {0, 1, 26, 29}, {0, 1, 27, 29}, {0, 1, 28, 29}, {0, 1, 29, 29}, {0, 1, 30, 29}, {0, 1, 31, 29} SHEN_ARRAY_END};
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 8, kConvCamSlotFilterCurrentCycleOwner) = {
    SHEN_ARRAY_BEGIN{0, 1, 3, 8}, {0, 1, 4, 8}, {0, 1, 6, 8}, {0, 1, 7, 8}, {0, 1, 9, 8}, {0, 1, 10, 8}, {0, 1, 11, 8}, {0, 1, 15, 8} SHEN_ARRAY_END};
extern const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 40, kConvCamSlotFilterDoorInteractionCue);
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 6, kConvCamSlotFilterCycleOwnerUnflagged) = {
    SHEN_ARRAY_BEGIN{0, 0, 9, 6}, {0, 0, 10, 6}, {0, 0, 11, 6}, {0, 0, 12, 6}, {0, 0, 13, 6}, {0, 0, 14, 6} SHEN_ARRAY_END};
extern const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 5, kConvCamSlotFilterDefaultCyclePolicy);
SHEN_INLINE constexpr SHEN_ARRAY(ConversationCameraSlotFilterEntry, 10, kConvCamSlotFilterUnused15) = {SHEN_ARRAY_BEGIN{0, 0, 0, 10}, {0, 0, 1, 10},
    {0, 0, 2, 10}, {0, 0, 3, 10}, {0, 0, 9, 10}, {0, 0, 10, 10}, {0, 0, 11, 10}, {0, 0, 12, 10}, {0, 0, 13, 10}, {0, 0, 14, 10} SHEN_ARRAY_END};
extern const SHEN_ARRAY(ConversationCameraSlotFilterEntry, 12, kConvCamSlotFilterCurrentStaticDoorActor);

SHEN_INLINE SHEN_CONSTEXPR SHEN_ARRAY(const ConversationCameraSlotFilterEntry *, 17, kConvCamSlotFilterTableById) = {(&kConvCamSlotFilterShortTransition[0]),
    (&kConvCamSlotFilterNoMapRuntimeFlag[0]), (&kConvCamSlotFilterUnused2[0]), (&kConvCamSlotFilterTwoEntityConversation[0]),
    (&kConvCamSlotFilterShortOrMultiParticipantConversation[0]), (&kConvCamSlotFilterAnchorAMac2Class0[0]), (&kConvCamSlotFilterMac2Class1[0]),
    (&kConvCamSlotFilterMac2Class2[0]), (&kConvCamSlotFilterMac2Class3[0]), (&kConvCamSlotFilterAnchorAMac2Class4[0]), (&kConvCamSlotFilterMac2Class5[0]),
    (&kConvCamSlotFilterCurrentCycleOwner[0]), (&kConvCamSlotFilterDoorInteractionCue[0]), (&kConvCamSlotFilterCycleOwnerUnflagged[0]),
    (&kConvCamSlotFilterDefaultCyclePolicy[0]), (&kConvCamSlotFilterUnused15[0]), (&kConvCamSlotFilterCurrentStaticDoorActor[0])};

enum ConversationCameraDomain SHEN_ENUM_BASE(uint8_t) {
    kConvDomainSameAxis = 0,
    kConvDomainCrossAxis = 1,
    kConvDomainCrossAxisSpan = 2,
    kConvDomainDirect0 = 3,
    kConvDomainDirect1 = 4
};

enum ConversationPathSpanType SHEN_ENUM_BASE(uint8_t) {
    kConvSpanNone = 0,
    kConvSpan00To25 = 1,
    kConvSpan25To50 = 2,
    kConvSpan50To75 = 3,
    kConvSpan75To100 = 4,
    kConvSpan00To75 = 5,
    kConvSpan25To100 = 6,
    kConvSpan00To50 = 7,
    kConvSpan25To75 = 8,
    kConvSpan50To100 = 9,
    kConvSpan00To100 = 10
};

struct ConversationCameraSlotTable {
    SHEN_ARRAY(uint8_t, 24, domains);
    SHEN_ARRAY(uint8_t, 24, slots);
};

enum { kMotnRoot = 0 };
enum { kMotnHeadBase = 4 };
enum { kMotnRightShoulder = 25 };
enum { kMotnLeftHandEnd = 28 };
SHEN_INLINE constexpr float kConvEpsilon = 1.1920929e-07f;
extern const SHEN_ARRAY(float, 11, kConversationSpanScale);
extern const SHEN_ARRAY(float, 11, kConversationSpanOffset);
struct ConversationAuthorPoint {
    float distance;
    int32_t angle;
    float height;
};

struct ConversationAuthorShot {
    int32_t flippedSign;
    int32_t fovStart;
    int32_t fovEnd;
    ConversationAuthorPoint eye;
    ConversationAuthorPoint target;
    ConversationAuthorPoint eyeEnd;
    ConversationAuthorPoint targetEnd;
};

struct ConversationAuthorSetup {
    ConversationAuthorShot closeRange;
    ConversationAuthorShot farRange;
};

struct ConversationSameAxisShot {
    int32_t flippedSign;
    Vector3 eye;
    Vector3 target;
    Vector3 eyeEnd;
    Vector3 targetEnd;
};

#define CONV_SHOT_FLOAT(value, bits, exact) exact

extern const SHEN_ARRAY(ConversationAuthorSetup, 32, kConversationAuthorSetups);

extern const SHEN_ARRAY(ConversationSameAxisShot, 16, kConversationSameAxisShots);

#undef CONV_SHOT_FLOAT

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include <stdbool.h>
#include <stdint.h>
#include "common/math_dc.h"
#include "common/types_dc.h"

struct ConversationVectorSmoothingState {
    int32_t initialized;
    float deadZone;
    float stopDistanceRatio;
    float speedLimitRatio;
    float forwardAcceleration;
    float reverseAcceleration;
    float damping;
    Vector3 position;
    Vector3 velocity;
};

#define CONVERSATION_CAMERA_REGION ((shen_name)(SHEN_NAME4('C', 'A', 'M', '2')))
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#endif

struct ConversationParticipantRestoreState {
    uint32_t hadMotmFlag2;
    uint32_t savedPoseEvalStage;
    uint32_t hadCpamBit0;
    uint32_t characterId;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/conversation_cue_dc.h"

struct ConversationCameraState {
    Character *cachedRyo;
    const void *markers;
    const ScenConversationCue *conversationCues[24];
    int8_t conversationCueCount;
    int8_t participantCount;
    uint8_t hasVisibilityCue;
    int8_t activeCueIndex;
    int8_t anchorLayout;
    uint8_t savedCharacterFlag;
    uint8_t conversationCameraOverrideActive;
    uint8_t dynamicTargetActive;
    float mirrorSign;
    Character *participantEntities[5];
    int8_t cueCameraKinds[24];
    uint8_t cueTransitionFlags[24];
    uint8_t cameraPositionLocked;
    uint8_t mirrorSignForced;
    uint16_t selectedCameraSlot;
    uint8_t eyeSmoothingInitialized;
    uint8_t targetSmoothingInitialized;
    SHEN_BYTE retainedbe[2];
    ConversationParticipantRestoreState participantRestore[5];
    int32_t restoreCameraState;
    uint16_t recentCameraCandidates[24];
    uint8_t wasFreeLook;
    uint8_t cueSpeakerIsPlayer;
    SHEN_BYTE retained146[2];
    float totalCueFrames;
    SHEN_BYTE retained14c[4];
    uint8_t savedCameraMirror;
    SHEN_BYTE retained151[7];
};

extern ConversationCameraState g_Conv;
extern ScenConversationCue g_tmpConversationCue;
void convInitStates(int32_t state, Character *participantA, Character *participantB, float mirrorSign, float durationFrames30Hz);
extern uint8_t g_conversationCameraForced;
extern const uint8_t kConversationCueTransitionKinds[36];

struct ConversationOffsetShot {
    uint32_t retained0;
    uint32_t flags;
    float minimumFrames;
    Vector3 eye;
    Vector3 target;
    Vector3 eyeEnd;
    Vector3 targetEnd;
};

struct ConversationAuthorPoint {
    float distance;
    int32_t angle;
    float height;
};

struct ConversationAuthorShot {
    uint32_t retained0;
    uint32_t flags;
    float minimumFrames;
    int32_t fovStart;
    int32_t fovEnd;
    ConversationAuthorPoint eye;
    ConversationAuthorPoint target;
    ConversationAuthorPoint eyeEnd;
    ConversationAuthorPoint targetEnd;
};

extern const ConversationOffsetShot kConversationOffsetShots[9];
extern const ConversationAuthorShot kConversationAuthorShots[46];
void CONV_TransformCartesianPoint(const Vector3 *offset, Vector3 *output, Character *first, Character *second, float mirrorSign, int32_t slot);
void CONV_TransformPolarPoint(const ConversationAuthorPoint *point, Vector3 *output, Character *first, Character *second, float mirrorSign, int32_t slot);
void CONV_RotatePolarPoint(const Vector3 *first, const Vector3 *second, int32_t angle, Vector3 *output, float distance);
float CONV_GetCharacterDistance(Character *first, Character *second);
void CONV_ComputeCartesianShot(uint32_t slot, Vector3 *eye, Vector3 *target, Character *first, Character *second, float mirrorSign, float alpha);
void CONV_ComputePolarShot(uint32_t slot, Vector3 *eye, Vector3 *target, Character *first, Character *second, float mirrorSign, float alpha);
void CONV_ComputeCameraShot(
    uint32_t slot, Vector3 *eye, Vector3 *target, Character *first, Character *second, float mirrorSign, float elapsedFrames, float durationFrames);
int32_t CONV_TestCameraSlotCollision(int32_t cueIndex, uint32_t slot);
int32_t CONV_SelectCameraSlot(int32_t kind);
void HandleDynamicInteractionState();
const ScenConversationCue *CONV_GetCue(int32_t cueIndex);
int32_t CONV_IsCameraEnabled();
float shenGetElapsedCueFrames30Hz();
void CONV_ComputeActiveCueShot(uint32_t slot, int32_t kind, Vector3 *eye, Vector3 *target, float mirrorSign, float elapsedFrames, float durationFrames);
extern uint32_t g_conversationCameraSequenceCount;
extern Vector3 g_conversationRequestedTarget;
extern Vector3 g_conversationDynamicEye;
extern Vector3 g_conversationDynamicTarget;
extern int32_t g_conversationDynamicViewYaw;
extern int32_t g_conversationDynamicTargetYaw;
extern int32_t g_conversationDynamicTargetReady;
extern uint8_t g_conversationDynamicYawBlendEnabled;
extern int32_t g_conversationDynamicBlendFrames;
extern float g_conversationDynamicBlend;
float CONV_GetParticipantSide(const Vector3 *point);
int32_t CONV_IsDynamicEyeClear(const Vector3 *eye, const Vector3 *target);
int32_t CONV_SelectForwardDynamicShot(Vector3 *eye, Vector3 *target, Character *first, Character *second);
int32_t CONV_SelectReverseDynamicShot(Vector3 *eye, Vector3 *target, Character *first, Character *second);
void CONV_UpdateDynamicTarget();
void CONV_UpdateCameraTimeline(int32_t force);
void CONV_ConfigureCueKinds();
int32_t CONV_SelectAnchorLayout(int32_t mode);

void CONV_RestoreParticipants();
void CONV_BeginCameraWork(const void *markers);
void CONV_GetCameraParameter(int32_t *parameter, int32_t mode);
int32_t CONV_GetCueKind(int32_t cueIndex);
void CONV_GetRawCueParticipants(int32_t cueIndex, Character **speaker, Character **listener);
void CONV_GetCueParticipants(int32_t cueIndex, Character **speaker, Character **listener);
void CONV_GetCuePositions(int32_t cueIndex, Vector3 *speakerPosition, Vector3 *listenerPosition);
int32_t CONV_GetCameraRegion();
int32_t CONV_IsCameraSlotAllowedByRegion(int32_t slot);
float CONV_GetMirrorSign(const Vector3 *eye);
void CONV_CollectParticipants(Character *const *participants, int32_t count);
void CONV_ParseMarkers();
int32_t CONV_RestoreCharacterSimulation();

enum { kConversationCameraWorkSize = 0x158 };
extern int32_t g_conversationCameraEnabled;
extern int32_t g_conversationCameraFollowOverride;
extern int32_t g_conversationCameraControlState;
extern int32_t g_conversationCameraCueState;
extern ConversationVectorSmoothingState g_conversationEyeSmoothing;
extern ConversationVectorSmoothingState g_conversationTargetSmoothing;
void CONV_ResetVectorSmoothing(ConversationVectorSmoothingState *state);
void CONV_ResetCameraWork();
extern uint32_t g_conversationCueStartTicks;
extern uint32_t g_conversationStartTicks;
extern uint32_t g_conversationPausedCueTicks;
extern uint32_t g_conversationPausedTicks;
extern int32_t g_conversationCameraMode;
void convCamInit();
void CONV_SetPaused(int32_t paused);
void CONV_SetCameraEnabled(int32_t mode);
void convUpdateCameraPos(int32_t mode);
void CONV_ConfigureCamera(int32_t first, int32_t second, int32_t third, int32_t fourth);
void CONV_SetCameraParameter(int32_t parameter, int32_t mode);
void convStartConversationCamera(const void *markers);
void convEndConversationCamera();
void CONV_SetCameraTarget(int32_t mode, const Vector3 *point);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
enum { kConversationParticipantCapacity = 5 };
enum { kConvPrimaryCandidateCount = 16 };
enum { kConvCandidateCount = 48 };
#define CONVERSATION_PLAYER ((shen_name)(SHEN_NAME4('A', 'K', 'I', 'R')))

struct ConversationCameraState {
    Character *cachedRyo;
    Character *selectedOtherParticipant;
    Character *cueParticipant0;
    Character *cueParticipant1;
    Character *anchorEntityB;
    Character *anchorEntityA;
    uint32_t ryoCharaId;
    uint32_t selectedOtherCharaId;
    uint32_t anchorCharaIdB;
    uint32_t anchorCharaIdA;
    uint8_t initialCueAnchorOverride;
    uint8_t cueStartCount;
    int16_t activeCueDurationFrames30Hz;
    int16_t activeCueBlendFrame;
    int16_t totalConversationDurationFrames30Hz;
    int16_t transitionStepCounter;
    SHEN_BYTE retained32[2];
    float elapsedCueFrames30Hz;
    float activeCuePathAlpha;
    int8_t mirrorSign;
    uint8_t mirrorSecondaryEnabled;
    int8_t sideFlipSign;
    SHEN_BYTE retained3f;
    int16_t anchorBSmoothingProgressFrames;
    int16_t anchorBSmoothingStartFrame;
    uint8_t anchorBSmoothingActive;
    SHEN_BYTE retained45;
    int16_t anchorASmoothingProgressFrames;
    int16_t anchorASmoothingStartFrame;
    uint8_t anchorASmoothingActive;
    uint8_t autoFovWideningActive;
    uint32_t autoFovWidenAngle16;
    int32_t conversationFovAngle16;
    Vector3 smoothedAnchorB;
    Vector3 smoothedAnchorA;
    SHEN_BYTE retained6c[0x18];
    Vector3 previousAnchorB;
    Vector3 previousAnchorA;
    Vector3 anchorBCorrectionRef;
    Vector3 anchorACorrectionRef;
    uint8_t anchorCorrectionHoldFlags;
    SHEN_BYTE retainedb5[3];
    float anchorCorrectionMagnitude;
    float anchorCorrectionScale;
    float cameraClearanceScale;
    float anchorDistanceXZ;
    float anchorHeightDelta;
    uint32_t targetCollisionLockActive;
    Vector3 targetCollisionLockPos;
    ConversationCameraSlotTable cueCameraSlotTable;
    uint8_t primarySlotCursor;
    uint8_t secondarySlotCursor;
    uint8_t specialSlotCursor;
    uint8_t cameraShotCounter;
    uint8_t nonPrimaryCameraDomainStreak;
    SHEN_BYTE retained111[3];
    uint8_t invertedCueSetup;
    uint8_t initialSideSelectionFlag;
    uint8_t inversionBaseCueIndex;
    SHEN_ARRAY(uint8_t, 24, cueDoorInteractionFlags);
    uint8_t doorInteractionTransitionArmed;
    int16_t doorInteractionReadyFrameCount;
    int16_t conversationFrameCounter;
    int16_t conversationDeltaFrameCounter;
    SHEN_BYTE retained136[2];
    float transitionEaseYaw;
    Vector3 interactionCueLocation;
    Vector3 transitionStartEye;
    Vector3 transitionStartTarget;
    int32_t transitionStartFovAngle16;
    Vector3 initialRyoWorldPos;
    int32_t initialRyoYaw;
    uint8_t compactedLeadCueBiasPending;
    uint8_t singleParticipantFallbackActive;
    SHEN_BYTE retained176[2];
    int32_t scriptedCameraSlotOverride;
    int8_t cueEndReached;
    uint8_t dynamicInteractionCameraActive;
    SHEN_BYTE retained17e[2];
    ScntConversationCue *conversationCueLoadPtr;
    ScntConversationCue *conversationCues[24];
    int8_t conversationCueCount;
    int8_t participantCount;
    int8_t activeCueIndex;
    int8_t timelineCueIndex;
    uint8_t preserveInitialParticipantOrder;
    int8_t conversationActive;
    uint8_t suppressCameraApply;
    SHEN_BYTE retained1eb;
    Character *participantEntities[kConversationParticipantCapacity];
    ConversationParticipantRestoreState participantRestore[kConversationParticipantCapacity];
};

struct ConversationCameraCandidate {
    uint8_t enabled;
    uint8_t domain;
    uint8_t index;
    uint8_t reserved;
};

struct ConversationCameraPathSpan {
    uint8_t domain;
    uint8_t slot;
    uint8_t type;
};

struct ConversationCameraAnchorPair {
    uint32_t anchorB;
    uint32_t anchorA;
};

extern ScntConversationCue g_tmpConversationCue;
extern int32_t g_conversationCueParticipantSign;
extern ConversationCameraState g_Conv;
extern ConversationCameraCandidate g_recentConvCamSelections[4];
extern ConversationCameraCandidate g_convCamCandidates[kConvCandidateCount];
extern ConversationCameraPathSpan g_secondarySlotPathSpanEntries[32];
extern ConversationCameraAnchorPair g_convActiveConversation[3];
extern int8_t g_recentConvCamSelectionWriteCursor;
extern int8_t g_recentConvCamSelectionReadCursor;
extern int8_t g_recentConvCamAnchorPairWriteCursor;
extern int8_t g_recentConvCamAnchorPairReadCursor;
extern int8_t g_conversationCameraEnabled;
extern uint8_t g_conversationCameraForced;
int32_t CONV_IsConversationActive();
extern uint32_t g_conversationCueStartTicks;
extern uint32_t g_conversationStartTicks;
extern uint32_t g_conversationPausedCueTicks;
extern uint32_t g_conversationPausedTicks;
void CONV_SetPaused(int32_t paused);
void convCamInit();
void CONV_ResetCameraWork();
int32_t CONV_IsCameraEnabled();
void CONV_SetCameraEnabled(int32_t mode);
void convEndConversationCamera();
int32_t CONV_RestoreCharacterSimulation();
void convInitStates(int32_t state, Character *participantA, Character *participantB, float mirrorSign, float durationFrames30Hz);
void convSetCueParticipantSign(int32_t sign);
int8_t convGetCueEndReached();
void CONV_RestoreParticipants();
void CONV_UpdateCameraTimeline();
void CONV_ReservedCameraNoOp0();
void CONV_ReservedCameraNoOp1();
void CONV_ReservedCameraNoOp2();
int8_t CONV_GetCameraControlState();
int32_t convGetCueParticipantSign();
int8_t CONV_UpdateDoorInteractionReady();

void convUpdateCameraPos();
void convStartConversationCamera(const void *markers);
void CONV_BeginCameraWork(const void *markers);
void CONV_SetCameraTarget(int32_t mode, const Vector3 *point);
void convUpdateCharaSeqVisibility();
#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1

struct ConversationCyclePolicy {
    uint8_t policy;
    uint32_t characterId;
};

extern const SHEN_ARRAY(ConversationCyclePolicy, 289, kConvCamCycleFilterPolicyByCharaId);

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
void HandleDynamicInteractionState();
void ResetConvCamCandidateAndPathSpanTables();
void RecordConvCamSelectionHistory();
void BuildEnabledConvCamCandidateList();
void shenCalcTargetForEntityAB_Neck();
float ConversationHalfCosineEase(float ratio);
float ComputeConversationCameraSlotSpanAlpha(int16_t duration);
float FlushConversationEpsilon(float value);
float BlendConversationValue(float from, float to, float alpha);
Vector3 ConversationBonePosition(Character *character, int32_t nodeId);
void TransformPointByInverseYawFrame(SHEN_CREF(Vector3) origin, int32_t yaw, SHEN_CREF(Vector3) input, Vector3 *output);
uint16_t ConversationPairYaw(SHEN_CREF(Vector3) pointA, SHEN_CREF(Vector3) pointB);
void ApplyEntityTransformWithInverse(Character *character, const Vector3 *input, Vector3 *output);
void Vector3_ApplyTransRotY(const Vector3 *pointA, const Vector3 *pointB, const Vector3 *localPoint, Vector3 *output);
void MatrixStack_WorldToYawFrame(const Vector3 *pointA, const Vector3 *pointB, const Vector3 *input, Vector3 *output);
void Vector3_CalculatePartialVectorSubtraction(Vector3 *output, const Vector3 *from, const Vector3 *to, float alpha);
int32_t Vector3_AngleBetween(const Vector3 *a, const Vector3 *b);
int8_t CheckPositionDifference();
bool CheckAngleDifference();
float ConversationSmoothingEase(int16_t progress, int32_t span);
void convUpdateAnchorSmoothing();
void ComputeCorrectedPointPosition(
    const Vector3 *anchorA, const Vector3 *anchorB, const Vector3 *pointA, const Vector3 *pointB, const Vector3 *input, Vector3 *output, float scale);
void convBuildCamera(Vector3 *eye, Vector3 *target, uint8_t domain, uint8_t slot, float pathAlpha);
void convUpdateCamera(Vector3 *eye, Vector3 *target, int32_t fieldOfView);
void UpdateConversationAutoFov(Vector3 *eye, Vector3 *target);
void TransformForEntity(Character *character, const Vector3 *input, Vector3 *output);
int8_t isVerticalDifferenceLessThanHalf();
int8_t CONV_FindCyclePolicy(uint32_t characterId);
void SelectConversationCameraSlot();
int32_t BlendConversationAngle(int32_t from, int32_t to, float alpha);
void ComputeConversationAuthorPair(SHEN_CREF(ConversationAuthorPoint) closeEye, SHEN_CREF(ConversationAuthorPoint) farEye,
    SHEN_CREF(ConversationAuthorPoint) closeTarget, SHEN_CREF(ConversationAuthorPoint) farTarget, float distance, float heightDelta,
    ConversationAuthorPoint *eye, ConversationAuthorPoint *target);
void ComputeConversationAuthorPoints(ConversationAuthorPoint *eye, ConversationAuthorPoint *target, float distance, float heightDelta, uint8_t setup);
void ComputeConversationAuthorCoords(ConversationAuthorPoint *eye, ConversationAuthorPoint *target, float distance, float heightDelta, uint8_t setup);
Vector3 ConversationAuthorLocalPoint(int32_t angle, float distance, float height);
void shenBuildConversationCameraLocalTargetEyeAndFov(Vector3 *eye, Vector3 *target, uint8_t domain, uint8_t slot, float pathAlpha);
uint32_t ScenarioCharacterId(Character *character);
void convUpdateForParticipants(int32_t activeCue, Character **participantA, Character **participantB);
int8_t ChooseConversationSideSignByCollision();

void ConversationCollisionMask(uint8_t *mask);
void DisableConvCamCandidatesByFilterId(int8_t filterId);
void DisableCrossAxisCandidate(uint8_t slot);
int32_t TestConversationParticipantLineCollision();
int32_t GetEntityMac2Class(Character *character);
void FinalizeWorldTransform(Vector3 *targetIn, Vector3 *targetOut, Vector3 *eyeIn, Vector3 *eyeOut, float ease, bool useAnchors);
void ApplyConvCamAnchorAndMapCandidateFilters();
void ApplyConvCamConversationLengthCandidateFilters();
void ApplyConvCamTimingAndHistoryCandidateFilters();
void ApplyConvCamCyclePolicyCandidateFilters();
void ApplyCurrentCycleConvCamCandidateFilter();
void ForcePrimaryConversationSlotByDistance();
void BuildCrossAxisWorldSample(uint8_t slot, float alpha, Vector3 *eye, Vector3 *target);
void CullPrimaryCandidateAgainstSecondaryPathSamples(int8_t filterId, uint8_t slot);
void CullPrimaryCandidatesAgainstSecondaryPathSpans();
void CullSecondaryCandidatesByPathCollision();
void CullConversationCameraSlotsByVerticalRange();
int8_t IsConvCamCandidateSlotEnabled(int8_t domain, int8_t index);
int8_t CheckDistanceBetweenCoordinates();
int8_t IsNearSimSetObject(const Vector3 *point);
int8_t IsVectorWithinAngleThreshold(const Vector3 *point, float radius);
int8_t IsNearSimSetObjectOrMapCircle(const Vector3 *point);

void ComputeSecondarySlotPathSpans();
void BuildEligibleConversationCameraSlots();
#define CONVERSATION_CAMERA_REGION ((shen_name)(SHEN_NAME4('C', 'A', 'M', '2')))
int32_t convShouldComputeBetweenTwoEntities();
void TransformConversationLocalPointForChara(Character *character, const Vector3 *input, Vector3 *output);
extern ConversationCameraCandidate g_enabledConvCamSlotCandidates[kConvCandidateCount];
extern int8_t g_enabledConvCamCandidateCount;
extern int8_t g_enabledPrimaryConvCamCandidateCount;
extern int8_t g_enabledSecondaryConvCamCandidateCount;

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void CONV_ClearCueStartCount();
void CONV_SetCameraPositionLocked(int32_t locked);
void CONV_ReservedControl(uint32_t unused);

#endif

#endif
