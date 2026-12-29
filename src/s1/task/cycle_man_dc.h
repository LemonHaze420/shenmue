#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CYCLE_MAN_HPP)
#define SHENMUE_S1_TASK_CYCLE_MAN_HPP

#include "shenmue_dc.h"
#include "s1/task/cycle_human_packages_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "common/math_dc.h"
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
struct BikeAnimTokenSet {
    int16_t anim[6];
};

struct BikeMoveObjectToken {
    Vector3 pos;
    int16_t steering_clamp;
    int16_t wheel_pitch;
    Vector3 left_ankle_local;
    Vector3 right_ankle_local;
    Vector3 wheel_pivot_local;
    float mount_target_x;
    float mount_target_z;
    int16_t mount_yaw_delta;
    int16_t runtime_c0_value;
    const BikeAnimTokenSet *anims;
    float steering_half_width;
    float steering_half_depth;
    uint8_t speed_curve_mode;
    uint8_t pad[3];
};

struct BikeSpeedProfile {
    float presetA;
    float presetB;
    float presetC;
    float presetD;
    float steeringReferenceSpeed;
};

enum BikeSteeringState SHEN_ENUM_BASE(uint8_t) {
    BikeSteering_Normal = 0x0,
    BikeSteering_FrontBlocked = 0x1,
    BikeSteering_SideAvoidMoving = 0x2,
    BikeSteering_SideBlockedStop = 0x3,
    BikeSteering_SlowForTurn = 0x4,
    BikeSteering_PathOnly = 0x5,
    BikeSteering_ReachedEnd = 0x6,
    BikeSteering_SharpTurn = 0x7,
    BikeSteering_Crawl = 0x8,
    BikeSteering_ProbeActive = 0x9
};

enum BikeWaypointAdvanceResult SHEN_ENUM_BASE(uint32_t) { BikeWaypoint_ReachedStart = 0x1, BikeWaypoint_ReachedEnd = 0x2, BikeWaypoint_Continuing = 0x3 };

typedef struct SteeringFlagBits {
    unsigned int map : 1;
    unsigned int mapFacing : 1;
    unsigned int player : 1;
    unsigned int characterObjects : 1;
    unsigned int humanActors : 1;
    unsigned int cycleActors : 1;
    unsigned int moveObjects : 1;
    unsigned int staticVolumes : 1;
    unsigned int conversationCorridor : 1;
    unsigned int : 23;
} SteeringFlagBits;

struct SteeringShapeXZ {
    Vector3 center;
    int16_t yaw;
    uint16_t reserved0e;
    float radius;
    Vector3 quad_corners[4];
    uint8_t push_resistance;
    uint8_t reserved45[3];
};

struct OrientedSteeringQuadParams {
    const Vector3 *center;
    int32_t yaw;
    float half_width;
    float half_depth;
    float yaw_offset;
    Vector3 *out_corners;
};

void ApplyRotationMatrix(const OrientedSteeringQuadParams *params);
float Vector3_CalculateUnitVectorBetweenPoints(Vector3 *result, const Vector3 *start, int16_t yaw, const Vector3 *end, float radius, int16_t endYaw);
bool IsPointInsideQuadrilateral(const Vector3 *point, const Vector3 *quad);
bool CalculatePointVectorRelativeToTwoPoints(Vector3 *push, const SteeringShapeXZ *circle, const SteeringShapeXZ *quad);
bool CalculateNormalVectorForQuadrilateral(Vector3 *push, const SteeringShapeXZ *lhs, const SteeringShapeXZ *rhs);

bool shenResolveSteeringShapeOverlapXZ(SteeringShapeXZ *lhs, SteeringShapeXZ *rhs);

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
struct ObjectProjectionData {
    Vector3 center;
    int16_t facingAngle16;
    int16_t reserved0e;
    Vector3 forward;
    Vector3 heading;
    float projHeight;
    Vector3 halfBoxExtent;
    float angYoffset;
    Vector3 corners[4];
};

struct SteeringProjectionBounds {
    Vector3 directions[4];
    float minDistanceSquared;
};

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/hlib_dc.h"
#include "common/math_dc.h"

#define CYCLE_PROGRAM ((shen_name)(SHEN_NAME4('P', 'R', 'G', '0')))
#define CYCLE_INITIAL_AREA ((shen_name)(SHEN_NAME4('D', '0', '0', '0')))
enum { kCycleDebugMotionBytes = 0x394 };
enum { kCycleKeepAnimation = 0x5d3 };
extern const uint32_t kCycleAttachmentDistanceBits[5];
enum { kCycleAttachmentHandOffsetBits = 0x3e4ccccc };
#define kCycleAttachmentElbowOffsetBits ((uint32_t)(0xbe4ccccc))
SHEN_INLINE constexpr uint8_t kCycleTaggedPayloadBoneIds[10] = {12, 18, 12, 18, 5, 9, 15, 7, 13, 20};
SHEN_INLINE constexpr float kCycleBaseMoveScale = 0.041666664f;
SHEN_INLINE constexpr float kCycleConversationPositionStep = 0.0004f;
SHEN_INLINE constexpr float kCyclePeerSpacing = 0.59999996f;
SHEN_INLINE constexpr float kCyclePlayerSpacing = 0.71999997f;
extern const int32_t kCycleTurnYawLimits[4];
SHEN_INLINE constexpr float kCyclePathStartMinimumDistance = 0.29999998f;
SHEN_INLINE constexpr float kCyclePathStartMaximumDistance = 16.0f;
SHEN_INLINE constexpr float kCyclePathStartPointSplitDistance = 0.5f;
struct CyclePathPoint {
    Vector3 position;
    int32_t yaw;
};

struct CycleTimetableRow {
    int32_t time;
    uint32_t *commands;
};
struct CycleFileHeader {
    int32_t count;
    uint32_t programOffsets[1];
};

extern CycleFileHeader *g_cycleFileData;

struct McirChairPosition {
    Vector3 position;
    int32_t yaw;
    shen_name occupant;
    int32_t approachCount;
    Vector3 *approach;
    int32_t returnCount;
    Vector3 *returnPath;
};
struct McirChairRow {
    uint32_t identifier;
    int32_t count;
    McirChairPosition *positions;
};
struct McirChairGroup {
    Vector3 position;
    union {
        SHEN_BYTE retained0c[8];
        struct {
            int32_t count;
            Vector3 *points;
        } fallback;
    } u;
    int32_t count;
    McirChairRow *rows;
};
struct McirChairTable {
    int32_t count;
    McirChairGroup *groups;
};
struct McirIdleCommand {
    uint32_t words[6];
};
struct McirIdleSequence {
    int32_t count;
    const McirIdleCommand *commands;
};
struct McirIdleSequenceSet {
    int32_t count;
    const McirIdleSequence *sequences;
};

SHEN_INLINE constexpr McirIdleCommand kMcirSitIdleCommands[2] = {{{2, 0x8112, 0, 0, 0, 0}}, {{2, 0x8027, 0, 0, 0, 0}}};
SHEN_INLINE constexpr McirIdleCommand kMcirPrimaryIdleCommands[4] = {
    {{25, 668, 1, 0, 0, 1}}, {{7, 120, 0, 0, 0, 0}}, {{25, 0, 1, 0, 0, 1}}, {{7, 60, 0, 0, 0, 0}}};
