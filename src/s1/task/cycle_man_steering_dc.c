#include "shenmue_dc.h"
#include "s1/vector_copy_dc.h"

#define VECTOR3_NORMALIZE(value) Vector3_NormalizeInPlace(value)
#define STEER_SHAPE_REF(value) (&(value))

#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/spline_dc.h"
#include "platform/dc/sdk_dc.h"

uint32_t TickLivePath(MobjCycle *cycle, const Vector3 *player, int32_t moveObjectMode) {
    float step;
    Vector3 points[4];
    float distance;
    bool checkPlayer;
    float firstSine;
    float firstCosine;
    Vector3 target;
    uint16_t targetYaw;
    int32_t actualYaw;
    int32_t turn;
    int16_t shortTurn;
    int32_t maximumTurn;
    uint32_t appliedYaw;
    Character * character;
    MotionInformationPrefix * motion;
    MobjMoveConfigPrefix * config;

    if ((!cycle->currentOpcode || ((int32_t)(cycle->currentOpcode)) >= 32) && !moveObjectMode)
        return 0;
    character = cycle->object;
    motion = cycle->motion;
    if (!motion)
        return 0;
    {
constexpr float speedStep = 0.049999997f;
    if (cycle->baseMoveSpeed != cycle->motionRate) {
        const float difference = cycle->motionRate - cycle->baseMoveSpeed;
        if (difference > 0.0f)
            cycle->baseMoveSpeed = speedStep > difference ? cycle->motionRate : cycle->baseMoveSpeed + speedStep;
        else
            cycle->baseMoveSpeed = difference > -speedStep ? cycle->motionRate : cycle->baseMoveSpeed - speedStep;
    }
    cycle->animMoveSpeedScale = CalculateCycleMotionSpeed(motion, ((uint16_t)(cycle->activeAnimationId)));
    step = cycle->animMoveSpeedScale * cycle->baseMoveSpeed;
    config = cycle->moveConfig;

    points[2] = cycle->pathPoints[((uint16_t)(cycle->pathPointIndex))];
    {
    struct Vector3 initialValue0 = {0};
    initialValue0.x = cycle->position.x - points[2].x;
    initialValue0.y = cycle->position.y - points[2].y;
    initialValue0.z = cycle->position.z - points[2].z;
    cycle->pathDirection = initialValue0;
}
    distance = Vector3_NormalizeInPlace(&(cycle->pathDirection));
    if (((int32_t)(cycle->retained7c)) < 0)
        cycle->retained7c = 0;
    ++cycle->retained7c;
    if (cycle->retained130) {
        ++cycle->retained7c;
        if (((int32_t)(cycle->retained7c)) > 60) {
            cycle->retained130 = 0;
            cycle->retained7c = 0;
        }
        return 1;
    }
    checkPlayer = false;
    if (((uint32_t)(((uint16_t)(cycle->pathPointIndex)))) + 1U == ((uint16_t)(cycle->pathPointCount))) {
        if (*cycle->commands != 1 && *cycle->commands != 23)
            checkPlayer = true;
    }
    if (!checkPlayer && g_cyclePlayerMoved && ((int32_t)(cycle->retained7c)) > 60)
        checkPlayer = true;
    if (checkPlayer) {
        const float x = cycle->position.x - player->x;
        const float z = cycle->position.z - player->z;
        if (1.6899998f > __builtin_fmaf(x, x, z * z)) {
            const int32_t classification = ClassifySegmentRadius(&cycle->position, &points[2], player, 1.0f);
            if (classification == 1 || classification == 3) {
                if (config->cycleClass < 2) {
                    MOTM_SetBudgeted(character, 1);
                    if (MOTI_GetCurrentAnimationId(motion) != config->initialAnimationId) {
                        motion->blendMode = 1;
                        MOTI_SetPlaybackRate(motion, 1.0f);
                        motion->activeBasePoseAnimationIndex = 7;
                        motion->blendFrameCount = 8;
                        MOTI_SetPendingAnimation(motion, ((uint16_t)(config->initialAnimationId)));
                        cycle->baseMoveSpeed = 0.0f;
                    }
                } else {
                    MOTI_SetPlaybackRate(motion, 0.0f);
                }
                CHAR_GetPosition(character, &cycle->position);
                cycle->desiredPathYaw = charaGetWorldYaw(character);
                cycle->pathSegmentDistance = distance;
                cycle->retained130 = 1;
                cycle->retained7c = 0;
                g_cyclePlayerMoved = 0;
                return 1;
            }
        }
    }
    MOTI_SetPlaybackRate(motion, cycle->baseMoveSpeed);
    MOTM_SetBudgeted(character, 0);
    if (MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimationId) {
        volatile float startFrame;
        motion->blendMode = 1;
        motion->activeBasePoseAnimationIndex = 7;
        motion->blendFrameCount = 8;
        startFrame = -cycle->baseMoveSpeed;
        motion->startFrame = startFrame + 9.0f;
        MOTI_SetPendingAnimation(motion, ((uint16_t)(cycle->activeAnimationId)));
    }
    if (1.5f > distance || step * 10.0f > distance) {
        const uint16_t next = ((uint16_t)(cycle->pathPointIndex + 1));
        if (next >= ((uint16_t)(cycle->pathPointCount))) {
            if (*cycle->commands == 1)
                return 0;
            if (distance > step) {
                cycle->pathSegmentDistance -= step;
                cycle->position.x -= step * cycle->pathDirection.x;
                cycle->position.y -= step * cycle->pathDirection.y;
                cycle->position.z -= step * cycle->pathDirection.z;
                return 1;
            }
            cycle->position = cycle->pathPoints[((uint16_t)(cycle->pathPointIndex))];
            if (moveObjectMode) {
                cycle->activeAnimationId = config->selectedMotionToken;
                motion->blendFrameCount = ((uint16_t)(cycle->motionBlendFrames));
                MOTI_SetPendingAnimation(cycle->motion, ((uint16_t)(cycle->activeAnimationId)));
                cycle->currentOpcode = 2;
                return 1;
            }
            cycle->activeAnimationId = config->initialAnimationId;
            return 0;
        }
        cycle->pathPointIndex = ((int16_t)(next));
    }
    firstSine = SinFixed(cycle->desiredPathYaw);
    points[0].x = cycle->position.x + firstSine;
    points[0].y = cycle->position.y;
    firstCosine = CosFixed(cycle->desiredPathYaw);
    points[0].z = cycle->position.z + firstCosine;
    points[1] = cycle->position;
    {
const uint16_t next = ((uint16_t)(cycle->pathPointIndex + 1));
    if (next >= ((uint16_t)(cycle->pathPointCount))) {
        float lastCosine;
        const uint16_t yaw = Shenmue_Atan2DirectFixed(cycle->position.x - points[2].x, cycle->position.z - points[2].z);
        const float lastSine = SinFixed(yaw);
        points[3].x = points[2].x - lastSine;
        points[3].y = points[2].y;
        lastCosine = CosFixed(yaw);
        points[3].z = points[2].z - lastCosine;
    } else {
        points[3] = cycle->pathPoints[((uint16_t)(cycle->pathPointIndex)) + 1U];
    }
    UpdateAnimationCurvePoints(points);

    (void)CalculateCubicPolynomial(&target, step, 0.0f);
    cycle->desiredPathYaw = Shenmue_Atan2DirectFixed(cycle->position.x - target.x, cycle->position.z - target.z);
    if (!moveObjectMode) {
        Vector3 offset;
        ResolveSteeringContacts(cycle, player, &offset, step, 4.0f);
        target.x += offset.x;
        target.y += offset.y;
        target.z += offset.z;
    }
    targetYaw = Shenmue_Atan2DirectFixed(cycle->position.x - target.x, cycle->position.z - target.z);
    actualYaw = charaGetWorldYaw(cycle->object);
    turn = ((int32_t)(((uint32_t)(targetYaw)) - ((uint32_t)(actualYaw))));
    shortTurn = ((int16_t)(((uint16_t)(turn))));
    maximumTurn = config->cycleClass < 2 ? 728 : 364;
    if (shortTurn > maximumTurn)
        turn = maximumTurn;
    else if (shortTurn < -maximumTurn)
        turn = -maximumTurn;
    appliedYaw = ((uint32_t)(actualYaw)) + ((uint32_t)(turn));
    CHAR_SetWorldYaw(cycle->object, ((int16_t)(((uint16_t)(appliedYaw)))));
    cycle->position = target;
    cycle->pathSegmentDistance = distance - step;
    InitializePathSegment(cycle, player);
    return 1;

}

}
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include "s1/collision_dc.h"
#include "s1/player_control_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_file_retail_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/task/conv_dc.h"
bool IsFixedSteeringActor(const MobjCycle *cycle);
bool IsTurnInPlaceSteeringActor(const MobjCycle *cycle);
float SteeringTurnDistance(float travel, int32_t angle);
float CalculateCyclePointDistance(const Vector3 *first, const Vector3 *second);
bool shenStepPathPointIndex(MobjCycle *cycle);
void GetPathEndpointPosition(MobjCycle *cycle, Vector3 *position);
void GetPathStartPosition(MobjCycle *cycle, Vector3 *position);

Character *MapRyo();

Vector3 CycleCharacterPosition(Character *character);
#if defined(SHENMUE_S1_SHC)
typedef int32_t CycleAnimationId;
#else
typedef uint16_t CycleAnimationId;
#endif
void cycleRequestAnim(MobjCycle *cycle, CycleAnimationId animation);
void cyclFreeTalkConvSetMoveAndFacingConstraint(MobjCycle *cycle, CycleAnimationId animation);
float getFloatValueFromLUT_Wrapper(const MotionInformationWork *motion, uint16_t animation);
float MOBJ_OnlyReadMOTNPositionValues(Vector3 *travel, MobjCycle *cycle);
bool CheckIfWithinRange(MobjCycle *cycle);
bool cyclIsRyoBlockingDobuitaWaypoint(MobjCycle *cycle);
const uint32_t *ScanEndpointCommands(const uint32_t *command, bool followingDoor);
bool npcCheckLinewalkEndpointBusy(MobjCycle *cycle);
bool npcCheckPathEndpointOccupiedWithin10Units(MobjCycle *cycle);
#if defined(SHENMUE_S1_SHC)
void cyclSubmitMoveRequest(MobjCycle *cycle, uint32_t animation);
#else
void cyclSubmitMoveRequest(MobjCycle *cycle);
#endif
uint32_t TickShownTimedPath(MobjCycle *cycle, const Vector3 *player, int32_t moveObjMode);
uint32_t TickPathFollowMotion(MobjCycle *cycle, const Vector3 *player, int32_t steeringActive);
void InitTimedPathMotion_MobjCycle_int32_t(MobjCycle *cycle, const uint32_t *command, int32_t steeringActive);
void InitPathFollowMotion(MobjCycle *cycle, const uint32_t *command, int32_t steeringActive);
void ProjectActorSteeringBounds(SteeringProjectionBounds *bounds, MobjCycle *cycle, const ObjectProjectionData *basis, MobjCycle *actor);
void ProjectSteeringVolume(SteeringProjectionBounds *bounds, const ObjectProjectionData *basis, const IntersectionEntry *volume);
void ComputeRotatedProjectionBounds(SteeringProjectionBounds *bounds, const ObjectProjectionData *basis, const ObjectProjectionData *shape);
bool BuildProjectionObjectCorners(const CollisionQuery *shape, Character *character, Vector3 *corners);
float SteeringDotXZ(const Vector3 *a, const Vector3 *b);
float SteeringCrossXZ(const Vector3 *a, const Vector3 *b);
bool SteeringLineHitsMap(float x, float z, float tx, float tz);
bool ResolveCircleOverlapXZ(Vector3 *push, const SteeringShapeXZ *lhs, const SteeringShapeXZ *rhs);
bool ResolveQuadCircleOverlapXZ(Vector3 *push, const SteeringShapeXZ *lhs, const SteeringShapeXZ *rhs);
bool IsPointInsideQuadEdgeXZ(const Vector3 *point, const Vector3 *quad, int8_t edge);
float CornerEdgeDepthXZ(Vector3 *normal, const Vector3 *point, int16_t pointYaw, const Vector3 *quad, int16_t quadYaw, int8_t edge);
bool WantsTurnTowardEntityXZ(MobjCycle *cycle);
bool SegmentCrossesQuadXZ(const Vector3 *start, const Vector3 *end, const Vector3 *quad);
bool IntersectSegmentsXZ(Vector3 *out, const Vector3 *start, const Vector3 *end, const Vector3 *edgeStart, const Vector3 *edgeEnd);

uint32_t AdvanceWaypoint(MobjCycle *cycle) {
    if (!cycle->reversePath) {
        const uint16_t next = ((uint16_t)(((uint32_t)(cycle->pathPointIndex)) + 1U));
        if (next < cycle->pathPointCount) {
            cycle->pathPointIndex = ((int16_t)(next));
            return 0;
        }
        cycle->pathPointIndex = ((int16_t)(((uint16_t)(cycle->pathPointCount - 1U))));
    } else {
        if (cycle->pathPointIndex > 0) {
            --cycle->pathPointIndex;
            return 0;
        }
        cycle->pathPointIndex = 0;
    }
    return 1;
}

int16_t g_mobjCollisionObjectCount = 0;
int16_t g_mobjCollisionObjectCursor = 0;

#pragma inline(CycleCharacterPosition)
Vector3 CycleCharacterPosition(Character *character) {
    Vector3 position;
    CHAR_GetPosition(character, &position);
    return position;
}
int32_t g_cycleCommandScanHasPosition = 0;
Vector3 g_cycleCommandScanPosition;
void charaSubmitAnimationMoveRequest(Character *character, const Vector3 *position, int32_t yaw, uint16_t animation, float radius);

#if !defined(SHENMUE_S1_SHC)
void InitTimedPathMotion_MobjCycle_int32_t(MobjCycle *cycle, const uint32_t *command, int32_t steeringActive) {
    Vector3 first;
    float distance;
    const uint16_t anim = ((uint16_t)(command[1]));
    const uint32_t count = command[2];
    cycle->pathPoints = ((Vector3 *)(command[3]));
    cycle->pathPointCount = ((uint16_t)(count));
    cycle->pathPointIndex = 0;
    cycle->activeAnimId = anim;
    cycle->u7.selectedMotionToken = cycle->forcedMotionToken ? cycle->forcedMotionToken : SelectRandomMotionToken(cycle);
    cycle->pathSegmentProgress = 0.0f;
    cycle->animMoveSpeedScale = steeringActive ? getFloatValueFromLUT_Wrapper(cycle->mot, cycle->activeAnimId) : 0.0f;
    if (cycle->animMoveSpeedScale == 0.0f)
        cycle->animMoveSpeedScale = 0.041666664f;
    cycle->pathMoveSpeed = cycle->moveConfig->motionRadiusTimingScalar;
    cycle->baseMoveSpeed = cycle->moveConfig->motionRadiusTimingScalar;
    first = cycle->pathPoints[0];
    {
    Vector3 magnitudeTemp;
    magnitudeTemp.x = cycle->pos.x - first.x;
    magnitudeTemp.y = cycle->pos.y - first.y;
    magnitudeTemp.z = cycle->pos.z - first.z;
    distance = VECTOR3_MAGNITUDE(magnitudeTemp);
    }
    if (cycle->snapToPathStart || distance > 16.0f || 0.29999998f > distance) {
        cycle->pathPointIndex = 1;
        cycle->pos = first;
        if (cycle->pathPointCount <= 1) {
            cycle->desiredPathYaw = 0;
            cycle->currentOpcode = CycleOpcode_AdvanceScript;
        } else {
            const Vector3 *next = &(cycle->pathPoints[1]);
            {
                Vector3 assignTemp;
                assignTemp.x = cycle->pos.x - next->x;
                assignTemp.y = cycle->pos.y - next->y;
                assignTemp.z = cycle->pos.z - next->z;
                cycle->moveTargetPos = assignTemp;
            }
            cycle->pathSegmentDistanceOrWork = VECTOR3_NORMALIZE(&(cycle->moveTargetPos));
            cycle->desiredPathYaw = ((int16_t)(Shenmue_Atan2Fixed(cycle->moveTargetPos.x, cycle->moveTargetPos.z)));
        }
    } else {
        Vector3 *target;
        cycle->pathPointIndex = distance <= 0.5f ? 1 : 0;
        target = &(cycle->pathPoints[((size_t)(cycle->pathPointIndex))]);
        {
            Vector3 assignTemp;
            assignTemp.x = cycle->pos.x - target->x;
            assignTemp.y = cycle->pos.y - target->y;
            assignTemp.z = cycle->pos.z - target->z;
            cycle->moveTargetPos = assignTemp;
        }
        cycle->pathSegmentDistanceOrWork = VECTOR3_NORMALIZE(&(cycle->moveTargetPos));
        cycle->desiredPathYaw = ((int16_t)(Shenmue_Atan2Fixed(cycle->moveTargetPos.x, cycle->moveTargetPos.z)));
        {
        MotionInformationWork *const motion = cycle->mot;
        if (cycle->obj && motion && cycle->modelState && !charaHasBlockingTPMRequest(cycle->obj) && MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimId)
            cyclSubmitMoveRequest(cycle);
    }
    }
    ResetPathSteeringState(cycle);
    return;
}
#endif

uint32_t TickUnshownTimedPath(MobjCycle *cycle, int32_t time) {
    struct {
        int8_t state;
        uint32_t reversePath;
        uint32_t reserved;
    } saved;
    Vector3 waypoint;
    float step;
    float distance;
    uint32_t atEnd;
    Vector3 *target;
    Vector3 *pos;
    const int32_t opcode = (int16_t)cycle->currentOpcode;
    if (!opcode)
        return 0;
    if (opcode >= 62)
        return 0;
    saved.state = cycle->steeringState;
    saved.reversePath = cycle->reversePath;
    UpdatePathSteeringState(cycle);
    if (cycle->reversePath != saved.reversePath)
        shenStepPathPointIndex(cycle);
    if (cycle->steeringState == CycleSteerState_PreTurnWait || cycle->steeringState == CycleSteerState_BlockedOther ||
        cycle->steeringState == CycleSteerState_BlockedForward)
        return 1;
    cycle->baseMoveSpeed = cycle->pathMoveSpeed;
    cycle->animMoveSpeedScale = 0.041666666f;
    step = GetCycleMovementStep(cycle);
    target = &cycle->moveTargetPos;
    pos = &cycle->pos;
next:
    atEnd = GetWaypointPosition(cycle, &waypoint);
    target->x = pos->x - waypoint.x;
    target->y = 0.0f;
    target->z = pos->z - waypoint.z;
    if (target->x > 1.1920929e-07f || target->x < -1.1920929e-07f || target->z > 1.1920929e-07f || target->z < -1.1920929e-07f)
        distance = Vector3_NormalizeInPlace(target);
    else
        distance = 0.0f;
    cycle->desiredPathYaw = (int16_t)ArcTan2Fixed(target->x, target->z);
    if (!cycle->reversePath && atEnd) {
        if (npcCheckLinewalkEndpointBusy(cycle)) {
            cycle->steeringCommand = CycleSteerCmd_ToggleReversePath;
            return 1;
        }
        if (npcCheckPathEndpointOccupiedWithin10Units(cycle)) {
            cycle->steeringCommand = CycleSteerCmd_ToggleReversePath;
            return 1;
        }
    }
    if (step > distance) {
        if (atEnd) {
            pos->x = waypoint.x;
            pos->y = waypoint.y;
            pos->z = waypoint.z;
            if (cyclIsRyoBlockingDobuitaWaypoint(cycle)) {
                cycle->steeringCommand = CycleSteerCmd_ToggleReversePath;
                return 1;
            }
            if (cycle->reversePath) {
                cycle->steeringCommand = CycleSteerCmd_ForceForwardPath;
                return 1;
            }
            cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
            return 0;
        }
        shenStepPathPointIndex(cycle);
        goto next;
    } else {
        pos->x = pos->x - target->x * step;
        pos->z = pos->z - target->z * step;
        return 1;
    }
}
#if defined(SHENMUE_S1_SHC)
uint32_t TickShownTimedPath(register MobjCycle *cycle, const Vector3 *player, int32_t moveObjMode) {
#else
uint32_t TickShownTimedPath(MobjCycle *cycle, const Vector3 *player, int32_t moveObjMode) {
#endif
    uint32_t atEnd;
    uint32_t stepped;
    uint32_t turnInPlace;
    uint32_t steppedOnEntry;
    uint32_t token;
    uint8_t state;
    struct {
        int8_t state;
        uint32_t reversePath;
    } saved;
    float step;
    float stepSquared;
    register float rootTravelSquared;
    float travel;
    register float turnDistance;
    float distance;
    Vector3 rootTravel;
    Vector3 waypoint;
    Character *obj;
    MotionInformationWork *motion;
    Vector3 *pos;
    Vector3 *target;
    int32_t opcode;
    stepped = 0;
    opcode = ((int16_t)(cycle->currentOpcode));
    turnInPlace = IsTurnInPlaceSteeringActor(cycle);
    steppedOnEntry = 0;
    if ((!opcode || opcode >= 0x3e) && !moveObjMode)
        return 0;
    obj = cycle->obj;
    motion = cycle->mot;
    if (!obj)
        return 0;
    if (!motion)
        return 0;
    token = cycle->forcedMotionToken;
    if (token)
        cycle->u7.selectedMotionToken = token;
    else
        cycle->u7.selectedMotionToken = cycle->moveConfig->motionParamIds[(int32_t)RandomInt() % 4 + 1];
    if (charaHasBlockingTPMRequest(obj))
        return 1;
    MOTM_SetActive(obj, 1);
    pos = &cycle->pos;
    target = &cycle->moveTargetPos;
    saved.state = cycle->steeringState;
    saved.reversePath = cycle->reversePath;
    UpdatePathSteeringState(cycle);
    if (cycle->steeringState == CycleSteerState_YawCorrecting)
        return 1;
    if (cycle->pathTurnRequested) {
        atEnd = GetWaypointPosition(cycle, &waypoint);
        waypoint.x -= cycle->pos.x;
        waypoint.y -= cycle->pos.y;
        waypoint.z -= cycle->pos.z;
        if (!atEnd)
            cycle->desiredPathYaw += 0x2000;
        else
            cycle->desiredPathYaw -= 0x8000;
        if (!turnInPlace)
            cycleRequestAnim(cycle, cycle->moveConfig->motionParamIds[0]);
        else
            cycle->steeringState = CycleSteerState_YawCorrecting;
        target->x = -CalculateFixedSine(cycle->desiredPathYaw);
        target->y = 0.0f;
        target->z = -CalculateFixedCosine(cycle->desiredPathYaw);
        if (!atEnd && !(0.0f > SteeringDotXZ(target, &waypoint)))
            return 1;
        cycle->steeringCommand = CycleSteerCmd_ToggleReversePath;
        return 1;
    }
    if (cycle->reversePath != saved.reversePath) {
        shenStepPathPointIndex(cycle);
        steppedOnEntry = 1;
        stepped = 1;
    }
    state = cycle->steeringState;
    if (state == CycleSteerState_PreTurnWait || state == CycleSteerState_BlockedOther || state == CycleSteerState_BlockedForward) {
        if (!turnInPlace) {
            if (MOTI_GetCurrentAnimationId(motion) != cycle->moveConfig->motionParamIds[0])
                cycleRequestAnim(cycle, cycle->moveConfig->motionParamIds[0]);
        } else
            MOTI_SetPlaybackRate(((MotionInformationPrefix *)(motion)), 0.0f);
        return 1;
    }
    cycle->baseMoveSpeed = cycle->pathMoveSpeed;
    cycle->animMoveSpeedScale = getFloatValueFromLUT_Wrapper(motion, MOTI_GetCurrentAnimationId(motion));
    step = GetCycleMovementStep(cycle);
    stepSquared = step * step;
    rootTravelSquared = MOBJ_OnlyReadMOTNPositionValues(&rootTravel, cycle);
    if (rootTravelSquared > stepSquared || 1.1920929e-07f > SHEN_FABS(rootTravelSquared))
        travel = step;
    else
        travel = SHEN_SQRT(rootTravelSquared);
    turnDistance = SteeringTurnDistance(travel, 364);
next:
    atEnd = GetWaypointPosition(cycle, &waypoint);
    target->x = waypoint.x - pos->x;
    target->y = 0.0f;
    target->z = waypoint.z - pos->z;
    if (target->x > 1.1920929e-07f || -1.1920929e-07f > target->x || target->z > 1.1920929e-07f || -1.1920929e-07f > target->z)
        distance = Vector3_NormalizeInPlace(target);
    else
        distance = 0.0f;
    if (!cycle->reversePath && atEnd) {
        if (npcCheckLinewalkEndpointBusy(cycle)) {
            cycle->steeringCommand = CycleSteerCmd_ToggleReversePath;
            return 1;
        }
        if (npcCheckPathEndpointOccupiedWithin10Units(cycle)) {
            cycle->steeringCommand = CycleSteerCmd_ToggleReversePath;
            return 1;
        }
    }
    if (!(1.5f > distance) && !(turnDistance > distance))
        goto done;
    if (!atEnd) {
        shenStepPathPointIndex(cycle);
        stepped = 1;
        goto next;
    }
    if (step > distance || rootTravel.x * rootTravel.x > 0.0f) {
        if (cyclIsRyoBlockingDobuitaWaypoint(cycle)) {
            cycle->steeringCommand = CycleSteerCmd_ToggleReversePath;
            return 1;
        }
        if (cycle->reversePath) {
            cycle->steeringCommand = CycleSteerCmd_ForceForwardPath;
            return 1;
        }
        if (step > distance)
            GetWaypointPosition(cycle, pos);
        if (moveObjMode) {
#if defined(SHENMUE_S1_SHC)
            CONV_SetCameraEnabled(0);
#else
            convSetComputeBetweenTwoEntities(0);
#endif
            cycle->activeAnimId = ((uint16_t)(cycle->u7.selectedMotionToken));
            cyclFreeTalkConvSetMoveAndFacingConstraint(cycle, cycle->activeAnimId);
            cycle->currentOpcode = CycleOpcode_SetActiveAnimAndMotionVariant;
            return 1;
        }
        cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
        cyclFreeTalkConvSetMoveAndFacingConstraint(cycle, cycle->activeAnimId);
        return 0;
    }
    if (!cycle->reversePath) {
        const uint32_t *cursor = ((const uint32_t *)(cycle->cycleCommandPtr));
        uint32_t keep = 1;
        while (cursor && keep) {
#if defined(SHENMUE_S1_SHC)
            const uint32_t nextOpcode = *cursor;
            switch (nextOpcode) {
#else
            switch (*cursor) {
#endif
            case CycleOpcode_InitTimedPath:
            case CycleOpcode_SetPositionAndHeading:
            case CycleOpcode_UseMnrBEntry:
                keep = 0;
                break;
            case CycleOpcode_SetActionMode:
            case CycleOpcode_SetTalkStatus:
                cursor += 2;
                break;
            default:
                cursor = nullptr;
                break;
            }
        }
        if (!keep)
            return 0;
    }
done:
    if ((atEnd || steppedOnEntry) && stepped) {
        if (!turnInPlace) {
            cycle->steeringCommand = CycleSteerCmd_BlockedOther;
        } else {
            cycle->desiredPathYaw = ((int16_t)(ArcTan2Fixed(-target->x, -target->z)));
            cycle->steeringCommand = CycleSteerCmd_YawCorrect;
        }
        return 1;
    }
    if (cycle->steeringState == CycleSteerState_Normal) {
        target->x = -CalculateFixedSine(cycle->desiredPathYaw);
        target->y = 0.0f;
        target->z = -CalculateFixedCosine(cycle->desiredPathYaw);
        waypoint.x -= pos->x;
        waypoint.y -= pos->y;
        waypoint.z -= pos->z;
        cycle->desiredPathYaw = ((int16_t)(ArcTan2Fixed(-waypoint.x, -waypoint.z)));
        if (atEnd) {
            ((SteeringFlagBits *)&cycle->flags)->staticVolumes = 0;
        } else if (MOTI_GetCurrentAnimationId(motion) == cycle->activeAnimId || !(0.0f > SteeringDotXZ(target, &waypoint))) {
            int16_t actualYaw;
            int16_t turn;
            int16_t previous;
            bool reset;
            (void)AdjustDesiredYawForSteeringCollision(cycle);
            actualYaw = charaGetWorldYaw(obj);
            turn = ((int16_t)(cycle->desiredPathYaw - actualYaw));
            previous = cycle->moveTargetYaw;
            reset = false;
            if (previous < turn) {
                if (turn > 0 && previous < 0)
                    reset = true;
                else if (((int16_t)(previous + 182)) < turn)
                    turn = ((int16_t)(previous + 182));
            } else if (previous > turn) {
                if (turn < 0 && previous > 0)
                    reset = true;
                else if (((int16_t)(previous - 182)) > turn)
                    turn = ((int16_t)(previous - 182));
            }
            if (reset) {
                cycle->moveTargetYaw = 0;
                cycle->desiredPathYaw = actualYaw;
            } else {
                if (turn > 364)
                    turn = 364;
                else if (turn < -364)
                    turn = -364;
                cycle->moveTargetYaw = turn;
                cycle->desiredPathYaw = ((int16_t)(actualYaw + turn));
            }
        }
    }
    target->x = -CalculateFixedSine(cycle->desiredPathYaw);
    target->y = 0.0f;
    target->z = -CalculateFixedCosine(cycle->desiredPathYaw);
    state = cycle->steeringState;
    if (state == 1 || state == 5) {
        pos->x = step * target->x + pos->x;
        pos->z = step * target->z + pos->z;
        pos->y = MapProbe_UpdateIntersectionStateAtPoint(pos);
        MOTI_SetPlaybackRate(((MotionInformationPrefix *)(motion)), cycle->pathMoveSpeed);
        if (MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimId)
#if defined(SHENMUE_S1_SHC)
            cyclSubmitMoveRequest(cycle, cycle->activeAnimId);
#else
            cyclSubmitMoveRequest(cycle);
#endif
        else {
            const int16_t delta = (int16_t)SHEN_FABS((float)(int16_t)(cycle->desiredPathYaw - charaGetWorldYaw(cycle->obj)));
            if ((delta <= 0 && delta >= -364) || (delta >= 0 && delta <= 364))
                CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
            else if (!turnInPlace)
                cycleRequestAnim(cycle, cycle->moveConfig->motionParamIds[0]);
            else
                cycle->steeringState = CycleSteerState_YawCorrecting;
        }
    }
    return 1;
}
#if defined(SHENMUE_S1_SHC)
void InitTimedPathMotion_MobjCycle_int32_t(MobjCycle *cycle, const uint32_t *command, int32_t steeringActive) {
    uint32_t token;
    float distance;
    float speed;
    Vector3 *target;
    Vector3 *position;
    cycle->activeAnimId = (uint16_t)command[1];
    token = cycle->forcedMotionToken;
    if (token != 0) {
        cycle->u7.selectedMotionToken = token;
    } else {
        cycle->u7.selectedMotionToken = cycle->moveConfig->motionParamIds[(int32_t)RandomInt() % 4L + 1];
    }
    cycle->pathSegmentProgress = 0.0f;
    if (steeringActive) {
        cycle->animMoveSpeedScale = getFloatValueFromLUT_Wrapper(cycle->mot, cycle->activeAnimId);
        if (cycle->animMoveSpeedScale == 0.0f)
            cycle->animMoveSpeedScale = 0.041666665f;
    } else {
        cycle->animMoveSpeedScale = 0.041666665f;
    }
    cycle->pathPointCount = command[2];
    cycle->pathPoints = (Vector3 *)command[3];
    speed = cycle->moveConfig->motionRadiusTimingScalar;
    cycle->pathMoveSpeed = speed;
    cycle->baseMoveSpeed = speed;
    distance = CalculateCyclePointDistance(&cycle->pos, cycle->pathPoints);
    target = &cycle->moveTargetPos;
    position = &cycle->pos;
    if (cycle->snapToPathStart || distance > 16.0f || 0.29999999f > distance) {
        cycle->pathPointIndex = 1;
        cycle->pos = cycle->pathPoints[0];
        if (cycle->pathPointCount > 1) {
            Vector3 *point = &cycle->pathPoints[cycle->pathPointIndex];
            target->x = position->x - point->x;
            target->y = position->y - point->y;
            target->z = position->z - point->z;
            cycle->pathSegmentDistanceOrWork = VECTOR3_NORMALIZE(target);
            cycle->desiredPathYaw = (int16_t)ArcTan2Fixed(target->x, target->z);
        } else {
            cycle->desiredPathYaw = 0;
            cycle->currentOpcode = CycleOpcode_AdvanceScript;
        }
    } else {
        Vector3 *point;
        if (distance > 0.5f)
            cycle->pathPointIndex = 0;
        else
            cycle->pathPointIndex = 1;
        point = &cycle->pathPoints[cycle->pathPointIndex];
        target->x = position->x - point->x;
        target->y = position->y - point->y;
        target->z = position->z - point->z;
        cycle->pathSegmentDistanceOrWork = VECTOR3_NORMALIZE(target);
        cycle->desiredPathYaw = (int16_t)ArcTan2Fixed(target->x, target->z);
        if (cycle->obj && cycle->mot && cycle->modelState && !charaHasBlockingTPMRequest(cycle->obj) &&
            MOTI_GetCurrentAnimationId(cycle->mot) != cycle->activeAnimId)
            cyclSubmitMoveRequest(cycle, cycle->activeAnimId);
    }
    ResetPathSteeringState(cycle);
}
#endif

int32_t npcClassifySegmentVsCircleXZ(const Vector3 *start, const Vector3 *end, const Vector3 *center, float radius) {
    const float radiusSquared = radius * radius;
    const float startZ = start->z - center->z, startX = start->x - center->x;
    const float startDistance = SHEN_FMA(startX, startX, startZ * startZ);
    const float ex = end->x - center->x, ez = end->z - center->z;
    register const float endDistance = SHEN_FMA(ex, ex, ez * ez);
    float length;
    float segmentZ;
    float segmentX;
    int16_t angle;
    float sine;
    if (radiusSquared > startDistance && radiusSquared > endDistance)
        return 1;
    segmentX = start->x - end->x;
    segmentZ = start->z - end->z;
    length = SHEN_FMA(segmentX, segmentX, segmentZ * segmentZ);
    if (radiusSquared > startDistance) {
        if (startDistance > length)
            return 2;
    } else if (radiusSquared > endDistance)
        return 3;
    angle = (int16_t)(ArcTan2Fixed(startX, startZ) - ArcTan2Fixed(segmentX, segmentZ));
    if (angle > 0x4000 || angle < -0x4000)
        return 0;
    sine = SinFixed(angle);
    if (length * sine * sine > radiusSquared)
        return 0;
    return startDistance > length ? 0 : 3;
}
uint32_t TickPathFollowMotion(MobjCycle *cycle, const Vector3 *player, int32_t steeringActive) {
    uint32_t turnInPlace;
    uint32_t stepped;
    uint32_t result;
    uint8_t state;
    uint8_t reverseCommand;
    struct {
        int8_t state;
        uint32_t reversePath;
    } saved;
    float step;
    uint32_t atEnd;
    float distance;
    Vector3 waypoint;
    Character *const obj = cycle->obj;
    MotionInformationWork *const motion = cycle->mot;
    Vector3 *const pos = &cycle->pos;
    Vector3 *const target = &cycle->moveTargetPos;
    result = 1;
    stepped = 0;
    turnInPlace = IsTurnInPlaceSteeringActor(cycle);
    if (steeringActive) {
#if defined(SHENMUE_S1_SHC)
        cycle->u7.selectedMotionToken = cycle->forcedMotionToken ? cycle->forcedMotionToken : cycle->moveConfig->motionParamIds[(uint32_t)((int32_t)RandomInt() % 4 + 1)];
#else
        cycle->u7.selectedMotionToken = cycle->forcedMotionToken ? cycle->forcedMotionToken : cycle->moveConfig->motionParamIds[(int32_t)RandomInt() % 4 + 1];
#endif
    }
    if (obj) {
        if (charaHasBlockingTPMRequest(obj))
            return 1;
        MOTM_SetActive(obj, 1);
    }
    if ((int16_t)cycle->currentOpcode == CycleOpcode_WalkPath3D && !cycle->reversePath && !cycle->pathPointIndex && CheckIfWithinRange(cycle))
        cycle->steeringCommand = CycleSteerCmd_Resume;
    reverseCommand = CycleSteerCmd_ToggleReversePath;
    if (WantsTurnTowardEntityXZ(cycle))
        cycle->steeringCommand = reverseCommand;
    saved.state = cycle->steeringState;
    saved.reversePath = cycle->reversePath;
    UpdatePathSteeringState(cycle);
#if defined(SHENMUE_S1_SHC)
    if (cycle->steeringState == CycleSteerState_YawCorrecting || cycle->steeringState == CycleSteerState_ReversePause)
#else
    state = cycle->steeringState;
    if (state == 8 || state == 9)
#endif
        return 1;
    if (cycle->pathTurnRequested) {
        cycle->steeringCommand = reverseCommand;
        return 1;
    }
    if (cycle->reversePath != saved.reversePath) {
        if ((!cycle->reversePath && !cycle->pathPointIndex) || (cycle->reversePath && cycle->pathPointIndex == cycle->pathPointCount - 1)) {
            cycle->steeringState = CycleSteerState_ReversePause;
            cycle->steeringWaitFrames = ((int32_t)RandomInt() % 2 + 1) * 30;
        }
        shenStepPathPointIndex(cycle);
        stepped = 1;
    }
#if defined(SHENMUE_S1_SHC)
    if (cycle->steeringState == CycleSteerState_PreTurnWait || cycle->steeringState == CycleSteerState_BlockedOther ||
        cycle->steeringState == CycleSteerState_BlockedForward) {
#else
    state = cycle->steeringState;
    if (state == 4 || state == 7 || state == 6) {
#endif
        if (!turnInPlace) {
            cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
            if (steeringActive && obj && motion && MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimId)
                cycleRequestAnim(cycle, cycle->activeAnimId);
        } else if (steeringActive && obj && motion) {
            MOTI_SetPlaybackRate(((MotionInformationPrefix *)(motion)), 0.0f);
        }
        return 1;
    }
    cycle->baseMoveSpeed = cycle->pathMoveSpeed;
#if defined(SHENMUE_S1_SHC)
    cycle->animMoveSpeedScale = getFloatValueFromLUT_Wrapper(cycle->mot, cycle->activeAnimId);
#else
    cycle->animMoveSpeedScale = getFloatValueFromLUT_Wrapper(motion, cycle->activeAnimId);
#endif
    step = GetCycleMovementStep(cycle);
next:
    atEnd = GetWaypointPosition(cycle, &waypoint);
    target->x = waypoint.x - pos->x;
    target->y = 0.0f;
    target->z = waypoint.z - pos->z;
    if (target->x > 1.1920929e-07f || -1.1920929e-07f > target->x || target->z > 1.1920929e-07f || -1.1920929e-07f > target->z)
        distance = Vector3_NormalizeInPlace(target);
    else
        distance = 0.0f;
    if (cycle->currentOpcode == CycleOpcode_WalkPath3D && !cycle->reversePath && atEnd) {
        if (npcCheckLinewalkEndpointBusy(cycle)) {
            cycle->steeringCommand = reverseCommand;
            return 1;
        }
        if (npcCheckPathEndpointOccupiedWithin10Units(cycle)) {
            cycle->steeringCommand = reverseCommand;
            return 1;
        }
    }
    if (!(step > distance))
        goto done;
    pos->x = waypoint.x;
    pos->y = waypoint.y;
    pos->z = waypoint.z;
    if (atEnd) {
        cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
        if (!turnInPlace) {
            if (steeringActive && obj && motion && MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimId)
                cycleRequestAnim(cycle, cycle->activeAnimId);
        } else if (steeringActive && obj && motion) {
            MOTI_SetPlaybackRate(((MotionInformationPrefix *)(motion)), 0.0f);
        }
        if (cycle->currentOpcode == CycleOpcode_WalkPath3D && cyclIsRyoBlockingDobuitaWaypoint(cycle)) {
            cycle->steeringCommand = reverseCommand;
            return 1;
        }
        if (cycle->reversePath) {
            cycle->steeringCommand = CycleSteerCmd_ForceForwardPath;
            return 1;
        }
        GetWaypointPosition(cycle, pos);
        result = 0;
        goto done;
    }
    shenStepPathPointIndex(cycle);
    stepped = 1;
    goto next;
done:
    if (cycle->steeringState == CycleSteerState_ReversePause) {
        if (!turnInPlace) {
            cycle->desiredPathYaw = ((int16_t)(ArcTan2Fixed(-target->x, -target->z)));
            cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
            if (steeringActive && obj && motion)
                cycleRequestAnim(cycle, cycle->activeAnimId);
        } else if (steeringActive && obj && motion) {
            MOTI_SetPlaybackRate(((MotionInformationPrefix *)(motion)), 0.0f);
        }
        return 1;
    }
    if (stepped) {
        if (!turnInPlace) {
            cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
            if (steeringActive && obj && motion && MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimId)
                cycleRequestAnim(cycle, cycle->activeAnimId);
            return result;
        }
        if (steeringActive && obj && motion) {
            cycle->desiredPathYaw = ((int16_t)(ArcTan2Fixed(-target->x, -target->z)));
            cycle->steeringCommand = CycleSteerCmd_YawCorrect;
        }
        return 1;
    }
    state = cycle->steeringState;
    if (state == 1 || state == 2) {
        pos->x = step * target->x + pos->x;
        pos->z = step * target->z + pos->z;
        pos->y = MapProbe_UpdateIntersectionStateAtPoint(pos);
        cycle->desiredPathYaw = ((int16_t)(ArcTan2Fixed(-target->x, -target->z)));
        cycle->activeAnimId = cycle->moveConfig->motionParamIds[8];
        if (steeringActive && obj && motion) {
            MOTI_SetPlaybackRate(((MotionInformationPrefix *)(motion)), cycle->pathMoveSpeed);
            if (MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimId)
#if defined(SHENMUE_S1_SHC)
                cyclSubmitMoveRequest(cycle, cycle->activeAnimId);
#else
                cyclSubmitMoveRequest(cycle);
#endif
            else {
                const int16_t delta = (int16_t)(cycle->desiredPathYaw - charaGetWorldYaw(obj));
                if ((delta <= 0 && delta >= -364) || (delta >= 0 && delta <= 364))
                    CHAR_SetWorldYaw(obj, cycle->desiredPathYaw);
                else if (!turnInPlace)
                    cycle->steeringCommand = reverseCommand;
                else
                    cycle->steeringCommand = CycleSteerCmd_YawCorrect;
            }
        }
    }
    return result;
}
void InitPathFollowMotion(MobjCycle *cycle, const uint32_t *command, int32_t steeringActive) {
    uint32_t token;
    Vector3 delta;
    Vector3 *d = &delta;
    float distance;
    float speed;
    Vector3 *target;
    Vector3 *position;
    cycle->activeAnimId = cycle->moveConfig->motionParamIds[8];
    token = cycle->forcedMotionToken;
#if defined(SHENMUE_S1_SHC)
    cycle->u7.selectedMotionToken = token ? token : cycle->moveConfig->motionParamIds[(uint32_t)((int32_t)RandomInt() % 4 + 1)];
#else
    cycle->u7.selectedMotionToken = token ? token : cycle->moveConfig->motionParamIds[(int32_t)RandomInt() % 4 + 1];
#endif
    cycle->pathSegmentProgress = 0.0f;
    if (steeringActive) {
        cycle->animMoveSpeedScale = getFloatValueFromLUT_Wrapper(cycle->mot, cycle->activeAnimId);
        if (cycle->animMoveSpeedScale == 0.0f)
            cycle->animMoveSpeedScale = 0.041666665f;
    } else {
        cycle->animMoveSpeedScale = 0.041666665f;
    }
    cycle->pathPointCount = command[1];
    cycle->pathPoints = ((Vector3 *)(command[2]));
    speed = cycle->moveConfig->motionRadiusTimingScalar;
    cycle->pathMoveSpeed = speed;
    cycle->baseMoveSpeed = speed;
    distance = CalculateCyclePointDistance(&cycle->pos, cycle->pathPoints);
    target = &cycle->moveTargetPos;
    position = &cycle->pos;
    if (cycle->snapToPathStart || distance > 16.0f || 0.29999999f > distance) {
        cycle->pathPointIndex = 1;
        cycle->pos = cycle->pathPoints[0];
        *target = cycle->pathPoints[cycle->pathPointIndex];
        d->x = position->x - target->x;
        d->y = position->y - target->y;
        d->z = position->z - target->z;
        cycle->desiredPathYaw = ((int16_t)(ArcTan2Fixed(d->x, d->z)));
    } else {
        if (distance > 0.5f)
            cycle->pathPointIndex = 0;
        else
            cycle->pathPointIndex = 1;
        *target = cycle->pathPoints[cycle->pathPointIndex];
        d->x = position->x - target->x;
        d->y = position->y - target->y;
        d->z = position->z - target->z;
        cycle->desiredPathYaw = ((int16_t)(ArcTan2Fixed(d->x, d->z)));
        if (cycle->obj && cycle->mot && cycle->modelState && !charaHasBlockingTPMRequest(cycle->obj) &&
            MOTI_GetCurrentAnimationId(cycle->mot) != cycle->activeAnimId)
#if defined(SHENMUE_S1_SHC)
            cyclSubmitMoveRequest(cycle, cycle->activeAnimId);
#else
            cyclSubmitMoveRequest(cycle);
#endif
    }
    ResetPathSteeringState(cycle);
}
uint32_t GetWaypointPosition(MobjCycle *cycle, Vector3 *position) {
    uint32_t result;
    *position = cycle->pathPoints[cycle->pathPointIndex];
    cycle->currentWaypointPos.x = position->x;
    cycle->currentWaypointPos.y = position->y;
    cycle->currentWaypointPos.z = position->z;
    if (!cycle->reversePath) {
        if ((uint16_t)(cycle->pathPointIndex + 1U) >= cycle->pathPointCount)
            result = 1;
        else
            result = 0;
    } else if (cycle->pathPointIndex <= 0)
        result = 1;
    else
        result = 0;
    return result;
}
void GetPathStartPosition(MobjCycle *cycle, Vector3 *position) {
    if (!cycle->reversePath)
        *position = cycle->pathPoints[0];
    else
        *position = cycle->pathPoints[cycle->pathPointCount - 1];
}
void GetPathEndpointPosition(MobjCycle *cycle, Vector3 *position) {
    if (!cycle->reversePath)
        *position = cycle->pathPoints[cycle->pathPointCount - 1];
    else
        *position = cycle->pathPoints[0];
}
bool shenStepPathPointIndex(MobjCycle *cycle) {
    bool result;
    if (!cycle->reversePath) {
        if ((uint16_t)(cycle->pathPointIndex + 1) >= (uint16_t)cycle->pathPointCount) {
            cycle->pathPointIndex = cycle->pathPointCount - 1;
            result = true;
        } else {
            cycle->pathPointIndex++;
            result = false;
        }
    } else if (cycle->pathPointIndex <= 0) {
        cycle->pathPointIndex = 0;
        result = true;
    } else {
        cycle->pathPointIndex--;
        result = false;
    }
    return result;
}
void ResetPathSteeringState(MobjCycle *cycle) {
    cycle->steeringState = 1;
    cycle->steeringCommand = 0;
    cycle->reversePath = 0;
    cycle->pathTurnRequested = 0;
    cycle->steeringBlockedFrames = 0;
    cycle->steeringWaitFrames = 0;
    cycle->reversePathFrames = 0;
}
void UpdatePathSteeringState(register MobjCycle *cycle) {
    Vector3 start;
#if MATCHING
    volatile int8_t nextCommand;
    volatile uint32_t blockedOther;
#else
    int8_t nextCommand;
    uint32_t blockedOther;
#endif
    int8_t currentCommand;
    int32_t result;
    int8_t state;
    uint32_t reversePath;
    uint32_t resume;
    const int8_t correcting = CycleSteerState_YawCorrecting;
    state = cycle->steeringState;
    currentCommand = cycle->steeringCommand;
    reversePath = cycle->reversePath;
    resume = 0;
    cycle->pathTurnRequested = 0;
    blockedOther = 0;
    switch (currentCommand) {
    case CycleSteerCmd_Resume:
        resume = 1;
        break;
    case CycleSteerCmd_ToggleReversePath: {
#if defined(SHENMUE_S1_SHC)
        register const float nearStartSquared = 1.0f;
        float distanceSquared;
#endif
        if (((int16_t)(cycle->currentOpcode)) != CycleOpcode_InitTimedPath && !reversePath && cycle->pathPointIndex == 0) {
            resume = 1;
            break;
        }
        if (!reversePath && cycle->pathPointIndex == 1) {
            GetPathStartPosition(cycle, &start);
            start.x = start.x - cycle->pos.x;
            start.z = start.z - cycle->pos.z;
#if defined(SHENMUE_S1_SHC)
            distanceSquared = SHEN_FMA(start.x, start.x, start.z * start.z);
            if (nearStartSquared > distanceSquared) {
#else
            if (1.0f > SHEN_FMA(start.x, start.x, start.z * start.z)) {
#endif
                resume = 1;
                break;
            }
        }
        reversePath = reversePath ? 0 : 1;
        cycle->reversePathFrames = 0;
        break;
    }
    case CycleSteerCmd_ForceForwardPath:
        reversePath = 0;
        break;
    case CycleSteerCmd_BlockedOther:
        blockedOther = 1;
        break;
    case CycleSteerCmd_YawCorrect:
        state = correcting;
        break;
    }
    nextCommand = CycleSteerCmd_None;
    if (reversePath) {
        cycle->reversePathFrames++;
        if (((int32_t)(cycle->reversePathFrames)) > 600)
            reversePath = 0;
    }

    result = ApproachSteeringTargetXZ(cycle, 0.5f);
    switch (state) {
    default:
        ResetPathSteeringState(cycle);
        break;
    case CycleSteerState_Invalid:
        state = CycleSteerState_Normal;
        break;
    case CycleSteerState_Normal:
        if (result || resume) {
            cycle->steeringBlockedFrames = 0;
            state = CycleSteerState_TargetReached;
        } else if (blockedOther) {
            state = CycleSteerState_BlockedOther;
        }
        break;
    case CycleSteerState_TargetReached:
        if (!result && !resume) {
            state = CycleSteerState_Normal;
        } else {
            cycle->steeringBlockedFrames++;
            if (((int32_t)(cycle->steeringBlockedFrames)) > 5) {
                state = CycleSteerState_PreTurnWait;
                cycle->steeringWaitFrames = 0;
            }
        }
        break;
    case CycleSteerState_ForceWait:
        state = CycleSteerState_PreTurnWait;
        break;
    case CycleSteerState_PreTurnWait:
        if (resume)
            state = CycleSteerState_BlockedForward;
        else if (((int32_t)(++cycle->steeringWaitFrames)) > 10)
            state = CycleSteerState_RequestTurn;
        break;
    case CycleSteerState_RequestTurn:
        state = CycleSteerState_Normal;
        if (resume)
            state = CycleSteerState_BlockedForward;
        else if (result)
            cycle->pathTurnRequested = 1;
        break;
    case CycleSteerState_BlockedForward:
        if (!resume)
            state = CycleSteerState_Normal;
        break;
    case CycleSteerState_BlockedOther:
        if (!blockedOther)
            state = CycleSteerState_Normal;
        break;
    case CycleSteerState_YawCorrecting: {
        int16_t yaw;
        int16_t delta;
        state = CycleSteerState_Normal;
        if (!cycle->modelState || !cycle->obj)
            break;
        MOTM_SetActive(cycle->obj, 0);
        yaw = charaGetWorldYaw(cycle->obj);
        delta = ((int16_t)(cycle->desiredPathYaw - yaw));
        if (delta < 0) {
            if (delta > -364)
                yaw = cycle->desiredPathYaw;
            else
                yaw += -364;
        } else if (delta >= 364) {
            yaw += 364;
        } else {
            yaw = cycle->desiredPathYaw;
        }
        CHAR_SetWorldYaw(cycle->obj, yaw);
        if (!(182.0f > SHEN_FABS(((float)(((int16_t)(cycle->desiredPathYaw - yaw)))))))
            state = correcting;
        break;
    }
    case CycleSteerState_ReversePause:
        if ((int32_t)cycle->steeringWaitFrames <= 0)
            state = CycleSteerState_Normal;
        else
            --cycle->steeringWaitFrames;
        break;
    }
    cycle->steeringState = state;
    cycle->steeringCommand = nextCommand;
    cycle->reversePath = reversePath;
}
bool CheckIfWithinRange(MobjCycle *cycle) {
    Vector3 waypoint;
    Vector3 delta;
    Vector3 offset;
    float squared;
    float otherSquared;
    bool result;
    MobjEntry *other;
    GetWaypointPosition(cycle, &waypoint);
    delta.x = waypoint.x - cycle->pos.x;
    delta.z = waypoint.z - cycle->pos.z;
    squared = SHEN_FMA(delta.x, delta.x, delta.z * delta.z);
    result = false;
    CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &offset);
    offset.x = waypoint.x - offset.x;
    offset.z = waypoint.z - offset.z;
    otherSquared = SHEN_FMA(offset.x, offset.x, offset.z * offset.z);
    if (squared > otherSquared)
        result = true;
    else {
        for (other = g_SimSetHead; other; other = other->nextDormantProgram) {
            offset.x = waypoint.x - other->ctx->pos.x;
            offset.z = waypoint.z - other->ctx->pos.z;
            otherSquared = SHEN_FMA(offset.x, offset.x, offset.z * offset.z);
            if (squared > otherSquared) {
                result = true;
                break;
            }
        }
    }
    return result;
}
bool cyclIsRyoBlockingDobuitaWaypoint(MobjCycle *cycle) {
    Vector3 player;
    Vector3 waypoint;
    Vector3 delta;
    Vector3 target;
    Vector3 direction;
    bool result = false;
    do {
        if (g_cycleOutsideDobuita) {
            Vector3 *v;
            Vector3 *t;
            Vector3 *d;
            float squared;
            CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &player);
            GetWaypointPosition(cycle, &waypoint);
            v = &delta;
            v->x = waypoint.x - player.x;
            v->z = waypoint.z - player.z;
            squared = SHEN_FMA(v->x, v->x, v->z * v->z);
            if (squared > 1.0f)
                break;
            t = &target;
            target.x = waypoint.x - cycle->pos.x;
            target.y = 0.0f;
            target.z = waypoint.z - cycle->pos.z;
            if (!(t->x > 1.1920929e-07f || t->x < -1.1920929e-07f || t->z > 1.1920929e-07f || t->z < -1.1920929e-07f))
                break;
            VECTOR3_NORMALIZE(t);
            d = &direction;
            direction.x = player.x - cycle->pos.x;
            direction.y = 0.0f;
            direction.z = player.z - cycle->pos.z;
            if (d->x > 1.1920929e-07f || d->x < -1.1920929e-07f || d->z > 1.1920929e-07f || d->z < -1.1920929e-07f) {
                VECTOR3_NORMALIZE(d);
#if defined(SHENMUE_S1_SHC)
                if (SteeringDotXZ(&target, &direction) >= CalculateFixedCosine(0x2aaa))
#else
                if (SHEN_FMA(d->x, t->x, t->z * d->z) >= CalculateFixedCosine(0x2aaa))
#endif
                    result = true;
            }
        }
    } while (0);
    return result;
}

void UpdateDobuitaContainment() {
    Vector3 position;
    Vector3 quad[4];
    const float *table;
    int32_t inside;
    if (g_areaIdCopy != SHEN_NAME4('D', '0', '0', '0')) {
        g_cycleOutsideDobuita = 0;
        return;
    }
    CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &position);
    table = ((const float *)(FindFileSection(nullptr, SHEN_NAME4('C', 'P', 'D', 'A'))));
    inside = 0;
    if (table) {
        for (;;) {
            quad[0].x = *table++;
            quad[0].y = 0.0f;
            quad[0].z = *table++;
            quad[1].x = *table++;
            quad[1].y = 0.0f;
            quad[1].z = *table++;
            if (SHEN_FABS(quad[0].x) < 1.1920929e-07f && SHEN_FABS(quad[0].z) < 1.1920929e-07f && SHEN_FABS(quad[1].x) < 1.1920929e-07f &&
                SHEN_FABS(quad[1].z) < 1.1920929e-07f)
                break;
            quad[2].x = *table++;
            quad[2].y = 0.0f;
            quad[2].z = *table++;
            quad[3].x = *table++;
            quad[3].y = 0.0f;
            quad[3].z = *table++;
            inside |= IsPointInsideQuadrilateral(&position, quad);
        }
    }
    if (inside)
        g_cycleOutsideDobuita = 0;
    else
        g_cycleOutsideDobuita = 1;
}

bool npcCheckPathEndpointOccupiedWithin10Units(MobjCycle *cycle) {
    Vector3 endpoint;
    Vector3 delta;
    KaidanOccupancyEntry *entry;
    const uint32_t *command;
    bool result = false;
    do {
        command = ScanEndpointCommands(((const uint32_t *)(cycle->cycleCommandPtr)), false);
        if (!command || command[0] != CycleOpcode_FollowStairPath2D)
            break;
        GetPathEndpointPosition(cycle, &endpoint);
        if (g_playerKaidanGuideActive) {
            Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
            if (!(g_playerInStairPrivateVolume && cycle->proximityGroup && CHAR_GetLayer(ryo) == ((int8_t)(cycle->proximityGroup)))) {
                CHAR_GetPosition(ryo, &delta);
                delta.x = delta.x - endpoint.x;
                delta.z = delta.z - endpoint.z;
                if (100.0f > SHEN_FMA(delta.x, delta.x, delta.z * delta.z))
                    result = true;
            }
        }
        if (!result) {
            for (entry = KDAN_BeginOccupancy(); entry; entry = KDAN_NextOccupancy()) {
                delta.x = entry->cycle->pos.x - endpoint.x;
                delta.z = entry->cycle->pos.z - endpoint.z;
                if (100.0f > SHEN_FMA(delta.x, delta.x, delta.z * delta.z)) {
                    result = true;
                    break;
                }
            }
        }
    } while (0);
    return result;
}
bool npcCheckLinewalkEndpointBusy(MobjCycle *cycle) {
    Vector3 endpoint;
    Vector3 player;
    bool result = false;
    const uint32_t *command;
    do {
        if (!cycle)
            break;
        command = ScanEndpointCommands(((const uint32_t *)(cycle->cycleCommandPtr)), false);
        if (command && command[0] == CycleOpcode_RequestNearestDoorTransition) {
            ++command;
            if (g_cycleCommandScanHasPosition) {
                endpoint.x = g_cycleCommandScanPosition.x;
                endpoint.y = g_cycleCommandScanPosition.y;
                endpoint.z = g_cycleCommandScanPosition.z;
            } else
                GetPathEndpointPosition(cycle, &endpoint);
            CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &player);
            player.x = player.x - endpoint.x;
            player.z = player.z - endpoint.z;
            if (4.0f > SHEN_FMA(player.x, player.x, player.z * player.z))
                result = true;
            else {
                command = ScanEndpointCommands(command, true);
                if (command && command[0] == CycleOpcode_SetAreaTag && command[1] == SHEN_NAME_VALUE(g_areaIdCopy) && !AreaAllowsCycle(command[1]))
                    result = true;
            }
        }
    } while (0);
    return result;
}
const uint32_t *ScanEndpointCommands(const uint32_t *command, bool followingDoor) {
    const uint32_t *result;
    bool done = false;
    g_cycleCommandScanHasPosition = 0;
    do {
        const int32_t op = (int16_t)command[0];
        if (!op || op >= 62)
            break;
        switch (op) {
        default:
            done = true;
            break;
        case 0:
        case 0xa:
            command += 1;
            break;
        case 1:
        case 0x36:
            if (followingDoor)
                command += 4;
            else
                done = true;
            break;
        case 2:
            command += 2;
            break;
        case 3: {
            const float *const position = (const float *)command;
            command += 5;
            g_cycleCommandScanHasPosition = 1;
            g_cycleCommandScanPosition.x = position[1];
            g_cycleCommandScanPosition.y = position[2];
            g_cycleCommandScanPosition.z = position[3];
            break;
        }
        case 9:
            command += 2;
            break;
        case 0xf:
            command += 2;
            break;
        case 0x10:
        case 0x2d:
            command += 12;
            break;
        case 0x11:
        case 0x2e:
            command += 2;
            break;
        case 0x19:
            command += 6;
            break;
        case 0x30:
            command += 4;
            break;
        case 0x21:
        case 0x39:
            if (followingDoor)
                command += 3;
            else
                done = true;
            break;
        case 0x28:
            command += 2;
            break;
        case 0x1a:
            command += 4;
            break;
        case 7:
        case 0x37:
        case 0x38:
            command += 2;
            break;
        }
    } while (!done);
    result = nullptr;
    if (done)
        result = command;
    return result;
}
bool ApproachSteeringTargetXZ(MobjCycle *cycle, float factor) {
    Vector3 delta;
    float distanceSquared;
    float reach;
    bool result = false;
    {
        Vector3 *const d = &delta;
        d->x = cycle->pos.x - cycle->steeringTarget.x;
        d->z = cycle->pos.z - cycle->steeringTarget.z;
        distanceSquared = SHEN_FMA(d->x, d->x, d->z * d->z);
    }
    reach = GetCycleMovementStep(cycle) * factor;
    if (1.1920929e-07f > SHEN_FABS(distanceSquared))
        result = true;
    if (reach * reach > distanceSquared)
        result = true;
    if (result) {
        cycle->pos.x = cycle->steeringTarget.x;
        cycle->pos.z = cycle->steeringTarget.z;
    }
    return result;
}
static constexpr uint32_t kSteerMap = 0x80000000U;
enum { kSteerMapFacing = 0x40000000U };
enum { kSteerPlayer = 0x20000000U };
enum { kSteerCharacterObjects = 0x10000000U };
enum { kSteerHumanActors = 0x08000000U };
enum { kSteerCycleActors = 0x04000000U };
enum { kSteerMoveObjects = 0x02000000U };
enum { kSteerStaticVolumes = 0x01000000U };
enum { kSteerConversationCorridor = 0x00800000U };
struct SteeringExclusionQuad {
    Vector2 corners[4];
};

static const SteeringExclusionQuad *g_currentSteeringRectangles = nullptr;

static bool IsDobuitaNoRootClamp(const MobjCycle *cycle);
static float SteeringDistanceFromTarget(const MobjCycle *cycle);
static bool SteerAroundRyoCorridor(MobjCycle *cycle, SteeringShapeXZ *shape, MobjCycle *actor);
static bool SteerTowardActorWithGate(MobjCycle *cycle, SteeringShapeXZ *shape, MobjCycle *actor);
static bool SteerTowardVolume(MobjCycle *cycle, SteeringShapeXZ *shape, const IntersectionEntry *volume);
static bool SteeringShapeHitsMap(const SteeringShapeXZ *shape, const uint8_t *mask);
static bool IsInsideSteeringExclusion(const Vector3 *point);

uint32_t AdjustDesiredYawForSteeringCollision(MobjCycle *cycle) {
    SteeringProjectionBounds bounds;
    ObjectProjectionData subject;
    ObjectProjectionData query;
    OrientedSteeringQuadParams rotation;
    Vector3 *candidates[4];
    Vector3 end;
    float alignment[4];
    float one;
    float zero;
    float probeLength;
    float facingSide;
    float limit;
    uint32_t mapBlocked;
    uint32_t result;
    Vector3 *found;
    int8_t index;
    int8_t other;
    int8_t sameSide;
    subject.center.x = cycle->pos.x;
    subject.center.y = cycle->pos.y;
    subject.center.z = cycle->pos.z;
    if (cycle->obj)
        subject.facingAngle16 = charaGetWorldYaw(cycle->obj);
    else
        subject.facingAngle16 = cycle->desiredPathYaw;
    subject.forward.x = -CalculateFixedSine(subject.facingAngle16);
    subject.forward.y = 0.0f;
    subject.forward.z = -CalculateFixedCosine(subject.facingAngle16);
    subject.heading.x = -CalculateFixedSine(cycle->desiredPathYaw);
    subject.heading.y = 0.0f;
    subject.heading.z = -CalculateFixedCosine(cycle->desiredPathYaw);
    subject.projHeight = GetCycleMovementStep(cycle);
    subject.halfBoxExtent.x = subject.projHeight * 150.0f;
    subject.halfBoxExtent.y = cycle->steeringHalfWidth;
    subject.halfBoxExtent.z = cycle->steeringHalfDepth;
    subject.angYoffset = GetMoveObjectCollisionOffset(cycle);
    rotation.center = &subject.center;
    rotation.yaw = subject.facingAngle16;
    rotation.half_width = subject.halfBoxExtent.y;
    if (subject.halfBoxExtent.z > 0.0f)
        rotation.half_depth = subject.halfBoxExtent.z;
    else
        rotation.half_depth = subject.halfBoxExtent.y;
    rotation.yaw_offset = subject.angYoffset;
    rotation.out_corners = subject.corners;
    ApplyRotationMatrix(&rotation);

    one = CalculateFixedSine(0x4000);
    zero = CalculateFixedCosine(0x4000);
    bounds.directions[0].x = subject.forward.x * zero - subject.forward.z * one;
    bounds.directions[0].y = 0.0f;
    bounds.directions[0].z = one * subject.forward.x + subject.forward.z * zero;
    bounds.directions[1].x = subject.forward.x * zero + subject.forward.z * one;
    bounds.directions[1].y = 0.0f;
    bounds.directions[1].z = -(subject.forward.x * one) + subject.forward.z * zero;
    bounds.directions[2].x = subject.forward.x * zero + subject.forward.z * one;
    bounds.directions[2].y = 0.0f;
    bounds.directions[2].z = -(subject.forward.x * one) + subject.forward.z * zero;
    bounds.directions[3].x = subject.forward.x * zero - subject.forward.z * one;
    bounds.directions[3].y = 0.0f;
    bounds.directions[3].z = one * subject.forward.x + subject.forward.z * zero;
    bounds.minDistanceSquared = subject.halfBoxExtent.x * subject.halfBoxExtent.x;

    if (((SteeringFlagBits *)&cycle->flags)->characterObjects) {
        SteeringCollisionObject *object;
        for (object = GetFirstSteeringCollisionObject(); object; object = GetNextSteeringCollisionObject()) {
            Character *const character = object->character;
            const CollisionQuery *const collision = object->shape;
            if (character == cycle->obj || !BuildProjectionObjectCorners(collision, character, query.corners))
                continue;
            CHAR_GetPosition(character, &query.center);
            query.facingAngle16 = charaGetWorldYaw(character);
            query.forward.x = -CalculateFixedSine(query.facingAngle16);
            query.forward.y = 0.0f;
            query.forward.z = -CalculateFixedCosine(query.facingAngle16);
            query.heading.x = -CalculateFixedSine(query.facingAngle16);
            query.heading.y = 0.0f;
            query.heading.z = -CalculateFixedCosine(query.facingAngle16);
            query.projHeight = 0.0f;
            query.halfBoxExtent.x = 0.0f;
            query.halfBoxExtent.y = 0.0f;
            query.halfBoxExtent.z = 0.0f;
            query.angYoffset = 0.0f;
            ComputeRotatedProjectionBounds(&bounds, &subject, &query);
        }
    }
    if (((SteeringFlagBits *)&cycle->flags)->staticVolumes) {
        IntersectionEntry *volume;
        for (volume = GetFirstIntersectionVolume(); volume; volume = GetNextIntersectionVolume())
            ProjectSteeringVolume(&bounds, &subject, volume);
        for (volume = GetFirstDynamicTurnVolume(); volume; volume = GetNextDynamicTurnVolume())
            ProjectSteeringVolume(&bounds, &subject, volume);
    }
    if (((SteeringFlagBits *)&cycle->flags)->player) {
        Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
        CHAR_GetPosition(ryo, &query.center);
        query.facingAngle16 = charaGetWorldYaw(ryo);
        query.forward.x = -CalculateFixedSine(query.facingAngle16);
        query.forward.y = 0.0f;
        query.forward.z = -CalculateFixedCosine(query.facingAngle16);
        query.heading.x = -CalculateFixedSine(query.facingAngle16);
        query.heading.y = 0.0f;
        query.heading.z = -CalculateFixedCosine(query.facingAngle16);
        query.projHeight = CPCT_GetResolvedMovementSpeed();
        query.halfBoxExtent.x = query.projHeight * 75.0f;
        query.halfBoxExtent.y = g_cyclePlayerCollision.radius;
        query.halfBoxExtent.z = g_cyclePlayerCollision.halfDepth;
        query.angYoffset = g_cyclePlayerCollision.yawOffset;
        ComputeRotatedProjectionBounds(&bounds, &subject, &query);
    }
    if (0.08f > GetCycleMovementStep(cycle)) {
        MobjEntry *entry;
        for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram)
            ProjectActorSteeringBounds(&bounds, cycle, &subject, entry->ctx);
        for (entry = g_RunningPrograms; entry; entry = entry->nextDormantProgram)
            ProjectActorSteeringBounds(&bounds, cycle, &subject, entry->ctx);
    }

    result = 1;
    probeLength = 2.0f;
    if (4.0f > bounds.minDistanceSquared)
        probeLength = SHEN_SQRT(bounds.minDistanceSquared) * 2.0f;
    mapBlocked = 0;
    if (((SteeringFlagBits *)&cycle->flags)->map && !IsInsideSteeringExclusion(&subject.center)) {
        end.x = probeLength * subject.heading.x + subject.center.x;
        end.z = probeLength * subject.heading.z + subject.center.z;
        mapBlocked = SteeringLineHitsMap(subject.center.x, subject.center.z, end.x, end.z);
    }
    if (!mapBlocked) {
        do {
            if (0.0f > SteeringCrossXZ(&subject.heading, &bounds.directions[0]) || SteeringCrossXZ(&subject.heading, &bounds.directions[1]) > 0.0f)
                goto finish;
            if (SteeringCrossXZ(&subject.heading, &bounds.directions[2]) > 0.0f && 0.0f > SteeringCrossXZ(&subject.heading, &bounds.directions[3]))
                goto finish;
        } while (0);
    }
    candidates[0] = &bounds.directions[0];
    candidates[1] = &bounds.directions[1];
    candidates[2] = &bounds.directions[2];
    candidates[3] = &bounds.directions[3];
    for (index = 0; index < 4; ++index) {
        (void)VECTOR3_NORMALIZE(candidates[index]);
        alignment[index] = SteeringDotXZ(&subject.heading, candidates[index]);
    }
    for (index = 0; index < 3; ++index) {
        other = index;
        while (++other < 4) {
            if (alignment[other] > alignment[index]) {
                do {
                    Vector3 *const swapped = candidates[index];
                    Vector3 **const second = &candidates[other];
                    candidates[index] = *second;
                    *second = swapped;
                } while (0);
                do {
                    float *const second = &alignment[other];
                    const float swapped = *second;
                    const float kept = alignment[index];
                    alignment[index] = swapped;
                    *second = kept;
                } while (0);
            }
        }
    }
    facingSide = SteeringCrossXZ(&subject.heading, &subject.forward);
    sameSide = 0;
    for (index = 0; index < 4; ++index) {
        if (facingSide > 0.0f) {
            if (SteeringCrossXZ(&subject.heading, candidates[index]) > 0.0f) {
                Vector3 *const swapped = candidates[sameSide];
                candidates[sameSide] = candidates[index];
                candidates[index] = swapped;
                ++sameSide;
            }
        } else {
            if (0.0f > SteeringCrossXZ(&subject.heading, candidates[index])) {
                Vector3 *const swapped = candidates[sameSide];
                candidates[sameSide] = candidates[index];
                candidates[index] = swapped;
                ++sameSide;
            }
        }
    }
    found = nullptr;
    limit = CalculateFixedCosine(0x2000);
    for (index = 0; index < 4; ++index) {
        if (subject.halfBoxExtent.y * subject.halfBoxExtent.y + subject.halfBoxExtent.z * subject.halfBoxExtent.z > bounds.minDistanceSquared ||
            SteeringDotXZ(&subject.forward, &subject.heading) > 0.0f) {
            if (limit > SteeringDotXZ(&subject.forward, candidates[index]))
                continue;
        }
        {
            Vector3 **const candidate = &candidates[index];
            if (((SteeringFlagBits *)&cycle->flags)->mapFacing) {
                int8_t corner;
                if (0.0f > SteeringCrossXZ(&subject.heading, *candidate))
                    corner = 3;
                else
                    corner = 0;
                end.x = probeLength * (*candidate)->x + subject.corners[corner].x;
                end.z = probeLength * (*candidate)->z + subject.corners[corner].z;
                if (SteeringLineHitsMap(subject.corners[corner].x, subject.corners[corner].z, end.x, end.z))
                    continue;
            }
        }
        found = candidates[index];
        break;
    }
    if (!found) {
        if (mapBlocked)
            result = 0;
        if (subject.halfBoxExtent.y * subject.halfBoxExtent.y + subject.halfBoxExtent.z * subject.halfBoxExtent.z > bounds.minDistanceSquared)
            result = 0;
    } else
        cycle->desiredPathYaw = ((int16_t)(ArcTan2Fixed(-found->x, -found->z)));
finish:
    return result;
}

