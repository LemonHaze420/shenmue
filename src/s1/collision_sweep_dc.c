#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/scene_memory_dc.h"
#include <mathf.h>
#include <string.h>
#include "common/float_bits_dc.h"

CollisionQueryVectorStorage g_collisionQueryVectorStorage = SHEN_ZERO;

#if !SHENMUE_IS_S1
struct CollisionPolygon {
    uint32_t count;
    Vector2 vertices[4];
};
#endif

uint16_t COLS_ArcTanFixed(float value) {
    float square;
    float angle;
    float scaled;
    float units;
#if SHENMUE_IS_S1
    float power;
    int32_t index;
#else
    float fourth;
    float sixth;
    float firstPower;
    float thirdPower;
    float fifthPower;
    float firstSum;
    float thirdSum;
    float fifthSum;
#endif
    int32_t result;
    float magnitude = SHEN_FABS(value);
    const bool negative = magnitude > value;
    int32_t quadrant = negative ? 12 : 4;
    bool reflected = false;
    float reduced;
    if (magnitude > SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[0])) {
        reduced = 1.0f / magnitude;
    } else {
        reflected = true;
        if (magnitude > 1.0f) {
            reduced = (magnitude + -1.0f) / (1.0f + magnitude);
        } else {
            float denominator;
            quadrant = 0;
            denominator = 1.0f + magnitude;
            if (magnitude > SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[1])) {
                reduced = (1.0f - magnitude) / denominator;
            } else {
                reduced = magnitude;
                reflected = false;
            }
        }
    }
#if SHENMUE_IS_S1
    square = reduced * reduced;
    power = reduced;
    angle = reduced;
    for (index = 0; index < 8; ++index) {
        power *= square;
        if (!(power > SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[4])))
            break;
        angle = SHEN_FMA(SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[7 + index]), power, angle);
    }
#else
    square = reduced * reduced;
    fourth = square * square;
    sixth = square * fourth;
    firstPower = reduced;
    thirdPower = reduced * square;
    fifthPower = fourth * reduced;
    firstSum = reduced;
    thirdSum = thirdPower * SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[4]);
    fifthSum = fifthPower * SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[5]);
    { int32_t group = 0;
for (; group < 2; ++group) {
        float firstCoefficient;
        float thirdCoefficient;
        float fifthCoefficient;
        firstPower *= sixth;
        thirdPower *= sixth;
        fifthPower *= sixth;
        firstCoefficient = SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[6 + group * 3]);
        thirdCoefficient = SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[7 + group * 3]);
        fifthCoefficient = SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[8 + group * 3]);
        firstSum = SHEN_DC_FMAF(firstCoefficient, firstPower, firstSum);
        thirdSum = SHEN_DC_FMAF(thirdCoefficient, thirdPower, thirdSum);
        fifthSum = SHEN_DC_FMAF(fifthCoefficient, fifthPower, fifthSum);
    }
}
    angle = (firstSum + thirdSum) + fifthSum;
#endif
    if (reflected)
        angle = -angle + SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[2]);
    if (negative)
        angle = -angle;
    angle += SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[3]);
#if SHENMUE_IS_S1
    scaled = SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[6]);
    units = SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[5]);
#else
    scaled = SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[13]);
    units = SHEN_DC_BITS_FLOAT(kCollisionArcTanConstants[12]);
#endif
    scaled = SHEN_DC_FMAF(units, angle, scaled);
    result = ((int32_t)(scaled));
    return ((uint16_t)(quadrant ? (((uint32_t)(quadrant)) << 12) - ((uint32_t)(result)) : result));
}

uint16_t COLS_ArcTan2Fixed(float first, float second) {
    float reduced;
    uint32_t quadrant;
    if (SHEN_FABS(first) > SHEN_FABS(second)) {
        const float reduced = second / -first;
        const uint32_t quadrant = first < 0.0f ? 0xc000U : 0x4000U;
        return ((uint16_t)(COLS_ArcTanFixed(reduced) + quadrant));
    }
    if (second == 0.0f)
        return 0;
    reduced = first / second;
    quadrant = second < 0.0f ? 0x8000U : 0U;
    return ((uint16_t)(COLS_ArcTanFixed(reduced) + quadrant));
}

int32_t COLS_EncodeSweepContact(float directionX, float directionY, float offsetX, float offsetY) {
    float dot;
    int32_t angle;
    float cross = -(directionY * offsetX);
    cross = SHEN_DC_FMAF(directionX, offsetY, cross);
    dot = directionY * offsetY;
    dot = SHEN_DC_FMAF(directionX, offsetX, dot);
    angle = COLS_ArcTan2Fixed(cross, dot);
    if (angle > 0x8000)
        angle -= 0x8000;
    if (angle > 0x4000)
        angle -= 0x8000;
    return angle;
}

int32_t COLS_IntersectCircleExit(float separation, const Vector2 *direction, const Vector2 *offset, CollisionSweepResult *result) {
    float length;
    float dot;
    float discriminant;
    float fraction;
    float x;
    float y;
    if (!(separation < 0.0f)) {
        result->flags.result = 2;
        return 0;
    }
    length = direction->x * direction->x;
    length = SHEN_DC_FMAF(direction->y, direction->y, length);
    if (length == 0.0f)
        return 0;
    dot = direction->x * offset->x;
    dot = SHEN_DC_FMAF(offset->y, direction->y, dot);
    discriminant = -(length * separation);
    discriminant = SHEN_DC_FMAF(dot, dot, discriminant);
    if (discriminant < 0.0f)
        discriminant = 0.0f;
    discriminant = SHEN_DC_SQRTF(discriminant);
    fraction = (discriminant - dot) / length;
    if (fraction < 0.0f || (result->flags.result != 0 && (result->flags.result != 1 || !(result->fraction > fraction))))
        return 0;
    result->flags.result = 1;
    result->fraction = fraction;
    if (!result->flags.hitRecordRequested)
        return 0;
    x = offset->x;
    y = offset->y;
    x = fraction * direction->x + x;
    y = SHEN_DC_FMAF(fraction, direction->y, y);
    result->hitRecord = COLS_EncodeSweepContact(direction->x, direction->y, x, y);
    return 1;
}

void COLS_TestAlternateRayCircle(void *rawQuery, const void *rawCircle) {
    float squared;
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    const CollisionCircle *circle = ((const CollisionCircle *)(rawCircle));
    Vector2 offset;
    offset.x = query->position.x - circle->center.x;
    offset.y = query->position.y - circle->center.y;
    squared = offset.y * offset.y;
    squared = SHEN_DC_FMAF(offset.x, offset.x, squared);
    COLS_IntersectCircleExit(squared - circle->radius * circle->radius, &query->direction, &offset, &query->CRQ_U1 result);
}

void COLS_TestAlternateSweptCirclePoint(void *rawQuery, const void *rawPoint) {
    float squared;
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
    const Vector2 *point = ((const Vector2 *)(rawPoint));
    Vector2 offset;
    offset.x = query->position.x - point->x;
    offset.y = query->position.y - point->y;
    squared = offset.y * offset.y;
    squared = SHEN_DC_FMAF(offset.x, offset.x, squared);
    COLS_IntersectCircleExit(squared - query->width * query->width, &query->direction, &offset, &query->CCSQ_U1 result);
}

void COLS_TestAlternateSweptCircleCircle(void *rawQuery, const void *rawCircle) {
    Vector2 offset;
    float squared;
    float radius;
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
    const CollisionCircle *circle = ((const CollisionCircle *)(rawCircle));
    if (query->CCSQ_U1 result.flags.result == 2)
        return;
    offset.x = query->position.x - circle->center.x;
    offset.y = query->position.y - circle->center.y;
    squared = offset.y * offset.y;
    squared = SHEN_DC_FMAF(offset.x, offset.x, squared);
    radius = query->width + circle->radius;
    COLS_IntersectCircleExit(squared - radius * radius, &query->direction, &offset, &query->CCSQ_U1 result);
}

