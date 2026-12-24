#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "common/types.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "common/math.hpp"
#include "s2/motion_node_dc.hpp"
#endif

#define SHENMUE_NPC_JOIN_(a, b) a##b
#define SHENMUE_NPC_JOIN(a, b) SHENMUE_NPC_JOIN_(a, b)
#define SHENMUE_NPC_LAYOUT(condition) typedef char SHENMUE_NPC_JOIN(NpcLayout_, __LINE__)[(condition) ? 1 : -1]
#define SHENMUE_NPC_NOEXCEPT
namespace shenmue {
namespace s2 {

struct PakGlobalData;
namespace NpcHumanPakState {
enum Type { Empty, Requested, Ready, Attached };
}
struct NpcHumanPakSlot {
    NpcHumanPakState::Type state;
    PakGlobalData * SHENMUE_DC_PTR32 pak;
};
SHENMUE_NPC_LAYOUT(sizeof(NpcHumanPakSlot) == 8);
SHENMUE_NPC_LAYOUT(offsetof(NpcHumanPakSlot, pak) == 4);

static const std::uint32_t NPC_HUMAN_INDEX_MEMORY = SHEN_NAME4('N', 'P', 'C', 'I'), NPC_HUMAN_SLOT_MEMORY = SHEN_NAME4('N', 'P', 'C', 'H');
static const std::uint32_t NPC_BINARY_MEMORY = SHEN_NAME4('N', 'P', 'C', 'B'), NPC_ENTRY_MEMORY = SHEN_NAME4('N', 'P', 'C', 'C');
static const std::uint32_t NPC_AREA_ROUTE_MEMORY = SHEN_NAME4('S', 'T', 'R', 'L');
static const std::size_t kNpcEntryMemoryBytes = 0x73eac;
static const std::size_t kNpcAreaRouteMemoryBytes = 0x2000;

extern std::byte *npcHumanIndex;
extern NpcHumanPakSlot *npcHumanSlots;
extern std::byte *npcEntryStorage;
extern std::byte *npcAreaRouteStore;
extern std::uint32_t npcNewLoadState;
extern shen_name npcScheduleSeedNames[2];
extern std::uint32_t hasPendingNpcScheduleSeeds;
#if SHENMUE_IS_DC && SHENMUE_IS_S2
enum NpcRouteLiveState {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    NpcLiveMotionClip = 8, NpcLiveAreaRoute = 9, NpcLiveClockMotion = 14,
#else
    NpcLiveMotionClip = 7, NpcLiveAreaRoute = 8, NpcLiveClockMotion = 10,
#endif
};
struct NpcRouteLiveEntry;
extern const std::byte *pendingNpcScheduleSeeds;
void RestoreNpcScheduleSeedPayload(const void *payload);
void CaptureNpcScheduleSeedPayload(void *payload);
std::int32_t CaptureNpcRouteSeedData(const NpcRouteLiveEntry *entry, std::uint32_t *data);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
struct NpcAreaProfile {
    union {
        std::uint32_t selectorsOffset;
        shen_name * SHENMUE_DC_PTR32 selectors;
    };
    union {
        std::uint32_t filenameOffset;
        const char * SHENMUE_DC_PTR32 filename;
    };
    union {
        std::uint32_t motionFilesOffset;
        const char * SHENMUE_DC_PTR32 * SHENMUE_DC_PTR32 motionFiles;
    };
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::int16_t maximumLiveCount;
#else
    std::int8_t maximumLiveCount, minimumLiveCount;
#endif
    std::int16_t condition;
    union {
        std::uint32_t clipFilesOffset;
        const char * SHENMUE_DC_PTR32 * SHENMUE_DC_PTR32 clipFiles;
    };
    std::uint32_t reserved;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint32_t motionMode;
#else
    std::int8_t motionMode;
    std::int8_t actMask;
    std::uint16_t visibilityFlags;
#endif
};
SHENMUE_NPC_LAYOUT(sizeof(NpcAreaProfile) == 0x1c);
SHENMUE_NPC_LAYOUT(offsetof(NpcAreaProfile, maximumLiveCount) == 0x0c);
SHENMUE_NPC_LAYOUT(offsetof(NpcAreaProfile, condition) == 0x0e);
SHENMUE_NPC_LAYOUT(offsetof(NpcAreaProfile, clipFiles) == 0x10);
SHENMUE_NPC_LAYOUT(offsetof(NpcAreaProfile, motionMode) == 0x18);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
SHENMUE_NPC_LAYOUT(offsetof(NpcAreaProfile, minimumLiveCount) == 0x0d);
SHENMUE_NPC_LAYOUT(offsetof(NpcAreaProfile, actMask) == 0x19);
SHENMUE_NPC_LAYOUT(offsetof(NpcAreaProfile, visibilityFlags) == 0x1a);
extern std::int32_t npcPoolMinimum;
extern std::int32_t (*npcViewVisibilityCallback)(NpcRouteLiveEntry *entry);
std::int32_t AdjustedNpcStreamTarget();
std::int32_t UpdateNpcViewVisibility(NpcRouteLiveEntry *entry);
std::int32_t UpdateNpcPositionVisibility(NpcRouteLiveEntry *entry);
#endif
struct NpcMotionClipHeader {
    std::uint32_t boneCount, frameCount;
    std::byte reserved[0x38];
};
SHENMUE_NPC_LAYOUT(sizeof(NpcMotionClipHeader) == 0x40);
static const std::uint32_t NPC_AREA_PROFILE_MEMORY = SHEN_NAME4('N', 'P', 'C', 'A');
static const std::uint32_t NPC_MOTION_CLIP_MEMORY = SHEN_NAME4('N', 'P', 'C', 'M');
static const std::uint32_t NPC_BASE_MOTION_PROP_MEMORY = SHEN_NAME4('N', 'P', 'C', 'P');
static const std::uint32_t NPC_PROFILE_MOTION_PROP_MEMORY = SHEN_NAME4('N', 'P', 'C', 'p');
extern const Matrix4x4 *npcMotionClipFrames[8];
extern std::uint32_t npcMotionClipBoneCounts[8], npcMotionClipFrameCounts[8];
extern std::uint16_t npcMotionClipFallbackAnimations[8];
std::int32_t MatchNpcAreaSelector(shen_name selector, shen_name area);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void LoadNpcMotionClipFile(const char *filename, std::int32_t slot, std::uint16_t fallbackMotion);
#else
void LoadNpcMotionClipFile(const char *filename, std::int32_t slot);
#endif
std::int32_t ReadNPCArea(shen_name area, std::int32_t loadResources, const char *filename);
struct Character;
struct MotionWork;
struct NpcRouteLiveEntry;
struct NpcRouteSpline {
    Vector3 * SHENMUE_DC_PTR32 points;
    std::int32_t pointCount;
    float * SHENMUE_DC_PTR32 segmentLengths;
    std::int16_t startConnections[4], endConnections[4];
    float connectionLengths[8];
    float * SHENMUE_DC_PTR32 laneBounds;
    std::uint8_t * SHENMUE_DC_PTR32 auxiliary;
    shen_name name;
    std::uint32_t flags;
};
SHENMUE_NPC_LAYOUT(sizeof(NpcRouteSpline) == 0x4c);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteSpline, segmentLengths) == 8);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteSpline, laneBounds) == 0x3c);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteSpline, auxiliary) == 0x40);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteSpline, flags) == 0x48);
struct DateTime;
extern DateTime npcSavedDateTime;
extern std::int32_t npcSavedDateTimeFlag;
std::int32_t GetNpcSavedDateTimeFlag();
void SetNpcSavedDateTimeFlag();
std::int32_t ClearNpcSavedDateTimeFlag();
void SaveNpcDateTime();
struct NpcAreaRestriction {
    shen_name name;
    Vector3 center;
    float radius;
};
SHENMUE_NPC_LAYOUT(sizeof(NpcAreaRestriction) == 0x14);
SHENMUE_NPC_LAYOUT(offsetof(NpcAreaRestriction, center) == 4);
SHENMUE_NPC_LAYOUT(offsetof(NpcAreaRestriction, radius) == 0x10);
struct NpcRouteStateContextPrefix {
    NpcRouteLiveEntry * SHENMUE_DC_PTR32 owner;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    MotionWork * SHENMUE_DC_PTR32 motionWork;
#endif
    const NpcRouteSpline * SHENMUE_DC_PTR32 stateTable;
    std::int16_t startNode, endNode;
    std::uint8_t routeCount, activeRouteIndex;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::int16_t routeParameter;
    std::uint16_t stride;
    std::int16_t lowerParameter, upperParameter;
    std::int16_t activeNode, nextNode, activeSegment;
    std::int16_t previousSegment;
    std::int16_t pointCount;
#else
    std::uint16_t routeParameter, stride, extraStride, lowerParameter, upperParameter;
    std::int16_t activeNode, nextNode, activeSegment, previousSegment, pointCount;
    std::int16_t activeWindow, activePointBase;
    std::uint8_t routePending, routeType;
    float segmentLength;
#endif
    Vector3 spline[4];
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::int16_t activeWindow;
    std::uint16_t retained52;
    std::uint8_t routeType;
    std::uint8_t routePending;
    std::int16_t activePointBase;
    float segmentLength;
    std::int16_t sampledWindow, sampledPointBase, sampledRouteIndex, sampledParameter;
#else
    std::int16_t sampledWindow, sampledPointBase, sampledRouteIndex;
    std::uint16_t sampledParameter;
#endif
    Vector3 position;
    shen_name scriptOwner;
    std::uint32_t flags, routeFlags, moveFlags;
    std::uint8_t phase, savedPhase, moveState, stairFlags;
    NpcRouteLiveEntry * SHENMUE_DC_PTR32 other;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint8_t retained88, avoidanceFlags, avoidanceResult;
#else
    std::uint8_t retained88;
    std::int8_t avoidanceFlags;
    std::uint8_t avoidanceResult;
#endif
    std::int8_t avoidanceAuxiliary;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::byte retained8c[4];
    Vector3 scenePosition, localPosition;
    Vector3 previousPosition;
    Vector3 moveTarget, savedSplinePosition, savedMoveTarget;
    std::byte retainedd8[0x0c];
#else
    Vector3 scenePosition, localPosition, moveTarget, savedSplinePosition, savedMoveTarget;
#endif
    float motionStep;
    Vector3i savedEuler;
    std::int32_t tangentYaw;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint32_t retainedf8, retainedfc;
#else
    std::uint32_t retainedf8, targetYaw, retainedfc;
#endif
    std::int32_t maximumYawStep;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint32_t targetYaw;
    Vector3 sceneTarget;
    std::int16_t targetParameter;
    std::uint16_t stuckCounter;
    Vector3 targetOrigin;
    std::int32_t arrivalYaw;
    Vector3 * SHENMUE_DC_PTR32 appliedMovement;
    std::byte retained12c[4];
    MotionWork * SHENMUE_DC_PTR32 motionWork;
#else
    std::uint16_t motion, stuckCounter;
    std::int32_t arrivalYaw;
    Vector3 targetOrigin, sceneTarget, targetPosition;
#endif
    float motionScale;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint16_t motion;
    std::uint8_t field13a, field13b;
    float retained13c, laneOffset, savedLaneOffset;
    float lateralPosition, laneHigh, laneLow;
#else
    std::int8_t floor;
    std::uint8_t field13b;
    std::uint16_t doorMotion;
    float laneOffset, savedLaneOffset, lateralPosition, laneHigh, laneLow;
#endif
    float segmentLaneHigh, segmentLaneLow, nextLaneHigh, nextLaneLow;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    float minimumLaneHigh, maximumLaneLow, interpolatedLaneHigh, interpolatedLaneLow;
    float laneStep;
    float movementProgress;
    std::int16_t currentAreaPoint, pendingAreaPoint;
    std::uint32_t doorMotion;
#else
    float interpolatedLaneHigh, interpolatedLaneLow, laneStep, movementProgress;
    std::uint16_t currentAreaPoint, pendingAreaPoint;
#endif
    shen_name otherName;
    Vector3 doorPosition;
    std::uint8_t avoidancePhase;
    std::int8_t stairRemaining;
    std::uint16_t stairCount;
    Vector3 stairTarget;
    std::int32_t stairYaw;
    float stairMotionFrames;
    NpcRouteLiveEntry * SHENMUE_DC_PTR32 followingEntry;
    float followingDistance;
    std::int16_t routePath[72];
    std::int8_t routeConnections[72];
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::int16_t doorWaitFrames, avoidanceWaitFrames;
#else
    std::int16_t doorWaitFrames, avoidanceWaitFrames, laneCorrectionFrames, obstructionFrames;
#endif
    std::int32_t pauseStartTime;
};
struct NpcTimedMotionSlotPrefix {
    shen_name name;
    Character * SHENMUE_DC_PTR32 character;
    std::uint16_t occupied, motion;
    std::byte retained0c[4];
    TimedNodeMotion animation;
    Vector3 offset;
};
struct NpcAreaAnimationScriptPrefix {
    std::uint32_t retained00;
    std::uint16_t flags;
};
struct NpcMotionAttachment {
    std::uint16_t flags, motion;
    float frame;
};
struct NpcLocalBranchTrigger {
    std::uint32_t packedCondition, parameter;
    std::int8_t target;
    std::byte retained09;
    std::uint16_t commandOffset;
};
struct NpcRouteLiveEntry {
    shen_name name;
    Character * SHENMUE_DC_PTR32 node;
    MotionWork * SHENMUE_DC_PTR32 motionWork;
    std::byte retained0c[4];
    NpcRouteLiveEntry * SHENMUE_DC_PTR32 previous, * SHENMUE_DC_PTR32 next;
    std::byte * SHENMUE_DC_PTR32 scriptRecord;
    std::int32_t (* SHENMUE_DC_PTR32 stateCallback)(NpcRouteLiveEntry *entry);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::byte retained20[4];
#endif
    NpcRouteStateContextPrefix stateContext;
    std::int8_t routeMotionState;
    std::uint8_t opcodeFlags;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::int8_t primarySlotIndex;
#if SHENMUE_S2_GCC295
    std::int8_t opcodeByte;
#else
    std::uint8_t opcodeByte;
#endif
    std::int8_t controlRowIndex, nextControlRowIndex;
    std::int8_t ownerRowIndex;
    std::int8_t nextOwnerRowIndex;
#else
    std::int8_t primarySlotIndex, opcodeByte, controlRowIndex, nextControlRowIndex, ownerRowIndex, nextOwnerRowIndex;
#endif
    std::int8_t animationRepeats, animationRepeatGroups;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint16_t waitParameter;
    std::uint16_t commandFlags;
    std::uint16_t retained2c6;
#else
    std::uint16_t waitParameter, commandFlags, retained2c6;
#endif
    std::int16_t areaTransitionFrames;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::byte retained2ca[2];
#else
    std::uint16_t visibilityCullCount;
#endif
    const NpcAreaAnimationScriptPrefix * SHENMUE_DC_PTR32 specialAnimationContext;
    std::uint32_t retained2d0;
    NpcRouteLiveEntry * SHENMUE_DC_PTR32 areaPointPrevious, * SHENMUE_DC_PTR32 areaPointNext;
    NpcTimedMotionSlotPrefix * SHENMUE_DC_PTR32 timedMotionHandle;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint32_t controlFlags;
    std::uint32_t attachmentFrameCounter;
#else
    std::uint32_t controlFlags, attachmentFrameCounter;
#endif
    NpcMotionAttachment motionAttachments[3];
    std::uint32_t flags;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::byte retained304[2];
#endif
    std::int16_t humanPackageIndex;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint8_t scheduleProgress, retained309;
    std::uint8_t liveState, retained30b, previousLiveState, specialMotionPhase, streamRouteChangeKind;
    std::int8_t fadeCounter;
    std::int8_t routeQueryState, pendingRouteQueryState;
    std::byte retained312[2];
    std::int16_t currentAreaPoint;
    std::int16_t pendingAreaPoint;
    std::int16_t animationFrame;
    std::uint16_t streamRetryTicks, retained31c, currentMotionId;
#else
    std::uint8_t scheduleProgress, retained309, liveState, retained30b, previousLiveState, specialMotionPhase, streamRouteChangeKind;
    std::int8_t fadeCounter, routeQueryState, pendingRouteQueryState;
    std::byte retained312[1];
    std::int8_t eyeControlProfile, routeEyeMode;
    std::byte retained2eb[1];
    std::int16_t currentAreaPoint, pendingAreaPoint, animationFrame;
    std::uint16_t streamRetryTicks;
    std::int8_t retained31c, loadHumanResult;
    std::uint16_t currentMotionId;
#endif
    std::uint32_t packedMoveFlags;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::byte retained324;
    std::int8_t streamCost;
    std::int8_t localBranchCount, globalBranchCount;
#else
    std::int8_t retained324, streamCost, localBranchCount, globalBranchCount;
#endif
    NpcLocalBranchTrigger localBranches[4];
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    float motionSpeed;
    std::byte retained35c[4];
    float streamSortKey;
    std::byte retained364[4];
    float forcedY;
    std::byte retained36c[8];
#else
    float motionSpeed, streamSortKey, forcedY, streamDistanceBias;
#endif
    std::int32_t waitStartTime, waitDuration;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    const std::byte * SHENMUE_DC_PTR32 currentCommand, * SHENMUE_DC_PTR32 branchCommandStart;
    const std::byte * SHENMUE_DC_PTR32 loopCommand;
    const std::byte * SHENMUE_DC_PTR32 nextTimedCommand;
#else
    const std::byte *SHENMUE_DC_PTR32 currentCommand, *SHENMUE_DC_PTR32 branchCommandStart, *SHENMUE_DC_PTR32 loopCommand, *SHENMUE_DC_PTR32 nextTimedCommand;
#endif
    std::int32_t nextTimedCommandTime;
    shen_name loadHumanName;
    Vector3i rotation;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    Vector3 localPosition, worldPosition;
    Vector3 previousPosition;
    Vector3i alternateRotation;
    Vector3 alternatePosition, alternateWorldPosition;
    Vector3 specialMotionTarget;
    Vector3 specialMotionRestorePosition;
    Vector3 streamCenter;
#else
    Vector3 localPosition, worldPosition, specialMotionTarget, specialMotionRestorePosition, streamCenter;
#endif
    float streamRadius;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    shen_name attachedCharacter;
    Vector3 attachmentOffset;
    std::byte retained420[4];
    std::int32_t attachmentYaw;
    std::byte retained428[8];
    std::int32_t poolIndex, loadHumanResult;
    std::uint32_t areaLookFrames;
#else
    std::int16_t poolIndex;
    std::uint16_t retained3ae, streamingCountdown, areaLookFrames, retained3b4;
    std::int16_t counter3b6;
#endif
};
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
SHENMUE_NPC_LAYOUT(sizeof(NpcRouteStateContextPrefix) == 0x270);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, motionWork) == 4);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, stateTable) == 8);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, routePending) == 0x2a);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, routeType) == 0x2b);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, flags) == 0x78);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, routeFlags) == 0x7c);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, phase) == 0x84);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, routeConnections) == 0x21c);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, motionStep) == 0xcc);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, arrivalYaw) == 0xf4);
SHENMUE_NPC_LAYOUT(sizeof(NpcRouteLiveEntry) == 0x3b8);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, stateContext) == 0x20);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, flags) == 0x2d8);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, routeMotionState) == 0x290);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, visibilityCullCount) == 0x2a2);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, localBranches) == 0x300);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, motionSpeed) == 0x330);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, worldPosition) == 0x378);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, loadHumanName) == 0x35c);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, poolIndex) == 0x3ac);

