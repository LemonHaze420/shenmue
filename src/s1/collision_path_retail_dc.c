#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/event_camera_dc.h"
#include "s1/task/came_dc.h"
#include <mathf.h>
#include <string.h>

#define COLI_OUT (*output)

int32_t ctrlCheckColi(const Vector3 *start, register const Vector3 *end, float radius, const uint8_t *mask) {
    Vector3 localEnd;
    Vector3 localStart;
    CollisionLineQuery query;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const player = control->ryo;
    if (!player)
        return 0;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(player));

    CHAR_WorldToLocalPoint(player, end, &localEnd);
    CHAR_WorldToLocalPoint(player, start, &localStart);

    query.mode = kCollisionLineMode;
    if (!(radius > kCollisionPathEpsilon)) {
        if (SHEN_FABS(localStart.x - localEnd.x) < kCollisionPathEpsilon && SHEN_FABS(localStart.z - localEnd.z) < kCollisionPathEpsilon)
            return 0;
        query.end.x = localEnd.x;
        query.end.y = localEnd.z;
        query.start.x = localStart.x;
        query.start.y = localStart.z;
    } else {
        Vector3 direction;
        direction.x = localEnd.x - localStart.x;
        direction.y = 0.0f;
        direction.z = localEnd.z - localStart.z;
        if (SHEN_FABS(direction.x) < kCollisionPathEpsilon && SHEN_FABS(direction.y) < kCollisionPathEpsilon && SHEN_FABS(direction.z) < kCollisionPathEpsilon)
            return 0;
        Vector3_NormalizeInPlace(&direction);
        direction.x *= radius;
        direction.z *= radius;
        query.end.x = localEnd.x - direction.z;
        query.end.y = localEnd.z + direction.x;
        query.start.x = localStart.x - direction.z;
        query.start.y = localStart.z + direction.x;
        if (COLS_TestSegmentAgainstCharacters(query.end.x, query.end.y, query.start.x, query.start.y))
            return 1;
        if (COLS_TestSegmentAgainstAuxiliaryShapes(query.end.x, query.end.y, query.start.x, query.start.y))
            return 1;
        if (ExecuteMathFnWrapper(&query, mask))
            return 1;
        query.mode = kCollisionLineMode;
        query.end.x = localEnd.x + direction.z;
        query.end.y = localEnd.z - direction.x;
        query.start.x = localStart.x + direction.z;
        query.start.y = localStart.z - direction.x;
    }
    if (COLS_TestSegmentAgainstCharacters(query.end.x, query.end.y, query.start.x, query.start.y))
        return 1;
    if (COLS_TestSegmentAgainstAuxiliaryShapes(query.end.x, query.end.y, query.start.x, query.start.y))
        return 1;
    return ExecuteMathFnWrapper(&query, mask);
}

int32_t CAME_TestCameraPath(float width, const Vector3 *previousEye, const Vector3 *eye) {
    uint8_t temporary[32];
    uint8_t mask[32];
    CopyAndClearCollisionMaskBit(temporary, MAPCTRL_GetCollisionMask(), 8);
    CopyAndClearCollisionMaskBit(mask, temporary, 9);
    return ctrlCheckColi(previousEye, eye, width, mask);
}

#if defined(SHENMUE_S1_SHC)

void Vector3_Difference(Vector3 *out, const Vector3 *first, const Vector3 *second);

