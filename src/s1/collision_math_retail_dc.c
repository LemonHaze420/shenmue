#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#include <mathf.h>
#include <private.h>

#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT) || SHENMUE_IS_DEMO
#if SHENMUE_IS_S1
int32_t COLS_ReturnZero_0(void) {
    return 0;
}
#endif

void COLS_BuildStripParallelogram(const CollisionQueryLine *line, CollisionParallelogram *box) {
    const float *in = &line->end.x;
    float *out = (float *)(box + 1);
    const float endX = *in++;
    const float endY = *in++;
    float dx = *in++;
    float dy = *in++;
    float squared;
    dx -= endX;
    dy -= endY;
    squared = SHEN_FMA(dy, dy, dx * dx);
    if (squared > 0.0f) {
        float scale;
        float sideY;
        float sideX;
        squared = fsrra(squared);
        scale = *in++ * squared;
        *--out = dy;
        *--out = dx;
        sideY = -(scale * dx);
        sideX = scale * dy;
        *--out = sideY + sideY;
        *--out = sideX + sideX;
        *--out = endY - sideY;
        *--out = endX - sideX;
    } else {
        *--out = 0.0f;
        *--out = 0.0f;
        *--out = 0.0f;
        *--out = 0.0f;
        *--out = endY;
        *--out = endX;
    }
}

int32_t COLS_TestLineLine(const void *first, const void *second) {
    float bx;
    float by;
    float px;
    float py;
    float qx;
    float qy;
    float thirdSide;
    float fourthSide;
    const CollisionQueryLine *a = ((const CollisionQueryLine *)(first));
    const CollisionQueryLine *b = ((const CollisionQueryLine *)(second));
    const float ax = a->start.x - a->end.x;
    const float ay = a->start.y - a->end.y;
    const float firstSide = SHEN_FMA(b->end.y - a->end.y, ax, (a->end.x - b->end.x) * ay);
    const float secondSide = SHEN_FMA(b->start.y - a->end.y, ax, (a->end.x - b->start.x) * ay);
    if (firstSide * secondSide > 0.0f)
        return 0;
    bx = b->start.x - b->end.x;
    by = b->start.y - b->end.y;
    px = a->end.x - b->end.x;
    py = a->end.y - b->end.y;
    qx = a->start.x - b->end.x;
    qy = a->start.y - b->end.y;
    thirdSide = SHEN_FMA(py, bx, -px * by);
    fourthSide = SHEN_FMA(qy, bx, -qx * by);
    if (thirdSide * fourthSide > 0.0f)
        return 0;
    if (thirdSide == 0.0f && fourthSide == 0.0f) {
        const float firstProjection = SHEN_FMA(by, py, bx * px);
        const float secondProjection = SHEN_FMA(by, qy, bx * qx);
        float length = bx * bx;
        if (firstProjection < 0.0f) {
            length = SHEN_FMA(by, by, length);
            if (secondProjection < 0.0f)
                return 0;
        }
        if (firstProjection > length && secondProjection > length)
            return 0;
    }
    return 1;
}

int32_t COLS_TestCircleLine(const void *first, const void *second) {
    float length;
    const CollisionCircle *circle = ((const CollisionCircle *)(first));
    const CollisionQueryLine *line = ((const CollisionQueryLine *)(second));
    const float vx = line->start.x - line->end.x;
    const float vy = line->start.y - line->end.y;
    const float dx = line->end.x - circle->center.x;
    const float dy = line->end.y - circle->center.y;
    const float distance = SHEN_FMA(dy, dy, dx * dx) - circle->radius * circle->radius;
    const float dot = SHEN_FMA(dy, vy, dx * vx);
    if (!(distance > 0.0f))
        return 1;
    length = SHEN_FMA(vx, vx, vy * vy);
    if (distance * length > dot * dot)
        return 0;
    if (((distance + dot) + dot) + length > 0.0f && (dot > 0.0f || -dot > length))
        return 0;
    return 1;
}

int32_t COLS_TestTriangleLine(const void *first, const void *second) {
    const CollisionQueryLine *line;
    float dx;
    float dy;
    float firstSide;
    int32_t index;
    float ax;
    float ay;
    float bx;
    float by;
    float area;
    const Vector2 *const triangle = ((const Vector2 *)(first));
    line = ((const CollisionQueryLine *)(second));
    dx = line->start.x - line->end.x;
    dy = line->start.y - line->end.y;
    firstSide = SHEN_FMA(dx, triangle[0].y - line->end.y, -(dy * (triangle[0].x - line->end.x)));
    index = 1;
    for (; index < 3; ++index) {
        const float side = SHEN_FMA(dx, triangle[index].y - line->end.y, -(dy * (triangle[index].x - line->end.x)));
        if (!(firstSide * side > dy))
            break;
    }
    if (index == 3)
        return 0;
    ax = triangle[1].x - triangle[0].x;
    ay = triangle[1].y - triangle[0].y;
    bx = triangle[2].x - triangle[1].x;
    by = triangle[2].y - triangle[1].y;
    area = SHEN_FMA(ax, by, -(bx * ay));
    for (index = 0; index < 3; ++index) {
        const Vector2 *origin = &(triangle[index]);
        const Vector2 *end = &(triangle[index == 2 ? 0 : index + 1]);
        const float edgeX = end->x - origin->x;
        const float edgeY = end->y - origin->y;
        const float endSide = SHEN_FMA(edgeX, line->end.y - origin->y, -((line->end.x - origin->x) * edgeY));
        if (endSide * area < 0.0f) {
            const float startSide = SHEN_FMA(edgeX, line->start.y - origin->y, -((line->start.x - origin->x) * edgeY));
            if (startSide * area < 0.0f)
                return 0;
        }
    }
    return 1;
}

