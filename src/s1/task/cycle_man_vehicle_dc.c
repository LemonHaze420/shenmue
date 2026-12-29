#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/spline_dc.h"

NaturalCubicSpline5Cache g_naturalCubicSpline5Cache = SHEN_ZERO;
Vector3 g_cyclicSplineControlPoints[5] = {0};

void InitializeCyclicSplineReader(CyclicSplineReader *reader, const CyclicSplineRoute *route, int32_t mode) {
    reader->mode = mode;
    reader->pointIndex = 1;
    reader->carryDistance = 0.0f;
    reader->route = route;
    reader->position.x = route->points[1].x;
    reader->position.y = route->points[1].y;
    reader->position.z = route->points[1].z;
}

void AdvanceCyclicSplineReader(CyclicSplineReader *reader, float distance) {
    int32_t index;
    int32_t advanced;
    int32_t pointIndex = reader->pointIndex;
    const int32_t count = reader->route->count;
    const Vector3 *point = reader->route->points + pointIndex;
    for (index = 0; index < 5; ++index) {
        if (pointIndex >= count) {
            point = reader->route->points + (pointIndex - count);
            pointIndex = 0;
        }
        g_cyclicSplineControlPoints[index].x = point->x;
        g_cyclicSplineControlPoints[index].y = point->y;
        g_cyclicSplineControlPoints[index].z = point->z;
        ++point;
        ++pointIndex;
    }
    SetNaturalCubicSpline5Points(g_cyclicSplineControlPoints);
    advanced = EvaluateNaturalCubicSpline5(distance, &reader->position, &reader->tangent, &reader->carryDistance);
    reader->pointIndex = ((int32_t)(((uint32_t)(reader->pointIndex)) + ((uint32_t)(advanced))));
    if (reader->pointIndex >= count)
        reader->pointIndex = ((int32_t)(((uint32_t)(reader->pointIndex)) - ((uint32_t)(count))));
}

void GetCyclicSplinePosition(const CyclicSplineReader *reader, Vector3 *position) {
    position->x = reader->position.x;
    position->y = reader->position.y;
    position->z = reader->position.z;
}

void GetCyclicSplineTangent(const CyclicSplineReader *reader, Vector3 *tangent) {
    tangent->x = reader->tangent.x;
    tangent->y = reader->tangent.y;
    tangent->z = reader->tangent.z;
}

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/cycle_man_dc.h"
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#include "s1/initialization_dc.h"
#endif
#include "s1/task/sond_dc.h"
#include "s1/task/fork_dc.h"
#if defined(SHENMUE_S1_SHC)
#include "s1/task/came_dc.h"
#endif
#include "s1/spline_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>
#include "s1/collision_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/map_frustum_dc.h"
#include "s1/map_prelight_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/shadow_volume_dc.h"
#include "platform/dc/matrix_dc.h"
#include <mathf.h>
typedef struct CycleVehicleSoundSet {
    uint32_t commands[5];
    int32_t banks[8];
    int32_t reserved;
} CycleVehicleSoundSet;
static constexpr CycleVehicleSoundSet cycleVehicleSoundSetD000 = {{2229673, 2295209, 2360745, 2426281, 2491817}, {0, 1, 2, 4, -1, -1, 5, -1}, 0};
static constexpr CycleVehicleSoundSet cycleVehicleSoundSetJD00 = {
    {0xffffffffU, 0xffffffffU, 0xffffffffU, 0xffffffffU, 0xffffffffU}, {-1, 1, -1, -1, -1, -1, 2, -1}, 0};
static constexpr CycleVehicleSoundSet cycleVehicleSoundSetJU00 = {
    {0xffffffffU, 0xffffffffU, 0xffffffffU, 0xffffffffU, 0xffffffffU}, {-1, -1, -1, -1, -1, -1, 0, -1}, 0};
static constexpr CycleVehicleSoundSet cycleVehicleSoundSetMFSY = {{5768617, 5834153, 5899689, 5965225, 6030761}, {-1, 5, 2, 4, 0, 1, -1, 6}, 0};
static constexpr BikeAnimTokenSet kS1BikeAnims0 = {{-31965, -31966, -32477, -31972, -31974, -31973}};
static constexpr BikeAnimTokenSet kS1BikeAnims1 = {{0, 0, -32152, -31956, -31954, -31955}};
static constexpr BikeAnimTokenSet kS1BikeAnims2 = {{-31978, -31980, -32639, -31981, -31982, -31979}};
static constexpr BikeAnimTokenSet kS1BikeAnims3 = {{-31967, -31969, -32522, -31970, -31971, -31968}};
static constexpr BikeAnimTokenSet kS1BikeAnims4 = {{0, 0, -32421, -31963, -31961, -31962}};
static constexpr BikeAnimTokenSet kS1BikeAnims5 = {{-32764, -31984, -32766, -31959, -31957, -31958}};
static constexpr BikeAnimTokenSet kS1BikeAnims6 = {{89, 89, -32550, -31977, -31975, -31976}};
static constexpr BikeMoveObjectToken kS1BikeTokenYKHI = {{-0.0053499998f, 0.0f, -0.28985f}, 1820, 1820, {-0.30675998f, 1.12057f, -0.39453f},
    {0.30133998f, 1.14305f, -0.41713f}, {0.0f, 1.1489999f, -0.78f}, -0.53565997f, -0.029920012f, -16384, 1820, &kS1BikeAnims2, 0.9f, 0.32f, 0};
static constexpr BikeMoveObjectToken kS1BikeTokenSOBA = {{0.026269998f, 0.0f, -0.32222998f}, 2184, 1820, {-0.29116f, 1.18063f, -0.50631f},
    {0.29116f, 1.18063f, -0.50631f}, {0.0f, 0.77927f, -0.78099996f}, 0.53771996f, -0.32222998f, 16384, -364, &kS1BikeAnims3, 0.9f, 0.32f, 0};
static constexpr BikeMoveObjectToken kS1BikeTokenHAL = {{0.0f, 0.0f, -0.20378f}, 3276, 2730, {-0.39428f, 1.0802499f, -0.26612997f},
    {0.32445f, 1.06114f, -0.28563f}, {0.0f, 0.923f, -0.543f}, -0.64162f, 0.21901f, 0, 0, &kS1BikeAnims0, 1.0999999f, 0.45999998f, 1};
static constexpr BikeMoveObjectToken kS1BikeTokenHALAlt = {{0.0f, 0.0f, -0.20378f}, 3276, 2730, {-0.36428f, 1.0502499f, -0.27613f},
    {0.36444998f, 1.05114f, -0.27563f}, {0.0f, 0.923f, -0.625f}, -0.64162f, 0.21901f, 0, 0, &kS1BikeAnims1, 1.0999999f, 0.45999998f, 1};
static constexpr BikeMoveObjectToken kS1BikeTokenHAL0Alt = {{0.0f, 0.0f, -0.39999998f}, 1274, 6917, {-0.39163f, 0.97686f, -0.37708998f},
    {0.41037f, 0.96686f, -0.36909f}, {0.0f, 0.905f, -0.742f}, -1.0999999f, -0.19999999f, -16384, 0, &kS1BikeAnims5, 1.1999999f, 0.48999998f, 2};
static constexpr BikeMoveObjectToken kS1BikeTokenHAL0 = {{0.0f, 0.0f, -0.39999998f}, 1274, 6917, {-0.39141f, 0.97686f, -0.3705f}, {0.41059f, 0.96816f, -0.3705f},
    {0.0f, 0.905f, -0.742f}, -1.0999999f, -0.19999999f, -16384, 0, &kS1BikeAnims6, 1.1999999f, 0.48999998f, 2};
static constexpr BikeMoveObjectToken kS1BikeTokenK013 = {{0.0f, 0.0f, -0.21842f}, 1820, 1820, {-0.271f, 0.94899994f, -0.38399997f}, {0.265f, 0.942f, -0.369f},
    {0.0f, 0.92486995f, -0.34952f}, -1.0f, 0.0f, 0, 0, &kS1BikeAnims4, 0.96f, 0.32f, 3};
struct BikeAnimationCurve {
    uint16_t startFrame;
    int16_t startValue;
    uint16_t endFrame;
    int16_t endValue;
};
static constexpr BikeAnimationCurve kS1BikeAnimationCurves[18] = {{96, 0, 106, 1784}, {41, 1784, 61, 0}, {16, 0, 25, 1784}, {9, 1784, 13, 0},
    {139, 0, 143, -910}, {28, -910, 32, 0}, {138, 0, 143, 16384}, {28, 16384, 33, 0}, {51, 0, 86, -364}, {30, -364, 70, 0}, {0, 182, 30, -364},
    {1, -364, 30, 0}, {141, 0, 151, -910}, {39, -910, 50, 0}, {141, 0, 151, 16384}, {37, 16384, 41, 0}, {87, 5461, 133, 0}, {113, 0, 180, 5461}};
CycleMoveObjectRuntime *g_tmp_MOBJ = nullptr;
CycleMoveObjectRuntime *g_cycleDynamicFreeList = nullptr;
CycleMoveObjectRuntime *g_visibleMoveObjects = nullptr;
CycleMoveObjectRuntime *g_parkedMoveObjects = nullptr;

static float VehicleTargetDirection(Vector3 *direction, const Vector3 *target, const Vector3 *position);
int32_t GetBikeSoundCommand(uint32_t index);
uint32_t GetCycleVehicleSound(uint32_t index);
int32_t GetBikeSoundsForArea(MobjCycle *cycle);
void PerformBikeSoundUpdate(MobjCycle *cycle, float observedSpeed);
void FinishTargetApproachAndStopSounds(MobjCycle *cycle);
#if defined(SHENMUE_S1_SHC)
uint32_t TickVehicleTargetApproach(MobjCycle *cycle, const Vector3 *player, int32_t live);
#else
uint32_t TickVehicleTargetApproach(MobjCycle *cycle, int32_t live);
#endif
uint32_t BeginVehicleTargetApproach(MobjCycle *cycle, const CyclePositionAndYaw *target, const Vector3 *player, int32_t live);
static void UnlinkParkedMoveObject(CycleMoveObjectRuntime *object);
static CycleMoveObjectRuntime *FindVehicleRuntime(uint32_t owner, uint32_t vehicle);
static uint32_t GetForkliftLoadToken(MobjCycle *cycle);
static void BIKE_Init(MobjCycle *cycle, CycleMoveObjectRuntime *runtime);
static bool TickActiveVehicleRuntime(MobjCycle *cycle, const Vector3 *player, int32_t live);
static void DoBikeAngles(MobjCycle *cycle, CycleMoveObjectRuntime *runtime, float speed);
static void ResolveVisibleBikeModels(CycleMoveObjectRuntime *object);
static float GetBikeGroundOffset(const CycleMoveObjectRuntime *object);
static void AppendParkedVehicleSteeringVolume(const CycleMoveObjectRuntime *object);
void PublishVisibleMoveObject(MobjCycle *cycle);
void SetBikeWheelSpinForRider(MobjCycle *cycle, CycleMoveObjectRuntime *runtime);
void PublishVisibleParkedMoveObjects();
void AppendParkedVehicleSteeringVolumes();
static float SnapshotVehicleMotion(MobjCycle *cycle, bool shown);
static void UpdateVehicleWheels(MobjCycle *cycle);
#if !defined(SHENMUE_S1_SHC)
static void AdvanceClass6DoorCounter(MobjCycle *cycle, int32_t step, int32_t *counter, uint32_t flag);
static float Class6DoorBlend(int32_t counter);
#endif
static void SetClass6DoorNode(Mt5Object *model, int32_t kind, int32_t yaw);
static void UpdateClass6Doors(MobjCycle *cycle);
void UpdateVehicleWheelNodes(MobjEntry *entry);
void UpdateClass6DoorNodes();
static const BikeMoveObjectToken *GetBikeMoveObjectToken(MobjCycle *cycle, CycleMoveObjectRuntime *runtime);
static void ClearBikeMotionConstraintOwner(MobjCycle *cycle);
static void InitializeVehicleWaitAnimation(MobjCycle *cycle);
static void ReleaseVehicleRuntime(MobjCycle *cycle);
static void UpdatePathSegmentCache(CycleMoveObjectRuntime *runtime, const Vector2 *from, const Vector2 *to);
static const BikeSpeedProfile *GetBikeSpeedProfile(MobjCycle *cycle);
static void InitializeBikeMoveObjectPathContext(MobjCycle *cycle);
uint32_t InitVehiclePath2D_MobjCycle_int32_t(MobjCycle *cycle, const uint32_t *command, int32_t kind);
static bool ResolveBikeConstraintNodes(MotionInformationWork *motion, int32_t node, MotionNodeRuntime **source, MotionNodeRuntime **active);
static void WriteBikeConstraintTarget(MotionInformationWork *motion, int32_t node, const Vector3 *target);
static void WriteBikeConstraintRotation(MotionInformationWork *motion, int32_t node, const Vector3i *rotation);
static void BikeMotionConstraintCallback(MotionInformationWork *motion, void *parameter);
static void SetBikeMotionConstraintOwner(MobjCycle *cycle);
static int32_t EvaluateBikeAnimCurve(MobjCycle *cycle, const BikeAnimationCurve *curve);
static void RotateForBike(MobjCycle *cycle, CycleMoveObjectRuntime *runtime, const int32_t *angles);
static void UpdateBikeAnimCurveOutputs(MobjCycle *cycle, CycleMoveObjectRuntime *runtime, bool composeEuler);
typedef struct BikeSideVolume {
    const Vector3 *pos;
    const Vector3 *offset;
    int16_t yaw;
    float halfX;
    float halfZ;
    float shift;
} BikeSideVolume;
static bool CharacterInBikeSideVolume(MobjCycle *cycle, Character *character, const BikeSideVolume *volume);
static bool BikeMountSideOccupied(MobjCycle *cycle, CycleMoveObjectRuntime *runtime);
static bool BikeReleaseSideOccupied(MobjCycle *cycle, CycleMoveObjectRuntime *runtime);
static bool BikeSideOccupied(MobjCycle *cycle, const BikeSideVolume *volume);
static int32_t FinishBikeRelease(MobjCycle *cycle, int32_t active);
bool CheckClearanceAgainstRyoAndCycles(MobjCycle *cycle, bool runStart);
static void UpdateBikeClearanceBlockTimer(MobjCycle *cycle, CycleMoveObjectRuntime *runtime, const Vector3 *player, float speed, int16_t maximum);
static void BIKE_UpdateCurveLean(MobjCycle *cycle, CycleMoveObjectRuntime *runtime);
#if defined(SHENMUE_S1_SHC)
typedef int32_t BikeTurnLimit;
float SteeringTurnDistance(float travel, int32_t angle);
#else
typedef int16_t BikeTurnLimit;
#endif
float SteeringDotXZ(const Vector3 *a, const Vector3 *b);
static BikeWaypointAdvanceResult UpdateRotationBikeWaypointTarget(
    MobjCycle *cycle, Vector3 *outDirection, Vector3 *outWaypoint, float minWaypointDistSq,
    BikeTurnLimit turnAngleLimit, int32_t clampToPathEnd, bool doForwardConeCheck);
static void cmRecalcAngleForPos(MobjCycle *cycle, const Vector3 *direction);
static bool BIKEStuff(MobjCycle *cycle, Vector3 *direction, const Vector3 *waypoint, Vector3 *moved, int32_t yawLimit, bool avoidCollision);
static void FindForwardSteeringObstacleInList(
    MobjCycle *cycle, uint32_t objectId, float minAhead, float halfDepth, float maxAhead, MobjEntry *list, float *nearest, float *nearestRadius);
static bool CheckForwardSteeringClearance(MobjCycle *cycle, const Vector3 *player, float reach, float *nearest);
static void FindSteeringOverlapInList(MobjCycle *cycle, float halfWidth, MobjEntry *list, float *nearest, MobjCycle **overlap, int32_t *sameWay, bool probe);
static bool CheckSteeringOverlap(MobjCycle *cycle, float *nearest, bool probe);
static void StepBikePathIndexBackward(MobjCycle *cycle);
static void StepBikePathIndexForward(MobjCycle *cycle);
static bool CheckRyoFacingCycleBlockingBox(MobjCycle *cycle, const Vector3 *player);
static void UpdateBikeReverseAvoidance(MobjCycle *cycle, float observedSpeed, bool doForwardConeCheck, const Vector3 *player);
static void AdjustDrivePathForClearance(MobjCycle *cycle);
static bool TickBikeRuntime(MobjEntry *entry, const Vector3 *player, int32_t live);
static bool TickForkliftRuntime(MobjEntry *entry, const Vector3 *player, int32_t live);
static void SyncVehiclePathEndState(MobjCycle *cycle, CycleMoveObjectRuntime *runtime, int32_t live);
static bool TickDriveRuntime(MobjCycle *cycle, const Vector3 *player, int32_t live);
uint32_t TickBikeMoveObjectRuntime(MobjEntry *entry, const Vector3 *unused1, int32_t active);
uint32_t TickForkliftMoveObject(MobjEntry *entry, const Vector3 *unused1, int32_t active);
uint32_t TickCycleVehiclePath(MobjCycle *cycle, const Vector3 *unused1, int32_t active);
bool MOBJ_SetupTaskPointer();
void MOBJ_FreeDynamicWork();
CycleMoveObjectRuntime *AllocateDynamicObject();
void ParkDynamicObject(CycleMoveObjectRuntime *object);

static float VehicleTargetDirection(Vector3 *direction, const Vector3 *target, const Vector3 *position) {
    float length;
    constexpr float epsilon = 1.1920929e-07f;
    (*direction).x = target->x - position->x;
    (*direction).y = target->y - position->y;
    (*direction).z = target->z - position->z;
    if (!(direction->x > epsilon || direction->x < -epsilon || direction->z > epsilon || direction->z < -epsilon)) {
        memset(&(*direction), 0, sizeof((*direction)));
        return 0.0f;
    }
    length = SHEN_SQRT(SHEN_FMA(direction->z, direction->z, SHEN_FMA(direction->x, direction->x, direction->y * direction->y)));
    direction->x /= length;
    direction->y /= length;
    direction->z /= length;
    return length;
}

static BikeWaypointAdvanceResult UpdateRotationBikeWaypointTarget(
    MobjCycle *cycle, Vector3 *outDirection, Vector3 *outWaypoint, float minWaypointDistSq,
    BikeTurnLimit turnAngleLimit, int32_t clampToPathEnd, bool doForwardConeCheck) {
    int16_t pathPointIndex;
    int16_t startIndex;
    float speed;
    float speedSq;
    float speedDistSq;
    float turnRadiusSq;
    float distSq;
    float dot;
    int32_t advance;
    BikeWaypointAdvanceResult status;
    const Vector2 *point;
    Vector3 *pos;
    Vector3 forward;
    Vector3 delta;
    pos = &cycle->pos;
    speed = cycle->baseMoveSpeed;
    speedSq = speed * speed;
    pathPointIndex = cycle->pathPointIndex;
    startIndex = pathPointIndex;
    speedDistSq = speedSq * 100.0f;
    if (doForwardConeCheck) {
#if defined(SHENMUE_S1_SHC)
        turnRadiusSq = SteeringTurnDistance(speed, turnAngleLimit);
        turnRadiusSq *= turnRadiusSq;
#else
        const float radius = (speed / 2.0f) / CalculateFixedCosine(((int16_t)(0x8000 - turnAngleLimit)) / 2);
        turnRadiusSq = radius * radius;
#endif
        forward.x = -CalculateFixedSine(cycle->desiredPathYaw);
        forward.y = 0.0f;
        forward.z = -CalculateFixedCosine(cycle->desiredPathYaw);
        delta.y = 0.0f;
    }
    for (;;) {
        float sx;
        float sz;
        point = &((const Vector2 *)(cycle->pathPoints))[(uint16_t)pathPointIndex];
        delta.x = point->x - pos->x;
        delta.z = point->y - pos->z;
        sx = delta.x * delta.x;
        sz = delta.z * delta.z;
        distSq = sx + sz;
        if (doForwardConeCheck) {
            if (!(1.1920929e-07f > SHEN_FABS(delta.x)) || !(1.1920929e-07f > SHEN_FABS(delta.z))) {
                njUnitVector(&delta);
                dot = SteeringDotXZ(&forward, &delta);
            } else {
                dot = 1.0f;
            }
            if (minWaypointDistSq > distSq || speedDistSq > distSq || (!(distSq > turnRadiusSq) && !(dot > 0.0f)))
                advance = 1;
            else
                advance = 0;
        } else if (minWaypointDistSq > distSq || speedDistSq > distSq) {
            advance = 1;
        } else {
            advance = 0;
        }
        if (!advance) {
            status = BikeWaypoint_Continuing;
            break;
        }
        cycle->pathSegmentProgress += 1.0f;
        if (!cycle->reversePathFrames) {
            if ((uint16_t)pathPointIndex + 1 >= ((uint16_t)(cycle->pathPointCount))) {
                cycle->bikeSteeringState = BikeSteering_ReachedEnd;
                if (clampToPathEnd) {
                    if (distSq > speedSq) {
                        pos->x -= outDirection->x * speed;
                        pos->z -= outDirection->z * speed;
                        status = BikeWaypoint_ReachedStart;
                        break;
                    }
                    pos->x = point->x;
                    pos->z = point->y;
                }
                status = BikeWaypoint_ReachedEnd;
                break;
            }
            if (!doForwardConeCheck && cycle->moveObjRuntime && (uint16_t)pathPointIndex + 5 >= ((uint16_t)(cycle->pathPointCount))) {
                pos->x = point->x;
                pos->z = point->y;
            }
            cycle->pathPointIndex = ++pathPointIndex;
        } else {
            if (!(uint16_t)pathPointIndex) {
                status = BikeWaypoint_ReachedStart;
                break;
            }
            cycle->pathPointIndex = --pathPointIndex;
        }
    }
    {
        CycleMoveObjectRuntime *const runtime = cycle->moveObjRuntime;
        if (runtime && runtime->moveObjectKind != 5u) {
            if (status == BikeWaypoint_ReachedEnd) {
                runtime->pathStartX = ((const Vector2 *)(cycle->pathPoints))[(uint16_t)startIndex].x;
                runtime->pathStartZ = ((const Vector2 *)(cycle->pathPoints))[(uint16_t)startIndex].y;
            }
            if ((uint16_t)pathPointIndex != (uint16_t)startIndex && status == BikeWaypoint_Continuing)
                UpdatePathSegmentCache(runtime, &((const Vector2 *)(cycle->pathPoints))[(uint16_t)startIndex], point);
        }
    }
    outWaypoint->x = point->x;
    outWaypoint->y = pos->y;
    outWaypoint->z = point->y;
    outDirection->x = -delta.x;
    outDirection->y = 0.0f;
    outDirection->z = -delta.z;
    if (outDirection->x > 1.1920929e-07f || -1.1920929e-07f > outDirection->x || outDirection->z > 1.1920929e-07f || -1.1920929e-07f > outDirection->z) {
        njUnitVector(outDirection);
    } else {
        outDirection->x = 0.0f;
        outDirection->z = 0.0f;
    }
    return status;
}

static float SnapshotVehicleMotion(MobjCycle *cycle, bool shown) {
    float distance;
    if (shown) {
        float x = cycle->lastMoveObjPos.x - cycle->pos.x;
        float z = cycle->lastMoveObjPos.z - cycle->pos.z;
#if defined(SHENMUE_S1_SHC)
        x *= x;
        z *= z;
        distance = SHEN_SQRT(x + z);
#else
        distance = SHEN_SQRT(x * x + z * z);
#endif
        npcUpdateBaseSpeed_MobjCycle_float(cycle, ((uint16_t)(cycle->pathPointIndex)), distance);
    } else {
        distance = cycle->moveObjSpeedParam;
        cycle->baseMoveSpeed = distance;
    }
    cycle->lastMoveObjPos = cycle->pos;
    cycle->lastMoveObjYaw = cycle->desiredPathYaw;
    return distance;
}