void ProjectActorSteeringBounds(SteeringProjectionBounds *bounds, MobjCycle *cycle, const ObjectProjectionData *basis, MobjCycle *actor) {
    Vector3 delta;
    ObjectProjectionData query;
    Vector3 ryoPosition;
    if (!actor->obj || SHEN_NAME_VALUE(actor->moveConfig->obj_id) == SHEN_NAME_VALUE(cycle->moveConfig->obj_id) ||
#if defined(SHENMUE_S1_SHC)
        !((SteeringFlagBits *)&cycle->flags)->conversationCorridor)
#else
        (cycle->flags & kSteerConversationCorridor) == 0)
#endif
        return;
    if (actor->xmResumeState) {
        Character *const ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
        CHAR_GetPosition(ryo, &ryoPosition);
        CHAR_GetPosition(actor->obj, &query.center);
        query.forward.x = query.center.x - ryoPosition.x;
        query.forward.y = 0.0f;
        query.forward.z = query.center.z - ryoPosition.z;
        query.center.x = (ryoPosition.x + query.center.x) / 2.0f;
        query.center.y = 0.0f;
        query.center.z = (ryoPosition.z + query.center.z) / 2.0f;
        query.halfBoxExtent.y = Vector3_NormalizeInPlace(&query.forward) / 2.0f;
        query.halfBoxExtent.z = actor->steeringHalfWidth;
        query.angYoffset = 0.0f;
        query.heading.x = query.forward.x;
        query.heading.y = query.forward.y;
        query.heading.z = query.forward.z;
        query.facingAngle16 = ((int16_t)(ArcTan2Fixed(-query.forward.x, -query.forward.z)));
        query.projHeight = 0.0f;
        query.halfBoxExtent.x = 0.0f;
        ComputeRotatedProjectionBounds(bounds, basis, &query);
    }
    if (actor->u.trackedMobj == cycle) {
        delta.x = actor->u.trackedMobj->pos.x - actor->pos.x;
        delta.z = actor->u.trackedMobj->pos.z - actor->pos.z;
        if (delta.x * delta.x + delta.z * delta.z > 2.25f)
            return;
    }
    CHAR_GetPosition(actor->obj, &query.center);
    query.facingAngle16 = actor->desiredPathYaw;
    query.forward.x = -CalculateFixedSine(query.facingAngle16);
    query.forward.y = 0.0f;
    query.forward.z = -CalculateFixedCosine(query.facingAngle16);
    query.heading.x = -CalculateFixedSine(actor->desiredPathYaw);
    query.heading.y = 0.0f;
    query.heading.z = -CalculateFixedCosine(actor->desiredPathYaw);
    query.projHeight = GetCycleMovementStep(actor);
    query.halfBoxExtent.x = query.projHeight * 30.0f;
    query.halfBoxExtent.y = actor->steeringHalfWidth;
    query.halfBoxExtent.z = actor->steeringHalfDepth;
    query.angYoffset = GetMoveObjectCollisionOffset(actor);
    ComputeRotatedProjectionBounds(bounds, basis, &query);
}