void COLS_TestRayLine(void *rawQuery, const void *rawLine) {
    float cross;
    float fraction;
    float determinant;
    Vector2 offset;
    float projection;
    float projectedDirection;
    float squared;
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    const CollisionQueryLine *line = ((const CollisionQueryLine *)(rawLine));
    Vector2 edge;
    edge.x = line->start.x - line->end.x;
    edge.y = line->start.y - line->end.y;
    if (edge.x == 0.0f && edge.y == 0.0f) {
        COLS_TestRayPoint(rawQuery, rawLine);
        return;
    }
    determinant = -(query->direction.y * edge.x);
    determinant = SHEN_DC_FMAF(query->direction.x, edge.y, determinant);
    offset.x = query->position.x - line->end.x;
    offset.y = query->position.y - line->end.y;
    if (determinant != 0.0f) {
        float cross;
        float fraction;
        float segmentFraction = -(query->direction.y * offset.x);
        segmentFraction = SHEN_DC_FMAF(query->direction.x, offset.y, segmentFraction);
        segmentFraction /= determinant;
        if (segmentFraction < 0.0f || segmentFraction > 1.0f)
            return;
        cross = -(offset.y * edge.x);
        cross = SHEN_DC_FMAF(offset.x, edge.y, cross);
        fraction = -(cross / determinant);
        if (fraction < 0.0f ||
            (query->CRQ_U1 result.flags.result != 0 && (query->CRQ_U1 result.flags.result != 1 || !(query->CRQ_U1 result.fraction > fraction))))
            return;
        query->CRQ_U1 result.fraction = fraction;
        query->CRQ_U1 result.flags.result = 1;
        if (query->CRQ_U1 result.flags.hitRecordRequested)
            query->CRQ_U1 result.hitRecord = COLS_EncodeSweepContact(query->direction.x, query->direction.y, edge.y, -edge.x);
        return;
    }
    cross = -(offset.y * edge.x);
    cross = SHEN_DC_FMAF(offset.x, edge.y, cross);
    if (cross != 0.0f)
        return;
    projection = edge.x * offset.x;
    projection = SHEN_DC_FMAF(edge.y, offset.y, projection);
    projectedDirection = edge.x * query->direction.x;
    projectedDirection = SHEN_DC_FMAF(edge.y, query->direction.y, projectedDirection);
    squared = edge.x * edge.x;
    squared = SHEN_DC_FMAF(edge.y, edge.y, squared);
    if (!(projection < 0.0f) && !(projection > squared)) {
        query->CRQ_U1 result.flags.result = 2;
        return;
    }
    if (projectedDirection == 0.0f)
        return;
    fraction = -projection;
    if (!(projection < 0.0f))
        fraction = -(fraction + squared);
    fraction /= projectedDirection;
    if (fraction < 0.0f || (query->CRQ_U1 result.flags.result != 0 && (query->CRQ_U1 result.flags.result != 1 || !(query->CRQ_U1 result.fraction > fraction))))
        return;
    query->CRQ_U1 result.flags.result = 1;
    query->CRQ_U1 result.fraction = fraction;
    if (query->CRQ_U1 result.flags.hitRecordRequested)
        query->CRQ_U1 result.hitRecord = 0x4000;
}

void COLS_TestRayPolyline(void *rawQuery, const void *rawPolyline) {
    Vector2 minimum;
    Vector2 maximum;
    bool recorded;
    uint32_t index;
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    const uint32_t count = *((const uint32_t *)(rawPolyline));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(rawPolyline)) + sizeof(count)));
    if (query->CRQ_U1 result.flags.result == 2 || !count)
        return;
    if (count == 1) {
        COLS_TestRayPoint(rawQuery, points);
        return;
    }
    minimum = query->position;
    maximum = minimum;
    if (query->direction.x > 0.0f)
        maximum.x += query->direction.x;
    else
        minimum.x += query->direction.x;
    if (query->direction.y > 0.0f)
        maximum.y += query->direction.y;
    else
        minimum.y += query->direction.y;
    recorded = false;
    for (index = 1; index < count; ++index) {
        const Vector2 *first = &(points[index - 1]);
        const Vector2 *second = &(points[index]);
        if (second->x > first->x) {
            if (minimum.x > second->x || first->x > maximum.x)
                continue;
        } else if (minimum.x > first->x || second->x > maximum.x) {
            continue;
        }
        if (second->y > first->y) {
            if (minimum.y > second->y || first->y > maximum.y)
                continue;
        } else if (minimum.y > first->y || second->y > maximum.y) {
            continue;
        }
        COLS_TestRayLine(rawQuery, &(*first));
        if (query->CRQ_U1 result.flags.result == 2) {
            COLS_RecordPolylineSegment(&(*first));
            return;
        }
        if (query->CRQ_U1 result.flags.result == 1 && !recorded) {
            recorded = true;
            COLS_RecordPolylineSegment(&(*first));
        }
    }
}

void COLS_TestRayStripEdges(void *rawQuery, SHEN_CONST CollisionQueryLine *strip) {
    CollisionParallelogram box;
    CollisionQueryLine side;
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    if (query->CRQ_U1 result.flags.result == 2)
        return;

    COLS_BuildStripParallelogram(strip, &box);
    if (COLS_TestParallelogramPoint(&box, &query->position) == 1) {
        query->CRQ_U1 result.flags.result = 2;
        return;
    }
    side.end = box.origin;
    side.start.x = box.origin.x + box.edgeB.x;
    side.start.y = box.origin.y + box.edgeB.y;
    side.width = 0.0f;
    COLS_TestRayLine(rawQuery, &side);
    side.end.x += box.edgeA.x;
    side.end.y += box.edgeA.y;
    side.start.x += box.edgeA.x;
    side.start.y += box.edgeA.y;
    COLS_TestRayLine(rawQuery, &side);
}

void COLS_TestSweptCircleLineUnchecked(void *rawQuery, const void *rawLine) {
    float squared;
    Vector2 lastOffset;
    float lastSeparation;
    Vector2 firstOffset;
    float firstSeparation;
    CollisionRayQuery ray;
    CollisionQueryLine strip;
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
    const CollisionQueryLine *line = ((const CollisionQueryLine *)(rawLine));
    if (line->end.x == line->start.x && line->end.y == line->start.y) {
        COLS_TestSweptCirclePoint(rawQuery, rawLine);
        return;
    }
    squared = query->width * query->width;
    lastOffset.x = query->position.x - line->start.x;
    lastOffset.y = query->position.y - line->start.y;
    lastSeparation = (-squared + lastOffset.x * lastOffset.x) + lastOffset.y * lastOffset.y;
    firstOffset.x = query->position.x - line->end.x;
    firstOffset.y = query->position.y - line->end.y;
    firstSeparation = (-squared + firstOffset.x * firstOffset.x) + firstOffset.y * firstOffset.y;
    COLS_IntersectCircleEntry(firstSeparation, &query->direction, &firstOffset, &query->CCSQ_U1 result);
    if (query->CCSQ_U1 result.flags.result == 2)
        return;
    COLS_IntersectCircleEntry(lastSeparation, &query->direction, &lastOffset, &query->CCSQ_U1 result);
    if (query->CCSQ_U1 result.flags.result == 2)
        return;
    ray.CRQ_U type = CQ_Unknown9;
    ray.direction = query->direction;
    ray.CRQ_U1 result = query->CCSQ_U1 result;
    ray.position = query->position;
    strip.end = line->end;
    strip.start = line->start;
    strip.width = query->width;
    COLS_TestRayStripEdges(&ray, &strip);
    query->CCSQ_U1 result = ray.CRQ_U1 result;
}

void COLS_TestSweptCircleLine(void *rawQuery, const void *rawLine) {
    const CollisionCircleSweepQuery *query = ((const CollisionCircleSweepQuery *)(rawQuery));
    const CollisionQueryLine *line = ((const CollisionQueryLine *)(rawLine));
    Vector2 minimum;
    Vector2 maximum;
    minimum = query->position;
    maximum = minimum;
    if (query->direction.x > 0.0f)
        maximum.x += query->direction.x;
    else
        minimum.x += query->direction.x;
    if (query->direction.y > 0.0f)
        maximum.y += query->direction.y;
    else
        minimum.y += query->direction.y;
    maximum.x += query->width;
    maximum.y += query->width;
    minimum.x -= query->width;
    minimum.y -= query->width;
    if (line->start.x > line->end.x) {
        if (line->end.x > maximum.x || minimum.x > line->start.x)
            return;
    } else if (line->start.x > maximum.x || minimum.x > line->end.x) {
        return;
    }
    if (line->start.y > line->end.y) {
        if (line->end.y > maximum.y || minimum.y > line->start.y)
            return;
    } else if (line->start.y > maximum.y || minimum.y > line->end.y) {
        return;
    }
    COLS_TestSweptCircleLineUnchecked(rawQuery, rawLine);
}

