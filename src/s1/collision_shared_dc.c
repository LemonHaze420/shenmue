#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/collision_dc.h"
#include "s1/task/ctrl_dc.h"
#if SHENMUE_IS_S1
#include "s1/map_state_retail_dc.h"
#include "s1/task/char_retail_dc.h"
#endif
#include <mathf.h>
#include <string.h>
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"

void COLS_GetPolylineBounds(const void *source, CollisionBounds *bounds) {
    uint32_t remaining;
    const uint32_t count = *((const uint32_t *)(source));
    const Vector2 *point = ((const Vector2 *)(((const SHEN_BYTE *)(source)) + sizeof(count)));
    bounds->minimum = *point;
    bounds->maximum = *point++;
    remaining = count - 1U;
    if (!remaining)
        return;
    do {
        if (bounds->minimum.x > point->x)
            bounds->minimum.x = point->x;
        if (point->x > bounds->maximum.x)
            bounds->maximum.x = point->x;
        if (bounds->minimum.y > point->y)
            bounds->minimum.y = point->y;
        if (point->y > bounds->maximum.y)
            bounds->maximum.y = point->y;
        ++point;
    } while (--remaining);
}

void COLS_GetPolygonBounds(const void *source, CollisionBounds *bounds) {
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

void COLS_GetDegeneratePolygonBounds(const void *source, CollisionBounds *bounds) {
    Vector2 first;
    Vector2 low;
    Vector2 high;
    int32_t index;
    const int32_t count = *((const int32_t *)(source));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(source)) + sizeof(count)));
    first = points[0];
    if (count < 2)
        return;
    low = first;
    high = first;
    for (index = 1; index < count; ++index) {
        if (points[index].x != first.x) {
            for (; index < count; ++index) {
                if (low.x > points[index].x)
                    low.x = points[index].x;
                if (points[index].x > high.x)
                    high.x = points[index].x;
            }
            break;
        }
        if (points[index].y != first.y) {
            for (; index < count; ++index) {
                if (low.y > points[index].y)
                    low.y = points[index].y;
                if (points[index].y > high.y)
                    high.y = points[index].y;
            }
            break;
        }
    }
    bounds->maximum.y = high.y;
    bounds->maximum.x = high.x;
    bounds->minimum.y = low.y;
    bounds->minimum.x = low.x;
}

int32_t COLS_TestLinePoint(const void *first, const void *second) {
    const CollisionQueryLine *line = ((const CollisionQueryLine *)(first));
    const Vector2 *point = ((const Vector2 *)(second));
    const float ax = line->end.x - point->x;
    const float ay = line->end.y - point->y;
    const float bx = line->start.x - point->x;
    const float by = line->start.y - point->y;
    if (SHEN_FMA(ax, by, -(ay * bx)) != 0.0f)
        return 0;
    return !(SHEN_FMA(ax, bx, ay * by) > 0.0f);
}

int32_t COLS_TestTrianglePoint(const void *first, const void *second) {
    const Vector2 *point;
    Vector2 a;
    Vector2 b;
    Vector2 c;
    float ab;
    float bc;
    float ca;
    bool positive;
    bool negative;
    const Vector2 *const triangle = ((const Vector2 *)(first));
    point = ((const Vector2 *)(second));
    a.x = triangle[0].x - point->x;
    a.y = triangle[0].y - point->y;
    b.x = triangle[1].x - point->x;
    b.y = triangle[1].y - point->y;
    c.x = triangle[2].x - point->x;
    c.y = triangle[2].y - point->y;
    ab = SHEN_FMA(a.x, b.y, -(a.y * b.x));
    bc = SHEN_FMA(b.x, c.y, -(b.y * c.x));
    ca = SHEN_FMA(c.x, a.y, -(c.y * a.x));
    positive = ab > 0.0f || bc > 0.0f || ca > 0.0f;
    negative = ab < 0.0f || bc < 0.0f || ca < 0.0f;
    if (positive && negative)
        return 0;
    if (positive || negative)
        return 1;
    return !(SHEN_FMA(a.y, b.y, a.x * b.x) < 0.0f && SHEN_FMA(b.y, c.y, b.x * c.x) < 0.0f);
}

int32_t COLS_TestPolygonPoint(const void *first, const void *second) {
    const Vector2 *point;
    bool positive;
    bool negative;
    int32_t index;
    CollisionBounds bounds;
    const int32_t count = *((const int32_t *)(first));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(first)) + sizeof(count)));
    point = ((const Vector2 *)(second));
    if (count <= 0)
        return 0;
    if (count == 1)
        return COLS_TestPointPoint(points, &(*point));
    if (count == 2)
        return COLS_TestLinePoint(points, &(*point));
    positive = false;
    negative = false;
    for (index = 0; index < count; ++index) {
        const Vector2 *a = &(points[index]);
        const Vector2 *b = &(points[index + 1 == count ? 0 : index + 1]);
        const float cross = SHEN_FMA(point->x - a->x, b->y - a->y, -((point->y - a->y) * (b->x - a->x)));
        positive |= cross > 0.0f;
        negative |= cross < 0.0f;
        if (positive && negative)
            return 0;
    }
    if (positive != negative)
        return 1;

    COLS_GetDegeneratePolygonBounds(first, &bounds);
    return COLS_TestLinePoint(&bounds, &(*point));
}