void ProjectSteeringVolume(SteeringProjectionBounds *bounds, const ObjectProjectionData *basis, const IntersectionEntry *volume) {
    ObjectProjectionData query;
    query.center.x = volume->position.x;
    query.center.y = volume->position.y;
    query.center.z = volume->position.z;
    query.facingAngle16 = volume->yaw;
    query.forward.x = -CalculateFixedSine(query.facingAngle16);
    query.forward.y = 0.0f;
    query.forward.z = -CalculateFixedCosine(query.facingAngle16);
    query.heading.x = query.forward.x;
    query.heading.y = query.forward.y;
    query.heading.z = query.forward.z;
    query.projHeight = 0.0f;
    query.halfBoxExtent.x = 0.0f;
    query.halfBoxExtent.y = volume->halfWidth;
    query.halfBoxExtent.z = volume->halfDepth;
    query.angYoffset = -volume->yawOffset;
    ComputeRotatedProjectionBounds(bounds, basis, &query);
}

#pragma inline(ProjectionDotXZ, ProjectionCrossXZ)
static float ProjectionDotXZ(const Vector3 *a, const Vector3 *b) {
    return a->x * b->x + a->z * b->z;
}

static float ProjectionCrossXZ(const Vector3 *a, const Vector3 *b) {
    return a->z * b->x - a->x * b->z;
}

