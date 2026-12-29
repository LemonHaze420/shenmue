#include "shenmue_dc.h"
#include "s1/line_walk_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "platform/dc/sdk_dc.h"
#include "common/math_dc.h"
#include <mathf.h>

#if defined(SHENMUE_S1_SHC)
extern double fabs(double);
#endif

#define lineWalkComponent SHEN_NAME_VALUE(COMPONENT_LNWK)
#if SHENMUE_IS_S1
typedef MotionInformationWork LineWalkMotion;
#if defined(SHENMUE_S1_SHC)
int32_t MOTI_GetPendingAnimationId(MotionInformationWork *motion);
#endif
#else
typedef MotionInformationPrefix LineWalkMotion;
#endif

void CCOW_GetExtents(Character *character, Vector3 *extents);

#if defined(SHENMUE_S1_SHC)
#pragma inline(LNWK_PromoteCharacter)
#endif
void LNWK_PromoteCharacter(Character *character) {
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
}

int32_t LNWK_Heading(const Vector2 *from, const Vector2 *to) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    return Shenmue_Atan2NegatedFixed(to->x - from->x, to->y - from->y);
#elif defined(SHENMUE_S1_SHC)
    return Shenmue_Atan2Fixed(to->x - from->x, to->y - from->y);
#else
    return ArcTan2Fixed(-(to->x - from->x), -(to->y - from->y));
#endif
}

float LNWK_Distance(const Vector2 *first, const Vector2 *second) {
    Vector2 delta;
    delta.x = first->x - second->x;
    delta.y = first->y - second->y;
    return SHEN_SQRT(SHEN_FMA(delta.x, delta.x, delta.y * delta.y));
}

static float EvaluateQuadratic(float squared, float linear, float constant, float t) {
    return SHEN_FMA(t, SHEN_FMA(t, squared, linear), constant);
}

bool LNWK_AngleBetween(int32_t start, int32_t end, uint16_t angle) {
    int32_t value;
    if (start < end) {
        value = ((int32_t)(angle)) - 0x10000;
        while (value < start)
            value += 0x10000;
        return start < value && value < end;
    }
    value = ((int32_t)(angle)) + 0x10000;
    while (start < value)
        value -= 0x10000;
    return start > value && value > end;
}

static LineWalkMotion *FindMotion(Character *character) {
    return MOTM_HasComponent(character) ? MOTN_getMOTM(character) : nullptr;
}

static uint32_t MotionReady(Character *character) {
    LineWalkMotion *const motion = FindMotion(character);
    if (!CHAR_HasMotionFlags(character, 5))
        return 1;
    return MOTI_IsAnimationComplete(motion);
}

void LNWK_NoOp_0(void) {
}

static void SetInitialState(Character *character, LineWalkControl *work) {
    const uint16_t type = ((uint16_t)(work->paths[work->segmentIndex].type));
    if (type == 0) {
        work->state = 1;
    } else if (type == 5) {
        work->state = 3;
    } else {
        if (type != 3) {
            volatile uint32_t promoted;
            promoted = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        }
        work->state = 5;
        work->command = -1;
    }
}

static void UpdateMode(Character *character, LineWalkControl *work, int32_t yaw) {
    bool hasTurn;
    int32_t ready;
    uint16_t difference;
    uint16_t sector;
    LineWalkMotion *const motion = FindMotion(character);
    hasTurn = motion && work->turnAnimationTable;
    ready = motion ? MotionReady(character) : 1;
    switch (work->motionMode) {
    case 0:
        work->motionMode = 2;
        return;
    case 2:
        if (ready)
            work->motionMode = 1;
        return;
    case 1:
    case 3:
        break;
    default:
        LNWK_PromoteCharacter(character);
        break;
    }
    difference = ((uint16_t)(CHAR_GetLocalYaw(character) - work->yawBase - yaw));
    sector = ((uint16_t)(0xf000U - difference));
    work->turnAnimationIndex = ((uint8_t)((sector >> 13) & 7U));
    if (work->motionMode != 1 && work->motionMode != 3)
        LNWK_PromoteCharacter(character);
    work->motionMode = work->turnAnimationIndex == 7 || !hasTurn ? 3 : 0;
}

static void ApplyRootMotion(Character *character) {
    Vector3 accumulated;
    Vector3 displacement = SHEN_ZERO;
    LineWalkMotion *const motion = FindMotion(character);
    if (motion)
        MOTI_GetRootDisplacement(motion, &displacement);
    else
        LNWK_PromoteCharacter(character);

    CHAR_GetAccumulatedDisplacement(character, &accumulated);
    accumulated.x = accumulated.x + displacement.x;
    accumulated.y = accumulated.y + displacement.y;
    accumulated.z = accumulated.z + displacement.z;
    CHAR_SetAccumulatedDisplacement(character, &accumulated);
}