int32_t COLS_TestParallelogramLine(const void *first, const void *second) {
    float cornerSideA;
    float cornerSideB;
    float area;
    float px;
    float py;
    float qx;
    float qy;
    float bound;
    float p;
    float q;
    const CollisionParallelogram *box = ((const CollisionParallelogram *)(first));
    const CollisionQueryLine *line = ((const CollisionQueryLine *)(second));
    const float dx = line->start.x - line->end.x;
    const float dy = line->start.y - line->end.y;
    const float firstSide = SHEN_FMA(dx, box->edgeA.y, -(box->edgeA.x * dy));
    const float secondSide = SHEN_FMA(dx, box->edgeB.y, -(box->edgeB.x * dy));
    Vector2 firstCorner;
    firstCorner = box->origin;
    {
    Vector2 secondCorner;
    secondCorner.x = box->edgeB.x + box->origin.x;
    secondCorner.y = box->edgeB.y + box->origin.y;
    if (firstSide * secondSide < 0.0f) {
        firstCorner.x = box->edgeA.x + box->origin.x;
        firstCorner.y = box->edgeA.y + box->origin.y;
    } else {
        secondCorner.x += box->edgeA.x;
        secondCorner.y += box->edgeA.y;
    }
    cornerSideA = SHEN_FMA(dx, firstCorner.y - line->end.y, -((firstCorner.x - line->end.x) * dy));
    cornerSideB = SHEN_FMA(dx, secondCorner.y - line->end.y, -((secondCorner.x - line->end.x) * dy));
    if (cornerSideA * cornerSideB > 0.0f)
        return 0;
    area = SHEN_FMA(box->edgeA.x, box->edgeB.y, -(box->edgeB.x * box->edgeA.y));
    px = line->end.x - box->origin.x;
    py = line->end.y - box->origin.y;
    qx = line->start.x - box->origin.x;
    qy = line->start.y - box->origin.y;
    bound = area;
    p = SHEN_FMA(box->edgeA.x, py, -(px * box->edgeA.y));
    q = SHEN_FMA(box->edgeA.x, qy, -(qx * box->edgeA.y));
    if (bound < 0.0f) {
        bound = -bound;
        p = -p;
        q = -q;
    }
    if ((p < 0.0f && q < 0.0f) || (p > bound && q > bound))
        return 0;
    bound = -area;
    p = SHEN_FMA(box->edgeB.x, py, -(px * box->edgeB.y));
    q = SHEN_FMA(box->edgeB.x, qy, -(qx * box->edgeB.y));
    if (bound < 0.0f) {
        bound = -bound;
        p = -p;
        q = -q;
    }
    return !((p < 0.0f && q < 0.0f) || (p > bound && q > bound));
}
}

int32_t COLS_TestPointPoint(const void *first, const void *second) {
    const Vector2 *a = ((const Vector2 *)(first));
    const Vector2 *b = ((const Vector2 *)(second));
    return SHEN_FABS(a->x - b->x) < kCollisionPointTolerance && SHEN_FABS(a->y - b->y) < kCollisionPointTolerance;
}

int32_t COLS_TestCirclePoint(const void *first, const void *second) {
    const CollisionCircle *circle = ((const CollisionCircle *)(first));
    const Vector2 *point = ((const Vector2 *)(second));
    const float dx = circle->center.x - point->x;
    const float dy = circle->center.y - point->y;
    const float xSquared = dx * dx;
    const float ySquared = dy * dy;
    return !(ySquared + xSquared > circle->radius * circle->radius);
}

void COLS_RecordPolylineSegment(const void *source) {
    const float *const points = ((const float *)(source));
    g_collisionPolylineHit.mode = CQ_Line;
    g_collisionPolylineHit.end.x = points[0];
    g_collisionPolylineHit.end.y = points[1];
    g_collisionPolylineHit.start.x = points[2];
    g_collisionPolylineHit.start.y = points[3];
}

int32_t COLS_TestParallelogramPoint(const void *first, const void *second) {
    float dx;
    float dy;
    float firstSide;
    float secondSide;
    const CollisionParallelogram *box = ((const CollisionParallelogram *)(first));
    const Vector2 *point = ((const Vector2 *)(second));
    float area = SHEN_FMA(box->edgeA.x, box->edgeB.y, -(box->edgeA.y * box->edgeB.x));
    if (area == 0.0f) {
        CollisionQueryLine diagonal;
        diagonal.end = box->origin;
        diagonal.start.x = (box->edgeA.x + box->edgeB.x) + box->origin.x;
        diagonal.start.y = (box->edgeA.y + box->edgeB.y) + box->origin.y;
        return COLS_TestLinePoint(&diagonal, &(*point));
    }
    dx = point->x - box->origin.x;
    dy = point->y - box->origin.y;
    firstSide = SHEN_FMA(dx, box->edgeB.y, -(dy * box->edgeB.x));
    secondSide = -SHEN_FMA(dx, box->edgeA.y, -(dy * box->edgeA.x));
    if (!(area > 0.0f)) {
        firstSide = -firstSide;
        secondSide = -secondSide;
        area = -area;
    }
    return !(firstSide < 0.0f || firstSide > area || secondSide < 0.0f || secondSide > area);
}

#if SHENMUE_IS_S1
void COLS_NoOp_0(void) {
}
#endif

#if SHENMUE_IS_S1
void COLS_NoOp_1(void) {
}
#endif

#if SHENMUE_IS_S1
void COLS_NoOp_2(void) {
}
#endif