void ComputeRotatedProjectionBounds(SteeringProjectionBounds *bounds, const ObjectProjectionData *basis, const ObjectProjectionData *shape) {
    OrientedSteeringQuadParams rotation;
    Vector3 sweep;
    Vector3 corners[4];
    Vector3 delta;
    Vector3 left;
    Vector3 right;
    float one;
    float zero;
    float distanceSquared;
    int8_t pass;
    int8_t corner;
    delta.x = shape->center.x - basis->center.x;
    delta.y = 0.0f;
    delta.z = shape->center.z - basis->center.z;
    distanceSquared = delta.x * delta.x + delta.z * delta.z;
    if (distanceSquared > basis->halfBoxExtent.x * basis->halfBoxExtent.x)
        return;
    if (0.0f > ProjectionDotXZ(&basis->forward, &delta))
        return;
    sweep.x = shape->halfBoxExtent.x * shape->forward.x;
    sweep.z = shape->halfBoxExtent.x * shape->forward.z;
    if (shape->halfBoxExtent.y > 0.0f) {
        rotation.center = &shape->center;
        rotation.yaw = shape->facingAngle16;
        rotation.half_width = shape->halfBoxExtent.y;
        if (shape->halfBoxExtent.z > 0.0f)
            rotation.half_depth = shape->halfBoxExtent.z;
        else
            rotation.half_depth = shape->halfBoxExtent.y;
        rotation.half_width *= 1.09999995f;
        rotation.half_depth *= 1.09999995f;
        rotation.yaw_offset = shape->angYoffset;
        rotation.out_corners = corners;
        ApplyRotationMatrix(&rotation);
        corners[0].x += sweep.x;
        corners[0].z += sweep.z;
        corners[3].x += sweep.x;
        corners[3].z += sweep.z;
    } else {
        for (corner = 0; corner < 4; ++corner) {
            corners[corner].x = shape->corners[corner].x;
            corners[corner].z = shape->corners[corner].z;
        }
    }
    one = CalculateFixedSine(0x4000);
    zero = CalculateFixedCosine(0x4000);
    left.x = basis->forward.x * zero - basis->forward.z * one;
    left.y = 0.0f;
    left.z = basis->forward.x * one + basis->forward.z * zero;
#if defined(SHENMUE_S1_SHC)
    right.x = basis->forward.x * zero + basis->forward.z * one;
#else
    right.x = basis->forward.z * one + basis->forward.x * zero;
#endif
    right.y = 0.0f;
    right.z = basis->forward.z * zero - basis->forward.x * one;
    for (pass = 0; pass < 2; ++pass) {
        int8_t anchor = 1;
        if (pass > 0)
            anchor = 2;
        for (corner = 0; corner < 4; ++corner) {
            const Vector3 *d;
            delta.x = corners[corner].x - basis->corners[anchor].x;
            delta.y = 0.0f;
            delta.z = corners[corner].z - basis->corners[anchor].z;

            d = &delta;
            if (d->x > 1.1920929e-07f || d->x < -1.1920929e-07f || d->z > 1.1920929e-07f || d->z < -1.1920929e-07f) {
                if (ProjectionCrossXZ(&left, &delta) > 0.0f) {
                    left.x = delta.x;
                    left.z = delta.z;
                }
                if (0.0f > ProjectionCrossXZ(&right, &delta)) {
                    right.x = delta.x;
                    right.z = delta.z;
                }
                distanceSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                if (bounds->minDistanceSquared > distanceSquared)
                    bounds->minDistanceSquared = distanceSquared;
            }
        }
    }
    if (ProjectionCrossXZ(&bounds->directions[0], &left) > 0.0f) {
        bounds->directions[0].x = left.x;
        bounds->directions[0].z = left.z;
    }
    if (0.0f > ProjectionCrossXZ(&bounds->directions[1], &right)) {
        bounds->directions[1].x = right.x;
        bounds->directions[1].z = right.z;
    }
    if (ProjectionCrossXZ(&basis->forward, &right) > 0.0f) {
        if (0.0f > ProjectionCrossXZ(&bounds->directions[2], &right)) {
            bounds->directions[2].x = right.x;
            bounds->directions[2].z = right.z;
        }
        return;
    }
    if (0.0f > ProjectionCrossXZ(&basis->forward, &left)) {
        if (ProjectionCrossXZ(&bounds->directions[3], &left) > 0.0f) {
            bounds->directions[3].x = left.x;
            bounds->directions[3].z = left.z;
        }
        return;
    }
    (void)VECTOR3_NORMALIZE(&left);
    (void)VECTOR3_NORMALIZE(&right);
    if (ProjectionDotXZ(&basis->heading, &right) > ProjectionDotXZ(&basis->heading, &left)) {
        bounds->directions[3].x = left.x;
        bounds->directions[3].z = left.z;
    } else {
        bounds->directions[2].x = right.x;
        bounds->directions[2].z = right.z;
    }
}

