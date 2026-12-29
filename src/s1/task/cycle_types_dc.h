#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CYCLE_TYPES_HPP)
#define SHENMUE_S1_TASK_CYCLE_TYPES_HPP

#include "shenmue_dc.h"
#include "common/math_dc.h"
#include "common/types_dc.h"
#include "s1/task/cycle_program_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

typedef Character CHAR_t;

#pragma pack(push, 1)
enum CycleOpcode SHEN_ENUM_BASE(uint16_t) {
#define CYCLE_OPCODE(value, name, size) CycleOpcode_##name = value,
#include "s1/task/cycle_opcodes_dc.def"
#undef CYCLE_OPCODE
    CycleOpcode_EnumEnd
};

enum CycleMoveObjPhase SHEN_ENUM_BASE(uint32_t) {
    CycleMoveObjPhase_Uninitialized = 0x0,
    CycleMoveObjPhase_BeginPath = 0x1,
    CycleMoveObjPhase_SetIdleAnim = 0x2,
    CycleMoveObjPhase_SnapToAnchor = 0x3,
    CycleMoveObjPhase_ProcessSubcommands = 0x4,
    CycleMoveObjPhase_ProcessSubcommandsActive = 0x5,
    CycleMoveObjPhase_ProcessSubcommandsEnd = 0x6,
    CycleMoveObjPhase_EndSubcommands = 0x7,
    CycleMoveObjPhase_CalcReturnAnchor = 0x8,
    CycleMoveObjPhase_SetReturnArea = 0x9,
    CycleMoveObjPhase_BeginReturnPath = 0xA,
    CycleMoveObjPhase_Finished = 0xB,
    CycleMoveObjPhase_ResumePath = 0xC
};

enum CycleFlags SHEN_ENUM_BASE(uint32_t) {
    CycleFlag_CheckMapIntersections = 0x1,
    CycleFlag_CheckForwardIntersectionRay = 0x2,
    CycleFlag_CheckPlayerTurningBox = 0x4,
    CycleFlag_CheckMoveObjectGeometry = 0x8,
    CycleFlag_SkipMoveObjectSteeringTest = CycleFlag_CheckMoveObjectGeometry,
    CycleFlag_CheckActorClasses0To3 = 0x10,
    CycleFlag_CheckActorClasses4To7 = 0x20,
    CycleFlag_CheckMoveObjectRuntimeActors = 0x40,
    CycleFlag_CheckStaticSteeringVolumes = 0x80,
    CycleFlag_CheckPredictiveActorCorridor = 0x100
};

enum CycleSteeringState SHEN_ENUM_BASE(uint8_t) {
    CycleSteerState_Invalid = 0x0,
    CycleSteerState_Normal = 0x1,
    CycleSteerState_TargetReached = 0x2,
    CycleSteerState_ForceWait = 0x3,
    CycleSteerState_PreTurnWait = 0x4,
    CycleSteerState_RequestTurn = 0x5,
    CycleSteerState_BlockedForward = 0x6,
    CycleSteerState_BlockedOther = 0x7,
    CycleSteerState_YawCorrecting = 0x8,
    CycleSteerState_ReversePause = 0x9
};

enum CycleSteeringCommand SHEN_ENUM_BASE(uint8_t) {
    CycleSteerCmd_None = 0x0,
    CycleSteerCmd_Resume = 0x1,
    CycleSteerCmd_ToggleReversePath = 0x2,
    CycleSteerCmd_ForceForwardPath = 0x3,
    CycleSteerCmd_BlockedOther = 0x4,
    CycleSteerCmd_YawCorrect = 0x5
};

#if SHENMUE_IS_DEMO
#define kTrialCycleProgramKind ((shen_name)(SHEN_NAME4('P', 'R', 'G', '0')))
extern uint32_t g_trialCycleRandomSeed;
#endif

struct MobjData {
    int32_t currentBranchOfs;
    shen_name obj_id;
    uint32_t programIdSuffix;
    float motionRadiusTimingScalar;
    float steeringBodyHalfWidth;
    float steeringBodyHalfDepth;
    float motionScalar18;
    float motionScalar1C;
    uint32_t reserved20;
    uint32_t reserved24;
    uint32_t cycleClassCode;
    uint32_t configWord2C;
    uint32_t anchorGroupCode;
    uint32_t reserved34;
    uint32_t motionVariantCode;
    uint16_t packedMotionParams[4];
    uint8_t reserved44[48];
    uint32_t conditionCount;
    int32_t conditionsStartOffset;
    uint16_t motionParamIds[32];
    int32_t timetableOffsets[16];
};
uint32_t ProgramClassCode(const MobjData *program);
uint16_t ProgramMotionId(const MobjData *program, size_t index);
float ProgramPlaybackRate(const MobjData *program);