void COLS_TestSweptCirclePolyline(void *rawQuery, const void *rawPolyline) {
    Vector2 minimum;
    Vector2 maximum;
    bool recorded;
    uint32_t index;
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
    const uint32_t count = *((const uint32_t *)(rawPolyline));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(rawPolyline)) + sizeof(count)));
    if (query->CCSQ_U1 result.flags.result == 2 || !count)
        return;
    if (count == 1) {
        COLS_TestSweptCirclePoint(rawQuery, points);
        return;
    }
    minimum = query->position;
    maximum = minimum;
    if (query->direction.x > 0.0f)
        maximum.x += query->direction.x;
    else
        minimum.x += query->direction.x;
    if (query->direction.y > 0.0f)
        maximum.y += query->direction.y;
    else
        minimum.y += query->direction.y;
    minimum.x -= query->width;
    minimum.y -= query->width;
    maximum.x += query->width;
    maximum.y += query->width;
    recorded = false;
    for (index = 1; index < count; ++index) {
        const Vector2 *first = &(points[index - 1]);
        const Vector2 *second = &(points[index]);
        if (second->x > first->x) {
            if (minimum.x > second->x || first->x > maximum.x)
                continue;
        } else if (minimum.x > first->x || second->x > maximum.x) {
            continue;
        }
        if (second->y > first->y) {
            if (minimum.y > second->y || first->y > maximum.y)
                continue;
        } else if (minimum.y > first->y || second->y > maximum.y) {
            continue;
        }
        COLS_TestSweptCircleLineUnchecked(rawQuery, &(*first));
        if (query->CCSQ_U1 result.flags.result == 2) {
            COLS_RecordPolylineSegment(&(*first));
            return;
        }
        if (query->CCSQ_U1 result.flags.result == 1 && !recorded) {
            recorded = true;
            COLS_RecordPolylineSegment(&(*first));
        }
    }
}

void COLS_TestAlternateRayLine(void *rawQuery, const void *rawLine) {
    Vector2 edge;
    float determinant;
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    const CollisionQueryLine *line = ((const CollisionQueryLine *)(rawLine));
    if (query->CRQ_U1 result.flags.result == 2)
        return;
#if SHENMUE_IS_S1
    if (!COLS_TestLinePoint(rawLine, &query->position)) {
#else
    if (!COLS_TestLinePointScalar(rawLine, &query->position)) {
#endif
        query->CRQ_U1 result.flags.result = 2;
        return;
    }
    edge.x = line->start.x - line->end.x;
    edge.y = line->start.y - line->end.y;
#if SHENMUE_IS_S1
    if (SHEN_FABS(edge.x) < kCollisionDegenerateSegmentTolerance && SHEN_FABS(edge.y) < kCollisionDegenerateSegmentTolerance) {
#else
    if (edge.x == 0.0f && edge.y == 0.0f) {
#endif
        COLS_TestAlternateRayPoint(rawQuery, rawLine);
        return;
    }
    determinant = query->direction.x * edge.y - query->direction.y * edge.x;
#if SHENMUE_IS_S1
    if (SHEN_FABS(determinant) < kCollisionDegenerateSegmentTolerance) {
        COLS_TestRayPoint(rawQuery, &line->end);
        COLS_TestRayPoint(rawQuery, &line->start);
        return;
    }
#else
    if (determinant == 0.0f)
        return;
#endif
    if (query->CRQ_U1 result.flags.result != 0 && (query->CRQ_U1 result.flags.result != 1 || !(query->CRQ_U1 result.fraction > 0.0f)))
        return;
    query->CRQ_U1 result.flags.result = 1;
    query->CRQ_U1 result.fraction = 0.0f;
    if (query->CRQ_U1 result.flags.hitRecordRequested)
        query->CRQ_U1 result.hitRecord = COLS_EncodeSweepContact(query->direction.x, query->direction.y, edge.y, -edge.x);
}

void COLS_TestAlternateRayPolyline(void *rawQuery, const void *rawPolyline) {
    uint32_t index;
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    const uint32_t count = *((const uint32_t *)(rawPolyline));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(rawPolyline)) + sizeof(count)));
    if (query->CRQ_U1 result.flags.result == 2 || !count)
        return;
    if (count == 1) {
        COLS_TestAlternateRayPoint(rawQuery, points);
        return;
    }
    for (index = 1; index < count; ++index) {
#if SHENMUE_IS_S1
        if (COLS_TestLinePoint(points + index - 1, &query->position) == 1) {
#else
        if (COLS_TestLinePointScalar(points + index - 1, &query->position) == 1) {
#endif
            COLS_RecordPolylineSegment(points + index - 1);
            COLS_TestAlternateRayLine(rawQuery, points + index - 1);
            return;
        }
    }
    query->CRQ_U1 result.flags.result = 2;
}

void COLS_TestAlternateSweptCircleLine(void *rawQuery, const void *rawLine) {
    CollisionCircleSweepQuery reverse;
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
#if SHENMUE_IS_S1
    CollisionCircle circle;
    circle.radius = query->width;
    circle.center = query->position;
    if (!COLS_TestCircleLine(&circle, rawLine)) {
        query->CCSQ_U1 result.flags.result = 2;
        return;
    }
#endif

    reverse.CCSQ_U type = CQ_Unknown10;
    reverse.CCSQ_U1 result.flags.result = 0;
    reverse.CCSQ_U1 result.flags.alternate = 0;
    reverse.CCSQ_U1 result.flags.hitRecordRequested = query->CCSQ_U1 result.flags.hitRecordRequested;
    reverse.CCSQ_U1 result.fraction = 1e+37f;
    reverse.CCSQ_U1 result.hitRecord = 0;
    reverse.direction.x = -query->direction.x;
    reverse.direction.y = -query->direction.y;
    reverse.position.x = query->position.x + query->direction.x;
#if SHENMUE_IS_S1
    reverse.position.y = query->position.y + query->direction.y;
#else
    reverse.position.x = query->position.y + query->direction.y;
#endif
    reverse.width = query->width;
    COLS_TestSweptCircleLine(&reverse, rawLine);
    if (reverse.CCSQ_U1 result.flags.result == 0 || (reverse.CCSQ_U1 result.flags.result == 1 && reverse.CCSQ_U1 result.fraction > 1.0f)) {
        query->CCSQ_U1 result.flags.result = 2;
    } else if (reverse.CCSQ_U1 result.flags.result == 1) {
        query->CCSQ_U1 result.flags.result = 1;
        query->CCSQ_U1 result.fraction = -reverse.CCSQ_U1 result.fraction + 1.0f;
        query->CCSQ_U1 result.hitRecord = reverse.CCSQ_U1 result.hitRecord;
    } else if (reverse.CCSQ_U1 result.flags.result == 2) {
        query->CCSQ_U1 result.flags.result = 0;
    }
}

void COLS_TestAlternateSweptCirclePolyline(void *rawQuery, const void *rawPolyline) {
    CollisionCircleSweepQuery reverse;
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
#if SHENMUE_IS_S1
    CollisionCircle circle;
    circle.radius = query->width;
    circle.center = query->position;
    if (!COLS_TestCirclePolylineScalar(&circle, rawPolyline)) {
        query->CCSQ_U1 result.flags.result = 2;
        return;
    }
#endif

    reverse.CCSQ_U type = CQ_Unknown10;
    reverse.CCSQ_U1 result.flags.result = 0;
    reverse.CCSQ_U1 result.flags.alternate = 0;
    reverse.CCSQ_U1 result.flags.hitRecordRequested = query->CCSQ_U1 result.flags.hitRecordRequested;
    reverse.CCSQ_U1 result.fraction = 1e+37f;
    reverse.CCSQ_U1 result.hitRecord = 0;
    reverse.direction.x = -query->direction.x;
    reverse.direction.y = -query->direction.y;
    reverse.position.x = query->position.x + query->direction.x;
#if SHENMUE_IS_S1
    reverse.position.y = query->position.y + query->direction.y;
#else
    reverse.position.x = query->position.y + query->direction.y;
#endif
    reverse.width = query->width;
    COLS_TestSweptCirclePolylineScalar(&reverse, rawPolyline);
    if (reverse.CCSQ_U1 result.flags.result == 0 || (reverse.CCSQ_U1 result.flags.result == 1 && reverse.CCSQ_U1 result.fraction > 1.0f)) {
        query->CCSQ_U1 result.flags.result = 2;
    } else if (reverse.CCSQ_U1 result.flags.result == 1) {
        query->CCSQ_U1 result.flags.result = 1;
        query->CCSQ_U1 result.fraction = -reverse.CCSQ_U1 result.fraction + 1.0f;
        query->CCSQ_U1 result.hitRecord = reverse.CCSQ_U1 result.hitRecord;
    }
}