SHEN_INLINE constexpr McirIdleCommand kMcirSecondaryIdleCommands[4] = {
    {{25, 95, 1, 0, 0, 1}}, {{7, 120, 0, 0, 0, 0}}, {{25, 0, 1, 0, 0, 1}}, {{7, 60, 0, 0, 0, 0}}};
SHEN_INLINE constexpr McirIdleSequence kMcirSitIdleSequences[2] = {
    {1, &kMcirSitIdleCommands[0]}, {1, &kMcirSitIdleCommands[1]}};
SHEN_INLINE constexpr McirIdleSequence kMcirPrimaryIdleSequence = {4, kMcirPrimaryIdleCommands};
SHEN_INLINE constexpr McirIdleSequence kMcirSecondaryIdleSequence = {4, kMcirSecondaryIdleCommands};
extern const McirIdleCommand kMcirLeaveCommand;
SHEN_ATTR(gnu::used)
extern const McirIdleSequenceSet kMcirIdleSets[3];
extern McirChairTable *g_mcirChairTable;

extern int32_t g_mnrBLoadRequested;
struct MobjMoveConfigPrefix {
    uint32_t scheduleOffset;
    shen_name identifier;
    shen_name tag;
    int32_t cycleClass;
    SHEN_BYTE retained10[8];
    int32_t initialAnimationId;
    int32_t selectedMotionToken;
};
enum SHEN_ENUM_CLASS ChairVisitPhase SHEN_ENUM_BASE(int32_t) { Start, Approach, Sit, Idle, Leave, Return, FindExit, Exit };
struct MobjCycle {
    uint32_t currentOpcode;
    int32_t activeAnimationId;
    int32_t modelIndex;
    shen_name areaId;
    int32_t streamState;
    int32_t motionState;
    float motionRate;
    int32_t motionBlendFrames;
    union {
        SHEN_BYTE retained20[4];
        float pathTimer;
    } u;
    Vector3 position;
    Vector3 pathDirection;
    union {
        SHEN_BYTE retained3c[0x10];
        struct {
            Vector3 position;
            float squaredRadius;
        } target;
    } u1;
    float pathSegmentDistance;
    int32_t desiredPathYaw;
    union {
        SHEN_BYTE retained54[4];
        int32_t targetYaw;
    } u2;
    float animMoveSpeedScale;
    float baseMoveSpeed;
    Vector3 *pathPoints;
    int16_t pathPointCount;
    int16_t pathPointIndex;
    uint32_t *commands;
    Character *object;
    MotionInformationPrefix *motion;
    int32_t xmResumeState;
    SHEN_BYTE retained78[4];
    uint32_t retained7c;
    MobjMoveConfigPrefix *moveConfig;
    union {
        uint32_t retained84;
        MobjCycle *linkedCycle;
    } u3;
    union {
        SHEN_BYTE retained88[0x10];
        struct {
            SHEN_BYTE retained00[4];
            uint32_t mode;
            uint32_t side;
            union {
                uint32_t frames;
                int32_t doorRequestHandle;
            } u;
        } targetAvoidance;
    } u4;
    PackSlot *pack;
    int32_t scriptContextValue;
    TaggedPayload *taggedPayloadList;
    CycleMoveObjectRuntime *moveObjectRuntime;
    void *loadedBinHandle;
    union {
        SHEN_BYTE retainedac[4];
        float cameraSortDistanceSq;
    } u5;
    const uint32_t *activeCommand;
    uint32_t retainedb4;
    union {
        MnrBRuntimeEntry *mnrBEntry;
        uint32_t transitionReturnOpcode;
    } u6;
    union {
        uint32_t mnrBCommandStatus;
        int32_t transitionYawDelta;
    } u7;
    union {
        const uint32_t *mnrBCommand;
        int32_t transitionReturnAnimation;
    } u8;
    uint32_t mnrBIndex;
    SHEN_BYTE retainedc8[4];
    union {
        uint32_t mnrBWaitTime;
        uint32_t savedRadiusWaitOpcode;
    } u9;
    union {
        uint32_t mnrBAuxiliary;
        int32_t savedRadiusWaitAnimation;
    } u10;
    union {
        SHEN_BYTE retainedd4[0x14];
        struct {
            uint32_t retained00;
            int32_t phase;
            float snapDistance;
            int32_t heading;
            uint32_t retained10;
        } mnrBApproach;
    } u11;
    const uint32_t *secondaryCommand;
    int32_t secondaryMotionId;
    int32_t selectedMotionToken;
    int32_t motionMode;
    union {
        SHEN_BYTE retainedf8[4];
        int32_t chairYaw;
    } u12;
    int32_t retainedfc;
    uint32_t retained100;
    int32_t retained104;
    float retained108;
    uint32_t retained10c;
    uint32_t retained110;
    union {
        SHEN_BYTE retained114[0x14];
        struct {
            ChairVisitPhase phase;
            uint32_t deadline;
            const uint32_t *command;
            int32_t sequenceIndex;
            int32_t commandIndex;
        } chairVisit;
    } u13;
    float retained128;
    float retained12c;
    uint16_t retained130;
    union {
        SHEN_BYTE retained132[2];
        uint16_t modelState;
    } u14;
    uint32_t groundTransformState[2];
};

struct CyclePlayerProgram {
    MobjMoveConfigPrefix header;
    int32_t motionTokens[8];
    char modelNames[8][16];
};

extern CyclePlayerProgram g_playerCycleProgram;
extern MobjCycle g_playerMnrBCycle;

struct MobjEntry {
    void *program;
    MobjCycle *cycle;
    MobjEntry *previous;
    MobjEntry *nextDormantProgram;
};

uint32_t RelinkUseMnrBEntry(void *entry);
uint32_t RelinkScheduleMnrBEntry(void *entry);
int32_t GetType(MobjMoveConfigPrefix *header, uint32_t **cursor);
int32_t ReadCyclemanForScene(const char *directory, const char *filename);

struct TaggedPayload {
    TaggedPayload *next;
    TaggedPayload *drawNext;
    uint32_t identifier;
    shen_name modelToken;
    Character *character;
    int32_t modelKind;
    int32_t boneId;
    uint32_t flags;
    Mt5Object *model;
    Vector3 worldPosition;
    Vector3 position;
    Vector3i worldRotation;
    Vector3i rotation;
    SHEN_BYTE retained54[4];
};

struct CycleMoveObjectRuntime {
    int32_t opcode;
    shen_name modelToken;
    Mt5Object *model;
    SHEN_BYTE retained0c[8];
    Vector3 position;
    SHEN_BYTE retained20[0xc];
    Vector3 modelAttachOffset;
    SHEN_BYTE retained38[0xc];
    Vector3i rotation;
    int32_t steeringAngle;
    SHEN_BYTE retained54[4];
    int32_t wheelSpin;
    int32_t yawVelocity;
    SHEN_BYTE retained60[0x14];
    CycleMoveObjectRuntime *next;
    float opacity;
    int32_t moveObjectKind;
};

