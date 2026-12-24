#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_VFMA_DC_HPP)
#define SHENMUE_S1_TASK_VFMA_DC_HPP
#include "shenmue_dc.h"
#include "s1/task/vfma_base_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO


struct VFSlotRuntimeState {
    shen_name name;
    uint8_t slotIndex;
    SHEN_BYTE retained05[3];
    FightingMotionWorkPrefix *actor;
    int32_t retained0c;
    uint32_t aiFlags;
    SHEN_BYTE retained14[4];
    uint8_t field18;
    uint8_t field19;
    uint16_t word1a;
    uint8_t currentUpdateIndex;
    SHEN_BYTE retained1d[0xd];
    uint8_t byte2a;
    uint8_t byte2b;
    SHEN_BYTE retained2c[0xc];
    float assistWindowCurrent;
    float assistWindowGuard;
    uint16_t assistAngleLimit;
    uint16_t word42;
    uint16_t specialTimerInitial;
    int16_t phaseArgumentInitial;
    SHEN_BYTE retained48[0x14];
    uint16_t word5c;
    SHEN_BYTE retained5e[2];
    uint16_t word60;
    SHEN_BYTE retained62[0xa];
    uint16_t word6c;
    SHEN_BYTE retained6e[8];
    uint16_t word76;
    uint16_t word78;
    SHEN_BYTE retained7a[4];
    uint16_t word7e;
    uint16_t word80;
    uint16_t word82;
    uint16_t word84;
    SHEN_BYTE retained86[4];
    uint16_t word8a;
    uint16_t updateFrames;
    uint16_t word8e;
    uint16_t word90;
    SHEN_BYTE retained92[0xa];
    uint16_t word9c;
    uint16_t word9e;
    uint16_t worda0;
    uint16_t worda2;
    uint16_t worda4;
    SHEN_BYTE retaineda6[2];
    uint8_t bytea8;
    SHEN_BYTE retaineda9;
    uint8_t byteaa;
    SHEN_BYTE retainedab;
    uint8_t byteac;
    SHEN_BYTE retainedad;
    uint8_t previousUpdateIndex;
    SHEN_BYTE retainedaf[2];
    uint8_t byteb1;
    SHEN_BYTE retainedb2;
    uint8_t byteb3;
    SHEN_BYTE retainedb4[3];
    uint8_t randomValue;
    SHEN_BYTE retainedb8[3];
    uint8_t bytebb;
    uint8_t bytebc;
    uint8_t bytebd;
    SHEN_BYTE retainedbe;
    uint8_t bytebf;
    uint8_t bytec0;
    uint8_t bytec1;
    uint8_t bytec2;
    SHEN_BYTE retainedc3[3];
    int8_t currentHpRegenerationPhase;
    SHEN_BYTE retainedc7;
};




struct VFContactVolumeRecord {
    Vector3 position;
    float radius;
    uint8_t node;
    uint8_t retained11;
    uint16_t mask;
};

struct VFCLTaskDataPrefix {
    shen_name name;
    VFMADataPrefix *owner;
    FightingMotionWorkPrefix *defender;
    FightingMotionWorkPrefix *attacker;
    uint32_t flags;
    uint32_t contactType;
    uint32_t maskA;
    uint32_t maskB;
    float slideScale;
    float stickScale;
    uint32_t attackerMask;
    uint32_t defenderMask;
    float penetration;
    float specialPenetration;
    float separationLength;
    Vector3 separation;
    SHEN_BYTE retained48[0xc];
    uint32_t terrainOverlapFlags[4];
    Vector3 previousContact[4];
    Vector3 currentContact[4];
    Vector3 terrainCorrection[4];
    uint32_t terrainFlags[4];
    uint8_t terrainProbe[4];
    uint32_t ringContactFlags[4];
    Vector2 contactDisplacement[4];
};








struct VFStageObjectShape {
    uint32_t type;
    float values[6];
};
#define VFSAW_U1
#define VFSAW_U2
#define VFSAW_U3
struct VFStageAnimationWork {
    int8_t index;
    int8_t boneId;
    SHEN_BYTE retained02[2];
    Vector3 position;
    Vector3i rotation;
    uint32_t flags;
    int32_t shapeCount;
    VFStageObjectShape shapes[4];
    int8_t hitGuardStrength;
    int8_t hitReactionGuardType;
    int16_t hitParameter;
    int32_t animatedNodeCount;
    const int32_t *animatedNodeKinds;
    uint32_t frameRate;
    int32_t startFrame;
    uint32_t maximumFrame;
    const int32_t *keyframeData;
    uint32_t reactionSoundCommand;
    int32_t hitReactionSoundCommand;
    int32_t landingSoundCommand;
    float groundOffset;
    float launchResponse;
    int32_t rotationAmount;
    int32_t axisRotateStep;
};