void COLS_TestRayTriangle(void *rawQuery, const void *rawTriangle) {
    CollisionQueryLine edge;
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    const Vector2 *const triangle = ((const Vector2 *)(rawTriangle));
    if (query->CRQ_U1 result.flags.result == 2)
        return;
    if (COLS_TestTrianglePoint(rawTriangle, &query->position) == 1) {
        query->CRQ_U1 result.flags.result = 2;
        return;
    }
    edge.end = triangle[0];
    edge.start = triangle[1];
    edge.width = 0.0f;
    COLS_TestRayLine(rawQuery, &edge);
    edge.start = triangle[2];
    COLS_TestRayLine(rawQuery, &edge);
    edge.end = triangle[1];
    COLS_TestRayLine(rawQuery, &edge);
}

void COLS_TestAlternateRayTriangle(void *rawQuery, const void *rawTriangle) {
    CollisionQueryLine edge;
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    const Vector2 *const triangle = ((const Vector2 *)(rawTriangle));
    if (query->CRQ_U1 result.flags.result == 2)
        return;
    if (!COLS_TestTrianglePoint(rawTriangle, &query->position)) {
        query->CRQ_U1 result.flags.result = 2;
        return;
    }
    edge.end = triangle[0];
    edge.start = triangle[1];
    edge.width = 0.0f;
    COLS_TestRayLine(rawQuery, &edge);
    edge.start = triangle[2];
    COLS_TestRayLine(rawQuery, &edge);
    edge.end = triangle[1];
    COLS_TestRayLine(rawQuery, &edge);
}

void COLS_TestRayParallelogram(void *rawQuery, const void *rawBox) {
    Vector2 corner;
    CollisionQueryLine edge;
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    const CollisionParallelogram *box = ((const CollisionParallelogram *)(rawBox));
    if (query->CRQ_U1 result.flags.result == 2)
        return;
    if (COLS_TestParallelogramPoint(rawBox, &query->position) == 1) {
        query->CRQ_U1 result.flags.result = 2;
        return;
    }
    edge.end = box->origin;
    edge.start.x = box->origin.x + box->edgeA.x;
    edge.start.y = box->origin.y + box->edgeA.y;
    edge.width = 0.0f;
    COLS_TestRayLine(rawQuery, &edge);
    corner.x = edge.start.x + box->edgeB.x;
    corner.y = edge.start.y + box->edgeB.y;
    edge.start.x = box->origin.x + box->edgeB.x;
    edge.start.y = box->origin.y + box->edgeB.y;
    COLS_TestRayLine(rawQuery, &edge);
    edge.end = corner;
    COLS_TestRayLine(rawQuery, &edge);
    edge.start.x = box->origin.x + box->edgeA.x;
    edge.start.y = box->origin.y + box->edgeA.y;
    COLS_TestRayLine(rawQuery, &edge);
}

void COLS_TestAlternateRayParallelogram(void *rawQuery, const void *rawBox) {
    Vector2 corner;
    CollisionQueryLine edge;
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    const CollisionParallelogram *box = ((const CollisionParallelogram *)(rawBox));
    if (query->CRQ_U1 result.flags.result == 2)
        return;
    if (!COLS_TestParallelogramPoint(rawBox, &query->position)) {
        query->CRQ_U1 result.flags.result = 2;
        return;
    }
    edge.end = box->origin;
    edge.start.x = box->origin.x + box->edgeA.x;
    edge.start.y = box->origin.y + box->edgeA.y;
    edge.width = 0.0f;
    COLS_TestRayLine(rawQuery, &edge);
    corner.x = edge.start.x + box->edgeB.x;
    corner.y = edge.start.y + box->edgeB.y;
    edge.start.x = box->origin.x + box->edgeB.x;
    edge.start.y = box->origin.y + box->edgeB.y;
    COLS_TestRayLine(rawQuery, &edge);
    edge.end = corner;
    COLS_TestRayLine(rawQuery, &edge);
    edge.start.x = box->origin.x + box->edgeA.x;
    edge.start.y = box->origin.y + box->edgeA.y;
    COLS_TestRayLine(rawQuery, &edge);
}

void COLS_TestRayPolygon(void *rawQuery, const void *rawPolygon) {
    const Vector2 *points;
    CollisionBounds bounds;
    CollisionBounds rayBounds;
    float one;
    uint32_t count;
    CollisionQueryLine edge;
    uint32_t index;
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    if (query->CRQ_U1 result.flags.result == 2)
        return;

    COLS_GetPolygonBounds(rawPolygon, &bounds);
    rayBounds.minimum = query->position;
    rayBounds.maximum = query->position;
    one = 1.0f;
    if (query->direction.x < 0.0f) {
        rayBounds.minimum.x = SHEN_DC_FMAF(one, query->direction.x, rayBounds.minimum.x);
    } else {
        rayBounds.maximum.x = SHEN_DC_FMAF(one, query->direction.x, rayBounds.maximum.x);
    }
    if (query->direction.y < 0.0f) {
        rayBounds.minimum.y = SHEN_DC_FMAF(one, query->direction.y, rayBounds.minimum.y);
    } else {
        rayBounds.maximum.y = SHEN_DC_FMAF(one, query->direction.y, rayBounds.maximum.y);
    }
    if (rayBounds.minimum.x > bounds.maximum.x || bounds.minimum.x > rayBounds.maximum.x || rayBounds.minimum.y > bounds.maximum.y ||
        bounds.minimum.y > rayBounds.maximum.y)
        return;
    if (COLS_TestPolygonPoint(rawPolygon, &query->position) == 1) {
        query->CRQ_U1 result.flags.result = 2;
        return;
    }
    count = *((const uint32_t *)(rawPolygon));
    points = ((const Vector2 *)(((const SHEN_BYTE *)(rawPolygon)) + sizeof(count)));
    edge.end = points[count - 1];
    edge.start.x = 0.0f;
    edge.start.y = 0.0f;
    edge.width = 0.0f;
    for (index = 0; index < count; ++index) {
        edge.start = points[index];
        COLS_TestRayLine(rawQuery, &edge);
        edge.end = edge.start;
    }
}

void COLS_TestAlternateRayPolygon(void *rawQuery, const void *rawPolygon) {
    const Vector2 *points;
    uint32_t count;
    CollisionQueryLine edge;
    uint32_t index;
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    if (query->CRQ_U1 result.flags.result == 2)
        return;
    if (!COLS_TestPolygonPoint(rawPolygon, &query->position)) {
        query->CRQ_U1 result.flags.result = 2;
        return;
    }
    count = *((const uint32_t *)(rawPolygon));
    points = ((const Vector2 *)(((const SHEN_BYTE *)(rawPolygon)) + sizeof(count)));
    edge.end = points[count - 1];
    edge.start.x = 0.0f;
    edge.start.y = 0.0f;
    edge.width = 0.0f;
    for (index = 0; index < count; ++index) {
        edge.start = points[index];
        COLS_TestRayLine(rawQuery, &edge);
        edge.end = edge.start;
    }
}