TaggedPayload *AllocateTaggedPayload();
uint32_t QueueObjectInteraction(MobjCycle *cycle, const uint32_t *command);
uint32_t RemoveObjectInteraction(MobjCycle *cycle, uint32_t identifier);
void ApplySecondaryMotionCommand(MobjCycle *cycle, const uint32_t *command);
void ApplyAnimationStateCommand(MobjCycle *cycle, const uint32_t *command);
void ApplySteeringProfileCommand(MobjCycle *cycle, const uint32_t *command);
uint32_t RestoreTimedPath(MobjCycle *cycle, const uint32_t *command, int32_t time, int32_t *commandState);
uint32_t ReplayMnrBCommand(MobjCycle *cycle, int32_t time, uint32_t **cursor, uint32_t *keepParsing);
uint32_t BeginMnrBCommand(MobjCycle *cycle, uint32_t **cursor, int32_t active, int32_t time);
uint32_t TickMnrBCommand(MobjEntry *entry, int32_t time, int32_t active, uint32_t *opcode);
uint32_t ApplyMnrBAnimation(uint32_t opcode, MobjCycle *cycle, MotionInformationPrefix *motion, Character *character);
uint32_t ApplyMnrBPosition(uint32_t opcode, MobjCycle *cycle, Character *character);

int32_t EnsureHeapSpace();
#define MNRB_FILE ((shen_name)(SHEN_NAME4('G', 'Y', 'O', 'U')))
#define TASK_MORS ((shen_name)(SHEN_NAME4('M', 'O', 'R', 'S')))
enum { kMnrBFileVersion = 0x20001 };

struct MnrBLineDefinition {
    int32_t kind;
    union {
        SHEN_BYTE retained04[8];
        struct {
            float radius;
            int32_t ownerCount;
        } parameters;
    } u;
    void *entries;
    int32_t primaryPointCount;
    Vector3 *primaryPoints;
    int32_t secondaryPointCount;
    Vector3 *secondaryPoints;
    uint32_t beginTime;
    uint32_t endTime;
};
struct MnrBDirectoryEntry {
    shen_name identifier;
    MnrBLineDefinition *line;
};
struct MnrBFileHeader {
    shen_name tag;
    uint32_t version;
    uint32_t count;
    MnrBDirectoryEntry *entries;
};
struct MnrBRuntimeEntry {
    shen_name identifier;
    MnrBLineDefinition *line;
    int32_t reservationCount;
    MnrBReservation *reservations;
    float primaryLength;
    float secondaryLength;
};

struct MnrBReservation {
    MnrBReservation *previous;
    MnrBReservation *next;
    MobjCycle *cycle;
    union {
        SHEN_BYTE retained0c[0xc];
        Vector3 seatPosition;
    } u;
    union {
        uint32_t retained18;
        uint32_t deadline;
    } u1;
};

