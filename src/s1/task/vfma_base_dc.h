#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_VFMA_HPP)
#define SHENMUE_S1_TASK_VFMA_HPP

#include "shenmue_dc.h"
#include <stdbool.h>
#include <stdint.h>

extern const uint8_t kVFContactEffectorNodes[7];

static constexpr float kVFContactEffectorHeights[7] = {0.13f, 0.13f, 0.17f, 0.2f, 0.2f, 0.15f, 0.15f};
#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
extern const uint32_t kVFContactEffectorHeightBits[7];
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include <stdbool.h>
#include <stdint.h>
struct VFActionWord {
    uint8_t opcode;
    uint8_t index;
    uint8_t resolve;
    uint8_t state;
};
typedef struct VFActionWord VFActionWord;

#endif

#include "s1/hlib_dc.h"
#include "common/math_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#if SHENMUE_IS_DC && SHENMUE_IS_S1
extern uint8_t g_defaultHpRegenProfile;
extern uint8_t g_activeHpRegenProfile;
extern uint32_t g_vfRuntimeAccumFightTicks;
void ResetVfHpRegenProfiles();
#pragma pack(push, 1)
enum { kBattleSlots = 6 };
#endif

struct VFInputHistoryEntry {
    uint16_t mask;
    uint16_t sectorMask;
    uint16_t pressed;
    uint16_t released;
    uint16_t directionMask;
    uint16_t reserved0a;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#define COMPONENT_FGTM ((shen_name)(SHEN_NAME4('F', 'G', 'T', 'M')))
#define COMPONENT_FENE ((shen_name)(SHEN_NAME4('F', 'E', 'N', 'E')))
#define TASK_FGHT ((shen_name)(SHEN_NAME4('F', 'G', 'H', 'T')))
#define TASK_VFGI ((shen_name)(SHEN_NAME4('V', 'F', 'G', 'I')))
#define TASK_FCOL ((shen_name)(SHEN_NAME4('F', 'C', 'O', 'L')))

#define VFMADP_U u.
#define VFMAD_U
#define VFMAD_U1
struct VFMADataPrefix {
    shen_name name;
    Task *task;
    Task *collisionTask;
    Task *gameInfoTask;
    int32_t state;
    uint32_t frameCount;
    uint32_t activeBattleFrames;
    float knockbackAmount;
    union {
        uint32_t flags;
        uint32_t gameFlags;
    } u;
    uint32_t guardEffectTimer;
    uint8_t hitStopFrames;
    uint8_t battleType;
    SHEN_BYTE retained2a[2];
    float knockbackGravityScale;
    float knockbackDragScale;
    float knockbackSlideDragScale;
    int32_t retained38;
    float floorIntersectionY;
    float cameraResponse;
    float playerReactionCameraScale;
    float playerAssistScale;
    Character *playerCharacter;
    int8_t playerSlot;
    SHEN_BYTE retained51[7];
    Character *characters[4];
    VFEnemySlot *groups[4];
    VFFormationGroup *formations[4];
    int32_t retained88;
    FightingMotionWorkPrefix *actors[4];
    VFSlotRuntimeState *slotRuntime[4];
    void *collisionData;
    PadCaptureEntry *padCapture;
    PadCaptureEntry *inputBuffer;
    SHEN_BYTE retainedb8[0x10];
    uint32_t guardEffectSeconds;
    SHEN_BYTE retainedcc[8];
    uint8_t slotHpPoolMode[4];
    uint8_t slotTeamId[4];
    SHEN_BYTE retaineddc[0xe];
    uint8_t maxActiveEnemies;
    SHEN_BYTE retainedeb;
    SHEN_BYTE retainedec;
    int8_t soundFlag;
    SHEN_BYTE retainede[2];
    uint8_t soundSlotOrder[4];
    uint8_t soundSlotState[4];
    int16_t soundResetTimer;
    int16_t soundTimer;
    int8_t soundSlots[3];
    uint8_t soundChannelState[3];
    SHEN_BYTE retained102[0x12];
    int16_t soundFrames;
    SHEN_BYTE retained116[3];
    uint8_t inputLockOnStart;
    uint8_t cameraTargetToggled;
    SHEN_BYTE retained11b;
    Character *primaryCameraTarget;
    Character *secondaryCameraTarget;
    SHEN_BYTE retained124[0x10];
    Vector3 ringBoundary;
    float savedFilmExtent;
    int8_t reactionTypeIndex;
    int8_t voiceCodeIndex;
    int16_t voiceDelay;
    int16_t retained148;
    uint8_t timer2;
    uint8_t helpIconId;
    uint16_t formationControlParameter;
    uint16_t retained14e;
};
typedef struct VFActionWord VFActionStorage;
typedef char VFActionStorageSizeCheck[sizeof(VFActionStorage) == sizeof(uint32_t) ? 1 : -1];
#include <string.h>
SHEN_INLINE uint32_t vfActionBits(SHEN_CREF(VFActionStorage) action) {
    uint32_t word;
    memcpy(&word, &action, sizeof(word));
    return word;
}
SHEN_INLINE VFActionStorage vfMakeAction(uint32_t word) {
    VFActionStorage action;
    memcpy(&action, &word, sizeof(action));
    return action;
}

#define FMWP_U u.
#define FMWP_U1 u1.
#define FMWP_U10 u10.
#define FMWP_U12 u12.
#define FMWP_U13 u13.
#define FMWP_U15 u15.
#define FMWP_U18 u18.
#define FMWP_U2 u2.
#define FMWP_U20_U u20.u.
#define FMWP_U3 u3.
#define FMWP_U30 u30.
#define FMWP_U32 u32.
#define FMWP_U4 u4.
#define FMWP_U6 u6.
#define FMWP_U7_U u7.u.
#define FMW_U3_U
#define FMW_U6
#define FMW_U7
struct FightingMotionWorkPrefix {
    uint8_t slotIndex;
    int8_t targetSlotIndex;
    uint16_t fightStyleIndex;
    uint32_t moveFlags;
    uint32_t stateFlags;
    Character *character;
    Character *targetingCharacter;
    MotionInformationPrefix *motion;
    VFMADataPrefix *game;
    VFSlotRuntimeState *slot;
    FightingMotionWorkPrefix *target;
    union {
        FightingMotionWorkPrefix *secondActor;
        FightingMotionWorkPrefix *hitSourceActor;
    } u;
    const SHEN_BYTE *reactionScriptBase;
    const SHEN_BYTE *aiInputSequences;
    const SHEN_BYTE *aiProfile;
    const SHEN_BYTE *contactProfile;
    const SHEN_BYTE *animationTable;
    const SHEN_BYTE *aiCommandTable;
    union {
        Vector3 position;
        struct {
            float positionX;
            float positionHeight;
            float positionZ;
        } u;
    } u1;
    Vector3 moveDelta;
    Vector3 relativeMoveDelta;
    SHEN_BYTE retained64[0x18];
    Vector3 contactProbePositions[19];
    union {
        Vector3 cameraPosition;
        Vector3 contactCurrentPosition;
    } u2;
    Vector3 lowerSpinePosition;
    Vector3 headAttachmentPosition;
    Vector3 rightFootEndPosition;
    Vector3 leftFootEndPosition;
    union {
        Vector3 primaryGroundImpactPoint;
        Vector3 rightWristPosition;
    } u3;
    union {
        Vector3 secondaryGroundImpactPoint;
        Vector3 leftWristPosition;
    } u4;
    Vector3 previousContactPosition;
    union {
        SHEN_BYTE retained1c0[0xc];
        Vector3 trackedHitPosition;
    } u5;
    uint16_t facingAngle;
    union {
        uint16_t retained1ce;
        uint16_t previousFacingAngle;
    } u6;
    uint16_t temporaryFacingAngle;
    int16_t facingYaw;
    int16_t contactAngles[4];
    uint16_t moveFacingLimit;
    uint16_t trackedContactAngle;
    int16_t airAngle;
    uint16_t airTiltAngle;
    Matrix4x4 lowerSpineTransform;
    Matrix4x4 rightWristTransform;
    Matrix4x4 leftWristTransform;
    Vector3 guardProbeWorldPosition;
    Vector3 guardProbeWorldDirection;
    int16_t angles[2];
    SHEN_BYTE retained2c0[4];
    float forwardX;
    float forwardZ;
    float knockbackStrength;
    float animationScale;
    float scale;
    float inverseScale;
    float timeScale;
    float knockbackAcceleration;
    union {
        uint16_t retained2e4;
        struct {
            uint8_t hitPhase;
            SHEN_BYTE retained2e5;
        } u;
    } u7;
    uint16_t queuedReactionEvent;
    uint32_t queuedActionWord;
    uint32_t retained2ec;
    uint8_t reactionWindowPhase;
    uint8_t retained2f1;
    uint16_t reactionStateId;
    uint16_t reactionAnimationEndFrame;
    uint16_t postReactionAnimationId;
    uint16_t attackWindowEndFrame;
    uint16_t reactionMidFrame;
    uint16_t reactionEndFrame;
    uint16_t fallLandingWindowStartFrame;
    int8_t reactionMotionRestartMode;
    int8_t field2e1;
    uint16_t facingAngleStep;
    uint16_t previousHitStateFlags;
    uint16_t knockbackAnimationStartParameter;
    uint16_t knockbackAnimationEndFrame;
    uint16_t trackingSlideStartFrame;
    float knockbackReactionTime;
    uint8_t moveCategoryIndex;
    uint8_t guardState;
    uint8_t hitDamage;
    int8_t hitAttributeFlags;
    float attackReach;
    uint16_t hitParameter;
    uint16_t hitDirectionAngle;
    float hitReactionScaleX;
    float hitReactionScaleZ;
    const SHEN_BYTE *reactionEventTable;
    int16_t skipAlignment;
    uint16_t reactionState02EndFrame;
    int16_t field314;
    uint8_t hitGuardType;
    uint8_t retained32f;
    uint32_t stateFlags2;
    uint32_t counterReactionAnimationId;
    uint16_t midairRecoveryEndFrame;
    uint16_t field322;
    uint16_t field324;
    uint16_t fallLandingWindowEndFrame;
    uint16_t queuedReactionAnimation;
    uint16_t retained342;
    uint32_t reactionAuxiliaryState;
    int16_t field330;
    int16_t field332;
    int8_t hitStunOverride;
    int8_t hitHeightClass;
    int8_t hitHeightClass2;
    int8_t reactionEventCount;
    uint32_t hitStateFlags;
    uint32_t hitFlags;
    uint16_t pairFollowupActionWord;
    uint16_t pairActionTriggerFrame;
    uint32_t pairContactPriority;
    uint32_t midFrameQueuedReactionActionWord;
    uint32_t endFrameQueuedReactionActionWord;
    uint8_t reactionRequestedMoveId;
    SHEN_BYTE retained369[3];
    const SHEN_BYTE *reactionProgramStart;
    const SHEN_BYTE *reactionProgramCounter;
    union {
        uint32_t retained374;
        const SHEN_BYTE *frameEventCursor;
    } u8;
    VFActionStorage action;
    VFActionStorage nextAction;
    VFActionStorage deferredPairAction;
    union {
        uint32_t retained384;
        VFActionStorage queuedAction;
    } u9;
    union {
        uint32_t cameraStateFlags;
        uint32_t hitStateFlags2;
    } u10;
    uint32_t temporaryHitFlags;
    uint32_t savedReactionStateFlags;
    union {
        SHEN_BYTE retained394[4];
        uint32_t previousHitStateFlags2;
    } u11;
    uint32_t motionFlags;
    uint32_t temporaryHitStateFlags;
    uint32_t field3ac;
    uint32_t latchedPairContactPriority;
    union {
        uint32_t retained3a8;
        uint32_t groundContactFlags;
    } u12;
    uint32_t contactDecisionMask;
    union {
        uint32_t retained3b0;
        uint32_t contactActionMask;
    } u13;
    union {
        uint32_t retained3b4;
        uint32_t contactPairPriorityCache;
    } u14;
    uint32_t counterReactionFlags;
    int16_t currentHp;
    int16_t maximumHp;
    float contactPoints[4];
    float field3ec;
    float field3f0;
    float field3f4;
    int8_t field3f8;
    uint8_t hitReactionAnimSelectFlags;
    int16_t hitPhaseWaitFrames;
    uint16_t hitStunFrames;
    uint16_t guardImpactAccum;
    uint8_t guardStat;
    int8_t guardLevel;
    SHEN_BYTE retained3e6[2];
    float forwardClearance;
    float backwardClearance;
    float rightClearance;
    float leftClearance;
    uint16_t hitStateHoldTimer;
    uint16_t knockbackFramesRemaining;
    uint16_t knockbackTotalFrames;
    uint16_t retained3fe;
    uint16_t hitTimeout;
    uint16_t actionPhaseFrameCounter;
    union {
        uint16_t retained404;
        int16_t hitReactionAnimId;
    } u15;
    uint16_t deferredReactionAnimation;
    union {
        SHEN_BYTE retained408[8];
        struct {
            float downedReferenceY;
            uint32_t retained40c;
        } u;
    } u16;
    uint16_t lastHitMoveId;
    uint16_t activeContactCount;
    union {
        SHEN_BYTE retained414[6];
        struct {
            uint16_t retained414Word;
            uint16_t lastProcessedHitMoveId;
            uint16_t retained418Word;
        } u;
    } u17;
    union {
        uint16_t contactProfileState;
        uint16_t field436;
    } u18;
    uint16_t field438;
    union {
        SHEN_BYTE retained41e[4];
        struct {
            uint16_t previousContactProfileState;
            uint16_t retained420;
        } u;
    } u19;
    uint16_t field43e;
    SHEN_BYTE retained424[0xc];
    float minimumGroundY;
    float predictedGroundLanding;
    float targetGroundY;
    float groundY;
    float contactRangeFrontMin;
    float contactRangeFrontMax;
    float contactRangeSideMin;
    float contactRangeSideMax;
    float contactRangeBackMin;
    float knockbackBaseParameter;
    float reactionTimer;
    float followupKnockbackAccelerationScale;
    uint16_t currentReactionAnimation;
    uint16_t temporaryAnimationId;
    uint16_t retained464;
    uint16_t hpRegenerationFrames;
    uint32_t pendingAnimationId;
    uint16_t currentAnimationEndFrame;
    uint16_t previousAnimationEndFrame;
    union {
        SHEN_BYTE retained470[8];
        struct {
            uint16_t pairReferenceFrame;
            uint16_t pairFrameOffset;
            int16_t deferredPairActionTriggerFrame;
            int8_t pairProcessedMask;
            SHEN_BYTE retained477;
        } u;
    } u20;
    uint16_t previousReactionAnimationId;
    union {
        uint16_t mirroredAnimationFrame;
        uint16_t motionTransitionFrame;
    } u21;
    Vector3 moveVelocity;
    Vector3 knockbackSlide;
    Vector3 pendingKnockback;
    Vector3 knockbackFrameDelta;
    union {
        SHEN_BYTE retained4ac[0xc];
        struct {
            float trackingSlideStepX;
            float trackingSlideStepZ;
            uint32_t retained4b4;
        } u;
    } u22;
    uint16_t inputFlags;
    uint16_t inputMask;
    uint16_t frameInputPressed;
    uint16_t inputPressed;
    VFInputHistoryEntry inputHistory[32];
    uint8_t reactionRingHead;
    uint8_t reactionRingTail;
    uint8_t reactionSlotPrimary;
    uint8_t reactionSlotSecondary;
    uint8_t reactionSlotCurrent;
    uint8_t selectedReactionSlot;
    uint8_t savedReactionQueueTail;
    SHEN_BYTE retained647;
    uint8_t rewindReactionQueueTail;
    uint8_t delayedReactionState;
    SHEN_BYTE retained64a[4];
    uint8_t delayedReactionStateActive;
    SHEN_BYTE retained64f;
    uint16_t delayedReactionTimer;
    uint16_t delayedReactionFramesRemaining;
    uint32_t retained654;
    const SHEN_BYTE *reactionResumeProgramCounter;
    const SHEN_BYTE *reactionVmProgramCounter;
    const SHEN_BYTE *rootReactionVmProgramCounter;
    uint16_t rootReactionDelayFrames;
    uint16_t scheduledReactionYaw;
    uint32_t retained668;
    const SHEN_BYTE *pendingAlternateRootReactionProgram;
    uint16_t alternateRootReactionMode;
    uint16_t retained672;
    const SHEN_BYTE *alternateRootReactionProgram;
    union {
        SHEN_BYTE retained678[0x1ac];
        struct {
            SHEN_BYTE retained678Prefix[0x1a9];
            int8_t reactionCounter;
            SHEN_BYTE retained822[2];
        } u;
    } u23;
    uint32_t reactionStateFlags;
    uint32_t inputAliasMaskA;
    uint32_t inputAliasMaskB;
    uint32_t retained830;
    uint32_t moveCategory;
    uint32_t contactMetadataFilter;
    uint32_t retained83c;
    uint8_t connectionMask;
    SHEN_BYTE retained841[3];
    Vector3 previousContactProbePositions[19];
    uint32_t contactProfileMasks[19];
    uint32_t contactMetadataMasks[19];
    uint32_t terrainCollisionFlags;
    uint32_t previousTerrainCollisionFlags;
    uint16_t retained9c8;
    int16_t terrainContactYaw;
    SHEN_BYTE retained9cc[0x20];
    float contactShake;
    float contactShakeHistory[4];
    SHEN_BYTE retaineda00[0x1f];
    uint8_t fighterRankId;
    uint8_t fighterIdAlt;
    union {
        SHEN_BYTE retaineda21[3];
        struct {
            uint8_t moveState;
            SHEN_BYTE retaineda22[2];
        } u;
    } u24;
    float effectorGroundOffsets[7];
    float effectorHeightBlend[7];
    uint32_t effectorEnemyMasks[7];
    union {
        uint32_t retaineda78;
        float headGroundDelta;
    } u25;
    uint32_t triggerMask;
    uint32_t triggerState;
    int16_t soundHpFloor;
    uint16_t groupHpFloor;
    uint16_t requiredFighterRank;
    int16_t fighterRankMin;
    int16_t fighterRankMax;
    int16_t cameraActiveTriggerFrames;
    int16_t cameraIdleTriggerFrames;
    int16_t cameraActiveCounterFrames;
    int16_t cameraIdleCounterFrames;
    int8_t hpTickPeriodFrames;
    int8_t retaineda97;
    union {
        int16_t priorityRank;
        struct {
            uint8_t priorityRankByte;
            uint8_t priorityRankFlags;
        } u;
    } u26;
    union {
        SHEN_BYTE retaineda9a[8];
        uint16_t pairFacingAngleStep;
        struct {
            SHEN_BYTE retaineda9aAnglePrefix[2];
            uint8_t moveAngleTableIndex;
            uint8_t moveAngleTableIndex2;
        } u;
        struct {
            SHEN_BYTE retaineda9aPrefix[4];
            uint8_t moveAnimationFlags;
            uint8_t previousMoveAnimationFlags;
            union {
                SHEN_BYTE retainedaa0[2];
                uint16_t previousCameraControlFlags;
            } u;
        } u1;
    } u27;
    uint8_t followupState;
    uint8_t forcedTurnState;
    union {
        SHEN_BYTE retainedaa4[0xc];
        Vector3 followTargetPosition;
    } u28;
    uint32_t fielda80;
    float fielda88;
    SHEN_BYTE retainedab8[0x40];
    int8_t facingQuadrantStep;
    uint8_t cachedQuadrant;
    uint8_t previousQuadrant;
    int8_t stageHitObjectIndex;
    SHEN_CONST VFContactVolumeRecord *contactVolumeRecords;
    uint16_t worldInputAngle;
    int16_t cameraRelativeInputAngle;
    int16_t targetRelativeInputAngle;
    int16_t defaultReactionAnimationId;
    int16_t defaultGuardAnimationId;
    int16_t defaultStanceAnimationId;
    union {
        SHEN_BYTE retainedb0c;
        uint8_t followupReactionMode;
    } u29;
    uint8_t pairedSlotIndex;
    uint8_t knockoutCount;
    union {
        int8_t secondaryTargetSlot;
        uint8_t pairedFighterId;
    } u30;
    union {
        Character *secondaryTargetCharacter;
        Character *pairedCharacterCache;
    } u31;
    union {
        FightingMotionWorkPrefix *secondaryTarget;
        FightingMotionWorkPrefix *pairedActor;
    } u32;
    FightingMotionWorkPrefix *damageSource;
};

uint32_t VFMA_GetRemainingFrames();
uint32_t VFMA_GetCharacterFightFlags(Character *character);
void *VFMA_GetActiveTaskData();
extern uint8_t g_bIsFighting;
int32_t VFMA_GetFightState();
void SCN_GetIsFighting(ScenarioContext *context, void *params);
FightingMotionWorkPrefix *FGTM_GetWork(Character *character);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
struct VFAIInputSequence {
    uint8_t sectorCode[10];
    uint8_t holdFrames[10];
};
struct VFActionDescriptor {
    uint8_t opcode;
    uint8_t index;
    uint8_t resolve;
    uint8_t state;
    SHEN_BYTE parameters[4];
};
typedef struct VFActionWord VFActionStorage;

struct VFReactionStateStackEntry {
    VFActionDescriptor *savedProgramCounter;
    int32_t savedInputScanCounter;
    uint32_t skipPriorityRestore;
    uint16_t savedInputPressed;
    uint16_t savedInputMask;
    uint16_t savedLastInputMask;
    uint16_t savedWindowAllowedMask;
    uint16_t savedWindowFramesRemaining;
    uint8_t savedInputHistoryIndex;
    SHEN_BYTE reserved;
};

enum SHEN_ENUM_CLASS VFReactResponse SHEN_ENUM_BASE(uint8_t) {
    VFReactResponse_Continue = 0,
    VFReactResponse_YieldToCaller = 1,
    Custom2 = 2,
    PopState = 3,
    ContinuePriorityScan = 4,
    CheckPriorityWindow = 5,
    EndAndResetChain = 6,
    VFReactResponse_End = 7,
    Custom8 = 8,
    Custom9 = 9,
    Custom10 = 10
};
enum VFStateMachineResult { Finished = 1, VFStateMachineResult_YieldToCaller = 0x7f };
#define FMWP_U u.
#define FMWP_U1
#define FMWP_U10
#define FMWP_U12
#define FMWP_U13
#define FMWP_U15
#define FMWP_U18 u18.
#define FMWP_U2 u2.
#define FMWP_U20_U
#define FMWP_U3
#define FMWP_U30
#define FMWP_U32
#define FMWP_U4
#define FMWP_U6
#define FMWP_U7_U
#define FMW_U1 u1.
#define FMW_U12 u12.
#define FMW_U13 u13.
#define FMW_U3_U u3.u.
#define FMW_U4 u4.
#define FMW_U5 u5.
#define FMW_U6 u6.
#define FMW_U7 u7.
struct FightingMotionWork {
    uint8_t slotIndex;
    int8_t targetSlotIndex;
    uint16_t fightStyleIndex;
    uint32_t moveFlags;
    uint32_t stateFlags;
    Character *character;
    Character *targetingCharacter;
    MotionInformationWork *motion;
    VFMAData *game;
    VFSlotRuntimeState *slot;
    union {
        FightingMotionWork *targetActor;
        FightingMotionWork *target;
    } u1;
    union {
        FightingMotionWork *hitSourceActor;
        FightingMotionWork *secondActor;
    } u;
    const SHEN_BYTE *reactionScriptBase;
    const SHEN_BYTE *aiInputSequences;
    const SHEN_BYTE *aiProfile;
    const SHEN_BYTE *contactProfile;
    const SHEN_BYTE *animationTable;
    const SHEN_BYTE *aiCommandTable;
    Vector3 position;
    Vector3 moveDelta;
    Vector3 relativeMoveDelta;
    Vector3 separation;
    Vector3 pairAnchor;
    Vector3 contactProbePositions[10];
    union {
        Vector3 contactCurrentPosition;
        Vector3 collisionCandidatePosition;
    } u2;
    Vector3 lowerSpinePosition;
    Vector3 headAttachmentPosition;
    Vector3 rightFootEndPosition;
    Vector3 leftFootEndPosition;
    Vector3 rightWristPosition;
    Vector3 leftWristPosition;
    Vector3 previousContactPosition;
    Vector3 trackedHitPosition;
    uint16_t facingAngle;
    uint16_t previousFacingAngle;
    uint16_t facingYaw;
    uint16_t temporaryFacingAngle;
    uint16_t contactAngles[8];
    uint16_t moveFacingLimit;
    uint16_t trackedContactAngle;
    int16_t airAngle;
    uint16_t airTiltAngle;
    Matrix4x4 lowerSpineTransform;
    Matrix4x4 rightWristTransform;
    Matrix4x4 leftWristTransform;
    Vector3 guardProbeWorldPosition;
    Vector3 guardProbeWorldDirection;
    int16_t angles[2];
    int32_t reserved294;
    float forwardX;
    float forwardZ;
    float knockbackStrength;
    float animationScale;
    float scale;
    float inverseScale;
    float timeScale;
    float knockbackAcceleration;
    uint8_t hitPhase;
    SHEN_BYTE reserved2b9;
    uint16_t queuedReactionEvent;
    VFActionStorage previousAction;
    VFActionStorage previousQueuedAction;
    int8_t reactionWindowPhase;
    SHEN_BYTE reserved2d1;
    uint16_t reactionStateId;
    int16_t reactionAnimationEndFrame;
    int16_t postReactionAnimationId;
    uint16_t attackWindowEndFrame;
    uint16_t reactionMidFrame;
    uint16_t reactionEndFrame;
    uint16_t fallLandingWindowStartFrame;
    int8_t reactionMotionRestartMode;
    int8_t field2e1;
    uint16_t facingAngleStep;
    uint16_t previousHitStateFlags;
    uint16_t knockbackAnimationStartParameter;
    uint16_t knockbackAnimationEndFrame;
    uint16_t trackingSlideStartFrame;
    float knockbackReactionTime;
    uint8_t moveId;
    uint8_t guardState;
    uint8_t hitDamage;
    int8_t hitAttributeFlags;
    float attackReach;
    uint16_t hitParameter;
    uint16_t hitDirectionAngle;
    float hitReactionScaleX;
    float hitReactionScaleZ;
    SHEN_CONST VFReactionEventEntry *reactionEventTable;
    int16_t skipAlignment;
    uint16_t reactionState02EndFrame;
    int16_t field314;
    uint8_t hitGuardType;
    int8_t reserved317;
    uint32_t stateFlags2;
    uint32_t counterReactionAnimationId;
    uint16_t midairRecoveryEndFrame;
    int16_t field322;
    uint16_t field324;
    uint16_t fallLandingWindowEndFrame;
    uint16_t queuedReactionAnimationId;
    uint16_t knockbackAnimationId;
    int32_t field32c;
    int16_t field330;
    int16_t field332;
    int8_t hitStunOverride;
    int8_t hitHeightClass;
    int8_t hitHeightClass2;
    int8_t reactionEventCount;
    uint32_t hitFlags;
    uint32_t hitStateFlags;
    union {
        uint32_t pairFollowupAction;
        struct {
            int16_t pairFollowupActionWord;
            int16_t pairActionTriggerFrame;
        } u;
    } u3;
    int32_t pairContactPriority;
    union {
        int32_t midFrameQueuedReactionAction;
        int32_t midFrameQueuedReactionActionWord;
    } u4;
    union {
        uint32_t endFrameQueuedReactionAction;
        uint32_t endFrameQueuedReactionActionWord;
    } u5;
    uint8_t reactionRequestedMoveId;
    int8_t reserved351;
    uint16_t pairPriorityAnimationFrame;
    void *reactionProgramStart;
    void *reactionProgram;
    void *reactionProgramCounter;
    VFActionStorage action;
    VFActionStorage nextAction;
    VFActionStorage deferredPairAction;
    VFActionStorage queuedAction;
    uint32_t hitStateFlags2;
    uint32_t savedReactionStateFlags;
    uint32_t previousHitStateFlags2;
    int32_t field39c;
    uint32_t motionFlags;
    uint32_t temporaryHitFlags;
    int32_t temporaryHitStateFlags;
    uint32_t field340;
    uint32_t previousMotionFlags;
    int32_t groundContactFlags;
    uint32_t contactDecisionMask;
    uint32_t contactActionMask;
    uint32_t latchedPairContactPriority;
    uint32_t counterReactionFlags;
    int16_t currentHp;
    int16_t maximumHp;
    union {
        float contactPoints[8];
        float contactDistances[6];
    } u6;
    float field3ec;
    float field3f0;
    float field3f4;
    int8_t field3f8;
    int8_t hitReactionAnimSelectFlags;
    int16_t hitPhaseWaitFrames;
    uint16_t hitStunFrames;
    uint16_t guardImpactAccum;
    int8_t guardStat;
    int8_t guardLevel;
    int16_t reserved402;
    float forwardClearance;
    float backwardClearance;
    float rightClearance;
    float leftClearance;
    uint16_t hitStateHoldTimer;
    int16_t knockbackFramesRemaining;
    uint16_t knockbackTotalFrames;
    uint16_t reserved41a;
    uint16_t hitTimeout;
    uint16_t actionPhaseFrameCounter;
    int16_t hitReactionAnimId;
    uint16_t queuedKnockbackReactionAnimId;
    float downedReferenceY;
    int32_t reserved428;
    uint16_t lastHitMoveId;
    uint16_t activeContactCount;
    uint16_t ignoredHitCount;
    uint16_t lastProcessedHitMoveId;
    int8_t knockbackUnknown;
    int8_t knockbackPhase;
    union {
        uint16_t field436;
        uint16_t contactProfileState;
    } u18;
    union {
        uint16_t field438;
        uint16_t field3cc;
    } u7;
    SHEN_BYTE reserved43a[4];
    union {
        uint16_t field43e;
        uint16_t field3d2;
    } u8;
    SHEN_BYTE reserved440[12];
    float minimumGroundY;
    float predictedGroundLanding;
    float targetGroundY;
    float groundY;
    float contactRangeFrontMin;
    float contactRangeFrontMax;
    float contactRangeSideMin;
    float contactRangeSideMax;
    float contactRangeBackMin;
    float knockbackBaseParameter;
    float reactionTimer;
    float followupKnockbackAccelerationScale;
    uint16_t currentReactionAnimation;
    uint16_t temporaryAnimationId;
    uint16_t previousAnimationId;
    uint16_t hpRegenerationFrames;
    uint32_t pendingAnimationId;
    uint16_t currentAnimationEndFrame;
    uint16_t temporaryAnimationParameter;
    uint16_t pairReferenceFrame;
    uint16_t pairFrameOffset;
    int16_t deferredPairActionTriggerFrame;
    int8_t pairProcessedMask;
    int8_t reserved493;
    uint16_t previousReactionAnimationId;
    uint16_t previousAnimationEndFrame;
    Vector3 moveVelocity;
    float knockbackSlideX;
    float knockbackAccelerationBias;
    float knockbackSlideZ;
    Vector3 pendingKnockback;
    Vector3 knockbackFrameDelta;
    float trackingSlideStepX;
    float trackingSlideStepZ;
    int32_t reactionOverrideActive;
    uint16_t inputFlags;
    int16_t inputMask;
    uint16_t frameInputPressed;
    uint16_t inputPressed;
    VFInputHistoryEntry inputHistory[32];
    uint8_t reactionRingHead;
    int8_t reactionRingTail;
    union {
        struct {
            uint8_t stopSlotIndex;
            int8_t priorityIndex;
        } u;
        struct {
            uint8_t stopSlotIndex;
            int8_t priorityIndex;
        } scan;
        struct {
            uint8_t primary;
            int8_t secondary;
        } slots;
    } u9;
    uint8_t reactionSlotCurrent;
    uint8_t selectedReactionSlot;
    uint8_t savedReactionQueueTail;
    uint8_t otherPriorityFlags;
    uint8_t deferredPriorityPending;
    uint8_t rewindReactionQueueTail;
    int16_t field66a;
    int16_t field66c;
    int8_t delayedReactionStateActive;
    int8_t reserved66f;
    uint16_t delayedReactionTimer;
    uint16_t delayedReactionFramesRemaining;
    SHEN_BYTE reserved674[4];
    VFActionDescriptor *reactionResumeProgramCounter;
    VFActionDescriptor *reactionVmProgramCounter;
    VFActionDescriptor *rootReactionVmProgramCounter;
    int16_t rootReactionDelayFrames;
    int16_t scheduledReactionYaw;
    int16_t alternateRootReactionDelayFrames;
    int16_t reserved69e;
    VFActionDescriptor *pendingAlternateRootReactionProgram;
    int16_t rootReactionModeFlags;
    SHEN_BYTE reserved6aa[2];
    VFActionDescriptor *alternateRootReactionProgram;
    int8_t reactionStateStackDepth;
    uint8_t inputHistoryIndex;
    int16_t functionReactionSlotIndex;
    uint16_t lastInputMaskSnapshot;
    int16_t reserved6be;
    uint32_t inputScanCounter;
    uint32_t field6c4;
    SHEN_BYTE reserved6c8[4];
    uint16_t releasedInputMask;
    uint16_t currentReactionFlagFilter;
    uint16_t previousReactionFlagFilter;
    uint16_t inputWindowFramesRemaining;
    uint16_t inputWindowAllowedMask;
    uint16_t reserved6d6;
    VFReactionStateStackEntry reactionStateStack[16];
    uint32_t reactionConditionFlags;
    int32_t reserved8dc;
    int8_t reactionChainFrames;
    int8_t reactionCounters[7];
    int32_t reactionStateFlags;
    uint32_t inputAliasMaskA;
    int32_t inputAliasMaskB;
    uint32_t field8f4;
    int32_t moveCategory;
    uint32_t contactMetadataFilter;
    int32_t connectionResultMetadata;
    int8_t connectionMask;
    int8_t terrainCollisionLatched;
    int16_t reserved906;
    Vector3 previousContactProbePositions[10];
    uint32_t contactProfileMasks[10];
    uint32_t collisionHitFlags;
    int16_t reserved9ac;
    uint16_t field9ae;
    float contactShakeAverage;
    float contactShakeHistory[4];
    SHEN_BYTE reserved9c4[8];
    int32_t hitOutcome;
    int32_t reserved9d0;
    float hitPowerScale;
    float temporaryKnockback;
    float hitImpulseMagnitude;
    uint16_t knockbackAngle;
    int8_t suppressKnockback;
    uint8_t fighterRankId;
    uint8_t fighterIdAlt;
    uint8_t fighterIdAlt2;
    uint8_t fighterIdAlt3;
    int8_t moveState;
    uint8_t linkFlags;
    SHEN_BYTE reserved9e9[3];
    float effectorGroundOffsets[7];
    float effectorHeightBlend[7];
    uint32_t effectorEnemyMasks[7];
    float headGroundDelta;
    float copiedGroundDelta;
    uint32_t triggerMask;
    uint32_t triggerState;
    int16_t soundHpFloor;
    uint16_t groupHpFloor;
    uint16_t requiredFighterRank;
    int16_t fighterRankMin;
    int16_t fighterRankMax;
    int16_t cameraActiveTriggerFrames;
    int16_t cameraIdleTriggerFrames;
    int16_t cameraActiveCounterFrames;
    int16_t cameraIdleCounterFrames;
    int8_t hpTickPeriodFrames;
    int8_t fielda63;
    union {
        int16_t priorityRankWord;
        struct {
            uint8_t priorityRank;
            uint8_t priorityRankFlags;
        } u;
    } u10;
    uint16_t moveFacingAngle;
    int8_t moveAngleTableIndex;
    int8_t moveAngleTableIndex2;
    uint8_t moveAnimationFlags;
    int8_t previousMoveAnimationFlags;
    uint16_t previousCameraControlFlags;
    uint8_t followupState;
    int8_t forcedTurnState;
    Vector3 followTargetPosition;
    union {
        int32_t field96c;
        int32_t fielda80;
    } u11;
    union {
        float field970;
        float fielda88;
    } u12;
    int8_t facingQuadrantPath[64];
    int8_t facingQuadrantStep;
    int8_t cachedQuadrant;
    int8_t previousQuadrant;
    int8_t stageHitObjectIndex;
    SHEN_CONST VFContactVolumeRecord *contactVolumeRecords;
    uint16_t cameraAngle;
    int16_t cameraYaw;
    uint16_t cameraAngleOffset;
    int16_t defaultReactionAnimationId;
    int16_t defaultGuardAnimationId;
    int16_t defaultStanceAnimationId;
    uint8_t reactionQueuePhase;
    int8_t pairedSlotIndex;
    uint8_t knockoutCount;
    uint8_t pairedFighterId;
    union {
        Character *pairedCharacter;
        Character *pairedCharacterCache;
    } u13;
    FightingMotionWork *pairedActor;
    FightingMotionWork *pairedFighter;
    Character *savedNestedActorCharacter;
};
#define VFSRS_U u.
#define VFSRS_U1 u1.
#define VFSRS_U2 u2.
#define VFSRS_U3 u3.
#define VFSRS_U4_U u4.u.
struct VFSlotRuntimeState {
    SHEN_BYTE reserved00[4];
    FightingMotionWork *actor;
    SHEN_BYTE reserved10[4];
    float assistWindowDefault;
    float assistWindowGuard;
    int16_t assistAngleLimit;
    union {
        int16_t word22;
        uint16_t word16;
    } u;
    int16_t specialTimerInitial;
    int16_t phaseArgumentInitial;
    uint8_t phaseConfig[14];
    SHEN_BYTE reserved36[2];
    float assistWindowCurrent;
    uint32_t aiFlags;
    int16_t healthDifferences[6];
    SHEN_BYTE reserved4c[4];
    uint8_t field50;
    SHEN_BYTE reserved51[3];
    union {
        uint8_t byte54;
        uint8_t random0;
    } u1;
    union {
        uint8_t byte55;
        uint8_t random1;
    } u2;
    union {
        uint16_t word56;
        struct {
            uint8_t random2;
            uint8_t random3;
        } u;
    } u3;
    SHEN_BYTE reserved58[2];
    uint8_t slotIndex;
    int8_t actorIndex;
    union {
        struct {
            uint8_t unknown5c;
            uint8_t unknown5d[4];
            uint8_t currentUpdateIndex;
            uint8_t previousUpdateIndex;
            SHEN_BYTE reserved63;
            uint16_t facingAngleDifferences[6];
            SHEN_BYTE reserved70[4];
            uint8_t currentHpRegenerationPhase;
            uint8_t aiCommand;
            uint8_t aiInputStep;
            uint8_t unknown77;
            uint16_t aiInputWait;
            uint16_t savedInputFlags;
            uint16_t reactionAnimationHistory[4];
            uint16_t rankHistory[3];
            uint16_t downedFrames;
            uint16_t repeatedReactionAnimation;
            uint8_t repeatedRankCount;
            uint8_t reactionAnimationHistoryIndex;
            uint8_t rankHistoryIndex;
            SHEN_BYTE reserved91[9];
            uint8_t field9a;
            int8_t reserved9b;
            uint8_t byte9c;
            SHEN_BYTE reserved9d[3];
            uint16_t framesRemaining;
            uint16_t fielda2;
            int32_t fielda4;
            uint16_t fielda8;
            uint8_t byteaa;
            uint8_t unknownab;
            int16_t currentStageHitResponseFrames;
            uint16_t hpPhaseIncrement;
            uint16_t wordb0;
            uint16_t fieldb2;
            uint16_t currentForcedReactionFrames;
            int8_t fieldb6;
            uint8_t fieldb7;
            uint8_t byteb8;
            uint8_t byteb9;
            uint8_t unknownba[4];
            SHEN_BYTE reservedbe[2];
        } u;
        struct {
            SHEN_BYTE retained00[0x18];
            int8_t currentHpRegenerationPhase;
            SHEN_BYTE retained19[0x39];
            uint16_t hpPhaseIncrement;
            SHEN_BYTE retained54[0xc];
        } runtime;
    } u4;
};

#define VFES_U u.
struct VFEnemySlot {
    Character *character;
    void *motion;
    VFFormationGroup *wave;
    Vector3 position;
    int16_t accumulatedYaw;
    SHEN_BYTE retained01a[2];
    int8_t quadrant;
    uint8_t state;
    int16_t tickFrames;
    uint8_t teamId;
    uint8_t isRunning;
    int16_t retained022;
    uint32_t savedConfigFlags;
    float unknown028;
    uint32_t renderMode;
    uint32_t savedActiveFlag;
    uint32_t savedLightMask;
    uint32_t savedVisibleFlag;
    uint8_t registryIndex;
    uint8_t unknown03d;
    uint8_t battleIndex;
    SHEN_BYTE retained03f;
    FightingMotionWork *fighter;
    SHEN_BYTE retained044[4];
    uint32_t triggerFlags;
    uint32_t activeMask;
    uint32_t effectorEnemyMasks[7];
    float effectorGroundOffsets[7];
    union {
        SHEN_BYTE retained088[0x1c];
        float effectorHeightBlend[7];
    } u;
    uint8_t effectorOffsetActive[7];
    uint8_t activityCounter;
    union {
        float boundsStart;
        struct {
            int16_t facingAngle;
            int16_t retained0ae;
        } u;
    } u1;
    float unknown0b0;
    float unknown0b4;
    float unknown0b8;
    float unknown0bc;
    float unknown0c0;
    float boundsEnd;
    float axisDirty;
    int8_t shouldSetPosition;
    int8_t modelSlotIndex;
    SHEN_BYTE stateTail[2];
    void *model;
};
struct VFFightStage {
    VFEnemySlot *enemySlots;
    VFFormationGroup *formations;
    VFAreaMask *areaMasks;
    VFAnchor *anchors;
    uint8_t maxEnemies;
    uint8_t enemyCount;
    uint8_t areaMaskCount;
    uint8_t unknown013;
    void *styles[64];
    Vector3 ringBoundary;
    int32_t accumulatedHp;
    Vector3 battleCenter;
    uint8_t useCenterBias;
    uint8_t enemySlotCount;
    uint8_t formationCount[2];
    uint8_t readyEnemySlots[2];
    uint8_t activeFightersByTeam[2];
    uint8_t aliveByTeam[2];
    uint8_t cooldownByTeam[2];
    uint8_t inactiveByTeam[2];
    uint8_t teamRespawnTimer[2];
    SHEN_BYTE tail[4];
};
#define VFMADP_U
#define VFMAD_U u.
#define VFMAD_U1 u1.
struct VFMAData {
    shen_name name;
    Task *task;
    Task *collisionTask;
    Task *gameInfoTask;
    Task *packTask;
    uint32_t flags;
    uint32_t extraValue;
    uint32_t playerFlags;
    int32_t state;
    uint32_t frameCount;
    uint32_t activeBattleFrames;
    uint32_t runtimeTicks;
    int32_t hpDerivedTimer;
    int32_t delayTimer;
    float knockbackAmount;
    uint32_t gameFlags;
    uint32_t guardEffectTimer;
    uint8_t hitStopFrames;
    uint8_t battleType;
    uint16_t unknown5a;
    float knockbackGravityScale;
    float knockbackDragScale;
    float knockbackSlideDragScale;
    int32_t field68;
    float field6c;
    float field70;
    float playerReactionCameraScale;
    float playerAssistScale;
    Character *playerCharacter;
    int8_t playerSlot;
    int8_t primaryTargetSlot;
    uint8_t remainingEnemies;
    int8_t enemyRanks[6];
    SHEN_BYTE reserved91[2];
    int8_t engagedEnemies;
    SHEN_BYTE reserved94[8];
    Character *characters[6];
    SHEN_BYTE reservedd0[8];
    struct {
        VFEnemySlot *groups[8];
        VFFormationGroup *waves[8];
    } battleMeta;
    uint32_t field160;
    FightingMotionWork *actors[6];
    SHEN_BYTE reserved198[8];
    VFSlotRuntimeState *slotRuntime[6];
    SHEN_BYTE reserved1d8[8];
    void *collisionData;
    BTPKTaskData *packData;
    union {
        PadCaptureEntry *padCapture;
        PadCaptureEntry *padCaptureEntry;
    } u;
    void *inputBuffer;
    SHEN_BYTE reserved208[0x20];
    uint32_t guardEffectSeconds;
    uint8_t slotContactMisc[12];
    uint8_t slotHpPoolMode[6];
    SHEN_BYTE reserved23e[2];
    union {
        uint8_t slotTeamId[6];
        uint8_t slotState[6];
    } u1;
    SHEN_BYTE reserved246[0x1c];
    uint8_t maxActiveEnemies;
    SHEN_BYTE reserved263[5];
    int32_t soundSlots[6];
    SHEN_BYTE reserved280[8];
    float soundContactThreshold;
    uint16_t soundTimer;
    uint16_t soundResetTimer;
    int8_t soundFlag;
    int8_t soundFrames;
    uint8_t soundSlotOrder[8];
    uint8_t actorIndex;
    uint8_t soundSlotState[6];
    SHEN_BYTE reserved2a1[10];
    uint8_t inputLockOnStart;
    int8_t cameraTargetToggled;
    uint8_t previousDefeatedEnemies;
    SHEN_BYTE reserved2ae[2];
    Character *primaryCameraTarget;
    Character *secondaryCameraTarget;
    SHEN_BYTE reserved2c0[0x10];
    uint8_t field2d0;
    SHEN_BYTE reserved2d1[0x0f];
    float ringBoundary[3];
    union {
        uint32_t field2ec;
        float savedFilmExtent;
    } u2;
    uint8_t reactionTypeIndex;
    int8_t voiceCodeIndex;
    int16_t voiceDelay;
    uint16_t timer6;
    int16_t reserved2f6;
    int8_t otherOne;
    uint8_t helpIconId;
    SHEN_BYTE reserved21e[2];
    uint8_t timer2;
    int8_t defeatedEnemies;
    int16_t skillTable[128];
    int16_t runtimeSkills[128];
    uint16_t runningFrames;
    uint16_t runningCooldownFrames;
    uint16_t comboTimer;
    int16_t partyFacingAngle;
    int16_t partyFacingFrames;
    uint16_t cooldownSequenceFrames;
    SHEN_BYTE reserved50a[2];
};
#pragma pack(pop)

uint32_t VFMA_GetRemainingFrames();
uint32_t VFMA_GetCharacterFightFlags(Character *character);
void VFMA_SetFieldOfViewForSearchOrClear(uint8_t mode);
void *VFMA_GetActiveTaskData();
FightingMotionWork *FGTM_GetWork(Character *character);
extern VFFightStage *g_pFightStage;
struct VFRegistryEntry {
    Character *character;
    int8_t slot;
    SHEN_BYTE retained05[3];
    float health;
};

extern SHEN_ARRAY(VFRegistryEntry, 16, g_vfFightRegistry);
extern uint16_t g_vfPostBtlWaitFrms;
extern uint8_t g_vfHitObjectHandled;
VFMAData *VFMA_GetWork();
int32_t shenQueryFightTaskOrRegistryValue(Character *character);
float vfGetCharacterHealthRatio(Character *character);
extern uint8_t g_bIsFighting;
int32_t VFMA_GetFightState();
#endif

#endif