bool BuildProjectionObjectCorners(const CollisionQuery *shape, Character *character, Vector3 *corners) {
    Vector3 position;
    bool valid;
    CHAR_GetPosition(character, &position);
    switch (shape->mode) {
    default: {
        int8_t n;
        for (n = 0; n < 4; ++n) {
            corners[n].x = position.x;
            corners[n].y = position.y;
            corners[n].z = position.z;
        }
        valid = false;
        break;
    }
    case CQ_Circle: {
        OrientedSteeringQuadParams rotation;
        rotation.center = &position;
        rotation.yaw = charaGetWorldYaw(character);
        rotation.half_width = shape->shape.circle.radius;
        rotation.half_depth = shape->shape.circle.radius;
        rotation.yaw_offset = 0;
        rotation.out_corners = corners;
        ApplyRotationMatrix(&rotation);
        valid = true;
        break;
    }
    case CQ_Parallelogram: {
        corners[0].x = shape->shape.parallelogram.origin.x;
        corners[0].y = position.y;
        corners[0].z = shape->shape.parallelogram.origin.y;
        corners[3].x = corners[0].x + shape->shape.parallelogram.edgeA.x;
        corners[3].y = position.y;
        corners[3].z = corners[0].z + shape->shape.parallelogram.edgeA.y;
        corners[1].x = corners[0].x + shape->shape.parallelogram.edgeB.x;
        corners[1].y = position.y;
        corners[1].z = corners[0].z + shape->shape.parallelogram.edgeB.y;
        corners[2].x = corners[3].x + shape->shape.parallelogram.edgeB.x;
        corners[2].y = position.y;
        corners[2].z = corners[3].z + shape->shape.parallelogram.edgeB.y;
        valid = true;
        break;
    }
    }
    return valid;
}