extern MnrBFileHeader *g_mnrBFile;
extern MnrBRuntimeEntry *g_mnrBEntries;
extern MnrBReservation *g_mnrBReservations;
float GetMnrBRectangleLength(const MnrBLineDefinition *line);
float GetMnrBPrimaryLength(const MnrBLineDefinition *line);
float GetMnrBSecondaryLength(const MnrBLineDefinition *line);
float GetMnrBPrimaryMetric(const MnrBLineDefinition *line);
float GetMnrBSecondaryMetric(const MnrBLineDefinition *line);
int32_t LoadMnrBScene(const char *directory);
MnrBRuntimeEntry *FindMnrBEntry(uint32_t identifier);
MobjCycle *FindCycleByIdentifier(uint32_t identifier);
MnrBReservation *AllocateMnrBReservation();
void RemoveMnrBReservation(MnrBRuntimeEntry *owner, MnrBReservation *reservation);
void ResetGroundTransformState(MobjCycle *cycle);
void InitializeMnrBWait(MobjCycle *cycle, const uint32_t *command, int32_t mode, int32_t time);
uint32_t SetupMnrBSchedule(MobjCycle *cycle, const uint32_t *command, int32_t mode, int32_t time);
void ReplayMnrBWait(MobjCycle *cycle, const uint32_t *command, int32_t time, uint32_t *keepParsing);
uint32_t ReplayUseMnrBEntry(MobjCycle *cycle, const uint32_t *command, int32_t time, uint32_t *keepParsing);
uint32_t ReplayScheduleMnrBEntry(MobjCycle *cycle, const uint32_t *command, int32_t time, uint32_t *keepParsing);
extern shen_name g_areaIdCopy;
extern uint32_t g_cycleLastDebugIdentifier;
extern int32_t g_cycleLoadState;
extern int32_t g_cycleDormantCount;
extern int32_t g_cycleScriptCount;
extern void *g_cycleCollisionFunction;
extern Vector3 g_cyclePlayerPosition;
extern Vector3 g_cycleEyePosition;
extern int32_t g_cyclePlayerMoved;
extern int8_t g_cycleCalendarDay;
extern int32_t g_cycleUpdateFrame;
extern int32_t g_cycleActiveFlag;
extern int32_t g_cycleRetainedFlag;
extern int32_t g_cycleRenderFrame;
extern void *g_loadedHumanSchedule;
extern int32_t g_debugCycleCount;
extern int32_t g_debugCycleSelection;
extern int32_t g_debugCycleEnabled;
extern BuiltInModel *g_debugCycleModel;
extern uint32_t g_debugCycleMotionStorage[kCycleDebugMotionBytes / 4];
typedef char CycleDebugMotionStorageSizeCheck[(kCycleDebugMotionBytes % 4) == 0 ? 1 : -1];
void ResetDebugState();
void InitializeDebugState();
uint32_t *RecordDebugIdentifier(uint32_t identifier);
void InitializeCycleFace(MobjCycle *cycle);
PackSlot *SetCyclePtrByCharaID(uint32_t identifier);
int32_t GetNextTaskPointer(PackSlot *slot);
void ReleaseHumanPack(PackSlot *slot);
void InitializeCycleMotionParameters(MobjCycle *cycle);
int32_t GetCurrentTime();
int32_t GetCurrentTimeAndRefresh();
void RefreshDaySchedules();
void ProcessInitialSchedules();
uint32_t ParseCycleCommands(MobjEntry *entry, int32_t time, int32_t active, int32_t flags);
uint32_t ReplayCycleCommand(MobjCycle *cycle, int32_t time, int32_t *commandState);
void ReplayExpiredCommands(MobjCycle *cycle, uint32_t *commands, int32_t time, int32_t commandState);
void ResetEntrySchedule(MobjEntry *entry);
void ReleaseCycleAuxiliaryWork();
void ReleaseMnrBScene();
int32_t InitializeMnrBForScene(const char *directory, int32_t count, MobjCycle *cycles);
void Init();
void Setup(const char *directory, const char *filename);
void CoreCallback_Mo_Exec(TaskData *data);
void MotionCallback_Mo_Exec2(TaskData *data);
void SetCharacterSuspended(Character *character, int32_t suspended);
void SetCharacterTaskSuspended(Character *character, int32_t suspended);
uint32_t IsCycleInSimSet(MobjCycle *cycle);
void DebugUpdateNoOp();
void BeginTaggedPayloadFrame();
void BeginDynamicObjectFrame();
void SubmitTaggedPayloads(Character *character, MobjCycle *cycle);
void SubmitVehicleRuntime(MobjCycle *cycle);
void SetTransitionParameters(MobjCycle *cycle);
void ApplyActiveAnimation(MobjCycle *cycle, int32_t enableRootMotion);
void BeginActiveAnimation(MobjCycle *cycle, int32_t animation);
void BeginTimedWaypointPath(MobjCycle *cycle, const uint32_t *command, int32_t time);
uint32_t IsPointWithinSquaredDistance(const Vector3 *first, const Vector3 *second, float squaredDistance) ;
MobjEntry *SortQueueDistancePass(MobjEntry *head);
MobjEntry *SortQueueByDistance(MobjEntry *head);
void HoldForConversation(MobjCycle *cycle);
uint32_t TickTimedPath(MobjCycle *cycle, int32_t time);
void FinishTransitionMotion(MobjCycle *cycle, int32_t active);
int32_t IsMnrBMovementClear(MobjCycle *cycle, float radius) ;
float CalculateCycleMotionSpeed(MotionInformationPrefix *motion, uint16_t animation);
uint32_t TickPositionApproach(MobjCycle *cycle);
uint32_t BeginPositionApproach(MobjCycle *cycle, const uint32_t *command, float snapDistance) ;
int32_t ClassifySegmentRadius(const Vector3 *first, const Vector3 *second, const Vector3 *point, float radius) ;
float CalculateCyclePointDistance(const Vector3 *first, const Vector3 *second);
uint32_t BeginTurnMotion(MobjCycle *cycle, int32_t yaw);
void BeginTimedPath(MobjCycle *cycle, const uint32_t *command, int32_t active);
void InitializePathSegment(MobjCycle *cycle, const Vector3 *target);
MobjCycle *FindConfiguredCycle(uint32_t identifier);
void BeginWaitOutsideRadius(MobjCycle *cycle);
uint32_t TickWaitOutsideRadius(MobjCycle *cycle);
uint32_t TickPositionHeadingMove(MobjCycle *cycle, int32_t active);
uint32_t BeginPositionHeadingMove(MobjCycle *cycle, const uint32_t *command, int32_t active, float snapDistance);
uint32_t TickTimedWaypointPath(MobjCycle *cycle, int32_t time, int32_t active);
uint32_t BeginTargetApproach(MobjCycle *cycle, uint32_t identifier, float x, float y, float z);
uint32_t TickTargetApproach(MobjCycle *cycle, int32_t active, int32_t flags);
uint32_t BeginTargetDistanceWait(MobjCycle *cycle, uint32_t identifier, float radius);
uint32_t TickTargetDistanceWait(MobjCycle *cycle);
uint32_t IsCycleTargetWithinRadius(MobjCycle *cycle, float x, float y, float z);
uint32_t TickLivePath(MobjCycle *cycle, const Vector3 *player, int32_t flags);
void BeginDirectWaypointPath(MobjCycle *cycle, const uint32_t *command, int32_t active);
uint32_t TickDirectWaypointPath(MobjCycle *cycle, int32_t active);
uint32_t ProbeTargetApproach(MobjCycle *cycle, int32_t ignorePlayer);
uint32_t QueryMoveClearance(float firstX, float firstZ, float secondX, float secondZ);
uint32_t CheckDirectWaypointPause(MobjCycle *cycle);
#define ResolveSteeringContacts shenmue_dc_cycle_resolve_steering_contacts
uint32_t ResolveSteeringContacts(MobjCycle *cycle, const Vector3 *target, Vector3 *offset, float strength, float radius) ;
void MakeApproachQuad(Vector3 *points, const Vector3 *position, int32_t yaw, float length);
uint32_t GetWaypointStrip(MobjCycle *cycle, Vector3 *extent);
void CalculateContactRepulsion(MobjCycle *cycle, const Vector3 *position, Vector3 *offset, float strength, float radius);
int32_t BeginPlayerAvoidance(Character *character);
int32_t TickPlayerAvoidance(Character *character);
void ProcessCharaCycles();
void RenderCycleObjects(void *parameter);
void TransformAttachmentOffset(const Vector3 *offset, Vector3 *output, const Vector3 *position, const Vector3i *rotation);
void RenderTaggedPayloads();
void RenderDynamicObjects();
void MotionCallbackNoOp();
void ResetCollisionObjectCount();
void SetLoadingEnabled(int32_t enabled);
void ReclaimLoadedModels();
void ReclaimActiveModels();
void ParseForScript(uint32_t identifier, int32_t enabled);
uint32_t IsCharacterWalking(uint32_t identifier);
int32_t GetCharacterAnimation(uint32_t identifier);
uint32_t IsCharacterActionReady(uint32_t identifier);
int32_t GetCharacterCycleClass(uint32_t identifier);
uint32_t SetScriptContextValue(uint32_t identifier, int32_t value);

struct CycleSteeringRegion {
    float coordinates[6];
};

extern CycleSteeringRegion *g_steeringRegions;
extern uint32_t g_steeringRegionAreaId;
struct CycleSteeringRegionCounters {
    int16_t cursor;
    int16_t count;
};

extern CycleSteeringRegionCounters g_steeringRegionCounters;
#define g_steeringRegionCount (g_steeringRegionCounters.count)
uint32_t SetSteeringRegions(CycleSteeringRegion *regions, uint32_t areaId);
void ReleaseCycleModel(MobjCycle *cycle);
void ReleaseCycleFace(MobjCycle *cycle);
extern int32_t g_loadingActive;
int32_t GetPlayerAnimationState();
int32_t GetScenarioGate();
extern int32_t g_scenarioGate;
extern MobjCycle *g_cycleArray;
extern MobjEntry *g_cycleEntries;
extern int32_t g_cycleArrayCount;
int32_t GetScriptContextValue(uint32_t identifier);
int32_t GetEntryScriptContextValue(uint32_t identifier);
uint32_t UpdateFlags(uint32_t mask, int32_t mode);
int32_t GetFirstScenarioRecord(uint32_t *identifier, void **record);
int32_t GetNextScenarioRecord(uint32_t *identifier, void **record);
extern MobjEntry *g_scenarioIterator;
extern int32_t g_scenarioIteratorPhase;
extern MobjEntry *g_collisionIterator;
MobjCycle *GetFirstCollisionCycle();
void *GetFirstCollisionTransform();
void *GetNextCollisionTransform();
MobjCycle *GetNextCollisionCycle();