static void ApplyTurn(Character *character, LineWalkControl *work, int32_t yaw) {
    LineWalkMotion *const motion = FindMotion(character);
    if (motion)
        MOTI_SetPendingAnimation(motion, work->turnAnimationTable[work->turnAnimationIndex]);
    else
        LNWK_PromoteCharacter(character);
    work->yawOffset = yaw;
}

static void ApplyAnimation(Character *character, LineWalkControl *work) {
    LineWalkMotion *const motion = FindMotion(character);
    if (motion)
        MOTI_SetPendingAnimation(motion, work->animationState);
    if (!(work->flags & 2U))
        CHAR_SetLocalYaw(character, work->yawOffset + work->yawBase);
}

static void ApplySmoothedMotion(Character *character, LineWalkControl *work, int32_t yaw, float step) {
    Vector3 displacement = SHEN_ZERO;
    const float walkSpeed = 5.0f;
    const int32_t relativeYaw = CHAR_GetLocalYaw(character) - work->yawBase;
    const int32_t difference = ((int16_t)(yaw - relativeYaw));
    int32_t heading;
    if (!(work->flags & 2U) && (difference < 0 ? -difference : difference) > work->yawLimit) {
        heading = relativeYaw + (difference < 0 ? -work->yawLimit : work->yawLimit);
    } else {
        heading = yaw;
        if ((work->state == 3 || work->state == 4) && walkSpeed > work->motion.z)
            step = step * (work->motion.y / walkSpeed);
        displacement.x = CalculateFixedSine(((uint32_t)(heading))) * step;
        displacement.z = CalculateFixedCosine(((uint32_t)(heading))) * step;
    }
    CHAR_SetAccumulatedDisplacement(character, &displacement);
    if (!(work->flags & 2U))
        CHAR_SetLocalYaw(character, heading + work->yawBase);
}

void LNWK_ApplyMotion(Character *character, LineWalkControl *work, int32_t yaw, float step) {
    UpdateMode(character, work, yaw);
    switch (work->motionMode) {
    case 0:
        ApplyTurn(character, work, yaw);
        break;
    case 1:
        ApplyAnimation(character, work);
        break;
    case 2:
        ApplyRootMotion(character);
        break;
    case 3:
        ApplySmoothedMotion(character, work, yaw, step);
        break;
    default:
        LNWK_PromoteCharacter(character);
        ApplySmoothedMotion(character, work, yaw, step);
        break;
    }
}

LineWalkPathNode *LNWK_GetPathNode(LineWalkControl *work, int32_t index) {
    return &work->paths[index % work->segmentCount];
}

static float LNWK_GetPathRadius(LineWalkControl *work, int32_t index) {
    return work->paths[index % work->segmentCount].radius;
}

static void LNWK_UpdatePosition(Character *character, LineWalkControl *work) {
    Vector3 position;
    CHAR_GetLocalPosition(character, &position);
    work->position.x = position.x;
    work->position.y = position.z;
}

bool LNWK_AdvanceCorner(Character *character, LineWalkControl *work) {
    const LineWalkPathNode *next;
    Vector2 point;
    float remaining;
    if (!(work->constraint.radius > 0.0f))
        return true;
    next = LNWK_GetPathNode(work, work->segmentIndex + 1);
    point.x = next->x;
    point.y = next->z;
    remaining = LNWK_Distance(&work->position, &point);
    return LNWK_Distance(&point, &work->constraint.end) + work->motion.x > remaining;
}

static bool LNWK_AdvanceDetourCorner(Character *character, LineWalkControl *work) {
    return LNWK_AdvanceCorner(character, work);
}

bool LNWK_EnterCorner(Character *character, LineWalkControl *work) {
    float radius;
    float distance;
    const uint16_t type = ((uint16_t)(LNWK_GetPathNode(work, work->segmentIndex + 1)->type));
    if (type != 0 && type != 3 && type != 5) {
        LNWK_PromoteCharacter(character);
        LNWK_GetPathNode(work, work->segmentIndex + 1);
    }
    radius = LNWK_GetPathNode(work, work->segmentIndex)->radius;
    distance = work->motion.x > radius ? work->motion.x : LNWK_GetPathRadius(work, work->segmentIndex);
    return distance > LNWK_Distance(&work->position, &work->constraint.end);
}

static bool LNWK_EnterDetourCorner(Character *character, LineWalkControl *work) {
    return LNWK_EnterCorner(character, work);
}

