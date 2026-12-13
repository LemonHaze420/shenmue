#include "shenmue_dc.h"
#include "s1/line_walk_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/ctrl_dc.h"
#include "common/math_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

static void GetExtents(Character *character, Vector3 *extents) {
    const CharacterCollisionWork *const work = ((const CharacterCollisionWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CCOW))));
    if (work) {
        extents->x = work->width;
        extents->y = work->height;
        extents->z = work->depth;
    } else {
        extents->x = 0.0f;
        extents->y = 0.0f;
        extents->z = 0.0f;
    }
}

static float CombinedRadius(Character *first, Character *second) {
    float x;
    float z;
    Vector3 firstExtent, secondExtent;
    GetExtents(first, &firstExtent);
    GetExtents(second, &secondExtent);
    x = firstExtent.x + secondExtent.x;
    z = firstExtent.z + secondExtent.z;
    return SHEN_SQRT(SHEN_FMA(x, x, z * z));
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

static float EvaluateQuadratic(float squared, float linear, float constant, float t) {
    return SHEN_FMA(t, SHEN_FMA(t, squared, linear), constant);
}

void LNWK_NoOp_0(void) {
}

static void EvaluateLinearObstacle(Character *character, LineWalkControl *work, const Vector3 *owner, const Vector3 *obstacle, float radius) {
    Vector2 delta;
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
    delta.x = obstacle->x - owner->x;
    delta.y = obstacle->z - owner->z;
#if SHENMUE_IS_S1
    if (!(CalculateFixedCosine(Shenmue_Atan2NegatedFixed(delta.x, delta.y) - work->yawTarget) > 0.0f))
#else
    if (!(CalculateFixedCosine(Shenmue_Atan2Fixed(delta.x, delta.y) - work->yawTarget) > 0.0f))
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
    Vector2 segment;
    Vector2 obstacle;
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
    segment.x = (work->constraint.end.x - work->constraint.start.x) / 40.0f;
    segment.y = (work->constraint.end.y - work->constraint.start.y) / 40.0f;
    obstacle.x = (obstaclePosition.x - work->constraint.start.x) / 40.0f;
    obstacle.y = (obstaclePosition.y - work->constraint.start.y) / 40.0f;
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
    if (obstacle.x * segment.y - obstacle.y * segment.x > 0.0f)
        yaw = directionYaw - offset;
    else
        yaw = directionYaw + offset;
    work->yawTarget = yaw;
    LNWK_ApplyMotion(character, work, yaw, work->motion.x);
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

void LNWK_UpdateCircularObstacles(Character *character, LineWalkControl *work) {
    LineWalkObstacleQuery query;
    Vector2 point;
    work->collisionRadius = 0.0f;
    work->motion.y = 1e+37f;
    work->motion.z = 1e+37f;
    query.character = character;
    query.work = work;
    {
    const LineWalkPathNode *const next = LNWK_GetPathNode(work, work->segmentIndex + 1);
    point.x = next->x;
    point.y = next->z;
    work->yawTarget = LNWK_CircleHeading(&work->constraint, &work->position, &point);
    ForEachCewpEntityApplyCallback(((int32_t)(&query)), VisitCircularObstacle, 0);
    if (work->collisionRadius > 0.0f)
        ApplyCircularDetour(character, work);
    else
        LNWK_ApplyMotion(character, work, work->yawTarget, work->motion.x);
}
}

#endif