#endif
struct NpcRouteResetGroupHeader {
    shen_name area;
    std::uint32_t retained04;
};
struct NpcRouteResetEntry {
    shen_name character;
    union {
        std::int32_t nodeOffset;
        Character * SHENMUE_DC_PTR32 node;
    };
    std::int32_t routeNode, parameter;
    std::uint32_t parameterStep;
    Vector3 previousPosition, position;
};
struct NpcTransitionRuntimeSlot {
    shen_name character;
    Vector3 position;
    std::int16_t yaw, visibility;
    const std::uint16_t * SHENMUE_DC_PTR32 motionSequence;
    Character * SHENMUE_DC_PTR32 node;
    std::int8_t animationSlot, motionCursor;
    std::byte retained1e[2];
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    float controllerToggle;
#endif
};
SHENMUE_NPC_LAYOUT(sizeof(NpcTimedMotionSlotPrefix) == 0x3c);
SHENMUE_NPC_LAYOUT(offsetof(NpcTimedMotionSlotPrefix, animation) == 0x10);
SHENMUE_NPC_LAYOUT(offsetof(NpcTimedMotionSlotPrefix, offset) == 0x30);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
SHENMUE_NPC_LAYOUT(sizeof(NpcRouteStateContextPrefix) == 0x294);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, flags) == 0x74);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, routeFlags) == 0x78);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, stateTable) == 4);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, motionStep) == 0xe4);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, motionWork) == 0x130);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, motionScale) == 0x134);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, position) == 0x64);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, phase) == 0x80);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, localPosition) == 0x9c);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, targetYaw) == 0x104);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, doorMotion) == 0x180);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, otherName) == 0x184);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, doorPosition) == 0x188);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, avoidancePhase) == 0x194);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, stairTarget) == 0x198);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteStateContextPrefix, routeConnections) == 0x244);
#endif
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
SHENMUE_NPC_LAYOUT(sizeof(NpcRouteLiveEntry) == 0x43c);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, node) == 4);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, stateContext) == 0x24);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, routeMotionState) == 0x2b8);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, ownerRowIndex) == 0x2be);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, specialAnimationContext) == 0x2cc);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, timedMotionHandle) == 0x2dc);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, controlFlags) == 0x2e0);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, flags) == 0x300);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, fadeCounter) == 0x30f);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, currentAreaPoint) == 0x314);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, streamCost) == 0x325);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, loadHumanName) == 0x390);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, poolIndex) == 0x430);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, loadHumanResult) == 0x434);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, scriptRecord) == 0x18);
SHENMUE_NPC_LAYOUT(offsetof(NpcRouteLiveEntry, worldPosition) == 0x3ac);
#endif
SHENMUE_NPC_LAYOUT(sizeof(NpcRouteResetGroupHeader) == 8);
SHENMUE_NPC_LAYOUT(sizeof(NpcRouteResetEntry) == 0x2c);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
SHENMUE_NPC_LAYOUT(sizeof(NpcTransitionRuntimeSlot) == 0x20);
#else
SHENMUE_NPC_LAYOUT(sizeof(NpcTransitionRuntimeSlot) == 0x24);
#endif
SHENMUE_NPC_LAYOUT(offsetof(NpcTransitionRuntimeSlot, node) == 0x18);
extern NpcAreaRestriction npcAreaRestrictions[8];
extern std::int32_t npcAreaRestrictionCount, npcScheduleFloor;
bool FindNpcIntersectionInScene(Vector3 &position, std::uint32_t moveFlags);
std::int32_t npcSetAreaName(shen_name name, const Vector3 *center, float radius, std::int32_t enabled);
extern std::int32_t npcActiveStreamCost;
extern std::int32_t npcPoolTarget;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
extern std::uint8_t npcSlotFlags[0x1b6];
#else
extern std::uint8_t *npcSlotFlags;
extern std::int32_t npcEntryCapacity;
#endif
extern NpcRouteResetGroupHeader *npcRouteResetGroup;
extern shen_name npcLoadedArea;
shen_name GetNpcAreaPointOwnerName(std::int32_t point);
shen_name GetNpcAreaPointAreaName(std::int32_t point);
shen_name npcFindAreaPointOccupant(shen_name owner);
extern NpcTransitionRuntimeSlot npcTransitionRuntimeSlots[4];
std::uint32_t EV_NPC_NewLoadSw(std::uint32_t state) SHENMUE_NPC_NOEXCEPT;
std::int32_t npcLoadFromPak(shen_name name) SHENMUE_NPC_NOEXCEPT;
std::int32_t npcCancelHumanPak(shen_name name);
std::int32_t npcReleasePak(shen_name name);
void ResetNpcRouteContext(NpcRouteStateContextPrefix *context);
void ReleaseNpcRouteStream(NpcRouteLiveEntry *entry);
std::int32_t BeginNpcRouteStreamOut(NpcRouteLiveEntry *entry, std::int32_t forced);
std::int32_t UpdateNpcStreamFade(NpcRouteLiveEntry *entry);
void ReleaseNpcTransitionRoutePackages();
void ReleaseNpcTransitionSlotPackages();
void ReleaseNpcTransitionHumanPackages();
std::int32_t EV_ResetFreeTalkFlags();
std::int32_t PrepareNpcAllFromArray();
std::int32_t npcReleaseUnusedStreams();
namespace HLib {
struct Task;
}
extern HLib::Task *npcRegistryTask;
extern std::int32_t npcAuthoredEntryCount, npcRouteEntryCount, npcRouteTableReady;
extern std::uint32_t npcFrameCount;
extern std::int32_t npcScheduleRecordCount;
extern std::byte * SHENMUE_DC_PTR32 *npcScheduleRecords;
extern NpcRouteSpline *npcScriptRouteTable;
void InitializeNpcRouteContext(NpcRouteLiveEntry *entry);
void ResetNpcRouteAvoidance(NpcRouteStateContextPrefix *context);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void InitializeNpcLocomotionProfile(Character *character, NpcRouteStateContextPrefix *context);
#else
std::int32_t InitializeNpcLocomotionProfile(Character *character, NpcRouteStateContextPrefix *context);
#endif
void InitializeNpcRouteMotion(Character *character, NpcRouteStateContextPrefix *context, float scale);
std::int32_t TickNpcRouteStair(Character *character, NpcRouteStateContextPrefix *context);
bool RequestNpcRouteMotion(Character *character, NpcRouteStateContextPrefix *context, std::int32_t explicitRequest);
void ResetNpcScriptContext(NpcRouteStateContextPrefix *context);
std::int32_t CreateScriptNpcRouteSlot(shen_name name);
std::int32_t StartNpcScriptAreaRoute(shen_name name, shen_name oldPoint, shen_name newPoint, std::int32_t yaw);
std::int32_t InitializeNpcMovement(shen_name name, NpcRouteSpline *routes, const Vector3 *origin, std::int32_t yaw);
void InitializeNpcInterpreterState(NpcRouteLiveEntry *entry, std::int32_t slot);
void LoadNPCFiles(NpcRouteSpline *routes);
HLib::Task *npc_Callback_Enqueue(std::int8_t index, std::int32_t act, shen_name area);
void NPC_Route_Control();
void LoadCurrentNpcSchedule(const char *filename, std::int32_t loadResources);
char *GetNpcScheduleFilename();
std::uint32_t GetNpcScheduleVersion();
std::byte *GetNpcScheduleEntryData();
extern std::int32_t npcScheduleAreaPointCount, npcScheduleRouteCount;
extern NpcRouteLiveEntry *npcCrowdHead, *npcCrowdBookmark;
extern std::uint16_t npcRouteMovementMask;
extern std::uint8_t npcUsesMainSchedule;
extern std::int8_t npcRouteMovementCursor;
extern NpcRouteStateContextPrefix *npcActiveRouteContext;
extern Character *npcRouteCharacter;
extern MotionWork *npcRouteMotionWork;
extern NpcRouteLiveEntry *npcRouteOwner;
extern NpcRouteLiveEntry *npcSceneRouteOwner;
extern shen_name npcPreviewRouteName, npcPreviewRouteArea;
extern Vector3 npcRouteTarget;
std::int32_t ResumeNpcRouteAfterSceneChange(shen_name name);
std::int32_t StopNpcScriptRoute(NpcRouteStateContextPrefix *context, shen_name name, std::int32_t yaw);
bool SetNpcRouteYaw(shen_name name, std::int32_t yaw);
std::int32_t TickNpcRouteStateContext(NpcRouteStateContextPrefix *context);
std::uint32_t SelectNpcRouteMovementSlot();
bool QueryNpcSceneCheck(shen_name name);
std::int32_t SelectNpcSpecialMotion(NpcRouteLiveEntry *entry, std::int32_t age, std::int32_t sex, std::int32_t profile);
std::int32_t SelectNpcIdleSpecialMotion(NpcRouteLiveEntry *entry, std::int32_t age, std::int32_t sex, std::int32_t profile);
std::uint32_t SelectNpcAreaTransitionMotion(const NpcRouteLiveEntry *entry);
void ResumeNpcAreaSpecialMotion(NpcRouteLiveEntry *entry);
std::int32_t TickNpcSpecialMotion(NpcRouteLiveEntry *entry);
void UpdateNpcMotionAttachments(NpcRouteLiveEntry *entry);
std::int32_t AcquireNpcRuntimeEntryForScript(shen_name name, NpcRouteLiveEntry **entry);
bool BeginNpcSpecialMotion(shen_name name);
std::int32_t BeginNpcFollowingMotion(shen_name name);
std::int32_t StopNpcFollowingMotion(shen_name name);
std::int32_t SetNpcSpecialRouteQueryPaused(shen_name name, std::int32_t enabled);
bool IsNpcSpecialTargetWithinRange(Character *character, const NpcRouteLiveEntry *entry);
bool CheckNpcSpecialMotionTarget(shen_name name, Character *character);
bool EndNpcSpecialMotion(shen_name name);
bool RequestNpcSpecialMotionTarget(shen_name name, const Vector3 *target);
bool ResetNpcSpecialMotionTarget(shen_name name);
bool RequestNpcSpecialMotionLookTarget(shen_name name, const Vector3 *target);
bool ResetNpcSpecialMotionLookTarget(shen_name name);
bool MoveForNpcInData(NpcRouteLiveEntry *entry, shen_name area, std::int32_t apply);
std::int32_t RequestNpcSceneRoute(shen_name name, shen_name area);
extern std::int32_t npcTransitionsEnabled;
void InitializeNpcRouteResetGroups(NpcRouteResetGroupHeader *groups);
std::int32_t IsNpcRegistryTaskActive() SHENMUE_NPC_NOEXCEPT;
std::uint32_t GetNpcNewLoadState() SHENMUE_NPC_NOEXCEPT;
std::int32_t npcGetCurrentTimeSimState();
std::int32_t npcSetCurrentTimeSimStateEnabled();
std::int32_t ResetCurrentTimeSimState();
void npcAdvanceTime(std::int32_t hour, std::int32_t minute);
void SimulateNpcScheduleTime(std::int32_t startTime, std::int32_t endTime, std::int32_t onlyUninitialized);
std::int32_t EV_npcStreamOrLoadHuman(shen_name name);
void RestorePendingNpcScheduleSeeds(std::int32_t currentTime);
void InterpretNpcScheduleEntry(NpcRouteLiveEntry *entry, std::int32_t currentTime);
std::int32_t ExecuteNpcScheduleOpcode(NpcRouteLiveEntry *entry, std::int32_t currentTime);
std::int32_t QueueNpcMotionAttachment(NpcRouteLiveEntry *entry, std::uint16_t motion, std::int32_t flags, std::int32_t slot);
void ClearNpcMotionAttachment(NpcRouteLiveEntry *entry, std::int32_t slot);
void ReleaseNpcTimedMotion(NpcRouteLiveEntry *entry);
NpcRouteLiveEntry *FindNpcRouteEntry(shen_name name) SHENMUE_NPC_NOEXCEPT;
std::int32_t npcGetPosFor(shen_name name, Vector3 *position);
std::int32_t GetNpcRestingMotion(const Character *character);
struct PakAfsPartition;
extern PakAfsPartition *npcHumansAfs;
extern std::int32_t npcHumansReady;
extern std::int32_t npcHumansInUse, npcHasCachedPak;
extern std::size_t npcLargestSceneBlock;
void npcSetupHumans();
extern std::int32_t npcLastHumanLoadResult;
extern NpcTimedMotionSlotPrefix npcTimedMotionSlots[2];
extern std::int32_t npcTimedMotionCount;
bool AllocateNpcTimedMotion(NpcRouteLiveEntry *entry);
bool ResumeNpcTimedMotion(NpcRouteLiveEntry *entry);
void UpdateStreamedNpcMotion(NpcRouteLiveEntry *entry);
void BindNpcRouteMotionWork(NpcRouteStateContextPrefix *context, shen_name name, MotionWork *work);
void BindNpcRouteAppliedMovement(NpcRouteStateContextPrefix *context, shen_name name);
std::int32_t npcLoadHuman(shen_name packageName, shen_name characterName, std::uint32_t flags);
void SetNpcRouteMotionState(NpcRouteStateContextPrefix *context, shen_name name, std::int32_t operation);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void BindNpcRouteCharacter(NpcRouteLiveEntry *entry);
#else
void BindNpcRouteCharacter(NpcRouteLiveEntry *entry, std::int32_t rebinding);
void RebindNpcRouteCharacters();
#endif
std::int32_t RequestNpcStreamLoad(NpcRouteLiveEntry *entry);
std::int32_t EV_ForceLoadNpc(shen_name name);
std::int32_t EV_npcLockUnlock(shen_name name);
void ResumeNpcMotionAfterUnlock(NpcRouteLiveEntry *entry);
void ResumeNpcScheduleMotion(NpcRouteLiveEntry *entry);
std::uint16_t SelectNpcWalkingMotion(const Character *character);
std::int32_t SelectNpcProfileMotion(Character *character, std::int32_t age, std::int32_t sex, std::int32_t profile);
std::uint32_t IsNpcRouteActive(shen_name name);
bool IsNpcRouteContextMoving(const NpcRouteStateContextPrefix *context);
bool IsNpcRouteMoving(shen_name name);
float GetNpcRouteCurrentStep(shen_name name);
std::int32_t GetNpcRouteAvoidanceSide(shen_name name);
std::int32_t QueryNpcRouteLiveState(shen_name name);
std::int32_t GetNpcRouteMotionMode(shen_name name);
NpcRouteStateContextPrefix *FindNpcRouteStateContext(shen_name name);
std::int32_t IsNpcRouteReady(shen_name name);
std::int32_t GetNpcRouteCurrentParameter(shen_name name);
std::int32_t GetNpcRouteLowParameter(shen_name name);
std::int32_t GetNpcRouteHighParameter(shen_name name);
std::int32_t GetNpcRouteStride(shen_name name);
std::int32_t GetNpcRouteMaximumParameter(shen_name name);
std::int32_t FindNearestNpcRouteParameter(shen_name name, const Vector3 *position);
std::int32_t SampleNpcRoute(shen_name name, std::int32_t parameter, Vector3 *position, std::int32_t *yaw);
float QueryNpcRouteGeometry(shen_name name, std::int32_t parameter, std::int32_t mode, float *low, float *high);
float GetNpcRouteSegmentLength(shen_name name, std::int32_t parameter);
bool QueryNpcCameraMotionProfile(shen_name name, std::uint32_t flags);
bool IsNpcSceneMotionPlaying(shen_name name);
bool QueryNpcSceneMotionPlaying(shen_name name);
std::int32_t IsNpcRouteLoadedOrVisible(shen_name name) SHENMUE_NPC_NOEXCEPT;
std::int32_t NpcWait() SHENMUE_NPC_NOEXCEPT;
std::int32_t CountNpcLiveStreams() SHENMUE_NPC_NOEXCEPT;
std::int32_t npcGetCanInteract(shen_name name);
bool CanNpcEnterScenario(shen_name name);
NpcRouteLiveEntry *WarmStartNpcRoute(shen_name name);
std::int32_t EV_CheckWarmStartNpcRoute(shen_name name);
std::int32_t PrepareNpcRouteReload(shen_name name);
std::int32_t IsNpcRouteReloadPrepared(shen_name name);
std::int32_t EV_npcFree(shen_name name);
std::int32_t EV_npcUpdateFlags(shen_name name);
std::int32_t EV_npcUnknownFunc(shen_name name);
std::uint32_t SetNpcRouteControlHold(shen_name name, std::int32_t enabled);
std::int32_t GetNpcScriptRouteCompletion(shen_name name);
static const std::uint8_t npcMotionRigScales[] = {11, 11, 11, 10, 10, 11, 12, 12, 12, 12, 11, 10, 10, 11, 11, 10};
float GetNpcMotionRigScale(const Character *character);
void SetNpcLocomotionScale(NpcRouteStateContextPrefix *context, shen_name name, float scale);
void SetNpcScriptRouteSpeed(NpcRouteStateContextPrefix *context, shen_name name, float scale);
extern Vector3 npcRouteOrigin;
extern NpcRouteSpline *npcRouteNodes;
static const Matrix4x4 npcSplineBasis = {SHEN_FIELD(rows){
    {-0.16666667f, 0.5f, -0.5f, 0.16666667f}, {0.5f, -1.0f, 0.0f, 0.66666669f}, {-0.5f, 0.5f, 0.5f, 0.16666667f}, {0.16666667f, 0.0f, 0.0f, 0.0f}}};