#if defined(SHENMUE_S1_SHC)
#pragma inline(SetClass6DoorNode)
static void SetClass6DoorNode(Mt5Object *model, int32_t kind, int32_t yaw) {
    Mt5Object *node = shenGetNodeByChildIdx(model, kind);
    if (node)
        node->rotation.y = yaw;
}

static int32_t HasRunningProgram(MobjCycle *cycle) {
    MobjEntry *entry;
    int32_t found = 0;
    for (entry = g_RunningPrograms; entry; entry = entry->nextDormantProgram)
        if (entry->ctx == cycle) {
            found = 1;
            break;
        }
    return found;
}

static void UpdateClass6Doors(MobjCycle *cycle) {
    Mt5Object *model;
    float first;
    float second;
    int32_t positiveYaw;
    int32_t negativeYaw;

    if (HasRunningProgram(cycle))
        return;
    if (cycle->obj) {
        void *const *modelSlot = &cycle->obj->model;
        model = (Mt5Object *)*modelSlot;
    } else
        model = nullptr;
    if (cycle->moveConfig->cycleClassCode != 6)
        return;

    if (cycle->motionBlendFrames) {
        if (cycle->motnCycleYawDelta & 1)
            cycle->u7.selectedMotionToken += cycle->motionBlendFrames;
        else
            cycle->u7.selectedMotionToken -= cycle->motionBlendFrames;
    } else if (cycle->motnCycleYawDelta & 1)
        ++cycle->u7.selectedMotionToken;
    else
        --cycle->u7.selectedMotionToken;
    if (cycle->u7.selectedMotionToken > 500)
        cycle->u7.selectedMotionToken = 500;
    else if (cycle->u7.selectedMotionToken < 0)
        cycle->u7.selectedMotionToken = 0;
    first = (1.0f - CalculateFixedCosine((int32_t)(cycle->u7.selectedMotionToken * 65.535995f))) * 0.5f;
    positiveYaw = (int32_t)(first * 696320.0f / 45.0f) & 0xffff;
    negativeYaw = (int32_t)(-(first * 1310720.0f) / 45.0f) & 0xffff;
    if (model) {
        SetClass6DoorNode(model, 153, positiveYaw);
        SetClass6DoorNode(model, 154, negativeYaw);
    }

    if (cycle->motionBlendFrames) {
        if (cycle->motnCycleYawDelta & 2)
            cycle->morsSecondaryProgress += cycle->motionBlendFrames;
        else
            cycle->morsSecondaryProgress -= cycle->motionBlendFrames;
    } else if (cycle->motnCycleYawDelta & 2)
        ++cycle->morsSecondaryProgress;
    else
        --cycle->morsSecondaryProgress;
    if (cycle->morsSecondaryProgress > 500)
        cycle->morsSecondaryProgress = 500;
    else if (cycle->morsSecondaryProgress < 0)
        cycle->morsSecondaryProgress = 0;
    second = (1.0f - CalculateFixedCosine((int32_t)(cycle->morsSecondaryProgress * 65.535995f))) * 0.5f;
    positiveYaw = (int32_t)(second * 655360.0f / 45.0f) & 0xffff;
    negativeYaw = (int32_t)(-(second * 1310720.0f) / 45.0f) & 0xffff;
    if (model) {
        SetClass6DoorNode(model, 155, (uint16_t)-positiveYaw);
        SetClass6DoorNode(model, 156, (uint16_t)-negativeYaw);
        SetClass6DoorNode(model, 157, positiveYaw);
        SetClass6DoorNode(model, 158, negativeYaw);
    }
}
#else
static void SetClass6DoorNode(Mt5Object *model, int32_t kind, int32_t yaw) {
    Mt5Object *node;
    if (model) {
        node = shenGetNodeByChildIdx(model, kind);
        if (node)
            node->rotation.y = yaw & 0xffff;
    }
}

static void UpdateClass6Doors(MobjCycle *cycle) {
    Mt5Object *model;
    MobjEntry *entry;
    int32_t step;
    float first;
    float second;
    int32_t eighty;
    int32_t negative160;
    for (entry = g_RunningPrograms; entry; entry = entry->nextDormantProgram)
        if (entry->ctx == cycle)
            return;
    if (cycle->moveConfig->cycleClassCode != 6)
        return;
    step = cycle->motionBlendFrames ? cycle->motionBlendFrames : 1;
    AdvanceClass6DoorCounter(cycle, step, &cycle->u7.selectedMotionToken, 1);
    AdvanceClass6DoorCounter(cycle, step, &cycle->morsSecondaryProgress, 2);
    model = cycle->obj ? ((Mt5Object *)(cycle->obj->model)) : nullptr;
    first = Class6DoorBlend(cycle->u7.selectedMotionToken);
    SetClass6DoorNode(model, 153, ((int32_t)(first * 696320.0f / 45.0f)));
    SetClass6DoorNode(model, 154, ((int32_t)(-(first * 1310720.0f) / 45.0f)));
    second = Class6DoorBlend(cycle->morsSecondaryProgress);
    eighty = ((int32_t)(second * 655360.0f / 45.0f));
    negative160 = ((int32_t)(-(second * 1310720.0f) / 45.0f));
    SetClass6DoorNode(model, 155, -(eighty & 0xffff));
    SetClass6DoorNode(model, 156, -(negative160 & 0xffff));
    SetClass6DoorNode(model, 157, eighty);
    SetClass6DoorNode(model, 158, negative160);
}
#endif

void UpdateClass6DoorNodes() {
    int32_t index;
    float x;
    float z;
    MobjCycle **const cycles = ((MobjCycle **)(g_pMOBJ));
    for (index = 0; index < g_cycleClass6Count; ++index) {
        UpdateClass6Doors(cycles[index]);
        x = cycles[index]->pos.x - cycles[index]->steeringTarget.x;
        z = cycles[index]->pos.z - cycles[index]->steeringTarget.z;
        if (1.1920929e-07f > SHEN_FABS(x))
            x = 0.0f;
        if (1.1920929e-07f > SHEN_FABS(z))
            z = 0.0f;
        if (1.1920929e-07f > SHEN_FABS(x) && 1.1920929e-07f > SHEN_FABS(z))
            cycles[index]->motnCycleState = 0;
        else
            cycles[index]->motnCycleState = ((int32_t)(ArcTan2Fixed(x, z))) - cycles[index]->desiredPathYaw;
    }
}

static void cmRecalcAngleForPos(MobjCycle *cycle, const Vector3 *direction) {
    float speed;
    if (cycle->reversePathFrames && !(cycle->pathSegmentProgress > 0.0f))
        return;
    speed = cycle->baseMoveSpeed;
#if defined(SHENMUE_S1_SHC)
    cycle->pos.x -= direction->x * speed;
    cycle->pos.z -= direction->z * speed;
#else
    cycle->pos.x -= speed * direction->x;
    cycle->pos.z -= speed * direction->z;
#endif
    if (direction->x > 1.1920929e-07f || direction->x < -1.1920929e-07f || direction->z > 1.1920929e-07f || direction->z < -1.1920929e-07f)
        cycle->desiredPathYaw = ArcTan2Fixed(direction->x, direction->z);
}

static bool BIKEStuff(MobjCycle *cycle, Vector3 *direction, const Vector3 *waypoint, Vector3 *moved, int32_t yawLimit, bool avoidCollision) {
    Vector3 *pos = &cycle->pos;
    int16_t *yaw = &cycle->desiredPathYaw;
    int8_t *state = (int8_t *)&cycle->bikeSteeringState;
    float speed = cycle->baseMoveSpeed;
    bool accepted = true;
    moved[0] = *pos;
    if (!(speed < 0.001f)) {
        int32_t previousYaw = *yaw;
        bool blocked = *state == 1 || *state == 2 || *state == 3;
        int32_t requestedYaw;
        int32_t turn;
        int32_t step;
        int32_t previousTurn;
        int32_t rate;
        direction->x = -waypoint->x + pos->x;
        direction->z = -waypoint->z + pos->z;
        if (direction->x > 1.1920929e-07f || -1.1920929e-07f > direction->x || direction->z > 1.1920929e-07f || -1.1920929e-07f > direction->z)
            *yaw = ArcTan2Fixed(direction->x, direction->z);
        requestedYaw = *yaw;
        if (avoidCollision) {
            if (!cycle->moveObjRuntime || cycle->moveObjRuntime->moveObjectKind == 5u) {
                if (blocked)
                    goto adjusted;
            } else {
                cycle->baseMoveSpeed *= 5.0f;
            }
            accepted = AdjustDesiredYawForSteeringCollision(cycle);
            cycle->baseMoveSpeed = speed;
        adjusted:
            if (requestedYaw != *yaw)
                *state = BikeSteering_SlowForTurn;
        }
        turn = (int16_t)(*yaw - previousYaw);
        if ((turn < 0 ? -turn : turn) > yawLimit)
            *state = BikeSteering_SharpTurn;
        rate = blocked ? 36 : *state == BikeSteering_ProbeActive ? 16 : 91;
        step = (int16_t)(int32_t)((float)rate * (cycle->baseMoveSpeed / GetBikeSpeedProfile(cycle)->steeringReferenceSpeed));
        if (!step)
            step = 1;
        previousTurn = cycle->moveTargetYaw;
        if (previousTurn * turn < 0)
            previousTurn = 0;
        if ((turn < 0 ? -turn : turn) > (step + previousTurn < 0 ? -(step + previousTurn) : step + previousTurn))
            turn = turn > 0 ? previousTurn + step : previousTurn - step;
        cycle->moveTargetYaw = (int16_t)turn;
        *yaw = previousYaw + turn;
        pos->x += -(speed * CalculateFixedSine(*yaw));
        pos->z += -(speed * CalculateFixedCosine(*yaw));
    }
    moved[1] = *pos;
    return accepted;
}

static void FindForwardSteeringObstacleInList(
    MobjCycle *cycle, uint32_t objectId, float minAhead, float halfDepth, float maxAhead, MobjEntry *list, float *nearest, float *nearestRadius) {
    MobjEntry *entry;
    for (entry = list; entry; entry = entry->nextDormantProgram) {
        float radius;
        Vector3 local;
        MobjCycle *const other = entry->ctx;
        if (!other->modelState || SHEN_NAME_VALUE(other->moveConfig->obj_id) == objectId || other->u.trackedMobj == cycle || other->moveObjRuntime ||
            ((int32_t)(other->moveConfig->cycleClassCode)) >= 4 || ApproachSteeringTargetXZ(other, 0.5f))
            continue;
        Matrix4x4_TransformPoint(&other->pos, &local);
        radius = other->steeringHalfDepth > 0.0f ?
            SHEN_SQRT(other->steeringHalfWidth * other->steeringHalfWidth + other->steeringHalfDepth * other->steeringHalfDepth) :
            other->steeringHalfWidth;
        if (radius + halfDepth > SHEN_FABS(local.x) && -minAhead >= local.z && local.z >= -maxAhead && local.z > (*nearest)) {
            (*nearest) = local.z;
            (*nearestRadius) = radius;
        }
    }
}

static bool CheckForwardSteeringClearance(MobjCycle *cycle, const Vector3 *player, float reach, float *nearest) {
    Vector3 ryo;
    float boxDepth;
    float minAhead;
    float nearestRadius;
    float halfDepth;
    uint32_t owner;
    float x;
    float scale;
    bool result;
    float radius;
#if MATCHING
    volatile float boxDepthHome;
#endif
    (*nearest) = -100.0f;
    minAhead = cycle->steeringHalfWidth + GetMoveObjectCollisionOffset(cycle);
    halfDepth = cycle->steeringHalfDepth;
    owner = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
    reach += minAhead;
    Matrix4x4_TransformPoint(player, &ryo);
#if MATCHING
    boxDepthHome = g_cyclePlayerCollision.halfDepth;
    radius = g_cyclePlayerCollision.radius;
    boxDepth = boxDepthHome;
#else
    boxDepth = g_cyclePlayerCollision.halfDepth;
    radius = g_cyclePlayerCollision.radius;
#endif
    if (boxDepth > 0.0f) {
#if MATCHING
        boxDepthHome = boxDepth;
#endif
        nearestRadius = SHEN_SQRT(radius * radius + boxDepth * boxDepth);
    } else
        nearestRadius = radius;
    if (cycle->moveObjRuntime && cycle->moveObjRuntime->moveObjectKind != 5u)
        nearestRadius = nearestRadius * 0.64999998f;
    x = (&ryo)->x < 0.0f ? -(&ryo)->x : (&ryo)->x;
    if (halfDepth + nearestRadius >= x && -minAhead >= (&ryo)->z && (&ryo)->z >= -reach) {
        (*nearest) = (&ryo)->z;
        nearestRadius = g_cyclePlayerCollision.radius;
    }
    FindForwardSteeringObstacleInList(cycle, owner, minAhead, halfDepth, reach, g_SimSetHead, nearest, &nearestRadius);
    FindForwardSteeringObstacleInList(cycle, owner, minAhead, halfDepth, reach, g_RunningPrograms, nearest, &nearestRadius);
    if (!(-reach > (*nearest)) && !((*nearest) > 0.0f)) {
        nearestRadius = minAhead + nearestRadius + 1.5f;
        reach -= minAhead;
        scale = reach + -1.5f;
        if (-nearestRadius > (*nearest)) {
            scale = (-(*nearest) - nearestRadius) / scale;
            if (1.1920929e-07f > SHEN_FABS(scale)) {
                cycle->approachStartSpeed = 0.0f;
            } else {
                float speed = cycle->moveObjSpeedParam * scale;
                if (cycle->baseMoveSpeed > speed)
                    cycle->approachStartSpeed = speed;
                else
                    cycle->approachStartSpeed = cycle->baseMoveSpeed * scale;
            }
            if (cycle->approachStartSpeed > cycle->baseMoveSpeed)
                cycle->approachStartSpeed = cycle->baseMoveSpeed;
        } else {
            cycle->approachStartSpeed = 0.0f;
        }
        result = true;
    } else {
        result = false;
    }
    return result;
}

static bool CheckSteeringOverlap(MobjCycle *cycle, float *nearest, bool probe) {
    int32_t sameWay;
    MobjCycle *overlap;
    float halfWidth;
    float stopAt;
    float scale;
    bool blocked;
    (*nearest) = -100.0f;
    overlap = nullptr;
    sameWay = 1;
    halfWidth = cycle->steeringHalfWidth;
    cycle->cycleObjectIdCopy = cycle->u8.cycleObjectId;
    FindSteeringOverlapInList(cycle, halfWidth, g_SimSetHead, nearest, &overlap, &sameWay, probe);
    FindSteeringOverlapInList(cycle, halfWidth, g_RunningPrograms, nearest, &overlap, &sameWay, probe);
    if (overlap) {
        if ((int8_t)cycle->bikeSteeringState == BikeSteering_FrontBlocked) {
            blocked = false;
        } else {
            blocked = true;
            stopAt = -overlap->steeringHalfWidth - halfWidth + -1.5f;
            if (stopAt > (*nearest)) {
                scale = (stopAt - (*nearest)) / 5.0f;
                if (1.1920929e-07f > SHEN_FABS(scale))
                    cycle->approachStartSpeed = 0.0f;
                else
                    cycle->approachStartSpeed = cycle->moveObjSpeedParam * scale + (sameWay ? overlap->baseMoveSpeed * (1.0f - scale) : 0.0f);
            } else {
                cycle->approachStartSpeed = 0.0f;
            }
            if (cycle->approachStartSpeed > cycle->baseMoveSpeed)
                cycle->approachStartSpeed = cycle->baseMoveSpeed;
            cycle->approachStartSpeed = cycle->approachStartSpeed * 0.89999998f;
            if (sameWay && ((int32_t)(overlap->reversePathFrames)) > 0 && overlap->u8.cycleObjectId != SHEN_NAME_VALUE(cycle->moveConfig->obj_id))
                cycle->steeringWaitFrames = 15;
        }
        if (!probe) {
            cycle->u8.cycleObjectId = SHEN_NAME_VALUE(overlap->moveConfig->obj_id);
            cycle->bikeClearanceOwner = overlap;
        }
    } else {
        blocked = false;
        if (!probe) {
            cycle->u8.cycleObjectId = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
            cycle->bikeClearanceOwner = cycle;
        }
    }
    return blocked;
}

static void FindSteeringOverlapInList(MobjCycle *cycle, float halfWidth, MobjEntry *list, float *nearest, MobjCycle **overlap, int32_t *sameWay, bool probe) {
#if defined(SHENMUE_S1_SHC)
    Vector3 local;
    Vector3 points[5];
    Vector3 box[4];
    Vector3 forward;
    Vector3 delta;
    OrientedSteeringQuadParams quad;
    Vector3 *position = &cycle->pos;
    Vector3 *center;
    Vector3 *corners;
    uint32_t objectId = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
    int32_t yaw = cycle->desiredPathYaw;
    forward.x = -CalculateFixedSine(yaw);
    forward.y = 0.0f;
    forward.z = -CalculateFixedCosine(yaw);
    delta.y = 0.0f;
    quad.center = position;
    quad.yaw = yaw;
    quad.half_width = 5.0f;
    quad.half_depth = cycle->steeringHalfDepth;
    quad.yaw_offset = cycle->steeringHalfWidth + 5.0f;
    corners = box;
    quad.out_corners = corners;
    ApplyRotationMatrix(&quad);
    quad.out_corners = points;
    center = &points[4];
    center->y = 0.0f;
    if (!list)
        return;
    do {
        int32_t pointIndex;
        int32_t turn;
        int32_t difference;
        int32_t opposite;
        int32_t vehicle;
        int32_t together;
        float width;
        float reach;
        float distSq;
        float dot;
        float distance;
        int32_t cone;
        Vector3 *otherPosition;
        MobjCycle *const other = list->ctx;
        if (!other->modelState)
            continue;
        if (SHEN_NAME_VALUE(other->moveConfig->obj_id) == objectId)
            continue;
        if (other->u.trackedMobj == cycle)
            continue;
        if (!other->moveObjRuntime && (int32_t)other->moveConfig->cycleClassCode < 4)
            continue;
        if (other->moveConfig->cycleClassCode == 7u && (int16_t)other->currentOpcode != CycleOpcode_DriveVehiclePath2D)
            continue;
        if (probe) {
            if (!other->moveObjRuntime)
                continue;
            if (other->moveObjRuntime->moveObjectKind == 5u)
                continue;
        }
        turn = (int16_t)(yaw - other->desiredPathYaw);
        if (turn < 0)
            difference = -turn;
        else
            difference = turn;
        opposite = difference > 0x4000;
        vehicle = 0;
        if (other->moveObjRuntime) {
            if (other->moveObjRuntime->moveObjectKind == 5u) {
                if (opposite)
                    vehicle = 1;
            } else
                vehicle = 1;
        }
        if (opposite) {
            if (!vehicle)
                continue;
            together = 0;
        } else
            together = 1;
        if (other->moveConfig->cycleClassCode != 6u && together && other->baseMoveSpeed > cycle->baseMoveSpeed)
            continue;
        otherPosition = &other->pos;
        width = other->steeringHalfWidth;
        delta.x = otherPosition->x - position->x;
        delta.z = otherPosition->z - position->z;
        distSq = SHEN_FMA(delta.x, delta.x, delta.z * delta.z);
        reach = halfWidth + width + 6.5f;
        if (!(1.1920929e-07f > SHEN_FABS(delta.x)) || !(1.1920929e-07f > SHEN_FABS(delta.z)))
            njUnitVector(&delta);
        dot = SteeringDotXZ(&forward, &delta);
        if (!(reach * reach > distSq) || !(dot > 0.0f))
            continue;
        quad.center = otherPosition;
        quad.yaw = other->desiredPathYaw;
        quad.half_width = width;
        quad.half_depth = other->steeringHalfDepth;
        quad.yaw_offset = GetMoveObjectCollisionOffset(other);
        ApplyRotationMatrix(&quad);
        center->x = otherPosition->x;
        center->z = otherPosition->z;
        if (vehicle) {
            for (pointIndex = 0; pointIndex < 5; ++pointIndex) {
                if (CAME_IsPointInTerrainQuad(&corners[0], &corners[1], &corners[2], &corners[3], &points[pointIndex])) {
                    Matrix4x4_TransformPoint(&points[pointIndex], &local);
                    if (local.z > *nearest) {
                        *nearest = local.z;
                        *overlap = other;
                        *sameWay = together;
                    }
                }
            }
            continue;
        }
        distance = SHEN_SQRT(distSq);
        if (distance > 20.0f)
            distance = 20.0f;
        cone = (int32_t)((SHEN_FMA(1.0f, 20.0f - distance, 50.0f) * 8192.0f) / 45.0f) & 0xffff;
        for (pointIndex = 0; pointIndex < 5; ++pointIndex) {
            delta.x = points[pointIndex].x - position->x;
            delta.z = points[pointIndex].z - position->z;
            if (!(1.1920929e-07f > SHEN_FABS(delta.x)) || !(1.1920929e-07f > SHEN_FABS(delta.z))) {
                njUnitVector(&delta);
                dot = SteeringDotXZ(&forward, &delta);
            } else
                dot = 1.0f;
            if (dot > CalculateFixedCosine(cone)) {
                Matrix4x4_TransformPoint(&points[pointIndex], &local);
                if (local.z > *nearest) {
                    *nearest = local.z;
                    *overlap = other;
                    *sameWay = together;
                }
            }
        }
    } while ((list = list->nextDormantProgram) != nullptr);
#else
    OrientedSteeringQuadParams quad;
    int16_t yaw;
    float forwardX;
    float forwardZ;
    MobjEntry *entry;
    constexpr float epsilon = 1.1920929e-07f;
    Vector3 box[4] = SHEN_ZERO;
    Vector3 points[5] = SHEN_ZERO;
    yaw = cycle->desiredPathYaw;
    forwardX = -CalculateFixedSine(yaw);
    forwardZ = -CalculateFixedCosine(yaw);
    quad.center = &cycle->pos;
    quad.yaw = yaw;
    quad.half_width = 5.0f;
    quad.half_depth = cycle->steeringHalfDepth;
    quad.yaw_offset = cycle->steeringHalfWidth + 5.0f;
    quad.out_corners = box;
    ApplyRotationMatrix(&quad);
    for (entry = list; entry; entry = entry->nextDormantProgram) {
        size_t pointIndex;
        Vector3 *point;
        const CycleMoveObjectRuntime *runtime;
        int16_t otherYaw;
        int32_t turn;
        bool vehicle;
        int32_t together;
        float dx;
        float dz;
        float reach;
        float distSq;
        float distance;
        uint16_t cone;
        MobjCycle *const other = entry->ctx;
        if (!other->modelState || SHEN_NAME_VALUE(other->moveConfig->obj_id) == SHEN_NAME_VALUE(cycle->moveConfig->obj_id) || other->u.trackedMobj == cycle)
            continue;
        runtime = other->moveObjRuntime;
        if (!runtime && ((int32_t)(other->moveConfig->cycleClassCode)) < 4)
            continue;
        if (other->moveConfig->cycleClassCode == 7u && other->currentOpcode != CycleOpcode_DriveVehiclePath2D)
            continue;
        if (probe && (!runtime || runtime->moveObjectKind == 5u))
            continue;
        otherYaw = other->desiredPathYaw;
        turn = (int16_t)(yaw - otherYaw);
        turn = turn < 0 ? -turn : turn;
        vehicle = runtime && !(runtime->moveObjectKind == 5u && turn <= 0x4000);
        together = 1;
        if (turn > 0x4000) {
            if (!vehicle)
                continue;
            together = 0;
        }
        if (other->moveConfig->cycleClassCode != 6u && together && other->baseMoveSpeed > cycle->baseMoveSpeed)
            continue;
        dx = other->pos.x - cycle->pos.x;
        dz = other->pos.z - cycle->pos.z;
        reach = (halfWidth + 6.5f) + other->steeringHalfWidth;
        distSq = dx * dx + dz * dz;
        if (SHEN_FABS(dx) >= epsilon || SHEN_FABS(dz) >= epsilon) {
            const float length = SHEN_SQRT(dx * dx + dz * dz);
            if (length > 0.0f) {
                dx = dx * (1.0f / length);
                dz = dz * (1.0f / length);
            }
        }
        if (distSq >= reach * reach || dz * forwardZ + dx * forwardX <= 0.0f)
            continue;
        quad.center = &other->pos;
        quad.yaw = otherYaw;
        quad.half_width = other->steeringHalfWidth;
        quad.half_depth = other->steeringHalfDepth;
        quad.yaw_offset = GetMoveObjectCollisionOffset(other);
        quad.out_corners = points;
        ApplyRotationMatrix(&quad);
        points[4].x = other->pos.x;
        points[4].z = other->pos.z;
        if (vehicle) {
            size_t pointIndex;
            Vector3 *point;
            for (pointIndex = 0; pointIndex < sizeof(points) / sizeof((points)[0]); ++pointIndex) {
                Vector3 local;
                point = &(points)[pointIndex];
                if (IsPointInsideQuadrilateral(point, box)) {
                    Matrix4x4_TransformPoint(point, &local);
                    if (local.z > (*nearest)) {
                        (*nearest) = local.z;
                        (*overlap) = other;
                        (*sameWay) = together;
                    }
                }
            }
            continue;
        }
        distance = SHEN_SQRT(distSq);
        cone = ((int32_t)((((20.0f - (20.0f < distance ? 20.0f : distance)) + 50.0f) * 8192.0f) / 45.0f) & 0xffff);
        for (pointIndex = 0; pointIndex < sizeof(points) / sizeof((points)[0]); ++pointIndex) {
            Vector3 local;
            float px;
            float pz;
            float dot = 1.0f;
            point = &(points)[pointIndex];
            px = point->x - cycle->pos.x;
            pz = point->z - cycle->pos.z;
            if (SHEN_FABS(px) >= epsilon || SHEN_FABS(pz) >= epsilon) {
                const float length = SHEN_SQRT(px * px + pz * pz);
                if (length > 0.0f) {
                    px = px * (1.0f / length);
                    pz = pz * (1.0f / length);
                }
                dot = pz * forwardZ + px * forwardX;
            }
            if (!(dot <= CalculateFixedCosine(cone))) {
                Matrix4x4_TransformPoint(point, &local);
                if (local.z > (*nearest)) {
                    (*nearest) = local.z;
                    (*overlap) = other;
                    (*sameWay) = together;
                }
            }
        }
    }
#endif
}