float SteeringDotXZ(const Vector3 *a, const Vector3 *b) {
    return a->x * b->x + a->z * b->z;
}

float SteeringCrossXZ(const Vector3 *a, const Vector3 *b) {
    return a->z * b->x - a->x * b->z;
}
float GetCycleMovementStep(MobjCycle *cycle) {
    float step;
    if (IsFixedSteeringActor(cycle)) {
        step = cycle->baseMoveSpeed;
    } else {
        step = cycle->animMoveSpeedScale * cycle->baseMoveSpeed;
        if (!((int16_t)cycle->currentOpcode == CycleOpcode_InitTimedPath || (int16_t)cycle->currentOpcode == CycleOpcode_UseMnrBEntry ||
              (int16_t)cycle->currentOpcode == CycleOpcode_WalkPath3D ||
              (int16_t)cycle->currentOpcode == CycleOpcode_BeginTalkMoveToTaggedPosition ||
              ((int16_t)cycle->currentOpcode == CycleOpcode_StartLinkedCycle && cycle->linkedCycleState == CycleOpcode_WalkPath3D)))
            step = 0.0f;
    }
    return step;
}

static float SteeringDistanceFromTarget(const MobjCycle *cycle) {
    Vector3 position;
    Vector3 delta;
    if (!IsFixedSteeringActor(cycle) && cycle->obj) {
        if (cycle->mot)
            MOTI_GetCurrentRootPosition(cycle->mot, &position);
        else
            CHAR_GetPosition(cycle->obj, &position);
    } else {
        position.x = cycle->pos.x;
        position.y = cycle->pos.y;
        position.z = cycle->pos.z;
    }
    {
        Vector3 *const d = &delta;
        d->x = position.x - cycle->steeringTarget.x;
        d->y = 0.0f;
        d->z = position.z - cycle->steeringTarget.z;
        return SHEN_FMA(d->x, d->x, d->z * d->z);
    }
}
float MOBJ_OnlyReadMOTNPositionValues(Vector3 *travel, MobjCycle *cycle) {
    Vector3 start;
    float result = 0.0017361109f;
    Character *obj = cycle->obj;
    MotionInformationWork *motion = cycle->mot;
    bool idle;
#if MATCHING
    *(&idle) = motion == nullptr;
#else
    idle = motion == nullptr;
#endif
    do {
        if (!(!idle && obj && cycle->modelState && travel))
            break;
        {
        const int32_t animationId = MOTI_GetCurrentAnimationId(motion);
        float end;
        if (motion->frameTimer != motion->frameStart) {
            MOTN_ReadRootPositionAtFrame_Vector3Ptr(animationId, motion->basePoseTemplateIndex, motion->frameTimerRef, &start);
            end = motion->frameTimer;
        } else {
            MOTN_ReadRootPositionAtFrame_Vector3Ptr(animationId, motion->basePoseTemplateIndex, motion->frameTimer, &start);
            end = motion->frameTimer + motion->playbackRate;
        }
        MOTN_ReadRootPositionAtFrame_Vector3Ptr(animationId, motion->basePoseTemplateIndex, end, travel);
        travel->x -= start.x;
        travel->z -= start.z;
        result = SHEN_FMA(travel->x, travel->x, travel->z * travel->z);
        }
    } while (0);
    return result;
}

float GetMoveObjectCollisionOffset(const MobjCycle *cycle) {
    float offset;
    if (cycle->moveObjRuntime) {
        if (cycle->moveObjRuntime->moveObjectKind == 5)
            offset = 1.0f;
        else if (!cycle->moveObjRuntime->moveObjectKind || cycle->moveObjRuntime->moveObjectKind == 1)
            offset = -cycle->moveObjRuntime->tokenLocalOffset.z;
        else
            offset = 0.0f;
    } else
        offset = 0.0f;
    return offset;
}

void ApplyRotationMatrix(const OrientedSteeringQuadParams *params) {
    Vector3 side;
    Vector3 front;
    Vector3 offset;
    Vector3 direction;
    float depthZ;
    float depthX;
    float widthZ;
    float widthX;
    direction.x = -SinFixed(((int16_t)(params->yaw)));
    direction.z = -CosFixed(((uint16_t)(params->yaw)));
    offset.x = direction.x * params->yaw_offset;
    offset.z = direction.z * params->yaw_offset;
    widthX = params->half_width * direction.x;
    widthZ = params->half_width * direction.z;
    depthX = direction.x * params->half_depth;
    depthZ = direction.z * params->half_depth;
    front.x = widthX + depthZ;
    side.x = widthX - depthZ;
    front.z = widthZ - depthX;
    side.z = widthZ + depthX;
    params->out_corners[0].x = (params->center->x + front.x) + offset.x;
    params->out_corners[0].y = params->center->y;
    params->out_corners[0].z = (params->center->z + front.z) + offset.z;
    params->out_corners[3].x = (params->center->x + side.x) + offset.x;
    params->out_corners[3].y = params->center->y;
    params->out_corners[3].z = (params->center->z + side.z) + offset.z;
    params->out_corners[1].x = (params->center->x - side.x) + offset.x;
    params->out_corners[1].y = params->center->y;
    params->out_corners[1].z = (params->center->z - side.z) + offset.z;
    params->out_corners[2].x = (params->center->x - front.x) + offset.x;
    params->out_corners[2].y = params->center->y;
    params->out_corners[2].z = (params->center->z - front.z) + offset.z;
}

static void SelectSteeringCollisionGrid(MobjCycle *cycle) {
    g_currentSteeringRectangles = ((const SteeringExclusionQuad *)(FindFileSection(nullptr, g_areaIdCopy)));
    if (cycle->obj && cycle->mot) {
        CharacterNode *const node = CHAR_GetTransformNode(cycle->obj);
        ((CharacterIdTransform *)(node))->layer = cycle->proximityGroup;
        COLS_SelectCharacterMapQuery(node);
    } else {
        COLS_SelectMapQuerySection(cycle->proximityGroup);
    }
}

void UpdateMOTNSplines() {
    MobjEntry *entry;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
        MobjCycle *const cycle = entry->ctx;
        if (!cycle->modelState)
            continue;
        UpdateNpcSteeringFromMOTN(cycle, 1);
    }
}

void SaveCycleFlags(MobjCycle *cycle) {
    cycle->previousFlags = cycle->flags;
    cycle->flags = 0xffffffffU;
}

uint32_t UpdateNpcSteeringFromMOTN(MobjCycle *cycle, int32_t applyPosition) {
    SteeringShapeXZ shape;
    SteeringShapeXZ other;
    SteeringShapeXZ saved;
    OrientedSteeringQuadParams rotation;
    Vector3 origin;
    Vector3 delta;
    Vector3 start;
    int32_t group;
    uint32_t adjusted;
    MobjEntry *entry;
    float epsilon;
    const bool noRootClamp = IsDobuitaNoRootClamp(cycle);
    const bool fixedActor = IsFixedSteeringActor(cycle);
    cycle->steeringCollisionResult = 0;
    epsilon = 1.1920929e-07f;
    if (!noRootClamp && applyPosition && SHEN_FABS(SteeringDistanceFromTarget(cycle)) < epsilon && (int16_t)cycle->currentOpcode != 13) {
        cycle->flags = cycle->previousFlags;
        ((SteeringFlagBits *)&cycle->flags)->mapFacing = 1;
        return 0;
    }
    if ((int16_t)cycle->currentOpcode == 1 || (int16_t)cycle->currentOpcode == 11) {
        ((SteeringFlagBits *)&cycle->flags)->map = 1;
        ((SteeringFlagBits *)&cycle->flags)->mapFacing = 1;
    }
    if (!fixedActor && cycle->modelState && cycle->obj) {
        if (cycle->mot)
            MOTI_GetCurrentRootPosition(cycle->mot, &start);
        else
            CHAR_GetPosition(cycle->obj, &start);
    } else {
        start.x = cycle->pos.x;
        start.y = cycle->pos.y;
        start.z = cycle->pos.z;
    }
    group = cycle->proximityGroup;
    shape.center.x = start.x;
    shape.center.y = start.y;
    shape.center.z = start.z;
    shape.yaw = cycle->desiredPathYaw;
    if (cycle->steeringHalfDepth > 0.0f) {
        shape.radius = 0.0f;
        rotation.center = &shape.center;
        rotation.yaw = shape.yaw;
        rotation.half_width = cycle->steeringHalfWidth;
        rotation.half_depth = cycle->steeringHalfDepth;
        rotation.yaw_offset = GetMoveObjectCollisionOffset(cycle);
        rotation.out_corners = shape.quad_corners;
        ApplyRotationMatrix(&rotation);
    } else {
        shape.radius = cycle->steeringHalfWidth;
    }
    shape.push_resistance = 0;
    adjusted = 0;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
        if (!entry->ctx->modelState)
            continue;
        if (!entry->ctx->obj)
            continue;
        if (entry->ctx->moveConfig->obj_id == cycle->moveConfig->obj_id)
            continue;
        if (entry->ctx->proximityGroup != group)
            continue;
        if (entry->ctx->xmResumeState)
            adjusted |= SteerAroundRyoCorridor(cycle, &shape, entry->ctx);
        if (SteeringDistanceFromTarget(cycle) < SteeringDistanceFromTarget(entry->ctx) && applyPosition)
            continue;
        adjusted |= SteerTowardActorWithGate(cycle, &shape, entry->ctx);

    }
    for (entry = g_RunningPrograms; entry; entry = entry->nextDormantProgram) {
        if (!entry->ctx->obj)
            continue;
        if (entry->ctx->moveConfig->obj_id == cycle->moveConfig->obj_id)
            continue;
        if (CHAR_GetLayer(entry->ctx->obj) != group)
            continue;
        if (entry->ctx->xmResumeState)
            adjusted |= SteerAroundRyoCorridor(cycle, &shape, entry->ctx);
        adjusted |= SteerTowardActorWithGate(cycle, &shape, entry->ctx);
    }
    if (((SteeringFlagBits *)&cycle->flags)->staticVolumes) {
        IntersectionEntry *volume;
        uint32_t hit;
        saved.center.x = shape.center.x;
        saved.center.y = shape.center.y;
        saved.center.z = shape.center.z;
        saved.yaw = shape.yaw;
        hit = 0;
        for (volume = GetFirstIntersectionVolume(); volume; volume = GetNextIntersectionVolume())
            hit |= SteerTowardVolume(cycle, &shape, volume);
        for (volume = GetFirstDynamicTurnVolume(); volume; volume = GetNextDynamicTurnVolume())
            hit |= SteerTowardVolume(cycle, &shape, volume);
        if (hit) {
            if (((SteeringFlagBits *)&cycle->previousFlags)->staticVolumes)
                ((SteeringFlagBits *)&cycle->steeringCollisionResult)->staticVolumes = 1;
            else {
                ((SteeringFlagBits *)&cycle->flags)->staticVolumes = 0;
                hit = 0;
                shape.center.x = saved.center.x;
                shape.center.y = saved.center.y;
                shape.center.z = saved.center.z;
                shape.yaw = saved.yaw;
            }
        }
        adjusted |= hit;
    }
    if (((SteeringFlagBits *)&cycle->flags)->characterObjects) {
        SteeringCollisionObject *object;
        uint32_t hit = 0;
        for (object = GetFirstSteeringCollisionObject(); object; object = GetNextSteeringCollisionObject()) {
            Character *const character = object->character;
            const CollisionQuery *const collision = object->shape;
            if (character == cycle->obj)
                continue;
            CHAR_GetPosition(character, &other.center);
            if (collision->mode == CQ_Circle)
                other.radius = collision->shape.circle.radius;
            else if (collision->mode == CQ_Parallelogram) {
                other.radius = 0.0f;
                other.quad_corners[0].x = collision->shape.parallelogram.origin.x;
                other.quad_corners[0].y = other.center.y;
                other.quad_corners[0].z = collision->shape.parallelogram.origin.y;
                other.quad_corners[3].x = other.quad_corners[0].x + collision->shape.parallelogram.edgeA.x;
                other.quad_corners[3].y = other.center.y;
                other.quad_corners[3].z = other.quad_corners[0].z + collision->shape.parallelogram.edgeA.y;
                other.quad_corners[1].x = other.quad_corners[0].x + collision->shape.parallelogram.edgeB.x;
                other.quad_corners[1].y = other.center.y;
                other.quad_corners[1].z = other.quad_corners[0].z + collision->shape.parallelogram.edgeB.y;
                other.quad_corners[2].x = other.quad_corners[3].x + collision->shape.parallelogram.edgeB.x;
                other.quad_corners[2].y = other.center.y;
                other.quad_corners[2].z = other.quad_corners[3].z + collision->shape.parallelogram.edgeB.y;
            } else
                continue;
            other.yaw = ((int16_t)(charaGetWorldYaw(character)));
            other.push_resistance = 0xff;
            hit |= shenResolveSteeringShapeOverlapXZ(&shape, &other);
        }
        if (hit)
            ((SteeringFlagBits *)&cycle->steeringCollisionResult)->characterObjects = 1;
        adjusted |= hit;
    }
    if (((SteeringFlagBits *)&cycle->flags)->player) {
        Character *const player = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
        const float margin = 0.29999999f;
        if (CHAR_GetLayer(player) == group) {
            CHAR_GetPosition(player, &other.center);
            other.yaw = ((int16_t)(charaGetWorldYaw(player)));
            if (g_cyclePlayerCollision.halfDepth > 0.0f) {
                other.radius = 0.0f;
                rotation.center = &other.center;
                rotation.yaw = other.yaw;
                rotation.half_width = g_cyclePlayerCollision.radius;
                rotation.half_depth = g_cyclePlayerCollision.halfDepth;
                if (noRootClamp) {
                    rotation.half_width += margin;
                    rotation.half_depth += margin;
                }
                rotation.yaw_offset = g_cyclePlayerCollision.yawOffset;
                rotation.out_corners = other.quad_corners;
                ApplyRotationMatrix(&rotation);
            } else {
                other.radius = g_cyclePlayerCollision.radius;
                if (noRootClamp)
                    other.radius += margin;
            }
            other.push_resistance = 0xff;
            {
            const uint32_t hit = shenResolveSteeringShapeOverlapXZ(&shape, &other);
            adjusted |= hit;
            if (hit)
                ((SteeringFlagBits *)&cycle->steeringCollisionResult)->player = 1;
            }
        }
    }
    if (cycle->steeringCollisionResult && applyPosition && !noRootClamp && !fixedActor && cycle->mot) {
        const int16_t opcode = cycle->currentOpcode;
        if (opcode == 2 || opcode == 4 || opcode == 7 || opcode == 12 || opcode == 18 || opcode == 19 || opcode == 26 || opcode == 34) {
            const uint16_t animation = MOTI_GetCurrentAnimationId(cycle->mot);
            if (animation != cycle->moveConfig->motionParamIds[8]) {
                float allowed;
                float moved;
                MOTN_ReadRootPositionAtStart(animation, cycle->mot->basePoseTemplateIndex, &origin);
                if (cycle->mot->frameTimerRef < 0.0f)
                    MOTN_ReadRootPositionAtFrame_Vector3Ptr(animation, cycle->mot->basePoseTemplateIndex, cycle->mot->frameTimer, &delta);
                else
                    MOTN_ReadRootPositionAtFrame_Vector3Ptr(animation, cycle->mot->basePoseTemplateIndex, cycle->mot->frameTimerRef, &delta);
                delta.x = delta.x - origin.x;
                delta.z = delta.z - origin.z;
                allowed = SHEN_FMA(delta.x, delta.x, delta.z * delta.z);
                delta.x = shape.center.x - cycle->xmptResumePos.x;
                delta.z = shape.center.z - cycle->xmptResumePos.z;
                moved = SHEN_FMA(delta.x, delta.x, delta.z * delta.z);
                if (moved > allowed) {
                    const float scale = SHEN_FABS(moved) < epsilon ? 1.0f : SHEN_SQRT(allowed / moved);
                    adjusted = 1;
                    delta.x = delta.x * scale;
                    delta.z = delta.z * scale;
                    shape.center.x = cycle->xmptResumePos.x + delta.x;
                    shape.center.z = cycle->xmptResumePos.z + delta.z;
                }
            }
        }
    }
    if (((SteeringFlagBits *)&cycle->flags)->mapFacing && ((SteeringFlagBits *)&cycle->flags)->map && !IsInsideSteeringExclusion(&shape.center)) {
        SelectSteeringCollisionGrid(cycle);
        if (SteeringShapeHitsMap(&shape, MAPCTRL_GetCollisionMask())) {
            adjusted = 1;
            shape.center.x = cycle->steeringTarget.x;
            shape.center.y = cycle->steeringTarget.y;
            shape.center.z = cycle->steeringTarget.z;
            shape.yaw = cycle->steeringTargetYaw;
            ((SteeringFlagBits *)&cycle->steeringCollisionResult)->mapFacing = 1;
        }
    }
    if (applyPosition && adjusted) {
        cycle->pos.x = shape.center.x;
        cycle->pos.z = shape.center.z;
        cycle->pos.y = MapProbe_UpdateIntersectionStateAtPoint(&cycle->pos);
        delta.x = shape.center.x - start.x;
        delta.y = 0.0f;
        delta.z = shape.center.z - start.z;
        if (fixedActor && cycle->moveObjRuntime)
            cycle->moveObjRuntime->pos = cycle->pos;
        CHAR_SetWorldPosition(cycle->obj, &cycle->pos);
        if (cycle->mot)
            MOTI_ApplyPositionOffset(cycle->mot, delta.x, delta.y, delta.z);
    }
    return adjusted;
}