int32_t COLS_TestPolygonLine(const void *first, const void *second) {
    const CollisionQueryLine *line;
    float dx;
    float dy;
    float firstSide;
    int32_t index;
    float ax;
    float ay;
    float bx;
    float by;
    float area;
    const int32_t count = *((const int32_t *)(first));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(first)) + sizeof(count)));
    line = ((const CollisionQueryLine *)(second));
    if (count <= 2) {
        if (!count)
            return 0;
        if (count == 1)
            return COLS_TestLinePoint(second, points);
        return COLS_TestLineLine(second, points);
    }
    dx = line->start.x - line->end.x;
    dy = line->start.y - line->end.y;
    firstSide = SHEN_FMA(dx, points[0].y - line->end.y, -((points[0].x - line->end.x) * dy));
    index = 1;
    for (; index < count; ++index) {
        const float side = SHEN_FMA(dx, points[index].y - line->end.y, -((points[index].x - line->end.x) * dy));
        if (!(firstSide * side > 0.0f))
            break;
    }
    if (index == count)
        return 0;
    ax = points[1].x - points[0].x;
    ay = points[1].y - points[0].y;
    bx = points[2].x - points[1].x;
    by = points[2].y - points[1].y;
    area = SHEN_FMA(ax, by, -(bx * ay));
    for (index = 0; index < count; ++index) {
        const Vector2 *origin = &(points[index]);
        const Vector2 *end = &(points[index + 1 == count ? 0 : index + 1]);
        const float edgeX = end->x - origin->x;
        const float edgeY = end->y - origin->y;
        const float endSide = SHEN_FMA(edgeX, line->end.y - origin->y, -((line->end.x - origin->x) * edgeY));
        if (endSide * area < 0.0f) {
            const float startSide = SHEN_FMA(edgeX, line->start.y - origin->y, -((line->start.x - origin->x) * edgeY));
            if (startSide * area < 0.0f)
                return 0;
        }
    }
    return 1;
}

int32_t COLS_TestTriangleCircle(const void *first, const void *second) {
    const CollisionCircle *circle;
    float ax;
    float ay;
    float bx;
    float by;
    float area;
    float radiusSquared;
    bool outside;
    int32_t index;
    const Vector2 *const triangle = ((const Vector2 *)(first));
    circle = ((const CollisionCircle *)(second));
    ax = triangle[1].x - triangle[0].x;
    ay = triangle[1].y - triangle[0].y;
    bx = triangle[2].x - triangle[0].x;
    by = triangle[2].y - triangle[0].y;
    area = SHEN_FMA(ax, by, -(ay * bx));
    radiusSquared = circle->radius * circle->radius;
    outside = false;
    for (index = 0; index < 3; ++index) {
        float edgeX;
        float edgeY;
        float side;
        const Vector2 *origin = &(triangle[index]);
        const Vector2 *end = &(triangle[index == 2 ? 0 : index + 1]);
        const float dx = circle->center.x - origin->x;
        const float dy = circle->center.y - origin->y;
        if (!(SHEN_FMA(dy, dy, dx * dx) > radiusSquared))
            return 1;
        edgeX = end->x - origin->x;
        edgeY = end->y - origin->y;
        side = SHEN_FMA(dy, edgeX, -(dx * edgeY));
        if (area > 0.0f)
            side = -side;
        if (side > 0.0f) {
            float length;
            float projection;
            outside = true;
            length = SHEN_FMA(edgeY, edgeY, edgeX * edgeX);
            if (side * side > length * radiusSquared)
                return 0;
            projection = SHEN_FMA(dy, edgeY, dx * edgeX);
            if (!(projection < 0.0f) && !(projection > length))
                return 1;
        }
    }
    return !outside;
}

int32_t COLS_TestPolygonCircle(const void *first, const void *second) {
    const CollisionCircle *circle;
    float ax;
    float ay;
    float bx;
    float by;
    float area;
    float radiusSquared;
    bool outside;
    int32_t index;
    const int32_t count = *((const int32_t *)(first));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(first)) + sizeof(count)));
    circle = ((const CollisionCircle *)(second));
    if (count <= 2) {
        if (count == 2)
            return COLS_TestCircleLine(second, points);
        if (count == 1)
            return COLS_TestCirclePoint(second, points);
        return 0;
    }
    ax = points[1].x - points[0].x;
    ay = points[1].y - points[0].y;
    bx = points[2].x - points[0].x;
    by = points[2].y - points[0].y;
    area = SHEN_FMA(ax, by, -(ay * bx));
    radiusSquared = circle->radius * circle->radius;
    outside = false;
    for (index = 0; index < count; ++index) {
        float edgeX;
        float edgeY;
        float side;
        const Vector2 *origin = &(points[index]);
        const Vector2 *end = &(points[index + 1 == count ? 0 : index + 1]);
        const float dx = circle->center.x - origin->x;
        const float dy = circle->center.y - origin->y;
        if (!(SHEN_FMA(dy, dy, dx * dx) > radiusSquared))
            return 1;
        edgeX = end->x - origin->x;
        edgeY = end->y - origin->y;
        side = SHEN_FMA(dy, edgeX, -(dx * edgeY));
        if (area > 0.0f)
            side = -side;
        if (side > 0.0f) {
            float length;
            float projection;
            outside = true;
            length = SHEN_FMA(edgeY, edgeY, edgeX * edgeX);
            if (side * side > length * radiusSquared)
                return 0;
            projection = SHEN_FMA(dy, edgeY, dx * edgeX);
            if (!(projection < 0.0f) && !(projection > length))
                return 1;
        }
    }
    return !outside;
}

int32_t COLS_TestParallelogramCircle(const void *first, const void *second) {
    int32_t index;
    float x;
    float y;
    const CollisionParallelogram *box = ((const CollisionParallelogram *)(first));
    const CollisionCircle *circle = ((const CollisionCircle *)(second));
    const float radiusSquared = circle->radius * circle->radius;
    const float dx = circle->center.x - box->origin.x;
    const float dy = circle->center.y - box->origin.y;
    float area = SHEN_FMA(box->edgeA.x, box->edgeB.y, -(box->edgeB.x * box->edgeA.y));
    const float edgeDot = SHEN_FMA(box->edgeA.x, box->edgeB.x, box->edgeA.y * box->edgeB.y);
    bool outside = false;
    for (index = 0; index < 2; ++index) {
        float length;
        const Vector2 *edge = index ? &(box->edgeB) : &(box->edgeA);
        float bound = area;
        float side = SHEN_FMA(dy, edge->x, -(dx * edge->y));
        if (bound < 0.0f) {
            bound = -bound;
            side = -side;
        }
        length = SHEN_FMA(edge->y, edge->y, edge->x * edge->x);
        if (side < 0.0f) {
            float projection;
            if (side * side > radiusSquared * length)
                return 0;
            projection = SHEN_FMA(edge->y, dy, edge->x * dx);
            if (!(projection < 0.0f) && !(projection > length))
                return 1;
            outside = true;
        } else if (side > bound) {
            float projection;
            side -= bound;
            if (side * side > radiusSquared * length)
                return 0;
            projection = SHEN_FMA(edge->y, dy, edge->x * dx) - edgeDot;
            if (!(projection < 0.0f) && !(projection > length))
                return 1;
            outside = true;
        }
        area = -area;
    }
    if (!outside)
        return 1;
    x = circle->center.x - box->origin.x;
    y = circle->center.y - box->origin.y;
    if (radiusSquared > SHEN_FMA(x, x, y * y))
        return 1;
    x = (circle->center.x - box->origin.x) - box->edgeA.x;
    y = (circle->center.y - box->origin.y) - box->edgeA.y;
    if (radiusSquared > SHEN_FMA(x, x, y * y))
        return 1;
    x = (circle->center.x - box->origin.x) - box->edgeB.x;
    y = (circle->center.y - box->origin.y) - box->edgeB.y;
    if (radiusSquared > SHEN_FMA(x, x, y * y))
        return 1;
    x = ((circle->center.x - box->origin.x) - box->edgeA.x) - box->edgeB.x;
    y = ((circle->center.y - box->origin.y) - box->edgeA.y) - box->edgeB.y;
    return radiusSquared > SHEN_FMA(x, x, y * y);
}
#endif