typedef VFStageAnimationWork VFStageObjectDefinition;
#define VFSO_U1
#define VFSO_U2
struct VFStageObject {
    uint8_t index;
    uint8_t mode;
    SHEN_BYTE retained02[2];
    const VFStageObjectDefinition *definition;
    uint32_t retained08;
    uint32_t flags;
    uint32_t retained10;
    Vector3 position;
    union {
        int32_t orientation[3];
        Vector3i rotation;
    } u;
    int32_t cachedOrientation;
    Vector2 contactDisplacement;
    Vector3 velocity;
    union {
        Vector3 acceleration;
        Vector3i angularVelocity;
    } u1;
    Character *currentCharacter;
    Character *character;
    Character *secondaryCharacter;
    uint32_t savedCollisionFlags;
    Character *hitCharacter;
    VFStageObjectShape worldShapes[4];
    int32_t frameIndex;
    VFStageObject **previousLink;
    VFStageObject *next;
};








extern VFStageAnimationWork g_vfStageAnimationWork[10];
extern VFStageObject *g_vfFreeStageObjects;
void vfInitializeStageObjects();
void vfAdvanceStageObject(VFStageObject *);

struct VFStageHitProbe {
    uint32_t hitState;
    Vector3 position;
    VFStageObject *other;
    FightingMotionWorkPrefix *actor;
};




struct VFFightEffectFade {
    int16_t instance;
    uint16_t frames;
    float opacity;
};

struct VFAreaMask {
    uint8_t active;
    uint8_t shapeMode;
    uint8_t groundEffectVariant;
    SHEN_BYTE retained03[5];
    Vector2 vertices[4];
    uint32_t quadrantMaskLow;
    uint32_t quadrantMaskHigh;
    uint32_t retained30;
    uint32_t retained34;
    int8_t neighbors[4];
    uint32_t retained3c;
};

struct VFAnchor {
    uint8_t enabled;
    uint8_t excludeFromSelection;
    SHEN_BYTE retained02[2];
    Vector3 position;
};

struct VFReact {
    int16_t frameDelay;
    uint8_t hasUsed;
    SHEN_BYTE retained03;
    const char *voice;
    int8_t nextVoiceCode;
    SHEN_BYTE retained09[3];
};


SHEN_INLINE VFReact g_vfDialogueBank0[23] = {{0, 0, 0, "E1031A012", -1, {0}},
    {45, 0, 0, "E1031A013", -1, {0}}, {30, 0, 0, "E1031A014", -1, {0}},
    {45, 0, 0, "E1031A015", -1, {0}}, {45, 0, 0, "E1031A016", -1, {0}},
    {45, 0, 0, "E1031A017", -1, {0}}, {0, 0, 0, "E1031A018", -1, {0}},
    {0, 0, 0, "E1031B016", -1, {0}}, {0, 0, 0, "E1031B017", -1, {0}},
    {0, 0, 0, "E1031B018", -1, {0}}, {0, 0, 0, "E1031B019", -1, {0}},
    {0, 0, 0, "E1031B020", -1, {0}}, {0, 0, 0, "E1031B021", -1, {0}},
    {30, 0, 0, "E1031B022", -1, {0}}, {0, 0, 0, "E1031B023", -1, {0}},
    {0, 0, 0, "E1031B024", -1, {0}}, {0, 0, 0, "E1031B025", -1, {0}},
    {0, 0, 0, "E1031B026", -1, {0}}, {52, 0, 0, "E1031B027", 1, {0}},
    {30, 0, 0, "E1031B028", -1, {0}}, {30, 0, 0, "E1031B029", -1, {0}},
    {30, 0, 0, "E1031B030", -1, {0}}, {0, 0, 0, nullptr, -1, {0}}};