static int32_t coliTestPlaneMasked(const Vector3 *start, const Vector3 *end, float radius, Vector3 *output, const uint8_t *mask, int32_t traceCharacters) {
    int32_t hitKind;
#else
int32_t coliTestPlane(const Vector3 *start, const Vector3 *end, float radius, Vector3 *output) {
#endif
    Vector3 localStart;
    Vector3 localEnd;
    Vector3 direction;
    float squared;
#if !defined(SHENMUE_S1_SHC)
    uint8_t mask[32];
#endif
    CollisionQuery query;
    CollisionSweepResult *result;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const player = control->ryo;
#if defined(SHENMUE_S1_SHC)
    COLS_SelectCharacterMapQuery(&player->entity.node);
#else
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(player));
#endif

    CHAR_WorldToLocalPoint(player, start, &localStart);
    CHAR_WorldToLocalPoint(player, end, &localEnd);
#if defined(SHENMUE_S1_SHC)
    squared = CalculateDistanceSquaredBetweenPoints(&localEnd, &localStart);
#else
    direction.x = localEnd.x - localStart.x;
    direction.y = localEnd.y - localStart.y;
    direction.z = localEnd.z - localStart.z;
    squared = SHEN_FMA(direction.z, direction.z, SHEN_FMA(direction.y, direction.y, direction.x * direction.x));
#endif
    if (squared < 9.999998e-07f) {
        COLI_OUT = *end;
        return 0;
    }

#if defined(SHENMUE_S1_SHC)
    Vector3_Difference(&direction, &localEnd, &localStart);
    if (radius > 0.0f) {
#else
    memcpy(mask, MAPCTRL_GetCollisionMask(), sizeof(mask));
    mask[1] &= 0xfcU;
    if (!(radius <= 0.0f)) {
#endif
        CollisionCircleSweepQuery *circle;
        query.mode = 10;
        circle = &(query.shape.extended10);
        circle->u.type = 10;
        circle->direction.x = direction.x;
        circle->direction.y = direction.z;
        circle->position.x = localStart.x;
        circle->position.y = localStart.z;
        circle->width = radius;
        result = &circle->u1.result;
    } else {
        CollisionRayQuery *ray;
        query.mode = 9;
        ray = &(query.shape.extended9);
        ray->u.type = 9;
        ray->direction.x = direction.x;
        ray->direction.y = direction.z;
        ray->position.x = localStart.x;
        ray->position.y = localStart.z;
        result = &ray->u1.result;
    }
    result->flags.result = 0;
    result->flags.hitRecordRequested = 0;
    result->flags.alternate = 0;
    result->fraction = 1e+37f;
    COLS_QuerySweptMap(&query, mask);
#if defined(SHENMUE_S1_SHC)
    hitKind = result->flags.result;
    if (traceCharacters)
        CAME_TraceFollowCharacters(&query, &hitKind);
    if (traceCharacters)
        CAME_TraceFollowAuxiliary(&query, &hitKind);
#else
    const int32_t hitKind = result->flags.result;
#endif
    if (hitKind == 1 && !(result->fraction < 0.0f) && !(1.0f < result->fraction)) {
#if defined(SHENMUE_S1_SHC)
        COLI_OUT.z = SHEN_FMA(result->fraction, direction.z, localStart.z);
        COLI_OUT.y = localStart.y;
        COLI_OUT.x = SHEN_FMA(result->fraction, direction.x, localStart.x);
        CHAR_LocalToWorldPoint(player, output, output);
#else
        Vector3 local;
        local.x = SHEN_FMA(result->fraction, direction.x, localStart.x);
        local.y = localStart.y;
        local.z = SHEN_FMA(result->fraction, direction.z, localStart.z);
        CHAR_LocalToWorldPoint(player, &local, &COLI_OUT);
#endif
        return 1;
    }
    if (hitKind == 2) {
        COLI_OUT = *start;
        return 1;
    }
    COLI_OUT = *end;
    return 0;
}

#if defined(SHENMUE_S1_SHC)
int32_t coliTestPlane(const Vector3 *start, const Vector3 *end, float radius, Vector3 *output) {
    uint8_t temporary[32];
    uint8_t mask[32];
    CopyAndClearCollisionMaskBit(temporary, MAPCTRL_GetCollisionMask(), 8);
    CopyAndClearCollisionMaskBit(mask, temporary, 9);
    return coliTestPlaneMasked(start, end, radius, output, mask, 0);
}

int32_t coliTestPlaneWithCharacters(const Vector3 *start, const Vector3 *end, float radius, Vector3 *output) {
    uint8_t temporary[32];
    uint8_t mask[32];
    CopyAndClearCollisionMaskBit(temporary, MAPCTRL_GetCollisionMask(), 8);
    CopyAndClearCollisionMaskBit(mask, temporary, 9);
    return coliTestPlaneMasked(start, end, radius, output, mask, 1);
}

float Vector3_Magnitude(const Vector3 *value);
#endif
void Vector3_Difference(Vector3 *out, const Vector3 *first, const Vector3 *second);
float Vector3_Magnitude(const Vector3 *value);

void MaintainHorizontalDistance(Vector3 *point, const Vector3 *origin, float distance) {
    Vector3 separation;
    Vector3 center;
    float length;
    const float *source = &origin->x;
    center.x = *source++;
    center.y = point->y;
    source++;
    center.z = *source;
    Vector3_Difference(&separation, point, &center);
    length = Vector3_Magnitude(&separation);
    if (distance > length) {
        if (!(0.001f > length)) {
            Vector3_NormalizeInPlace(&separation);
        } else {
            Vector3 *const zero = &separation;
            float *component = &zero->z;
            *component = 0.0f;
            *--component = 0.0f;
            *--component = 0.0f;
        }
        point->x = __builtin_fmaf(distance, separation.x, center.x);
        point->z = __builtin_fmaf(distance, separation.z, center.z);
    }
}

#endif