float COLS_GetTriangleSignedArea(const Vector2 *triangle, CollisionQueryLine *degenerateLine) {
    float area;
    Vector2 first;
    Vector2 second;
    second.x = triangle[2].x - triangle[0].x;
    second.y = triangle[2].y - triangle[0].y;
    first.x = triangle[1].x - triangle[0].x;
    first.y = triangle[1].y - triangle[0].y;
    area = first.x * second.y - first.y * second.x;
#if SHENMUE_IS_S1
    if (SHEN_FABS(area) < kCollisionDegenerateAreaTolerance) {
#else
    if (area == 0.0f) {
#endif
        float dot = first.y * second.y;
        dot = SHEN_DC_FMAF(second.x, first.x, dot);
        if (dot < 0.0f) {
            degenerateLine->end = triangle[1];
            degenerateLine->start = triangle[2];
        } else {
            Vector2 toFirst;
            Vector2 toSecond;
            float firstSquared;
            float secondSquared;
            degenerateLine->end = triangle[0];
            toFirst.x = triangle[0].x - triangle[1].x;
            toFirst.y = triangle[0].y - triangle[1].y;
            toSecond.x = triangle[0].x - triangle[2].x;
            toSecond.y = triangle[0].y - triangle[2].y;
            firstSquared = toFirst.y * toFirst.y;
            firstSquared = SHEN_DC_FMAF(toFirst.x, toFirst.x, firstSquared);
            secondSquared = toSecond.y * toSecond.y;
            secondSquared = SHEN_DC_FMAF(toSecond.x, toSecond.x, secondSquared);
            degenerateLine->start = firstSquared > secondSquared ? triangle[1] : triangle[2];
        }
    }
    return area;
}

void COLS_TestAlternateSweptCircleTriangle(void *rawQuery, const void *rawTriangle) {
    CollisionCircleSweepQuery reverse;
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
#if SHENMUE_IS_S1
    CollisionCircle circle;
    circle.radius = query->width;
    circle.center = query->position;
    if (!COLS_TestTriangleCircle(rawTriangle, &circle)) {
        query->CCSQ_U1 result.flags.result = 2;
        return;
    }
#endif

    reverse.CCSQ_U type = CQ_Unknown10;
    reverse.CCSQ_U1 result.flags.result = 0;
    reverse.CCSQ_U1 result.flags.alternate = 0;
    reverse.CCSQ_U1 result.flags.hitRecordRequested = query->CCSQ_U1 result.flags.hitRecordRequested;
    reverse.CCSQ_U1 result.fraction = 1e+37f;
    reverse.CCSQ_U1 result.hitRecord = 0;
    reverse.direction.x = -query->direction.x;
    reverse.direction.y = -query->direction.y;
    reverse.position.x = query->position.x + query->direction.x;
#if SHENMUE_IS_S1
    reverse.position.y = query->position.y + query->direction.y;
#else
    reverse.position.x = query->position.y + query->direction.y;
#endif
    reverse.width = query->width;
    COLS_TestSweptCircleTriangle(&reverse, rawTriangle);
    if (reverse.CCSQ_U1 result.flags.result == 0 || (reverse.CCSQ_U1 result.flags.result == 1 && reverse.CCSQ_U1 result.fraction > 1.0f)) {
        query->CCSQ_U1 result.flags.result = 2;
    } else if (reverse.CCSQ_U1 result.flags.result == 1) {
        query->CCSQ_U1 result.flags.result = 1;
        query->CCSQ_U1 result.fraction = -reverse.CCSQ_U1 result.fraction + 1.0f;
        query->CCSQ_U1 result.hitRecord = reverse.CCSQ_U1 result.hitRecord;
    }
}

void COLS_TestSweptCircleParallelogram(void *rawQuery, const void *rawBox) {
    CollisionBounds sweepBounds;
    float one;
    CollisionBounds bounds;
    CollisionQueryLine degenerateLine;
    CollisionCircle circle;
    Vector2 points[4];
    Vector3 trajectory;
    int32_t signs[4];
    float separations[4];
    float radiusSquared;
    int32_t index;
    Vector3 equations[4];
    int32_t candidates[4];
    float interior;
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
    const CollisionParallelogram *box = ((const CollisionParallelogram *)(rawBox));
    if (query->CCSQ_U1 result.flags.result == 2)
        return;
    sweepBounds.minimum.x = query->position.x - query->width;
    sweepBounds.minimum.y = query->position.y - query->width;
    sweepBounds.maximum.x = query->position.x + query->width;
    sweepBounds.maximum.y = query->position.y + query->width;
    one = 1.0f;
    if (query->direction.x < 0.0f) {
        sweepBounds.minimum.x = SHEN_DC_FMAF(one, query->direction.x, sweepBounds.minimum.x);
    } else {
        sweepBounds.maximum.x = SHEN_DC_FMAF(one, query->direction.x, sweepBounds.maximum.x);
    }
    if (query->direction.y < 0.0f) {
        sweepBounds.minimum.y = SHEN_DC_FMAF(one, query->direction.y, sweepBounds.minimum.y);
    } else {
        sweepBounds.maximum.y = SHEN_DC_FMAF(one, query->direction.y, sweepBounds.maximum.y);
    }

    COLS_GetParallelogramBounds(&(*box), &bounds);
    if (sweepBounds.minimum.x > bounds.maximum.x || bounds.minimum.x > sweepBounds.maximum.x || sweepBounds.minimum.y > bounds.maximum.y ||
        bounds.minimum.y > sweepBounds.maximum.y)
        return;

#if SHENMUE_IS_S1
    if (SHEN_FABS(COLS_GetParallelogramSignedArea(&(*box), &degenerateLine)) < kCollisionDegenerateAreaTolerance) {
#else
    if (COLS_GetParallelogramSignedArea(&(*box), &degenerateLine) == 0.0f) {
#endif
        COLS_TestSweptCircleLine(rawQuery, &degenerateLine);
        return;
    }
    circle.radius = query->width;
    circle.center = query->position;
    if (COLS_TestParallelogramCircle(rawBox, &circle) == 1) {
        query->CCSQ_U1 result.flags.result = 2;
        return;
    }
    if (query->direction.x == 0.0f && query->direction.y == 0.0f)
        return;

    points[0] = box->origin;
    points[1].x = box->origin.x + box->edgeA.x;
    points[1].y = box->origin.y + box->edgeA.y;
    points[2].x = points[1].x + box->edgeB.x;
    points[2].y = points[1].y + box->edgeB.y;
    points[3].x = box->origin.x + box->edgeB.x;
    points[3].y = box->origin.y + box->edgeB.y;
    trajectory.x = query->direction.y;
    trajectory.y = -query->direction.x;
    trajectory.z = -(query->direction.y * query->position.x) - (-query->direction.x * query->position.y);

    radiusSquared = query->width * query->width;
    for (index = 0; index < 4; ++index) {
        float length;
        float side = trajectory.y * points[index].y;
        side = SHEN_DC_FMAF(points[index].x, trajectory.x, side);
        side += trajectory.z;
        signs[index] = side < 0.0f ? -1 : side > 0.0f ? 1 : 0;
        length = trajectory.y * trajectory.y;
        length = SHEN_DC_FMAF(trajectory.x, trajectory.x, length);
        separations[index] = (side * side) / length - radiusSquared;
    }

    for (index = 0; index < 4; ++index) {
        const int32_t next = index + 1 == 4 ? 0 : index + 1;
        const Vector2 *first = &(points[index]);
        const Vector2 *second = &(points[next]);
        if (first->x == second->x && first->y == second->y) {
            candidates[index] = 0;
            continue;
        }
        equations[index].x = first->y - second->y;
        equations[index].y = -first->x + second->x;
        equations[index].z = -(equations[index].x * first->x) - equations[index].y * first->y;
        candidates[index] = !(signs[index] == signs[next] && signs[index] && signs[next] && separations[index] > 0.0f && separations[next] > 0.0f);
    }
    interior = equations[0].y * points[2].y;
    interior = SHEN_DC_FMAF(points[2].x, equations[0].x, interior);
    interior += equations[0].z;
    for (index = 0; index < 4; ++index) {
        int32_t next;
        CollisionQueryLine edge;
        float side = equations[index].y * query->position.y;
        side = SHEN_DC_FMAF(query->position.x, equations[index].x, side);
        side += equations[index].z;
        if (!candidates[index] || (interior > 0.0f ? side > 0.0f : side < 0.0f))
            continue;
        next = index + 1 == 4 ? 0 : index + 1;
        edge.end = points[index];
        edge.start = points[next];
        edge.width = 0.0f;
        COLS_TestSweptCircleLine(rawQuery, &edge);
    }
}

void COLS_TestAlternateSweptCircleParallelogram(void *rawQuery, const void *rawBox) {
    CollisionCircleSweepQuery reverse;
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
#if SHENMUE_IS_S1
    CollisionCircle circle;
    circle.radius = query->width;
    circle.center = query->position;
    if (!COLS_TestParallelogramCircle(rawBox, &circle)) {
        query->CCSQ_U1 result.flags.result = 2;
        return;
    }
#endif

    reverse.CCSQ_U type = CQ_Unknown10;
    reverse.CCSQ_U1 result.flags.result = 0;
    reverse.CCSQ_U1 result.flags.alternate = 0;
    reverse.CCSQ_U1 result.flags.hitRecordRequested = query->CCSQ_U1 result.flags.hitRecordRequested;
    reverse.CCSQ_U1 result.fraction = 1e+37f;
    reverse.CCSQ_U1 result.hitRecord = 0;
    reverse.direction.x = -query->direction.x;
    reverse.direction.y = -query->direction.y;
    reverse.position.x = query->position.x + query->direction.x;
#if SHENMUE_IS_S1
    reverse.position.y = query->position.y + query->direction.y;
#else
    reverse.position.x = query->position.y + query->direction.y;
#endif
    reverse.width = query->width;
    COLS_TestSweptCircleParallelogram(&reverse, rawBox);
    if (reverse.CCSQ_U1 result.flags.result == 0 || (reverse.CCSQ_U1 result.flags.result == 1 && reverse.CCSQ_U1 result.fraction > 1.0f)) {
        query->CCSQ_U1 result.flags.result = 2;
    } else if (reverse.CCSQ_U1 result.flags.result == 1) {
        query->CCSQ_U1 result.flags.result = 1;
        query->CCSQ_U1 result.fraction = -reverse.CCSQ_U1 result.fraction + 1.0f;
        query->CCSQ_U1 result.hitRecord = reverse.CCSQ_U1 result.hitRecord;
    }
}

int32_t COLS_IsPolygonCollinear(const void *rawPolygon) {
    Vector2 first;
    uint32_t index;
    const CollisionPolygon *const polygon = ((const CollisionPolygon *)(rawPolygon));
    if (polygon->count < 3)
        return 1;
    first.x = polygon->vertices[1].x - polygon->vertices[0].x;
    first.y = polygon->vertices[1].y - polygon->vertices[0].y;
    for (index = 2; index < polygon->count; ++index) {
        Vector2 second;
        second.x = polygon->vertices[index].x - polygon->vertices[0].x;
        second.y = polygon->vertices[index].y - polygon->vertices[0].y;
#if SHENMUE_IS_S1
        if (!(1.0e-9f > (second.x * first.y - second.y * first.x - 0.0f < 0.0f ? -(second.x * first.y - second.y * first.x - 0.0f)
                                                                               : second.x * first.y - second.y * first.x - 0.0f)))
#else
        if (second.x * first.y - second.y * first.x != 0.0f)
#endif
            return 0;
    }
    return 1;
}

static float ColsCrossEdges(const Vector2 *first, const Vector2 *second) {
    return first->x * second->y - first->y * second->x;
}

static float ColsDotEdges(const Vector2 *first, const Vector2 *second) {
    return SHEN_DC_FMAF(second->x, first->x, first->y * second->y);
}

float COLS_GetParallelogramSignedArea(SHEN_CONST CollisionParallelogram *box, CollisionQueryLine *degenerateLine) {
    const float area = ColsCrossEdges(&box->edgeA, &box->edgeB);
    if (area == 0.0f) {
        if (ColsDotEdges(&box->edgeA, &box->edgeB) < 0.0f) {
            degenerateLine->end.x = box->origin.x + box->edgeA.x;
            degenerateLine->end.y = box->origin.y + box->edgeA.y;
            degenerateLine->start.x = box->origin.x + box->edgeB.x;
            degenerateLine->start.y = box->origin.y + box->edgeB.y;
        } else {
            degenerateLine->end = box->origin;
            degenerateLine->start.x = box->origin.x + box->edgeA.x;
            degenerateLine->start.y = box->origin.y + box->edgeA.y;
            degenerateLine->start.x += box->edgeB.x;
            degenerateLine->start.y += box->edgeB.y;
        }
    }
    return area;
}

#if SHENMUE_IS_S1
void COLS_GetCollinearPolygonEndpoints(const void *rawPolygon, CollisionQueryLine *line) {
    uint32_t index;
    int32_t axis;
    const CollisionPolygon *const polygon = ((const CollisionPolygon *)(rawPolygon));
    line->end = polygon->vertices[0];
    line->start = polygon->vertices[0];
    axis = 2;
    for (index = 1; index < polygon->count && axis == 2; ++index) {
        if (!(1.0e-9f > (line->end.x - polygon->vertices[index].x < 0.0f ? -(line->end.x - polygon->vertices[index].x) : line->end.x - polygon->vertices[index].x)))
            axis = 0;
        else if (!(1.0e-9f > (line->end.y - polygon->vertices[index].y < 0.0f ? -(line->end.y - polygon->vertices[index].y) : line->end.y - polygon->vertices[index].y)))
            axis = 1;
    }
    switch (axis) {
    case 0:
        for (index = index - 1 > 1 ? index - 1 : 1; index < polygon->count; ++index) {
            if (line->end.x > polygon->vertices[index].x)
                line->end = polygon->vertices[index];
            else if (polygon->vertices[index].x > line->start.x)
                line->start = polygon->vertices[index];
        }
        break;
    case 1:
        for (index = index - 1 > 1 ? index - 1 : 1; index < polygon->count; ++index) {
            if (line->end.y > polygon->vertices[index].y)
                line->end = polygon->vertices[index];
            else if (polygon->vertices[index].y > line->start.y)
                line->start = polygon->vertices[index];
        }
        break;
    }
}
#else
void COLS_GetCollinearPolygonEndpoints(const void *rawPolygon, CollisionQueryLine *line) {
    uint32_t index;
    int32_t axis;
    const uint32_t count = *((const uint32_t *)(rawPolygon));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(rawPolygon)) + sizeof(count)));
    line->end = points[0];
    line->start = points[0];
    index = 1;
    axis = 2;
    while (index < count && axis == 2) {
        if (line->end.x != points[index].x)
            axis = 0;
        else if (line->end.y != points[index].y)
            axis = 1;
        ++index;
    }
    --index;
    if (index < 2)
        index = 1;
    if (axis == 0) {
        for (; index < count; ++index) {
            if (line->end.x > points[index].x)
                line->end = points[index];
            else if (points[index].x > line->start.x)
                line->start = points[index];
        }
    } else if (axis == 1) {
        for (; index < count; ++index) {
            if (line->end.y > points[index].y)
                line->end = points[index];
            else if (points[index].y > line->start.y)
                line->start = points[index];
        }
    }
}
#endif