void LNWK_SetupNextSegment(Character *character, LineWalkControl *work) {
    LineWalkPathNode *start;
    const uint16_t type = ((uint16_t)(LNWK_GetPathNode(work, work->segmentIndex)->type));
    if (type == 5) {
        work->state = 3;
    } else {
        if (type != 0) {
            LNWK_PromoteCharacter(character);
            LNWK_GetPathNode(work, work->segmentIndex + 1);
        }
        work->state = 1;
    }
    work->command = ((uint16_t)(LNWK_GetPathNode(work, work->segmentIndex)->command));
    start = LNWK_GetPathNode(work, work->segmentIndex);
    work->constraint.start.x = start->x;
    work->constraint.start.y = start->z;
    ++work->segmentIndex;
    start = LNWK_GetPathNode(work, work->segmentIndex);
    work->constraint.end.x = start->x;
    work->constraint.end.y = start->z;
    work->yawTarget = LNWK_Heading(&work->constraint.start, &work->constraint.end);
}

void LNWK_InitializeCorner(Character *character, LineWalkControl *work) {
    Vector4 corner;
    float radius;
    Vector2 *first;
    Vector2 *second;
#if defined(SHENMUE_S1_SHC)
    const LineWalkPathNode *current;
    const LineWalkPathNode *next;
    first = (Vector2 *)&corner.x;
    current = LNWK_GetPathNode(work, work->segmentIndex);
    *first = *(const Vector2 *)&current->x;
    second = (Vector2 *)&corner.z;
    next = LNWK_GetPathNode(work, work->segmentIndex + 1);
    *second = *(const Vector2 *)&next->x;
    radius = LNWK_Distance(&work->position, first);
#else
    const LineWalkPathNode *const current = LNWK_GetPathNode(work, work->segmentIndex);
    const LineWalkPathNode *const next = LNWK_GetPathNode(work, work->segmentIndex + 1);
    corner.x = current->x;
    corner.y = current->z;
    corner.z = next->x;
    corner.w = next->z;
    radius = LNWK_Distance(&work->position, ((const Vector2 *)(&corner)));
#endif
    LNWK_InitializeCircle(&work->constraint, &corner, radius);
}

static void LNWK_StartCorner(Character *character, LineWalkControl *work) {
    work->state = 2;
    LNWK_InitializeCorner(character, work);
}

static void LNWK_StartDetourCorner(Character *character, LineWalkControl *work) {
    work->state = 4;
    LNWK_InitializeCorner(character, work);
}

static bool LNWK_IsFinalSegment(Character *character, LineWalkControl *work) {
    if (work->flags & 8U)
        return false;
    return work->segmentIndex + 1 >= work->segmentCount;
}

void LNWK_UpdateState(Character *character, LineWalkControl *work) {
    bool (*ready)(Character *, LineWalkControl *);
    void (*advance)(Character *, LineWalkControl *);
    work->command = 0;
    switch (work->state) {
    case 1:
        ready = LNWK_EnterCorner;
        advance = LNWK_StartCorner;
        break;
    case 2:
        ready = LNWK_AdvanceCorner;
        advance = LNWK_SetupNextSegment;
        break;
    case 3:
        ready = LNWK_EnterDetourCorner;
        advance = LNWK_StartDetourCorner;
        break;
    case 4:
        ready = LNWK_AdvanceDetourCorner;
        advance = LNWK_SetupNextSegment;
        break;
    case 5:
        work->command = -1;
        return;
    default:
        LNWK_PromoteCharacter(character);
        work->state = 5;
        return;
    }
    if (ready(character, work)) {
        if (LNWK_IsFinalSegment(character, work)) {
            work->state = 5;
            work->command = -1;
        } else {
            advance(character, work);
        }
    }
}

void LNWK_UpdateLinearHeading(Character *character, LineWalkControl *work) {
    work->yawTarget = LNWK_Heading(&work->position, &work->constraint.end);
    LNWK_ApplyMotion(character, work, work->yawTarget, work->motion.x);
}

static float CombinedRadius(Character *first, Character *second) {
    Vector3 firstExtent;
    Vector3 secondExtent;
    Vector2 sum;
    CCOW_GetExtents(first, &firstExtent);
    CCOW_GetExtents(second, &secondExtent);
    sum.x = firstExtent.x + secondExtent.x;
    sum.y = firstExtent.z + secondExtent.z;
    return SHEN_SQRT(SHEN_FMA(sum.x, sum.x, sum.y * sum.y));
}