std::int32_t SampleNpcRouteNodeWindow(shen_name name, std::int32_t parameter, const Vector3 *start, Vector3 *position, std::int32_t *yaw, std::int32_t step);
void InitializeNpcRouteTable(NpcRouteSpline *routes, std::int32_t storedClearance);
void ProjectNpcRouteHeights(NpcRouteSpline *routes);
void RebuildNpcRouteLanes(NpcRouteSpline *routes, std::int32_t measure, std::int32_t sampleStep);
void BuildNpcSplineInterpolationMatrix(Matrix4x4 *matrix, float parameter);
std::int32_t SampleNpcSplineWindow(const Vector3 *points, std::int32_t pointCount, float parameter, Vector3 *position);
std::int32_t InterpolateNpcSplineNormalized(const Vector3 *points, std::int32_t pointCount, std::int32_t parameter, Vector3 *position);
void MeasureNpcRouteClearance(const Vector3 &start, const Vector3 &end, float &left, float &right, std::uint32_t moveFlags, std::int32_t step);
std::int32_t CheckNpcRouteIntersections(
    const Vector3 *points, std::int32_t pointCount, float *bounds, std::int32_t sampleStep, std::uint32_t moveFlags, std::uint8_t *auxiliary);
void SetNpcScriptRouteFlag(NpcRouteStateContextPrefix *context, shen_name name, std::int32_t operation, std::uint32_t flags);
#endif