#if SHENMUE_IS_S1

int32_t COLS_TestCirclePolylineScalar(const void *rawCircle, const void *rawPolyline) {
    const Vector2 *points;
    const CollisionCircle *circle;
    CollisionBounds circleBounds;
    CollisionBounds bounds;
    float radiusSquared;
    uint32_t index;
    Vector2 first;
    Vector2 second;
    const uint32_t *const count = ((const uint32_t *)(rawPolyline));
    circle = ((const CollisionCircle *)(rawCircle));
    if (!*count)
        return 0;
    if (*count == 1)
        return COLS_TestCirclePoint(circle, count + 1);
    circleBounds.minimum.x = circle->center.x - circle->radius;
    circleBounds.minimum.y = circle->center.y - circle->radius;
    circleBounds.maximum.x = circle->center.x + circle->radius;
    circleBounds.maximum.y = circle->center.y + circle->radius;

    COLS_GetPolylineBoundsScalar(rawPolyline, &bounds);
    if (circleBounds.minimum.x > bounds.maximum.x || bounds.minimum.x > circleBounds.maximum.x || circleBounds.minimum.y > bounds.maximum.y ||
        bounds.minimum.y > circleBounds.maximum.y)
        return 0;
    radiusSquared = circle->radius * circle->radius;
    points = ((const Vector2 *)(count + 1));
    second = *points;
    for (index = 0; index < *count - 1; ++index) {
        first = second;
        second = *++points;
        if (COLS_TestCircleSegment(radiusSquared, first.x - circle->center.x, first.y - circle->center.y, second.x - first.x, second.y - first.y)) {
            g_collisionQueryVectorEnabled = 1;
            g_collisionQueryVector.x = first.x;
            g_collisionQueryVector.y = first.y;
            g_collisionQueryVector.z = second.x;
            g_collisionQueryVector.w = second.y;
            return 1;
        }
    }
    return 0;
}