int32_t COLS_TestPolylinePoint(const void *first, const void *second) {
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

int32_t COLS_TestPolylineLine(const void *first, const void *second) {
    const Vector2 *points;
    CollisionBounds bounds;
    const CollisionQueryLine *line;
    float lowX;
    float highX;
    float lowY;
    float highY;
    uint32_t index;
    const uint32_t count = *((const uint32_t *)(first));
    if (!count || count == 1)
        return 0;

    COLS_GetPolylineBounds(first, &bounds);
    line = ((const CollisionQueryLine *)(second));
    lowX = line->start.x > line->end.x ? line->end.x : line->start.x;
    highX = line->start.x > line->end.x ? line->start.x : line->end.x;
    lowY = line->start.y > line->end.y ? line->end.y : line->start.y;
    highY = line->start.y > line->end.y ? line->start.y : line->end.y;
    if (bounds.minimum.x > highX || lowX > bounds.maximum.x || bounds.minimum.y > highY || lowY > bounds.maximum.y)
        return 0;
    points = ((const Vector2 *)(((const SHEN_BYTE *)(first)) + sizeof(count)));
    for (index = 1; index < count; ++index) {
        if (COLS_TestLineLine(points + index - 1, &(*line))) {
            COLS_RecordPolylineSegment(points + index - 1);
            return 1;
        }
    }
    return 0;
}

int32_t COLS_TestCircleSegment(float radiusSquared, float dx, float dy, float vx, float vy) {
    float distance;
    float length;
    float dot;
    if (radiusSquared != 0.0f) {
        distance = SHEN_FMA(dx, dx, dy * dy) - radiusSquared;
        if (!(distance > 0.0f))
            return 1;
        length = SHEN_FMA(vx, vx, vy * vy);
        if (length == 0.0f)
            return 0;
        dot = SHEN_FMA(vx, dx, vy * dy);
        if (!(((dot + dot) + length) + distance > 0.0f))
            return 1;
        if (dot > 0.0f || -length > dot || length * distance > dot * dot)
            return 0;
        return 1;
    } else {
        if (SHEN_FMA(dx, vy, -(dy * vx)) != 0.0f)
            return 0;
        if ((dx + vx) * dx > 0.0f)
            return 0;
        if (!((dy + vy) * dy > 0.0f))
            return 1;
        return 0;
    }
}

int32_t COLS_TestCirclePolyline(const void *first, const void *second) {
    const Vector2 *points;
    const CollisionCircle *circle;
    CollisionBounds bounds;
    float highX;
    float highY;
    float lowX;
    float lowY;
    float squared;
    uint32_t index;
    const uint32_t count = *((const uint32_t *)(second));
    if (!count || count == 1)
        return 0;
    circle = ((const CollisionCircle *)(first));

    COLS_GetPolylineBounds(second, &bounds);
    highX = circle->center.x + circle->radius;
    highY = circle->center.y + circle->radius;
    lowX = circle->center.x - circle->radius;
    lowY = circle->center.y - circle->radius;
    if (bounds.minimum.x > highX || lowX > bounds.maximum.x || bounds.minimum.y > highY || lowY > bounds.maximum.y)
        return 0;
    points = ((const Vector2 *)(((const SHEN_BYTE *)(second)) + sizeof(count)));
    squared = circle->radius * circle->radius;
    for (index = 1; index < count; ++index) {
        const float vx = points[index].x - points[index - 1].x;
        const float vy = points[index].y - points[index - 1].y;
        const float dx = points[index - 1].x - circle->center.x;
        const float dy = points[index - 1].y - circle->center.y;
        if (COLS_TestCircleSegment(squared, dx, dy, vx, vy) == 1) {
            COLS_RecordPolylineSegment(points + index - 1);
            return 1;
        }
    }
    return 0;
}

int32_t COLS_TestCircleCircle(const void *first, const void *second) {
    const CollisionCircle *a = ((const CollisionCircle *)(first));
    const CollisionCircle *b = ((const CollisionCircle *)(second));
    const float dx = a->center.x - b->center.x;
    const float dy = a->center.y - b->center.y;
    const float radius = a->radius + b->radius;
    return !(dx * dx + dy * dy > radius * radius);
}

int32_t COLS_TestStripCircle(const void *first, const void *second) {
    CollisionParallelogram box;
    COLS_BuildStripParallelogram(((const CollisionQueryLine *)(first)), &box);
    return COLS_TestParallelogramCircle(&box, second);
}

int32_t COLS_TestTrianglePolyline(const void *first, const void *second) {
    uint32_t index;
    const uint32_t count = *((const uint32_t *)(second));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(second)) + sizeof(count)));
    if (!count)
        return 0;
    if (count == 1)
        return COLS_TestTrianglePoint(first, points);
    for (index = 1; index < count; ++index) {
        if (COLS_TestTriangleLine(first, points + index - 1)) {
            COLS_RecordPolylineSegment(points + index - 1);
            return 1;
        }
    }
    return 0;
}