static bool SteerAroundRyoCorridor(MobjCycle *cycle, SteeringShapeXZ *shape, MobjCycle *actor) {
    SteeringShapeXZ corridor;
    SteeringShapeXZ previous;
    SteeringShapeXZ saved;
    OrientedSteeringQuadParams rotation;
    Vector3 ryo;
    Vector3 direction;
    float squaredExtent;
    bool result;
    if (!((SteeringFlagBits *)&cycle->flags)->conversationCorridor || cycle->u.trackedMobj == actor || actor->u.trackedMobj == cycle || cycle->xmResumeState)
        return false;
    squaredExtent = SHEN_FMA(actor->steeringHalfWidth, actor->steeringHalfWidth, actor->steeringHalfDepth * actor->steeringHalfDepth);
    CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &ryo);
    CHAR_GetPosition(actor->obj, &corridor.center);
    direction.x = corridor.center.x - ryo.x;
    direction.y = 0.0f;
    direction.z = corridor.center.z - ryo.z;
    corridor.yaw = ((int16_t)(ArcTan2Fixed(-direction.x, -direction.z)));
    corridor.center.x = (corridor.center.x + ryo.x) / 2.0f;
    corridor.center.y = 0.0f;
    corridor.center.z = (corridor.center.z + ryo.z) / 2.0f;
    corridor.radius = 0.0f;
    rotation.center = &corridor.center;
    rotation.half_width = VECTOR3_NORMALIZE(&direction) / 2.0f;
    rotation.half_depth = SHEN_SQRT(squaredExtent);
    rotation.yaw = corridor.yaw;
    rotation.yaw_offset = 0.0f;
    rotation.out_corners = corridor.quad_corners;
    ApplyRotationMatrix(&rotation);
    corridor.push_resistance = 0xff;
    saved.center.x = shape->center.x;
    saved.center.y = shape->center.y;
    saved.center.z = shape->center.z;
    saved.yaw = shape->yaw;
    result = shenResolveSteeringShapeOverlapXZ(shape, &corridor);
    if (result) {
        previous.center.x = cycle->steeringTarget.x;
        previous.center.y = cycle->steeringTarget.y;
        previous.center.z = cycle->steeringTarget.z;
        previous.yaw = cycle->steeringTargetYaw;
        if (cycle->steeringHalfDepth > 0.0f) {
            previous.radius = 0.0f;
            rotation.center = &previous.center;
            rotation.yaw = previous.yaw;
            rotation.half_width = cycle->steeringHalfWidth * 0.9f;
            rotation.half_depth = cycle->steeringHalfDepth * 0.9f;
            rotation.yaw_offset = GetMoveObjectCollisionOffset(cycle);
            rotation.out_corners = previous.quad_corners;
            ApplyRotationMatrix(&rotation);
        } else
            previous.radius = cycle->steeringHalfWidth * 0.9f;
        if (shenResolveSteeringShapeOverlapXZ(&previous, &corridor)) {
            shape->center.x = saved.center.x;
            shape->center.y = saved.center.y;
            shape->center.z = saved.center.z;
            shape->yaw = saved.yaw;
            result = false;
        }
    }
    return result;
}

static bool SteerTowardActorWithGate(MobjCycle *cycle, SteeringShapeXZ *shape, MobjCycle *actor) {
    SteeringShapeXZ other;
    OrientedSteeringQuadParams rotation;
    bool result;
    if (!actor->moveObjRuntime) {
        const uint32_t type = actor->moveConfig->cycleClassCode;
        if (!((SteeringFlagBits *)&cycle->flags)->humanActors && (type == 0 || type == 1 || type == 2 || type == 3))
            return false;
        if (!((SteeringFlagBits *)&cycle->flags)->cycleActors && (type == 4 || type == 7 || type == 5 || type == 6))
            return false;
    } else {
        if (!((SteeringFlagBits *)&cycle->flags)->moveObjects)
            return false;
    }
    if (!IsFixedSteeringActor(actor) && actor->obj) {
        if (actor->mot)
            MOTI_GetCurrentRootPosition(actor->mot, &other.center);
        else
            CHAR_GetPosition(actor->obj, &other.center);
    } else {
        other.center.x = actor->pos.x;
        other.center.y = actor->pos.y;
        other.center.z = actor->pos.z;
    }
    other.yaw = actor->desiredPathYaw;
    if (actor->steeringHalfDepth > 0.0f) {
        other.radius = 0.0f;
        rotation.center = &other.center;
        rotation.yaw = other.yaw;
        rotation.half_width = actor->steeringHalfWidth;
        rotation.half_depth = actor->steeringHalfDepth;
        rotation.yaw_offset = GetMoveObjectCollisionOffset(actor);
        rotation.out_corners = other.quad_corners;
        ApplyRotationMatrix(&rotation);
    } else
        other.radius = actor->steeringHalfWidth;
    other.push_resistance = 0xff;
    result = shenResolveSteeringShapeOverlapXZ(shape, &other);
    if (result) {
        if (actor->moveObjRuntime)
            ((SteeringFlagBits *)&cycle->steeringCollisionResult)->moveObjects = 1;
        else {
            const uint32_t type = actor->moveConfig->cycleClassCode;
            if (type == 0 || type == 1 || type == 2 || type == 3)
                ((SteeringFlagBits *)&cycle->steeringCollisionResult)->humanActors = 1;
            if (type == 4 || type == 7 || type == 5 || type == 6)
                ((SteeringFlagBits *)&cycle->steeringCollisionResult)->cycleActors = 1;
        }
    }
    return result;
}

static bool SteerTowardVolume(MobjCycle *cycle, SteeringShapeXZ *shape, const IntersectionEntry *volume) {
    SteeringShapeXZ other;
    S1_COPY_VECTOR3(other.center, volume->position);
    other.yaw = ((int16_t)(volume->yaw));
    if (volume->halfDepth > 0.0f) {
        other.radius = 0.0f;
        {
        OrientedSteeringQuadParams rotation;
        rotation.center = &other.center;
        rotation.yaw = other.yaw;
        rotation.half_width = volume->halfWidth;
        rotation.half_depth = volume->halfDepth;
        rotation.yaw_offset = -volume->yawOffset;
        rotation.out_corners = other.quad_corners;
        ApplyRotationMatrix(&rotation);
        }
    } else {
        other.radius = volume->halfWidth;
    }
    other.push_resistance = 0xff;
    return shenResolveSteeringShapeOverlapXZ(STEER_SHAPE_REF(*shape), STEER_SHAPE_REF(other));
}

static bool CheckClearanceAgainstCycleList(MobjCycle *cycle, shen_name objectId, MobjEntry *entry, const SteeringShapeXZ *shape, bool runStart);