#endif

void COLS_TestSweptCircleLineSquaredRadius(float radiusSquared, void *rawQuery, const void *rawLine) {
    Vector2 offset;
    float squared;
    CollisionRayQuery ray;
    CollisionQueryLine strip;
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
    const CollisionQueryLine *line = ((const CollisionQueryLine *)(rawLine));
    if (line->end.x == line->start.x && line->end.y == line->start.y) {
        COLS_TestSweptCirclePoint(query, line);
        return;
    }
    offset.x = query->position.x - line->end.x;
    offset.y = query->position.y - line->end.y;
    squared = SHEN_DC_FMAF(offset.x, offset.x, offset.y * offset.y);
    COLS_IntersectCircleEntry(squared - radiusSquared, &query->direction, &offset, &query->CCSQ_U1 result);
    if (query->CCSQ_U1 result.flags.result == 2)
        return;
    offset.x = query->position.x - line->start.x;
    offset.y = query->position.y - line->start.y;
    squared = SHEN_DC_FMAF(offset.x, offset.x, offset.y * offset.y);
    COLS_IntersectCircleEntry(squared - radiusSquared, &query->direction, &offset, &query->CCSQ_U1 result);
    if (query->CCSQ_U1 result.flags.result == 2)
        return;
    ray.CRQ_U type = CQ_Unknown9;
    ray.direction = query->direction;
    ray.CRQ_U1 result = query->CCSQ_U1 result;
    ray.position = query->position;
    strip.end = line->end;
    strip.start = line->start;
    strip.width = query->width;
    COLS_TestRayStripEdges(&ray, &strip);
    query->CCSQ_U1 result = ray.CRQ_U1 result;
}

void COLS_TestSweptCirclePolylineScalar(void *rawQuery, const void *rawPolyline) {
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
    const uint32_t *count = ((const uint32_t *)(rawPolyline));
    int32_t recorded;
    uint32_t index;
    const float *first;
    float radiusSquared;
    CollisionBounds sweepBounds;
    CollisionBounds bounds;
    if (query->CCSQ_U1 result.flags.result == 2 || !*count)
        return;
    if (*count == 1) {
        COLS_TestSweptCirclePoint(query, count + 1);
        return;
    }
    recorded = 0;
    if (query->direction.x < 0.0f) {
        sweepBounds.minimum.x = query->position.x - query->width + 1.0f * query->direction.x;
        sweepBounds.maximum.x = query->position.x + query->width;
    } else {
        sweepBounds.minimum.x = query->position.x - query->width;
        sweepBounds.maximum.x = query->position.x + query->width + 1.0f * query->direction.x;
    }
    if (query->direction.y < 0.0f) {
        sweepBounds.minimum.y = query->position.y - query->width + 1.0f * query->direction.y;
        sweepBounds.maximum.y = query->position.y + query->width;
    } else {
        sweepBounds.minimum.y = query->position.y - query->width;
        sweepBounds.maximum.y = query->position.y + query->width + 1.0f * query->direction.y;

    }
    COLS_GetPolygonBounds(count, &bounds);
    if (sweepBounds.minimum.x > bounds.maximum.x || bounds.minimum.x > sweepBounds.maximum.x || sweepBounds.minimum.y > bounds.maximum.y ||
        bounds.minimum.y > sweepBounds.maximum.y)
        return;
    radiusSquared = query->width * query->width;
    for (index = 0, first = ((const float *)(count + 1)); index < *count - 1; ++index, first += 2) {
        bounds.minimum.x = first[2] > first[0] ? first[0] : first[2];
        bounds.maximum.x = first[0] > first[2] ? first[0] : first[2];
        bounds.minimum.y = first[3] > first[1] ? first[1] : first[3];
        bounds.maximum.y = first[1] > first[3] ? first[1] : first[3];
        if (sweepBounds.minimum.x > bounds.maximum.x || bounds.minimum.x > sweepBounds.maximum.x || sweepBounds.minimum.y > bounds.maximum.y ||
            bounds.minimum.y > sweepBounds.maximum.y)
            continue;
        COLS_TestSweptCircleLineSquaredRadius(radiusSquared, query, first);
        switch (query->CCSQ_U1 result.flags.result) {
        case 2:
            g_collisionPolylineHit.mode = CQ_Line;
            memcpy(&(g_collisionPolylineHit.end), first, 16);
            return;
        case 1:
            if (!recorded) {
                g_collisionPolylineHit.mode = CQ_Line;
                memcpy(&(g_collisionPolylineHit.end), first, 16);
                recorded = 1;
            }
            break;
        }
    }
}