#if defined(SHENMUE_S1_SHC)
#define COLS_AXIS_NEAR_ZERO(v) (((v) < 0.0f ? -(v) : (v)) < 1.0e-9f)
#else
#define COLS_AXIS_NEAR_ZERO(v) (SHEN_FABS(v) < kCollisionDegenerateSegmentTolerance)
#endif

int32_t COLS_TestCapsulePoint(const void *first, const void *second) {
    const CollisionQueryLine *capsule = (const CollisionQueryLine *)first;
    CollisionCircle circle;
    CollisionParallelogram box;
    circle.center = capsule->end;
    circle.radius = capsule->width;
    if (COLS_TestCirclePoint(&circle, second) == 1)
        return 1;
    if (COLS_AXIS_NEAR_ZERO(capsule->end.x - capsule->start.x) &&
        COLS_AXIS_NEAR_ZERO(capsule->end.y - capsule->start.y))
        return 0;
    circle.center = capsule->start;
    if (COLS_TestCirclePoint(&circle, second) == 1)
        return 1;

    COLS_BuildStripParallelogram(capsule, &box);
    return COLS_TestParallelogramPoint(&box, second);
}

#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t COLS_TestStripLineScalar(const void *first, const void *second);
#endif

int32_t COLS_TestCapsuleLine(const void *first, const void *second) {
    const CollisionQueryLine *capsule = (const CollisionQueryLine *)first;
    CollisionCircle circle;
    circle.center = capsule->end;
    circle.radius = capsule->width;
    if (COLS_TestCircleLine(&circle, second) == 1)
        return 1;
    if (COLS_AXIS_NEAR_ZERO(capsule->end.x - capsule->start.x) &&
        COLS_AXIS_NEAR_ZERO(capsule->end.y - capsule->start.y))
        return 0;
    circle.center = capsule->start;
    if (COLS_TestCircleLine(&circle, second) == 1)
        return 1;

#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    return COLS_TestStripLineScalar(capsule, second);
#else
    {
        CollisionParallelogram box;
        COLS_BuildStripParallelogram(capsule, &box);
        return COLS_TestParallelogramLine(&box, second);
    }
#endif
}

int32_t COLS_TestCapsuleCircle(const void *first, const void *second) {
    const CollisionQueryLine *capsule = (const CollisionQueryLine *)first;
    CollisionCircle circle;
    CollisionParallelogram box;
    circle.center = capsule->end;
    circle.radius = capsule->width;
    if (COLS_TestCircleCircle(&circle, second) == 1)
        return 1;
    if (COLS_AXIS_NEAR_ZERO(capsule->end.x - capsule->start.x) &&
        COLS_AXIS_NEAR_ZERO(capsule->end.y - capsule->start.y))
        return 0;
    circle.center = capsule->start;
    if (COLS_TestCircleCircle(&circle, second) == 1)
        return 1;

    COLS_BuildStripParallelogram(capsule, &box);
    return COLS_TestParallelogramCircle(&box, second);
}

void COLS_GetPolylineBoundsScalar(const void *source, CollisionBounds *bounds) {
    uint32_t index;
    const uint32_t count = *((const uint32_t *)(source));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(source)) + sizeof(count)));
    bounds->maximum = points[0];
    bounds->minimum = points[0];
    for (index = 1; index < count; ++index) {
        if (bounds->minimum.x > points[index].x)
            bounds->minimum.x = points[index].x;
        else if (points[index].x > bounds->maximum.x)
            bounds->maximum.x = points[index].x;
        if (bounds->minimum.y > points[index].y)
            bounds->minimum.y = points[index].y;
        else if (points[index].y > bounds->maximum.y)
            bounds->maximum.y = points[index].y;
    }
}

int32_t COLS_TestPolylinePointScalar(const void *first, const void *second) {
    uint32_t index;
    const uint32_t count = *((const uint32_t *)(first));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(first)) + sizeof(count)));
    if (!count)
        return 0;
    if (count == 1)
        return COLS_TestPointPoint(points, second);
    for (index = 1; index < count; ++index) {
        if (COLS_TestLinePoint(points + index - 1, second)) {
            COLS_RecordPolylineSegment(points + index - 1);
            return 1;
        }
    }
    return 0;
}

int32_t COLS_TestStripPolylineScalar(const void *first, const void *second) {
    CollisionParallelogram box;
    uint32_t index;
    const uint32_t count = *((const uint32_t *)(second));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(second)) + sizeof(count)));
    if (!count)
        return 0;

    COLS_BuildStripParallelogram(((const CollisionQueryLine *)(first)), &box);
    if (count == 1)
        return COLS_TestParallelogramPoint(&box, points);
    for (index = 1; index < count; ++index) {
        if (COLS_TestParallelogramLine(&box, points + index - 1)) {
            COLS_RecordPolylineSegment(points + index - 1);
            return 1;
        }
    }
    return 0;
}