int32_t LNWK_GetCircularHeading(Character *character, LineWalkControl *work) {
    Vector2 point;
    const LineWalkPathNode *next = LNWK_GetPathNode(work, work->segmentIndex + 1);
    point.x = next->x;
    point.y = next->z;
    return LNWK_CircleHeading(&work->constraint, &work->position, &point);
}

#if SHENMUE_IS_S1
static bool IsSameLayer(Character *first, Character *second) {
    const CharacterIdTransform *const firstTransform = ((const CharacterIdTransform *)(CHAR_GetTransformNode(first)));
    const CharacterIdTransform *const secondTransform = ((const CharacterIdTransform *)(CHAR_GetTransformNode(second)));
    return firstTransform->layer == secondTransform->layer;
}
#endif

static bool IsValidObstacle(Character *character, LineWalkControl *work, Character *candidate) {
    if (!candidate || !work || !character) {
#if SHENMUE_IS_S1
        volatile int32_t promoted;
        promoted = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
#else
        LNWK_PromoteCharacter(character);
#endif
        return false;
    }
#if SHENMUE_IS_S1
    if (candidate == character || !CCOW_HasComponent(candidate))
        return false;
    if (CHAR_GetTransformNode(character)->child != CHAR_GetTransformNode(candidate)->child)
        return false;
    if (!IsSameLayer(character, candidate))
        return false;
    return true;
#else
    if (candidate == character || !GetHeapMemoryForMODL(candidate, SHEN_NAME_VALUE(COMPONENT_CCOW)))
        return false;
    return CHAR_GetTransformNode(character)->transformLink == CHAR_GetTransformNode(candidate)->transformLink &&
        CHAR_GetTransformNode(character)->layer == CHAR_GetTransformNode(candidate)->layer;
#endif
}

static void EvaluateLinearObstacle(Character *character, LineWalkControl *work, const Vector3 *owner, const Vector3 *obstacle, float radius) {
    float delta[2];
    Vector2 segment;
    Vector2 offset;
    float scaledRadius;
    float radiusSquared;
    float segmentLengthSquared;
    float dot;
    float t;
    float minusTwiceDot;
    float obstacleSquared;
    float constant;
    float distance;
    delta[0] = obstacle->x - owner->x;
    delta[1] = obstacle->z - owner->z;
#if SHENMUE_IS_S1
    if (!(CalculateFixedCosine(Shenmue_Atan2NegatedFixed(delta[0], delta[1]) - work->yawTarget) > 0.0f))
#else
    if (!(CalculateFixedCosine(Shenmue_Atan2Fixed(delta[0], delta[1]) - work->yawTarget) > 0.0f))
#endif
        return;
    segment.x = (work->constraint.end.x - owner->x) / 40.0f;
    segment.y = (work->constraint.end.y - owner->z) / 40.0f;
    offset.x = (obstacle->x - owner->x) / 40.0f;
    offset.y = (obstacle->z - owner->z) / 40.0f;
    scaledRadius = radius / 40.0f;
    radiusSquared = scaledRadius * scaledRadius;
    segmentLengthSquared = SHEN_FMA(segment.x, segment.x, segment.y * segment.y);
    dot = SHEN_FMA(segment.x, offset.x, segment.y * offset.y);
    t = dot / segmentLengthSquared;
    minusTwiceDot = -(dot * 2.0f);
    obstacleSquared = SHEN_FMA(offset.x, offset.x, offset.y * offset.y);
    constant = obstacleSquared - radiusSquared;
    if (t > 0.0f && 1.0f > t) {
        if (EvaluateQuadratic(segmentLengthSquared, minusTwiceDot, constant, t) > 0.0f)
            return;
    } else if (constant > 0.0f && segmentLengthSquared + minusTwiceDot + constant > 0.0f) {
        return;
    }
    distance = SHEN_SQRT(SHEN_FMA(offset.x, offset.x, offset.y * offset.y));
    if (!(work->collisionRadius > 0.0f) || work->motion.y > distance) {
        work->obstaclePosition.x = obstacle->x;
        work->obstaclePosition.y = obstacle->z;
        distance = distance * 40.0f;
        work->collisionRadius = radius;
        work->motion.z = work->motion.y;
        work->motion.y = distance;
    }
}

static int32_t VisitLinearObstacle(Character *candidate, int32_t parameter) {
    LineWalkObstacleQuery *const query = ((LineWalkObstacleQuery *)(parameter));
    if (IsValidObstacle(query->character, query->work, candidate)) {
        const float radius = CombinedRadius(candidate, query->character);
        Vector3 owner, obstacle;
        CHAR_GetLocalPosition(query->character, &owner);
        CHAR_GetLocalPosition(candidate, &obstacle);
        EvaluateLinearObstacle(query->character, query->work, &owner, &obstacle, radius);
    }
    return 1;
}