int32_t COLS_TestParallelogramPolyline(const void *first, const void *second) {
    uint32_t index;
    const uint32_t count = *((const uint32_t *)(second));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(second)) + sizeof(count)));
    if (!count)
        return 0;
    if (count == 1)
        return COLS_TestParallelogramPoint(first, points);
    for (index = 1; index < count; ++index) {
        if (COLS_TestParallelogramLine(first, points + index - 1)) {
            COLS_RecordPolylineSegment(points + index - 1);
            return 1;
        }
    }
    return 0;
}

int32_t COLS_TestPolygonPolyline(const void *first, const void *second) {
    uint32_t index;
    const uint32_t count = *((const uint32_t *)(second));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(second)) + sizeof(count)));
    if (!count)
        return 0;
    if (count == 1)
        return COLS_TestPolygonPoint(first, points);
    for (index = 1; index < count; ++index) {
        if (COLS_TestPolygonLine(first, points + index - 1)) {
            COLS_RecordPolylineSegment(points + index - 1);
            return 1;
        }
    }
    return 0;
}

int32_t COLS_TestStripPolyline(const void *first, const void *second) {
    CollisionParallelogram box;
    CollisionBounds bounds;
    float low;
    float high;
    uint32_t index;
    const uint32_t count = *((const uint32_t *)(second));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(second)) + sizeof(count)));
    if (!count)
        return 0;
    if (count == 1)
        return COLS_TestStripPoint(first, points);

    COLS_BuildStripParallelogram(((const CollisionQueryLine *)(first)), &box);
    bounds.minimum = box.origin;
    bounds.maximum = box.origin;
    low = box.edgeA.x;
    high = box.edgeB.x;
    if (!(high > low)) {
        low = box.edgeB.x;
        high = box.edgeA.x;
    }
    if (low < 0.0f)
        bounds.minimum.x += low;
    if (high > 0.0f)
        bounds.maximum.x += high;
    low = box.edgeA.y;
    high = box.edgeB.y;
    if (!(high > low)) {
        low = box.edgeB.y;
        high = box.edgeA.y;
    }
    if (low < 0.0f)
        bounds.minimum.y += low;
    if (high > 0.0f)
        bounds.maximum.y += high;
    for (index = 1; index < count; ++index) {
        Vector2 minimum;
        Vector2 maximum;
        minimum = points[index - 1];
        maximum = points[index];
        if (!(maximum.x > minimum.x)) {
            minimum.x = points[index].x;
            maximum.x = points[index - 1].x;
        }
        if (!(maximum.y > minimum.y)) {
            minimum.y = points[index].y;
            maximum.y = points[index - 1].y;
        }
        if (bounds.minimum.x > maximum.x || minimum.x > bounds.maximum.x || bounds.minimum.y > maximum.y || minimum.y > bounds.maximum.y)
            continue;
        if (COLS_TestParallelogramLine(&box, points + index - 1)) {
            COLS_RecordPolylineSegment(points + index - 1);
            return 1;
        }
    }
    return 0;
}

int32_t COLS_TestPolygonParallelogram(const void *first, const void *second) {
    CollisionBounds a;
    CollisionBounds b;
    Vector2 fan[3];
    uint32_t slot;
    uint32_t vertex;
    const uint32_t count = *((const uint32_t *)(first));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(first)) + sizeof(count)));
    if (!count)
        return 0;
    if (count == 1)
        return COLS_TestParallelogramPoint(second, points);
    if (count == 2)
        return COLS_TestParallelogramLine(second, points);

    COLS_GetParallelogramBounds(((const CollisionParallelogram *)(second)), &a);
    COLS_GetPolygonBounds(first, &b);
    if (a.minimum.x > b.maximum.x || b.minimum.x > a.maximum.x || a.minimum.y > b.maximum.y || b.minimum.y > a.maximum.y)
        return 0;
    fan[0] = points[2];
    fan[1] = points[1];
    fan[2] = points[0];
    slot = 1;
    vertex = 2;
    for (;;) {
        if (COLS_TestParallelogramTriangle(second, fan))
            return 1;
        if (vertex >= count - 1U)
            return 0;
        fan[slot] = points[++vertex];
        slot ^= 1U;
    }
}