SHEN_INLINE VFReact g_vfDialogueBank1[24] = {{20, 0, 0, "E1037A001", -1, {0}},
    {60, 0, 0, "E1037A002", -1, {0}}, {20, 0, 0, "E1037A003", -1, {0}},
    {0, 0, 0, "E1037A004", 17, {0}}, {20, 0, 0, "E1037A005", 15, {0}},
    {20, 0, 0, "E1037A006", 15, {0}}, {20, 0, 0, "E1037A007", 16, {0}},
    {0, 0, 0, "E1037A008", -1, {0}}, {0, 0, 0, "E1037A009", -1, {0}},
    {0, 0, 0, "E1037A010", -1, {0}}, {20, 0, 0, "E1037B001", -1, {0}},
    {60, 0, 0, "E1037B002", -1, {0}}, {60, 0, 0, "E1037B003", -1, {0}},
    {0, 0, 0, "E1037B004", -1, {0}}, {20, 0, 0, "E1037B005", -1, {0}},
    {30, 0, 0, "E1037B006", -1, {0}}, {30, 0, 0, "E1037B007", -1, {0}},
    {55, 0, 0, "E1037B008", -1, {0}}, {30, 0, 0, "E1037B009", -1, {0}},
    {0, 0, 0, "E1037B010", -1, {0}}, {0, 0, 0, "E1037B011", -1, {0}},
    {0, 0, 0, "E1037B012", -1, {0}}, {20, 0, 0, "E1037A007", 18, {0}},
    {0, 0, 0, nullptr, -1, {0}}};

SHEN_INLINE VFReact *const g_vfDialogueBanks[2] = {g_vfDialogueBank0, g_vfDialogueBank1};
SHEN_INLINE constexpr uint8_t kVfVoiceStyle12Event0[] = {3, 8, 11, 12};
SHEN_INLINE constexpr uint8_t kVfVoiceStyle12Event1[] = {7, 0, 7, 8, 9, 10, 20, 21};
SHEN_INLINE constexpr uint8_t kVfVoiceStyle12Event3[] = {3, 14, 15, 16};
SHEN_INLINE constexpr uint8_t kVfVoiceStyle0Event0[] = {2, 2, 17};
SHEN_INLINE constexpr uint8_t kVfVoiceStyle0Event1[] = {1, 4};
SHEN_INLINE constexpr uint8_t kVfVoiceStyle0Event2[] = {2, 13, 19};
SHEN_INLINE constexpr uint8_t kVfVoiceStyle0Event3[] = {1, 6};
SHEN_INLINE constexpr uint8_t kVfVoiceStyle0Event4[] = {1, 18};
SHEN_INLINE SHEN_CONSTEXPR const uint8_t *kVfVoiceEvents[2][5] = {{kVfVoiceStyle12Event0, kVfVoiceStyle12Event1, nullptr, kVfVoiceStyle12Event3, nullptr},
    {kVfVoiceStyle0Event0, kVfVoiceStyle0Event1, kVfVoiceStyle0Event2, kVfVoiceStyle0Event3, kVfVoiceStyle0Event4}};
extern const uint32_t kVfVoiceEventProbabilityBits[5];

struct VFGaugeState {
    int16_t sweepPosition;
    int16_t sweepReset;
    int16_t sweepFrames;
    uint8_t sweepActive;
    SHEN_BYTE retained07;
    int16_t sweepStep;
    int16_t sweepDirection;
    uint16_t backgroundAlpha;
    int16_t sweepMaximum;
    int16_t sweepMinimum;
};

extern const Vector2s kVfGaugeSegmentPositions[12];
extern const uint8_t kVfGaugeBackgroundTextures[4];
extern const uint8_t kVfGaugeInitialTextures[4];
extern const uint8_t kVfGaugeAlternateTextures[4];
extern const uint8_t kVfGaugeFinalTextures[4];

struct VFFormationGroup {
    Character *character;
    Character *blockedBy;
    VFEnemySlot *slot;
    uint16_t hpCurrent;
    uint16_t hpTotal;
    uint8_t fightStyle;
    int8_t hpPoolMode;
    uint8_t teamId;
    uint8_t state;
    uint32_t waveFlags;
    uint32_t selectFlags;
    uint32_t actorFlags;
    int8_t hpRegenRate;
    int8_t hpRegenOffset;
    int16_t soundHpFloor;
    uint16_t groupHpFloor;
    uint16_t requiredFighterRank;
    int16_t fighterRankMin;
    int16_t fighterRankMax;
    int16_t activeTriggerFrames;
    int16_t idleTriggerFrames;
    uint16_t animationId;
    int16_t spawnYaw;
    Vector3 spawnPosition;
    uint8_t contactType;
    uint8_t scriptParameter;
    int8_t stageObjectIndex;
    uint8_t pairedSlotIndex;
    int8_t startType;
    SHEN_BYTE retained45[3];
};