bool MOBJ_SetupTaskPointer() {
    g_tmp_MOBJ = (CycleMoveObjectRuntime *)HLib_AllocHeapMemBlock(0x2100, 0x4a424f4d);
    if ((TaskData *)g_tmp_MOBJ != (TaskData *)0x0) {
        HLib_KeepMemBlockOnReset(g_tmp_MOBJ);
        return 1;
    }
    return 0;
}

void MOBJ_FreeDynamicWork() {
    HLib_FreeTaskDataDefault((TaskData *)g_tmp_MOBJ);
}

void MOBJ_InitializeDynamicPool() {
    int32_t index;
    for (index = 0; index < kMobjDynamicRuntimeCount; ++index)
        g_tmp_MOBJ[index].next = &g_tmp_MOBJ[index + 1];
    g_tmp_MOBJ[kMobjDynamicRuntimeCount - 1].next = nullptr;
    g_cycleDynamicFreeList = g_tmp_MOBJ;
    g_visibleMoveObjects = nullptr;
    g_parkedMoveObjects = nullptr;
}

void ClearDynamicObjectModels() {
    CycleMoveObjectRuntime *object = g_tmp_MOBJ;
    int32_t index;
    for (index = kMobjDynamicRuntimeCount; index > 0; --index) {
        object->model = nullptr;
        object->shadowOrAuxModel = nullptr;
        ++object;
    }
}

void ResetPublishedSceneState() {
    g_visibleMoveObjects = nullptr;
}

CycleMoveObjectRuntime *AllocateDynamicObject() {
    CycleMoveObjectRuntime *const object = g_cycleDynamicFreeList;
    if (object) {
        g_cycleDynamicFreeList = object->next;
        object->next = nullptr;
    }
    return object;
}

#if defined(SHENMUE_S1_SHC)
#pragma inline(ReleaseDynamicObject)
#endif
void ReleaseDynamicObject(CycleMoveObjectRuntime *object) {
    if (!object)
        return;
    object->next = g_cycleDynamicFreeList;
    g_cycleDynamicFreeList = object;
}

void ParkDynamicObject(CycleMoveObjectRuntime *object) {
    if (!object)
        return;
    object->next = g_parkedMoveObjects;
    g_parkedMoveObjects = object;
    object->activeFlag = 1;
}

static void UnlinkParkedMoveObject(CycleMoveObjectRuntime *object) {
    CycleMoveObjectRuntime *previous;
    CycleMoveObjectRuntime *current;
    if (object && g_parkedMoveObjects) {
        if (g_parkedMoveObjects == object) {
            g_parkedMoveObjects = g_parkedMoveObjects->next;
        } else {
            previous = g_parkedMoveObjects;
            current = previous->next;
            while (current) {
                if (current == object) {
                    previous->next = current->next;
                    current = nullptr;
                    object->activeFlag = 0;
                } else {
                    previous = current;
                    current = current->next;
                }
            }
        }
    }
}

static CycleMoveObjectRuntime *FindVehicleRuntime(uint32_t owner, uint32_t vehicle) {
    CycleMoveObjectRuntime *object;
    for (object = g_parkedMoveObjects; object; object = object->next)
        if (object->ownerObjectId == owner && object->moveObjectId == vehicle)
            return object;
    return nullptr;
}

uint32_t InitVehiclePath2D_MobjCycle_int32_t(MobjCycle *cycle, const uint32_t *command, int32_t kind) {
    const VehiclePathCommand *const args = (const VehiclePathCommand *)command;
    const BikeMoveObjectToken *token;
    CycleMoveObjectRuntime *runtime;
    Vector3 direction;
    Vector3 *const dir = &direction;
    if (((int32_t)(args->count)) < 2) {
        RecordDebugIdentifier(SHEN_NAME_VALUE(cycle->moveConfig->obj_id));
        return 0;
    }
    cycle->u2.savedTransitionOpcode = ((int16_t)(cycle->currentOpcode));
    cycle->u3.u5.vehiclePathCommand = (const uint32_t *)args;
    cycle->u3.u5.foundExistingMoveObjRuntime = 0;
    cycle->u3.u5.vehicleMountWalking = 0;
    runtime = cycle->moveObjRuntime;
    if (!runtime) {
        runtime = FindVehicleRuntime(SHEN_NAME_VALUE(cycle->moveConfig->obj_id), args->vehicle);
        if (runtime)
            cycle->u3.u5.foundExistingMoveObjRuntime = 1;
    }
    if (!runtime) {
        runtime = AllocateDynamicObject();
        if (!runtime)
            return 0;
        cycle->u3.u5.releasedMoveObjRuntime = runtime;
        runtime->areaId = SHEN_NAME_VALUE(cycle->areaID);
        runtime->ownerObjectId = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
        runtime->moveObjectId = args->vehicle;
        runtime->model = nullptr;
        runtime->moveObjectKind = kind;
        runtime->token = GetForkliftLoadToken(cycle);
        runtime->auxModel = nullptr;
        cycle->u3.u5.bikeToken = token = GetBikeMoveObjectToken(cycle, runtime);
        cycle->baseMoveSpeed = 0.0f;
        cycle->animMoveSpeedScale = 1.0f;
        cycle->pathPointIndex = 1;
        runtime->steeringAngle = 0;
        runtime->leanHistory[0] = 0;
        runtime->leanHistory[1] = 0;
        runtime->bikeBankAngle = 0;
        runtime->wheelSpin = 0;
        runtime->yawVelocity = 0;
        runtime->angles.values[0] = 0;
        runtime->angles.axis.animLeanAngle = 0;
        dir->x = ((const Vector2 *)args->points)[1].x - ((const Vector2 *)args->points)[0].x;
        dir->y = 0.0f;
        dir->z = ((const Vector2 *)args->points)[1].y - ((const Vector2 *)args->points)[0].y;
        if (!(0.001f > SHEN_FABS(dir->x)) || !(0.001f > SHEN_FABS(dir->z)))
            runtime->angles.axis.yaw = ((int32_t)(ArcTan2Fixed(dir->x, dir->z))) + 0x8000;
        else
            runtime->angles.axis.yaw = cycle->desiredPathYaw;
        if (kind == 5) {
            runtime->tokenLocalOffset.x = 0.0f;
            runtime->tokenLocalOffset.y = 0.0f;
            runtime->tokenLocalOffset.z = -0.5f;
        } else {
            runtime->tokenLocalOffset = token->pos;
        }
        cycle->pos.x = ((const Vector2 *)args->points)[0].x;
        cycle->pos.z = ((const Vector2 *)args->points)[0].y;
        runtime->pathStartX = ((const Vector2 *)args->points)[0].x;
        runtime->pathStartZ = ((const Vector2 *)args->points)[0].y;
        runtime->pos.x = cycle->pos.x;
        runtime->pos.z = cycle->pos.z;
        runtime->overrideTransform = nullptr;
        runtime->shadowState.lightIndex[0] = -1;
        runtime->shadowState.lightIndex[1] = -1;
    } else {
        cycle->u3.u5.bikeToken = token = GetBikeMoveObjectToken(cycle, runtime);
        if (cycle->u3.u5.foundExistingMoveObjRuntime)
            goto mount;
    }
    InitializeBikeMoveObjectPathContext(cycle);
    return 1;
mount:
    {
        Vector3 mount;
        float distance;
        cycle->currentOpcode = CycleOpcode_BikeDismountInteraction;
        cycle->u3.u5.releasedMoveObjRuntime = runtime;
        cycle->u3.u5.savedVehicleYaw = runtime->renderEuler.y;
        PushUnitMatrix();
        MATRIX_CALL(preTranslate)(runtime->pos.x, 0.0f, runtime->pos.z);
        MATRIX_CALL(RotateAroundY_Wrapper)(runtime->angles.axis.yaw);
        mount.x = token->mount_target_x;
        mount.y = 0.0f;
        mount.z = token->mount_target_z;
        Matrix4x4_TransformPoint(&mount, &mount);
        MATRIX_CALL(Pop)(1);
        dir->x = mount.x - cycle->pos.x;
        dir->y = 0.0f;
        dir->z = mount.z - cycle->pos.z;
        if (dir->x > 1.1920929e-07f || dir->x < -1.1920929e-07f || dir->z > 1.1920929e-07f || dir->z < -1.1920929e-07f) {
            distance = Vector3_NormalizeInPlace(dir);
            cycle->desiredPathYaw = ((int16_t)(ArcTan2Fixed(dir->x, dir->z) - 0x8000));
        } else {
            distance = 0.0f;
        }
        if (0.001f > distance) {
            cycle->pos.y = 100.0f;
            cycle->pos.y = MapProbe_UpdateIntersectionStateAtPoint(&cycle->pos);
            cycle->desiredPathYaw = ((int16_t)(runtime->angles.axis.yaw + token->mount_yaw_delta));
            cycle->activeAnimId = ((uint16_t)(token->anims->anim[0]));
            if (cycle->mot && cycle->obj) {
                MOTM_SetActive(cycle->obj, 1);
                MOTI_SetPendingAnimation(cycle->mot, cycle->activeAnimId);
            }
        } else {
            cycle->u3.u5.vehicleMountWalking = 1;
            cycle->moveTargetPos = mount;
            cycle->moveTargetYaw = ((int16_t)(runtime->angles.axis.yaw + token->mount_yaw_delta));
#if defined(SHENMUE_S1_SHC)
            BeginPositionAndHeadingMove(cycle, nullptr, (int8_t)cycle->modelState, cycle->moveConfig->motionParamIds[0], 16.0f);
#else
            BeginPositionAndHeadingMove(cycle, nullptr, cycle->modelState, cycle->moveConfig->motionParamIds[0], 16.0f);
#endif
        }
    }
    return 1;
}

int32_t TickBikeMoveObjectTransition(MobjCycle *cycle, int32_t active) {
    struct CycleVehicleReleaseState *const state = &cycle->u3.u5;
    CycleMoveObjectRuntime *const runtime = state->releasedMoveObjRuntime;
    const BikeMoveObjectToken *const token = state->bikeToken;
    if (state->vehicleMountWalking) {
        if (!TickPositionAndHeadingMove(cycle, active)) {
            cycle->u3.u5.vehicleMountWalking = 0;
            cycle->pos.y = 100.0f;
            cycle->pos.y = MapProbe_UpdateIntersectionStateAtPoint(&cycle->pos);
            cycle->activeAnimId = ((uint16_t)(token->anims->anim[0]));
            if (cycle->mot && cycle->obj) {
                MOTM_SetActive(cycle->obj, 1);
                MOTI_SetPendingAnimation(cycle->mot, cycle->activeAnimId);
            }
        }
    } else {
        UpdateBikeAnimCurveOutputs(cycle, runtime, true);
        if (!active || MOTI_IsAnimationComplete(cycle->mot)) {
            if (cycle->activeAnimId == ((uint16_t)(token->anims->anim[0]))) {
                cycle->activeAnimId = ((uint16_t)(token->anims->anim[3]));
                cycle->desiredPathYaw = ((int16_t)(runtime->angles.axis.yaw));
                if (cycle->mot && cycle->obj) {
                    MOTI_SetPendingAnimation(cycle->mot, cycle->activeAnimId);
                    CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
                }
            } else if (runtime->moveObjectId == SHEN_NAME4('H', 'A', 'L', '1')) {
                if (!BikeMountSideOccupied(cycle, runtime) || !active)
                    InitializeBikeMoveObjectPathContext(cycle);
            } else {
                InitializeBikeMoveObjectPathContext(cycle);
            }
        }
    }
    ((uint8_t *)(&cycle->flags))[3] &= ~1;
    return 0;
}

static void InitializeBikeMoveObjectPathContext(MobjCycle *cycle) {
    const struct CycleVehicleReleaseState *const state = &cycle->u3.u5;
    const VehiclePathCommand *command;
    const BikeMoveObjectToken *token;
    uint32_t kind;
    float dx;
    float dz;
    float distanceSquared;
    CycleMoveObjectRuntime *const runtime = state->releasedMoveObjRuntime;
    command = (const VehiclePathCommand *)state->vehiclePathCommand;
    cycle->moveObjRuntime = runtime;
    kind = runtime->moveObjectKind;
    token = cycle->u3.u5.bikeToken;
#if defined(SHENMUE_S1_SHC)
    dz = runtime->pos.z - ((const Vector2 *)command->points)[0].y;
    dx = runtime->pos.x - ((const Vector2 *)command->points)[0].x;
#else
    dx = runtime->pos.x - ((const Vector2 *)command->points)[0].x;
    dz = runtime->pos.z - ((const Vector2 *)command->points)[0].y;
#endif
    distanceSquared = SHEN_FMA(dx, dx, dz * dz);
    if (cycle->snapToPathStart || distanceSquared > 2500.0f) {
        runtime->pos.x = ((const Vector2 *)command->points)[0].x;
        runtime->pos.z = ((const Vector2 *)command->points)[0].y;
        cycle->pathPointIndex = 1;
        cycle->pathSegmentProgress = 1.0f;
        UpdatePathSegmentCache(runtime, &((const Vector2 *)command->points)[0], &((const Vector2 *)command->points)[1]);
    } else if (distanceSquared < 1.0f) {
        cycle->pathPointIndex = 1;
        cycle->pathSegmentProgress = 1.0f;
        UpdatePathSegmentCache(runtime, ((const Vector2 *)(&runtime->pathStartX)), &((const Vector2 *)command->points)[1]);
    } else {
        cycle->pathPointIndex = 0;
        cycle->pathSegmentProgress = 0.0f;
        UpdatePathSegmentCache(runtime, ((const Vector2 *)(&runtime->pathStartX)), &((const Vector2 *)command->points)[0]);
    }
    cycle->pos.x = runtime->pos.x;
    cycle->pos.z = runtime->pos.z;
    cycle->pos.y = runtime->pos.y;
    cycle->activeAnimId = kind == 5 ? command->animation : token->anims->anim[2];
    cycle->pathPoints = ((Vector3 *)(command->points));
    cycle->pathPointCount = ((uint16_t)(command->count));
    cycle->pathMoveSpeed = 1.0f;
    if (!(0.0f > command->speed)) {
        cycle->moveObjSpeedParam = command->speed * 0.009259258f;
    } else {
        const BikeSpeedProfile *profile = GetBikeSpeedProfile(cycle);
#if defined(SHENMUE_S1_SHC)
        if (command->speed == -10.0f)
            cycle->moveObjSpeedParam = profile->presetA;
        else if (command->speed == -20.0f)
            cycle->moveObjSpeedParam = profile->presetB;
        else if (command->speed == -21.0f)
            cycle->moveObjSpeedParam = profile->presetC;
        else if (command->speed == -22.0f)
            cycle->moveObjSpeedParam = profile->presetD;
        else if (command->speed == -30.0f)
            cycle->moveObjSpeedParam = profile->steeringReferenceSpeed;
        else
            cycle->moveObjSpeedParam = 0.18518516f;
#else
        cycle->moveObjSpeedParam = command->speed == -10.0f ? profile->presetA
            : command->speed == -20.0f ? profile->presetB
            : command->speed == -21.0f ? profile->presetC
            : command->speed == -22.0f ? profile->presetD
            : command->speed == -30.0f ? profile->steeringReferenceSpeed
            : 0.18518516f;
#endif
    }
    if (cycle->baseMoveSpeed >= 0.74074066f)
        cycle->baseMoveSpeed = 0.0f;
    cycle->pos.y = 100.0f;
    cycle->pos.y = MapProbe_UpdateIntersectionStateAtPoint(&cycle->pos);
    if (kind == 5) {
        const Vector2 *target = &(((const Vector2 *)command->points)[cycle->pathPointIndex]);
        cycle->desiredPathYaw = ArcTan2Fixed(cycle->pos.x - target->x, cycle->pos.z - target->y);
        runtime->angles.axis.slopeAngleX = 0;
        runtime->renderEuler.x = runtime->angles.axis.slopeAngleX;
        runtime->angles.axis.animLeanAngle = 0;
        runtime->renderEuler.z = 0;
    } else {
        cycle->desiredPathYaw = ((int16_t)(runtime->angles.axis.yaw));
    }
    cycle->dist = 10.0f;
    cycle->range = 3.0f;
    cycle->bikeSteeringState = 0;
    cycle->approachStartSpeed = 0.0f;
    cycle->u8.cycleObjectId = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
    cycle->cycleObjectIdCopy = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
    cycle->bikeClearanceOwner = cycle;
    cycle->bikeClearanceTimer = 0;
    cycle->u10.bikeClearanceBlocked = 0;
    cycle->moveTargetYaw = 0;
    cycle->lastMoveObjPos = cycle->pos;
    cycle->lastMoveObjYaw = cycle->desiredPathYaw;
    cycle->steeringWaitFrames = 0;
    cycle->reversePathFrames = 0;
    cycle->u9.ryoBlockingCooldownFrames = 0;
    runtime->activeAnim = ((int16_t)(cycle->activeAnimId));
    runtime->retained8e = 0;
    runtime->clearanceCooldown = 0;
    InitializeVehicleWaitAnimation(cycle);
    if (cycle->modelState) {
        if (cycle->environmentSoundBanks[0] == -1)
            cycle->environmentSoundBanks[0] = GetBikeSoundsForArea(cycle);
    } else if (cycle->environmentSoundBanks[0] >= 0) {
        ReleaseEnvironmentAicaBank(cycle->environmentSoundBanks[0]);
        cycle->environmentSoundBanks[0] = -1;
    }
    cycle->environmentSoundBanks[1] = -1;
    runtime->activeFlag = 0;
    cycle->currentOpcode = ((CycleOpcode)(cycle->u2.savedTransitionOpcode));
    if (cycle->u3.u5.foundExistingMoveObjRuntime)
        UnlinkParkedMoveObject(runtime);
    if (kind == 5) {
        cycle->steeringHalfWidth = 1.4699999f;
        cycle->steeringHalfDepth = 0.60999995f;
    } else {
        token = GetBikeMoveObjectToken(cycle, runtime);
        cycle->steeringHalfWidth = token->steering_half_width;
        cycle->steeringHalfDepth = token->steering_half_depth;
        SetBikeMotionConstraintOwner(cycle);
    }
    runtime->animOutput = 0;
}

static bool BikeMountSideOccupied(MobjCycle *cycle, CycleMoveObjectRuntime *runtime) {
    BikeSideVolume volume;
    volume.pos = &runtime->pos;
    volume.offset = &runtime->tokenLocalOffset;
    volume.yaw = runtime->angles.axis.yaw;
    volume.halfX = 1.19999993f;
    volume.halfZ = 0.48999998f;
    volume.shift = 0.0f;
    return BikeSideOccupied(cycle, &volume);
}

int32_t BeginBikeMoveObjectRelease(MobjCycle *cycle) {
    const BikeMoveObjectToken *const token = GetBikeMoveObjectToken(cycle, cycle->moveObjRuntime);
    cycle->moveObjRuntime->renderEuler.x = 0;
    cycle->moveObjRuntime->renderEuler.y = cycle->desiredPathYaw;
    cycle->moveObjRuntime->renderEuler.z = 0;
    cycle->moveObjRuntime->visibilityState = 2;
    if (cycle->moveObjRuntime->moveObjectId == SHEN_NAME4('B', 'I', 'K', 'E'))
        SetBikeWheelSpinForRider(cycle, cycle->moveObjRuntime);
    cycle->u3.u5.savedVehicleYaw = cycle->moveObjRuntime->renderEuler.y;
    if (cycle->moveObjRuntime->moveObjectId != SHEN_NAME4('H', 'A', 'L', '1'))
        ReleaseVehicleRuntime(cycle);
    cycle->u3.u5.bikeToken = token;
    ClearBikeMotionConstraintOwner(cycle);
    cycle->currentOpcode = CycleOpcode_BikeMoveInteraction;
    cycle->activeAnimId = ((uint16_t)(token->anims->anim[4]));
    if (cycle->mot && cycle->obj) {
        MOTM_SetActive(cycle->obj, 1);
        MOTI_SetPlaybackRate(cycle->mot, 1.0f);
        MOTI_SetPendingAnimation(cycle->mot, cycle->activeAnimId);
    }
    ((uint8_t *)(&cycle->flags))[3] &= ~1;
    return 1;
}