static void ApplyLinearDetour(Character *character, LineWalkControl *work) {
    Vector2 position;
    Vector2 obstaclePosition;
    float segmentX, segmentY;
    float obstacleX, obstacleY;
    Vector2 direction;
    float radius;
    float radiusSquared;
    float distanceSquared;
    volatile float tangent;
    int32_t directionYaw;
    int32_t offset;
    int32_t yaw;
    position = work->position;
    obstaclePosition = work->obstaclePosition;
    radius = work->collisionRadius;
    segmentX = (work->constraint.end.x - work->constraint.start.x) / 40.0f;
    segmentY = (work->constraint.end.y - work->constraint.start.y) / 40.0f;
    obstacleX = (obstaclePosition.x - work->constraint.start.x) / 40.0f;
    obstacleY = (obstaclePosition.y - work->constraint.start.y) / 40.0f;
    direction.x = (obstaclePosition.x - position.x) / 40.0f;
    direction.y = (obstaclePosition.y - position.y) / 40.0f;
    radius = radius / 40.0f;
    radiusSquared = radius * radius;
#if SHENMUE_IS_S1
    directionYaw = Shenmue_Atan2NegatedFixed(direction.x, direction.y);
#else
    directionYaw = Shenmue_Atan2Fixed(direction.x, direction.y);
#endif
    distanceSquared = SHEN_FMA(direction.x, direction.x, direction.y * direction.y);
    if (distanceSquared > radiusSquared)
        tangent = SHEN_SQRT(distanceSquared - radiusSquared);
    else
        tangent = 0.0f;
    offset = ((int32_t)(fabs(((float)(((int32_t)(ArcTan2Fixed(radius, tangent))))))));
    if (obstacleX * segmentY - obstacleY * segmentX > 0.0f)
        yaw = directionYaw - offset;
    else
        yaw = directionYaw + offset;
    work->yawTarget = yaw;
    LNWK_ApplyMotion(character, work, yaw, work->motion.x);
}

void LNWK_UpdateLinearObstacles(Character *character, LineWalkControl *work) {
    LineWalkObstacleQuery query;
    work->collisionRadius = 0.0f;
    work->motion.y = 1e+37f;
    work->motion.z = 1e+37f;
    query.character = character;
    query.work = work;
    work->yawTarget = LNWK_Heading(&work->position, &work->constraint.end);
    ForEachCewpEntityApplyCallback(((int32_t)(&query)), VisitLinearObstacle, 0);
    if (work->collisionRadius > 0.0f)
        ApplyLinearDetour(character, work);
    else
        LNWK_UpdateLinearHeading(character, work);
}

static void EvaluateCircularObstacle(Character *character, LineWalkControl *work, const Vector3 *owner, const Vector3 *obstacle, float radius) {
    Vector2 delta;
    Vector2 obstacleOffset;
    Vector2 ownerOffset;
    Vector2 direction;
    float radialDistance;
    volatile float constraintRadius;
    int32_t obstacleYaw;
    int32_t start;
    float distance;
    delta.x = obstacle->x - owner->x;
    delta.y = obstacle->z - owner->z;
#if SHENMUE_IS_S1
    if (!(CalculateFixedCosine(Shenmue_Atan2NegatedFixed(delta.x, delta.y) - work->yawTarget) > 0.0f))
#else
    if (!(CalculateFixedCosine(Shenmue_Atan2Fixed(delta.x, delta.y) - work->yawTarget) > 0.0f))
#endif
        return;
    direction.x = obstacle->x - owner->x;
    direction.y = obstacle->z - owner->z;
    obstacleOffset.x = obstacle->x - work->constraint.center.x;
    obstacleOffset.y = obstacle->z - work->constraint.center.y;
    ownerOffset.x = owner->x - work->constraint.center.x;
    ownerOffset.y = owner->z - work->constraint.center.y;
    radialDistance = SHEN_SQRT(SHEN_FMA(obstacleOffset.x, obstacleOffset.x, obstacleOffset.y * obstacleOffset.y));
#if SHENMUE_IS_S1
    obstacleYaw = Shenmue_Atan2NegatedFixed(obstacleOffset.x, obstacleOffset.y);
    start = LNWK_UnwrapAngle(work->constraint.angleStart, work->constraint.angleEnd, Shenmue_Atan2NegatedFixed(ownerOffset.x, ownerOffset.y));
#else
    obstacleYaw = Shenmue_Atan2Fixed(obstacleOffset.x, obstacleOffset.y);
    start = LNWK_UnwrapAngle(work->constraint.angleStart, work->constraint.angleEnd, Shenmue_Atan2Fixed(ownerOffset.x, ownerOffset.y));
#endif
    constraintRadius = work->constraint.radius;
    if (!(radialDistance > constraintRadius - radius) || !(constraintRadius + radius > radialDistance) ||
        !LNWK_AngleBetween(start, work->constraint.angleEnd, obstacleYaw) ||
        !LNWK_AngleBetween(work->constraint.angleStart, work->constraint.angleEnd, obstacleYaw))
        return;
    distance = SHEN_SQRT(SHEN_FMA(direction.x, direction.x, direction.y * direction.y));
    if (!(work->collisionRadius > 0.0f) || work->motion.y > distance) {
        work->obstaclePosition.x = obstacle->x;
        work->obstaclePosition.y = obstacle->z;
        work->collisionRadius = radius;
        work->motion.z = work->motion.y;
        work->motion.y = distance;
    }
}