extern MobjEntry *g_DormantPrograms;
extern MobjEntry *g_NearQueue;
extern MobjEntry *g_SimSetHead;
extern MobjEntry *g_PromoteList;
extern MobjEntry *g_MidQueue;
extern MobjEntry *g_LoadQueue;
extern MobjEntry *g_FarQueue;
extern MobjEntry *g_RunningPrograms;
extern int32_t gCycleManager;
extern int32_t g_bProcessCharaCycles;
extern int32_t MaxNearNPCs;
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/date_time_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/cycle_types_dc.h"
#include "s1/task/char_retail_dc.h"

typedef GameDateTime TimeContext;
enum timeContextType_t SHEN_ENUM_BASE(int32_t) { NORMAL = 0, WEEKEND = 1, XMAS = 2, NEW_YEAR = 3, XMAS_WEEKEND = 4 };
timeContextType_t ConstructTimeContext(TimeContext *time);

struct CycleMoveObjectRuntime {
    uint32_t ownerObjectId;
    uint32_t moveObjectId;
    uint32_t areaId;
    Mt5Object *model;
    void *shadowOrAuxModel;
    SHEN_BYTE retained14[8];
    Vector3 pos;
    SHEN_BYTE retained28[0xc];
    Vector3 tokenLocalOffset;
    union {
        struct {
            int32_t slopeAngleX;
            int32_t yaw;
            int32_t animLeanAngle;
        } axis;
        int32_t values[3];
    } angles;
    Vector3i renderEuler;
    int32_t steeringAngle;
    int32_t bikeBankAngle;
    int32_t wheelSpin;
    int32_t yawVelocity;
    int32_t steeringStep;
    SHEN_BYTE retained6c[0x10];
    CycleMoveObjectRuntime *visibleNext;
    CycleMoveObjectRuntime *next;
    float renderOpacity;
    uint32_t moveObjectKind;
    int16_t activeAnim;
    int16_t retained8e;
    uint32_t waitAnim;
    uint32_t token;
    Mt5Object *auxModel;
    float runtime9c;
    uint32_t retaineda0;
    uint32_t yawRuntime[2];
    int32_t animOutput;
    union {
        Vector3 modelAttachOffset;
        struct {
            float modelAttachHeight;
            float modelAttachY;
            float modelAttachZ;
        } u;
    } u;
    uint32_t activeFlag;
    void *overrideTransform;
    CharacterShadowState shadowState;
    float pathStartX;
    float pathStartZ;
    int32_t pathCurveDelta;
    union {
        struct {
            int16_t pathCurveBase;
            int16_t retainedf2;
        } u;
        int32_t pathCurveBaseValue;
    } u1;
    int32_t pathCurveStep;
    int32_t pathYaw;
    int32_t leanHistory[2];
    uint8_t visibilityState;
    uint8_t clearanceCooldown;
    SHEN_BYTE retained106[2];
};

extern const int16_t *g_pCycleManagerTimeFlag;
extern CycleMoveObjectRuntime *g_visibleMoveObjects;
extern CycleMoveObjectRuntime *g_parkedMoveObjects;
extern CycleMoveObjectRuntime *g_cycleDynamicFreeList;
extern CycleMoveObjectRuntime *g_tmp_MOBJ;
extern void *g_pMOBJ;
extern void *g_MOBJ_TaskData_6;
extern uint32_t g_prevCycleSeconds;
extern int32_t g_bHasLoadedHuman;
extern PackSlot *g_pszTempLoadedHumanSched;
extern int32_t g_cyclTalkCycleActive;
extern float g_cycle_distance_check;
extern int32_t IsDBYO;
extern int32_t g_cycleOutsideDobuita;
extern int32_t g_bProcessCharaCycles;
extern int32_t g_cycleScriptPopulationLimit;
#define MaxNearNPCs g_cycleScriptPopulationLimit
extern int8_t g_lastProximityGroup;
extern int32_t g_cycleConversationHoldActive;
extern int32_t g_scntReferencedCycleHeld;
extern void *g_rainStateModels[4];
struct TaggedPayload {
    TaggedPayload *next;
    TaggedPayload *drawNext;
    uint32_t mode;
    void *model;
    Vector3 position;
    Vector3i rotation;
    uint8_t fadeState;
    uint8_t fadeFrame;
    SHEN_BYTE retained2a[2];
    MobjCycle *owner;
    const uint32_t *command;
    uint8_t retainAfterFade;
    SHEN_BYTE retained35[3];
};

enum { kCycleTaggedPayloadPoolSize = 80 };
SHEN_INLINE constexpr uint8_t kCycleTaggedPayloadBoneIds[12] = {12, 18, 12, 18, 5, 9, 15, 7, 13, 2, 10, 11};
enum { kCycleTaggedPayloadFadeFrames = 30 };
SHEN_INLINE constexpr float kCycleTaggedPayloadOpaqueThreshold = 0.98999995f;
SHEN_INLINE constexpr float kCycleTaggedPayloadAxisThreshold = 0.0009999999f;
enum { kMobjDynamicRuntimeCount = 32 };
#define CYCLE_PROGRAM ((shen_name)(SHEN_NAME4('P', 'R', 'G', '1')))
#define CYCLE_FUK2 ((shen_name)(SHEN_NAME4('F', 'U', 'K', '2')))
#define AREA_JOMO ((shen_name)(SHEN_NAME4('J', 'O', 'M', 'O')))
#define AREA_DBYO ((shen_name)(SHEN_NAME4('D', 'B', 'Y', 'O')))
SHEN_INLINE constexpr float kCycleBaseMoveScale = 0.041666664f;
SHEN_INLINE constexpr float kCycleSteeringExtraWidth = 0.19999999f;
SHEN_INLINE constexpr float kCycleSteeringWidthThreshold = 0.39999998f;
SHEN_INLINE constexpr float kCycleSteeringClampedWidth = 0.35999998f;
extern int8_t g_cycleCalendarDay;
extern int32_t g_cycleClass6Count;
extern int32_t g_debugCycleCount;
extern int32_t g_debugCycleSelection;
extern int32_t g_debugCycleEnabled;
extern BuiltInModel *g_debugCycleModel;
extern uint32_t g_debugCycleRetainedState[2];
extern Vector3 g_debugCyclePosition;
int32_t EnsureHeapSpace();
void ResetDebugState();
void InitializeDebugState();
void Init();
int32_t GetCurrentTime();
bool SelectBranchByFlagsAndDate(MobjData *program, timeContextType_t type, SHEN_CONST TimeContext *time);

struct ConditionRow {
    int16_t setFlagA;
    int16_t clearFlagA;
    int16_t setFlagB;
    int16_t clearFlagB;
    int8_t startMonth;
    int8_t startDay;
    int8_t endMonth;
    int8_t endDay;
    int16_t dayType;
    int16_t timetable;
};

void ProcessCycleInternal();
uint32_t ParseCycleCommands(MobjEntry *entry, int32_t time, int32_t active, int32_t flags);
uint32_t ReplayCycleCommand(MobjCycle *cycle, int32_t time, int32_t *commandState);
void ReplayExpiredCommands(MobjCycle *cycle, uint32_t *commands, int32_t time, int32_t commandState);
uint32_t SetupMnrBSchedule(MobjCycle *cycle, const uint32_t *command, int32_t active, int32_t time);
uint32_t InitializeMnrBReturnPath(MobjCycle *cycle, const uint32_t *command, int32_t active, int32_t time);
void SetMorsSoundGates(MobjCycle *cycle, uint32_t primary, uint32_t secondary);
uint32_t UpdateEntryStateAnimPoolTrigger(MobjCycle *cycle, const uint32_t *command, int32_t time);
struct CyclePositionAndYaw {
    uint32_t retained00;
    Vector3 position;
    int32_t yaw;
};

