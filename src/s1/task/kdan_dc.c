#include "shenmue_dc.h"
#define SEARCH_STATE_VALUE(name) name

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/kdan_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/scen/scen_dc.h"
#if SHENMUE_IS_S1
#include "s1/player_control_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_types_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/ui_state_retail_dc.h"
#endif
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#include <mathf.h>
#include <string.h>

#define KDAN_VECTOR3(name) Vector3_##name

extern double fabs(double);

#if SHENMUE_IS_S1
typedef struct KaidanSphere {
    Vector3 center;
    float radius;
} KaidanSphere;

typedef struct KaidanCycleFlagBits {
    uint32_t reserved31 : 1;
    uint32_t steerMapFacing : 1;
    uint32_t reserved29 : 1;
    uint32_t reserved28 : 1;
    uint32_t reserved27 : 1;
    uint32_t reserved0 : 27;
} KaidanCycleFlagBits;

static int32_t KaidanSpheresIntersect(const KaidanSphere *a, const KaidanSphere *b);
static void KaidanRotateAroundY(const Vector3 *offset, Vector3 *output, const Vector3 *origin, int32_t yaw);
Vector3 CameraStair_GetSelectedGuideCenter();
static int32_t KDAN_IsGuideOccupied(int32_t guide);
static int32_t KDAN_HasGuidePairConflict(int32_t guide);
#endif

#if SHENMUE_IS_S1
int32_t g_playerRawStairGuideEntryId = -1;
int32_t g_playerLatchedStairGuideEntryId = -1;
int32_t g_playerInStairPrivateVolume = 0;
int32_t g_playerStairGuidePairConflict = 0;


#endif

#if SHENMUE_IS_DEMO

int32_t CameraStair_QueryGuideCollision(ScenarioContext *context, uint32_t charaId, uint32_t guideCount, const CameraStairGuideEntry *guides,
    const CameraStairEventEntry *events, uint32_t maxYawDelta) {
    Vector3 position;
    int32_t yaw;
    uint32_t index;
    Character *const character = SCEN_FindCharacterByFunctionId(context, charaId);
    if (!character)
        return -1;

    CHAR_GetPosition(character, &position);
    yaw = charaGetWorldYaw(character);
    for (index = 0; index < guideCount; ++index) {
        Vector3 guidePosition;
        float halfWidth;
        const CameraStairGuideEntry *guide = &(guides[index]);
        if (position.y > guide->y + 0.39999998f || guide->y - 0.39999998f > position.y)
            continue;
        guidePosition.x = guide->x;
        guidePosition.y = guide->y;
        guidePosition.z = guide->z;
        halfWidth = (guide->flags & 0x100U) ? CameraStair_GetProbeHalfWidth(index, events) : 0.39999998f;
        if (CameraStair_IsPointNearGuide(&position, &guidePosition, yaw, halfWidth) &&
            Angle16_IsWithinMaxDelta(yaw, ((int32_t)(guide->yawAngle16)), ((int32_t)(maxYawDelta)))) {
            CAME_SetFollowRetractionLimit(0.5f);
            CAME_ClearReverseFollowView();
            return ((int32_t)(index));
        }
    }
    return -1;
}

#endif

#if SHENMUE_IS_S1
static bool npcKaidanYieldToRyo(MobjCycle *cycle, int32_t steeringActive);
static float cmGetRelativeMovementZFor(MobjCycle *cycle, int32_t steeringActive);
static bool npcKaidanIsStairBlocked(MobjCycle *cycle);
static bool npcUpdateMoKaidan(MobjCycle *cycle);
static uint32_t npcKaidanAdvanceStairSegment(MobjCycle *cycle, float distance);
static void ConvertAngles(MobjCycle *cycle, float distance);
static bool kaidanHasPathRemaining(MobjCycle *cycle, const CollisionPointQueryOutputs *outputs);
static float Vector3_SubtractInto(const Vector3 *from, const Vector3 *to);