static int32_t VisitCircularObstacle(Character *candidate, int32_t parameter) {
    LineWalkObstacleQuery *const query = ((LineWalkObstacleQuery *)(parameter));
    if (IsValidObstacle(query->character, query->work, candidate)) {
        const float radius = CombinedRadius(candidate, query->character);
        Vector3 owner, obstacle;
        CHAR_GetLocalPosition(query->character, &owner);
        CHAR_GetLocalPosition(candidate, &obstacle);
        EvaluateCircularObstacle(query->character, query->work, &owner, &obstacle, radius);
    }
    return 1;
}

static void ApplyCircularDetour(Character *character, LineWalkControl *work) {
    const float centerX = work->obstaclePosition.x - work->constraint.center.x;
    const float centerZ = work->obstaclePosition.y - work->constraint.center.y;
    const float radialDistance = SHEN_SQRT(SHEN_FMA(centerX, centerX, centerZ * centerZ));
    const float directionX = (work->obstaclePosition.x - work->position.x) / 40.0f;
    const float directionZ = (work->obstaclePosition.y - work->position.y) / 40.0f;
    const float radius = work->collisionRadius / 40.0f;
#if SHENMUE_IS_S1
    const int32_t direction = Shenmue_Atan2NegatedFixed(directionX, directionZ);
#else
    const int32_t direction = Shenmue_Atan2Fixed(directionX, directionZ);
#endif
    const float squared = SHEN_FMA(directionX, directionX, directionZ * directionZ);
    const float radiusSquared = radius * radius;
    const float tangent = squared > radiusSquared ? SHEN_SQRT(squared - radiusSquared) : 0.0f;
    const int32_t offset = ArcTan2Fixed(radius, tangent);
    const bool reverse = (work->constraint.angleStart < work->constraint.angleEnd) != (work->constraint.radius > radialDistance);
    const int32_t detour = reverse ? direction - offset : direction + offset;
    const bool replace = reverse ? detour < work->yawTarget : detour > work->yawTarget;
    if (CalculateFixedSine(replace ? 1U : 0U) != 0.0f)
        work->yawTarget = detour;
    LNWK_ApplyMotion(character, work, work->yawTarget, work->motion.x);
}

void LNWK_UpdateCircularObstacles(Character *character, LineWalkControl *work) {
    LineWalkObstacleQuery query;
    work->collisionRadius = 0.0f;
    work->motion.y = 1e+37f;
    work->motion.z = 1e+37f;
    query.character = character;
    query.work = work;
    work->yawTarget = LNWK_GetCircularHeading(character, work);
    ForEachCewpEntityApplyCallback(((int32_t)(&query)), VisitCircularObstacle, 0);
    if (work->collisionRadius > 0.0f)
        ApplyCircularDetour(character, work);
    else
        LNWK_ApplyMotion(character, work, work->yawTarget, work->motion.x);
}

void LNWK_UpdateMotion(Character *character, LineWalkControl *work) {
    switch (work->state) {
    case 1:
        LNWK_UpdateLinearHeading(character, work);
        break;
    case 2:
        LNWK_ApplyMotion(character, work, LNWK_GetCircularHeading(character, work), work->motion.x);
        break;
    case 3:
        LNWK_UpdateLinearObstacles(character, work);
        break;
    case 4:
        LNWK_UpdateCircularObstacles(character, work);
        break;
    case 5:
        break;
    default:
        LNWK_PromoteCharacter(character);
        work->state = 5;
        break;
    }
}

void LNWK_Callback(Character *character, void *payload) {
    Vector3 position;
    LineWalkControl *const work = ((LineWalkControl *)(payload));
    if (!work->state) {
        LNWK_PromoteCharacter(character);
        return;
    }
    if (!(work->flags & 4U))
#if SHENMUE_IS_S1
        CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_LNWK), 0);