int32_t TickBikeMoveObjectRelease(MobjCycle *cycle, int32_t active) {
    struct CycleVehicleReleaseState *const state = &cycle->u3.u5;
    const BikeMoveObjectToken *const token = state->bikeToken;
    CycleMoveObjectRuntime *const runtime = state->releasedMoveObjRuntime;
    if (cycle->mot)
        MOTI_SetPlaybackRate(cycle->mot, 1.0f);
    UpdateBikeAnimCurveOutputs(cycle, runtime, true);
    if (!active || MOTI_IsAnimationComplete(cycle->mot)) {
        if (cycle->activeAnimId == ((uint16_t)(token->anims->anim[4]))) {
            if (!BikeReleaseSideOccupied(cycle, runtime)) {
                cycle->activeAnimId = ((uint16_t)(token->anims->anim[1]));
                if (cycle->mot)
                    MOTI_SetPendingAnimation(cycle->mot, cycle->activeAnimId);
                if (cycle->moveObjRuntime)
                    ReleaseVehicleRuntime(cycle);
            }
        } else
            FinishBikeRelease(cycle, active);
    }
    if (cycle->activeAnimId == ((uint16_t)(token->anims->anim[1]))) {
        Vector3 point;
        float extentX;
        float lateral;
        float extentZ;
        if (runtime->moveObjectId == SHEN_NAME4('H', 'A', 'L', '1')) {
            extentX = 0.8f;
            extentZ = extentX;
            lateral = -0.6f;
        } else {
            extentX = 0.65f;
            lateral = -0.3f;
            extentZ = extentX;
        }
        PushUnitMatrix();
        TranslateVector(&runtime->pos);
        MATRIX_CALL(RotateAroundY_Wrapper)(runtime->angles.axis.yaw);
        TranslateVector(&runtime->tokenLocalOffset);
        MATRIX_CALL(preTranslate)(0.0f > token->mount_target_x ? lateral : -lateral, 0.0f, 0.0f);
        GetTranslation(&point);
        MATRIX_CALL(Pop)(1);
        AddDynamicTurnVolume(&point, runtime->angles.axis.yaw, extentX, extentZ, 0.0f);
    }
    ((uint8_t *)(&cycle->flags))[3] &= ~1;
    return 1;
}

static int32_t FinishBikeRelease(MobjCycle *cycle, int32_t active) {
    CycleMoveObjectRuntime *runtime;
    if (cycle->moveObjRuntime)
        ReleaseVehicleRuntime(cycle);
    cycle->currentOpcode = CycleOpcode_RemoveCharacter;
    cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
    runtime = cycle->u3.u5.releasedMoveObjRuntime;
    if (cycle->mot) {
        cycle->pos.x = cycle->mot->rootPreTranslate.x;
        cycle->pos.y = 0.0f;
        cycle->pos.z = cycle->mot->rootPreTranslate.z;
        cycle->pos.y = MapProbe_UpdateIntersectionStateAtPoint(&cycle->pos);
        cycle->desiredPathYaw = cycle->mot->extractedYaw;
        MOTI_SetPendingAnimation(cycle->mot, cycle->activeAnimId);
    }
    BIKE_Init(cycle, runtime);
    if (cycle->environmentSoundBanks[0] >= 0) {
        ReleaseEnvironmentAicaBank(cycle->environmentSoundBanks[0]);
        cycle->environmentSoundBanks[0] = -1;
    }
    if (cycle->obj) {
        CHAR_SetWorldPosition(cycle->obj, &cycle->pos);
        CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
    }
    cycle->u3.u5.releasedMoveObjRuntime->animOutput = 0x4000;
    return 1;
}

static void ReleaseVehicleRuntime(MobjCycle *cycle) {
    cycle->moveObjRuntime->activeFlag = 1;
    ParkDynamicObject(cycle->moveObjRuntime);
    cycle->u3.u5.releasedMoveObjRuntime = cycle->moveObjRuntime;
    cycle->moveObjRuntime = nullptr;
    cycle->dist = 3.0f;
    cycle->range = 1.5f;
    RecomputeSteeringExtents(cycle);
}

static bool BikeReleaseSideOccupied(MobjCycle *cycle, CycleMoveObjectRuntime *runtime) {
    BikeSideVolume volume;
    const BikeMoveObjectToken *token;
    volume.pos = &runtime->pos;
    volume.offset = &runtime->tokenLocalOffset;
    volume.yaw = runtime->angles.axis.yaw;
    token = cycle->u3.u5.bikeToken;
    if (runtime->moveObjectId == SHEN_NAME4('H', 'A', 'L', '1')) {
        volume.halfX = 0.8f;
        volume.halfZ = 1.0f;
        volume.shift = -0.6f;
    } else {
        volume.halfX = 0.65f;
        volume.halfZ = 0.5f;
        volume.shift = -0.3f;
    }
    if (token->mount_target_x > 0.0f)
        volume.shift = -volume.shift;
    return BikeSideOccupied(cycle, &volume);
}

static bool BikeSideOccupied(MobjCycle *cycle, const BikeSideVolume *volume) {
    MobjEntry *entry;
    Character *ryo;
    bool result;
    result = false;
    ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (ryo)
        result = CharacterInBikeSideVolume(cycle, ryo, volume);
    if (!result) {
        for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
            if (entry->ctx && entry->ctx->obj && entry->ctx != cycle) {
                result = CharacterInBikeSideVolume(cycle, entry->ctx->obj, volume);
                if (result)
                    break;
            }
        }
        if (!result) {
            for (entry = g_RunningPrograms; entry; entry = entry->nextDormantProgram) {
                if (entry->ctx && entry->ctx->obj && entry->ctx != cycle) {
                    result = CharacterInBikeSideVolume(cycle, entry->ctx->obj, volume);
                    if (result)
                        break;
                }
            }
        }
    }
    return result;
}

static bool CharacterInBikeSideVolume(MobjCycle *cycle, Character *character, const BikeSideVolume *volume) {
    Vector3 position;
    CHAR_GetPosition(character, &position);
    PushUnitMatrix();
    MATRIX_CALL(preTranslate)(-volume->shift, 0.0f, 0.0f);
    MATRIX_CALL(preTranslate)(-volume->offset->x, -volume->offset->y, -volume->offset->z);
    MATRIX_CALL(RotateAroundY_Wrapper)(-volume->yaw);
    MATRIX_CALL(preTranslate)(-volume->pos->x, -volume->pos->y, -volume->pos->z);
    Matrix4x4_TransformPoint(&position, &position);
    MATRIX_CALL(Pop)(1);
    return volume->halfX + 0.5f > position.x && position.x > -0.5f - volume->halfX && volume->halfZ + 0.5f > position.z &&
        position.z > -volume->halfZ + -0.5f;
}

int32_t ResetVehicleSteeringAndSounds(MobjCycle *cycle) {
    Vector3i *rotation = &cycle->moveObjRuntime->renderEuler;
    rotation->x = 0;
    cycle->moveObjRuntime->renderEuler.y = (int16_t)cycle->desiredPathYaw;
    cycle->moveObjRuntime->renderEuler.z = 0;
    RecomputeSteeringExtents(cycle);
    if (cycle->environmentSoundBanks[0] >= 0) {
        ReleaseEnvironmentAicaBank(cycle->environmentSoundBanks[0]);
        cycle->environmentSoundBanks[0] = -1;
    }
    if (cycle->environmentSoundBanks[1] >= 0) {
        ReleaseEnvironmentAicaBank(cycle->environmentSoundBanks[1]);
        cycle->environmentSoundBanks[1] = -1;
    }
    cycle->dist = 3.0f;
    cycle->range = 1.5f;
    return 1;
}

static void InitializeVehicleWaitAnimation(MobjCycle *cycle) {
    CycleMoveObjectRuntime *const runtime = cycle->moveObjRuntime;
    const BikeMoveObjectToken *const token = GetBikeMoveObjectToken(cycle, runtime);
    runtime->waitAnim = (uint16_t)token->anims->anim[4];
    runtime->runtime9c = ((float)(token->runtime_c0_value));
}

void PublishVisibleMoveObject(MobjCycle *cycle) {
    CycleMoveObjectRuntime *const object = cycle->moveObjRuntime;
    if (!object)
        return;
    ResolveVisibleBikeModels(object);
    if (object->model) {
        if (cycle->obj)
            object->renderOpacity = *((float *)(((uintptr_t)(cycle->obj)) + offsetof(Character, renderOpacity)));
        else
            object->renderOpacity = 0.0f;
        object->pos = cycle->pos;
        object->visibleNext = g_visibleMoveObjects;
        g_visibleMoveObjects = object;
    }
}

static float GetVehicleModelAttachOffset(CycleMoveObjectRuntime *object, uint8_t axis) {
    float offset = -100.0f;
    register uint32_t vehicle = object->moveObjectId;
    do {
        if (vehicle == SHEN_NAME4('K', '0', '1', '3')) {
            if (axis == 0)
                offset = -0.049999998f;
            else if (axis == 1)
                offset = 0.9424f;
            else
                offset = -0.8624f;
            break;
        }
        if (vehicle == SHEN_NAME4('B', 'I', 'K', 'E')) {
            if (axis == 0)
                offset = -0.0f;
            else if (axis == 1)
                offset = 0.89369995f;
            else
                offset = -0.81369997f;
            break;
        }
        vehicle &= 0xffffffU;
        if (vehicle == (SHEN_NAME4('C', 'A', 'B', '0') & 0xffffffU)) {
            if (axis == 0)
                offset = -0.0f;
            else if (axis == 1)
                offset = 1.0207f;
            else
                offset = -0.9407f;
            break;
        }
        if (vehicle == (SHEN_NAME4('H', 'A', 'L', '0') & 0xffffffU)) {
            if (axis == 0)
                offset = -0.0f;
            else if (axis == 1)
                offset = 0.9381f;
            else
                offset = -0.8581f;
            break;
        }
    } while (0);
    return offset;
}

void RenderMoveObjects() {
    CycleMoveObjectRuntime *runtime;
    for (runtime = g_visibleMoveObjects; runtime; runtime = runtime->visibleNext) {
        int32_t *const euler = (int32_t *)(&runtime->renderEuler);
        Mt5Object *const model = runtime->model;
        switch (runtime->moveObjectKind) {
        case 5: {
                Mt5Object *node = shenGetNodeByChildIdx(model, 8);
                if (node)
                    node->rotation.x = ((int32_t)(0U - ((uint32_t)(runtime->yawVelocity))));
                node = shenGetNodeByChildIdx(model, 23);
                if (node) {
                    node->rotation.x = ((int32_t)(0U - ((uint32_t)(runtime->yawVelocity))));
                    node->rotation.y = ((int32_t)(0U - ((uint32_t)(runtime->steeringAngle))));
                }
                node = shenGetNodeByChildIdx(model, 18);
                if (node) {
                    node->rotation.x = ((int32_t)(0U - ((uint32_t)(runtime->yawVelocity))));
                    node->rotation.y = ((int32_t)(0U - ((uint32_t)(runtime->steeringAngle))));
                }
                node = shenGetNodeByChildIdx(model, 154);
                if (node)
                    node->rotation.z = runtime->steeringAngle;
            } break;
        case 4:
            break;
        default: {
                const int32_t seconds = GetCurrentTime();
                const bool daytime = runtime->activeFlag || (seconds > kCycleVehicleDayBegin && seconds < kCycleVehicleDayEnd);
                Mt5Object *node = shenGetNodeByChildIdx(model, 14);
                if (node) {
                    if (daytime)
                        node->rotation.y = runtime->steeringAngle;
                    else
                        node->rotation.y = 0;
                }
                node = shenGetNodeByChildIdx(model, 23);
                if (node)
                    node->rotation.x = ((int32_t)(0U - ((uint32_t)(runtime->yawVelocity))));
                node = shenGetNodeByChildIdx(model, 18);
                if (node)
                    node->rotation.x = ((int32_t)(0U - ((uint32_t)(runtime->yawVelocity))));
                node = shenGetNodeByChildIdx(model, 1);
                if (node) {
                    node->rotation.x = ((int32_t)(0U - ((uint32_t)(runtime->wheelSpin))));
                    node = node->child;
                    if (node) {
                        node->rotation.x = runtime->wheelSpin;
                        node = node->sibling;
                        if (node)
                            node->rotation.x = runtime->wheelSpin;
                    }
                }
                node = shenGetNodeByChildIdx(model, 10);
                if (node)
                    node->rotation.x = runtime->animOutput;
                node = shenGetNodeByChildIdx(model, 196);
                if (node) {
                    if (daytime) {
                        node->position.y = -100.0f;
                    } else {
                        node->position.y = runtime->u.u.modelAttachHeight;
                        node->rotation.z = ((int32_t)(0U - ((uint32_t)(runtime->angles.axis.animLeanAngle))));
                    }
                }
            } break;
        }
        if (runtime->moveObjectKind != 4) {
            Vector3 scale;
            Vector3 position;
            PushUnitMatrix();
            TranslateVector(&runtime->pos);
            MATRIX_CALL(RotateAroundZ_Wrapper)(euler[2]);
            MATRIX_CALL(RotateAroundY_Wrapper)(euler[1]);
            MATRIX_CALL(RotateAroundX_Wrapper)(euler[0]);
            TranslateVector(&runtime->tokenLocalOffset);

            GetTranslation(&position);
            MATRIX_CALL(Pop)(1);
            scale.x = 1.0f;
            scale.y = 1.0f;
            scale.z = 1.0f;
            DrawProjectedCharacterShadowWithState(CharacterHandler_AlphaDraw, &position, (Vector3i *)(euler), &scale, model, runtime->shadowOrAuxModel,
                nullptr, &runtime->shadowState, runtime->pos.y, 1.0f);
        }
        Matrix4x4_Push(nullptr);
        TranslateVector(&runtime->pos);
        MATRIX_CALL(RotateAroundZ_Wrapper)(euler[2]);
        MATRIX_CALL(RotateAroundY_Wrapper)(euler[1]);
        MATRIX_CALL(RotateAroundX_Wrapper)(euler[0]);
        TranslateVector(&runtime->tokenLocalOffset);
        if (!runtime->overrideTransform) {
            if (runtime->renderOpacity == 1.0f) {
                MT5_DrawOrdinaryOpaque(model);
                if (runtime->moveObjectKind == 5)
                    MT5_DrawOrdinaryOpaque(runtime->auxModel);
            } else {
                MT5_DrawOrdinaryTransparent(model, runtime->renderOpacity);
                if (runtime->moveObjectKind == 5)
                    MT5_DrawOrdinaryTransparent(runtime->auxModel, runtime->renderOpacity);
            }
        } else {
            SubmitCycleModel(model);
        }
        MATRIX_CALL(Pop)(1);
    }
}

static void UpdateBikeAnimCurveOutputs(MobjCycle *cycle, CycleMoveObjectRuntime *runtime, bool composeEuler) {
    const BikeAnimationCurve *curves;
    int32_t angles[3];
    const BikeMoveObjectToken *const token = cycle->u3.u5.bikeToken;
    angles[0] = 0;
    angles[1] = runtime->angles.values[1];
    angles[2] = 0;
    runtime->animOutput = 0;
    curves = nullptr;
    if (cycle->moveConfig) {
        if (runtime->moveObjectId == SHEN_NAME4('B', 'I', 'K', 'E')) {
            if (cycle->moveConfig->obj_id == SHEN_NAME4('Y', 'K', 'H', 'I'))
                curves = kS1BikeAnimationCurves;
            else if (cycle->moveConfig->obj_id == SHEN_NAME4('S', 'O', 'B', 'A'))
                curves = kS1BikeAnimationCurves + 8;
        } else if ((runtime->moveObjectId & 0xffffffU) == (SHEN_NAME4('H', 'A', 'L', '0') & 0xffffffU))
            curves = kS1BikeAnimationCurves + 16;
    }
    if (curves) {
        if (runtime->moveObjectId == SHEN_NAME4('B', 'I', 'K', 'E')) {
            if (cycle->activeAnimId == ((uint16_t)(token->anims->anim[4])))
                angles[2] = EvaluateBikeAnimCurve(cycle, &curves[2]);
            else if (cycle->activeAnimId == ((uint16_t)(token->anims->anim[1]))) {
                angles[2] = EvaluateBikeAnimCurve(cycle, &curves[1]);
                angles[0] = EvaluateBikeAnimCurve(cycle, &curves[4]);
                runtime->animOutput = EvaluateBikeAnimCurve(cycle, &curves[6]);
            } else if (cycle->activeAnimId == ((uint16_t)(token->anims->anim[0]))) {
                angles[2] = EvaluateBikeAnimCurve(cycle, &curves[0]);
                angles[0] = EvaluateBikeAnimCurve(cycle, &curves[5]);
                runtime->animOutput = EvaluateBikeAnimCurve(cycle, &curves[7]);
            } else if (cycle->activeAnimId == ((uint16_t)(token->anims->anim[3])))
                angles[2] = EvaluateBikeAnimCurve(cycle, &curves[3]);
            runtime->tokenLocalOffset.y = -(CalculateFixedSine(angles[0]) * 0.83f);
        } else if ((runtime->moveObjectId & 0xffffffU) == (SHEN_NAME4('H', 'A', 'L', '0') & 0xffffffU)) {
            if (cycle->activeAnimId == ((uint16_t)(token->anims->anim[0])))
                angles[2] = EvaluateBikeAnimCurve(cycle, &curves[0]);
            else if (cycle->activeAnimId == ((uint16_t)(token->anims->anim[1])))
                angles[2] = EvaluateBikeAnimCurve(cycle, &curves[1]);
        }
    }
    if (composeEuler) {
        RotateForBike(cycle, runtime, angles);
    } else {
        runtime->angles.values[0] = angles[0];
        runtime->angles.values[1] = angles[1];
        runtime->angles.values[2] = angles[2];
    }
}

static void BIKE_Init(MobjCycle *cycle, CycleMoveObjectRuntime *runtime) {
    int32_t angles[3];
    int32_t phase;
    runtime->steeringAngle = 0;
    runtime->leanHistory[0] = 0;
    runtime->leanHistory[1] = 0;
    runtime->pathCurveDelta = 0;
    runtime->pathYaw = runtime->angles.axis.yaw;
    phase = 0x4000;
    if (runtime->moveObjectId == SHEN_NAME4('B', 'I', 'K', 'E')) {
        runtime->animOutput = phase;
        runtime->renderEuler.x = -910;
        runtime->renderEuler.y = runtime->angles.axis.yaw;
        runtime->renderEuler.z = 0;
        runtime->tokenLocalOffset.y = CalculateFixedSine(910) * 0.83f;
    } else {
        if ((runtime->moveObjectId & 0xffffffU) == (SHEN_NAME4('H', 'A', 'L', '0') & 0xffffffU)) {
            angles[0] = 0;
            angles[1] = runtime->angles.axis.yaw;
            angles[2] = 0x1555;
            RotateForBike(cycle, runtime, angles);
        } else {
            runtime->renderEuler.x = 0;
            runtime->renderEuler.y = runtime->angles.axis.yaw;
            runtime->renderEuler.z = 0;
        }
        runtime->animOutput = phase;
    }
}

static void RotateForBike(MobjCycle *cycle, CycleMoveObjectRuntime *runtime, const int32_t *angles) {
    Matrix4x4 matrix;
    PushUnitMatrix();
    MATRIX_CALL(RotateAroundY_Wrapper)(angles[1]);
    MATRIX_CALL(RotateAroundZ_Wrapper)(angles[2]);
    MATRIX_CALL(RotateAroundX_Wrapper)(angles[0]);

    GetMatrix(&matrix);
    MATRIX_CALL(Pop)(1);
    Matrix4x4_ExtractEulerAngles(&matrix, &runtime->renderEuler);
}

static int32_t EvaluateBikeAnimCurve(MobjCycle *cycle, const BikeAnimationCurve *curve) {
    float value;
    const float start = curve->startFrame;
    const float end = curve->endFrame;
    const float frame = cycle->mot ? cycle->mot->frameTimer : 1000.0f;
    if (!(frame > start))
        value = curve->startValue;
    else if (!(end > frame))
        value = curve->endValue;
    else
        value = SHEN_FMA((frame - start) / (end - start), ((float)(curve->endValue - curve->startValue)), ((float)(curve->startValue)));
    return ((int32_t)(value));
}

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#pragma inline(ScaleVehiclePositionForPal)
static void ScaleVehiclePositionForPal(Vector3 *position, Vector3 *start, int32_t frameMode) {
    const float dx = position->x - start->x;
    const float dz = position->z - start->z;
    const float dy = position->y - start->y;
    if (SHEN_FMA(dx, dx, dz * dz) < 1.0f) {
        const float scale = frameMode != 0 ? 1.1875f : 0.0625f;
        start->x = SHEN_FMA(scale, dx, start->x);
        start->y = SHEN_FMA(scale, dy, start->y);
        start->z = SHEN_FMA(scale, dz, start->z);
        *position = *start;
    }
}
#endif