const void *COLS_FindPointRecord(
    void *result, const Vector3 *position, int32_t section, MapQueryRecordPredicate *predicate, const void *records, uint32_t size, int32_t prefixWords) {
    const SHEN_BYTE *entries;
    CollisionQuery point;
    int32_t cell;
#if SHENMUE_IS_S1
    int8_t bindingOffset;
#endif
    const MapQueryGridBinding *binding;
    const uint32_t *entry;
    if (!size)
        return nullptr;

    point.mode = CQ_Point;
    point.shape.point.x = position->x;
    point.shape.point.y = -position->z;
    cell = COLS_GetPointGridCell(point.shape.point.x, -point.shape.point.y, section);
    if (cell < 0)
        return nullptr;
#if SHENMUE_IS_S1
    bindingOffset = ((int8_t)(((uint32_t)(section)) * sizeof(MapQueryGridBinding)));
    binding = ((const MapQueryGridBinding *)(((const SHEN_BYTE *)(g_collisionGridBindings)) + bindingOffset));
#else
    binding = &(g_collisionGridBindings[section]);
#endif
    entries = ((const SHEN_BYTE *)(binding->entries)) + binding->cellOffsets[cell];
    for (entry = ((const uint32_t *)(entries)); *entry != 0xffffffffU; ++entry) {
#if SHENMUE_IS_S1
        const int32_t offset = ((int32_t)(*entry)) >> 2;
#else
        const uint32_t offset = *entry >> 2;
#endif
        const uint32_t *const record = ((const uint32_t *)(records)) + offset;
        const void *const shape = record + prefixWords;
        if (COLS_TestShapeIntersection(&point, shape) && (!predicate || predicate->accept(predicate, record))) {
            memcpy(result, record, ((uint32_t)(prefixWords)) << 2);
            return shape;
        }
    }
    return nullptr;
}

uint32_t mevwCheckEventArea(float x, float z) {
    uint32_t result;
    Vector3 position;
    position.x = x;
    position.y = 0.0f;
    position.z = z;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&position, &position);
        Matrix4x4_Pop(1);
    }
    result = 0;
    if (g_activeMapQuerySet)
        COLS_FindPointRecord(&result, &position, 2, nullptr, g_activeMapQuerySet->event, g_activeMapQuerySet->eventSize, 1);
    return result;
}

#if SHENMUE_IS_DEMO
const CollisionQuery *COLS_BeginCharacterCollisionShape(Character **character) {
    g_characterCollisionIterator = g_characterCollisionHead;
    return COLS_GetNextCharacterCollisionShape(character, 1);
}

const CollisionQuery *COLS_NextCharacterCollisionShape(Character **character) {
    return COLS_GetNextCharacterCollisionShape(character, 1);
}

const CollisionQuery *COLS_BeginMovingCharacterCollisionShape(Character **character) {
    g_characterCollisionIterator = g_characterCollisionHead;
    return COLS_GetNextCharacterCollisionShape(character, 0);
}

const CollisionQuery *COLS_NextMovingCharacterCollisionShape(Character **character) {
    return COLS_GetNextCharacterCollisionShape(character, 0);
}
#endif

const CollisionQuery *COLS_BeginAuxiliaryCollisionShape() {
    g_auxiliaryCollisionIndex = 0;
    return COLS_NextAuxiliaryCollisionShape();
}

const CollisionQuery *COLS_NextAuxiliaryCollisionShape() {
    int32_t index;
    int16_t offset;
    if (g_auxiliaryCollisionIndex >= g_auxiliaryCollisionCount)
        return nullptr;
    index = g_auxiliaryCollisionIndex;
    g_auxiliaryCollisionIndex = ((int32_t)(((uint32_t)(index)) + 1U));
    offset = ((int16_t)(((int16_t)(index)) * 0x3c));
    return ((const CollisionQuery *)(((const SHEN_BYTE *)(&g_auxiliaryCollisionRecords[0].shape)) + offset));
}

int32_t COLS_TestShapeLine(const CollisionQuery *shape, const CollisionQueryLine *line) {
    uint32_t lower;
    uint32_t triangular;
    int32_t high = shape->mode;
    int32_t low = CQ_Line;
    const void *a = &shape->shape;
    const void *b = line;
    if (high < CQ_Line) {
        low = high;
        high = CQ_Line;
        a = line;
        b = &shape->shape;
    }
    lower = ((uint32_t)(low));
    triangular = ((lower - 1U) * lower) >> 1;
    return kCollisionIntersections[lower * 8U + ((uint32_t)(high)) - triangular](a, b);
}

int32_t COLS_TestShapeCircle(const CollisionQuery *shape, const CollisionCircle *circle) {
    uint32_t lower;
    uint32_t triangular;
    int32_t high = shape->mode;
    int32_t low = CQ_Circle;
    const void *a = &shape->shape;
    const void *b = circle;
    if (high < CQ_Circle) {
        low = high;
        high = CQ_Circle;
        a = circle;
        b = &shape->shape;
    }
    lower = ((uint32_t)(low));
    triangular = ((lower - 1U) * lower) >> 1;
    return kCollisionIntersections[lower * 8U + ((uint32_t)(high)) - triangular](a, b);
}