uint32_t BeginPositionAndHeadingMove(MobjCycle *cycle, const CyclePositionAndYaw *target, int32_t active, uint16_t animation, float maximumDistance);
uint32_t TickPositionAndHeadingMove(MobjCycle *cycle, int32_t active);
uint32_t BeginVehicleTargetApproach(MobjCycle *cycle, const CyclePositionAndYaw *target, const Vector3 *player, int32_t active);
uint32_t *RecordDebugIdentifier(uint32_t identifier);
void CopyCycleValues();
bool IsCurrentTimetableRow(const uint32_t *commands, int32_t time, int32_t rowTime);
uint32_t ReplayMnrBCommand(MobjCycle *cycle, int32_t time, uint32_t **cursor, uint32_t *keepParsing);
uint32_t InitializeMoveObjContext_MobjCycle_int32_t(MobjCycle *cycle, const uint32_t *command, int32_t replay);
#if defined(SHENMUE_S1_SHC)
uint32_t EndMoveObjForHistory_MobjCycle_uint32_t(MobjCycle *cycle, const uint32_t *command, int32_t time);
#else
uint32_t EndMoveObjForHistory_MobjCycle_uint32_t(MobjCycle *cycle, const uint32_t *command);
#endif
uint32_t BeginVehicleActiveState(MobjCycle *cycle, const uint32_t *command, int32_t replay);
void DispatchCycleShutterCommand(MobjCycle *cycle, const uint32_t *command, int32_t time);
void InitializeCycleCharacter(MobjCycle *cycle, const uint32_t *command);
void ApplyAuxiliaryMotionCommand(MobjCycle *cycle, const uint32_t *command);
void ApplyCycleCharacterModel(MobjCycle *cycle);
int32_t StartUmbrellaOverlay(MobjCycle *cycle, int32_t useDefault);
int32_t RestoreUmbrellaOverlay(MobjCycle *cycle);
void ClearAuxiliaryMotion(MobjCycle *cycle);
TaggedPayload *AllocateTaggedPayload();
uint32_t QueueObjectInteraction_MobjCycle(MobjCycle *cycle, const uint32_t *command);
uint32_t RemoveObjectInteraction(MobjCycle *cycle, uint32_t identifier);
void TransformObjectInteraction(MobjCycle *cycle, const uint32_t *command);
uint32_t ParseCycleCommandsInternal(MobjEntry *entry, int32_t time, int32_t active, int32_t flags);

void ApplyCycleMotion(MobjCycle *cycle, int32_t rootMotion, int8_t facingConstraint);
void ApplyActiveAnimation(MobjCycle *cycle);
void ApplyCycleGroundPosition(MobjCycle *cycle);
void HoldForConversation(MobjCycle *cycle, int32_t active);
uint32_t TickMnrBCommand(MobjEntry *entry, int32_t time, int32_t active, int32_t *opcode);
uint32_t ParseMnrBCommand(MobjCycle *cycle, char **cursor, int32_t active, int32_t time);
uint32_t TickUnshownTimedPath(MobjCycle *cycle, int32_t time);
uint32_t TickShownTimedPath(MobjCycle *cycle, const Vector3 *player, int32_t mode);
uint32_t UpdateTalkMoveObjectState(MobjCycle *cycle, int32_t active, int32_t ryoTalk);
void UpdateTalkMoveAnimation(MobjCycle *cycle, int32_t rootMotion);
extern MobjCycle g_cyclTalkCycle;
int32_t BeginRyoTalkWalk(Character *ryo);
int32_t TALK(Character *ryo);
uint32_t TickTaggedCycleWait(MobjCycle *cycle);
uint32_t TickTaggedTalkMoveWait(MobjCycle *cycle);
uint32_t PollDoorRequest(MobjCycle *cycle, int32_t active);
uint32_t TickStairPath(MobjCycle *cycle, int32_t active);
void ApplyStairPathMotion(MobjCycle *cycle, int32_t mode, uint32_t node);
uint32_t ExecuteMoveObjState(MobjCycle *cycle, const Vector3 *player, int32_t time, int32_t active, int32_t skipBlend);
uint32_t TickBikeMoveObjectRuntime(MobjEntry *entry, const Vector3 *player, int32_t active);
uint32_t TickForkliftMoveObject(MobjEntry *entry, const Vector3 *player, int32_t active);
uint32_t TickCycleVehiclePath(MobjCycle *cycle, const Vector3 *player, int32_t active);
void TickWaitTurnAnimation_MobjCycle_int32_t(MobjCycle *cycle, int32_t active);
uint32_t TickWaitOutsideRadius_MobjCycle_Vector3(MobjCycle *cycle, const Vector3 *player);
uint32_t TickPathFollowMotion(MobjCycle *cycle, const Vector3 *player, int32_t active);
uint32_t TickVehicleActiveState(MobjCycle *cycle, const Vector3 *player, int32_t active);
void TickTransitionDelta_MobjCycle_int32_t(MobjCycle *cycle, int32_t active);
void TickWaitMotionFullRestore_MobjCycle(MobjCycle *cycle, int32_t active);
uint32_t TickCycleShutterCommand(MobjCycle *cycle);
void UpdateAuxiliaryMotionTransition(MobjCycle *cycle, int32_t active);
int32_t TickBikeMoveObjectTransition(MobjCycle *cycle, int32_t active);
int32_t TickBikeMoveObjectRelease(MobjCycle *cycle, int32_t active);
void InitTimedPathMotion_MobjCycle_int32_t(MobjCycle *cycle, const uint32_t *command, int32_t active);
int32_t BeginBikeMoveObjectRelease(MobjCycle *cycle);
uint32_t InitVehiclePath2D_MobjCycle_int32_t(MobjCycle *cycle, const uint32_t *command, int32_t mode);
uint32_t AreaAllowsCycle(uint32_t area);
void StartDoorFacingHandoff_MobjCycle(MobjCycle *cycle);
uint32_t BeginTalkMoveObjectState(MobjCycle *cycle, uint32_t identifier, float x, float y, float z);
uint32_t BeginTaggedWait(MobjCycle *cycle, uint32_t identifier, float radius);
void StartDoorRequest(MobjCycle *cycle, int32_t active);
#if defined(SHENMUE_S1_SHC)
void InitStairPath2D_MobjCycle(MobjCycle *cycle, const uint32_t *command, int32_t active);
#else
void InitStairPath2D_MobjCycle(MobjCycle *cycle, const uint32_t *command);
#endif
void InitBikePathRuntime(MobjCycle *cycle, const uint32_t *command);
void InitPathFollowMotion(MobjCycle *cycle, const uint32_t *command, int32_t active);
uint32_t BeginShopShutterCommand(MobjCycle *cycle, const uint32_t *command);
void UpdateEntityOverPositionWithFlags_MobjCycle_int32_t(MobjCycle *cycle, int32_t restoreIdle);
void UpdatePathSteeringState(MobjCycle *cycle);
float CalculateCycleRootMotionSpeed(MobjCycle *cycle);
float DistanceXZWithEpsilon(SHEN_CREF(Vector3) first, SHEN_CREF(Vector3) second);
uint32_t GetMcirPresetArea(uint32_t identifier);
uint32_t AdjustDesiredYawForSteeringCollision(MobjCycle *cycle);
bool ApproachSteeringTargetXZ(MobjCycle *cycle, float factor);
bool SteeringLineHitsMap(float x, float z, float targetX, float targetZ);
int32_t npcClassifySegmentVsCircleXZ(const Vector3 *start, const Vector3 *end, const Vector3 *center, float radius);
void AddDynamicTurnVolume(const Vector3 *position, uint32_t yaw, float halfWidth, float halfDepth, float yawOffset);
float npcUpdateBaseSpeed_MobjCycle_float(MobjCycle *cycle, uint16_t pathIndex, float observedSpeed);

