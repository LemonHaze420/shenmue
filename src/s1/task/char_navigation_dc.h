#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CHAR_NAVIGATION_HPP)
#define SHENMUE_S1_TASK_CHAR_NAVIGATION_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "common/math_dc.h"
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

bool PATW_Allocate(Character *character);
int32_t PATW_HandleCommand(Character *character, const int32_t *arguments);
void PTMV_Allocate(Character *character);
void PTMV_ControlTrailFollow(Character *character, Character *source, uint8_t mode, bool stop);
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#define COMPONENT_PTTM ((shen_name)(SHEN_NAME4('P', 'T', 'T', 'M')))
struct PartyTimeWork {
    Character *leader;
    Character *follower;
    uint8_t state;
    uint8_t mode;
    SHEN_BYTE retained0a[2];
};


void PTTM_Callback(Character *character, void *payload);
#endif
void PTTM_Allocate(Character *character);

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#define COMPONENT_W3DW ((shen_name)(SHEN_NAME4('W', '3', 'D', 'W')))
enum Walk3DFlags SHEN_ENUM_BASE(uint32_t) {
    W3D_SnapPosition = 0x00800000,
    W3D_NewSegment = 0x01000000,
    W3D_Finished = 0x02000000,
    W3D_Disabled = 0x04000000,
    W3D_KeepYaw = 0x08000000,
    W3D_KeepPitch = 0x10000000,
    W3D_SelfScheduled = 0x20000000,
    W3D_FromCurrentPosition = 0x40000000,
    W3D_Enabled = 0x80000000
};
enum Walk3DEndMode SHEN_ENUM_BASE(uint32_t) { W3D_Stop = 0xff573300, W3D_Loop = 0xff573301, W3D_Restart = 0xff573302 };

#endif

struct Walk3DPathKey {
    Vector3 position;
    float radius;
    uint32_t event;
};

bool W3DW_Allocate(Character *character);
void W3DW_SetupPath(Character *character, Walk3DPathKey *path, uint32_t scriptFlags);
bool W3DW_Activate(Character *character, float step, int32_t *mode);
uint32_t W3DW_GetState(Character *character);
void W3DW_EditPathPoint(Walk3DPathKey *path, int32_t index, const uint32_t *values);
void W3DW_SetDisabled(Character *character, bool disabled);
void W3DW_ResetSegment(Character *character, uint16_t index);

bool LNWK_Allocate(Character *character);
void LNWK_BeginPath(Character *character, SHEN_BYTE *taskData, int32_t pathOffset, int32_t yawTableOffsetOrLimit, uint32_t flags);
bool LNWK_SetMoveScaleAndGetPathCommand(Character *character, float scale, int32_t *command);
int32_t LNWK_GetStatus(Character *character);
void LNWK_PatchPathNode(SHEN_BYTE *taskData, int32_t pathOffset, int32_t nodeIndex, uint32_t xBits, uint32_t zBits, uint32_t radiusBits, uint32_t typeBits);
void LNWK_SetYawBase(Character *character, int32_t yawBase);
#pragma pack(push, 1)
struct LineWalkPathNode {
    int16_t command;
    int16_t type;
    float x;
    float z;
    float radius;
};
#pragma pack(pop)

#pragma pack(push, 1)

struct LineWalkCircleConstraint {
    Vector2 start;
    Vector2 end;
    Vector2 center;
    float radius;
    int32_t angleStart;
    int32_t angleEnd;
};
#pragma pack(pop)

#pragma pack(push, 1)

struct LineWalkWork {
    uint8_t state;
    uint8_t motionMode;
    uint8_t turnAnimationIndex;
    uint8_t reserved03;
    uint16_t animationState;
    int16_t savedAnimationId;
    const int16_t *turnAnimationTable;
    float savedAnimationRate;
    uint32_t segmentIndex;
    int32_t segmentCount;
    uint8_t flags;
    uint8_t flagByte1;
    uint8_t flagByte2;
    uint8_t flagByte3;
    int32_t yawBase;
    int32_t yawTarget;
    int32_t yawOffset;
    int32_t yawLimit;
    Vector3 motion;
    int32_t reserved3c;
    LineWalkPathNode *paths;
    Vector2 obstaclePosition;
    float collisionRadius;
    int32_t command;
    Vector2 position;
    LineWalkCircleConstraint constraint;
    SHEN_BYTE reserved84[4];
};
#pragma pack(pop)