int32_t COLS_TestPolylinePolyline(const void *first, const void *second) {
    CollisionBounds a;
    CollisionBounds b;
    uint32_t index;
    const uint32_t count = *((const uint32_t *)(second));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(second)) + sizeof(count)));
    if (!count)
        return 0;
    if (count == 1)
        return COLS_TestPolylinePointScalar(first, points);

    COLS_GetPolylineBoundsScalar(first, &a);
    COLS_GetPolylineBoundsScalar(second, &b);
    if (a.minimum.x > b.maximum.x || b.minimum.x > a.maximum.x || a.minimum.y > b.maximum.y || b.minimum.y > a.maximum.y)
        return 0;
    for (index = 1; index < count; ++index) {
        if (COLS_TestPolylineLine(first, points + index - 1)) {
            COLS_RecordPolylineSegment(points + index - 1);
            return 1;
        }
    }
    return 0;
}

int32_t COLS_TestCapsulePolyline(const void *first, const void *second) {
    const CollisionQueryLine *capsule;
    CollisionCircle circle;
    CollisionCircle other;
    const uint32_t count = *((const uint32_t *)(second));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(second)) + sizeof(count)));
    if (!count)
        return 0;
    if (count == 1)
        return COLS_TestCapsulePoint(first, points);
    capsule = ((const CollisionQueryLine *)(first));
    circle.radius = capsule->width;
    circle.center = capsule->end;
    if (capsule->end.x == capsule->start.x && capsule->end.y == capsule->start.y) {
        uint32_t index;
        for (index = 1; index < count; ++index) {
            if (COLS_TestCircleLine(&circle, points + index - 1)) {
                COLS_RecordPolylineSegment(points + index - 1);
                return 1;
            }
        }
        return 0;
    }
    other.radius = capsule->width;
    other.center = capsule->start;
    {
    uint32_t index = 1;
    for (; index < count; ++index) {
        if (COLS_TestCircleLine(&circle, points + index - 1) || COLS_TestCircleLine(&other, points + index - 1)) {
            COLS_RecordPolylineSegment(points + index - 1);
            return 1;
        }
    }
    }
    return COLS_TestStripPolylineScalar(first, second);
}

int32_t COLS_TestCapsuleTriangle(const void *first, const void *second) {
    const CollisionQueryLine *capsule = (const CollisionQueryLine *)first;
    CollisionCircle circle;
    CollisionParallelogram box;
    circle.center = capsule->end;
    circle.radius = capsule->width;
    if (COLS_TestTriangleCircle(second, &circle) == 1)
        return 1;
    if (COLS_AXIS_NEAR_ZERO(capsule->end.x - capsule->start.x) &&
        COLS_AXIS_NEAR_ZERO(capsule->end.y - capsule->start.y))
        return 0;
    circle.center = capsule->start;
    if (COLS_TestTriangleCircle(second, &circle) == 1)
        return 1;

    COLS_BuildStripParallelogram(capsule, &box);
    return COLS_TestParallelogramTriangle(&box, second);
}

int32_t COLS_TestCapsuleParallelogram(const void *first, const void *second) {
    const CollisionQueryLine *capsule = (const CollisionQueryLine *)first;
    CollisionCircle circle;
    CollisionParallelogram box;
    circle.center = capsule->end;
    circle.radius = capsule->width;
    if (COLS_TestParallelogramCircle(second, &circle) == 1)
        return 1;
    if (COLS_AXIS_NEAR_ZERO(capsule->end.x - capsule->start.x) &&
        COLS_AXIS_NEAR_ZERO(capsule->end.y - capsule->start.y))
        return 0;
    circle.center = capsule->start;
    if (COLS_TestParallelogramCircle(second, &circle) == 1)
        return 1;

    COLS_BuildStripParallelogram(capsule, &box);
    return COLS_TestParallelogramParallelogram(&box, second);
}

int32_t COLS_TestCapsulePolygon(const void *first, const void *second) {
    const CollisionQueryLine *capsule = (const CollisionQueryLine *)first;
    CollisionCircle circle;
    CollisionParallelogram box;
    circle.center = capsule->end;
    circle.radius = capsule->width;
    if (COLS_TestPolygonCircle(second, &circle) == 1)
        return 1;
    if (COLS_AXIS_NEAR_ZERO(capsule->end.x - capsule->start.x) &&
        COLS_AXIS_NEAR_ZERO(capsule->end.y - capsule->start.y))
        return 0;
    circle.center = capsule->start;
    if (COLS_TestPolygonCircle(second, &circle) == 1)
        return 1;

    COLS_BuildStripParallelogram(capsule, &box);
    return COLS_TestPolygonParallelogram(second, &box);
}

int32_t COLS_TestStripStrip(const void *first, const void *second) {
    CollisionParallelogram a;
    CollisionParallelogram b;
    COLS_BuildStripParallelogram(((const CollisionQueryLine *)(first)), &a);
    COLS_BuildStripParallelogram(((const CollisionQueryLine *)(second)), &b);
    return COLS_TestParallelogramParallelogram(&a, &b);
}

int32_t COLS_TestCapsuleStrip(register const void *first, const void *second) {
    CollisionCircle circle;
    const CollisionQueryLine *capsule;
    CollisionParallelogram box;
    COLS_BuildStripParallelogram(((const CollisionQueryLine *)(second)), &box);
    capsule = (const CollisionQueryLine *)first;
    circle.radius = capsule->width;
    circle.center = capsule->end;
    if (COLS_TestParallelogramCircle(&box, &circle) == 1)
        return 1;
    if (COLS_AXIS_NEAR_ZERO(capsule->end.x - capsule->start.x) &&
        COLS_AXIS_NEAR_ZERO(capsule->end.y - capsule->start.y))
        return 0;
    circle.center = capsule->start;
    if (COLS_TestParallelogramCircle(&box, &circle) == 1)
        return 1;
    return COLS_TestStripStrip(capsule, second);
}