static bool TickBikeRuntime(MobjEntry *entry, const Vector3 *player, int32_t live) {
    bool ticking;
    int32_t status;
    float speed;
    Vector3 waypoint;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    int32_t frameMode;
    Vector3 startPosition;
#endif
    Vector3 *wp = &waypoint;
    Vector3 *moveTarget;
    int16_t *yaw;
    Vector3 *pos;
    int8_t *state;
    MobjCycle *const cycle = entry->ctx;
    CycleMoveObjectRuntime *const runtime = cycle->moveObjRuntime;
    if (!runtime)
        return false;
    moveTarget = &cycle->moveTargetPos;
    yaw = &cycle->desiredPathYaw;
    pos = &cycle->pos;
    state = (int8_t *)&cycle->bikeSteeringState;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    startPosition = *pos;
#endif
    if (live && *state == BikeSteering_PathOnly && CheckClearanceAgainstRyoAndCycles(cycle, true)) {
        live = 0;
        cycle->u10.bikeClearanceBlocked = true;
        cycle->bikeClearanceTimer = 0;
        runtime->clearanceCooldown = 15;
    }
    speed = SnapshotVehicleMotion(cycle, live);
    if (cycle->environmentSoundBanks[0] >= 0)
        PerformBikeSoundUpdate(cycle, speed);
    status = UpdateRotationBikeWaypointTarget(cycle, moveTarget, wp, 9.0f, 273, 0, live);
    if (status == BikeWaypoint_ReachedEnd) {
        SyncVehiclePathEndState(cycle, runtime, live);
        cycle->u10.bikeClearanceBlocked = false;
        cycle->bikeClearanceTimer = 0;
        runtime->clearanceCooldown = 0;
        ticking = false;
    } else {
        uint16_t tickAnimId;
        if (((int32_t)(cycle->steeringWaitFrames)) > 0)
            --cycle->steeringWaitFrames;
        tickAnimId = cycle->activeAnimId;
        if (live) {
            int16_t previousYaw;
            int32_t turn;
            int32_t step;
            int32_t angle;
            Vector3 *frontPoint;
            Vector3 *backPoint;
            uint32_t currentAnimId;
            int32_t turnStep;
#if defined(SHENMUE_S1_SHC)
            Vector3 moved[2];
            float dx;
            float dz;
#endif
            Vector3 forward;
            float along;
            float halfX;
            float alongX;
            float halfZ;
            float alongZ;
#if defined(SHENMUE_S1_SHC)
            Vector3 back;
            Vector3 front;
#else
            Vector3 front;
            Vector3 back;
#endif
            float distance;
            int16_t slopeStep;
            int16_t steeringClamp;
            const BikeMoveObjectToken *token;
            if (cycle->obj)
                runtime->renderOpacity = cycle->obj->renderOpacity;
            else
                runtime->renderOpacity = 0.0f;
            cycle->activeAnimId = ((uint16_t)(runtime->activeAnim));
            previousYaw = *yaw;
            *state = BikeSteering_ProbeActive;
            SetBikeMotionConstraintOwner(cycle);
            if (((int32_t)(cycle->steeringWaitFrames)) > 0) {
                *state = BikeSteering_FrontBlocked;
                cycle->activeAnimId = ((uint16_t)(runtime->waitAnim));
            } else {
#if !defined(SHENMUE_S1_SHC)
                Vector3 moved[2];
#endif
                PushUnitMatrix();
                MATRIX_CALL(RotateAroundY_Wrapper)(-*yaw);
                TranslateInverseVector(pos);
                if (BIKEStuff(cycle, moveTarget, wp, moved, 273, false)) {
                    float nearest;
                    if (CheckForwardSteeringClearance(cycle, player, 6.5f, &nearest)) {
                        *state = BikeSteering_FrontBlocked;
                        if (speed <= 0.001f) {
                            cycle->steeringWaitFrames = 45;
                            cycle->activeAnimId = ((uint16_t)(runtime->waitAnim));
                        }
                    }
                    if (CheckSteeringOverlap(cycle, &nearest, false)) {
                        if (speed <= 0.001f) {
                            cycle->activeAnimId = ((uint16_t)(runtime->waitAnim));
                            *state = BikeSteering_SideBlockedStop;
                        } else {
                            *state = BikeSteering_SideAvoidMoving;
                        }
                    }
                    if (*state == BikeSteering_ProbeActive) {
                        *state = BikeSteering_Normal;
                        if (speed <= 0.001f)
                            cycle->activeAnimId = ((uint16_t)(runtime->waitAnim));
                    }
                } else {
                    *state = BikeSteering_FrontBlocked;
                    if (speed <= 0.001f) {
                        cycle->steeringWaitFrames = 45;
                        cycle->activeAnimId = ((uint16_t)(runtime->waitAnim));
                    }
                }
                MATRIX_CALL(Pop)(1);
                UpdateBikeClearanceBlockTimer(cycle, runtime, player, speed, 300);
            }
            step = runtime->steeringStep;
            turn = ((int16_t)(*yaw - previousYaw));
            if (turn * step < 0)
                step = 0;
            turnStep = 364;
            if (!turn) {
                step = 0;
                turn = runtime->steeringAngle;
                angle = turn;
                if (turn) {
                    turn = turn < 0 ? turnStep : -turnStep;
                    if ((turn + angle) * angle < 0)
                        turn = 0;
                }
            } else if ((turn < 0 ? -turn : turn) > (step < 0 ? -step : step) + turnStep) {
                if (turn > 0)
                    step += turnStep;
                else
                    step -= turnStep;
                turn = step;
            } else {
                step = turn;
            }
            runtime->steeringStep = step;
            runtime->steeringAngle += ((int16_t)(turn));
            currentAnimId = cycle->activeAnimId;
            if (currentAnimId == runtime->waitAnim && tickAnimId == currentAnimId)
                UpdateBikeAnimCurveOutputs(cycle, runtime, false);
            else
                BIKE_UpdateCurveLean(cycle, runtime);
            forward.x = -SinFixed(*yaw);
            forward.z = -CosFixed(*yaw);
            along = GetMoveObjectCollisionOffset(cycle);
            halfX = cycle->steeringHalfWidth * forward.x;
#if defined(SHENMUE_S1_SHC)
            alongX = forward.x * along;
            halfZ = cycle->steeringHalfWidth * forward.z;
            alongZ = forward.z * along;
#else
            halfZ = cycle->steeringHalfWidth * forward.z;
            alongZ = forward.z * along;
            alongX = forward.x * along;
#endif
            frontPoint = &front;
            frontPoint->x = pos->x + halfX + alongX;
            frontPoint->y = pos->y;
            frontPoint->z = pos->z + halfZ + alongZ;
            frontPoint->y = MapProbe_UpdateIntersectionStateAtPoint(frontPoint);
            backPoint = &back;
            backPoint->x = (pos->x - halfX) + alongX;
            backPoint->y = pos->y;
            backPoint->z = (pos->z - halfZ) + alongZ;
            backPoint->y = MapProbe_UpdateIntersectionStateAtPoint(backPoint);
#if defined(SHENMUE_S1_SHC)
            dx = frontPoint->x - backPoint->x;
            dz = frontPoint->z - backPoint->z;
            distance = SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
#else
            distance = SHEN_SQRT((frontPoint->z - backPoint->z) * (frontPoint->z - backPoint->z) +
                (frontPoint->x - backPoint->x) * (frontPoint->x - backPoint->x));
#endif
            slopeStep = ((int16_t)(ArcTan2Fixed(frontPoint->y - backPoint->y, distance) - runtime->angles.values[0]));
            if (slopeStep < 0) {
                if (slopeStep < -182)
                    slopeStep = -182;
            }
            runtime->angles.values[0] += slopeStep;
            token = GetBikeMoveObjectToken(cycle, runtime);
            steeringClamp = token->steering_clamp;
            if (runtime->steeringAngle > steeringClamp)
                runtime->steeringAngle = steeringClamp;
            else if (runtime->steeringAngle < -steeringClamp)
                runtime->steeringAngle = -steeringClamp;
            if (speed <= 0.001f)
                speed = 0.0f;
            runtime->yawVelocity += ((int32_t)((speed / 2.1979998f) * 65536.0f));
            DoBikeAngles(cycle, runtime, speed);
            runtime->angles.values[1] = *yaw;
            RotateForBike(cycle, runtime, runtime->angles.values);
            runtime->retaineda0 = 0;
            runtime->yawRuntime[0] = ((uint32_t)(((int32_t)(*yaw))));
            runtime->yawRuntime[1] = 0;
        } else {
            if (cycle->u10.bikeClearanceBlocked && ((int8_t)(runtime->clearanceCooldown)) > 0) {
                --runtime->clearanceCooldown;
                if (!runtime->clearanceCooldown)
                    cycle->u10.bikeClearanceBlocked = false;
            }
            cmRecalcAngleForPos(cycle, moveTarget);
            BIKE_UpdateCurveLean(cycle, runtime);
            *state = BikeSteering_PathOnly;
            cycle->steeringWaitFrames = 0;
            runtime->steeringAngle = 0;
        }
        ticking = true;
    }
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    frameMode = g_framePresentationPermission;
    if (frameMode >= 0)
        ScaleVehiclePositionForPal(pos, &startPosition, frameMode);
#endif
    runtime->angles.values[1] = *yaw;
    if (live ||
        (SHEN_NAME_VALUE(cycle->areaID) != SHEN_NAME4('M', 'F', 'S', 'Y') && SHEN_NAME_VALUE(cycle->moveConfig->obj_id) != SHEN_NAME4('B', 'I', 'K', 'A') &&
            SHEN_NAME_VALUE(cycle->moveConfig->obj_id) != SHEN_NAME4('B', 'I', 'K', 'B'))) {
        pos->y = 100.0f;
        pos->y = MapProbe_UpdateIntersectionStateAtPoint(pos);
    }
    runtime->pos = *pos;
    return ticking;
}

static void UpdatePathSegmentCache(CycleMoveObjectRuntime *runtime, const Vector2 *from, const Vector2 *to) {
    const float dx = to->x - from->x;
    const float dz = to->y - from->y;
    const float length = SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
    const int16_t previousYaw = runtime->pathYaw;
    const int16_t yaw = ArcTan2Fixed(dx, dz);
    const int16_t turn = ((int16_t)(previousYaw - yaw));
    runtime->pathCurveDelta = ((int32_t)((((float)(-turn)) * 3.1466198f) / length));
    runtime->pathCurveStep = ((int16_t)(runtime->u1.u.pathCurveBase - runtime->pathCurveDelta)) / 16;
    runtime->pathYaw = yaw;
}

static void BIKE_UpdateCurveLean(MobjCycle *cycle, CycleMoveObjectRuntime *runtime) {
    float scale;
    int32_t delta;
    uint32_t mode;
    const BikeMoveObjectToken *const token = GetBikeMoveObjectToken(cycle, runtime);
    mode = token->speed_curve_mode;
    switch (((int16_t)(mode))) {
    case 0:
        scale = (cycle->baseMoveSpeed / 0.13888887f) / 2.0f;
        break;
    case 1:
    case 3:
        scale = (cycle->baseMoveSpeed / 0.18055554f) * 0.59999999f;
        break;
    case 2:
        scale = cycle->baseMoveSpeed / 0.18518517f;
        break;
    }
    if (scale > 1.0f)
        scale = 1.0f;
    delta = (int16_t)(runtime->u1.pathCurveBaseValue - runtime->pathCurveDelta);
    if ((delta < 0 ? -delta : delta) > (runtime->pathCurveStep < 0 ? -runtime->pathCurveStep : runtime->pathCurveStep))
        runtime->u1.pathCurveBaseValue = (int16_t)(runtime->u1.pathCurveBaseValue - runtime->pathCurveStep);
    else
        runtime->u1.pathCurveBaseValue = runtime->pathCurveDelta;
    runtime->leanHistory[1] = runtime->leanHistory[0];
    runtime->leanHistory[0] = runtime->angles.axis.animLeanAngle;
    runtime->angles.axis.animLeanAngle = ((int32_t)(((float)(runtime->u1.pathCurveBaseValue)) * scale));
    if (runtime->angles.axis.animLeanAngle > 6371)
        runtime->angles.axis.animLeanAngle = 6371;
    else if (runtime->angles.axis.animLeanAngle < -6371)
        runtime->angles.axis.animLeanAngle = -6371;
    runtime->angles.axis.animLeanAngle = (runtime->leanHistory[1] + runtime->leanHistory[0] + runtime->angles.axis.animLeanAngle) / 3;
}