struct LineWalkQuery {
    Character *character;
    LineWalkWork *work;
};

struct Walk3DArc {
    Vector3 previousPosition;
    Vector3 exitPosition;
    Vector3 center;
    Vector3 tangent;
    Vector3 radiusAxis;
    Vector3 binormal;
};

struct Walk3DWork {
    uint32_t flags;
    int16_t index;
    int16_t count;
    int32_t mode;
    Walk3DEndMode pathEndMode;
    int32_t yaw;
    int32_t pitch;
    float step;
    Walk3DPathKey *path;
    Vector3 currentPosition;
    Walk3DArc arc;
};

struct Walk3DSegment {
    int16_t currentIndex;
    int16_t nextIndex;
    Vector3 delta;
    float distance;
};

struct PartyTrailSegment {
    Vector3 source;
    Vector3 offset;
};

struct PartyWork {
    Character *source;
    Character *owner;
    uint8_t active;
    uint8_t mode;
    SHEN_BYTE reserved12[2];
    uint32_t savedMotionFlags;
    uint8_t savedBlendMode;
    SHEN_BYTE reserved19;
    uint16_t savedBlendFrames;
    float savedPlaybackRate;
    float savedInterpolationAmount;
    uint32_t savedMotionEnabled;
    uint8_t needsPathInitialization;
    SHEN_BYTE reserved29[3];
    uint32_t runLatch;
    float followSpeedScale;
    float walkDistance;
    float runDistance;
    float lateralOffset;
    float forwardOffset;
    float walkStep;
    float runStep;
    uint32_t moveState;
    uint16_t animationId;
    uint16_t reserved52;
    PartyTrailSegment latest;
    PartyTrailSegment trail[50];
    int32_t trailWriteIndex;
    int32_t trailTargetIndex;
    float sourceSteps[5];
    float sourceStepSum;
    int32_t sourceStepCursor;
    float averageSourceStep;
    float currentStep;
    int32_t followerYaw;
};

struct TimedPartyWork {
    Character *source;
    Character *owner;
    uint8_t active;
    uint8_t mode;
    SHEN_BYTE reserved12[6];
};

enum SHEN_ENUM_CLASS PatrolState SHEN_ENUM_BASE(uint8_t) { CheckPathNode, Linger, MoveToPathNode, ResolveTransition, Arc, FollowPoints, Count };

struct PatrolPoint {
    float x;
    float z;
};

struct PatrolPathNode {
    PatrolPoint point;
    uint8_t nextIndex;
    uint8_t reserved09;
    uint16_t reserved0a;
};

struct PatrolMotionParameters {
    uint16_t motionIds[3];
    uint16_t reserved06;
    float moveSpeed;
    float alternateSpeed;
    float fallbackDistance;
};

struct PatrolWork {
    PatrolState state;
    PatrolState pendingState;
    uint8_t recordedPointCount;
    uint8_t recordedPointCursor;
    uint8_t pathNodeIndex;
    uint8_t pathNodeNextIndex;
    uint8_t pathNodeCount;
    int8_t timer;
    uint8_t flags;
    uint8_t result;
    uint8_t phase;
    uint8_t initFlags;
    int32_t desiredFacing;
    int32_t arcFacing;
    float speed;
    PatrolPoint velocity;
    float distanceToTarget;
    uint32_t reserved24;
    const PatrolPathNode *pathNodes;
    const PatrolMotionParameters *motionParameters;
    const uint16_t *turnMotions;
    Vector3 arcAnchor;
    PatrolPoint recordedPoints[4];
    uint32_t reserved6c;
};

#endif