int32_t COLS_TestCapsuleCapsule(const void *first, const void *second) {
    const CollisionQueryLine *capsule = (const CollisionQueryLine *)first;
    CollisionCircle circle;
    CollisionParallelogram box;
    circle.center = capsule->end;
    circle.radius = capsule->width;
    if (COLS_TestCapsuleCircle(second, &circle) == 1)
        return 1;
    circle.center = capsule->start;
    if (COLS_TestCapsuleCircle(second, &circle) == 1)
        return 1;

    COLS_BuildStripParallelogram(capsule, &box);
    return COLS_TestCapsuleParallelogram(second, &box);
}

#undef COLS_AXIS_NEAR_ZERO

#if defined(SHENMUE_S1_SHC)
#include "s1/collision_geometry_dc.h"

int32_t COLS_TestParallelogramCircleScalar(const CollisionParallelogramEdges *box, const CollisionCircle *circle) {
    Vector2 delta;
    float distance;
    float area;
    float edgeDot;
    float radiusSquared;
    int32_t index;
    int32_t outside;

    radiusSquared = circle->radius * circle->radius;
    delta.x = circle->center.x - box->origin.x;
    delta.y = circle->center.y - box->origin.y;
    area = box->edge[0].x * box->edge[1].y - box->edge[0].y * box->edge[1].x;
    edgeDot = SHEN_FMA(box->edge[0].x, box->edge[1].x, box->edge[0].y * box->edge[1].y);
    outside = 0;
    for (index = 0; index < 2; ++index) {
        float length;
        float projection;
        float side = box->edge[index].x * delta.y - box->edge[index].y * delta.x;
        float bound = area;
        if (bound < 0.0f) {
            bound = -bound;
            side = -side;
        }
        length = SHEN_FMA(box->edge[index].x, box->edge[index].x, box->edge[index].y * box->edge[index].y);
        if (side < 0.0f) {
            if (side * side > radiusSquared * length)
                return 0;
            projection = SHEN_FMA(box->edge[index].x, delta.x, box->edge[index].y * delta.y);
            if (!(projection < 0.0f) && !(projection > length))
                return 1;
            outside = 1;
        } else if (side > bound) {
            if ((side - bound) * (side - bound) > radiusSquared * length)
                return 0;
            projection = SHEN_FMA(box->edge[index].x, delta.x, box->edge[index].y * delta.y);
            if (!(projection - edgeDot < 0.0f) && !(projection - edgeDot > length))
                return 1;
            outside = 1;
        }
        area = -area;
    }
    if (!outside)
        return 1;

    delta.x = circle->center.x - box->origin.x;
    delta.y = circle->center.y - box->origin.y;
    distance = SHEN_FMA(delta.x, delta.x, delta.y * delta.y);
    if (radiusSquared > distance)
        return 1;
    delta.x = box->origin.x + box->edge[0].x;
    delta.y = box->origin.y + box->edge[0].y;
    delta.x = circle->center.x - delta.x;
    delta.y = circle->center.y - delta.y;
    distance = SHEN_FMA(delta.x, delta.x, delta.y * delta.y);
    if (radiusSquared > distance)
        return 1;
    delta.x = box->origin.x + box->edge[1].x;
    delta.y = box->origin.y + box->edge[1].y;
    delta.x = circle->center.x - delta.x;
    delta.y = circle->center.y - delta.y;
    distance = SHEN_FMA(delta.x, delta.x, delta.y * delta.y);
    if (radiusSquared > distance)
        return 1;
    delta.x = box->edge[0].x + box->edge[1].x;
    delta.y = box->edge[0].y + box->edge[1].y;
    delta.x = box->origin.x + delta.x;
    delta.y = box->origin.y + delta.y;
    delta.x = circle->center.x - delta.x;
    delta.y = circle->center.y - delta.y;
    distance = SHEN_FMA(delta.x, delta.x, delta.y * delta.y);
    if (radiusSquared > distance)
        return 1;
    return 0;
}
#endif

#if defined(SHENMUE_S1_SHC)
#pragma inline(IsDegenerateArea)
static int32_t IsDegenerateArea(float area) {
    float absoluteArea = area + -0.0f;
    if (absoluteArea < 0.0f)
        absoluteArea = 0.0f - area;
    return absoluteArea < kCollisionDegenerateAreaTolerance;
}

#pragma inline(FindOverlappingVertex)
static int32_t FindOverlappingVertex(const Vector2 *origin, const Vector2 *direction, float area, const Vector2 *vertices, int32_t count, int32_t reverse) {
    int32_t point;
    for (point = 0; point < count; ++point) {
        const float dx = vertices[point].x - origin->x;
        const float dy = vertices[point].y - origin->y;
        const float cross = reverse ? SHEN_FMA(dx, direction->y, -(direction->x * dy)) : direction->x * dy - direction->y * dx;
        if (!(area * cross < 0.0f))
            break;
    }
    return point;
}

#pragma inline(BuildTriangleEdges)
static float BuildTriangleEdges(const Vector2 *source, Vector2 edges[3]) {
    edges[0].x = source[1].x - source[0].x;
    edges[0].y = source[1].y - source[0].y;
    edges[1].x = source[2].x - source[1].x;
    edges[1].y = source[2].y - source[1].y;
    edges[2].x = source[0].x - source[2].x;
    edges[2].y = source[0].y - source[2].y;
    return SHEN_FMA(edges[2].x, edges[0].y, -(edges[0].x * edges[2].y));
}

int32_t COLS_TestTriangleTriangle(const void *first, const void *second) {
    const Vector2 *a = (const Vector2 *)first;
    const Vector2 *b = (const Vector2 *)second;
    float area;
    Vector2 edges[3];
    area = BuildTriangleEdges(a, edges);
    if (IsDegenerateArea(area))
        return 0;
    if (FindOverlappingVertex(&a[0], &edges[0], area, b, 3, 0) == 3)
        return 0;
    if (FindOverlappingVertex(&a[1], &edges[1], area, b, 3, 0) == 3)
        return 0;
    if (FindOverlappingVertex(&a[2], &edges[2], area, b, 3, 0) == 3)
        return 0;
    area = BuildTriangleEdges(b, edges);
    if (IsDegenerateArea(area))
        return 0;
    if (FindOverlappingVertex(&b[0], &edges[0], area, a, 3, 0) == 3)
        return 0;
    if (FindOverlappingVertex(&b[1], &edges[1], area, a, 3, 0) == 3)
        return 0;
    if (FindOverlappingVertex(&b[2], &edges[2], area, a, 3, 0) == 3)
        return 0;
    return 1;
}