void npcInitData();
void AllocateNPCH();
void ClearNpcHumanSlots();
bool npcInitDataInternal();
void InitializeNpcEntryStorage();
bool InitializeNpcAreaRouteStore();
void ResetNpcLoadState();
void ResetNpcScheduleSeeds();

struct NpcAreaPoint;

struct NpcFileState {
    std::byte retained00[4];
    union {
        std::byte * SHENMUE_DC_PTR32 binaryStorage;
        std::uint32_t * SHENMUE_DC_PTR32 binaryWords;
    };
    NpcRouteSpline * SHENMUE_DC_PTR32 routes;
    NpcAreaPoint * SHENMUE_DC_PTR32 points;
    std::byte * SHENMUE_DC_PTR32 * SHENMUE_DC_PTR32 records;
    std::byte * SHENMUE_DC_PTR32 origins;
    NpcRouteResetGroupHeader * SHENMUE_DC_PTR32 resetGroups;
    std::byte * SHENMUE_DC_PTR32 entries;
    std::int32_t act;
    shen_name area;
    char filename[32];
    std::uint32_t capacity;
    std::uint32_t version;
    std::uint32_t flags;
};
SHENMUE_NPC_LAYOUT(sizeof(NpcFileState) == 0x54);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, binaryStorage) == 4);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, binaryWords) == 4);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, routes) == 8);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, points) == 0xc);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, records) == 0x10);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, origins) == 0x14);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, resetGroups) == 0x18);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, entries) == 0x1c);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, act) == 0x20);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, area) == 0x24);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, filename) == 0x28);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, capacity) == 0x48);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, version) == 0x4c);
SHENMUE_NPC_LAYOUT(offsetof(NpcFileState, flags) == 0x50);
extern NpcFileState g_npcFileState;

} // namespace s2
} // namespace shenmue
#undef SHENMUE_NPC_JOIN_
#undef SHENMUE_NPC_JOIN
#undef SHENMUE_NPC_LAYOUT
#undef SHENMUE_NPC_NOEXCEPT

#endif