#if defined(SHENMUE_S1_SHC)
void InitStairPath2D_MobjCycle(MobjCycle *cycle, const uint32_t *command, int32_t active) {
#else
void InitStairPath2D_MobjCycle(MobjCycle *cycle, const uint32_t *command) {
#endif
    MobjData *config = cycle->moveConfig;
    float distance;
    cycle->u2.stairPackedAnimIds = command[1];
    cycle->u3.u3.stairGuideEntryId = -1;
#if defined(SHENMUE_S1_SHC)
    cycle->u3.u3.stairCommandWork = *((const float *)(&command[4]));
#else
    memcpy(&cycle->u3.u3.stairCommandWork, &command[4], sizeof(cycle->u3.u3.stairCommandWork));
#endif
    cycle->u3.u3.stairStage = 0;
    cycle->u3.u3.stairProbeTravel = 0;
    cycle->motionBlendFrames = 5;
    cycle->pathSegmentProgress = 0;
    cycle->pathPointCount = ((uint16_t)(command[2]));
    cycle->pathPoints = ((Vector3 *)(command[3]));
    distance = Vector3_SubtractInto(&cycle->pos, &cycle->pathPoints[0]);
    if (config->obj_id == SHEN_NAME4('O', 'N', 'O', '_')) {
        if (cycle->u2.stairPackedAnimIds == 0x8099)
            cycle->u2.stairPackedAnimIds = 0x8194;
        if (cycle->u2.stairPackedAnimIds == 0x8091)
            cycle->u2.stairPackedAnimIds = 0x818f;
    }
    if (distance < 0.099999994f) {
        cycle->pos = cycle->pathPoints[0];
        cycle->pathPointIndex = 1;
    } else if (distance > 50) {
        cycle->currentOpcode = CycleOpcode_AdvanceScript;
        return;
    } else
        cycle->pathPointIndex = 0;
    cycle->activeAnimId = config->motionParamIds[8];
    cycle->pathMoveSpeed = 1.0f;
}

uint32_t TickStairPath(MobjCycle *cycle, int32_t steeringActive) {
    MobjData *const config = cycle->moveConfig;
    if (SHEN_NAME_VALUE(g_areaIdCopy) != SHEN_NAME_VALUE(cycle->areaID))
        return false;
    if (cycle->currentOpcode == CycleOpcode_RemoveCharacter)
        return false;
    if (((int16_t)(cycle->currentOpcode)) >= 0x3e)
        return false;
    if (steeringActive && charaHasBlockingTPMRequest(cycle->obj))
        return true;
    if (cycle->u3.u3.stairStage == 0) {
        cycle->activeAnimId = config->motionParamIds[0];
        cycle->u3.u3.stairStage = 1;
        return true;
    }
    if (cycle->u3.u3.stairStage == 1) {
        cycle->activeAnimId = config->motionParamIds[8];
        cycle->u3.u3.stairStage = 2;
        ConvertAngles(cycle, cmGetRelativeMovementZFor(cycle, steeringActive));
        return true;
    }
    if (npcKaidanYieldToRyo(cycle, steeringActive)) {
        if (cycle->activeAnimId != config->motionParamIds[0])
            cycle->activeAnimId = config->motionParamIds[0];
        return true;
    }
    KDAN_PruneStaleOccupancyEntries();
    if (npcKaidanIsStairBlocked(cycle)) {
        if (cycle->activeAnimId != config->motionParamIds[0])
            cycle->activeAnimId = config->motionParamIds[0];
        return true;
    }
    ((KaidanCycleFlagBits *)(&cycle->flags))->reserved31 = 0;
    switch (cycle->pathPointIndex) {
    case 0:
        break;
    case 1:
        ((KaidanCycleFlagBits *)(&cycle->flags))->steerMapFacing = 0;
        ((KaidanCycleFlagBits *)(&cycle->flags))->reserved29 = 0;
        ((KaidanCycleFlagBits *)(&cycle->flags))->reserved28 = 0;
        ((KaidanCycleFlagBits *)(&cycle->flags))->reserved27 = 0;
        break;
    default:
        ((KaidanCycleFlagBits *)(&cycle->flags))->reserved29 = 0;
        break;
    }
    if (npcUpdateMoKaidan(cycle)) {
        if (((uint16_t)(cycle->pathPointIndex)) < ((uint16_t)(cycle->pathPointCount)))
            cycle->activeAnimId = ((uint16_t)(cycle->u2.stairPackedAnimIds));
        if (cycle->u3.u3.stairGuideEntryId == -1) {
            KDAN_RemoveOccupancy(-1, config->obj_id);
            return false;
        }
    } else {
        cycle->activeAnimId = config->motionParamIds[8];
    }
    return npcKaidanAdvanceStairSegment(cycle, cmGetRelativeMovementZFor(cycle, steeringActive));
}

static bool npcKaidanYieldToRyo(MobjCycle *cycle, int32_t steeringActive) {
    int32_t ryoYaw;
    KaidanSphere ryoSphere;
    KaidanSphere self;
    KaidanSphere first;
    KaidanSphere second;
    Character *const ryo = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (cycle->pathPointIndex)
        return false;
    first.center = cycle->pathPoints[0];
    second.center = cycle->pathPoints[1];
    CHAR_GetPosition(ryo, &ryoSphere.center);
    self.center = cycle->pos;
    ryoYaw = charaGetWorldYaw(ryo);
    self.radius = 0.5f;
    ryoSphere.radius = 0.5f;
    if (ryoYaw - cycle->desiredPathYaw >= 0x4000 && ryoYaw - cycle->desiredPathYaw <= 0xc000 && !(cycle->u3.u3.stairProbeTravel > 0.59999997f) && KaidanSpheresIntersect(&ryoSphere, &self)) {
        Vector3 pushed = {0.0f, 0.0f, 0.0f};
        Vector3 offset = {0.0f, 0.0f, -0.03f};
        Vector3 *const result = &pushed;
        float previous = cycle->pathSegmentDistanceOrWork;
        KaidanRotateAroundY(&offset, result, &cycle->pos, ryoYaw);
        cycle->pos.x = result->x;
        cycle->pos.z = result->z;
        ConvertAngles(cycle, cmGetRelativeMovementZFor(cycle, steeringActive));
        cycle->u3.u3.stairProbeTravel += cycle->pathSegmentDistanceOrWork - previous;
        return true;
    }
    ryoSphere.radius = 1.5f;
    second.radius = 2.0f;
    first.radius = 2.0f;
    if (KaidanSpheresIntersect(&ryoSphere, &first)) {
        Vector3 toSelf;
        Vector3 toRyo;
        if (!ShouldRun())
            return true;
        toSelf.x = first.center.x - self.center.x;
        toSelf.y = first.center.y - self.center.y;
        toSelf.z = first.center.z - self.center.z;
        toRyo.x = first.center.x - ryoSphere.center.x;
        toRyo.y = first.center.y - ryoSphere.center.y;
        toRyo.z = first.center.z - ryoSphere.center.z;
        return toSelf.y * toSelf.y + toSelf.x * toSelf.x + toSelf.z * toSelf.z > toRyo.y * toRyo.y + toRyo.x * toRyo.x + toRyo.z * toRyo.z;
    }
    return KaidanSpheresIntersect(&ryoSphere, &second);
}

static float cmGetRelativeMovementZFor(MobjCycle *cycle, int32_t steeringActive) {
    if (steeringActive) {
        cycle->animMoveSpeedScale = CalculateCycleRootMotionSpeed(cycle);
        if (cycle->pathPointIndex == 1)
            cycle->animMoveSpeedScale *= 1.25f;
    }
    if (!steeringActive || !(cycle->animMoveSpeedScale > 0.0f))
        cycle->animMoveSpeedScale = cycle->pathPointIndex == 1 ? 0.018518517f : 0.041666665f;
    return cycle->animMoveSpeedScale * cycle->pathMoveSpeed;
}

static bool npcKaidanIsStairBlocked(MobjCycle *cycle) {
    int32_t guide;
    uint32_t holder;
    KaidanOccupancyEntry *entry;
    int32_t blocked;
    int32_t temporary;
    KaidanOccupancyEntry *volatile head;
    MobjData *config;
    entry = g_kaidanOccupancyHead;
    head = entry;
    config = cycle->moveConfig;
    guide = cycle->u3.u3.stairGuideEntryId;
    blocked = 0;
    if (entry->stairGuideEntryId != -1 && guide != -1) {
        holder = 0;
        for (; entry; entry = entry->activeNext) {
            int32_t pair;
            int32_t id;
            if (guide % 2 != 0)
                pair = -1;
            else
                pair = 1;
            id = entry->stairGuideEntryId;
            if (id == guide || id == guide + pair)
                holder = SHEN_NAME_VALUE(entry->charaId);
        }
        blocked = SHEN_NAME_VALUE(config->obj_id) == holder ? 0 : 1;
        temporary = g_temporaryKaidanId;
        if (g_playerStairGuidePairConflict) {
            for (entry = head; entry; entry = entry->activeNext) {
                const int32_t id = entry->stairGuideEntryId;
                if (id == temporary + 1)
                    holder = SHEN_NAME_VALUE(entry->charaId);
            }
            blocked = SHEN_NAME_VALUE(config->obj_id) == holder ? 0 : 1;
        }
        if (!blocked && g_playerKaidanGuideActive) {
            const uint32_t *const command = ((const uint32_t *)(cycle->cycleCommandPtr));
            int32_t pair;
            if (temporary % 2 != 0)
                pair = -1;
            else
                pair = 1;
            if (*command == CycleOpcode_FollowStairPath2D)
                pair = pair * 3;
            else if (g_playerInStairPrivateVolume)
                pair = 0;
            if (guide == temporary || guide == temporary + pair)
                blocked = 1;
        }
    }
    return blocked;
}

static bool npcUpdateMoKaidan(MobjCycle *cycle) {
    struct {
        int32_t reserved0;
        float height;
        int32_t reserved8;
        int32_t reservedC;
        int32_t direction;
        int32_t value8;
        int32_t guideEntryId;
    } result;
    CollisionPointQueryOutputs outputs;
    const uint32_t *volatile command;
    int32_t guide;
    outputs.value4 = &result.height;
    outputs.value8 = &result.value8;
    outputs.valueC = &result.direction;
    outputs.value10 = &result.guideEntryId;
    if (kaidanHasPathRemaining(cycle, &outputs)) {
        if ((0.0f > cycle->pathPoints[0].y - cycle->pathPoints[1].y ? 0 : 8) == result.direction) {
            command = ((const uint32_t *)(cycle->cycleCommandPtr));
            cycle->u3.u3.stairGuideEntryId = result.guideEntryId;
            guide = cycle->u3.u3.stairGuideEntryId;
            KDAN_AddOccupancy(guide, cycle);
            if (*command == CycleOpcode_FollowStairPath2D) {
                if (guide % 2 == 0)
                    guide += 2;
                else
                    guide -= 2;
                KDAN_AddOccupancy(guide, cycle);
            }
        }
        if (!cycle->pathPointIndex) {
            cycle->pathSegmentDistanceOrWork = Vector3_SubtractInto(&cycle->pos, &cycle->pathPoints[0]);
        }
    }
    if (cycle->pathPointIndex == 1)
        return 1;
    return 0;
}

static uint32_t npcKaidanAdvanceStairSegment(MobjCycle *cycle, float distance) {
    MobjData *config;
    const uint32_t *command;
    int32_t guide;
    int32_t rawGuide;
    float threshold;
    Vector3 *const position = &cycle->pos;
    Vector3 *const target = &cycle->moveTargetPos;
    threshold = distance;
    if (cycle->pathPointIndex == 0 || cycle->pathPointIndex == 1)
        threshold = 0.19999999f;
    if (cycle->pathSegmentDistanceOrWork > threshold) {
        ConvertAngles(cycle, distance);
        position->x -= target->x * distance;
        position->y -= target->y * distance;
        position->z -= target->z * distance;
        return true;
    }
    config = cycle->moveConfig;
    command = ((const uint32_t *)(cycle->cycleCommandPtr));
    guide = cycle->u3.u3.stairGuideEntryId;
    ++cycle->pathPointIndex;
    if (((uint16_t)(cycle->pathPointIndex)) < ((uint16_t)(cycle->pathPointCount))) {
        *position = cycle->pathPoints[0];
        ConvertAngles(cycle, distance);
        cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
        return true;
    }
    *position = cycle->pathPoints[1];
    cycle->pathSegmentDistanceOrWork = 0.0f;
    cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
    rawGuide = g_playerRawStairGuideEntryId;
    if (rawGuide != -1 && (guide == 25 || guide == 43) && guide == rawGuide + (rawGuide % 2 ? -1 : 1)) {
        cycle->pathPointIndex = 2;
        return true;
    }
    if (*command != CycleOpcode_FollowStairPath2D && rawGuide == guide) {
        Vector3 point = {0.0f, 0.0f, 0.0f};
        Vector3 offset = {0.0f, 0.0f, -0.5f};
        cycle->activeAnimId = config->motionParamIds[8];
        if (cycle->pathPointIndex == 2) {
            Vector3 *const end = &cycle->pathPoints[1];
            KaidanRotateAroundY(&offset, &point, end, cycle->desiredPathYaw);
            end->x = point.x;
            end->y = point.y;
            end->z = point.z;
            cycle->pathSegmentDistanceOrWork = 1.0f;
            cycle->pathPointIndex = 3;
            return true;
        }
    }
    cycle->pathMoveSpeed = config->motionRadiusTimingScalar;
    if (*command != CycleOpcode_FollowStairPath2D && cycle->u3.u3.stairGuideEntryId != 44)
        KDAN_RemoveOccupancy(-1, config->obj_id);
    cycle->u3.u3.stairGuideEntryId = -1;
    return false;
}

static void ConvertAngles(MobjCycle *cycle, float distance) {
    float length;
    float *const measured = &length;
    float absX;
    float absZ;
    const Vector3 *point;
    Vector3 *const position = &cycle->pos;
    Vector3 *const target = &cycle->moveTargetPos;
    if (((uint16_t)(cycle->pathPointIndex)) < ((uint16_t)(cycle->pathPointCount)))
        point = &cycle->pathPoints[cycle->pathPointIndex];
    else
        point = &cycle->pathPoints[1];
    target->x = position->x - point->x;
    target->y = position->y - point->y;
    target->z = position->z - point->z;
    absX = fabs(target->x);
    absZ = fabs(target->z);
    if (!(absX > 0.049999998f) && !(absZ > 0.049999998f)) {
        cycle->pathSegmentDistanceOrWork = 0.0f;
        target->x = 0.0f;
        target->y = 0.0f;
        target->z = 0.0f;
        *position = *point;
        return;
    }
    if (!(0.001f > SHEN_FABS(target->x)) || !(0.001f > SHEN_FABS(target->y)) || !(0.001f > SHEN_FABS(target->z))) {
        *measured = SHEN_NORMALIZE_PTR(target);
        cycle->pathSegmentDistanceOrWork = *measured;
    } else {
        cycle->pathSegmentDistanceOrWork = 0.0f;
    }
    if (!(0.001f > SHEN_FABS(target->x)) || !(0.001f > SHEN_FABS(target->z)))
        cycle->desiredPathYaw = ArcTan2Fixed(target->x, target->z);
    else
        cycle->pathSegmentDistanceOrWork = 0.0f;
}

static bool kaidanHasPathRemaining(MobjCycle *cycle, const CollisionPointQueryOutputs *outputs) {
    float distance;
    if (cycle->u3.u3.stairGuideEntryId == -1) {
        Vector3 world = {0.0f, 0.0f, 0.0f};
        Vector3 local = {0.0f, 0.0f, 0.0f};
        Vector3 *const worldPoint = &world;
        Vector3 *const localPoint = &local;
        for (distance = 0.0f;;) {
            localPoint->z = distance > 2.3999999f ? distance - 2.3999999f : -distance;
            KaidanRotateAroundY(localPoint, worldPoint, &cycle->pos, cycle->desiredPathYaw);
            if (CheckIsPointIntersectWith(worldPoint, outputs, SHEN_NAME_VALUE(STAIR_GUIDE_REGION)))
                return true;
            distance = distance + 0.29999998f;
            if (distance > 3.3f)
                break;
        }
    }
    return false;
}

Vector3 CameraStair_GetSelectedGuideCenter() {
    Vector3 center = {0.0f, 0.0f, 0.0f};
    register const Vector2 *origin;
    const Vector2 *edge;
    const Vector2 *volatile current;
    float centerX;
    float centerZ;
    const int32_t *const selected = COLS_ResolveSelectedCollisionFunction();
    if (*selected != CQ_Parallelogram)
        return center;
    origin = ((const Vector2 *)(selected + 1));
    edge = origin + 1;
    current = edge;
    centerX = (edge[0].x + edge[1].x) / 2.0f;
    centerZ = (edge[0].y + edge[1].y) / 2.0f;
    center.x = origin->x + centerX;
    center.z = -origin->y - centerZ;
    return center;
}

static float Vector3_SubtractInto(const Vector3 *from, const Vector3 *to) {
    Vector3 delta;
    float result;
    float *const r = &result;
    delta.x = from->x - to->x;
    delta.y = from->y - to->y;
    delta.z = from->z - to->z;
    if (!(0.001f > (SHEN_FABS(delta.x)) && 0.001f > (SHEN_FABS(delta.y)) && 0.001f > (SHEN_FABS(delta.z))))
        *r = SHEN_NORMALIZE_PTR(&delta);
    else
        *r = 0.0f;
    return *r;
}

void ApplyStairPathMotion(MobjCycle *cycle, int32_t mode, uint32_t node) {
    MotionInformationWork *const motion = cycle->mot;
    if (!motion)
        return;
    if (cycle->obj)
        MOTM_SetBudgeted(cycle->obj, mode);
    MOTI_SetPlaybackRate(motion, cycle->pathMoveSpeed);
    if (MOTI_GetCurrentAnimationId(motion) != cycle->activeAnimId) {
        motion->activeBasePoseAnimIndex = 7;
        freeTalkConv_SetMoveAndFacingConstraint(cycle->obj, &cycle->pos, cycle->desiredPathYaw, cycle->activeAnimId | ((node & 0x7fffU) << 16), 0,
            cycle->moveConfig->motionRadiusTimingScalar, 0, 0);
    }
}

static int32_t KaidanSpheresIntersect(const KaidanSphere *a, const KaidanSphere *b) {
    const float dx = a->center.x - b->center.x;
    const float dy = a->center.y - b->center.y;
    const float dz = a->center.z - b->center.z;
    const float radius = a->radius + b->radius;
    if (dy * dy + dx * dx + dz * dz > radius * radius)
        return 0;
    return 1;
}

static void KaidanRotateAroundY(const Vector3 *offset, Vector3 *output, const Vector3 *origin, int32_t yaw) {
    PushUnitMatrix();
    Matrix4x4_preTranslate(origin->x, origin->y, origin->z);
    Matrix4x4_RotateAroundY_Wrapper(yaw);
    Matrix4x4_TransformPoint(offset, output);
    Matrix4x4_Pop(1);
}

void KDAN_PruneStaleOccupancyEntries() {
    register KaidanOccupancyEntry *entry;
    for (entry = g_kaidanOccupancyHead; entry; entry = entry->activeNext) {
        if (entry->stairGuideEntryId != -1) {
            uint32_t occupancy = 0;
            MobjData *config;
            if (entry->cycle && (config = entry->cycle->moveConfig) && !(((uintptr_t)(config)) & 3U) && entry->cycle->cycleCommandPtr &&
                !(((uintptr_t)(entry->cycle->cycleCommandPtr)) & 3U) && entry->charaId == config->obj_id) {
                if (entry->cycle->currentOpcode == CycleOpcode_FollowStairPath2D)
                    occupancy = 1;
                if (*((const uint32_t *)(entry->cycle->cycleCommandPtr)) == CycleOpcode_FollowStairPath2D)
                    occupancy |= 2U;
                if (entry->stairGuideEntryId == 42 || entry->stairGuideEntryId == 44) {
                    Vector3 delta;
                    delta.x = entry->cycle->pos.x + 38.849998f;
                    delta.y = entry->cycle->pos.y + -3.95f;
                    delta.z = entry->cycle->pos.z + -39.0f;
                    if (4.0f > SHEN_FMA(delta.z, delta.z, SHEN_FMA(delta.x, delta.x, delta.y * delta.y)))
                        occupancy |= 4U;
                }
            }
            if (!occupancy) {
                if (entry == g_kaidanOccupancyHead) {
                    entry->activeNext->freeNext = nullptr;
                    g_kaidanOccupancyHead = entry->activeNext;
                } else {
                    entry->activeNext->freeNext = entry->freeNext;
                    entry->freeNext->activeNext = entry->activeNext;
                }
                entry->freeNext = g_kaidanFreeListHead;
                g_kaidanFreeListHead = entry;
            }
        }
    }
}

#endif

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

uint32_t CameraStair_BuildDynamicGuideFromSTIR(ScenarioContext *context, uint32_t charaId, CameraStairDynamicGuide *guide, int32_t maxAngle) {
    const int32_t *selected;
    Vector3 position;
    int32_t yaw;
    CollisionPointQueryOutputs outputs;
    const Vector2 *origin;
    const Vector2 *edge;
    const Vector2 *volatile current;
    float centerX;
    float centerZ;
    uint32_t result;
    Character *character;
    result = 0;
    character = SCEN_FindCharacterByFunctionId(context, charaId);
    if (!character)
        return 0;
    CHAR_GetPosition(character, &position);
    yaw = charaGetWorldYaw(character);
    outputs.value4 = &guide->entry.y;
    outputs.value8 = &guide->entry.stepCount;
    outputs.valueC = &guide->entry.flags;
    outputs.value10 = &guide->collisionValue10;
    if (CheckIsPointIntersectWith(&position, &outputs, SHEN_NAME_VALUE(STAIR_GUIDE_REGION))) {
        selected = COLS_ResolveSelectedCollisionFunction();
        if (*selected != CQ_Parallelogram)
            return 0;
        origin = ((const Vector2 *)(selected + 1));
        edge = origin + 1;
        current = edge;
        centerX = (edge[0].x + edge[1].x) / 2.0f;
        centerZ = (edge[0].y + edge[1].y) / 2.0f;
        guide->entry.x = origin->x + centerX;
        guide->entry.z = -origin->y - centerZ;
        edge = origin + 2;
        current = edge;
#if SHENMUE_IS_S1
        guide->entry.yawAngle16 = Shenmue_Atan2NegatedFixed(edge->x, -edge->y);
#else
        guide->entry.yawAngle16 = Shenmue_Atan2Fixed(edge->x, -edge->y);
#endif
        if (Angle16_IsWithinMaxDelta(yaw, ((int32_t)(guide->entry.yawAngle16)), maxAngle)) {
            CAME_SetFollowRetractionLimit(0.5f);
#if SHENMUE_IS_DEMO
            CAME_ClearReverseFollowView();
#endif
            result = 1;
        }
    }
    return result;
}

#endif
#if !SHENMUE_IS_DC || SHENMUE_IS_S1

int32_t CameraStair_QueryGuideCollision(ScenarioContext *context,
    uint32_t charaId, uint32_t guideCount, const CameraStairGuideEntry *guides, const CameraStairEventEntry *events, uint32_t maxYawDelta) {
    uint32_t index;
    Vector3 position;
    Vector3 guidePosition;
    int32_t yaw;
    int32_t result = -1;
    Character *const character = SCEN_FindCharacterByFunctionId(context, charaId);
    if (!character)
        return -1;
    CHAR_GetPosition(character, &position);
    yaw = charaGetWorldYaw(character);
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    if (!ShouldRun() || !((uint8_t)(UI_GetInputMode())) || ((uint8_t)(GetNotebookHelpOverrideActive())) || SRCH_ExecuteCommand(3) >= 0 ||
        SRCH_ExecuteCommand(6) != 0 || camCtrlGetState() > 0 || !((uint8_t)(UI_IsActionMenuInactive())) || SAVE_GetScreenFlag() ||
        !FILM_IsUncovered(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask) || SCNF_GetConversationBusyFlags()) {
        MAPCTRL_SetCollisionMaskBit(10, 1);
        return -1;
    }
    if (CheckIsPointIntersectWith(&position, nullptr, SHEN_NAME_VALUE(STAIR_PRIVATE_REGION))) {
        g_temporaryKaidanId = g_playerLatchedStairGuideEntryId;
        if (g_playerLatchedStairGuideEntryId == -1)
            g_temporaryKaidanId = 10;
        g_playerInStairPrivateVolume = 1;
        g_playerRawStairGuideEntryId = CheckSTIR_case(position, ((uint16_t)(yaw)));
    } else {
        g_playerRawStairGuideEntryId = g_temporaryKaidanId = CheckSTIR_case(position, ((uint16_t)(yaw)));
        g_playerInStairPrivateVolume = 0;
    }
    if (g_temporaryKaidanId == -1) {
        if (MAPCTRL_GetCollisionMask()[1] & 4U)
            MAPCTRL_SetCollisionMaskBit(10, 0);
        if (g_playerKaidanGuideActive)
            g_playerKaidanGuideActive = 0;
        return -1;
    }
    g_playerStairGuidePairConflict = 0;
    KDAN_PruneStaleOccupancyEntries();
    if (KDAN_IsGuideOccupied(g_temporaryKaidanId) && !g_playerKaidanGuideActive) {
        MAPCTRL_SetCollisionMaskBit(10, 1);
        return -1;
    }
    if (KDAN_HasGuidePairConflict(g_temporaryKaidanId) && g_playerKaidanGuideActive && g_playerInStairPrivateVolume) {
        MAPCTRL_SetCollisionMaskBit(10, 1);
        g_playerStairGuidePairConflict = 1;
        return -1;
    }
    MAPCTRL_SetCollisionMaskBit(10, 0);
    for (index = 0; index < guideCount; ++index, ++guides) {
        guidePosition.y = guides->y;
        if (position.y > guidePosition.y + 0.39999998f || guidePosition.y - 0.39999998f > position.y)
            continue;
        guidePosition.x = guides->x;
        guidePosition.z = guides->z;
        if (CameraStair_IsPointNearGuide(&position, &guidePosition, yaw,
                (guides->flags & 0x100U) ? CameraStair_GetProbeHalfWidth(index, events) : 0.39999998f) &&
            Angle16_IsWithinMaxDelta(yaw, ((int32_t)(guides->yawAngle16)), ((int32_t)(maxYawDelta)))) {
            CAME_SetFollowRetractionLimit(0.5f);
            result = ((int32_t)(index));
            break;
        }
    }
    if (result != -1) {
        g_playerLatchedStairGuideEntryId = g_temporaryKaidanId;
        g_playerKaidanGuideActive = 1;
    }
    return result;
}

int32_t CheckSTIR_case(SHEN_CREF(Vector3) position, uint16_t yaw) {
    Vector3 world = {0.0f, 0.0f, 0.0f};
    Vector3 local = {0.0f, 0.0f, 0.0f};
    CameraStairDynamicGuide guide;
    CollisionPointQueryOutputs outputs;
    float distance;
    int32_t result = -1;
    register Vector3 *const worldPoint = &world;
    CameraStairDynamicGuide *const hit = &guide;
    CollisionPointQueryOutputs *const query = &outputs;
    Vector3 *const localPoint = &local;
    query->value4 = &hit->entry.y;
    query->value8 = &hit->entry.stepCount;
    query->valueC = &hit->entry.flags;
    query->value10 = &hit->collisionValue10;
    for (distance = 0.0f;;) {
        localPoint->z = distance > 1.5f ? distance + -1.5f : -distance;
        KaidanRotateAroundY(localPoint, worldPoint, &position, yaw);
        if (CheckIsPointIntersectWith(worldPoint, query, SHEN_NAME_VALUE(STAIR_GUIDE_REGION))) {
            *worldPoint = CameraStair_GetSelectedGuideCenter();
            worldPoint->y = hit->entry.y;
            result = ((int32_t)(hit->collisionValue10));
            break;
        }
        distance = distance + 0.29999999f;
        if (distance > 2.6999999f)
            break;
    }
    if (result == -1) {
        localPoint->z = 0.0f;
        for (distance = 0.0f;;) {
            if (distance > 1.5f)
                localPoint->x = distance + -1.5f;
            else
                localPoint->x = -distance;
            KaidanRotateAroundY(localPoint, worldPoint, &position, yaw);
            if (CheckIsPointIntersectWith(worldPoint, query, SHEN_NAME_VALUE(STAIR_GUIDE_REGION))) {
                *worldPoint = CameraStair_GetSelectedGuideCenter();
                worldPoint->y = hit->entry.y;
                result = ((int32_t)(hit->collisionValue10));
                break;
            }
            distance = distance + 0.29999999f;
            if (distance > 3.0f)
                break;
        }
    }
    return result;
}

static int32_t KDAN_IsGuideOccupied(int32_t guide) {
    KaidanOccupancyEntry *entry;
    for (entry = g_kaidanOccupancyHead; entry; entry = entry->activeNext) {
        const int32_t pair = guide % 2 ? -1 : 1;
        if (entry->stairGuideEntryId == guide || entry->stairGuideEntryId == guide + pair)
            return 1;
    }
    return 0;
}

static int32_t KDAN_HasGuidePairConflict(int32_t guide) {
    KaidanOccupancyEntry *entry;
    int32_t conflict = 0;
    for (entry = g_kaidanOccupancyHead; entry; entry = entry->activeNext) {
        if (!(guide % 2) && entry->stairGuideEntryId == guide + 1)
            conflict = SHEN_NAME_VALUE(entry->charaId) != SHEN_NAME_VALUE(entry->activeNext->charaId);
    }
    return conflict;
}

#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

float CameraStair_GetProbeHalfWidth(uint32_t guideIndex, const CameraStairEventEntry *events) {
    while (events->kind != 3) {
        if (!events->kind && events->guideIndex == guideIndex)
            return events->probeHalfWidth;
        ++events;
    }
    return 0.39999998f;
}

bool CameraStair_IsPointNearGuide(const Vector3 *position, const Vector3 *guide, int32_t yaw, float halfWidth) {
    Vector3 delta;
    float sine;
    float cosine;
    float localZ;
    float localX;
    int32_t result = 0;
    sine = SinFixed(yaw);
    cosine = CosFixed(yaw);
    delta.x = position->x - guide->x;
    delta.y = position->y;
    delta.z = position->z - guide->z;
    localX = cosine * delta.x - sine * delta.z;
    localZ = cosine * delta.z + sine * delta.x;
    if (halfWidth > localX && localX > -halfWidth && 0.6f > localZ && localZ > -0.6f)
        result = 1;
    return result;
}

bool Angle16_IsWithinMaxDelta(int32_t angle, int32_t otherAngle, int32_t maxAngle) {
    int iVar1;
    if (angle < otherAngle) {
        iVar1 = otherAngle - angle;
    }
    else {
        iVar1 = angle - otherAngle;
    }
    if ((maxAngle <= iVar1) &&
          (iVar1 <= (int)((int)(((360.0 - (float)maxAngle / 182.04443359375) * 8192.0) / 45.0) & 0xffffU))) {
        return 0;
    }
    return 1;
}

float CameraStair_ApplyGuideFacingCorrection(ScenarioContext *context, uint32_t charaId, register uint32_t guideIndex, const CameraStairGuideEntry *guides) {
    Vector3 position;
    Vector3 point;
    Vector3i rotation = {0, 0, 0};
    Vector3i *const angles = &rotation;
    float sine;
    float cosine;
    int32_t directionAngle;
    float direction;
    float guideDegrees;
    float difference;
    float wrapped;
    float delta;
    Character *const character = SCEN_FindCharacterByFunctionId(context, charaId);
    if (!character)
        return 0.0f;
    CHAR_GetPosition(character, &position);
    guides += guideIndex;
    point.z = -(((float)(((uint32_t)(guides->stepCount)))) * 0.3f);
    sine = SinFixed(((int32_t)(guides->yawAngle16)));
    cosine = CosFixed(((int32_t)(guides->yawAngle16)));
    point.x = guides->x + sine * point.z;
    point.z = guides->z + point.z * cosine;
#if SHENMUE_IS_S1
    directionAngle = Shenmue_Atan2NegatedFixed(point.x - position.x, point.z - position.z);
#else
    directionAngle = ((uint16_t)(Shenmue_Atan2Fixed(point.x - position.x, point.z - position.z)));
#endif
    direction = ((float)(directionAngle)) / (65536.0f / 360.0f);
    guideDegrees = ((float)(((int32_t)(guides->yawAngle16)))) / (65536.0f / 360.0f);
    difference = direction - guideDegrees;
    if (direction > guideDegrees) {
        if (difference > 180.0f)
            wrapped = direction - guideDegrees + 360.0f;
        else
            wrapped = direction - guideDegrees;
    } else if (guideDegrees - direction > 180.0f) {
        wrapped = difference + 360.0f;
    } else {
        wrapped = difference;
    }
    if (wrapped >= 360.0f)
        delta = wrapped + -360.0f;
    else
        delta = wrapped;
    if (-5.0f > delta)
        delta = -5.0f;
    else if (delta > 180.0f) {
        if (355.0f > delta)
            delta = -5.0f;
    } else if (delta > 5.0f) {
        delta = 5.0f;
    }
    angles->y = ((int32_t)((guideDegrees + delta) * 8192.0f / 45.0f)) & 0xffff;
    CHAR_SetWorldRotation(character, angles);
    return delta;
}

#endif