void COLS_TestSweptCircleTriangle(void *rawQuery, const void *rawTriangle) {
    CollisionQueryLine degenerateLine;
    Vector3 trajectory;
    int32_t signs[3];
    float separations[3];
    float radiusSquared;
    int32_t index;
    Vector3 equations[3];
    int32_t candidates[3];
    Vector2 midpoint;
    float interior;
#if SHENMUE_IS_S1
    float area;
#endif
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
    const Vector2 *const triangle = ((const Vector2 *)(rawTriangle));
    if (query->CCSQ_U1 result.flags.result == 2)
        return;

#if SHENMUE_IS_S1
    area = COLS_GetTriangleSignedArea(triangle, &degenerateLine);
    if (1.0e-9f > (area - 0.0f < 0.0f ? -(area - 0.0f) : area - 0.0f)) {
#else
    if (COLS_GetTriangleSignedArea(triangle, &degenerateLine) == 0.0f) {
#endif
        COLS_TestSweptCircleLine(query, &degenerateLine);
        return;
    }
    if (COLS_TestTriangleCircle(triangle, ((const CollisionCircle *)(&query->width))) == 1) {
        query->CCSQ_U1 result.flags.result = 2;
        return;
    }
    if (query->direction.x == 0.0f && query->direction.y == 0.0f)
        return;
    trajectory.x = query->direction.y;
    trajectory.y = -query->direction.x;
    trajectory.z = -(trajectory.x * query->position.x) - trajectory.y * query->position.y;

    radiusSquared = query->width * query->width;
    for (index = 0; index < 3; ++index) {
        float length;
        float side = trajectory.y * triangle[index].y;
        side = SHEN_DC_FMAF(triangle[index].x, trajectory.x, side);
        side += trajectory.z;
        signs[index] = side < 0.0f ? -1 : side > 0.0f ? 1 : 0;
        length = trajectory.y * trajectory.y;
        length = SHEN_DC_FMAF(trajectory.x, trajectory.x, length);
        separations[index] = (side * side) / length - radiusSquared;
    }

    for (index = 0; index < 3; ++index) {
        const int32_t next = index + 1 == 3 ? 0 : index + 1;
        const Vector2 *first = &(triangle[index]);
        const Vector2 *second = &(triangle[next]);
        if (first->x == second->x && first->y == second->y) {
            candidates[index] = 0;
            continue;
        }
        equations[index].x = first->y - second->y;
        equations[index].y = -first->x + second->x;
        equations[index].z = -(equations[index].x * first->x) - equations[index].y * first->y;
        candidates[index] = !(signs[index] == signs[next] && signs[index] && signs[next] && separations[index] > 0.0f && separations[next] > 0.0f);
    }
    midpoint.x = (triangle[1].x + triangle[2].x) / 2.0f;
    midpoint.y = (triangle[1].y + triangle[2].y) / 2.0f;
    interior = equations[0].y * midpoint.y;
    interior = SHEN_DC_FMAF(midpoint.x, equations[0].x, interior);
    interior += equations[0].z;
    for (index = 0; index < 3; ++index) {
        int32_t next;
        CollisionQueryLine edge;
        float side = equations[index].y * query->position.y;
        side = SHEN_DC_FMAF(query->position.x, equations[index].x, side);
        side += equations[index].z;
        if (!candidates[index] || (interior > 0.0f ? side > 0.0f : side < 0.0f))
            continue;
        edge.end = triangle[index];
        next = index + 1 == 3 ? 0 : index + 1;
        edge.start = triangle[next];
        COLS_TestSweptCircleLine(query, &edge);
    }
}

void COLS_TestSweptCirclePolygon(void *rawQuery, const void *rawPolygon) {
    int32_t *signs;
    int32_t *candidates;
    Vector3 *equations;
    float *separations;
    const CollisionPolygon *const polygon = ((const CollisionPolygon *)(rawPolygon));
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
    CollisionBounds sweepBounds;
    CollisionBounds bounds;
    float dx;
    float dy;
    float edge;
    if (query->CCSQ_U1 result.flags.result == 2)
        return;
    dx = query->direction.x;
    if (dx < 0.0f) {
        edge = query->position.x - query->width;
        sweepBounds.minimum.x = SHEN_DC_FMAF(1.0f, dx, edge);
        sweepBounds.maximum.x = query->position.x + query->width;
    } else {
        sweepBounds.minimum.x = query->position.x - query->width;
        edge = query->position.x + query->width;
        sweepBounds.maximum.x = SHEN_DC_FMAF(1.0f, query->direction.x, edge);
    }
    dy = query->direction.y;
    if (dy < 0.0f) {
        edge = query->position.y - query->width;
        sweepBounds.minimum.y = SHEN_DC_FMAF(1.0f, dy, edge);
        sweepBounds.maximum.y = query->position.y + query->width;
    } else {
        sweepBounds.minimum.y = query->position.y - query->width;
        edge = query->position.y + query->width;
        sweepBounds.maximum.y = SHEN_DC_FMAF(1.0f, query->direction.y, edge);
    }

    COLS_GetPolygonBounds(polygon, &bounds);
    if (sweepBounds.minimum.x > bounds.maximum.x || bounds.minimum.x > sweepBounds.maximum.x || sweepBounds.minimum.y > bounds.maximum.y ||
        bounds.minimum.y > sweepBounds.maximum.y)
        return;
    switch (polygon->count) {
    case 0:
        return;
    case 1:
        COLS_TestSweptCirclePoint(query, polygon->vertices);
        return;
    case 2:
        COLS_TestSweptCircleLine(query, polygon->vertices);
        return;
    }
    signs = ((int32_t *)(AllocateSceneTransient(polygon->count * 4U)));
    candidates = ((int32_t *)(AllocateSceneTransient(polygon->count * 4U)));
    equations = ((Vector3 *)(AllocateSceneTransient(polygon->count * 12U)));
    separations = ((float *)(AllocateSceneTransient(polygon->count * 4U)));
    if (COLS_IsPolygonCollinear(polygon)) {
        COLS_GetCollinearPolygonEndpoints(polygon, (CollisionQueryLine *)&sweepBounds);
        COLS_TestSweptCircleLine(query, (const Vector2 *)&sweepBounds);
    } else if (COLS_TestPolygonCircle(polygon, ((const CollisionCircle *)(&query->width))) == 1) {
        query->CCSQ_U1 result.flags.result = 2;
    } else if (query->direction.x != 0.0f || query->direction.y != 0.0f) {
        float radius;
        uint32_t index;
        float interior;
        Vector3 trajectory;
        trajectory.x = query->direction.y;
        trajectory.y = -query->direction.x;
        trajectory.z = -(trajectory.x * query->position.x) - trajectory.y * query->position.y;
        radius = query->width;
        for (index = 0; index < polygon->count; ++index) {
            float length;
            float side = trajectory.y * polygon->vertices[index].y;
            side = SHEN_DC_FMAF(polygon->vertices[index].x, trajectory.x, side);
            side += trajectory.z;
            signs[index] = side < 0.0f ? -1 : side > 0.0f ? 1 : 0;
            length = trajectory.y * trajectory.y;
            length = SHEN_DC_FMAF(trajectory.x, trajectory.x, length);
            separations[index] = (side * side) / length - radius * radius;
        }
        for (index = 0; index < polygon->count; ++index) {
            uint32_t next = index + 1;
            if (next == polygon->count)
                next = 0;
            equations[index].x = polygon->vertices[index].y - polygon->vertices[next].y;
            equations[index].y = -polygon->vertices[index].x + polygon->vertices[next].x;
            equations[index].z = -(equations[index].x * polygon->vertices[index].x) - equations[index].y * polygon->vertices[index].y;
            if (polygon->vertices[index].x == polygon->vertices[next].x && polygon->vertices[index].y == polygon->vertices[next].y)
                candidates[index] = 0;
            else
                candidates[index] = !(signs[index] == signs[next] && signs[index] && signs[next] && separations[index] > 0.0f && separations[next] > 0.0f);
        }
        {
            Vector2 midpoint;
            const Vector2 *interiorPoint;
            if (polygon->count > 3) {
                interiorPoint = &polygon->vertices[2];
            } else {
                interiorPoint = &midpoint;
                midpoint.x = (polygon->vertices[1].x + polygon->vertices[2].x) / 2.0f;
                midpoint.y = (polygon->vertices[1].y + polygon->vertices[2].y) / 2.0f;
            }
            interior = equations[0].y * interiorPoint->y;
            interior = SHEN_DC_FMAF(interiorPoint->x, equations[0].x, interior);
            interior += equations[0].z;
        }
        for (index = 0; index < polygon->count; ++index) {
            float side = equations[index].y * query->position.y;
            side = SHEN_DC_FMAF(query->position.x, equations[index].x, side);
            side += equations[index].z;
            if (candidates[index] && (interior > 0.0f ? !(side > 0.0f) : !(side < 0.0f))) {
                uint32_t next;
                Vector2 edge[2];
                edge[0] = polygon->vertices[index];
                next = index + 1;
                if (next == polygon->count)
                    next = 0;
                edge[1] = polygon->vertices[next];
                COLS_TestSweptCircleLine(query, edge);
            }
        }
    }
    ReleaseSceneTransient(separations);
    ReleaseSceneTransient(equations);
    ReleaseSceneTransient(candidates);
    ReleaseSceneTransient(signs);
}

void COLS_TestAlternateSweptCirclePolygon(void *rawQuery, const void *rawPolygon) {
    CollisionCircleSweepQuery reverse;
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
#if SHENMUE_IS_S1
    CollisionCircle circle;
    circle.radius = query->width;
    circle.center = query->position;
    if (!COLS_TestPolygonCircle(rawPolygon, &circle)) {
        query->CCSQ_U1 result.flags.result = 2;
        return;
    }
#endif

    reverse.CCSQ_U type = CQ_Unknown10;
    reverse.CCSQ_U1 result.flags.result = 0;
    reverse.CCSQ_U1 result.flags.alternate = 0;
    reverse.CCSQ_U1 result.flags.hitRecordRequested = query->CCSQ_U1 result.flags.hitRecordRequested;
    reverse.CCSQ_U1 result.fraction = 1e+37f;
    reverse.CCSQ_U1 result.hitRecord = 0;
    reverse.direction.x = -query->direction.x;
    reverse.direction.y = -query->direction.y;
    reverse.position.x = query->position.x + query->direction.x;
#if SHENMUE_IS_S1
    reverse.position.y = query->position.y + query->direction.y;
#else
    reverse.position.x = query->position.y + query->direction.y;
#endif
    reverse.width = query->width;
    COLS_TestSweptCirclePolygon(&reverse, rawPolygon);
    if (reverse.CCSQ_U1 result.flags.result == 0 || (reverse.CCSQ_U1 result.flags.result == 1 && reverse.CCSQ_U1 result.fraction > 1.0f)) {
        query->CCSQ_U1 result.flags.result = 2;
    } else if (reverse.CCSQ_U1 result.flags.result == 1) {
        query->CCSQ_U1 result.flags.result = 1;
        query->CCSQ_U1 result.fraction = -reverse.CCSQ_U1 result.fraction + 1.0f;
        query->CCSQ_U1 result.hitRecord = reverse.CCSQ_U1 result.hitRecord;
    }
}

#endif