static void BikeMotionConstraintCallback(MotionInformationWork *motion, void *parameter) {
#if !defined(SHENMUE_S1_SHC)
    CycleMoveObjectRuntime *runtime;
    Vector4 transformed;
    bool soba;
#endif
    const BikeMoveObjectToken *token;
    Vector3 left;
    Vector3 right;
    MobjCycle *const cycle = ((MobjCycle *)(parameter));
    if (!cycle || !cycle->moveObjRuntime)
        return;
#if defined(SHENMUE_S1_SHC)
    token = GetBikeMoveObjectToken(cycle, cycle->moveObjRuntime);
#else
    runtime = cycle->moveObjRuntime;
    token = GetBikeMoveObjectToken(cycle, runtime);
#endif
    if (!token)
        return;
    left = token->left_ankle_local;
    right = token->right_ankle_local;
    PushUnitMatrix();
#if defined(SHENMUE_S1_SHC)
    {
        const Vector3 *const root = &cycle->mot->rootPreTranslate;
        MATRIX_CALL(preTranslate)(root->x, cycle->moveObjRuntime->pos.y, root->z);
    }
    MATRIX_CALL(RotateAroundZ_Wrapper)(cycle->moveObjRuntime->renderEuler.z);
    MATRIX_CALL(RotateAroundY_Wrapper)(cycle->moveObjRuntime->renderEuler.y);
    {
        const Vector3i *const rotation = &cycle->moveObjRuntime->renderEuler;
        MATRIX_CALL(RotateAroundX_Wrapper)(rotation->x);
    }
    MATRIX_CALL(preTranslate)(token->wheel_pivot_local.x, token->wheel_pivot_local.y, token->wheel_pivot_local.z);
    MATRIX_CALL(RotateAroundX_Wrapper)(token->wheel_pitch);
    MATRIX_CALL(RotateAroundY_Wrapper)(cycle->moveObjRuntime->steeringAngle);
    MATRIX_CALL(RotateAroundX_Wrapper)(-token->wheel_pitch);
    MATRIX_CALL(preTranslate)(-token->wheel_pivot_local.x, -token->wheel_pivot_local.y, -token->wheel_pivot_local.z);

    Matrix4x4_TransformPoint(&left, &left);
    Matrix4x4_TransformPoint(&right, &right);
#else
    MATRIX_CALL(preTranslate)(cycle->mot->rootPreTranslate.x, runtime->pos.y, cycle->mot->rootPreTranslate.z);
    MATRIX_CALL(RotateAroundZ_Wrapper)(((uint16_t)(runtime->renderEuler.z)));
    MATRIX_CALL(RotateAroundY_Wrapper)(runtime->renderEuler.y);
    MATRIX_CALL(RotateAroundX_Wrapper)(((uint16_t)(runtime->renderEuler.x)));
    MATRIX_CALL(preTranslate)(token->wheel_pivot_local.x, token->wheel_pivot_local.y, token->wheel_pivot_local.z);
    MATRIX_CALL(RotateAroundX_Wrapper)(((uint16_t)(token->wheel_pitch)));
    MATRIX_CALL(RotateAroundY_Wrapper)(runtime->steeringAngle);
    MATRIX_CALL(RotateAroundX_Wrapper)(((uint16_t)(-token->wheel_pitch)));
    MATRIX_CALL(preTranslate)(-token->wheel_pivot_local.x, -token->wheel_pivot_local.y, -token->wheel_pivot_local.z);

    TransformPosition(&left, &transformed);
    left.x = transformed.x;
    left.y = transformed.y;
    left.z = transformed.z;
    TransformPosition(&right, &transformed);
    right.x = transformed.x;
    right.y = transformed.y;
    right.z = transformed.z;
#endif
    MATRIX_CALL(Pop)(1);
    if (!cycle->obj)
        return;
#if defined(SHENMUE_S1_SHC)
    if (!(cycle->moveConfig->obj_id == SHEN_NAME4('S', 'O', 'B', 'A') && cycle->moveObjRuntime->moveObjectId == SHEN_NAME4('B', 'I', 'K', 'E')))
        WriteBikeConstraintTarget(motion, 11, &left);
    WriteBikeConstraintTarget(motion, 17, &right);
    if (cycle->moveConfig->obj_id == SHEN_NAME4('S', 'O', 'B', 'A') && cycle->moveObjRuntime->moveObjectId == SHEN_NAME4('B', 'I', 'K', 'E')) {
#else
    soba = cycle->moveConfig->obj_id == SHEN_NAME4('S', 'O', 'B', 'A') && runtime->moveObjectId == SHEN_NAME4('B', 'I', 'K', 'E');
    if (!soba)
        WriteBikeConstraintTarget(motion, 11, &left);
    WriteBikeConstraintTarget(motion, 17, &right);
    if (soba) {
#endif
        const Vector3i rotation = {-3713, 892, -8537};
        WriteBikeConstraintRotation(motion, 18, &rotation);
    }
}

static void WriteBikeConstraintTarget(MotionInformationWork *motion, int32_t node, const Vector3 *target) {
    MotionNodeRuntime *source, *active;
    if (!ResolveBikeConstraintNodes(motion, node, &source, &active))
        return;
    if (!motion->interpolationMode) {
        source->effectorPosition.x = target->x;
        source->effectorPosition.y = target->y;
        source->effectorPosition.z = target->z;
    } else {
        source->effectorPosition.x = target->x;
        source->effectorPosition.y = target->y;
        source->effectorPosition.z = target->z;
        active->effectorPosition.x = target->x;
        active->effectorPosition.y = target->y;
        active->effectorPosition.z = target->z;
    }
}

static void WriteBikeConstraintRotation(MotionInformationWork *motion, int32_t node, const Vector3i *rotation) {
    MotionNodeRuntime *source, *active;
    const int32_t *x = &rotation->x;
    const int32_t *y = &rotation->y;
    const int32_t *z = &rotation->z;
    if (!ResolveBikeConstraintNodes(motion, node, &source, &active))
        return;
    if (!motion->interpolationMode) {
        source->bindEuler.x = *x;
        source->bindEuler.y = *y;
        source->bindEuler.z = *z;
    } else {
        source->bindEuler.x = *x;
        source->bindEuler.y = *y;
        source->bindEuler.z = *z;
        active->bindEuler.x = *x;
        active->bindEuler.y = *y;
        active->bindEuler.z = *z;
    }
}

static bool ResolveBikeConstraintNodes(MotionInformationWork *motion, int32_t node, MotionNodeRuntime **source, MotionNodeRuntime **active) {
    bool resolved;
    if (!motion->interpolationMode) {
        (*source) = MOTN_FindNode(node, ((MotionNodeRuntime *)(motion->activeNodes)));
        (*active) = nullptr;
        resolved = (*source) != nullptr;
    } else {
        (*active) = MOTN_FindNode(node, ((MotionNodeRuntime *)(motion->activeNodes)));
        (*source) = MOTN_FindNode(node, ((MotionNodeRuntime *)(motion->interpolationMode == 4 ? motion->transitionNodes : motion->blendTargetNodes)));
        resolved = (*active) && (*source);
    }
    return resolved;
}

static void SetBikeMotionConstraintOwner(MobjCycle *cycle) {
    if (cycle->mot) {
        cycle->mot->mobjCallback = ((void *)(BikeMotionConstraintCallback));
        cycle->mot->mobjCallbackUser = cycle;
    }
}

static void ClearBikeMotionConstraintOwner(MobjCycle *cycle) {
    if (cycle->mot) {
        cycle->mot->mobjCallback = nullptr;
        cycle->mot->mobjCallbackUser = nullptr;
    }
}

static const BikeMoveObjectToken *GetBikeMoveObjectToken(MobjCycle *cycle, CycleMoveObjectRuntime *runtime) {
    uint32_t vehicle;
    uint32_t owner;
    const BikeMoveObjectToken *token;
    vehicle = runtime->moveObjectId;
#if defined(SHENMUE_S1_SHC)
    do {
        if (vehicle == SHEN_NAME4('K', '0', '1', '3')) {
            token = &kS1BikeTokenK013;
            break;
        }
        owner = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
        if (vehicle == SHEN_NAME4('B', 'I', 'K', 'E')) {
            if (owner == SHEN_NAME4('Y', 'K', 'H', 'I')) {
                token = &kS1BikeTokenYKHI;
                break;
            }
            if (owner == SHEN_NAME4('S', 'O', 'B', 'A')) {
                token = &kS1BikeTokenSOBA;
                break;
            }
        }
        if (vehicle == SHEN_NAME4('H', 'A', 'L', '0')) {
            token = &kS1BikeTokenHAL0;
            break;
        }
        vehicle &= 0xffffffU;
        if (vehicle == (SHEN_NAME4('C', 'A', 'B', '0') & 0xffffffU)) {
            if (owner == SHEN_NAME4('S', 'N', 'K', 'C')) {
                token = &kS1BikeTokenHAL;
                break;
            }
            if (owner == SHEN_NAME4('Y', 'M', 'S', 'T') || owner == SHEN_NAME4('K', 'W', 'M', 'T')) {
                token = &kS1BikeTokenHALAlt;
                break;
            }
            if (owner == SHEN_NAME4('Y', 'A', 'M', 'O')) {
                token = &kS1BikeTokenHAL;
                break;
            }
        }
        if (vehicle == (SHEN_NAME4('H', 'A', 'L', '0') & 0xffffffU)) {
            if (owner == SHEN_NAME4('T', 'S', 'U', 'C') || owner == SHEN_NAME4('K', 'J', 'I', 'Y')) {
                token = &kS1BikeTokenHAL0Alt;
                break;
            }
            if (owner == SHEN_NAME4('B', 'I', 'K', 'A') || owner == SHEN_NAME4('B', 'I', 'K', 'B')) {
                token = &kS1BikeTokenHAL0;
                break;
            }
        }
        token = &kS1BikeTokenHAL;
    } while (0);
#else
    if (vehicle == SHEN_NAME4('K', '0', '1', '3')) {
        token = &kS1BikeTokenK013;
    } else {
        owner = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
        if (vehicle == SHEN_NAME4('B', 'I', 'K', 'E') && owner == SHEN_NAME4('Y', 'K', 'H', 'I')) {
            token = &kS1BikeTokenYKHI;
        } else if (vehicle == SHEN_NAME4('B', 'I', 'K', 'E') && owner == SHEN_NAME4('S', 'O', 'B', 'A')) {
            token = &kS1BikeTokenSOBA;
        } else if (vehicle == SHEN_NAME4('H', 'A', 'L', '0')) {
            token = &kS1BikeTokenHAL0;
        } else {
            token = &kS1BikeTokenHAL;
            vehicle &= 0xffffffU;
            if (vehicle == (SHEN_NAME4('C', 'A', 'B', '0') & 0xffffffU)) {
                if (owner == SHEN_NAME4('S', 'N', 'K', 'C'))
                    goto done;
                if (owner == SHEN_NAME4('Y', 'M', 'S', 'T') || owner == SHEN_NAME4('K', 'W', 'M', 'T')) {
                    token = &kS1BikeTokenHALAlt;
                    goto done;
                }
                if (owner == SHEN_NAME4('Y', 'A', 'M', 'O'))
                    goto done;
            }
            if (vehicle == (SHEN_NAME4('H', 'A', 'L', '0') & 0xffffffU)) {
                if (owner == SHEN_NAME4('T', 'S', 'U', 'C') || owner == SHEN_NAME4('K', 'J', 'I', 'Y'))
                    token = &kS1BikeTokenHAL0Alt;
                else if (owner == SHEN_NAME4('B', 'I', 'K', 'A') || owner == SHEN_NAME4('B', 'I', 'K', 'B'))
                    token = &kS1BikeTokenHAL0;
            }
        }
    }
done:
#endif
    return token;
}

static const BikeSpeedProfile g_bikeSpeedProfileBike = {0.13888887f, 0.23148145f, 0.23148145f, 0.23148145f, 0.23148145f};
static const BikeSpeedProfile g_bikeSpeedProfileHal = {0.13888887f, 0.32407403f, 0.37037033f, 0.4629629f, 0.55555546f};
static const BikeSpeedProfile g_bikeSpeedProfileCab = {0.13888887f, 0.32407403f, 0.37037033f, 0.4629629f, 0.55555546f};
static const BikeSpeedProfile g_bikeSpeedProfileDefault = {0.18518516f, 0.18518516f, 0.18518516f, 0.18518516f, 0.18518516f};
static const BikeSpeedProfile g_bikeSpeedProfileNoRuntime = {0.55555546f, 0.55555546f, 0.55555546f, 0.55555546f, 0.55555546f};

static const BikeSpeedProfile *GetBikeSpeedProfile(MobjCycle *cycle) {
    const BikeSpeedProfile *profile;
    uint32_t vehicle;
    do {
        if (!cycle->moveObjRuntime) {
            profile = &g_bikeSpeedProfileNoRuntime;
            break;
        }
        vehicle = cycle->moveObjRuntime->moveObjectId;
        if (vehicle == SHEN_NAME4('B', 'I', 'K', 'E')) {
            profile = &g_bikeSpeedProfileBike;
            break;
        }
        if (vehicle == SHEN_NAME4('K', '0', '1', '3')) {
            profile = &g_bikeSpeedProfileCab;
            break;
        }
        vehicle &= 0xffffffU;
        if (vehicle == (SHEN_NAME4('H', 'A', 'L', '0') & 0xffffffU)) {
            profile = &g_bikeSpeedProfileHal;
            break;
        }
        if (vehicle == (SHEN_NAME4('C', 'A', 'B', '0') & 0xffffffU)) {
            profile = &g_bikeSpeedProfileCab;
            break;
        }
        if (vehicle == (SHEN_NAME4('F', 'K', '0', '0') & 0xffffffU)) {
            profile = &g_bikeSpeedProfileDefault;
            break;
        }
        profile = &g_bikeSpeedProfileDefault;
    } while (0);
    return profile;
}

static bool TickForkliftRuntime(MobjEntry *entry, const Vector3 *player, int32_t live) {
    bool ticking;
    float speed;
    Vector3 waypoint;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    int32_t frameMode;
    Vector3 startPosition;
#endif
    Vector3 *waypointRef = &waypoint;
    BikeWaypointAdvanceResult status;
    int32_t reversing;
    Vector3 *moveTarget;
    Vector3 *pos;
    int16_t *yaw;
    int8_t *steering;
    MobjCycle *const cycle = entry->ctx;
    CycleMoveObjectRuntime *const runtime = cycle->moveObjRuntime;
    if (!runtime)
        return false;
    moveTarget = &cycle->moveTargetPos;
    pos = &cycle->pos;
    yaw = &cycle->desiredPathYaw;
    steering = (int8_t *)&cycle->bikeSteeringState;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    startPosition = *pos;
#endif
    if (live && *steering == BikeSteering_PathOnly && CheckClearanceAgainstRyoAndCycles(cycle, true)) {
        live = 0;
        cycle->u10.bikeClearanceBlocked = true;
        cycle->bikeClearanceTimer = 0;
        runtime->clearanceCooldown = 15;
    }
    speed = SnapshotVehicleMotion(cycle, live);
    if (cycle->environmentSoundBanks[0] >= 0)
        PerformBikeSoundUpdate(cycle, speed);
    UpdateBikeReverseAvoidance(cycle, speed, live, player);
    status = UpdateRotationBikeWaypointTarget(cycle, moveTarget, waypointRef, 1.0f, 546, 0, live);
    reversing = ((int32_t)(cycle->reversePathFrames));
    if (status == BikeWaypoint_ReachedStart) {
        SyncVehiclePathEndState(cycle, runtime, live);
        ticking = true;
    } else if (status == BikeWaypoint_ReachedEnd) {
        SyncVehiclePathEndState(cycle, runtime, live);
        cycle->u10.bikeClearanceBlocked = false;
        cycle->bikeClearanceTimer = 0;
        runtime->clearanceCooldown = 0;
        ticking = false;
    } else {
        if (live) {
            int32_t previousYaw;
            float nearest;
            int32_t roll;
            Vector3 moved[2];
            int32_t travelYaw;
            int32_t steer;
            if (cycle->obj)
                runtime->renderOpacity = cycle->obj->renderOpacity;
            else
                runtime->renderOpacity = 0.0f;
            *steering = BikeSteering_ProbeActive;
            previousYaw = *yaw;
            BIKEStuff(cycle, moveTarget, waypointRef, moved, 546, false);
            PushUnitMatrix();
            MATRIX_CALL(RotateAroundY_Wrapper)(-*yaw);
            TranslateInverseVector(pos);
            if (!reversing) {
                if (CheckForwardSteeringClearance(cycle, player, 6.5f, &nearest)) {
                    *steering = BikeSteering_FrontBlocked;
                    if (speed <= 0.001f) {
                        *pos = cycle->lastMoveObjPos;
                        *yaw = ((int16_t)(cycle->lastMoveObjYaw));
                        cycle->baseMoveSpeed = 0.0f;
                    }
                }
                if (CheckSteeringOverlap(cycle, &nearest, false)) {
                    if (speed <= 0.001f) {
                        *pos = cycle->lastMoveObjPos;
                        *yaw = ((int16_t)(cycle->lastMoveObjYaw));
                        cycle->baseMoveSpeed = 0.0f;
                        *steering = BikeSteering_SideBlockedStop;
                    } else {
                        *steering = BikeSteering_SideAvoidMoving;
                    }
                }
            } else if (CheckForwardSteeringClearance(cycle, player, 6.5f, &nearest) || CheckSteeringOverlap(cycle, &nearest, true)) {
                *pos = cycle->lastMoveObjPos;
                *yaw = ((int16_t)(((uint16_t)(cycle->lastMoveObjYaw)) + 0x8000));
                cycle->baseMoveSpeed = 0.0f;
            }
            if (*steering == BikeSteering_ProbeActive)
                *steering = BikeSteering_Normal;
            MATRIX_CALL(Pop)(1);
            UpdateBikeClearanceBlockTimer(cycle, runtime, player, speed, 150);
            if (moved[0].x != pos->x || moved[0].z != pos->z)
                travelYaw = ArcTan2Fixed(moved[0].x - pos->x, moved[0].z - pos->z);
            else
                travelYaw = previousYaw;
            travelYaw = (int16_t)(travelYaw - previousYaw);
            steer = (int16_t)(travelYaw - (int16_t)runtime->steeringAngle);
            if (steer > 182)
                steer = 182;
            else if (steer < -182)
                steer = -182;
            runtime->steeringAngle += steer;
            if (runtime->steeringAngle > 5461)
                runtime->steeringAngle = 5461;
            else if (runtime->steeringAngle < -5461)
                runtime->steeringAngle = -5461;
            roll = ((int32_t)((speed / 2.1979998f) * 65536.0f));
            if (reversing > 0)
                roll = -roll;
            runtime->yawVelocity += roll;
            if (reversing > 0)
                *yaw = ((int16_t)(*yaw + 0x8000));
            runtime->renderEuler.y = *yaw;
        } else {
            if (cycle->u10.bikeClearanceBlocked && ((int8_t)(runtime->clearanceCooldown)) > 0) {
                --runtime->clearanceCooldown;
                if (!runtime->clearanceCooldown)
                    cycle->u10.bikeClearanceBlocked = false;
            }
            cmRecalcAngleForPos(cycle, moveTarget);
            *steering = BikeSteering_PathOnly;
            if (reversing > 0)
                *yaw = ((int16_t)(*yaw + 0x8000));
        }
        ticking = true;
    }
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    frameMode = g_framePresentationPermission;
    if (frameMode >= 0)
        ScaleVehiclePositionForPal(pos, &startPosition, frameMode);
#endif
    runtime->angles.axis.yaw = *yaw;
    if (live && ((int8_t)(--cycle->mapProbePhase)) <= 0) {
        cycle->mapProbePhase = 15;
        pos->y = MapProbe_UpdateIntersectionStateAtPoint(pos);
    }
    runtime->pos = *pos;
    return ticking;
}

static void SyncVehiclePathEndState(MobjCycle *cycle, CycleMoveObjectRuntime *runtime, int32_t live) {
    if (runtime->moveObjectKind == 5u && ((int32_t)(cycle->reversePathFrames)) > 0)
        cycle->desiredPathYaw = ((int16_t)(cycle->desiredPathYaw + 0x8000));
    if (live)
        runtime->renderOpacity = cycle->obj ? cycle->obj->renderOpacity : 0.0f;
}

static void UpdateBikeClearanceBlockTimer(MobjCycle *cycle, CycleMoveObjectRuntime *runtime, const Vector3 *player, float speed, int16_t maximum) {
    bool check = true;
    if (runtime->moveObjectKind == 5 && cycle->steeringCollisionResult) {
        cycle->bikeClearanceTimer = 0;
        runtime->clearanceCooldown = 60;
        cycle->u10.bikeClearanceBlocked = 1;
        check = false;
    } else if (cycle->u8.cycleObjectId != SHEN_NAME_VALUE(cycle->moveConfig->obj_id)) {
        if (cycle->u8.cycleObjectId == cycle->cycleObjectIdCopy && SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == cycle->bikeClearanceOwner->u8.cycleObjectId &&
            cycle->bikeClearanceOwner->moveObjRuntime) {
            cycle->bikeClearanceTimer++;
            if (((int16_t)(cycle->bikeClearanceTimer)) > maximum) {
                cycle->bikeClearanceTimer = 0;
                if (((int16_t)(cycle->bikeClearanceOwner->bikeClearanceTimer)) > 0) {
                    runtime->clearanceCooldown = 60;
                    cycle->u10.bikeClearanceBlocked = 1;
                }
            }
            check = false;
        }
    }
    if (check) {
        if (cycle->u8.cycleObjectId == SHEN_NAME_VALUE(cycle->moveConfig->obj_id) && ((int8_t)(cycle->bikeSteeringState)) == BikeSteering_FrontBlocked) {
            cycle->bikeClearanceTimer = 0;
        } else if (speed > 0.001f) {
            cycle->bikeClearanceTimer = 0;
        } else {
            cycle->bikeClearanceTimer++;
            if (((float)(((int16_t)(cycle->bikeClearanceTimer)))) > 450.0f) {
                cycle->bikeClearanceTimer = 0;
                runtime->clearanceCooldown = 90;
                cycle->u10.bikeClearanceBlocked = 1;
            }
        }
    }
}

void InitBikePathRuntime(MobjCycle *cycle, const uint32_t *command) {
    Vector3 *const pos = &cycle->pos;
    const Vector2 *points;
    float dx;
    float dz;
    cycle->currentOpcode = ((CycleOpcode)(command[0]));
    cycle->activeAnimId = ((uint16_t)(command[1]));
    cycle->pathPointCount = ((uint16_t)(command[2]));
    cycle->pathPoints = ((Vector3 *)(command[3]));
    cycle->moveObjSpeedParam = BITS_TO_FLOAT(command[4]) * 0.009259259f;
    cycle->baseMoveSpeed = 0.0f;
    cycle->animMoveSpeedScale = 1.0f;
    cycle->bikeSteeringState = 0;
    cycle->moveTargetYaw = 0;
    points = ((const Vector2 *)(cycle->pathPoints));
    dx = pos->x - points[0].x;
    dz = pos->z - points[0].y;
    if (cycle->snapToPathStart || SHEN_FMA(dx, dx, dz * dz) > 100.0f) {
        cycle->pathPointIndex = 1;
        cycle->pathSegmentProgress = 1.0f;
        pos->x = points[0].x;
        pos->y = 100.0f;
        pos->z = points[0].y;
        pos->y = MapProbe_UpdateIntersectionStateAtPoint(pos);
    } else {
        cycle->pathPointIndex = 0;
        cycle->pathSegmentProgress = 0.0f;
    }
    cycle->desiredPathYaw = ArcTan2Fixed(cycle->pos.x - ((const Vector2 *)(cycle->pathPoints))[cycle->pathPointIndex].x,
                                         cycle->pos.z - ((const Vector2 *)(cycle->pathPoints))[cycle->pathPointIndex].y);
    cycle->u8.cycleObjectId = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
    cycle->cycleObjectIdCopy = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
    cycle->bikeClearanceOwner = cycle;
    cycle->bikeClearanceTimer = 0;
    cycle->u10.bikeClearanceBlocked = 0;
    cycle->lastMoveObjPos = *pos;
    cycle->lastMoveObjYaw = cycle->desiredPathYaw;
    cycle->steeringWaitFrames = 0;
    cycle->reversePathFrames = 0;
    cycle->u9.ryoBlockingCooldownFrames = 0;
    cycle->mapProbePhase = 0;
    if (cycle->modelState && cycle->moveConfig->cycleClassCode == 6) {
        float nearDistance = 6.0f;
        float farDistance = 60.0f;
        const uint32_t sound = GetCycleVehicleSound(4);
        if (sound != 0xffffffffU)
            Execute3DSoundCommand(sound, 4, pos, nearDistance, farDistance, 0xffffffffU);
    }
    if (cycle->modelState) {
        if (cycle->environmentSoundBanks[0] == -1)
            cycle->environmentSoundBanks[0] = GetBikeSoundsForArea(cycle);
    } else if (cycle->environmentSoundBanks[0] >= 0) {
        ReleaseEnvironmentAicaBank(cycle->environmentSoundBanks[0]);
        cycle->environmentSoundBanks[0] = -1;
    }
    cycle->environmentSoundBanks[1] = -1;
    cycle->u2.savedTransitionOpcode = 0;
}

static bool TickDriveRuntime(MobjCycle *cycle, const Vector3 *player, int32_t live) {
    float speed;
    Vector3 points[4];
    Vector3 *pointBase = points;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    Vector3 *pathTarget = &pointBase[2];
#else
    Vector3 *pathTarget;
#endif
    Vector3 delta;
    float nearest;
    int32_t previousYaw;
    BikeWaypointAdvanceResult status;
    Vector3 *p;
    Vector3 *moveTarget;
    int16_t *yaw;
    Vector3 *pos;
    int8_t *state;
    bool ticking;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    int32_t frameMode;
    Vector3 startPosition;
    int16_t startYaw;
    Vector3 *start;
    const Vector2 *adjacent;
#endif
#if defined(SHENMUE_S1_SHC)
    ((SteeringFlagBits *)&cycle->flags)->mapFacing = 0;
    if (cycle->moveConfig->cycleClassCode == 6u) {
        ((SteeringFlagBits *)&cycle->flags)->cycleActors = 0;
        ((SteeringFlagBits *)&cycle->flags)->moveObjects = 0;
    }
    if (cycle->pathPointIndex == 0 || cycle->moveConfig->cycleClassCode == 6u) {
        ((SteeringFlagBits *)&cycle->flags)->cycleActors = 0;
        ((SteeringFlagBits *)&cycle->flags)->moveObjects = 0;
    }
#else
    *((uint8_t *)&cycle->flags + 3) &= 0xbfU;
    if (cycle->moveConfig->cycleClassCode == 6u) {
        *((uint8_t *)&cycle->flags + 3) &= 0xfbU;
        *((uint8_t *)&cycle->flags + 3) &= 0xfdU;
    }
    if (cycle->pathPointIndex == 0 || cycle->moveConfig->cycleClassCode == 6u) {
        *((uint8_t *)&cycle->flags + 3) &= 0xfbU;
        *((uint8_t *)&cycle->flags + 3) &= 0xfdU;
    }
#endif
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_EU)
    pathTarget = &pointBase[2];
#endif
    moveTarget = &cycle->moveTargetPos;
    yaw = &cycle->desiredPathYaw;
    pos = &cycle->pos;
    state = (int8_t *)&cycle->bikeSteeringState;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    start = &startPosition;
    *start = *pos;
    startYaw = *yaw;
#endif
    if (live && *state == BikeSteering_PathOnly)
        AdjustDrivePathForClearance(cycle);
    speed = SnapshotVehicleMotion(cycle, live);
    if (cycle->environmentSoundBanks[0] >= 0)
        PerformBikeSoundUpdate(cycle, speed);
    UpdateBikeReverseAvoidance(cycle, speed, live, player);
    status = UpdateRotationBikeWaypointTarget(cycle, moveTarget, pathTarget, 0.25f, 364, 0, live);
    if (status == BikeWaypoint_ReachedStart)
        ticking = true;
    else if (status == BikeWaypoint_ReachedEnd) {
        if (cycle->environmentSoundBanks[0] >= 0) {
            ReleaseEnvironmentAicaBank(((uint32_t)(cycle->environmentSoundBanks[0])));
            cycle->environmentSoundBanks[0] = -1;
        }
        if (cycle->environmentSoundBanks[1] >= 0) {
            ReleaseEnvironmentAicaBank(((uint32_t)(cycle->environmentSoundBanks[1])));
            cycle->environmentSoundBanks[1] = -1;
        }
        ticking = false;
    } else {
        if (live) {
            *state = BikeSteering_ProbeActive;
            previousYaw = *yaw;
            if (cycle->baseMoveSpeed > 0.001f) {
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_EU)
                constexpr float epsilon = 1.1920929e-07f;
#endif
                p = &points[0];
                p->x = pos->x + SinFixed(*yaw);
                p->y = pos->y;
                p->z = pos->z + CosFixed(*yaw);
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_EU)
                points[1].x = pos->x;
                points[1].y = pos->y;
                points[1].z = pos->z;
#else
                points[1] = *pos;
#endif
                p = &points[3];
                if (!cycle->reversePathFrames) {
                    if (cycle->pathPointIndex + 1 >= ((int32_t)(cycle->pathPointCount))) {
                        p->x = pathTarget->x - SinFixed(*yaw);
                        p->z = pathTarget->z - CosFixed(*yaw);
                    } else {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
                        adjacent = &((const Vector2 *)(cycle->pathPoints))[cycle->pathPointIndex + 1];
                        p->x = adjacent->x;
                        p->z = adjacent->y;
#else
                        p->x = ((const Vector2 *)(cycle->pathPoints))[cycle->pathPointIndex + 1].x;
                        p->z = ((const Vector2 *)(cycle->pathPoints))[cycle->pathPointIndex + 1].y;
#endif
                    }
                } else if (cycle->pathPointIndex - 1 < 0) {
                    p->x = pathTarget->x - SinFixed(*yaw);
                    p->z = pathTarget->z - CosFixed(*yaw);
                } else {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
                    adjacent = &((const Vector2 *)(cycle->pathPoints))[cycle->pathPointIndex - 1];
                    p->x = adjacent->x;
                    p->z = adjacent->y;
#else
                    p->x = ((const Vector2 *)(cycle->pathPoints))[cycle->pathPointIndex - 1].x;
                    p->z = ((const Vector2 *)(cycle->pathPoints))[cycle->pathPointIndex - 1].y;
#endif
                }
                points[3].y = pos->y;
                UpdateAnimationCurvePoints(points);
                CalculateCubicPolynomial(pos, cycle->baseMoveSpeed, 0.0f);
                delta.x = points[1].x - pos->x;
                delta.z = points[1].z - pos->z;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
                if (!(1.1920929e-07f > SHEN_FABS(delta.x)) || !(1.1920929e-07f > SHEN_FABS(delta.z))) {
#else
                if (!(epsilon > SHEN_FABS(delta.x)) || !(epsilon > SHEN_FABS(delta.z))) {
#endif
                    int32_t turn;
                    *yaw = ArcTan2Fixed(delta.x, delta.z);
                    turn = (int16_t)(*yaw - previousYaw);
                    if ((turn < 0 ? -turn : turn) > 364)
                        *state = BikeSteering_SharpTurn;
                    if (turn > 364)
                        turn = 364;
                    else if (turn < -364)
                        turn = -364;
                    *yaw = previousYaw + turn;
                }
                if (!cycle->reversePathFrames && CheckClearanceAgainstRyoAndCycles(cycle, false)) {
                    *pos = points[1];
                    *yaw = previousYaw;
                }
            }
            PushUnitMatrix();
            MATRIX_CALL(RotateAroundY_Wrapper)(-*yaw);
            TranslateInverseVector(pos);
            if (!cycle->reversePathFrames) {
                if (cycle->moveConfig->cycleClassCode == 7u && CheckForwardSteeringClearance(cycle, player, 7.0f, &nearest)) {
                    *state = BikeSteering_FrontBlocked;
                    if (speed <= 0.001f) {
                        *pos = cycle->lastMoveObjPos;
                        *yaw = ((int16_t)(cycle->lastMoveObjYaw));
                        cycle->baseMoveSpeed = 0.0f;
                    }
                }
                if (CheckSteeringOverlap(cycle, &nearest, false)) {
                    if (speed <= 0.001f) {
                        *pos = cycle->lastMoveObjPos;
                        *yaw = ((int16_t)(cycle->lastMoveObjYaw));
                        cycle->baseMoveSpeed = 0.0f;
                        *state = BikeSteering_SideBlockedStop;
                    } else {
                        *state = BikeSteering_SideAvoidMoving;
                    }
                }
            } else if (CheckForwardSteeringClearance(cycle, player, 7.0f, &nearest) || CheckSteeringOverlap(cycle, &nearest, true)) {
                *pos = cycle->lastMoveObjPos;
                *yaw = ((int16_t)(((uint16_t)(cycle->lastMoveObjYaw)) + 0x8000));
                cycle->baseMoveSpeed = 0.0f;
            }
            MATRIX_CALL(Pop)(1);
            if (*state == BikeSteering_ProbeActive)
                *state = BikeSteering_Normal;
            cycle->u2.savedTransitionOpcode = 8 * ((int32_t)(((int16_t)(*yaw - previousYaw))));
            if (cycle->u2.savedTransitionOpcode > 5461)
                cycle->u2.savedTransitionOpcode = 5461;
            else if (cycle->u2.savedTransitionOpcode < -5461)
                cycle->u2.savedTransitionOpcode = -5461;
            if (cycle->obj) {
                CHAR_SetShadowMode(cycle->obj, 2);
                cycle->u3.vehicleShadowScale.x = cycle->steeringHalfDepth * 2.0f;
                cycle->u3.vehicleShadowScale.y = 0.0f;
                cycle->u3.vehicleShadowScale.z = cycle->steeringHalfWidth * 2.0f;
                CHAR_SetShadowScale(cycle->obj, &cycle->u3.vehicleShadowScale);
            }
        } else {
            cmRecalcAngleForPos(cycle, moveTarget);
            *state = BikeSteering_PathOnly;
        }
        ticking = true;
    }
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    frameMode = g_framePresentationPermission;
    if (frameMode >= 0) {
        int16_t turn;
        ScaleVehiclePositionForPal(pos, start, frameMode);
        turn = (int16_t)(*yaw - startYaw);
        if (turn > -910 && turn < 910) {
            const float scale = g_framePresentationPermission != 0 ? 1.1875f : 0.0625f;
            *yaw = (int16_t)(startYaw + (int32_t)(turn * scale));
        }
    }
#endif
    if (cycle->activeAnimId == 1u || ((int32_t)(cycle->reversePathFrames)) > 0)
        *yaw = ((int16_t)(*yaw + 0x8000));
    if (live && ((int8_t)(--cycle->mapProbePhase)) <= 0) {
        cycle->mapProbePhase = 15;
        pos->y = MapProbe_UpdateIntersectionStateAtPoint(pos);
    }
    return ticking;
}

void UpdateVehicleWheelNodes(MobjEntry *entry) {
    for (; entry; entry = entry->nextDormantProgram)
        if (entry->ctx->moveConfig->cycleClassCode > 3)
            UpdateVehicleWheels(entry->ctx);
}

static void UpdateVehicleWheels(MobjCycle *cycle) {
    int16_t roll;
    float distance;
    Mt5Object *model;
    Mt5Object *node;
    if (!cycle->obj)
        return;
    model = ((Mt5Object *)(cycle->obj->model));
    if (!model)
        return;
    if (((int16_t)(cycle->currentOpcode)) == CycleOpcode_DriveVehiclePath2D) {
        Vector3 direction;
        distance = VehicleTargetDirection(&(direction), &cycle->lastMoveObjPos, &cycle->pos);
    } else {
        distance = SnapshotVehicleMotion(cycle, true);
    }
    if (((int32_t)(cycle->reversePathFrames)) > 0)
        distance = -distance;
    roll = ((int16_t)(((int32_t)(distance / 0.29999998f * 10430.387f))));
    if (cycle->moveConfig->cycleClassCode == 6) {
        node = shenGetNodeByChildIdx(model, 182);
        if (node)
            node->rotation.x -= roll;
        node = shenGetNodeByChildIdx(model, 162);
        if (node) {
            node->rotation.x -= roll;
            node->rotation.y = cycle->motnCycleState;
        }
        node = shenGetNodeByChildIdx(model, 172);
        if (node) {
            node->rotation.x += roll;
            node->rotation.y = cycle->motnCycleState;
        }
    } else {
        node = shenGetNodeByChildIdx(model, 165);
        if (node)
            node->rotation.x -= roll;
        node = shenGetNodeByChildIdx(model, 163);
        if (node) {
            node->rotation.x -= roll;
            node->rotation.y = cycle->u2.savedTransitionOpcode;
        }
        node = shenGetNodeByChildIdx(model, 164);
        if (node) {
            node->rotation.x -= roll;
            node->rotation.y = cycle->u2.savedTransitionOpcode;
        }
    }
}