struct VFEnemySlot {
    Character *character;
    MotionInformationPrefix *motion;
    VFFormationGroup *wave;
    Vector3 position;
    uint16_t accumulatedYaw;
    SHEN_BYTE retained1a[2];
    int8_t quadrant;
    uint8_t state;
    uint16_t tickFrames;
    uint8_t teamId;
    uint8_t updateFlags;
    SHEN_BYTE retained22[2];
    uint32_t savedConfigFlags;
    float playbackRate;
    int32_t savedShadowMode;
    int32_t savedShadowVisible;
    int32_t savedOcclusionBypass;
    uint8_t savedVisibleFlag;
    int8_t slotIndex;
    SHEN_BYTE retained3a[2];
    FightingMotionWorkPrefix *fighter;
    SHEN_BYTE retained40[4];
    uint32_t activeMask;
    uint32_t contactMask;
    uint32_t effectorEnemyMasks[7];
    float effectorGroundOffsets[7];
    float effectorHeightBlend[7];
    uint8_t effectorOffsetActive[7];
    uint8_t cooldownDelayFrames;
    int16_t facingAngle;
    SHEN_BYTE retainedaa[2];
    float fadeAlpha;
    int32_t shouldSetPosition;
    Vector3 lastClearContactPosition;
};






extern SHEN_ARRAY(VFEnemySlot, 16, g_vfEnemySlots);
extern SHEN_ARRAY(VFFormationGroup, 127, g_vfFormationGroups);
extern SHEN_ARRAY(VFAreaMask, 64, g_vfAreaMasks);
extern Vector3 g_vfRingBoundary;
extern uint8_t g_vfReadyByTeam[2];
extern uint8_t g_vfActiveByTeam[2];
extern uint8_t g_vfAliveByTeam[2];
extern uint8_t g_vfRespawnByTeam[2];
extern uint8_t g_vfInactiveByTeam[2];
extern uint8_t g_vfRemainingByTeam[2];
extern uint8_t g_vfBattleSoundMode;
extern uint16_t g_vfBattleSoundParameter;
extern int32_t g_vfHitObjectHandled;
extern void *g_vfStyleData[64];
extern int16_t g_vfDisplayedHp[4];
extern int32_t g_vfGaugeTextures[8];
extern uint32_t g_vfGaugeStyle;
extern float g_vfGaugeWidth;
extern float g_vfGaugeHeight;
extern float g_vfGaugeSegmentScale;
extern VFGaugeState g_vfGaugeState;
extern VFStageObject *g_vfStageObjects;
extern VFStageObject g_vfStageObjectPool[24];
void vfSetStageObjectHit(int16_t index, Character *character);
 void vfSetStageObjectVelocity(int16_t index, float x, float y, float z);
extern VFFightEffectFade g_vfFightEffectFades[10];
extern VFAnchor g_vfAnchors[64];
extern uint8_t g_vfAnchorCount;
extern Vector3 g_vfBattleCenter;
extern uint8_t g_vfUseCenterBias;

void vfm_Callback_FightTaskEntry_Callback(TaskData *data);
void vfg_Callback_GameInfoEntry(TaskData *data);
void VFCL_Callback(TaskData *data);
void vfResetActorCombatRuntimeState(VFMADataPrefix *game, uint8_t index);
Task *EnqueueVFCL(VFMADataPrefix *game);
void vfSetupAreaMaskTable();
int32_t vfEnemySlotResetAndRestartCycle(VFMADataPrefix *game, VFEnemySlot *slot);
uint32_t vfRegisterContactSlot(VFMADataPrefix *game, VFEnemySlot *slot);
void vfUpdateActorAnimation(VFMADataPrefix *game, uint8_t index);
void vfAssignPrimaryTarget(VFMADataPrefix *game, uint8_t index, uint8_t target);
void vfAssignSecondaryTarget(VFMADataPrefix *game, uint8_t index, uint8_t target);
void vfResetActorReactionStateForContact(VFMADataPrefix *game, uint8_t index);
void vfInitActorFromBattleSlot(VFMADataPrefix *game, uint8_t index);
void vfInitMoveParamsFromFightStyle(FightingMotionWorkPrefix *actor);
void vfResetActorReactionQueue(FightingMotionWorkPrefix *actor);
void vfResetReactionQueueSlots(FightingMotionWorkPrefix *actor);
void vfActorUpdateState(FightingMotionWorkPrefix *actor, FightingMotionWorkPrefix *target);
void vfHandleImpactSfxAndDefeat(FightingMotionWorkPrefix *actor, int16_t damage);
void vfDisableHitStageObject(FightingMotionWorkPrefix *actor);
void vfPushHitStageObject(FightingMotionWorkPrefix *actor);
void vfThrowStageObject(int16_t index, int32_t yaw);
void vfApplyMotionMirrorFlag(FightingMotionWorkPrefix *actor);
float vfGetCharacterGroundHeight(Character *character, Vector3 *position);
void vfSelectCombatShadowLights(FightingMotionWorkPrefix *actor);
void vfUpdateCharacterVisibleDistance(FightingMotionWorkPrefix *actor);
void vfUpdateMotionTargetPointAndParams(FightingMotionWorkPrefix *actor);
void vfUpdateAirborneAnimationTiming(FightingMotionWorkPrefix *actor);
void vfRotateRootTranslation(int32_t yaw, const Vector3 *input, Vector3 *output);
void vfResolveKnockbackLanding(FightingMotionWorkPrefix *actor);
struct VFReactionEvent {
    uint8_t command;
    uint8_t event;
    uint16_t frame;
    int16_t animation;
    uint16_t retained06;
};