bool CheckClearanceAgainstRyoAndCycles(MobjCycle *cycle, bool runStart) {
    SteeringShapeXZ shape;
    SteeringShapeXZ other;
    OrientedSteeringQuadParams quad;
    Vector3 push;
    Character *player;
    bool collision;
    const shen_name objectId = cycle->moveConfig->obj_id;
    shape.center.x = cycle->pos.x;
    shape.center.y = cycle->pos.y;
    shape.center.z = cycle->pos.z;
    shape.yaw = cycle->desiredPathYaw;
    if (cycle->steeringHalfDepth > 0.0f) {
        shape.radius = 0.0f;
        quad.center = &shape.center;
        quad.yaw = shape.yaw;
        quad.half_width = cycle->steeringHalfWidth;
        quad.half_depth = cycle->steeringHalfDepth;
        quad.yaw_offset = GetMoveObjectCollisionOffset(cycle);
        quad.out_corners = shape.quad_corners;
        ApplyRotationMatrix(&quad);
    } else
        shape.radius = cycle->steeringHalfWidth;

#if defined(SHENMUE_S1_SHC)
    shape.push_resistance = 0;
#endif
    player = ((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo;
    CHAR_GetPosition(player, &other.center);
    other.yaw = ((int16_t)(charaGetWorldYaw(player)));
    other.radius = g_cyclePlayerCollision.radius;
    other.push_resistance = 127;

    if (shape.radius > 0.0f)
        collision = ResolveCircleOverlapXZ(&push, &shape, &other);
    else {
        push.x = push.z = 0.0f;
        collision = ResolveQuadCircleOverlapXZ(&push, &shape, &other);
    }
    if (!collision)
        collision = CheckClearanceAgainstCycleList(cycle, objectId, g_SimSetHead, &shape, runStart);
    if (!collision)
        collision = CheckClearanceAgainstCycleList(cycle, objectId, g_RunningPrograms, &shape, runStart);
    return collision;
}

static bool CheckClearanceAgainstCycleList(MobjCycle *cycle, shen_name objectId, MobjEntry *entry, const SteeringShapeXZ *shape, bool runStart) {
    SteeringShapeXZ other;
    OrientedSteeringQuadParams quad;
    Vector3 push;
    bool collision = false;
    float scale;
    if (runStart)
        scale = 3.0f;
    else
        scale = 1.0f;
    other.push_resistance = 127;
    for (; entry; entry = entry->nextDormantProgram) {
        MobjCycle *const actor = entry->ctx;
        if (actor->obj && actor->moveConfig->obj_id != objectId && actor->u.trackedMobj != cycle) {
            CHAR_GetPosition(actor->obj, &other.center);
            other.yaw = actor->desiredPathYaw;
            if (actor->steeringHalfDepth > 0.0f) {
                other.radius = 0.0f;
                quad.center = &other.center;
                quad.yaw = other.yaw;
                quad.half_width = actor->steeringHalfWidth * scale;
                quad.half_depth = actor->steeringHalfDepth * scale;
                quad.yaw_offset = GetMoveObjectCollisionOffset(actor);
                quad.out_corners = other.quad_corners;
                ApplyRotationMatrix(&quad);
            } else
                other.radius = actor->steeringHalfWidth;

            if (shape->radius > 0.0f) {
                if (other.radius > 0.0f)
                    collision = ResolveCircleOverlapXZ(&push, shape, &other);
                else
                    collision = CalculatePointVectorRelativeToTwoPoints(&push, shape, &other);
            } else if (other.radius > 0.0f) {
                push.x = push.z = 0.0f;
                collision = ResolveQuadCircleOverlapXZ(&push, shape, &other);
            } else
                collision = CalculateNormalVectorForQuadrilateral(&push, shape, &other);
        }
        if (collision)
            break;
    }
    return collision;
}

bool shenResolveSteeringShapeOverlapXZ(SteeringShapeXZ *lhs, SteeringShapeXZ *rhs) {
    Vector3 push;
    bool overlapped;
    if (lhs->radius > 0.0f) {
        if (rhs->radius > 0.0f)
            overlapped = ResolveCircleOverlapXZ(&push, lhs, rhs);
        else
            overlapped = CalculatePointVectorRelativeToTwoPoints(&push, lhs, rhs);
    } else if (rhs->radius > 0.0f) {
        push.x = push.z = 0.0f;
        overlapped = ResolveQuadCircleOverlapXZ(&push, lhs, rhs);
    } else
        overlapped = CalculateNormalVectorForQuadrilateral(&push, lhs, rhs);
    if (overlapped) {
        float share;
#if defined(SHENMUE_S1_SHC)
        if (lhs->push_resistance == 0) {
            if (rhs->push_resistance == 0)
                share = 0.5f;
            else
                share = 1.0f;
        } else if (lhs->push_resistance == 0xFF) {
            if (rhs->push_resistance == 0xFF)
                share = 0.5f;
            else
                share = 0.0f;
        } else
#else
        if (lhs->push_resistance == 0)
            share = rhs->push_resistance ? 1.0f : 0.5f;
        else if (lhs->push_resistance == 0xFF)
            share = rhs->push_resistance == 0xFF ? 0.5f : 0.0f;
        else
#endif
            share = ((float)(rhs->push_resistance)) / (((float)(lhs->push_resistance)) + ((float)(rhs->push_resistance)));
        lhs->center.x = SHEN_FMA(share, push.x, lhs->center.x);
        lhs->center.z = SHEN_FMA(share, push.z, lhs->center.z);
        rhs->center.x = rhs->center.x - push.x * (1.0f - share);
        rhs->center.z = rhs->center.z - push.z * (1.0f - share);
    }
    return overlapped;
}

static bool VehicleShapeIsBlocked(const SteeringShapeXZ *shape) {
    CollisionQuery query;
    bool result = false;
    if (shape->radius > 0.0f) {
        query.mode = CQ_Circle;
        query.shape.circle.center.x = shape->center.x;
        query.shape.circle.center.y = shape->center.z;
        query.shape.circle.radius = shape->radius;
    } else {
        query.mode = CQ_Parallelogram;
        query.shape.parallelogram.origin.x = shape->quad_corners[0].x;
        query.shape.parallelogram.origin.y = shape->quad_corners[0].z;
        query.shape.parallelogram.edgeA.x = shape->quad_corners[3].x - shape->quad_corners[0].x;
        query.shape.parallelogram.edgeA.y = shape->quad_corners[3].z - shape->quad_corners[0].z;
        query.shape.parallelogram.edgeB.x = shape->quad_corners[1].x - shape->quad_corners[0].x;
        query.shape.parallelogram.edgeB.y = shape->quad_corners[1].z - shape->quad_corners[0].z;
    }
    if (ExecuteMathFnWrapper((const CollisionLineQuery *)&query, MAPCTRL_GetCollisionMask()))
        result = true;
    return result;
}

bool IsVehicleCycleBlocked(MobjCycle *cycle) {
    SteeringShapeXZ shape;
    OrientedSteeringQuadParams rotation;
    Vector3 position;
    bool blocked = false;
    do {
        if (!cycle)
            break;
        if (!cycle->obj && !cycle->mot && !cycle->modelState)
            break;

        if ((int16_t)cycle->currentOpcode != CycleOpcode_InitTimedPath || (int16_t)cycle->currentOpcode != CycleOpcode_BeginTalkMoveToTaggedPosition)
            break;
        if (charaHasBlockingTPMRequest(cycle->obj) || ((SteeringFlagBits *)&cycle->steeringCollisionResult)->player)
            break;
        CHAR_GetPosition(cycle->obj, &position);
        if (IsInsideSteeringExclusion(&position))
            break;
        S1_COPY_VECTOR3(shape.center, position);
        shape.yaw = cycle->desiredPathYaw;
        if (cycle->steeringHalfDepth > 0.0f) {
            shape.radius = 0.0f;
            rotation.center = &shape.center;
            rotation.yaw = shape.yaw;
            rotation.half_width = cycle->steeringHalfWidth;
            rotation.half_depth = cycle->steeringHalfDepth;
            rotation.yaw_offset = GetMoveObjectCollisionOffset(cycle);
            rotation.out_corners = shape.quad_corners;
            ApplyRotationMatrix(&rotation);
        } else {
            shape.radius = cycle->steeringHalfWidth;
        }
        SelectSteeringCollisionGrid(cycle);
        blocked = VehicleShapeIsBlocked(&shape);
    } while (0);
    return blocked;
}

static bool SteeringShapeHitsMap(const SteeringShapeXZ *shape, const uint8_t *mask) {
    CollisionQuery query;
    bool result = false;
    if (shape->radius > 0.0f) {
        query.mode = CQ_Circle;
        query.shape.circle.center.x = shape->center.x;
        query.shape.circle.center.y = shape->center.z;
        query.shape.circle.radius = shape->radius;
    } else {
        query.mode = CQ_Parallelogram;
        query.shape.parallelogram.origin.x = shape->quad_corners[0].x;
        query.shape.parallelogram.origin.y = shape->quad_corners[0].z;
        query.shape.parallelogram.edgeA.x = shape->quad_corners[3].x - shape->quad_corners[0].x;
        query.shape.parallelogram.edgeA.y = shape->quad_corners[3].z - shape->quad_corners[0].z;
        query.shape.parallelogram.edgeB.x = shape->quad_corners[1].x - shape->quad_corners[0].x;
        query.shape.parallelogram.edgeB.y = shape->quad_corners[1].z - shape->quad_corners[0].z;
    }
    if (COLS_QueryMapShape(&query, mask))
        result = true;
    return result;
}

static bool IsInsideSteeringExclusion(const Vector3 *point) {
    Vector3 corners[4];
    bool inside = false;
    const float *table = (const float *)g_currentSteeringRectangles;
    if (table) {
        while (true) {
            corners[0].x = *table++;
            corners[0].y = 0.0f;
            corners[0].z = *table++;
            corners[1].x = *table++;
            corners[1].y = 0.0f;
            corners[1].z = *table++;
            if (SHEN_FABS(corners[0].x) < 1.1920929e-07f && SHEN_FABS(corners[0].z) < 1.1920929e-07f && SHEN_FABS(corners[1].x) < 1.1920929e-07f &&
                SHEN_FABS(corners[1].z) < 1.1920929e-07f)
                break;
            corners[2].x = *table++;
            corners[2].y = 0.0f;
            corners[2].z = *table++;
            corners[3].x = *table++;
            corners[3].y = 0.0f;
            corners[3].z = *table++;
            inside |= IsPointInsideQuadrilateral(point, corners);
        }
    }
    return inside;
}

static bool IsDobuitaNoRootClamp(const MobjCycle *cycle) {
    static const uint32_t areas[] = {SHEN_NAME4('D', 'C', 'B', 'N'), 0};
    const uint32_t *area;
    bool result = false;
    const int32_t opcode = (int16_t)cycle->currentOpcode;
    if (opcode == 2 || opcode == 7 || opcode == 12 || opcode == 18 || opcode == 19 || opcode == 34) {
        for (area = areas; *area; ++area) {
            if (*area == g_areaIdCopy) {
                result = true;
                break;
            }
        }
    }
    return result;
}

bool ResolveCircleOverlapXZ(Vector3 *push, const SteeringShapeXZ *lhs, const SteeringShapeXZ *rhs) {
    Vector3 direction;
    bool overlapped = false;
    const float depth = Vector3_CalculateUnitVectorBetweenPoints(&direction, &lhs->center, lhs->yaw, &rhs->center, rhs->radius, rhs->yaw) + lhs->radius;
    if (depth > 0.0f) {
        overlapped = true;
        push->x = direction.x * depth;
        push->z = direction.z * depth;
    }
    return overlapped;
}

bool CalculatePointVectorRelativeToTwoPoints(Vector3 *push, const SteeringShapeXZ *circle, const SteeringShapeXZ *quad) {
    Vector3 normal;
    Vector3 delta;
    int16_t angle;
    float depth;
    bool result = false;
    int8_t firstOutside = 0;
    int8_t outsideCount = 0;
    int8_t edge;
    int32_t edgeMask;
    for (edge = 0; edge < 4; ++edge) {
        if (!IsPointInsideQuadEdgeXZ(&circle->center, quad->quad_corners, edge)) {
            if (!outsideCount || edge - 1 == firstOutside)
                firstOutside = edge;
            ++outsideCount;
        }
    }
    edgeMask = 3;
    if (outsideCount == 1) {
        angle = quad->yaw + (((firstOutside + 1) & edgeMask) << 14);
        normal.x = -SinFixed(angle);
        normal.y = 0.0f;
        normal.z = -CosFixed(angle);
        delta.x = circle->center.x - quad->quad_corners[firstOutside].x;
        delta.y = 0.0f;
        delta.z = circle->center.z - quad->quad_corners[firstOutside].z;
        depth = circle->radius - ProjectionDotXZ(&normal, &delta);
        if (depth > 0.0f) {
            push->x = normal.x * depth;
            push->z = normal.z * depth;
            result = true;
        }
    } else if (outsideCount == 2) {
        depth = Vector3_CalculateUnitVectorBetweenPoints(&normal, &quad->quad_corners[firstOutside], quad->yaw, &circle->center, circle->radius, circle->yaw);
        if (depth > 0.0f) {
            push->x = -(normal.x * depth);
            push->z = -(normal.z * depth);
            result = true;
        }
    } else {
        depth = CornerEdgeDepthXZ(&normal, &circle->center, circle->yaw, quad->quad_corners, quad->yaw,
                                  ((((uint32_t)(circle->yaw - quad->yaw) >> 14) & edgeMask) + 2) & edgeMask);
        if (depth > 0.0f) {
            depth += circle->radius;
            push->x = normal.x * depth;
            push->z = normal.z * depth;
            result = true;
        }
    }
    return result;
}

bool ResolveQuadCircleOverlapXZ(Vector3 *push, const SteeringShapeXZ *lhs, const SteeringShapeXZ *rhs) {
    const bool overlapped = CalculatePointVectorRelativeToTwoPoints(push, rhs, lhs);
    push->x = -push->x;
    push->z = -push->z;
    return overlapped;
}

bool CalculateNormalVectorForQuadrilateral(Vector3 *push, const SteeringShapeXZ *lhs, const SteeringShapeXZ *rhs) {
    Vector3 edgeNormal;
    Vector3 normal;
    bool found = false;
    float depth = 1000.0f;
    int8_t corner;
    uint32_t quarter = ((uint32_t)(lhs->yaw - rhs->yaw) >> 14) & 3;
    for (corner = 0; corner < 4; ++corner) {
        if (IsPointInsideQuadrilateral(&lhs->quad_corners[corner], rhs->quad_corners)) {
            const float distance = CornerEdgeDepthXZ(&edgeNormal, &lhs->quad_corners[corner], lhs->yaw, rhs->quad_corners, rhs->yaw, (quarter + 2 + corner) & 3);
            if (depth * depth > distance * distance) {
                depth = distance;
                normal.x = edgeNormal.x;
                normal.z = edgeNormal.z;
            }
            found = true;
        }
    }
    quarter = ((uint32_t)(rhs->yaw - lhs->yaw) >> 14) & 3;
    for (corner = 0; corner < 4; ++corner) {
        if (IsPointInsideQuadrilateral(&rhs->quad_corners[corner], lhs->quad_corners)) {
            const float distance = CornerEdgeDepthXZ(&edgeNormal, &rhs->quad_corners[corner], rhs->yaw, lhs->quad_corners, lhs->yaw, (quarter + 2 + corner) & 3);
            if (depth * depth > distance * distance) {
                depth = distance;
                normal.x = -edgeNormal.x;
                normal.z = -edgeNormal.z;
            }
            found = true;
        }
    }
    if (found) {
        push->x = normal.x * depth;
        push->z = normal.z * depth;
    }
    return found;
}

bool IsPointInsideQuadrilateral(const Vector3 *point, const Vector3 *quad) {
    bool inside = false;
    int8_t edge;
    for (edge = 0; edge < 4; ++edge)
        if (!IsPointInsideQuadEdgeXZ(point, quad, edge))
            break;
    if (edge == 4)
        inside = true;
    return inside;
}

bool IsPointInsideQuadEdgeXZ(const Vector3 *point, const Vector3 *quad, int8_t edge) {
    Vector3 edgeDirection;
    Vector3 offset;
    const Vector3 *start;
    const Vector3 *end;
    int8_t next;
#if MATCHING
    *(&next) = (edge + 1) & 3;
    *(&end) = &quad[next];
    start = &quad[edge];
#else
    next = (edge + 1) & 3;
    start = &quad[edge];
    end = &quad[next];
#endif
    edgeDirection.x = end->x - start->x;
    edgeDirection.y = 0.0f;
    edgeDirection.z = end->z - start->z;
    offset.x = point->x - start->x;
    offset.y = 0.0f;
    offset.z = point->z - start->z;
    {
        bool inside = true;
        if (0.0f > ProjectionCrossXZ(&edgeDirection, &offset))
            inside = false;
        return inside;
    }
}

float Vector3_CalculateUnitVectorBetweenPoints(Vector3 *result, const Vector3 *start, int16_t yaw, const Vector3 *end, float radius, int16_t endYaw) {
    Vector3 delta;
    float length;
    delta.x = start->x - end->x;
    delta.y = 0.0f;
    delta.z = start->z - end->z;
    if (delta.x > 1.1920929e-07f || -1.1920929e-07f > delta.x || delta.z > 1.1920929e-07f || -1.1920929e-07f > delta.z)
        length = VECTOR3_NORMALIZE(&delta);
    else {
        length = 0.0f;
        delta.x = -(-CalculateFixedSine(yaw));
        delta.y = 0.0f;
        delta.z = -(-CalculateFixedCosine(yaw));
    }
    result->x = delta.x;
    result->z = delta.z;
    return radius - length;
}

float CornerEdgeDepthXZ(Vector3 *normal, const Vector3 *point, int16_t pointYaw, const Vector3 *quad, int16_t quadYaw, int8_t edge) {
    Vector3 delta;
    Vector3 direction;
    int16_t angle;
    float distance;
    delta.x = point->x - quad[edge].x;
    delta.y = 0.0f;
    delta.z = point->z - quad[edge].z;
    angle = quadYaw + (((edge + 1) & 3) << 14);
    direction.x = SinFixed(angle);
    direction.y = 0.0f;
    direction.z = CosFixed(angle);
    distance = ProjectionDotXZ(&direction, &delta);
    normal->x = -direction.x;
    normal->z = -direction.z;
    return distance;
}

bool WantsTurnTowardEntityXZ(MobjCycle *cycle) {
    OrientedSteeringQuadParams rotation;
    Vector3 box[4];
    Vector3 center;
    Vector3 waypoint;
    Vector3 delta;
    bool result = false;
    Character *ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    GetWaypointPosition(cycle, &waypoint);
    while (CHAR_GetLayer(ryo) == ((int8_t)(cycle->proximityGroup))) {
        CHAR_GetPosition(ryo, &center);
        delta.x = center.x - cycle->pos.x;
        delta.z = center.z - cycle->pos.z;
        if (!(SHEN_FMA(delta.x, delta.x, delta.z * delta.z) > 2.25f)) {
            if (g_cyclePlayerCollision.halfDepth > 0.0f) {
                rotation.center = &center;
                rotation.yaw = charaGetWorldYaw(ryo);
                rotation.half_width = g_cyclePlayerCollision.radius;
                rotation.half_depth = g_cyclePlayerCollision.halfDepth;
                rotation.yaw_offset = g_cyclePlayerCollision.yawOffset;
                rotation.out_corners = box;
                ApplyRotationMatrix(&rotation);
                result = SegmentCrossesQuadXZ(&cycle->pos, &waypoint, box);
            } else
                result = npcClassifySegmentVsCircleXZ(&cycle->pos, &waypoint, &center, g_cyclePlayerCollision.radius) != 0;
        }
        break;
    }
    return result;
}

bool IntersectSegmentsXZ(Vector3 *out, const Vector3 *start, const Vector3 *end, const Vector3 *edgeStart, const Vector3 *edgeEnd) {
    float segmentParam;
    float edgeParam;
    float denominator;
    bool result;
    segmentParam = (start->x - edgeStart->x) * (edgeEnd->z - edgeStart->z) - (edgeEnd->x - edgeStart->x) * (start->z - edgeStart->z);
    edgeParam = (end->x - start->x) * (edgeStart->z - start->z) - (edgeStart->x - start->x) * (end->z - start->z);
    denominator = (end->z - start->z) * (edgeEnd->x - edgeStart->x) - (end->x - start->x) * (edgeEnd->z - edgeStart->z);
    if (1.1920929e-07f > SHEN_FABS(denominator)) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        result = false;
    } else {
        segmentParam /= denominator;
        edgeParam /= denominator;
        out->x = (end->x - start->x) * segmentParam + start->x;
        out->y = 0.0f;
        out->z = (end->z - start->z) * segmentParam + start->z;
        if (0.0f > segmentParam || segmentParam > 1.0f || 0.0f > edgeParam || edgeParam > 1.0f)
            result = false;
        else
            result = true;
    }
    return result;
}

bool IsFixedSteeringActor(const MobjCycle *cycle) {
    bool result = true;
    if (!cycle->moveObjRuntime) {
        const uint32_t type = cycle->moveConfig->cycleClassCode;
        if (type != 4 && type != 7 && type != 5 && type != 6)
            result = false;
    }
    return result;
}

float SteeringTurnDistance(float travel, int32_t angle) {
    travel = travel / 2.0f;
    angle = (int16_t)(0x8000 - angle) / 2;
    return travel / CalculateFixedCosine(angle);
}

bool IsTurnInPlaceSteeringActor(const MobjCycle *cycle) {
    const uint32_t type = cycle->moveConfig->cycleClassCode;
    bool result = false;
    if (type == 2 || type == 3)
        result = true;
    return result;
}
void cyclFreeTalkConvSetMoveAndFacingConstraint(MobjCycle *cycle, CycleAnimationId animation) {
    if (cycle->obj)
        freeTalkConv_SetMoveAndFacingConstraint(cycle->obj, &cycle->pos, cycle->desiredPathYaw, animation, 0, 1.0f, 0, 0);
}
#if defined(SHENMUE_S1_SHC)
void cyclSubmitMoveRequest(MobjCycle *cycle, uint32_t animation) {
#else
void cyclSubmitMoveRequest(MobjCycle *cycle) {
#endif
    Vector3 target;
    Vector3 delta;
    if (cycle->obj) {
        delta.x = cycle->currentWaypointPos.x - cycle->pos.x;
        delta.y = 0.0f;
        delta.z = cycle->currentWaypointPos.z - cycle->pos.z;
        if (0.039999992f > SHEN_FMA(delta.x, delta.x, delta.z * delta.z)) {
            target.x = cycle->currentWaypointPos.x;
            target.y = cycle->pos.y;
            target.z = cycle->currentWaypointPos.z;
        } else {
            target.x = cycle->pos.x - CalculateFixedSine(cycle->desiredPathYaw) * 0.19999999f;
            target.y = cycle->pos.y;
            target.z = cycle->pos.z - CalculateFixedCosine(cycle->desiredPathYaw) * 0.19999999f;
        }
        charaSubmitAnimationMoveRequest(cycle->obj, &target, cycle->desiredPathYaw, cycle->activeAnimId, 1.1999999f);
    }
}
void cycleRequestAnim(MobjCycle *cycle, CycleAnimationId animation) {
    if (cycle->obj)
        charaSubmitMoveRequest(cycle->obj, &cycle->pos, cycle->desiredPathYaw, animation, nullptr, 1.2f, 6);
}

bool SegmentCrossesQuadXZ(const Vector3 *start, const Vector3 *end, const Vector3 *quad) {
    Vector3 intersection;
    bool hit = false;
    int8_t edge;
    int8_t next;
    for (edge = 0; edge < 4; ++edge) {
        next = (edge + 1) & 3;
        if (IntersectSegmentsXZ(&intersection, start, end, &quad[edge], &quad[next])) {
            hit = true;
            break;
        }
    }
    return hit;
}
float getFloatValueFromLUT_Wrapper(const MotionInformationWork *motion, uint16_t animation) {
    if (motion) {
        const float frames = ((float)(((int32_t)(MOTN_GetFrameCountFromAnimId(animation) - motnGetRootMotionEndMarker(animation)))));
        if (frames >= 1.0f) {
            Vector3 end;
            MOTN_ReadRootPositionAtFrame3D(animation, motion->basePoseTemplateIndex, frames, &end);
            if (SHEN_FABS(end.z) >= 1.1920929e-07f)
                return -(end.z / frames);
        }
    }
    return 0.041666664f;
}
#endif