struct CycleTimetableRow {
    int32_t timeOrEndMarker;
    int32_t commandStreamOffset;
};

struct CycleMoveObjCommand {
    uint32_t opcode;
    uint32_t chairGroupId;
    int32_t time;
    uint32_t subcommandCount;
};


#if SHENMUE_IS_DC && SHENMUE_IS_S1
typedef struct CycleFlagBits {
    uint32_t reserved31 : 1;
    uint32_t steerMapFacing : 1;
    uint32_t reserved0 : 30;
} CycleFlagBits;


struct MobjCycle {
    MobjData *moveConfig;
    CycleOpcode currentOpcode;
    uint16_t activeAnimId;
    int32_t humansIdx;
    shen_name areaID;
    int32_t loadQueueDisposition;
    uint32_t modeValue;
    float pathMoveSpeed;
    int32_t motionBlendFrames;
    float pathSegmentProgress;
    Vector3 pos;
    Vector3 moveTargetPos;
    Vector3 currentWaypointPos;
    float workFloat4C;
    float pathSegmentDistanceOrWork;
    int16_t desiredPathYaw;
    int16_t moveTargetYaw;
    float animMoveSpeedScale;
    float baseMoveSpeed;
    Vector3 *pathPoints;
    uint16_t pathPointCount;
    int16_t pathPointIndex;
    char *cycleCommandPtr;
    Character *obj;
    MotionInformationWork *mot;
    uint32_t xmResumeState;
    SHEN_BYTE retained74[4];
    uint32_t steeringWaitFrames;
    union {
        uint32_t retained7c;
        MobjCycle *trackedMobj;
    } u;
    union {
        SHEN_BYTE retained80[0xc];
        struct {
            uint32_t talkReserved80;
            uint16_t talkMoveFlags;
            int16_t talkMoveAvoidanceState;
            uint32_t talkMoveAvoidanceFrames;
        } u;
        struct {
            SHEN_BYTE doorReserved80[8];
            int32_t doorRequestSlot;
        } u1;
    } u1;
    PackSlot *filename;
    int32_t scriptContextValue;
    TaggedPayload *taggedPayloadList;
    CycleMoveObjectRuntime *moveObjRuntime;
    void *loadedBinHandle;
    float cameraSortDistanceSq;
    const uint32_t *activeCommandRecord;
    int32_t linkedCycleState;
    union {
        const uint32_t *entryStateCommand;
        int32_t savedTransitionOpcode;
        uint32_t stairPackedAnimIds;
    } u2;
    union {
        SHEN_BYTE retainedb0[0x18];
        struct {
            SHEN_BYTE mnrbRetainedB0[0x14];
            float morsMotionCursor;
        } u;
        struct {
            SHEN_BYTE umbrellaReservedB0[4];
            Vector3 umbrellaReleaseAnkle;
            SHEN_BYTE umbrellaReservedC0[8];
        } u1;
        Vector3 vehicleShadowScale;
        struct {
            SHEN_BYTE vehicleTargetReserved[0x10];
            float vehicleTargetX;
            float vehicleTargetZ;
        } u2;
        struct {
            int32_t stairGuideEntryId;
            SHEN_BYTE stairRetainedB4[4];
            float stairCommandWork;
            int32_t stairStage;
            float stairProbeTravel;
            uint32_t stairRetainedC4;
        } u3;
        struct {
            int32_t transitionYawDelta;
            uint32_t transitionAnimation;
            Vector3 transitionPositionDelta;
            uint32_t radiusWaitAnimation;
        } u4;
        struct CycleVehicleReleaseState {
            const uint32_t *vehiclePathCommand;
            uint32_t foundExistingMoveObjRuntime;
            CycleMoveObjectRuntime *releasedMoveObjRuntime;
            uint32_t vehicleMountWalking;
            SHEN_CONST BikeMoveObjectToken *bikeToken;
            int32_t savedVehicleYaw;
        } u5;
    } u3;
    int32_t morsRequest;
    int32_t scheduledTriggerTime;
    union {
        int32_t morsAuxOffsetOrState;
        MobjCycle *morsLinkedOwner;
    } u4;
    uint32_t morsCommandStatus;
    SHEN_CONST MnrbUseCommand *morsCommandArg;
    MnrbRuntimeEntry *morsEntry;
    uint32_t morsDeadlineTime;
    union {
        MnrbReservation *morsReservation;
        MobjCycle *morsServedClient;
    } u5;
    union {
        SHEN_BYTE retainede8[4];
        uint32_t morsClientState;
    } u6;
    const uint32_t *secondaryCommand;
    uint32_t currentAnimToken;
    union {
        int32_t morsPrimaryProgress;
        int32_t selectedMotionToken;
    } u7;
    uint32_t animStateMode;
    int32_t moveObjBaseYaw;
    int32_t morsSecondaryProgress;
    int32_t motnCycleState;
    float motnCycleBlend;
    int32_t motnCycleYawDelta;
    CycleMoveObjPhase moveObjPhase;
    int32_t linkedCycleEndTime;
    const uint32_t *moveObjCommand;
    uint32_t moveObjSubcommandCount;
    uint32_t moveObjSubcommandIndex;
    float dist;
    float range;
    SHEN_BYTE retained12c[8];
    char *branchResumeCommandPtr;
    float steeringHalfWidth;
    float steeringHalfDepth;
    float moveObjSpeedParam;
    float approachStartSpeed;
    uint8_t bikeSteeringState;
    int8_t proximityGroup;
    SHEN_BYTE retained14a;
    uint8_t modelState;
    int8_t motnSteeringActive;
    int8_t groundTransformMode;
    CycleOpcode savedCycleOpcode;
    union {
        uint32_t moveObjActivationPending;
        uint32_t cycleObjectId;
    } u8;
    int32_t environmentSoundBanks[2];
    uint32_t flags;
    uint32_t previousFlags;
    uint32_t steeringCollisionResult;
    Vector3 steeringTarget;
    int16_t steeringTargetYaw;
    uint16_t requestedAnimation;
    uint32_t steeringBlockedFrames;
    uint32_t reversePathFrames;
    int8_t steeringState;
    uint8_t steeringCommand;
    SHEN_BYTE retained182[2];
    uint32_t reversePath;
    uint32_t pathTurnRequested;
    uint8_t facingConstraintFlag;
    uint8_t animHandleActive;
    char create_chara_name[14];
    Vector3 lastMoveObjPos;
    int16_t lastMoveObjYaw;
    uint16_t lastMoveObjAnimId;
    Vector3 xmptResumePos;
    uint8_t resumePositionCapturePending;
    SHEN_BYTE retained1b9;
    uint8_t snapToPathStart;
    int8_t xformDirty;
#if defined(SHENMUE_S1_SHC)
    uint32_t savedContactIKEnabled;
#else
    SHEN_BYTE retained1bc[4];
#endif
    uint32_t forcedMotionToken;
    MobjCycle *bikeClearanceOwner;
    uint32_t cycleObjectIdCopy;
    uint16_t bikeClearanceTimer;
    uint8_t mapProbePhase;
    union {
        SHEN_BYTE retained1cf;
        uint8_t ryoBlockingCooldownFrames;
    } u9;
    union {
        uint8_t unknownSteeringState;
        uint8_t bikeClearanceBlocked;
    } u10;
    uint8_t steeringProfile;
    uint8_t faceNearActive;
    uint8_t previousModelState;
    FaceWork *face;
    uint8_t linkedCyclePaused;
    uint8_t linkedCycleScenarioEnabled;
    SHEN_BYTE retained1da[2];
    const uint32_t *moveObjSubcommandPtr;
    Vector3 moveObjAnchorPos;
    float savedSteeringHalfDepth;
};
#else
struct MobjCycle {
    union {
        CycleManager::MobjData *data;
        CycleManager::MobjData *moveConfig;
    };
    union {
        CycleOpcode currentOpcode;
        int16_t state;
    };
    uint16_t activeAnimId;
    int32_t humansIdx;
    shen_name areaID;
    int32_t loadQueueDisposition;
    uint32_t modeValue;
    float pathMoveSpeed;
    int32_t bbbbbbbb;
    float pathSegmentProgress;
    Vector3 pos;
    Vector3 moveTargetPos;
    Vector3 currentWaypointPos;
    float workFloat4C;
    float pathSegmentDistanceOrWork;
    int16_t desiredPathYaw;
    int16_t moveTargetYaw;
    float animMoveSpeedScale;
    float baseMoveSpeed;
    // The current path's points in the cycleman file: Vector3s, or x/z pairs (Vector2) for the 2D vehicle and bike paths.
    Vector3 *pathPoints;
    uint16_t pathPointCount;
    int16_t pathPointIndex;
    int32_t gap6C;
    char *cycleCommandPtr;
    CHAR_t *obj;
    // Native MOTN_getMOTM of the character: the MOTI block of its MOTM component.
    MotionInformationWork *mot;
    uint32_t xm_resume_state;
    int32_t gap8C;
    uint32_t steeringWaitFrames;
    int32_t gap94;
    CycleManager::MobjCycle *trackedMobj;
    uint8_t gapA0[8];
    uint16_t talkMoveFlags;
    uint16_t talkMoveAvoidanceState;
    int32_t actionTimerOrDoorHandle;
    // The cycle's loaded human pack.
    PackSlot *filename;
    int32_t scriptContextValue;
    int32_t gapBC;
    CycleManager::TaggedPayload *taggedPayloadList;
    CycleMoveObjectRuntime *moveObjRuntime;
    // The human pack's BIN file named for the character; SCEN reads its SCNF record 16 bytes in.
    void *loadedBinHandle;
    float cameraSortDistanceSq;
    int32_t gapDC;
    char *activeCommandRecord;
    uint32_t moveObjSubOpcode;
    union {
        struct {
            CycleOpcode savedOpcodeBeforeMoveObj;
            uint16_t field_EE;
        };
        int32_t entryStateCommandOffset;
    };
    uint32_t moveObjCommandOffset;
    uint32_t foundExistingMoveObjRuntime;
    float moveObjRuntimeOffset;
    int32_t moveObjActivationPending;
    int32_t bikeTokenOffset;
    int32_t requestAnimId;
    uint32_t morsCommandArg;
    uint32_t scheduledTriggerTime;
    union {
        int32_t morsAuxOffsetOrState;
        int32_t dword110;
    };
    union {
        uint32_t morsCommandStatus;
        int32_t dword114;
    };
    uint32_t morsCommandOffset;
    uint32_t morsEntryOffset;
    uint32_t morsDeadlineTime;
    uint32_t morsQueueNodeOffset;
    uint32_t field_128;
    int32_t gap12C;
    char *field_130;
    uint32_t currentAnimToken;
    union {
        uint32_t selectedMotionToken;
        int32_t dword13C;
    };
    uint32_t animStateMode;
    uint32_t moveObjBaseYaw;
    Vector3 runningCharaPos;
    uint32_t field_154;
    CycleMoveObjPhase moveObjPhase;
    uint32_t time;
    CycleMoveObjCommand *moveObjRef;
    uint32_t moveObjSubcommandCount;
    uint32_t moveObjSubcommandIndex;
    float dist;
    float range;
    int32_t gap178;
    char *branchResumeCommandPtr;
    float steeringHalfWidth;
    float steeringHalfDepth;
    float moveObjSpeedParam;
    float approachStartSpeed;
    BikeSteeringState bikeSteeringState;
    uint8_t proximityGroup;
    uint8_t gap19A;
    uint8_t motnSteeringActive;
    uint8_t doorAnimActive;
    uint8_t xmptResumePending;
    CycleOpcode tempState41SavedOpcode;
    uint32_t cycleObjectId;
    int32_t primarySoundBankId;
    int32_t secondarySoundBankId;
    uint32_t flags;
    uint32_t previousFlags;
    uint32_t field_1B4;
    Vector3 steeringTarget;
    int16_t steeringTargetYaw;
    uint16_t tmpReqAnimId;
    uint32_t steeringBlockedFrames;
    uint32_t reversePathFrames;
    CycleSteeringState steeringState;
    CycleSteeringCommand steeringCommand;
    uint8_t gap1D2[2];
    uint32_t reversePath;
    int32_t pathTurnRequested;
    uint8_t facingConstraintFlag;
    uint8_t animHandleActive;
    int8_t create_chara_name[14];
    Vector3 lastMoveObjPos;
    int16_t lastMoveObjYaw;
    uint16_t lastMoveObjAnimId;
    Vector3 xmptResumePos;
    uint8_t resumePositionCapturePending;
    int8_t gap209;
    uint8_t snapToPathStart;
    uint8_t xformDirty;
    int32_t gap20C;
    uint32_t forcedMotionToken;
    uint8_t gap214[4];
    CycleManager::MobjCycle *selfCyclePtr;
    uint32_t cycleObjectIdCopy;
    uint16_t bikeClearanceTimer;
    int8_t map_probe_cooldown;
    int8_t ryoBlockingCooldownFrames;
    int8_t bikeClearanceBlocked;
    uint8_t steeringProfile;
    char faceNearActive;
    char prevMotnSteeringActive;
    int32_t gap22C;
    FaceWork *pFace;
    uint8_t b_paused;
    int8_t moveObjPathActive;
    uint8_t gap23A[6];
    char *moveObjSubcommandPtr;
    Vector3 moveObjAnchorPos;
    float savedSteeringHalfDepth;
};