uint16_t SelectRandomMotionToken(MobjCycle *cycle);
void ApplyActiveAnimAndMotionVariant(MobjCycle *cycle, uint16_t animation, uint8_t facingConstraint);
void ApplyAnimationStateCommand(MobjCycle *cycle, const uint32_t *command);
void ApplySecondaryMotionCommand(MobjCycle *cycle, const uint32_t *command);
void ResetPathSteeringState(MobjCycle *cycle);
uint32_t GetWaypointPosition(MobjCycle *cycle, Vector3 *position);
uint32_t AdvanceWaypoint(MobjCycle *cycle);
float GetCycleMovementStep(MobjCycle *cycle);
uint32_t RestoreTimedPath(MobjCycle *cycle, const uint32_t *command, int32_t time, int32_t *commandState);
void ZeroFields();
void Update(MobjEntry *entry);
void CoreCallback(TaskData *data);
void MotionCallback(TaskData *data);
void UpdateCharaCycles();
void UpdateMOTNSplines();
void SaveCycleFlags(MobjCycle *cycle);
uint32_t UpdateNpcSteeringFromMOTN(MobjCycle *cycle, int32_t applyPosition);
void RenderCycleObjects(void *parameter);
void AdvanceTaggedPayloadFades(MobjCycle *cycle);
void CollectTaggedPayloadDraws(Character *character, MobjCycle *cycle);
int32_t GetTaggedPayloadBoneId(uint32_t mode);
void TransformMatrixWithEulerAngles(MobjCycle *cycle, Matrix4x4 *matrix);
bool ProcessMatrixTransformState_TaggedPayload_uint32_t(TaggedPayload *payload, uint32_t mode);
void RenderTaggedPayloads();
void RenderMoveObjects();
void DrawUmbrellas(MobjEntry *entry);
void cyclDrawUmbrella(MobjCycle *cycle);
enum { kUmbrellaHandPose = 9 };
enum { kCycleVehicleDayBegin = 25200 };
enum { kCycleVehicleDayEnd = 63000 };
SHEN_INLINE constexpr float kCycleVehicleHiddenNodeHeight = -100.0f;
void InitializeCycleClass6List();
void InitializeCycleMotionParameters(MobjCycle *cycle);
void RecomputeSteeringExtents(MobjCycle *cycle);
void FreeIfDoorOpeningAnim_MobjCycle(MobjCycle *cycle);
void ResetAllCycleModelStates();
void ResetCycleForScheduleRestart(MobjCycle *cycle);
void ClearTaggedPayloadModels();
void ClearDynamicObjectModels();
void ReleaseTaggedPayloads(MobjCycle *cycle);
void ReleaseDynamicObject(CycleMoveObjectRuntime *object);
void ClearAllMoveObjChairOccupancy();
void cyclUmbrellaHandCallback(MotionInformationWork *motion, void *cycle);
SHEN_INLINE constexpr float kScenarioMinimumOpacity = 0.98999995f;
struct IntersectionEntry {
    Vector3 position;
    uint32_t yaw;
    float halfWidth;
    float halfDepth;
    float yawOffset;
};

typedef struct CyclePlayerCollision {
    Vector3 position;
#if defined(SHENMUE_S1_SHC)
    int32_t yaw;
#else
    int16_t yaw;
#endif
    float radius;
    float halfDepth;
    float yawOffset;
} CyclePlayerCollision;

struct SteeringCollisionObject {
    Character *character;
    SHEN_CONST CollisionQuery *shape;
};

extern SteeringCollisionObject *g_cycleCollisionObjects;
extern int16_t g_dynamicTurnCollisionVolumeCursor;
IntersectionEntry *GetFirstDynamicTurnVolume();
IntersectionEntry *GetNextDynamicTurnVolume();
SteeringCollisionObject *GetFirstSteeringCollisionObject();
SteeringCollisionObject *GetNextSteeringCollisionObject();
void CollectCollisionObjects();