#else
        CHAR_SetComponentActive(character, COMPONENT_LNWK, 0);
#endif

    LNWK_UpdatePosition(character, work);
    LNWK_UpdateState(character, work);
    LNWK_UpdateMotion(character, work);
    if (work->flags & 0x80U) {
        CHAR_GetLocalPosition(character, &position);
        position.y = MapProbe_UpdateIntersectionStateAtPoint(&position);
        CHAR_SetLocalPosition(character, &position);
    }
}

static bool IsEnd(const LineWalkControl *work, int16_t index) {
    const uint16_t type = ((uint16_t)(work->paths[index].type));
#if SHENMUE_IS_S1
    return type != 0 && type != 5;
#else
    return type != 0 && type != 3 && type != 5;
#endif
}

static void Pause(Character *character, LineWalkControl *work) {
    LineWalkMotion *motion;
    if (!(work->flags & 4U)) {
        volatile uint32_t promoted;
        promoted = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    }
    motion = FindMotion(character);
    if (motion) {
        work->savedAnimationId = ((int16_t)(MOTI_GetCurrentAnimationId(motion)));
        work->savedAnimationRate = MOTI_GetCameraPresetMetric(motion);
    }
    CHAR_SetComponentActive(character, lineWalkComponent, 0);
}

static void Resume(Character *character, LineWalkControl *work) {
    LineWalkMotion *motion;
    if (!(work->flags & 4U)) {
        volatile uint32_t promoted;
        promoted = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    }
    motion = FindMotion(character);
    if (motion) {
        MOTI_SetPendingAnimation(motion, ((uint16_t)(work->savedAnimationId)));
#if SHENMUE_IS_S1
        motion->frameTimer = work->savedAnimationRate;
#else
        motion->frameAccumulator = work->savedAnimationRate;
#endif
    }
    CHAR_SetComponentActive(character, lineWalkComponent, 1);
}

static void LineWalkBegin(ScenarioContext *context, const uint32_t *words) {
    int16_t count;
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    LineWalkControl *work;
    LineWalkMotion *motion;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    Vector2 *point;
#else
    const LineWalkPathNode *target;
#endif
    if (!character)
        return;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    work = ((LineWalkControl *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LNWK))));
    if (!work)
        return;
    work->command = 0;
    if (words[3] & 0x10U) {
        Pause(character, work);
        return;
    }
    if (words[3] & 0x20U) {
        Resume(character, work);
        return;
    }
#if SHENMUE_IS_S1
    if (MOTM_HasComponent(character)) {
        motion = MOTN_getMOTM(character);
#if defined(SHENMUE_S1_SHC)
        work->animationState = MOTI_GetPendingAnimationId(motion);
#else
        work->animationState = motion->pendingAnimId;
#endif
        if (!work->animationState)
            work->animationState = MOTI_GetCurrentAnimationId(motion);
    } else {
        work->animationState = 0;
    }
#else
    motion = FindMotion(character);
    work->animationState = motion ? (motion->pendingAnimationId ? motion->pendingAnimationId : MOTI_GetCurrentAnimationId(motion)) : 0;
#endif
    work->flags = words[3];
    work->paths = ((LineWalkPathNode *)(words[1]));
    if (!work->paths) {
        volatile uint32_t promoted;
        promoted = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        work->state = 0;
        return;
    }
    work->yawBase = 0;
    if (work->flags & 0x40U) {
        work->turnAnimationTable = nullptr;
        work->yawLimit = ((int32_t)(words[2]));
    } else {
        work->turnAnimationTable = ((const uint16_t *)(words[2]));
        work->yawLimit = 0xffff;
    }
    if (work->flags & 2U)
        work->turnAnimationTable = nullptr;
    work->motionMode = 3;
    count = 0;
    while (!IsEnd(work, count))
        count = ((int16_t)(count + 1));
    work->segmentCount = count;
    if (!(work->flags & 1U)) {
        Vector3 position = SHEN_ZERO;
        work->segmentIndex = 0;
        CHAR_GetLocalPosition(character, &position);
        work->constraint.start.x = position.x;
        work->constraint.start.y = position.z;
    } else {
        Vector3 position = SHEN_ZERO;
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
        const LineWalkPathNode *first;
#endif
        work->segmentIndex = 1;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        point = &work->constraint.start;
        *point = *(const Vector2 *)&LNWK_GetPathNode(work, 0)->x;
#else
        first = LNWK_GetPathNode(work, 0);
        work->constraint.start.x = first->x;
        work->constraint.start.y = first->z;
#endif
        position.x = work->constraint.start.x;
        position.z = work->constraint.start.y;
        CHAR_SetLocalPosition(character, &position);
#if SHENMUE_IS_S1
        CHAR_SetLocalHeight(character, MapProbe_UpdateIntersectionStateAtPoint(&position));
#else
        character->localPosition.y = MapProbe_UpdateIntersectionStateAtPoint(&position);
#endif
    }
    SetInitialState(character, work);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    point = &work->constraint.end;
    *point = *(const Vector2 *)&LNWK_GetPathNode(work, work->segmentIndex)->x;