int32_t COLS_TestSegmentAgainstCharacters(float endX, float endZ, float startX, float startZ) {
    CollisionQueryLine line;
    Character *character;
    const CollisionQuery *shape;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const player = control->ryo;

    line.end.x = endX;
    line.end.y = endZ;
    line.start.x = startX;
    line.start.y = startZ;

    shape = COLS_BeginCharacterCollisionShape(&character);
    while (shape) {
        if (character != player && COLS_TestShapeLine(shape, &line))
            return 1;
        shape = COLS_NextCharacterCollisionShape(&character);
    }
    return 0;
}

#if SHENMUE_IS_S1

int32_t coneCheck(const Vector3 *end, const Vector3 *point) {
    uint8_t temporary[32];
    uint8_t mask[32];
    Vector3 localPoint;
    Vector3 localEnd;
    CollisionLineQuery query;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const player = control->ryo;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(player));

    CopyAndClearCollisionMaskBit(temporary, MAPCTRL_GetCollisionMask(), 9);
    CopyAndClearCollisionMaskBit(mask, temporary, 7);

    CHAR_WorldToLocalPoint(player, point, &localPoint);
    CHAR_WorldToLocalPoint(player, end, &localEnd);
    query.mode = CQ_Line;
    query.end.x = localPoint.x;
    query.end.y = localPoint.z;
    query.start.x = localEnd.x;
    query.start.y = localEnd.z;
    return ExecuteMathFnWrapper(&query, mask);
}
#endif

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/cycle_shutter_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/model_loader_dc.h"
#include "platform/dc/sdk_dc.h"