const VFReactionEvent *vfFindReactionEvent(FightingMotionWorkPrefix *actor, int32_t event);
int32_t vfAngleIsWithin(int16_t angle, int16_t center, int16_t limit);
void vfPreUpdateAction(FightingMotionWorkPrefix *actor);
void vfStartQueuedAnimation7(FightingMotionWorkPrefix *actor);
void vfStartQueuedAnimation8(FightingMotionWorkPrefix *actor);
void vfActionNoOp(FightingMotionWorkPrefix *actor);
void vfCopyActionToQueuedActionAndResetHitPhase(FightingMotionWorkPrefix *actor);
void vfQueueStepAnimationIfDue(FightingMotionWorkPrefix *actor);
void vfQueueKnockbackAnimationIfDue(FightingMotionWorkPrefix *actor);
void vfQueueReactionEventFromEntryTable(FightingMotionWorkPrefix *actor);
void vfStartQueuedAnimation29(FightingMotionWorkPrefix *actor);
void vfStartQueuedAnimation30(FightingMotionWorkPrefix *actor);
void vfApplyCameraRelativeDodgeOrStep(FightingMotionWorkPrefix *actor);
void vfCopyNextAction(FightingMotionWorkPrefix *actor);
void vfUpdateQueuedActionIfChanged(FightingMotionWorkPrefix *actor);
void vfClearQueuedActionFields(FightingMotionWorkPrefix *actor);
void vfRestartMotionReverseProgress(FightingMotionWorkPrefix *actor);
void vfRestartMotionPreservingProgress(FightingMotionWorkPrefix *actor);
void vfSyncPairedReactionFrameToAttackerWindow(FightingMotionWorkPrefix *actor);
void vfSetContactKnockbackAcceleration(FightingMotionWorkPrefix *actor);
void vfUpdateSimpleReactionLifecycle(FightingMotionWorkPrefix *actor);
void vfUpdateFallbackGuardOrReaction(FightingMotionWorkPrefix *actor);
void vfUpdateReactionState(FightingMotionWorkPrefix *actor);
void vfQueuedReactionNoOp9(FightingMotionWorkPrefix *actor);
void vfQueuedReactionNoOp20(FightingMotionWorkPrefix *actor);
void vfQueuedReactionNoOp27(FightingMotionWorkPrefix *actor);
void vfQueuedReactionNoOp28(FightingMotionWorkPrefix *actor);
void vfTransitionToDefaultGuardAnim(FightingMotionWorkPrefix *actor);
void vfTransitionToDefaultStanceAnim(FightingMotionWorkPrefix *actor);
void vfUpdateQueuedReaction3(FightingMotionWorkPrefix *actor);
void vfUpdateQueuedReaction4(FightingMotionWorkPrefix *actor);
void vfUpdateQueuedReaction5(FightingMotionWorkPrefix *actor);
void vfUpdateQueuedReaction6(FightingMotionWorkPrefix *actor);
void vfRemoveQueuedActionAtEnd(FightingMotionWorkPrefix *actor);
bool vfQueueCounterReaction(FightingMotionWorkPrefix *actor, FightingMotionWorkPrefix *other);
void vfUpdateHitReaction(FightingMotionWorkPrefix *actor);
void vfUpdatePairedGuardReaction(FightingMotionWorkPrefix *actor);
void vfRecalculateKnockbackFallFrames(FightingMotionWorkPrefix *actor);
void vfSelectFallLandingMotion(FightingMotionWorkPrefix *actor);
void vfUpdateHitReactionFollowThrough(FightingMotionWorkPrefix *actor);
void vfUpdateQueuedReaction31(FightingMotionWorkPrefix *actor);
void vfUpdateQueuedReaction32(FightingMotionWorkPrefix *actor);
void vfUpdateQueuedReaction34(FightingMotionWorkPrefix *actor);
void vfUpdateKnockdownSequence(FightingMotionWorkPrefix *actor);
void vfUpdateQueuedReaction22(FightingMotionWorkPrefix *actor);
void vfUpdateQueuedReaction23(FightingMotionWorkPrefix *actor);
void vfUpdateQueuedReaction24(FightingMotionWorkPrefix *actor);
void vfUpdateQueuedReaction25(FightingMotionWorkPrefix *actor);
void vfUpdateQueuedReaction26(FightingMotionWorkPrefix *actor);
int32_t vfResolveAnimIdFor(FightingMotionWorkPrefix *actor, uint16_t offset);
void vfUpdateDirectionalMoveAnimation(FightingMotionWorkPrefix *actor);
void vfUpdateSimpleHitReaction(FightingMotionWorkPrefix *actor);
extern const uint32_t kVfHitReactionVoices[8];
void vfSelectFollowupActionAndApply(FightingMotionWorkPrefix *actor);
extern const int16_t kVfFollowupYawOffsets[8];
void vfUpdateFollowTargetFacing(FightingMotionWorkPrefix *actor);
void vfUpdateCameraAssistStep(FightingMotionWorkPrefix *actor);
void vfUpdateSynchronizedReaction(FightingMotionWorkPrefix *actor);
extern const uint16_t kVfDirectionMasks[8];
int32_t vfGetInputSector(uint32_t input);
int32_t vfGetCameraRelativeInputSector(int16_t yaw);
void vfPlayAmbientVoice();
void vfUpdateAlternateHitReaction(FightingMotionWorkPrefix *actor);
void vfUpdateTrackingSlide(FightingMotionWorkPrefix *actor);
void vfUpdateStandingHitReaction(FightingMotionWorkPrefix *actor);
void vfUpdatePairedHitReactionState(FightingMotionWorkPrefix *actor);
void vfUpdateDefaultReaction(FightingMotionWorkPrefix *actor);
void vfUpdateImmediateHitReaction(FightingMotionWorkPrefix *actor);
typedef void (*VFQueuedActionHandler)(FightingMotionWorkPrefix *actor);
extern const VFQueuedActionHandler kVfPreActionHandlers[46];
void vfclInitReactionProgramAndRunHandlers(FightingMotionWorkPrefix *actor);
extern const SHEN_BYTE *g_vfReactionDecodeCursor;
extern const uint16_t kVfMotionTransitionAnimations[8];
void vfUpdateMoveVelocityWithKnockback(FightingMotionWorkPrefix *actor, float strength);
uint32_t vfScaleFrames(float scale, uint32_t frames);
void vfScaleFrameInPlace(float scale, uint16_t *frames);
void vfRescaleReactionFrameWindows(FightingMotionWorkPrefix *actor);
void ApplyPendingHitReactionMotion(FightingMotionWorkPrefix *actor, bool realignYaw);
void vfApplyHitReactionAndStartMotion(FightingMotionWorkPrefix *actor);
void vfApplyHitReactionAndStartMotionFromEvent(FightingMotionWorkPrefix *actor);
void vfApplyHitReactionAndRealign(FightingMotionWorkPrefix *actor);
void UpdateVFQueuedActionLifecycle(FightingMotionWorkPrefix *actor);
void vfDispatchQueuedReactionEvent(FightingMotionWorkPrefix *actor);
struct VFReactionAnimationWindow {
    uint16_t retained0;
    int16_t endFrame;
};