#else
    target = LNWK_GetPathNode(work, work->segmentIndex);
    work->constraint.end.x = target->x;
    work->constraint.end.y = target->z;
#endif
    CHAR_SetComponentActive(character, lineWalkComponent, 0);
}

static void LineWalkAdvance(ScenarioContext *context, const uint32_t *words) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    LineWalkControl *work;
    if (!character) {
        volatile uint32_t missingCharacter = words[0];
        return;
    }
    work = ((LineWalkControl *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LNWK))));
    if (!work) {
        volatile uint32_t missingWork = words[0];
        return;
    }
    if (!work->state) {
        volatile uint32_t idle = words[0];
        return;
    }
    CHAR_SetComponentActive(character, lineWalkComponent, 1);
    work->motion.x = (*(const float *)&(words[1]));
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(work->command)));
}

static void LineWalkStatus(ScenarioContext *context, const uint32_t *words) {
    bool enabled;
    uint32_t result;
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    LineWalkControl *const work = ((LineWalkControl *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LNWK))));
    if (!work) {
        SCEN_WriteAccumulatorWord(context, 6);
        return;
    }
    enabled = (work->flags & 4U) && CHAR_IsComponentActive(character, SHEN_NAME_VALUE(COMPONENT_LNWK));

    switch (work->state) {
    case 0:
        result = 0;
        break;
    case 1:
    case 2:
        result = enabled ? 1 : 2;
        break;
    case 3:
    case 4:
        result = enabled ? 3 : 4;
        break;
    case 5:
        result = 5;
        break;
    default: {
        volatile uint32_t promoted;
        promoted = SCEN_PromoteCharacterIndexNode(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
    }
        work->state = 5;
        result = 6;
        break;
    }
    SCEN_WriteAccumulatorWord(context, result);
}

static void LineWalkPatch(ScenarioContext *context, const uint32_t *words) {
    LineWalkPathNode *const point = ((LineWalkPathNode *)(words[0])) + words[1];
    (void)context;
    if (words[2] != 0xffff4c57U)
        point->x = (*(const float *)&(words[2]));
    if (words[3] != 0xffff4c57U)
        point->z = (*(const float *)&(words[3]));
    if (words[4] != 0xffff4c57U)
        point->radius = (*(const float *)&(words[4]));
    if (words[5] != 0xffff4c57U)
        point->type = ((int16_t)(words[5]));
}

static void LineWalkYawBase(ScenarioContext *context, const uint32_t *words) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, words[0]);
    LineWalkControl *work;
    if (!character) {
        volatile uint32_t missingCharacter = words[0];
        return;
    }
    work = ((LineWalkControl *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LNWK))));
    if (!work) {
        volatile uint32_t missingWork = words[0];
        return;
    }
    if (work->state == 0) {
        volatile uint32_t idle = words[0];
        return;
    }
    work->yawBase = ((int32_t)(words[1]));
}

void Script_LineWalkUtils(ScenarioContext *context, void *parameters) {
    const uint32_t *const words = ((const uint32_t *)(parameters));
    switch (((LineWalkCommand)(words[0]))) {
    case Begin:
        LineWalkBegin(context, words + 1);
        break;
    case Advance:
        LineWalkAdvance(context, words + 1);
        break;
    case Status:
        LineWalkStatus(context, words + 1);
        break;
    case Patch:
        LineWalkPatch(context, words + 1);
        break;
    case YawBase:
        LineWalkYawBase(context, words + 1);
        break;
    }
}

bool LNWK_Allocate(Character *character) {
    LineWalkControl *const work =
        ((LineWalkControl *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_LNWK), sizeof(LineWalkControl), LNWK_Callback)));
    if (!work) {
        LNWK_PromoteCharacter(character);
        return false;
    }
#if SHENMUE_IS_S1
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_LNWK), 0);
#else
    CHAR_SetComponentActive(character, COMPONENT_LNWK, 0);
#endif
    work->state = 0;
    return true;
}

#endif