int32_t COLS_TestParallelogramTriangle(const void *first, const void *second) {
    Vector2 corners[4];
    Vector2 edges[3];
    float area;
    const CollisionParallelogram *box = ((const CollisionParallelogram *)(first));
    const Vector2 *const triangle = ((const Vector2 *)(second));
    area = box->edgeA.x * box->edgeB.y - box->edgeA.y * box->edgeB.x;
    if (IsDegenerateArea(area))
        return 0;

    corners[0] = box->origin;
    corners[1].x = box->origin.x + box->edgeA.x;
    corners[1].y = box->origin.y + box->edgeA.y;
    corners[2].x = (box->origin.x + box->edgeA.x) + box->edgeB.x;
    corners[2].y = (box->origin.y + box->edgeA.y) + box->edgeB.y;
    corners[3].x = box->origin.x + box->edgeB.x;
    corners[3].y = box->origin.y + box->edgeB.y;
    if (FindOverlappingVertex(&corners[0], &box->edgeA, area, triangle, 3, 0) == 3)
        return 0;
    if (FindOverlappingVertex(&corners[1], &box->edgeB, area, triangle, 3, 0) == 3)
        return 0;
    if (FindOverlappingVertex(&corners[2], &box->edgeA, area, triangle, 3, 1) == 3)
        return 0;
    if (FindOverlappingVertex(&corners[3], &box->edgeB, area, triangle, 3, 1) == 3)
        return 0;
    area = BuildTriangleEdges(triangle, edges);
    if (IsDegenerateArea(area))
        return 0;
    if (FindOverlappingVertex(&triangle[0], &edges[0], area, corners, 4, 0) == 4)
        return 0;
    if (FindOverlappingVertex(&triangle[1], &edges[1], area, corners, 4, 0) == 4)
        return 0;
    if (FindOverlappingVertex(&triangle[2], &edges[2], area, corners, 4, 0) == 4)
        return 0;
    return 1;
}
#else
int32_t COLS_TestTriangleTriangle(const void *first, const void *second) {
    int32_t phase;
    const Vector2 *source = ((const Vector2 *)(first));
    const Vector2 *target = ((const Vector2 *)(second));
    for (phase = 0; phase < 2; ++phase) {
        float area;
        float absoluteArea;
        int32_t edge;
        Vector2 edges[3];
        edges[0].x = source[1].x - source[0].x;
        edges[0].y = source[1].y - source[0].y;
        edges[1].x = source[2].x - source[1].x;
        edges[1].y = source[2].y - source[1].y;
        edges[2].x = source[0].x - source[2].x;
        edges[2].y = source[0].y - source[2].y;
        area = SHEN_FMA(edges[2].x, edges[0].y, -(edges[0].x * edges[2].y));
        absoluteArea = area + -0.0f;
        if (absoluteArea < 0.0f)
            absoluteArea = 0.0f - area;
        if (absoluteArea < kCollisionDegenerateAreaTolerance)
            return 0;
        for (edge = 0; edge < 3; ++edge) {
            int32_t point = 0;
            for (; point < 3; ++point) {
                const float dx = target[point].x - source[edge].x;
                const float dy = target[point].y - source[edge].y;
                const float cross = edges[edge].x * dy - edges[edge].y * dx;
                if (!(area * cross < 0.0f))
                    break;
            }
            if (point == 3)
                return 0;
        }
        source = ((const Vector2 *)(second));
        target = ((const Vector2 *)(first));
    }
    return 1;
}

int32_t COLS_TestParallelogramTriangle(const void *first, const void *second) {
    float area;
    float absoluteArea;
    int32_t edge;
    const CollisionParallelogram *box = ((const CollisionParallelogram *)(first));
    const Vector2 *const triangle = ((const Vector2 *)(second));
    area = box->edgeA.x * box->edgeB.y - box->edgeA.y * box->edgeB.x;
    absoluteArea = area + -0.0f;
    if (absoluteArea < 0.0f)
        absoluteArea = 0.0f - area;
    if (absoluteArea < kCollisionDegenerateAreaTolerance)
        return 0;
    {
    Vector2 corners[4];
    corners[0] = box->origin;
    corners[1].x = box->origin.x + box->edgeA.x;
    corners[1].y = box->origin.y + box->edgeA.y;
    corners[2].x = (box->origin.x + box->edgeA.x) + box->edgeB.x;
    corners[2].y = (box->origin.y + box->edgeA.y) + box->edgeB.y;
    corners[3].x = box->origin.x + box->edgeB.x;
    corners[3].y = box->origin.y + box->edgeB.y;
    for (edge = 0; edge < 4; ++edge) {
        const Vector2 *direction = edge & 1 ? &(box->edgeB) : &(box->edgeA);
        int32_t point = 0;
        for (; point < 3; ++point) {
            const float dx = triangle[point].x - corners[edge].x;
            const float dy = triangle[point].y - corners[edge].y;
            const float cross = edge < 2 ? direction->x * dy - direction->y * dx : SHEN_FMA(dx, direction->y, -(direction->x * dy));
            if (!(area * cross < 0.0f))
                break;
        }
        if (point == 3)
            return 0;
    }
    {
    Vector2 edges[3];
    edges[0].x = triangle[1].x - triangle[0].x;
    edges[0].y = triangle[1].y - triangle[0].y;
    edges[1].x = triangle[2].x - triangle[1].x;
    edges[1].y = triangle[2].y - triangle[1].y;
    edges[2].x = triangle[0].x - triangle[2].x;
    edges[2].y = triangle[0].y - triangle[2].y;
    area = SHEN_FMA(edges[2].x, edges[0].y, -(edges[0].x * edges[2].y));
    absoluteArea = area + -0.0f;
    if (absoluteArea < 0.0f)
        absoluteArea = 0.0f - area;
    if (absoluteArea < kCollisionDegenerateAreaTolerance)
        return 0;
    {
    int32_t edge = 0;
    for (; edge < 3; ++edge) {
        int32_t point = 0;
        for (; point < 4; ++point) {
            const float dx = corners[point].x - triangle[edge].x;
            const float dy = corners[point].y - triangle[edge].y;
            const float cross = edges[edge].x * dy - edges[edge].y * dx;
            if (!(area * cross < 0.0f))
                break;
        }
        if (point == 4)
            return 0;
    }
    }
    return 1;
}
}
}
#endif