uint32_t BeginVehicleActiveState(MobjCycle *cycle, const uint32_t *command, int32_t replay) {

    const VehicleCommand *const args = (const VehicleCommand *)command;
    CycleMoveObjectRuntime *object = cycle->moveObjRuntime;
    if (object && object->moveObjectId == args->objectId) {
        if (cycle->obj) {
            Vector3i *rotation = &object->renderEuler;
            rotation->x = 0;
            rotation->y = cycle->desiredPathYaw;
            object->renderEuler.z = object->renderEuler.x;
            CHAR_SetWorldRotation(cycle->obj, rotation);
        }
        if (!args->active) {
            if (cycle->environmentSoundBanks[0] >= 0) {
                ReleaseEnvironmentAicaBank(cycle->environmentSoundBanks[0]);
                cycle->environmentSoundBanks[0] = -1;
            }
            ReleaseDynamicObject(object);
        } else {
            cycle->moveObjSpeedParam = 0.0f;
            object->areaId = SHEN_NAME_VALUE(cycle->areaID);
            if (replay) {
                object->pos.x = args->position.x;
                object->pos.y = 100.0f;
                object->pos.z = args->position.z;
                object->pos.y = MapProbe_UpdateIntersectionStateAtPoint(&object->pos);
                object->angles.axis.yaw = args->yaw;
                object->pathYaw = object->angles.axis.yaw;
                object->visibilityState = 2;
                BIKE_Init(cycle, object);
                if (cycle->environmentSoundBanks[0] >= 0) {
                    ReleaseEnvironmentAicaBank(cycle->environmentSoundBanks[0]);
                    cycle->environmentSoundBanks[0] = -1;
                }
                ParkDynamicObject(object);
            } else {
                cycle->u3.u2.vehicleTargetX = args->position.x;
                cycle->u3.u2.vehicleTargetZ = args->position.z;
                cycle->moveTargetYaw = (int16_t)args->yaw;
                return 1;
            }
        }
        cycle->moveObjRuntime = nullptr;
        return 0;
    }
    object = FindVehicleRuntime(SHEN_NAME_VALUE(cycle->moveConfig->obj_id), args->objectId);
#if defined(SHENMUE_S1_SHC)
    if (!args->active)
        goto deactivate;
#else
    if (!args->active) {
        if (object) {
            UnlinkParkedMoveObject(object);
            ReleaseDynamicObject(object);
        }
        return 0;
    }
#endif
    if (!object) {
        const BikeMoveObjectToken *offset;
        object = AllocateDynamicObject();
        if (!object)
            return 0;
        ParkDynamicObject(object);
        object->ownerObjectId = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
        object->moveObjectId = args->objectId;
        object->model = nullptr;
        object->token = GetForkliftLoadToken(cycle);
        object->auxModel = nullptr;
        cycle->moveObjSpeedParam = 0.0f;
        cycle->baseMoveSpeed = 0.0f;
        cycle->pathPoints = nullptr;
        cycle->pathPointCount = 0;
        cycle->pathPointIndex = 0;
        object->steeringAngle = 0;
        object->leanHistory[0] = 0;
        object->leanHistory[1] = 0;
        object->pathCurveDelta = 0;
        object->bikeBankAngle = 0;
        if (object->moveObjectId == SHEN_NAME4('B', 'I', 'K', 'E'))
            SetBikeWheelSpinForRider(cycle, object);
        object->yawVelocity = 0;
        object->angles.axis.slopeAngleX = 0;
        object->angles.axis.animLeanAngle = 0;
        object->u1.pathCurveBaseValue = 0;
        object->overrideTransform = nullptr;
        switch (object->moveObjectId) {
        case SHEN_NAME4('F', 'K', '0', '0'):
        case SHEN_NAME4('F', 'K', '0', '1'):
            object->moveObjectKind = 5;
            break;
        case SHEN_NAME4('H', 'D', 'C', 'A'):
        case SHEN_NAME4('T', 'O', 'M', 'C'):
            object->moveObjectKind = 4;
            break;
        case SHEN_NAME4('B', 'I', 'K', 'E'):
            object->moveObjectKind = 0;
            break;
        default:
            object->moveObjectKind = 1;
            break;
        }
        offset = GetBikeMoveObjectToken(cycle, object);
        switch (object->moveObjectKind) {
        case 4:
            object->tokenLocalOffset.x = 0.0f;
            object->tokenLocalOffset.y = 0.0f;
            object->tokenLocalOffset.z = 0.0f;
            break;
        case 5:
            object->tokenLocalOffset.x = 0.0f;
            object->tokenLocalOffset.y = 0.0f;
            object->tokenLocalOffset.z = -0.5f;
            break;
        default:
            object->tokenLocalOffset = offset->pos;
            break;
        }
    } else {
        object->activeFlag = 1;
    }
    object->areaId = SHEN_NAME_VALUE(cycle->areaID);
    object->pos.x = args->position.x;
    object->pos.y = 100.0f;
    object->pos.z = args->position.z;
    object->pos.y = MapProbe_UpdateIntersectionStateAtPoint(&object->pos);
    object->angles.axis.yaw = args->yaw;
    object->pathYaw = object->angles.axis.yaw;
    object->renderEuler.x = object->angles.axis.slopeAngleX;
    object->renderEuler.y = object->angles.axis.yaw;
    object->renderEuler.z = object->angles.axis.animLeanAngle;
    object->visibilityState = 2;
    object->pathStartX = object->pos.x;
    object->pathStartZ = object->pos.z;
    BIKE_Init(cycle, object);
#if defined(SHENMUE_S1_SHC)
    return 0;
deactivate:
    if (object) {
        UnlinkParkedMoveObject(object);
        ReleaseDynamicObject(object);
    }
#endif
    return 0;
}

static bool TickActiveVehicleRuntime(MobjCycle *cycle, const Vector3 *player, int32_t live) {
    Vector3 next;
    Vector3 points[4];
    register float observedSpeed;
    float speed;
    float distance;
    Vector3 *const nextPoint = &next;
    Vector3 *const curve = points;
    Vector3 *const target = &curve[2];
    CycleMoveObjectRuntime *const runtime = cycle->moveObjRuntime;
    Vector3 *moveTarget;
    Vector3 *pos;
    int16_t *yaw;
    if (!runtime)
        return false;
    if (live)
        runtime->renderOpacity = cycle->obj ? cycle->obj->renderOpacity : 0.0f;
    moveTarget = &cycle->moveTargetPos;
    cycle->bikeSteeringState = BikeSteering_Crawl;
    pos = &cycle->pos;
    yaw = &cycle->desiredPathYaw;
    observedSpeed = SnapshotVehicleMotion(cycle, live);
    speed = cycle->baseMoveSpeed;
    target->x = cycle->u3.u2.vehicleTargetX;
    target->y = pos->y;
    target->z = cycle->u3.u2.vehicleTargetZ;
    distance = VehicleTargetDirection(moveTarget, pos, target);
    if (distance < 1.0f || speed * 10.0f > distance) {
        if (distance > speed) {
            cmRecalcAngleForPos(cycle, moveTarget);
            pos->y = 100.0f;
            pos->y = MapProbe_UpdateIntersectionStateAtPoint(pos);
            runtime->pos = *pos;
            runtime->angles.axis.yaw = *yaw;
            runtime->angles.axis.animLeanAngle = 0;
            runtime->renderEuler.x = 0;
            runtime->renderEuler.y = *yaw;
            runtime->renderEuler.z = 0;
            return true;
        }
        pos->x = target->x;
        pos->y = 100.0f;
        pos->z = target->z;
        pos->y = MapProbe_UpdateIntersectionStateAtPoint(pos);
        *yaw = cycle->moveTargetYaw;
        runtime->pos = *pos;
        runtime->angles.axis.yaw = *yaw;
        runtime->angles.axis.animLeanAngle = 0;
        runtime->renderEuler.x = 0;
        runtime->renderEuler.y = *yaw;
        runtime->renderEuler.z = 0;
        runtime->pathYaw = *yaw;
        if (cycle->environmentSoundBanks[0] >= 0) {
            ReleaseEnvironmentAicaBank(((uint32_t)(cycle->environmentSoundBanks[0])));
            cycle->environmentSoundBanks[0] = -1;
        }
        return false;
    }
    if (live) {
        int16_t turn;
        curve[0].x = pos->x + SinFixed(*yaw);
        curve[0].y = pos->y;
        curve[0].z = pos->z + CosFixed(*yaw);
        curve[1] = *pos;
        curve[3].x = target->x - SinFixed(cycle->moveTargetYaw);
        curve[3].y = pos->y;
        curve[3].z = target->z - CosFixed(cycle->moveTargetYaw);
        UpdateAnimationCurvePoints(curve);
        CalculateCubicPolynomial(nextPoint, speed, 0.0f);
        turn = (int16_t)((int16_t)(ArcTan2Fixed(curve[0].x - pos->x, curve[0].z - pos->z) - *yaw) - (int16_t)runtime->steeringAngle);
        if (turn > 182)
            turn = 182;
        else if (turn < -182)
            turn = -182;
        runtime->steeringAngle += turn;
        runtime->yawVelocity += ((int32_t)((observedSpeed / 2.1979998f) * 65536.0f));
        if (runtime->steeringAngle > 5461)
            runtime->steeringAngle = 5461;
        else if (runtime->steeringAngle < -5461)
            runtime->steeringAngle = -5461;
        DoBikeAngles(cycle, runtime, speed);
        runtime->angles.axis.animLeanAngle = 0;
        turn = (int16_t)(ArcTan2Fixed(pos->x - nextPoint->x, pos->z - nextPoint->z) - *yaw);
        if (turn > 364)
            turn = 364;
        else if (turn < -364)
            turn = -364;
        *yaw += turn;
        *pos = *nextPoint;
        runtime->angles.axis.yaw = *yaw;
        runtime->renderEuler.x = runtime->angles.axis.slopeAngleX;
        runtime->renderEuler.y = *yaw;
        runtime->renderEuler.z = runtime->angles.axis.animLeanAngle;
        runtime->animOutput = 0;
    } else {
        pos->x = target->x;
        pos->z = target->z;
        *yaw = cycle->moveTargetYaw;
    }
    runtime->angles.axis.yaw = *yaw;
    pos->y = 100.0f;
    pos->y = MapProbe_UpdateIntersectionStateAtPoint(pos);
    runtime->pos = *pos;
    if (runtime->moveObjectKind != 5u)
        SetBikeMotionConstraintOwner(cycle);
    return true;
}

static void DoBikeAngles(MobjCycle *cycle, CycleMoveObjectRuntime *runtime, float speed) {
    if (!cycle->mot || runtime->moveObjectId != SHEN_NAME4('B', 'I', 'K', 'E'))
        return;
    if (cycle->activeAnimId == *((const uint32_t *)(&runtime->waitAnim))) {
        MOTI_SetPlaybackRate(cycle->mot, 1.0f);
        runtime->wheelSpin = 0;
    } else {
        MOTI_SetPlaybackRate(cycle->mot, speed / cycle->moveObjSpeedParam);
        runtime->wheelSpin = ((int32_t)(MOTI_GetCameraPresetMetric(cycle->mot) / cycle->mot->frameEnd * 65536.0f));
    }
    if (SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == SHEN_NAME4('S', 'O', 'B', 'A'))
        runtime->wheelSpin = ((int16_t)(((uint16_t)(runtime->wheelSpin)) + 0x8000U));
}

void SetBikeWheelSpinForRider(MobjCycle *cycle, CycleMoveObjectRuntime *runtime) {
    if (!cycle->moveConfig)
        return;
    if (cycle->moveConfig->obj_id == SHEN_NAME4('S', 'O', 'B', 'A'))
        runtime->wheelSpin = 0x8000;
    else
        runtime->wheelSpin = 0;
}

void PublishVisibleParkedMoveObjects() {
    CycleMoveObjectRuntime *object;
    for (object = g_parkedMoveObjects; object; object = object->next) {
        if (object->areaId == SHEN_NAME_VALUE(g_areaIdCopy)) {
            if (object->visibilityState == 2) {
                object->pos.y = GetBikeGroundOffset(object);
                --object->visibilityState;
            }
            if (MT5_TestPrimaryClipSphere(&object->pos, 2.0f) && COLS_TestWorldOcclusionSphere(&object->pos, 2.0f)) {
                ResolveVisibleBikeModels(object);
                if (object->model) {
                    object->renderOpacity = 1.0f;
                    object->visibleNext = g_visibleMoveObjects;
                    g_visibleMoveObjects = object;
                }
            }
        }
    }
}

static float GetBikeGroundOffset(const CycleMoveObjectRuntime *object) {
    float offset;
    if (object->moveObjectKind == 5) {
        offset = 0.0f;
    } else if (object->moveObjectId == SHEN_NAME4('H', 'A', 'L', '1')) {
        if (object->pos.x > 18.0f && object->pos.x < 21.0f && object->pos.z > 30.0f && object->pos.z < 33.0f)
            offset = 0.0f;
        else if (object->pos.x > 25.0f && object->pos.x < 28.0f && object->pos.z > 27.0f && object->pos.z < 29.0f)
            offset = 0.0f;
        else
            offset = 0.072f;
#if defined(SHENMUE_S1_SHC)
    } else if (object->moveObjectId == SHEN_NAME4('C', 'A', 'B', 'U')) {
        offset = 0.072f;
    } else if (object->moveObjectId == SHEN_NAME4('B', 'I', 'K', 'E')) {

        if (object->ownerObjectId == SHEN_NAME4('S', 'O', 'B', 'A'))
            offset = 0.0f;
        else
            offset = 0.0f;
    } else {
        offset = 0.0f;
#else
    } else {
        offset = object->moveObjectId == SHEN_NAME4('C', 'A', 'B', 'U') ? 0.072f : 0.0f;
#endif
    }
    return offset;
}