struct VFMotionTimingPrefix {
    SHEN_BYTE retained0[6];
    uint16_t endFrame;
};


struct VFFrameEventHeader {
    int16_t frame;
    uint8_t opcode;
    uint8_t parameter;
};


SHEN_INLINE constexpr uint32_t kVfFrameSoundCommandRows[12][8] = {{0x377abU, 0, 0, 0, 0, 0, 0, 0}, {0x477abU, 0, 0, 0, 0, 0, 0, 0},
    {0x77abU, 0, 0, 0, 0, 0, 0, 0}, {0x177abU, 0, 0, 0, 0, 0, 0, 0}, {0x577abU, 0, 0, 0, 0, 0, 0, 0}, {0x277abU, 0, 0, 0, 0, 0, 0, 0},
    {0x877abU, 0, 0, 0, 0, 0, 0, 0}, {0x777abU, 0, 0, 0, 0, 0, 0, 0}, {0x677abU, 0, 0, 0, 0, 0, 0, 0}, {0x777abU, 0, 0, 0, 0, 0, 0, 0},
    {0xb77abU, 0, 0, 0, 0, 0, 0, 0}, {0xc77abU, 0, 0, 0, 0, 0, 0, 0}};
SHEN_INLINE SHEN_CONSTEXPR const uint32_t *kVfFrameSoundCommands[19] = {nullptr, kVfFrameSoundCommandRows[0], kVfFrameSoundCommandRows[1],
    kVfFrameSoundCommandRows[2], kVfFrameSoundCommandRows[3], kVfFrameSoundCommandRows[4], kVfFrameSoundCommandRows[5], kVfFrameSoundCommandRows[6],
    kVfFrameSoundCommandRows[7], kVfFrameSoundCommandRows[8], kVfFrameSoundCommandRows[8], kVfFrameSoundCommandRows[8], kVfFrameSoundCommandRows[8],
    kVfFrameSoundCommandRows[9], kVfFrameSoundCommandRows[10], kVfFrameSoundCommandRows[11], kVfFrameSoundCommandRows[11], kVfFrameSoundCommandRows[11],
    kVfFrameSoundCommandRows[11]};
