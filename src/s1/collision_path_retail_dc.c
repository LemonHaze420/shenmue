#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include <mathf.h>
#include <string.h>

#define COLI_OUT (*output)

int32_t ctrlCheckColi(const Vector3 *start, const Vector3 *end, float radius, const uint8_t *mask) {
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

int32_t coliTestPlane(const Vector3 *start, const Vector3 *end, float radius, Vector3 *output) {
    Vector3 localStart;
    Vector3 localEnd;
    Vector3 direction;
    float squared;
    uint8_t mask[32];
    CollisionQuery query;
    CollisionSweepResult *result;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const player = control->ryo;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(player));

    CHAR_WorldToLocalPoint(player, start, &localStart);
    CHAR_WorldToLocalPoint(player, end, &localEnd);
    direction.x = localEnd.x - localStart.x;
    direction.y = localEnd.y - localStart.y;
    direction.z = localEnd.z - localStart.z;
    squared = SHEN_FMA(direction.z, direction.z, SHEN_FMA(direction.y, direction.y, direction.x * direction.x));
    if (squared < 9.999998e-07f) {
        COLI_OUT = *end;
        return 0;
    }

    memcpy(mask, MAPCTRL_GetCollisionMask(), sizeof(mask));
    mask[1] &= 0xfcU;

    if (radius <= 0.0f) {
        CollisionRayQuery *ray;
        query.mode = 9;
        ray = &(query.shape.extended9);
        ray->u.type = 9;
        ray->direction.x = direction.x;
        ray->direction.y = direction.z;
        ray->position.x = localStart.x;
        ray->position.y = localStart.z;
        result = &ray->u1.result;
    } else {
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
    }
    result->flags.result = 0;
    result->flags.hitRecordRequested = 0;
    result->flags.alternate = 0;
    result->fraction = 1e+37f;
    COLS_QuerySweptMap(&query, mask);
    if (result->flags.result == 1 && !(result->fraction < 0.0f) && !(1.0f < result->fraction)) {
        Vector3 local;
        local.x = SHEN_FMA(result->fraction, direction.x, localStart.x);
        local.y = localStart.y;
        local.z = SHEN_FMA(result->fraction, direction.z, localStart.z);
        CHAR_LocalToWorldPoint(player, &local, &COLI_OUT);
        return 1;
    }
    if (result->flags.result == 2) {
        COLI_OUT = *start;
        return 1;
    }
    COLI_OUT = *end;
    return 0;
}

#endif