bool COLS_SearchSegmentHitsCycleCharacter(Character *character, const Vector2 *start, const Vector2 *direction) {
    const Mt5Object *model;
    float offsetX;
    float blockerX;
    float offsetZ;
    float subjectX;
    float blockerT;
    Character *const cycleCharacter = character;
    Vector3 entityPosition;
    Vector3i entityEuler;
    Vector3 sideA;
    Vector3 sideB;
    float blockerZ;
    float subjectZ;
    float denominator;
    float subjectT;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    const uint32_t cycleId = SCEN_PromoteCharacterIndexNode(control->scenarioTask, cycleCharacter);
    int32_t index = 0;
    for (;;) {
        const uint32_t identifier =
            g_shutterCount && g_areaId == g_shutterArea && index < g_shutterCount && index >= 0 ? SHEN_NAME_VALUE(g_shutterStates[index].name) : 0;
        if (!identifier)
            return false;
        if (identifier == cycleId)
            break;
        ++index;
    }

    CHAR_GetPosition(cycleCharacter, &entityPosition);
    CHAR_GetWorldRotation(cycleCharacter, &entityEuler);
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    Matrix4x4_preTranslate(entityPosition.x, entityPosition.y, entityPosition.z);
    Matrix4x4_SetViewMatrixFromEuler(entityEuler.x, entityEuler.y, entityEuler.z);
    model = ((const Mt5Object *)(cycleCharacter->model));
    {
        Matrix4x4_preTranslate(model->position.x, model->position.y, model->position.z);
        Matrix4x4_SetViewMatrixFromEuler(model->rotation.x, model->rotation.y, model->rotation.z);
    }
    Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate(2.5f, 0.0f, 0.0f);
    GetTranslation(&sideA);
    Matrix4x4_Pop(1);
    Matrix4x4_preTranslate(-2.5f, 0.0f, 0.0f);
    GetTranslation(&sideB);
    blockerX = sideB.x - sideA.x;
    blockerZ = sideB.z - sideA.z;
    Matrix4x4_Pop(1);

    subjectX = direction->x;
    subjectZ = direction->y;
    denominator = subjectZ * blockerX - subjectX * blockerZ;
    if (SHEN_FABS(denominator) <= 0.000001f)
        return false;
    offsetX = sideA.x - start->x;
    offsetZ = sideA.z - start->y;
    blockerT = (subjectX * offsetZ - subjectZ * offsetX) / denominator;
    if (blockerT <= 0.0f || blockerT >= 1.0f)
        return false;
    subjectT = SHEN_FABS(subjectX) > 0.000001f ? SHEN_FMA(blockerT, blockerX, offsetX) / subjectX :
                                                 (SHEN_FABS(subjectZ) > 0.000001f ? SHEN_FMA(blockerT, blockerZ, offsetZ) / subjectZ : -1.0f);
    return subjectT > 0.0f && subjectT < 1.0f;
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

uint32_t COLS_GetCollisionSelectionFlags() {
    return g_collisionSelectionFlags;
}

void COLS_SetCollisionSelection(const void *shape, uint32_t flags) {
    g_selectedCollisionFunction = ((const int32_t *)(shape));
    g_collisionSelectionFlags = flags;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1

void COLS_GetTriangleRepresentativePoint(Vector2 *point, const Vector2 *vertices) {
    point->x = ((vertices[0].x + vertices[1].x) + vertices[2].x) / 3.0f;
    point->y = ((vertices[0].y + vertices[1].y) + vertices[2].y) / 3.0f;
}

void COLS_GetParallelogramRepresentativePoint(Vector2 *point, const CollisionParallelogram *shape) {
    Vector2 first;
    Vector2 second;
    Vector2 third;
    first.x = shape->origin.x + shape->edgeA.x;
    first.y = shape->origin.y + shape->edgeA.y;
    second.x = shape->origin.x + shape->edgeB.x;
    second.y = shape->origin.y + shape->edgeB.y;
    third.x = second.x + shape->edgeA.x;
    third.y = second.y + shape->edgeA.y;
    point->x = (((shape->origin.x + first.x) + second.x) + third.x) / 4.0f;
    point->y = (((shape->origin.y + first.y) + second.y) + third.y) / 4.0f;
}

void COLS_GetPolygonRepresentativePoint(Vector2 *point, const CollisionPolygon *shape) {
    uint32_t index;
    Vector2 sum;
    sum.x = 0.0f;
    sum.y = 0.0f;
    for (index = 0; index < shape->count; ++index) {
        sum.x += shape->vertices[index].x;
        sum.y += shape->vertices[index].y;
    }
    point->x = sum.x / ((float)(shape->count));
    point->y = sum.y / ((float)(shape->count));
}

int32_t COLS_GetShapeRepresentativePoint(Vector2 *point, const CollisionQuery *shape) {
    switch (shape->mode) {
    case CQ_Point: {
        const Vector2 *const source = &shape->shape.point;
        point->x = source->x;
        point->y = source->y;
        break;
    }
    case CQ_Line:
        COLS_GetLineRepresentativePoint(point, &shape->shape.line);
        break;
    case CQ_Polyline:
        break;
    case CQ_Circle: {
        const CollisionCircle *const circle = &shape->shape.circle;
        point->x = circle->center.x;
        point->y = circle->center.y;
        break;
    }
    case CQ_Triangle:
        COLS_GetTriangleRepresentativePoint(point, shape->shape.triangle);
        break;
    case CQ_Parallelogram:
        COLS_GetParallelogramRepresentativePoint(point, &shape->shape.parallelogram);
        break;
    case CQ_Polygon:
        COLS_GetPolygonRepresentativePoint(point, &shape->shape.polygon);
        break;
    }
    return 1;
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include "s1/task/scen/scen_dc.h"
int32_t g_sceneRaycastSource = 0;
int32_t g_sceneRaycastHitKind = 0;


#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct CollisionPolygon {
    uint32_t count;
    Vector2 vertices[4];
};
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void COLS_GetParallelogramBounds(SHEN_CONST CollisionParallelogram *box, CollisionBounds *bounds) {
    bounds->maximum.x = box->origin.x;
    bounds->minimum.x = box->origin.x;
    if (box->edgeA.x < 0.0f)
        bounds->minimum.x += box->edgeA.x;
    else
        bounds->maximum.x += box->edgeA.x;
    if (box->edgeB.x < 0.0f)
        bounds->minimum.x += box->edgeB.x;
    else
        bounds->maximum.x += box->edgeB.x;
    bounds->maximum.y = box->origin.y;
    bounds->minimum.y = box->origin.y;
    if (box->edgeA.y < 0.0f)
        bounds->minimum.y += box->edgeA.y;
    else
        bounds->maximum.y += box->edgeA.y;
    if (box->edgeB.y < 0.0f)
        bounds->minimum.y += box->edgeB.y;
    else
        bounds->maximum.y += box->edgeB.y;
}

int32_t COLS_TestStripLine(const void *first, const void *second) {
    CollisionParallelogram box;
    COLS_BuildStripParallelogram(((const CollisionQueryLine *)(first)), &box);
    return COLS_TestParallelogramLine(&box, second);
}

int32_t COLS_TestStripPoint(const void *first, const void *second) {
    CollisionParallelogram box;
    COLS_BuildStripParallelogram(((const CollisionQueryLine *)(first)), &box);
    return COLS_TestParallelogramPoint(&box, second);
}

int32_t COLS_TestPolygonTriangle(const void *first, const void *second) {
    CollisionBounds bounds;
    CollisionBounds triangleBounds;
    Vector2 fan[3];
    uint32_t slot;
    uint32_t vertex;
    const CollisionPolygon *const polygon = ((const CollisionPolygon *)(first));
    switch (polygon->count) {
    case 0:
        return 0;
    case 1:
        return COLS_TestTrianglePoint(second, polygon->vertices);
    case 2:
        return COLS_TestTriangleLine(second, polygon->vertices);
    }
    {
        const Vector2 *const v = ((const Vector2 *)(second));
        const float a = v[0].x;
        const float b = v[1].x;
        const float c = v[2].x;
        triangleBounds.minimum.x = (c > b ? b : c) > a ? a : (c > b ? b : c);
    }
    {
        const Vector2 *const v = ((const Vector2 *)(second));
        const float a = v[0].y;
        const float b = v[1].y;
        const float c = v[2].y;
        triangleBounds.minimum.y = (c > b ? b : c) > a ? a : (c > b ? b : c);
    }
    {
        const Vector2 *const v = ((const Vector2 *)(second));
        const float a = v[0].x;
        const float b = v[1].x;
        const float c = v[2].x;
        triangleBounds.maximum.x = a > (b > c ? b : c) ? a : (b > c ? b : c);
    }
    {
        const Vector2 *const v = ((const Vector2 *)(second));
        const float a = v[0].y;
        const float b = v[1].y;
        const float c = v[2].y;
        triangleBounds.maximum.y = a > (b > c ? b : c) ? a : (b > c ? b : c);
    }
    COLS_GetPolygonBounds(first, &bounds);
    if (triangleBounds.minimum.x > bounds.maximum.x || bounds.minimum.x > triangleBounds.maximum.x || triangleBounds.minimum.y > bounds.maximum.y ||
        bounds.minimum.y > triangleBounds.maximum.y)
        return 0;
    fan[0] = polygon->vertices[2];
    fan[1] = polygon->vertices[1];
    fan[2] = polygon->vertices[0];
    slot = 1;
    vertex = 2;
    for (;;) {
        if (COLS_TestTriangleTriangle(fan, second))
            return 1;
        if (vertex >= polygon->count - 1U)
            return 0;
        fan[slot] = polygon->vertices[++vertex];
        slot ^= 1U;
    }
}

int32_t COLS_TestPolygonPolygon(const void *first, const void *second) {
    CollisionBounds a;
    CollisionBounds b;
    Vector2 fan[3];
    uint32_t slot;
    uint32_t vertex;
    const CollisionPolygon *const polygon = ((const CollisionPolygon *)(second));
    switch (polygon->count) {
    case 0:
        return 0;
    case 1:
        return COLS_TestPolygonPoint(first, polygon->vertices);
    case 2:
        return COLS_TestPolygonLine(first, polygon->vertices);
    }
    COLS_GetPolygonBounds(first, &a);
    COLS_GetPolygonBounds(second, &b);
    if (a.minimum.x > b.maximum.x || b.minimum.x > a.maximum.x || a.minimum.y > b.maximum.y || b.minimum.y > a.maximum.y)
        return 0;
    fan[0] = polygon->vertices[2];
    fan[1] = polygon->vertices[1];
    fan[2] = polygon->vertices[0];
    slot = 1;
    vertex = 2;
    for (;;) {
        if (COLS_TestPolygonTriangle(first, fan))
            return 1;
        if (vertex >= polygon->count - 1U)
            return 0;
        fan[slot] = polygon->vertices[++vertex];
        slot ^= 1U;
    }
}

#if !defined(SHENMUE_TARGET_WHATS_DC)
int32_t COLS_TestStripPolygon(const void *first, const void *second) {
    CollisionParallelogram box;
    COLS_BuildStripParallelogram(((const CollisionQueryLine *)(first)), &box);
    return COLS_TestPolygonParallelogram(second, &box);
}
#endif

void COLS_OrderQueryBounds(Vector2 *minimum, Vector2 *maximum) {
    if (minimum->x > maximum->x) {
        const float saved = minimum->x;
        minimum->x = maximum->x;
        maximum->x = saved;
    }
    if (minimum->y > maximum->y) {
        const float saved = minimum->y;
        minimum->y = maximum->y;
        maximum->y = saved;
    }
}

#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1

void COLS_GetLineRepresentativePoint(Vector2 *point, const CollisionQueryLine *line) {
    point->x = (line->end.x + line->start.x) / 2.0f;
    point->y = (line->end.y + line->start.y) / 2.0f;
}

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

int32_t CalculateVectorDistanceAndExecuteMathFn(const Vector3 *start, const Vector3 *end, float radius, const uint8_t *mask) {
    CollisionLineQuery query;
    float epsilon;
    float startX = 0.0f;
    float startZ = 0.0f;
    float endX = 0.0f;
    float endZ = 0.0f;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const player = control->ryo;
    Vector3 localEnd;
    Vector3 localStart;
    if (!player)
        return 0;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(player));
    CHAR_WorldToLocalPoint(player, end, &localEnd);
    CHAR_WorldToLocalPoint(player, start, &localStart);
    startX = localStart.x;
    startZ = localStart.z;
    endX = localEnd.x;
    endZ = localEnd.z;
    memset(&query, 0, sizeof(query));
    query.mode = CQ_Line;
    epsilon = kCollisionPathEpsilon;
    if (!(radius > epsilon)) {
        if (SHEN_FABS(startX - endX) < epsilon && SHEN_FABS(startZ - endZ) < epsilon)
            return 0;
    } else {
        float offsetX;
        float offsetZ;
        Vector3 direction;
        direction.x = endX - startX;
        direction.y = 0.0f;
        direction.z = endZ - startZ;
        if (SHEN_FABS(direction.x) < epsilon && SHEN_FABS(direction.y) < epsilon && SHEN_FABS(direction.z) < epsilon)
            return 0;
        njUnitVector(&direction);
        offsetX = direction.x * radius;
        offsetZ = direction.z * radius;
        query.end.x = endX - offsetZ;
        query.end.y = endZ + offsetX;
        query.start.x = startX - offsetZ;
        query.start.y = startZ + offsetX;
        if (ExecuteMathFnWrapper(&query, mask))
            return 1;
        query.mode = CQ_Line;
        endZ -= offsetX;
        startZ -= offsetX;
        endX += offsetZ;
        startX += offsetZ;
    }
    query.end.x = endX;
    query.end.y = endZ;
    query.start.x = startX;
    query.start.y = startZ;
    return ExecuteMathFnWrapper(&query, mask) != 0 ? 1 : 0;
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void COLS_DispatchSweptQuery(const CollisionQuery *shape, void *query) {
    uint32_t index;
    const int32_t mode = *((const int32_t *)(query));
    const CollisionSweepResult *const result = ((const CollisionSweepResult *)(((const SHEN_BYTE *)(query)) + 0xc));
    index = (((uint32_t)(mode)) - 9U) * 9U + ((uint32_t)(shape->mode));
    kCollisionSweepIntersections[result->flags.alternate ? 1 : 0][index](query, &shape->shape);
}

void COLS_QuerySweptMap(CollisionQuery *query, const uint8_t *mask) {
    const SHEN_BYTE *base;
    CollisionQuery normalized;
    if (!g_activeMapQuerySet || !g_activeMapQuerySet->collisionSize)
        return;

    COLS_NormalizeQuery(&normalized, query);
    g_selectedCollisionFunction = nullptr;
    base = ((const SHEN_BYTE *)(g_activeMapQuerySet->collision));

    {
        Vector2i minimum;
        Vector2i maximum;
        Vector2i cell;
        if (!COLS_GetQueryGridBounds(&minimum, &maximum, &normalized, 0)) {
            for (cell.y = minimum.y; cell.y <= maximum.y; ++cell.y) {
                for (cell.x = minimum.x; cell.x <= maximum.x; ++cell.x) {
                    const MapQueryGridBinding *grid = &(g_collisionGridBindings[0]);
                    const int32_t *entry = ((const int32_t *)(((const SHEN_BYTE *)(grid->entries)) + grid->cellOffsets[grid->header->width * cell.y + cell.x]));
                    while (*entry != -1) {
                        const int32_t *record = ((const int32_t *)(base + *entry));
                        const int32_t id = *record++;
                        if (!mask || (mask[id >> 3] & (1 << (id & 7)))) {
                            COLS_DispatchSweptQuery(((const CollisionQuery *)(record)), &normalized.shape.extended9);
                            if (normalized.shape.extended9.CRQ_U1 result.flags.result == 2)
                                goto done;
                        }
                        ++entry;
                    }
                }
            }
        }
    done:
        query->shape.extended9.CRQ_U1 result = normalized.shape.extended9.CRQ_U1 result;
    }
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const CollisionSweepIntersection kCollisionSweepIntersections[2][18] = {
    {COLS_TestRayPoint, COLS_TestRayLine, COLS_TestRayPolyline, COLS_TestRayCircle, COLS_TestRayTriangle, COLS_TestRayParallelogram, COLS_TestRayPolygon,
        COLS_SweptQueryNullsub, COLS_SweptQueryNullsub, COLS_TestSweptCirclePoint, COLS_TestSweptCircleLine, COLS_TestSweptCirclePolyline,
        COLS_TestSweptCircleCircle, COLS_TestSweptCircleTriangle, COLS_TestSweptCircleParallelogram, COLS_TestSweptCirclePolygon, COLS_SweptQueryNullsub,
        COLS_SweptQueryNullsub},
    {COLS_TestAlternateRayPoint, COLS_TestAlternateRayLine, COLS_TestAlternateRayPolyline, COLS_TestAlternateRayCircle, COLS_TestAlternateRayTriangle,
        COLS_TestAlternateRayParallelogram, COLS_TestAlternateRayPolygon, COLS_SweptQueryNullsub, COLS_SweptQueryNullsub, COLS_TestAlternateSweptCirclePoint,
        COLS_TestAlternateSweptCircleLine, COLS_TestAlternateSweptCirclePolyline, COLS_TestAlternateSweptCircleCircle, COLS_TestAlternateSweptCircleTriangle,
        COLS_TestAlternateSweptCircleParallelogram, COLS_TestAlternateSweptCirclePolygon, COLS_SweptQueryNullsub, COLS_SweptQueryNullsub}};
#endif