typedef uint32_t (*VFFrameEventHandler)(FightingMotionWorkPrefix *actor);
extern const VFFrameEventHandler g_vfFrameEventHandlers[49];
void vfProcessMotionFrameEvents(FightingMotionWorkPrefix *actor);
void vfUpdateAnimFlagsAndEvents(FightingMotionWorkPrefix *actor);
uint32_t vfGetActorMoveCategory(FightingMotionWorkPrefix *actor);
void vfclUpdatePairingFacing(FightingMotionWorkPrefix *actor);
void vfUpdateKnockbackPhysics(FightingMotionWorkPrefix *actor);
float vfSumDefeatedEnemyGroundOffsets(const Vector3 *position, uint32_t *mask);
void vfUpdateGroundHeightAndEnemyContacts(FightingMotionWorkPrefix *actor);
void vfUpdateAutoAdvanceLanding(FightingMotionWorkPrefix *actor);
void vfInitReactTable(VFMADataPrefix *game);
void vfQueueVoiceReaction(VFMADataPrefix *game);
bool vfAssignVoiceFor(VFMADataPrefix *game, uint8_t voice);
void vfMaybeAssignVoice(VFMADataPrefix *game, int8_t voice);
void vfTryQueueVoiceReaction(FightingMotionWorkPrefix *actor, uint8_t event);
void vfResetFightSound(VFMADataPrefix *game);
void vfUpdateWorldTransformAndFacingAngle(FightingMotionWorkPrefix *actor);
void vfUpdateMain(FightingMotionWorkPrefix *actor);
void vfmaUpdateNextReaction(FightingMotionWorkPrefix *actor);
void vfResolvePairInteraction(FightingMotionWorkPrefix *actor);
void vfUpdatePoseWithSfx(FightingMotionWorkPrefix *actor);
void vfApplyYawRecursive(FightingMotionWorkPrefix *actor);
void vfUpdateHitFacingAndKnockback(FightingMotionWorkPrefix *actor);
uint32_t vfUpdateContactSlotsAndGroundFlags(FightingMotionWorkPrefix *actor);
void vfSelectDefaultReactionAndGuardAnims(FightingMotionWorkPrefix *actor);
int32_t vfGetGuardLevelDifference(FightingMotionWorkPrefix *actor);
void vfUpdateInputTimers(VFMADataPrefix *game);
void vfUpdateRenderOpacityForAll(VFMADataPrefix *game);
void vfUpdateDefeatAndRecycleSlotsOnDownedActors(VFMADataPrefix *game);
void vfUpdateEnemySlotFormationAndYaw(VFMADataPrefix *game);
VFMADataPrefix *VFMA_GetWork();
bool vfActivateCharacter(Character *character);
bool vfStageQuadrantsOverlap(int8_t first, int8_t second);
void vfWarpEnemyFormationToAnchor(VFMADataPrefix *game, VFEnemySlot *slot, VFFormationGroup *formation);
void vfUpdateStageObjectFormationIntro(VFMADataPrefix *game, VFEnemySlot *slot, VFFormationGroup *formation);
void vfUpdateFixedFormationIntro(VFMADataPrefix *game, VFEnemySlot *slot, VFFormationGroup *formation);
void vfUpdateBattleCamTargets(VFMADataPrefix *game);
void vfmaUpdateActorTriggerFlags(VFMADataPrefix *game);
void vfUpdateReadyFormations(VFMADataPrefix *game);
void vfUpdateGuardLevel(VFMADataPrefix *game, uint8_t index);
void vfgwResetGauge(FightingMotionWorkPrefix *actor);
void vfgwUpdateGauge(FightingMotionWorkPrefix *actor);
void vfRestoreFightCharacters(VFMADataPrefix *game);
void vfApplyEnemySlotConfigToCharaAndMot(VFEnemySlot *slot);
void vfSaveEnemySlotConfig(VFEnemySlot *slot);
void vfDetachContactSlot(VFMADataPrefix *game, VFEnemySlot *slot);
bool vfTransitionEnemySlotToInactive(VFMADataPrefix *game, VFEnemySlot *slot);
bool vfBindEnemySlotToFormationEntry(VFEnemySlot *slot);
bool vfRestoreInactiveFormation(VFMADataPrefix *game, VFEnemySlot *slot);
void vfUpdateDefaultReactionAnim(VFEnemySlot *slot, uint16_t animation);
void vfUpdateFormationSlotFromNearestAnchor(VFFormationGroup *formation, float x, float z);
bool vfStageCheckPosNoEnemies(float x, float z);
uint8_t vfStageFindQuadrantForPointXZ(float x, float z);
uint8_t vfStageFindQuadrantForActor(FightingMotionWorkPrefix *actor);
bool vfActivateFormation(VFMADataPrefix *game, VFFormationGroup *formation);
uint8_t vfPickOpponentSlotByPriority(VFMADataPrefix *game);
void vfActivateBlockedFormations(VFMADataPrefix *game, VFEnemySlot *slot);
void vfApplyEnemySlotAxisOffsetDecay(uint8_t releasedSlot);
void vfmaRecycleDefeatedEnemySlots(VFMADataPrefix *game);
void vfRecycleExcessDefeatedEnemySlots(VFMADataPrefix *game);
bool vfTransitionEnemySlotToCooldown(VFMADataPrefix *game, VFEnemySlot *slot);
void vfUpdateContactEffectorHeightConstraints_Callback(MotionInformationPrefix *motion, void *user);
extern const int32_t kVfContactEffectorNodes[7];
extern const uint32_t kVfContactEffectorHeightBits[7];
uint8_t vfFindCharacterSlot(VFMADataPrefix *game, Character *character);
FightingMotionWorkPrefix *vfAllocateActor(Character *character);
VFSlotRuntimeState *vfAllocateSlotRuntime(Character *character);
void vfUpdateMotionEffectors(MotionInformationPrefix *motion, void *user);
void vfReleaseFightEffects();
void vfFadeFightEffects();
void vfFreeStageObjects();
void vfFreeFightStyles();
int8_t shenQueryFightTaskOrRegistryValue(Character *character);
void SetCharacterRenderOpacity(Character *character, float opacity);

typedef void (*VFActorCallback)(FightingMotionWorkPrefix *);
extern const VFActorCallback kFightActorCallbacks[6];
void vfSetBattleSoundMode(uint8_t mode, uint16_t parameter);
VFMADataPrefix *vfQueueStartGameMain();
uint32_t EnqueueVFGI(uint8_t startSlot, uint8_t maximumEnemies, float knockbackAmount, uint8_t battleType, uint32_t guardEffectSeconds);
void SCN_Enqueue_VFGI(ScenarioContext *context, void *params);
void VFMA_SetBattleType(uint8_t type);
void Script_GetRemainingFrames(ScenarioContext *context, void *params);
void Script_CheckTaskStatus(ScenarioContext *context, void *params);
void SCN_SetFightBattleType(ScenarioContext *context, void *params);

#endif

#endif