static void ResolveVisibleBikeModels(CycleMoveObjectRuntime *object) {
    Character *character;
    Mt5Object *node;
#if !defined(SHENMUE_S1_SHC)
    const MapControlData *control = (const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask);
#endif
    if (!object->model) {
#if defined(SHENMUE_S1_SHC)
        character = CHID_Find(((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->scenarioTask, object->moveObjectId);
#else
        character = CHID_Find(control->scenarioTask, object->moveObjectId);
#endif
        if (character) {
            void *const *modelSlot = &character->model;
            object->model = (Mt5Object *)*modelSlot;
            object->shadowOrAuxModel = character->shadowModel;
            node = shenGetNodeByChildIdx(object->model, 196);
            if (node) {
                object->u.modelAttachOffset.x = GetVehicleModelAttachOffset(object, 0);
                object->u.modelAttachOffset.y = GetVehicleModelAttachOffset(object, 1);
                object->u.modelAttachOffset.z = GetVehicleModelAttachOffset(object, 2);
            } else {
                object->u.modelAttachOffset.x = -100.0f;
                object->u.modelAttachOffset.y = -100.0f;
                object->u.modelAttachOffset.z = -100.0f;
            }
        }
    }
    if (object->moveObjectKind == 5 && object->token) {
        object->auxModel = nullptr;
#if defined(SHENMUE_S1_SHC)
        character = CHID_Find(((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->scenarioTask, object->token);
#else
        character = CHID_Find(control->scenarioTask, object->token);
#endif
        if (character) {
            void *const *modelSlot = &character->model;
            object->auxModel = (Mt5Object *)*modelSlot;
        }
    }
}

void AppendParkedVehicleSteeringVolumes() {
    CycleMoveObjectRuntime *object;
    for (object = g_parkedMoveObjects; object; object = object->next) {
        if (object->areaId == SHEN_NAME_VALUE(g_areaIdCopy)) {
            if (MT5_TestPrimaryClipSphere(&object->pos, 2.0f) && COLS_TestWorldOcclusionSphere(&object->pos, 2.0f) && object->model)
                AppendParkedVehicleSteeringVolume(object);
        }
    }
}

static void AppendParkedVehicleSteeringVolume(const CycleMoveObjectRuntime *object) {
    float halfWidth;
    float halfDepth;
    const Vector3 *position;
    Vector3 center;
    float backOffset = object->tokenLocalOffset.z;
    position = &object->pos;
    switch (object->moveObjectKind) {
#if defined(SHENMUE_S1_SHC)
    case 5:
        halfWidth = 1.5f;
        halfDepth = 0.7999999524f;
        break;
    case 4:
        halfWidth = 2.3999999f;
        halfDepth = 1.4f;
        break;
#else
    case 4:
        halfWidth = 2.3999999f;
        halfDepth = 1.4f;
        break;
    case 5:
        halfWidth = 1.5f;
        halfDepth = 0.7999999524f;
        break;
#endif
    default:
        if (object->moveObjectId == SHEN_NAME4('H', 'A', 'L', '0')) {
            halfWidth = 1.3f;
            halfDepth = 0.4749999643f;
            backOffset = object->tokenLocalOffset.z + -0.20000005f;
            center.x = object->pos.x - CosFixed(object->angles.axis.yaw) * 0.32499996f;
            center.y = object->pos.y;
            center.z = object->pos.z;
            position = &center;
        } else if (object->moveObjectId == SHEN_NAME4('H', 'A', 'L', '1')) {
            halfWidth = 1.0f;
            halfDepth = 0.45f;
            center.x = object->pos.x - CosFixed(object->angles.axis.yaw) * 0.25f;
            center.y = object->pos.y;
            center.z = object->pos.z + SinFixed(object->angles.axis.yaw) * 0.25f;
            position = &center;
        } else if (object->moveObjectId == SHEN_NAME4('B', 'I', 'K', 'E')) {
            halfWidth = 0.9f;
            halfDepth = 0.32f;
        } else if ((object->moveObjectId & 0xffffU) == (SHEN_NAME4('C', 'A', 'B', '0') & 0xffffffU)) {
            halfWidth = 1.0f;
            halfDepth = 0.45999998f;
        } else {
            halfWidth = 1.0f;
            halfDepth = 0.5f;
        }
        break;
    }
    AddDynamicTurnVolume(position, ((uint32_t)(object->angles.axis.yaw)), halfWidth, halfDepth, backOffset);
}

uint32_t BeginVehicleTargetApproach(MobjCycle *cycle, const CyclePositionAndYaw *target, const Vector3 *player, int32_t live) {
    Vector3 direction;
    float speed;
    float distance;
    uint32_t result;
    Vector3 *moveTarget = &cycle->moveTargetPos;
    Vector3 *dir = &direction;
    Vector3 *pos = &cycle->pos;
    ((uint8_t *)&cycle->flags)[3] &= 0xbfU;
    speed = cycle->baseMoveSpeed;
    moveTarget->x = target->position.x;
    moveTarget->y = target->position.y;
    moveTarget->z = target->position.z;
    cycle->moveTargetYaw = target->yaw;
    cycle->approachStartSpeed = speed;
    distance = VehicleTargetDirection(dir, pos, moveTarget);
    if (speed > distance) {
        FinishTargetApproachAndStopSounds(cycle);
        result = 0;
    } else {
        cycle->workFloat4C = distance;
#if defined(SHENMUE_S1_SHC)
        result = TickVehicleTargetApproach(cycle, player, live);
#else
        result = TickVehicleTargetApproach(cycle, live);
#endif
    }
    if (live && cycle->moveConfig->cycleClassCode == 6) {
        float minDistance = 6.0f;
        float maxDistance = 60.0f;
        uint32_t sound;
        sound = GetCycleVehicleSound(0);
        if (sound != 0xffffffffU)
            Execute3DSoundCommand(sound, 4, pos, minDistance, maxDistance, 0xffffffffU);
        sound = GetCycleVehicleSound(3);
        if (sound != 0xffffffffU)
            Execute3DSoundCommand(sound, 4, pos, minDistance, maxDistance, 0xffffffffU);
    }
    if (cycle->modelState) {
        if (cycle->environmentSoundBanks[0] == -1)
            cycle->environmentSoundBanks[0] = GetBikeSoundsForArea(cycle);
    } else if (cycle->environmentSoundBanks[0] >= 0) {
        ReleaseEnvironmentAicaBank(cycle->environmentSoundBanks[0]);
        cycle->environmentSoundBanks[0] = -1;
    }
    cycle->environmentSoundBanks[1] = -1;
    return result;
}

#if defined(SHENMUE_S1_SHC)
uint32_t TickVehicleTargetApproach(MobjCycle *cycle, const Vector3 *player, int32_t live) {
#else
uint32_t TickVehicleTargetApproach(MobjCycle *cycle, int32_t live) {
#endif
    Vector3 direction;
    Vector3 *dir = &direction;
    Vector3 *pos;
    float distance;
    float speed;
    int32_t turn;
    uint32_t result;
    Character *object;
    if (live) {
        ((uint8_t *)&cycle->flags)[3] &= 0xbfU;
        if (cycle->environmentSoundBanks[0] >= 0)
            PerformBikeSoundUpdate(cycle, cycle->baseMoveSpeed);
        pos = &cycle->pos;
        distance = VehicleTargetDirection(dir, &cycle->moveTargetPos, pos);
        speed = distance / cycle->workFloat4C;
        speed = cycle->approachStartSpeed * speed;
        if (!(speed > 0.0092592584f))
            speed = 0.0092592584f;
        if (speed > distance) {
            FinishTargetApproachAndStopSounds(cycle);
            result = 0;
        } else {
            float dx;
            float dz;
            cycle->baseMoveSpeed = speed;
            dx = speed * dir->x;
            pos->x += dx;
            dz = speed * dir->z;
            pos->z += dz;
            pos->y = MapProbe_UpdateIntersectionStateAtPoint(pos);
            turn = ((int16_t)(cycle->moveTargetYaw - cycle->desiredPathYaw));
            if (turn > 364)
                turn = 364;
            else if (turn < -364)
                turn = -364;
            cycle->desiredPathYaw = turn + cycle->desiredPathYaw;
            result = 1;
        }
        object = cycle->obj;
        if (object) {
            CHAR_SetWorldPosition(object, pos);
#if !defined(SHENMUE_S1_SHC)
            object = cycle->obj;
#endif
            CHAR_SetWorldYaw(object, cycle->desiredPathYaw);
        }
    } else {
        FinishTargetApproachAndStopSounds(cycle);
        result = 0;
    }
    return result;
}

void FinishTargetApproachAndStopSounds(MobjCycle *cycle) {
    cycle->pos.x = cycle->moveTargetPos.x;
    cycle->pos.y = cycle->moveTargetPos.y;
    cycle->pos.z = cycle->moveTargetPos.z;
    cycle->desiredPathYaw = cycle->moveTargetYaw;
    cycle->baseMoveSpeed = 0.0f;
    if (cycle->environmentSoundBanks[0] >= 0) {
        ReleaseEnvironmentAicaBank(cycle->environmentSoundBanks[0]);
        cycle->environmentSoundBanks[0] = -1;
    }
    if (cycle->environmentSoundBanks[1] >= 0) {
        ReleaseEnvironmentAicaBank(cycle->environmentSoundBanks[1]);
        cycle->environmentSoundBanks[1] = -1;
    }
}

int32_t GetBikeSoundsForArea(MobjCycle *cycle) {
    uint32_t token;
    int32_t result = -1;
    for (;;) {
        if (cycle->areaID != g_areaIdCopy)
            break;
        if (!cycle->moveObjRuntime) {
            result = GetBikeSoundCommand(3);
            break;
        }
        token = cycle->moveObjRuntime->moveObjectId;
        if (token == SHEN_NAME4('K', '0', '1', '3')) {
            result = GetBikeSoundCommand(6);
            break;
        }
        if (token == SHEN_NAME4('B', 'I', 'K', 'E')) {
            result = GetBikeSoundCommand(0);
            break;
        }
        token &= 0xffffffU;
        if (token == (SHEN_NAME4('C', 'A', 'B', '0') & 0xffffffU)) {
            result = GetBikeSoundCommand(1);
            break;
        }
        if (token == (SHEN_NAME4('F', 'K', '0', '0') & 0xffffffU)) {
            result = GetBikeSoundCommand(4);
            break;
        }
        if (token == (SHEN_NAME4('H', 'A', 'L', '0') & 0xffffffU))
            result = GetBikeSoundCommand(2);
        break;
    }
    return result;
}

uint32_t GetCycleVehicleSound(uint32_t index) {
    uint32_t sound = 0xffffffffU;
    const uint32_t *d000 = &cycleVehicleSoundSetD000.commands[index];
    const uint32_t *mfsy = &cycleVehicleSoundSetMFSY.commands[index];
    const uint32_t *jd00 = &cycleVehicleSoundSetJD00.commands[index];
    const uint32_t *ju00 = &cycleVehicleSoundSetJU00.commands[index];
    do {
        if (index < 5) {
            if (g_areaIdCopy == SHEN_NAME4('D', '0', '0', '0')) {
                sound = *d000;
                break;
            }
            if (g_areaIdCopy == SHEN_NAME4('M', 'F', 'S', 'Y')) {
                sound = *mfsy;
                break;
            }
            if (g_areaIdCopy == SHEN_NAME4('J', 'D', '0', '0')) {
                sound = *jd00;
                break;
            }
            if (g_areaIdCopy == SHEN_NAME4('J', 'U', '0', '0')) {
                sound = *ju00;
            }
        }
    } while (0);
    return sound;
}

int32_t GetBikeSoundCommand(uint32_t index) {
    int32_t result = -1;
    int32_t sound = -1;
    const int32_t *d000 = &cycleVehicleSoundSetD000.banks[index];
    const int32_t *mfsy = &cycleVehicleSoundSetMFSY.banks[index];
    const int32_t *jd00 = &cycleVehicleSoundSetJD00.banks[index];
    const int32_t *ju00 = &cycleVehicleSoundSetJU00.banks[index];
    do {
        if (index < 8) {
            if (g_areaIdCopy == SHEN_NAME4('D', '0', '0', '0')) {
                sound = *d000;
                break;
            }
            if (g_areaIdCopy == SHEN_NAME4('M', 'F', 'S', 'Y')) {
                sound = *mfsy;
                break;
            }
            if (g_areaIdCopy == SHEN_NAME4('J', 'D', '0', '0')) {
                sound = *jd00;
                break;
            }
            if (g_areaIdCopy == SHEN_NAME4('J', 'U', '0', '0')) {
                sound = *ju00;
            }
        }
    } while (0);
    if (sound != -1)
        result = ReserveEnvironmentAicaBank(((uint32_t)(sound)));
    return result;
}

void PerformBikeSoundUpdate(MobjCycle *cycle, float observedSpeed) {
    float minimum = 0.0f;
    float fade = 0.0f;
    uint32_t volume = 0;
#if defined(SHENMUE_S1_SHC)
    do {
        CycleMoveObjectRuntime *runtime;
        if (cycle->areaID != g_areaIdCopy)
            break;
        runtime = cycle->moveObjRuntime;
        if (!runtime) {
#else
    if (cycle->areaID == g_areaIdCopy) {
        if (!cycle->moveObjRuntime) {
#endif
            if (cycle->moveConfig->cycleClassCode == 6) {
                minimum = 10.0f;
                fade = 100.0f;
                volume = ((uint32_t)(((int32_t)((cycle->baseMoveSpeed / cycle->moveObjSpeedParam) * 64.0f))));
            } else {
                minimum = 8.0f;
                fade = cycle->dist + 3.0f;
                volume = 64;
            }
        } else {
#if defined(SHENMUE_S1_SHC)
            const uint32_t token = runtime->moveObjectId;
            if (token == SHEN_NAME4('K', '0', '1', '3')) {
#else
            const uint32_t token = cycle->moveObjRuntime->moveObjectId;
            if (token == SHEN_NAME4('K', '0', '1', '3') || (token & 0xffffffU) == (SHEN_NAME4('C', 'A', 'B', '0') & 0xffffffU)) {
#endif
                minimum = 3.0f;
                fade = cycle->dist + 1.0f;
                volume = 127;
            } else if (token == SHEN_NAME4('B', 'I', 'K', 'E')) {
                minimum = 2.0f;
                fade = cycle->dist;
#if defined(SHENMUE_S1_SHC)
                if (!(observedSpeed > 0.001f))
                    volume = 0;
                else
                    volume = 127;
            } else if ((token & 0xffffffU) == (SHEN_NAME4('C', 'A', 'B', '0') & 0xffffffU)) {
                minimum = 3.0f;
                fade = cycle->dist + 1.0f;
                volume = 127;
#else
                volume = observedSpeed > 0.001f ? 127U : 0U;
#endif
            } else if ((token & 0xffffffU) == (SHEN_NAME4('F', 'K', '0', '0') & 0xffffffU)) {
                minimum = 2.0f;
                fade = cycle->dist;
                volume = 127;
            } else if ((token & 0xffffffU) == (SHEN_NAME4('H', 'A', 'L', '0') & 0xffffffU)) {
                minimum = 4.0f;
                fade = cycle->dist + 2.0f;
                volume = 127;
            }
        }
#if defined(SHENMUE_S1_SHC)
    } while (0);
#else
    }
#endif
    Execute3DSoundCommand(0xffffffffU, ((uint32_t)(cycle->environmentSoundBanks[0])), &cycle->pos, minimum, fade, volume);
}

static bool CheckRyoFacingCycleBlockingBox(MobjCycle *cycle, const Vector3 *player) {
    Vector3 forward;
    Vector3 dir;
    Vector3 points[5];
    OrientedSteeringQuadParams quad;
    Vector3 *center;
    bool result;
    int32_t pointIndex;
#if defined(SHENMUE_S1_SHC)
    int32_t ryoYaw;
#else
    int16_t ryoYaw;
#endif
    int16_t yawDifference;
    float dx;
    float dz;
#if defined(SHENMUE_S1_SHC)
    float xSquared;
    float zSquared;
#endif
    float dot;
    float coneCosine;
    result = false;
    center = &points[4];
#if defined(SHENMUE_S1_SHC)
    do {
        if (!flmwIsForwardInputPressed())
            break;
        dx = player->x - cycle->pos.x;
        dz = player->z - cycle->pos.z;
        xSquared = dx * dx;
        zSquared = dz * dz;
        if (100.0f > xSquared + zSquared) {
#else
    if (g_flmwForwardInputPressed) {
        dx = player->x - cycle->pos.x;
        dz = player->z - cycle->pos.z;
        dx *= dx;
        dz *= dz;
        if (100.0f > dx + dz) {
#endif
            forward.x = -CalculateFixedSine(cycle->desiredPathYaw);
            forward.y = 0.0f;
            forward.z = -CalculateFixedCosine(cycle->desiredPathYaw);
            dir.x = player->x - cycle->pos.x;
            dir.y = 0.0f;
            dir.z = player->z - cycle->pos.z;
            if (!(1.1920929e-07f > SHEN_FABS(dir.x)) || !(1.1920929e-07f > SHEN_FABS(dir.z))) {
                njUnitVector(&dir);
                if (0.0f > SteeringDotXZ(&forward, &dir))
                    goto done;
            }
            ryoYaw = charaGetWorldYaw(((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo);
            yawDifference = ((int16_t)(cycle->desiredPathYaw - ryoYaw));
            if ((yawDifference < 0 ? -yawDifference : yawDifference) < 0x4000) {
                if (((int32_t)(cycle->reversePathFrames)) > 1)
                    cycle->reversePathFrames = cycle->steeringBlockedFrames;
            } else {
                quad.center = &cycle->pos;
                quad.yaw = cycle->desiredPathYaw;
                quad.half_width = cycle->steeringHalfWidth;
                quad.half_depth = cycle->steeringHalfDepth;
                quad.yaw_offset = GetMoveObjectCollisionOffset(cycle);
                quad.out_corners = points;
                ApplyRotationMatrix(&quad);
                center->x = cycle->pos.x;
                center->z = cycle->pos.z;
                coneCosine = CalculateFixedCosine(0x2000);
                forward.x = -CalculateFixedSine(ryoYaw);
                forward.y = 0.0f;
                forward.z = -CalculateFixedCosine(ryoYaw);
                dir.y = 0.0f;
                for (pointIndex = 0; pointIndex < 5; ++pointIndex) {
                    dir.x = points[pointIndex].x - player->x;
                    dir.z = points[pointIndex].z - player->z;
                    if (!(1.1920929e-07f > SHEN_FABS(dir.x)) || !(1.1920929e-07f > SHEN_FABS(dir.z))) {
                        njUnitVector(&dir);
                        dot = SteeringDotXZ(&forward, &dir);
                    } else {
                        dot = 1.0f;
                    }
                    if (dot > coneCosine) {
                        result = true;
                        break;
                    }
                }
            }
        }
#if defined(SHENMUE_S1_SHC)
    } while (0);
#else
    }
#endif
done:
    if (result)
        cycle->u9.ryoBlockingCooldownFrames = 30;
    else if (cycle->reversePathFrames == 0u)
        cycle->u9.ryoBlockingCooldownFrames = 0;
    return result;
}

static void UpdateBikeReverseAvoidance(MobjCycle *cycle, float observedSpeed, bool doForwardConeCheck, const Vector3 *player) {
    int32_t reverseCapable;
    int32_t forceWait;
    int32_t ryoBlocking;
    if (cycle->moveObjRuntime || cycle->moveConfig->cycleClassCode == 7u)
        reverseCapable = 1;
    else
        reverseCapable = 0;
    if (!cycle->steeringCollisionResult)
        forceWait = 0;
#if defined(SHENMUE_S1_SHC)
    else if (((SteeringFlagBits *)&cycle->steeringCollisionResult)->player == 1) {
#else
    else if (((cycle->steeringCollisionResult & 0x20000000U) != 0) == 1) {
#endif
        if (g_cyclePlayerCollision.halfDepth > 0.0f)
            forceWait = 0;
        else
            forceWait = 1;
    } else
        forceWait = 1;
    if (reverseCapable && doForwardConeCheck)
        ryoBlocking = CheckRyoFacingCycleBlockingBox(cycle, player);
    else
        ryoBlocking = 0;
    if (!cycle->moveObjRuntime && cycle->activeAnimId == 1u) {
        cycle->desiredPathYaw += -0x8000;
        cycle->reversePathFrames = 0;
        cycle->steeringWaitFrames = 0;
        cycle->u9.ryoBlockingCooldownFrames = 0;
    } else if (doForwardConeCheck && cycle->reversePathFrames == 0u && cycle->pathSegmentProgress > 0.0f) {
        if (((int32_t)(cycle->steeringWaitFrames)) == 15.0f ||
            ((int8_t)cycle->bikeSteeringState == BikeSteering_FrontBlocked && SHEN_FABS(observedSpeed) < 1.1920929e-07f) ||
            (reverseCapable && cycle->steeringCollisionResult != 0u) || ryoBlocking) {
            if (forceWait || ryoBlocking)
                cycle->steeringWaitFrames = 15;
            else
                ++cycle->steeringWaitFrames;
            if (!(15.0f > ((int32_t)(cycle->steeringWaitFrames)))) {
                cycle->steeringWaitFrames = 0;
                cycle->reversePathFrames = 1;
                if (SHEN_NAME_VALUE(g_areaIdCopy) == SHEN_NAME4('D', '0', '0', '0') || (!reverseCapable && SHEN_NAME_VALUE(g_areaIdCopy) == SHEN_NAME4('M', 'F', 'S', 'Y')))
                    cycle->steeringBlockedFrames = 15;
                else
                    cycle->steeringBlockedFrames = ((int32_t)(((int32_t)(RandomInt() & 0x1fu)) + 30.0f));
                cycle->desiredPathYaw += -0x8000;
                StepBikePathIndexBackward(cycle);
            }
        } else {
            cycle->steeringWaitFrames = 0;
        }
    } else {
        cycle->steeringWaitFrames = 0;
    }

    if (((int32_t)(cycle->reversePathFrames)) > 0) {
        if (((int8_t)(cycle->u9.ryoBlockingCooldownFrames)) > 0) {
            --cycle->u9.ryoBlockingCooldownFrames;
            observedSpeed = cycle->moveObjSpeedParam - cycle->baseMoveSpeed;
            observedSpeed *= 0.01f;
            observedSpeed = cycle->baseMoveSpeed + observedSpeed;
            if (((int32_t)(cycle->reversePathFrames)) > 1)
                cycle->reversePathFrames = 2;
        } else if (cycle->moveConfig->cycleClassCode == 7u) {
            const float frame = ((int32_t)(cycle->reversePathFrames));
            const float duration = ((int32_t)(cycle->steeringBlockedFrames));
            const float half = duration / 2.0f;
            if (frame <= half)
                observedSpeed = (frame / duration) * cycle->moveObjSpeedParam;
            else
                observedSpeed = ((duration - frame) / duration) * cycle->moveObjSpeedParam;
            observedSpeed *= 2.0f;
        } else if (doForwardConeCheck && ((int32_t)(cycle->reversePathFrames)) > 1) {
            float stopped;
            float current;
            float nearest;
            PushUnitMatrix();
            current = observedSpeed <= 0.001f ? 0.009259259f : observedSpeed;
            MATRIX_CALL(RotateAroundY_Wrapper)(-cycle->desiredPathYaw);
            TranslateInverseVector(&cycle->pos);
            stopped = 0.0f;
            if (!CheckForwardSteeringClearance(cycle, player, 4.5f, &nearest)) {
                if (!CheckSteeringOverlap(cycle, &nearest, false) || SHEN_NAME_VALUE(cycle->moveConfig->obj_id) == cycle->bikeClearanceOwner->u8.cycleObjectId) {
                    observedSpeed = stopped;
                } else {
                    observedSpeed = cycle->moveObjSpeedParam * ((nearest + 4.5f) / 3.5f);
                    if (observedSpeed > current)
                        observedSpeed = (observedSpeed - current) * 0.5f + current;
                    cycle->reversePathFrames = 2;
                }
            } else {
                observedSpeed = cycle->moveObjSpeedParam * ((nearest + 6.5f) / 5.5f);
                if (observedSpeed > current)
                    observedSpeed = (observedSpeed - current) * 0.5f + current;
                cycle->reversePathFrames = 2;
            }
            if (0.0f > observedSpeed)
                observedSpeed = stopped;
            MATRIX_CALL(Pop)(1);
        }
        cycle->baseMoveSpeed = observedSpeed;
        if (cycle->reversePathFrames != 1u)
            cycle->desiredPathYaw += -0x8000;
        ++cycle->reversePathFrames;
        if (!doForwardConeCheck || ((int32_t)(cycle->reversePathFrames)) >= ((int32_t)(cycle->steeringBlockedFrames))) {
            cycle->reversePathFrames = 0;
            cycle->steeringWaitFrames = 0;
            cycle->u9.ryoBlockingCooldownFrames = 0;
            cycle->desiredPathYaw += -0x8000;
            StepBikePathIndexForward(cycle);
        }
    }
}

static void StepBikePathIndexBackward(MobjCycle *cycle) {
    Vector3 forward;
    Vector3 delta;
    forward.x = -CalculateFixedSine(cycle->desiredPathYaw);
    forward.z = -CalculateFixedCosine(cycle->desiredPathYaw);
    delta.y = 0.0f;
    do {
        const Vector2 *point;
        --cycle->pathPointIndex;
        if (cycle->pathPointIndex < 0) {
            cycle->pathPointIndex = 0;
            return;
        }
        point = &((const Vector2 *)(cycle->pathPoints))[cycle->pathPointIndex];
        delta.x = point->x - cycle->pos.x;
        delta.z = point->y - cycle->pos.z;
        if (!(1.1920929e-07f > SHEN_FABS(delta.x)) || !(1.1920929e-07f > SHEN_FABS(delta.z)))
            njUnitVector(&delta);
    } while (!(SteeringDotXZ(&forward, &delta) > 0.0f));
}

static void StepBikePathIndexForward(MobjCycle *cycle) {
    Vector3 forward;
    Vector3 delta;
    forward.x = -CalculateFixedSine(cycle->desiredPathYaw);
    forward.z = -CalculateFixedCosine(cycle->desiredPathYaw);
    delta.y = 0.0f;
    do {
        const Vector2 *point;
        ++cycle->pathPointIndex;
        if (cycle->pathPointIndex >= ((uint16_t)(cycle->pathPointCount))) {
            cycle->pathPointIndex = cycle->pathPointCount - 1;
            return;
        }
        point = &((const Vector2 *)(cycle->pathPoints))[cycle->pathPointIndex];
        delta.x = point->x - cycle->pos.x;
        delta.z = point->y - cycle->pos.z;
        if (!(1.1920929e-07f > SHEN_FABS(delta.x)) || !(1.1920929e-07f > SHEN_FABS(delta.z)))
            njUnitVector(&delta);
    } while (!(SteeringDotXZ(&forward, &delta) > 0.0f));
}

uint32_t PrelightCycleMoveObject(register CycleMoveObjectRuntime *runtime) {
    MapSpotLightRenderRecord lights[kMapSpotLightCapacity];
    register MapSpotLightRenderRecord *active;
    register int32_t count;
    uint32_t prepared = 0;
    Matrix4x4_Push(nullptr);
    active = lights;
    count = BuildActiveSpotLightRenderParams_MapSpotLightRenderRecord(active);
    if (count) {
        TransformPrelightLights(active, count);
        if (runtime->model) {
            hmdlNormalizeNodeCommandHeaders(runtime->model);
            if (!runtime->overrideTransform)
                runtime->overrideTransform = hmdlAllocateAttachmentTables(runtime->model);
            TranslateVector(&runtime->pos);
            MATRIX_CALL(RotateAroundZ_Wrapper)(runtime->renderEuler.z);
            MATRIX_CALL(RotateAroundY_Wrapper)(runtime->renderEuler.y);
            {
                register const Vector3i *rotation = &runtime->renderEuler;
                MATRIX_CALL(RotateAroundX_Wrapper)(rotation->x);
            }
            hmdlPrelightSpotLights(runtime->model, active, count);
            prepared = 1;
        }
    }
    MATRIX_CALL(Pop)(1);
    return prepared;
}

void ClearCycleMoveObjectPrelight(CycleMoveObjectRuntime *runtime) {
    if (runtime->overrideTransform) {
        if (runtime->model)
            hmdlClearPrelitNodeFlags(runtime->model);
        HLib_FreeTaskDataDefault((TaskData *)runtime->overrideTransform);
        runtime->overrideTransform = nullptr;
    }
}

void HideVehicleNode(Character *character, int32_t kind) {
    Mt5Object *const node = shenGetNodeByChildIdx(*((Mt5Object **)(((uintptr_t)(character)) + offsetof(Character, model))), kind);
    if (node)
        node->mesh = nullptr;
}

static void AdjustDrivePathForClearance(MobjCycle *cycle) {
    const Vector2 *point;
    bool moved = false;
    do {
        if (!CheckClearanceAgainstRyoAndCycles(cycle, true) || !cycle->pathPointIndex)
            break;
        --cycle->pathPointIndex;
        point = &((const Vector2 *)(cycle->pathPoints))[cycle->pathPointIndex];
        cycle->pos.x = point->x;
        cycle->pos.z = point->y;
        point++;
        cycle->desiredPathYaw = ArcTan2Fixed(cycle->pos.x - point->x, cycle->pos.z - point->y);
        cycle->baseMoveSpeed = 0.0f;
        moved = true;
    } while (true);
    if (moved) {
        cycle->pos.y = 100.0f;
        cycle->pos.y = MapProbe_UpdateIntersectionStateAtPoint(&cycle->pos);
    }
}

static uint32_t GetForkliftLoadToken(MobjCycle *cycle) {
    uint32_t token;
    switch (cycle->moveConfig->obj_id) {
    case SHEN_NAME4('F', 'L', 'D', '1'):
        token = SHEN_NAME4('N', 'P', '0', '9');
        cycle->mapProbePhase = 1;
        break;
    case SHEN_NAME4('F', 'L', 'D', '2'):
        token = SHEN_NAME4('N', 'P', '1', '5');
        cycle->mapProbePhase = 2;
        break;
    case SHEN_NAME4('F', 'L', 'D', '9'):
        token = SHEN_NAME4('N', 'P', '3', '5');
        cycle->mapProbePhase = 4;
        break;
    case SHEN_NAME4('F', 'L', 'D', 'A'):
        token = SHEN_NAME4('N', 'P', '0', '7');
        cycle->mapProbePhase = 5;
        break;
    case SHEN_NAME4('F', 'L', 'D', '4'):
        token = SHEN_NAME4('N', 'P', '0', '8');
        cycle->mapProbePhase = 6;
        break;
    case SHEN_NAME4('F', 'L', 'D', '5'):
        token = SHEN_NAME4('N', 'P', '1', '6');
        cycle->mapProbePhase = 7;
        break;
    case SHEN_NAME4('F', 'L', 'D', '6'):
        token = SHEN_NAME4('N', 'P', '2', '5');
        cycle->mapProbePhase = 8;
        break;
    case SHEN_NAME4('F', 'L', 'D', '8'):
        token = SHEN_NAME4('N', 'P', '3', '2');
        cycle->mapProbePhase = 10;
        break;
    case SHEN_NAME4('F', 'L', 'D', 'B'):
        token = SHEN_NAME4('N', 'P', '4', '7');
        cycle->mapProbePhase = 11;
        break;
    case SHEN_NAME4('F', 'L', 'D', 'C'):
        token = SHEN_NAME4('N', 'P', '5', '1');
        cycle->mapProbePhase = 12;
        break;
    case SHEN_NAME4('F', 'L', 'D', 'D'):
        token = SHEN_NAME4('N', 'P', '6', '5');
        cycle->mapProbePhase = 13;
        break;
    case SHEN_NAME4('F', 'L', 'D', 'E'):
        token = SHEN_NAME4('N', 'P', '7', '6');
        cycle->mapProbePhase = 14;
        break;
    case SHEN_NAME4('F', 'L', 'D', 'G'):
        token = SHEN_NAME4('N', 'P', '9', '1');
        cycle->mapProbePhase = 0;
        break;
    case SHEN_NAME4('M', 'A', 'R', 'K'):
        token = SHEN_NAME4('N', 'P', '0', '6');
        cycle->mapProbePhase = 1;
        break;
    case SHEN_NAME4('T', 'A', 'K', 'E'):
        token = SHEN_NAME4('N', 'P', '0', '1');
        cycle->mapProbePhase = 2;
        break;
    case SHEN_NAME4('H', 'T', 'S', 'I'):
        token = SHEN_NAME4('N', 'P', '0', '2');
        cycle->mapProbePhase = 3;
        break;
    case SHEN_NAME4('T', 'Y', 'M', 'K'):
        token = SHEN_NAME4('N', 'P', '0', '3');
        cycle->mapProbePhase = 4;
        break;
    case SHEN_NAME4('Y', 'O', 'H', 'I'):
        token = SHEN_NAME4('N', 'P', '0', '4');
        cycle->mapProbePhase = 5;
        break;
    default:
        token = 0;
        cycle->mapProbePhase = 0;
        break;
    }
    return token;
}

#if !defined(SHENMUE_S1_SHC)
static void AdvanceClass6DoorCounter(MobjCycle *cycle, int32_t step, int32_t *counter, uint32_t flag) {
    *counter += (cycle->motnCycleYawDelta & flag) ? step : -step;
    if (*counter > 500)
        *counter = 500;
    else if (*counter < 0)
        *counter = 0;
}

static float Class6DoorBlend(int32_t counter) {
    return (1.0f - cos_fixed16(((uint16_t)(((int32_t)(((float)(counter)) * 65.535995f)))))) * 0.5f;
}
#endif

uint32_t TickBikeMoveObjectRuntime(MobjEntry *entry, const Vector3 *unused1, int32_t active) {
    return TickBikeRuntime(entry, unused1, active);
}

uint32_t TickForkliftMoveObject(MobjEntry *entry, const Vector3 *unused1, int32_t active) {
    return TickForkliftRuntime(entry, unused1, active);
}

uint32_t TickCycleVehiclePath(MobjCycle *cycle, const Vector3 *unused1, int32_t active) {
    return TickDriveRuntime(cycle, unused1, active);
}

uint32_t TickVehicleActiveState(MobjCycle *cycle, const Vector3 *player, int32_t active) {
    return TickActiveVehicleRuntime(cycle, player, active);
}

#endif