enum { kDynamicTurnVolumeCapacity = 44 };
enum { kIntersectionVolumeCapacity = 20 };
extern IntersectionEntry *g_cycleSteeringVolumes;
extern IntersectionEntry *g_pIntersectionPtr;
extern int32_t g_rainModelsReady;
extern PackSlot *g_rainPackage;
void MoveQueueEntry(MobjEntry *entry, MobjEntry **next, MobjEntry **source, MobjEntry **destination);
void ResetCycleModelState(MobjCycle *cycle);
void ResetMapCycleQueues();
SHEN_INLINE constexpr float kScenarioMaximumPathSpeed = 0.062499996f;
SHEN_INLINE constexpr float kScenarioPlayerRangeSquared = 0.115599975f;
#define CYCLE_DOOR ((shen_name)(SHEN_NAME4('D', 'O', 'O', 'R')))
#define CYCLE_FUKU ((shen_name)(SHEN_NAME4('F', 'U', 'K', 'U')))
#define AREA_JHD0 ((shen_name)(SHEN_NAME4('J', 'H', 'D', '0')))
extern int32_t g_loadingActive;
extern MobjEntry *g_scenarioIterator;
extern int32_t g_scenarioIteratorPhase;
extern Vector3 g_cyclePlayerPosition;
uint32_t UpdateFlags(uint32_t mask, int32_t mode);
int32_t IsMnrBScenarioReady(MobjCycle *cycle);
MobjCycle *FindConfiguredCycle(uint32_t identifier);
MobjCycle *FindCycleByIdentifier(uint32_t identifier);
MobjEntry *FindEntryByIdentifier(uint32_t identifier);
void SuspendCycleFace(MobjCycle *cycle);
void BeginTaggedPayloadFrame();
int32_t GetCurrentTimeAndRefresh();
uint32_t IsShownCycleWithinRadius(const Vector3 *position, float radiusSquared);
void ResetDynamicTurnVolumes();
void LoadCycleCollisionFunction();
void ResumeCycleFace(MobjCycle *cycle);
int8_t DoesCycleEntryHaveFlagsSet(uint32_t token);
void InitializeCycleFace(MobjCycle *cycle);
void ReleaseCycleFace(MobjCycle *cycle);
void ReleaseCycleModel(MobjCycle *cycle);
void RestoreCycleGroundTransform(MobjCycle *cycle, int32_t keepPosition);
void ResetPublishedSceneState();
extern MobjEntry *g_collisionIterator;
MobjCycle *GetFirstCollisionCycle();
MobjCycle *GetNextCollisionCycle();
void *GetFirstCollisionTransform();
void *GetNextCollisionTransform();
extern int16_t g_steeringIntersectionIndex;
IntersectionEntry *GetFirstIntersectionVolume();
IntersectionEntry *GetNextIntersectionVolume();
float GetMoveObjectCollisionOffset(const MobjCycle *cycle);
float GetMnrBProgress(const MobjCycle *cycle, int32_t kind);
int32_t GetMnrBUseReadiness(MobjCycle *cycle, int32_t fallback);
int32_t GetMnrBScheduleReadiness(MobjCycle *cycle, int32_t fallback);
uint32_t ArePointsWithinSquareRange(const Vector3 *first, const Vector3 *second, float squaredRange);
int32_t GetFirstScenarioRecord(uint32_t *identifier, void **record);
int32_t GetNextScenarioRecord(uint32_t *identifier, void **record);
int32_t GetPlayerAnimationState();
extern shen_name g_areaIdCopy;
void Setup(const char *directory, const char *filename);
void ResetClock();
void SetLoadingEnabled(int32_t enabled);
int32_t GetLoadingEnabled(void);
void ReclaimLoadedModels();
void ReclaimActiveModels();
void ReleaseFukuChairForArea();
void ParseForScript(uint32_t identifier, int32_t enabled);
PackSlot *SetCyclePtrByCharaID(uint32_t identifier);
int32_t GetNextTaskPointer(PackSlot *slot);
void ReleaseHumanPack(PackSlot *slot);
void ProcessCycle(int32_t resetActive);
bool GetCycleFlagForSpecificChara(uint32_t identifier);
uint32_t IsCharacterWalking(uint32_t identifier);
int32_t GetCharacterAnimation(uint32_t identifier);
uint32_t IsCharacterActionReady(uint32_t identifier);
int32_t GetCharacterCycleClass(uint32_t identifier);
int32_t GetCharacterTransformReady(uint32_t identifier);
int32_t GetCharacterResumePosition(Character *character, Vector3 *position);
void SetTaggedPayloadsSuspended(uint32_t identifier, int32_t suspended);
uint32_t SetScriptContextValue(uint32_t identifier, int32_t value);
uint32_t SetTimeFlag(uint32_t reserved, const int16_t *flag);
int32_t GetScriptContextValue(uint32_t identifier);
int32_t GetEntryScriptContextValue(uint32_t identifier);
int32_t CountCharactersInRadius(const Vector3 *position, float radius);
int32_t CountCharactersInRectangle(const Vector3 *bounds);
void ParseProgramForChara(uint32_t identifier, int32_t programIndex);
void BeginScriptTransformOverride(uint32_t identifier);
void EndScriptTransformOverride(uint32_t identifier);
void SetScriptTransformOverridePosition(uint32_t identifier, float x, float y, float z, int32_t yaw);
void SetScriptTransformOverrideAnimation(uint32_t identifier, uint32_t animationId);
PackSlot *ParseForScript_InternalForHuman(uint32_t identifier);
uint32_t PollLoadPending();
uint32_t IsDoorOrDefaultMode(uint32_t identifier);
void AddIntersectionVolume(float x, float y, float z, uint32_t yaw, float halfWidth, float halfDepth, float yawOffset);
float GetCharacterMotionFraction(uint32_t identifier, int32_t kind);
void SetMorsRequest(uint32_t identifier, int32_t requested);
uint32_t GetMorsDeadline(uint32_t identifier);
extern int32_t g_cycleLoadSettleFrameCounter;

extern uint32_t g_cycleManagerFlags;
extern MobjEntry *g_DormantPrograms;
extern MobjEntry *g_SimSetHead;
extern MobjEntry *g_RunningPrograms;
extern MobjEntry *g_NearQueue;
extern MobjEntry *g_PromoteList;
extern MobjEntry *g_MidQueue;
extern MobjEntry *g_FarQueue;
extern MobjEntry *g_LoadQueue;
extern MobjCycle *g_MOBJ_Cycles;
extern MobjEntry *g_MOBJ_pData;
extern int32_t g_MOBJ_num_entries;
extern int32_t gCycleManager;
extern int32_t g_cm_unk_flag;
#endif

extern int32_t numCharactersSimulated;
extern int32_t g_nearQueueCycleCount;
extern int32_t g_midQueueCycleCount;
extern int32_t g_farQueueCycleCount;
extern int32_t g_promoteListCycleCount;
extern int32_t g_perFrameNpcWorkCnt;

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
extern int32_t g_cm_unk_flag;
extern uint32_t g_cycleManagerFlags;
extern int32_t g_mobjCollisionObjectCount;
extern int32_t g_cycleConversationHoldActive;
extern int32_t g_scntReferencedCycleHeld;
void CycleManager_InitializeMapState();
void NPC_ApplyCachedGroundTransforms();
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
extern CyclePlayerCollision g_cyclePlayerCollision;
extern int16_t g_mobjCollisionObjectCount;
extern int16_t g_mobjCollisionObjectCursor;
extern int16_t g_dynamicTurnCollisionVolumeCount;
extern const int32_t *g_cycleCollisionFunction;
extern int16_t g_steeringIntersectionVolumeCount;
extern TaggedPayload *g_pMOBJ_HeapHead;
extern TaggedPayload *g_CycleManager_Current;
extern TaggedPayload *g_CM_obj_list;
void MOBJ_InitializeTaggedPayloadPool();
void MOBJ_InitializeDynamicPool();
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
typedef struct {
    uint8_t b0;
    uint8_t b1;
    uint8_t b2;
    uint8_t bit7 : 1;
    uint8_t bits : 6;
    uint8_t bit0 : 1;
} CycleFlagBytes;
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
typedef struct {
    uint32_t opcode;
    uint32_t animation;
    uint32_t vehicle;
    uint32_t count;
    uint32_t points;
    float speed;
} VehiclePathCommand;

typedef struct {
    uint32_t opcode;
    uint32_t objectId;
    Vector3 position;
    int32_t yaw;
    uint32_t active;
} VehicleCommand;
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
struct SecondaryMotionCommand {
    uint32_t opcode;
    uint32_t token;
    int32_t nodeId;
    int32_t flags;
    uint32_t clearSecondaryLookup;
};

struct AnimationStateCommand {
    uint32_t opcode;
    uint32_t animation;
    uint32_t token;
    uint32_t state;
};
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
struct ReplayCommand {
    uint32_t opcode;
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
struct PathCommand {
    uint32_t opcode;
    uint32_t args[4];
};
#endif

#endif
