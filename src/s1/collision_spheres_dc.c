#include "shenmue_dc.h"

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "common/math_dc.h"

#include <mathf.h>

#include "s1/collision_geometry_dc.h"

int32_t COLS_ArePointsEqual3(const Vector3 *a, const Vector3 *b) {
    if (a->x == b->x && a->y == b->y && a->z == b->z)
        return 1;
    return 0;
}

int32_t COLS_IsPointOnSegment3(const Vector3 *point, const CollisionSegment3 *segment) {
    Vector3 offset;
    Vector3 direction;
    Vector3 end;

    if (segment->direction.x == 0.0f && segment->direction.y == 0.0f && segment->direction.z == 0.0f)
        return COLS_ArePointsEqual3(point, &segment->origin);

    offset.x = segment->origin.x - point->x;
    offset.y = segment->origin.y - point->y;
    offset.z = segment->origin.z - point->z;
    direction = segment->direction;

    if (offset.x * direction.y != direction.x * offset.y || offset.y * direction.z != direction.y * offset.z)
        return 0;

    end.x = offset.x + direction.x;
    end.y = offset.y + direction.y;
    end.z = offset.z + direction.z;
    if (offset.x * end.x + offset.y * end.y + offset.z * end.z > 0.0f)
        return 0;
    return 1;
}

int32_t COLS_IsPointInSphere3(const Vector3 *point, const CollisionSphere3 *sphere) {
    Vector3 offset;
    offset.x = point->x - sphere->center.x;
    offset.y = point->y - sphere->center.y;
    offset.z = point->z - sphere->center.z;
    if (Vector3_CalcMagnitude(&offset) <= sphere->radius)
        return 1;
    return 0;
}

int32_t COLS_IntersectSegmentSphere3(const CollisionSegment3 *segment, const CollisionSphere3 *sphere) {
    Vector3 offset;
    Vector3 direction;
    float x;
    float y;
    float z;
    float a;
    float b;
    float c;

    if (sphere->radius <= 0.0f)
        return COLS_IsPointOnSegment3(&sphere->center, segment);
    if (segment->direction.x == 0.0f && segment->direction.y == 0.0f && segment->direction.z == 0.0f)
        return COLS_IsPointInSphere3(&segment->origin, sphere);

    offset.x = segment->origin.x - sphere->center.x;
    offset.y = segment->origin.y - sphere->center.y;
    offset.z = segment->origin.z - sphere->center.z;
    direction = segment->direction;

    c = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z - sphere->radius * sphere->radius;
    if (c <= 0.0f)
        return 1;
    a = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
    x = direction.x;
    y = direction.y;
    z = direction.z;
    if (a == 0.0f)
        return 0;
    b = x * offset.x + y * offset.y + z * offset.z;
    if (a + b + b + c <= 0.0f)
        return 1;
    if (-b < 0.0f || -b > a || b * b - a * c < 0.0f)
        return 0;
    return 1;
}

int32_t COLS_IntersectSphereEntry3(CollisionSweep3 *sweep, const Vector3 *offset, float separation) {
    float a;
    float b;
    float fraction;

    if (separation <= 0.0f) {
        sweep->state = 2;
    } else {
        a = sweep->direction.x * sweep->direction.x + sweep->direction.y * sweep->direction.y + sweep->direction.z * sweep->direction.z;
        if (a == 0.0f)
            return 0;
        b = sweep->direction.x * offset->x + sweep->direction.y * offset->y + sweep->direction.z * offset->z;
        if (b > 0.0f)
            return 0;
        separation = b * b - separation * a;
        if (separation < 0.0f)
            return 0;
        fraction = (-b - SHEN_SQRT(separation)) / a;
        if ((sweep->state == 1 && fraction >= 0.0f && fraction < sweep->fraction) || (!sweep->state && fraction >= 0.0f)) {
            sweep->state = 1;
            sweep->fraction = fraction;
        }
    }
    return 0;
}

void COLS_SweepSphereAgainstPoint(const Vector3 *point, CollisionSweep3 *sweep) {
    Vector3 offset;
    float separation;

    if (sweep->state != 2) {
        offset.x = sweep->origin.x - point->x;
        offset.y = sweep->origin.y - point->y;
        offset.z = sweep->origin.z - point->z;
        separation = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z - sweep->radius * sweep->radius;
        COLS_IntersectSphereEntry3(sweep, &offset, separation);
    }
}

void COLS_SweepPointAgainstSphere(const CollisionSphere3 *sphere, CollisionSweep3 *sweep) {
    Vector3 offset;
    float separation;

    if (sweep->state != 2) {
        offset.x = sweep->origin.x - sphere->center.x;
        offset.y = sweep->origin.y - sphere->center.y;
        offset.z = sweep->origin.z - sphere->center.z;
        separation = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z - sphere->radius * sphere->radius;
        COLS_IntersectSphereEntry3(sweep, &offset, separation);
    }
}

void COLS_SweepSphereAgainstSphere(const CollisionSphere3 *sphere, CollisionSweep3 *sweep) {
    Vector3 offset;
    float separation;

    if (sweep->state != 2) {
        offset.x = sweep->origin.x - sphere->center.x;
        offset.y = sweep->origin.y - sphere->center.y;
        offset.z = sweep->origin.z - sphere->center.z;
        separation = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z -
                     (sweep->radius + sphere->radius) * (sweep->radius + sphere->radius);
        COLS_IntersectSphereEntry3(sweep, &offset, separation);
    }
}
#endif