int32_t COLS_TestStripTriangle(const void *first, const void *second) {
    CollisionParallelogram box;
    COLS_BuildStripParallelogram(((const CollisionQueryLine *)(first)), &box);
    return COLS_TestParallelogramTriangle(&box, second);
}

#if defined(SHENMUE_S1_SHC)
#pragma inline(ParallelogramAxisOverlaps)
static int32_t ParallelogramAxisOverlaps(const CollisionParallelogram *owner, const CollisionParallelogram *other,
    const Vector2 *direction, const Vector2 *adjacent) {
    const Vector2 *edgeA = &other->edgeA;
    const Vector2 *edgeB = &other->edgeB;
    float firstProjection;
    float secondProjection;
    Vector2 corner;
    if ((direction->x * edgeA->y - direction->y * edgeA->x) *
        (direction->x * edgeB->y - direction->y * edgeB->x) < 0.0f) {
        corner.x = other->origin.x - owner->origin.x;
        corner.y = other->origin.y - owner->origin.y;
        corner.x += edgeA->x;
        corner.y += edgeA->y;
        firstProjection = direction->x * corner.y - direction->y * corner.x;
        corner.x = other->origin.x - owner->origin.x;
        corner.y = other->origin.y - owner->origin.y;
    } else {
        corner.x = other->origin.x - owner->origin.x;
        corner.y = other->origin.y - owner->origin.y;
        firstProjection = direction->x * corner.y - direction->y * corner.x;
        corner.x += edgeA->x;
        corner.y += edgeA->y;
    }
    corner.x += edgeB->x;
    corner.y += edgeB->y;
    secondProjection = direction->x * corner.y - direction->y * corner.x;
    if (firstProjection * secondProjection > 0.0f) {
        float bound = direction->x * adjacent->y - direction->y * adjacent->x;
        if (bound < 0.0f) {
            firstProjection = -firstProjection;
            secondProjection = -secondProjection;
            bound = -bound;
        }
        if (firstProjection < 0.0f || (firstProjection > bound && secondProjection > bound))
            return 0;
    }
    return 1;
}

int32_t COLS_TestParallelogramParallelogram(const void *first, const void *second) {
    const CollisionParallelogram *a = (const CollisionParallelogram *)first;
    const CollisionParallelogram *b = (const CollisionParallelogram *)second;
    if (!ParallelogramAxisOverlaps(a, b, &a->edgeA, &a->edgeB))
        return 0;
    if (!ParallelogramAxisOverlaps(a, b, &a->edgeB, &a->edgeA))
        return 0;
    if (!ParallelogramAxisOverlaps(b, a, &b->edgeA, &b->edgeB))
        return 0;
    return ParallelogramAxisOverlaps(b, a, &b->edgeB, &b->edgeA);
}
#else
int32_t COLS_TestParallelogramParallelogram(const void *first, const void *second) {
    int32_t axis;
    const CollisionParallelogram *a = ((const CollisionParallelogram *)(first));
    const CollisionParallelogram *b = ((const CollisionParallelogram *)(second));
    for (axis = 0; axis < 4; ++axis) {
        float firstProjection;
        float secondProjection;
        const CollisionParallelogram *owner = axis < 2 ? &((*a)) : &((*b));
        const CollisionParallelogram *other = axis < 2 ? &((*b)) : &((*a));
        const Vector2 *direction = axis & 1 ? &(owner->edgeB) : &(owner->edgeA);
        const Vector2 *adjacent = axis & 1 ? &(owner->edgeA) : &(owner->edgeB);
        const float crossA = direction->x * other->edgeA.y - direction->y * other->edgeA.x;
        const float crossB = direction->x * other->edgeB.y - direction->y * other->edgeB.x;
        Vector2 delta;
        delta.x = other->origin.x - owner->origin.x;
        delta.y = other->origin.y - owner->origin.y;
        {
        Vector2 firstCorner;
        firstCorner = delta;
        {
        Vector2 secondCorner;
        secondCorner.x = delta.x + other->edgeA.x;
        secondCorner.y = delta.y + other->edgeA.y;
        if (crossA * crossB < 0.0f) {
            firstCorner = secondCorner;
            secondCorner.x = delta.x + other->edgeB.x;
            secondCorner.y = delta.y + other->edgeB.y;
        } else {
            secondCorner.x += other->edgeB.x;
            secondCorner.y += other->edgeB.y;
        }
        firstProjection = direction->x * firstCorner.y - direction->y * firstCorner.x;
        secondProjection = direction->x * secondCorner.y - direction->y * secondCorner.x;
        if (firstProjection * secondProjection > 0.0f) {
            float bound = direction->x * adjacent->y - direction->y * adjacent->x;
            if (bound < 0.0f) {
                firstProjection = -firstProjection;
                secondProjection = -secondProjection;
                bound = -bound;
            }
            if (firstProjection < 0.0f || (firstProjection > bound && secondProjection > bound))
                return 0;
        }
    }
    }
    }
    return 1;
}
#endif

int32_t COLS_TestStripParallelogram(const void *first, const void *second) {
    CollisionParallelogram box;
    COLS_BuildStripParallelogram(((const CollisionQueryLine *)(first)), &box);
    return COLS_TestParallelogramParallelogram(&box, second);
}

#endif