#endif

struct MobjEntry {
    CycleTimetableRow *currentScheduleEntry;
    MobjCycle *ctx;
    MobjEntry *prev_or_backlink;
    MobjEntry *nextDormantProgram;
};

#if SHENMUE_IS_DC && SHENMUE_IS_S1
































































#else
// Native cycle_t (600 bytes) and mobj_entry_20, the JBOM records Shenmue_PreLoad_InitCycleman allocates.
static_assert(sizeof(CycleManager::MobjCycle) == 0x258);
static_assert(offsetof(CycleManager::MobjCycle, currentOpcode) == 0x08);
static_assert(offsetof(CycleManager::MobjCycle, pos) == 0x28);
static_assert(offsetof(CycleManager::MobjCycle, pathPoints) == 0x60);
static_assert(offsetof(CycleManager::MobjCycle, obj) == 0x78);
static_assert(offsetof(CycleManager::MobjCycle, mot) == 0x80);
static_assert(offsetof(CycleManager::MobjCycle, trackedMobj) == 0x98);
static_assert(offsetof(CycleManager::MobjCycle, taggedPayloadList) == 0xc0);
static_assert(offsetof(CycleManager::MobjCycle, moveObjRuntime) == 0xc8);
static_assert(offsetof(CycleManager::MobjCycle, entryStateCommandOffset) == 0xec);
static_assert(offsetof(CycleManager::MobjCycle, morsCommandArg) == 0x108);
static_assert(offsetof(CycleManager::MobjCycle, cameraSortDistanceSq) == 0xd8);
static_assert(offsetof(CycleManager::MobjCycle, runningCharaPos) == 0x148);
static_assert(offsetof(CycleManager::MobjCycle, moveObjPhase) == 0x158);
static_assert(offsetof(CycleManager::MobjCycle, steeringHalfWidth) == 0x188);
static_assert(offsetof(CycleManager::MobjCycle, motnSteeringActive) == 0x19b);
static_assert(offsetof(CycleManager::MobjCycle, flags) == 0x1ac);
static_assert(offsetof(CycleManager::MobjCycle, previousFlags) == 0x1b0);
static_assert(offsetof(CycleManager::MobjCycle, steeringTargetYaw) == 0x1c4);
static_assert(offsetof(CycleManager::MobjCycle, lastMoveObjAnimId) == 0x1fa);
static_assert(offsetof(CycleManager::MobjCycle, steeringState) == 0x1d0);
static_assert(offsetof(CycleManager::MobjCycle, create_chara_name) == 0x1de);
static_assert(offsetof(CycleManager::MobjCycle, xmptResumePos) == 0x1fc);
static_assert(offsetof(CycleManager::MobjCycle, selfCyclePtr) == 0x218);
static_assert(offsetof(CycleManager::MobjCycle, pFace) == 0x230);
static_assert(offsetof(CycleManager::MobjCycle, moveObjAnchorPos) == 0x248);
static_assert(offsetof(CycleManager::MobjCycle, savedSteeringHalfDepth) == 0x254);
static_assert(sizeof(CycleManager::MobjEntry) == 0x20);
static_assert(offsetof(CycleManager::MobjEntry, ctx) == 0x08);
static_assert(offsetof(CycleManager::MobjEntry, nextDormantProgram) == 0x18);
#endif

#pragma pack(pop)

#endif
