#include "common/types_dc.h"
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/collision_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/scene_memory_dc.h"
#include "s1/debug_print_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#include <stdio.h>
#include <string.h>
#include <mathf.h>
#include <private.h>

MapQuerySet *g_activeMapQuerySet = nullptr;
uint32_t g_collisionSelectionFlags = 0;
float g_characterGroundDropLimit = 0.0f;
uint32_t g_collisionTransformEnabled = 0;
Matrix4x4 g_collisionTransform = SHEN_ZERO;
MapQueryGridBinding g_collisionGridBindings[6] = {0};
const int32_t *g_selectedCollisionFunction = nullptr;
CharacterCollisionWork *g_characterCollisionHead = nullptr;
CharacterCollisionWork *g_characterCollisionIterator = nullptr;

AuxiliaryCollisionRecord g_auxiliaryCollisionRecords[kAuxiliaryCollisionCapacity] = {0};
int32_t g_auxiliaryCollisionCount = 0;
int32_t g_auxiliaryCollisionIndex = 0;

int32_t COLS_GetPointGridCell(float x, float z, int32_t section) {
    float relativeZ;
    int32_t cellZ;
    const MapQueryGridHeader *grid = &(*g_collisionGridBindings[section].header);
    const float relativeX = x - grid->minX;
    int32_t cellX;
    if (relativeX < 0.0f)
        cellX = 0;
    else if (relativeX > grid->spanX)
        cellX = grid->width - 1;
    else
        cellX = ((int32_t)(relativeX / grid->cellSizeX));
    relativeZ = SHEN_FMA(1.0f, grid->zOrigin, -z);

    if (relativeZ < 0.0f)
        cellZ = 0;
    else if (relativeZ > grid->spanZ)
        cellZ = grid->height - 1;
    else
        cellZ = ((int32_t)(relativeZ / grid->cellSizeZ));
    if (cellX >= 0 && cellX < grid->width && cellZ >= 0 && cellZ < grid->height)
        return grid->width * cellZ + cellX;
    return -1;
}

int32_t COLS_QueryPointProperties(float x, float z, MapQueryRecordPredicate *predicate, void *output) {
    Vector3 point = {0};
    point.x = x;
    point.y = 0.0f;
    point.z = z;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&point, &point);
        Matrix4x4_Pop(1);
    }
    if (g_activeMapQuerySet) {
        uint32_t record[5];
        if (COLS_FindPointRecord(record, &point, 5, predicate, g_activeMapQuerySet->property, g_activeMapQuerySet->propertySize, 5)) {
            memcpy(output, record + 1, 16);
            return 1;
        }
    }
    return 0;
}

const int32_t *COLS_ResolveSelectedCollisionFunction() {
    if (g_selectedCollisionFunction && *g_selectedCollisionFunction == CQ_Polyline)
        g_selectedCollisionFunction = ((const int32_t *)(&g_collisionPolylineHit));
    return g_selectedCollisionFunction;
}

const CollisionQuery *COLS_GetNextCharacterCollisionShape(Character **character, int32_t mode) {
    Vector3 position;
    float playerY;
    CollisionQuery *result;
    float playerTop;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const player = control->ryo;

    CHAR_GetLocalPosition(player, &position);
    playerY = position.y;
    *character = nullptr;
    result = nullptr;
    playerTop = playerY + 1.8f;
    while (g_characterCollisionIterator && !result) {
        CharacterCollisionWork *const work = g_characterCollisionIterator;
        if (CHAR_IsActive(work->character)) {
            CHAR_GetLocalPosition(work->character, &position);
            {
const CharacterNodePrefix *const playerParent = CHAR_GetTransformNode(player)->transformLink;
            if (playerParent == CHAR_GetTransformNode(work->character)->transformLink && !(position.y > playerTop) &&
                (position.y + work->height) - playerY > 0.5f) {
                if (!CHAR_IsVisible(work->character))
                    work->publishedFlags &= ~0x100U;
                if ((work->publishedFlags & 0x100U) && (work->publishedFlags & 4U) && (mode || CHAR_HasMotionFlags(work->character, 0))) {
                    result = &work->shape;
                    *character = work->character;
                }
            }
        
}
}
        g_characterCollisionIterator = g_characterCollisionIterator->next;
    }
    return result;
}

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

    query.mode = CQ_Line;
    if (radius == 0.0f) {
        if (localStart.x == localEnd.x && localStart.z == localEnd.z)
            return 0;
        {
    struct Vector2 initialValue0 = {0};
    initialValue0.x = localEnd.x;
    initialValue0.y = localEnd.z;
    query.end = initialValue0;
}
        {
    struct Vector2 initialValue1 = {0};
    initialValue1.x = localStart.x;
    initialValue1.y = localStart.z;
    query.start = initialValue1;
}
    } else {
        Vector3 displacement;
        int32_t index;
        Vector3 direction = {0};
    direction.x = localEnd.x - localStart.x;
    direction.y = localEnd.y - localStart.y;
    direction.z = localEnd.z - localStart.z;
        direction.y = 0.0f;
        {
    struct Vector3 initialValue2 = {0};
    initialValue2.x = localEnd.x - localStart.x;
    initialValue2.y = localEnd.y - localStart.y;
    initialValue2.z = localEnd.z - localStart.z;
    displacement = initialValue2;
}
        if (Vector3_CalcMagnitude(&displacement) < 0.0009999999f)
            return 0;
        Vector3_NormalizeInPlace(&(direction));
        direction.x *= radius;
        direction.z *= radius;
        {
    struct Vector2 initialValue3 = {0};
    initialValue3.x = localEnd.x - direction.z;
    initialValue3.y = localEnd.z + direction.x;
    query.end = initialValue3;
}
        {
    struct Vector2 initialValue4 = {0};
    initialValue4.x = localStart.x - direction.z;
    initialValue4.y = localStart.z + direction.x;
    query.start = initialValue4;
}
        {
float firstLine[4] = {0};
    firstLine[0] = query.end.x;
    firstLine[1] = query.end.y;
    firstLine[2] = query.start.x;
    firstLine[3] = query.start.y;
        for (index = 0; index < 4; ++index) {
            const uint32_t magnitude = ((uint32_t)floatAsU32(firstLine[index])) & 0x7fffffffU;
            if (magnitude && (magnitude < 0x800000U || magnitude > 0x7f7fffffU))
                return 0;
        }
        if (COLS_TestSegmentAgainstCharacters(query.end.x, query.end.y, query.start.x, query.start.y))
            return 1;
        if (((int8_t)(ExecuteMathFnWrapper(&query, mask))))
            return 1;
        query.mode = CQ_Line;
        {
    struct Vector2 initialValue5 = {0};
    initialValue5.x = localEnd.x + direction.z;
    initialValue5.y = localEnd.z - direction.x;
    query.end = initialValue5;
}
        {
    struct Vector2 initialValue6 = {0};
    initialValue6.x = localStart.x + direction.z;
    initialValue6.y = localStart.z - direction.x;
    query.start = initialValue6;
}
    
}
}
    {
float line[4] = {0};
    line[0] = query.end.x;
    line[1] = query.end.y;
    line[2] = query.start.x;
    line[3] = query.start.y;
    { int32_t index = 0;
for (; index < 4; ++index) {
        const uint32_t magnitude = ((uint32_t)floatAsU32(line[index])) & 0x7fffffffU;
        if (magnitude && (magnitude < 0x800000U || magnitude > 0x7f7fffffU))
            return 0;
    }
}
    if (COLS_TestSegmentAgainstCharacters(query.end.x, query.end.y, query.start.x, query.start.y))
        return 1;
    return ((int8_t)(ExecuteMathFnWrapper(&query, mask)));

}
}

void COLS_RecordPolylineSegment(const void *source) {
    const Vector2 *const points = ((const Vector2 *)(source));
    g_collisionPolylineHit.mode = CQ_Line;
    g_collisionPolylineHit.end = points[0];
    g_collisionPolylineHit.start = points[1];
}

int32_t COLS_TestPointPoint(const void *first, const void *second) {
    const Vector2 *a = ((const Vector2 *)(first));
    const Vector2 *b = ((const Vector2 *)(second));
    return a->x == b->x && a->y == b->y;
}

int32_t COLS_TestCirclePoint(const void *first, const void *second) {
    const CollisionCircle *circle = ((const CollisionCircle *)(first));
    const Vector2 *point = ((const Vector2 *)(second));
    const float dx = point->x - circle->center.x;
    const float dy = point->y - circle->center.y;
    const float remaining = circle->radius * circle->radius - dx * dx;
    return !(0.0f > remaining - dy * dy);
}

int32_t COLS_TestLinePointScalar(const void *first, const void *second) {
    const CollisionQueryLine *line = ((const CollisionQueryLine *)(first));
    const Vector2 *point = ((const Vector2 *)(second));
    Vector2 a = {0};
    a.x = line->end.x - point->x;
    a.y = line->end.y - point->y;
    {
Vector2 b = {0};
    b.x = line->start.x - point->x;
    b.y = line->start.y - point->y;
    if (a.x * b.y - a.y * b.x != 0.0f)
        return 0;
    return !(SHEN_FMA(a.x, b.x, a.y * b.y) > 0.0f);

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
        if (COLS_TestLinePointScalar(points + index - 1, second)) {
            COLS_RecordPolylineSegment(points + index - 1);
            return 1;
        }
    }
    return 0;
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
        CollisionQueryLine diagonal = {0};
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

#if SHENMUE_IS_DEMO
int32_t COLS_ReturnOne_1() {
    return 1;
}
#endif

int32_t COLS_TestLineLine(const void *first, const void *second) {
    float fourthCross;
    const CollisionQueryLine *a = ((const CollisionQueryLine *)(first));
    const CollisionQueryLine *b = ((const CollisionQueryLine *)(second));
    Vector2 v0 = {0};
    v0.x = a->end.x - b->end.x;
    v0.y = a->end.y - b->end.y;
    {
Vector2 v1 = {0};
    v1.x = b->end.x - a->start.x;
    v1.y = b->end.y - a->start.y;
    {
Vector2 v2 = {0};
    v2.x = a->start.x - b->start.x;
    v2.y = a->start.y - b->start.y;
    {
Vector2 v3 = {0};
    v3.x = b->start.x - a->end.x;
    v3.y = b->start.y - a->end.y;
    {
const float firstCross = SHEN_FMA(-v0.y, v1.x, v0.x * v1.y);
    const float secondCross = SHEN_FMA(-v1.y, v2.x, v1.x * v2.y);
    const float thirdCross = SHEN_FMA(-v2.y, v3.x, v2.x * v3.y);
    bool positive = firstCross > 0.0f || secondCross > 0.0f;
    bool negative = firstCross < 0.0f || secondCross < 0.0f;
    if (positive && negative)
        return 0;
    fourthCross = SHEN_FMA(-v3.y, v0.x, v3.x * v0.y);
    positive |= thirdCross > 0.0f;
    negative |= thirdCross < 0.0f;
    if (positive && negative)
        return 0;
    positive |= fourthCross > 0.0f;
    negative |= fourthCross < 0.0f;
    return !(positive && negative) && (positive || negative);

}

}

}

}
}

int32_t COLS_TestCircleLine(const void *first, const void *second) {
    float length;
    float discriminant;
    float endDistance;
    const CollisionCircle *circle = ((const CollisionCircle *)(first));
    const CollisionQueryLine *line = ((const CollisionQueryLine *)(second));
    const float vx = line->start.x - line->end.x;
    const float vy = line->start.y - line->end.y;
    const float dx = line->end.x - circle->center.x;
    const float dy = line->end.y - circle->center.y;
    const float distance = SHEN_FMA(dy, dy, dx * dx) - circle->radius * circle->radius;
    const float dot = SHEN_FMA(dy, vy, vx * dx);
    if (!(distance > 0.0f))
        return 1;
    length = SHEN_FMA(vx, vx, vy * vy);
    discriminant = SHEN_FMA(dot, dot, -(distance * length));
    endDistance = ((distance + dot) + dot) + length;
    if (discriminant < 0.0f)
        return 0;
    if (endDistance > 0.0f && (dot > 0.0f || -dot > length))
        return 0;
    return 1;
}

int32_t COLS_TestTriangleLine(const void *first, const void *second) {
    CollisionQueryLine *line;
    CollisionQueryLine edge;
    const Vector2 *const triangle = ((const Vector2 *)(first));
    line = ((const CollisionQueryLine *)(second));
    if (line->end.x == line->start.x && line->end.y == line->start.y)
        return COLS_TestTrianglePoint(first, &line->end);
    if (COLS_TestTrianglePoint(first, &line->end) == 1 || COLS_TestTrianglePoint(first, &line->start) == 1)
        return 1;
    {
    struct CollisionQueryLine initialValue7 = {0};
    initialValue7.end = triangle[0];
    initialValue7.start = triangle[1];
    edge = initialValue7;
}
    if (COLS_TestLineLine(&edge, &(*line)))
        return 1;
    edge.start = triangle[2];
    return COLS_TestLineLine(&edge, &(*line)) != 0;
}

int32_t COLS_TestParallelogramLine(const void *first, const void *second) {
    const CollisionParallelogram *box = ((const CollisionParallelogram *)(first));
    const CollisionQueryLine *line = ((const CollisionQueryLine *)(second));
    if (COLS_TestParallelogramPoint(first, &line->end) == 1 || COLS_TestParallelogramPoint(first, &line->start) == 1)
        return 1;
    {
CollisionQueryLine diagonal = {0};
    diagonal.end.x = box->origin.x + box->edgeB.x;
    diagonal.end.y = box->origin.y + box->edgeB.y;
    diagonal.start.x = box->origin.x + box->edgeA.x;
    diagonal.start.y = box->origin.y + box->edgeA.y;
    if (COLS_TestLineLine(&diagonal, &(*line)))
        return 1;
    diagonal.end = box->origin;
    diagonal.start.x += box->edgeB.x;
    diagonal.start.y += box->edgeB.y;
    return COLS_TestLineLine(&diagonal, &(*line)) != 0;

}
}

int32_t COLS_TestPolygonLine(const void *first, const void *second) {
    CollisionQueryLine *line;
    uint32_t half;
    uint32_t index;
    const uint32_t count = *((const uint32_t *)(first));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(first)) + sizeof(count)));
    if (!count)
        return 0;
    if (count == 1)
        return COLS_TestLinePoint(second, points);
    if (count == 2)
        return COLS_TestLineLine(points, second);
    line = ((const CollisionQueryLine *)(second));
    if (COLS_TestPolygonPoint(first, &line->end) == 1 || COLS_TestPolygonPoint(first, &line->start) == 1)
        return 1;
    half = count >> 1;
    for (index = 0; index < count - half; ++index) {
        CollisionQueryLine diagonal = {0};
    diagonal.end = points[index];
    diagonal.start = points[half + index];
        if (COLS_TestLineLine(&diagonal, second))
            return 1;
    }
    return 0;
}

int32_t COLS_TestTriangleCircle(const void *first, const void *second) {
    CollisionQueryLine edge;
    const CollisionCircle *circle = ((const CollisionCircle *)(second));
    const Vector2 *const triangle = ((const Vector2 *)(first));
    if (COLS_TestTrianglePoint(first, &circle->center))
        return 1;
    if (COLS_TestCircleLine(second, triangle) || COLS_TestCircleLine(second, triangle + 1))
        return 1;
    {
    struct CollisionQueryLine initialValue8 = {0};
    initialValue8.end = triangle[0];
    initialValue8.start = triangle[2];
    edge = initialValue8;
}
    return COLS_TestCircleLine(second, &edge);
}

int32_t COLS_TestParallelogramCircle(const void *first, const void *second) {
    float squared;
    float dx;
    float dy;
    const CollisionParallelogram *box = ((const CollisionParallelogram *)(first));
    const CollisionCircle *circle = ((const CollisionCircle *)(second));
    if (COLS_TestParallelogramPoint(first, &circle->center) == 1)
        return 1;
    squared = circle->radius * circle->radius;
    dx = box->origin.x - circle->center.x;
    dy = box->origin.y - circle->center.y;
    if (COLS_TestCircleSegment(squared, dx, dy, box->edgeA.x, box->edgeA.y))
        return 1;
    if (COLS_TestCircleSegment(squared, dx, dy, box->edgeB.x, box->edgeB.y))
        return 1;
    if (COLS_TestCircleSegment(squared, dx + box->edgeB.x, dy + box->edgeB.y, box->edgeA.x, box->edgeA.y))
        return 1;
    return COLS_TestCircleSegment(squared, box->edgeA.x + dx, box->edgeA.y + dy, box->edgeB.x, box->edgeB.y) != 0;
}

int32_t COLS_TestPolygonCircle(const void *first, const void *second) {
    uint32_t index;
    CollisionQueryLine edge;
    const uint32_t count = *((const uint32_t *)(first));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(first)) + sizeof(count)));
    if (!count)
        return 0;
    if (count == 1)
        return COLS_TestCirclePoint(second, points);
    if (count == 2)
        return COLS_TestCircleLine(second, points);

    if (COLS_TestPolygonPoint(first, second) == 1)
        return 1;
    for (index = 1; index < count; ++index) {
        if (COLS_TestCircleLine(second, points + index - 1) == 1)
            return 1;
    }
    {
    struct CollisionQueryLine initialValue9 = {0};
    initialValue9.end = points[count - 1];
    initialValue9.start = points[0];
    edge = initialValue9;
}
    return COLS_TestCircleLine(second, &edge);
}

#if SHENMUE_IS_DEMO
int32_t COLS_ReturnZero_2() {
    return 0;
}
#endif

void COLS_BuildStripParallelogram(const CollisionQueryLine *line, CollisionParallelogram *box) {
    const float dx = line->start.x - line->end.x;
    const float dy = line->start.y - line->end.y;
    float squared = SHEN_FMA(dy, dy, dx * dx);
    if (squared > 0.0f) {
        float scale;
        float sideX;
        float sideY;
        squared = fsrra(squared);
        scale = line->width * squared;
        sideX = dy * scale;
        sideY = -(dx * scale);
        box->origin.x = line->end.x - sideX;
        box->origin.y = line->end.y - sideY;
        box->edgeA.x = sideX + sideX;
        box->edgeA.y = sideY + sideY;
        box->edgeB.x = dx;
        box->edgeB.y = dy;
    } else {
        box->origin.x = line->end.x;
        box->origin.y = line->end.y;
        box->edgeA.x = 0.0f;
        box->edgeA.y = 0.0f;
        box->edgeB.x = 0.0f;
        box->edgeB.y = 0.0f;
    }
}

int32_t COLS_TestStripTriangle(const void *first, const void *second) {
    CollisionParallelogram box;
    COLS_MakeStripParallelogram(((const CollisionQueryLine *)(first)), &box);
    return COLS_TestParallelogramTriangle(&box, second);
}

int32_t COLS_TestStripParallelogram(const void *first, const void *second) {
    CollisionParallelogram box;
    COLS_MakeStripParallelogram(((const CollisionQueryLine *)(first)), &box);
    return COLS_TestParallelogramParallelogram(&box, second);
}

int32_t COLS_TestStripPolygon(const void *first, const void *second) {
    CollisionParallelogram box;
    COLS_MakeStripParallelogram(((const CollisionQueryLine *)(first)), &box);
    return COLS_TestPolygonParallelogram(second, &box);
}

int32_t COLS_TestStripStrip(const void *first, const void *second) {
    CollisionParallelogram a;
    CollisionParallelogram b;
    COLS_MakeStripParallelogram(((const CollisionQueryLine *)(first)), &a);
    COLS_MakeStripParallelogram(((const CollisionQueryLine *)(second)), &b);
    return COLS_TestParallelogramParallelogram(&a, &b);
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

    COLS_GetPolygonBounds(first, &a);
    COLS_GetPolygonBounds(second, &b);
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

int32_t COLS_TestStripPolylineSqrt(const void *first, const void *second) {
    CollisionParallelogram box;
    uint32_t index;
    const uint32_t count = *((const uint32_t *)(second));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(second)) + sizeof(count)));
    if (!count)
        return 0;

    COLS_MakeStripParallelogram(((const CollisionQueryLine *)(first)), &box);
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

int32_t COLS_TestCapsulePolyline(const void *first, const void *second) {
    CollisionQueryLine *capsule;
    CollisionCircle circle;
    CollisionCircle other;
    const uint32_t count = *((const uint32_t *)(second));
    const Vector2 *const points = ((const Vector2 *)(((const SHEN_BYTE *)(second)) + sizeof(count)));
    if (!count)
        return 0;
    if (count == 1)
        return COLS_TestCapsulePoint(first, points);
    capsule = ((const CollisionQueryLine *)(first));
    {
    struct CollisionCircle initialValue10 = {0};
    initialValue10.radius = capsule->width;
    initialValue10.center = capsule->end;
    circle = initialValue10;
}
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
    {
    struct CollisionCircle initialValue11 = {0};
    initialValue11.radius = capsule->width;
    initialValue11.center = capsule->start;
    other = initialValue11;
}
    { uint32_t index = 1;
for (; index < count; ++index) {
        if (COLS_TestCircleLine(&circle, points + index - 1) || COLS_TestCircleLine(&other, points + index - 1)) {
            COLS_RecordPolylineSegment(points + index - 1);
            return 1;
        }
    }
}
    return COLS_TestStripPolylineSqrt(first, second);
}

int32_t COLS_TestCapsulePoint(const void *first, const void *second) {
    CollisionParallelogram box;
    const CollisionQueryLine *capsule = ((const CollisionQueryLine *)(first));
    CollisionCircle circle = {0};
    circle.radius = capsule->width;
    circle.center = capsule->end;
    if (COLS_TestCirclePoint(&circle, second) == 1)
        return 1;
    if (capsule->end.x == capsule->start.x && capsule->end.y == capsule->start.y)
        return 0;
    circle.center = capsule->start;
    if (COLS_TestCirclePoint(&circle, second) == 1)
        return 1;

    COLS_MakeStripParallelogram(&(*capsule), &box);
    return COLS_TestParallelogramPoint(&box, second);
}

int32_t COLS_TestCapsuleLine(const void *first, const void *second) {
    CollisionParallelogram box;
    const CollisionQueryLine *capsule = ((const CollisionQueryLine *)(first));
    CollisionCircle circle = {0};
    circle.radius = capsule->width;
    circle.center = capsule->end;
    if (COLS_TestCircleLine(&circle, second) == 1)
        return 1;
    if (capsule->end.x == capsule->start.x && capsule->end.y == capsule->start.y)
        return 0;
    circle.center = capsule->start;
    if (COLS_TestCircleLine(&circle, second) == 1)
        return 1;

    COLS_MakeStripParallelogram(&(*capsule), &box);
    return COLS_TestParallelogramLine(&box, second);
}

int32_t COLS_TestCapsuleCircle(const void *first, const void *second) {
    CollisionParallelogram box;
    const CollisionQueryLine *capsule = ((const CollisionQueryLine *)(first));
    CollisionCircle circle = {0};
    circle.radius = capsule->width;
    circle.center = capsule->end;
    if (COLS_TestCircleCircle(&circle, second) == 1)
        return 1;
    if (capsule->end.x == capsule->start.x && capsule->end.y == capsule->start.y)
        return 0;
    circle.center = capsule->start;
    if (COLS_TestCircleCircle(&circle, second) == 1)
        return 1;

    COLS_MakeStripParallelogram(&(*capsule), &box);
    return COLS_TestParallelogramCircle(&box, second);
}

int32_t COLS_TestCapsuleTriangle(const void *first, const void *second) {
    CollisionParallelogram box;
    const CollisionQueryLine *capsule = ((const CollisionQueryLine *)(first));
    CollisionCircle circle = {0};
    circle.radius = capsule->width;
    circle.center = capsule->end;
    if (COLS_TestTriangleCircle(second, &circle) == 1)
        return 1;
    if (capsule->end.x == capsule->start.x && capsule->end.y == capsule->start.y)
        return 0;
    circle.center = capsule->start;
    if (COLS_TestTriangleCircle(second, &circle) == 1)
        return 1;

    COLS_MakeStripParallelogram(&(*capsule), &box);
    return COLS_TestParallelogramTriangle(&box, second);
}

int32_t COLS_TestCapsuleParallelogram(const void *first, const void *second) {
    CollisionParallelogram box;
    const CollisionQueryLine *capsule = ((const CollisionQueryLine *)(first));
    CollisionCircle circle = {0};
    circle.radius = capsule->width;
    circle.center = capsule->end;
    if (COLS_TestParallelogramCircle(second, &circle) == 1)
        return 1;
    if (capsule->end.x == capsule->start.x && capsule->end.y == capsule->start.y)
        return 0;
    circle.center = capsule->start;
    if (COLS_TestParallelogramCircle(second, &circle) == 1)
        return 1;

    COLS_MakeStripParallelogram(&(*capsule), &box);
    return COLS_TestParallelogramParallelogram(&box, second);
}

int32_t COLS_TestCapsulePolygon(const void *first, const void *second) {
    CollisionParallelogram box;
    const CollisionQueryLine *capsule = ((const CollisionQueryLine *)(first));
    CollisionCircle circle = {0};
    circle.radius = capsule->width;
    circle.center = capsule->end;
    if (COLS_TestPolygonCircle(second, &circle) == 1)
        return 1;
    if (capsule->end.x == capsule->start.x && capsule->end.y == capsule->start.y)
        return 0;
    circle.center = capsule->start;
    if (COLS_TestPolygonCircle(second, &circle) == 1)
        return 1;

    COLS_MakeStripParallelogram(&(*capsule), &box);
    return COLS_TestPolygonParallelogram(second, &box);
}

int32_t COLS_TestCapsuleStrip(const void *first, const void *second) {
    CollisionCircle circle;
    const CollisionQueryLine *capsule = ((const CollisionQueryLine *)(first));
    CollisionParallelogram box;
    COLS_MakeStripParallelogram(((const CollisionQueryLine *)(second)), &box);
    {
    struct CollisionCircle initialValue12 = {0};
    initialValue12.radius = capsule->width;
    initialValue12.center = capsule->end;
    circle = initialValue12;
}
    if (COLS_TestParallelogramCircle(&box, &circle) == 1)
        return 1;
    if (capsule->end.x == capsule->start.x && capsule->end.y == capsule->start.y)
        return 0;
    circle.center = capsule->start;
    if (COLS_TestParallelogramCircle(&box, &circle) == 1)
        return 1;
    return COLS_TestStripStrip(first, second);
}

int32_t COLS_TestCapsuleCapsule(const void *first, const void *second) {
    CollisionParallelogram box;
    const CollisionQueryLine *capsule = ((const CollisionQueryLine *)(first));
    CollisionCircle circle = {0};
    circle.radius = capsule->width;
    circle.center = capsule->end;
    if (COLS_TestCapsuleCircle(second, &circle) == 1)
        return 1;
    circle.center = capsule->start;
    if (COLS_TestCapsuleCircle(second, &circle) == 1)
        return 1;

    COLS_MakeStripParallelogram(&(*capsule), &box);
    return COLS_TestCapsuleParallelogram(second, &box);
}

int32_t COLS_TestTriangleTriangle(const void *first, const void *second) {
    float lowA;
    float highA;
    float lowB;
    float highB;
    float widthA;
    float widthB;
    CollisionQueryLine edge;
    const Vector2 *const a = ((const Vector2 *)(first));
    const Vector2 *const b = ((const Vector2 *)(second));
    lowA = a[2].x > a[1].x ? a[1].x : a[2].x;
    highA = a[1].x > a[2].x ? a[1].x : a[2].x;
    lowB = b[2].x > b[1].x ? b[1].x : b[2].x;
    highB = b[1].x > b[2].x ? b[1].x : b[2].x;
    widthA = (a[0].x > highA ? a[0].x : highA) - (lowA > a[0].x ? a[0].x : lowA);
    widthB = (b[0].x > highB ? b[0].x : highB) - (lowB > b[0].x ? b[0].x : lowB);
    {
const Vector2 *const target = widthB > widthA ? a : b;
    const Vector2 *const edges = widthB > widthA ? b : a;
    {
    struct CollisionQueryLine initialValue13 = {0};
    initialValue13.end = edges[0];
    initialValue13.start = edges[1];
    edge = initialValue13;
}
    if (COLS_TestTriangleLine(target, &edge))
        return 1;
    edge.end = edges[2];
    if (COLS_TestTriangleLine(target, &edge))
        return 1;
    edge.start = edges[0];
    return COLS_TestTriangleLine(target, &edge) != 0;

}
}

int32_t COLS_TestParallelogramTriangle(const void *first, const void *second) {
    const CollisionParallelogram *box = ((const CollisionParallelogram *)(first));
    const Vector2 *const triangle = ((const Vector2 *)(second));
    struct CollisionSegment edge;
    CollisionBounds triangleBounds;
    CollisionBounds bounds;
    triangleBounds.minimum.x = (triangle[2].x > triangle[1].x ? triangle[1].x : triangle[2].x) > triangle[0].x
                                   ? triangle[0].x
                                   : (triangle[2].x > triangle[1].x ? triangle[1].x : triangle[2].x);
    triangleBounds.minimum.y = (triangle[2].y > triangle[1].y ? triangle[1].y : triangle[2].y) > triangle[0].y
                                   ? triangle[0].y
                                   : (triangle[2].y > triangle[1].y ? triangle[1].y : triangle[2].y);
    triangleBounds.maximum.x = triangle[0].x > (triangle[1].x > triangle[2].x ? triangle[1].x : triangle[2].x)
                                   ? triangle[0].x
                                   : (triangle[1].x > triangle[2].x ? triangle[1].x : triangle[2].x);
    triangleBounds.maximum.y = triangle[0].y > (triangle[1].y > triangle[2].y ? triangle[1].y : triangle[2].y)
                                   ? triangle[0].y
                                   : (triangle[1].y > triangle[2].y ? triangle[1].y : triangle[2].y);
    COLS_GetParallelogramBounds(box, &bounds);
    if (triangleBounds.minimum.x > bounds.maximum.x || bounds.minimum.x > triangleBounds.maximum.x || triangleBounds.minimum.y > bounds.maximum.y ||
        bounds.minimum.y > triangleBounds.maximum.y)
        return 0;
    if (triangleBounds.maximum.x - triangleBounds.minimum.x > bounds.maximum.x - bounds.minimum.x) {
        edge.end = triangle[0];
        edge.start = triangle[1];
        if (COLS_TestParallelogramLine(box, &edge))
            return 1;
        edge.end = triangle[2];
        if (COLS_TestParallelogramLine(box, &edge))
            return 1;
        edge.start = triangle[0];
        if (COLS_TestParallelogramLine(box, &edge))
            return 1;
        return 0;
    }
    edge.end = box->origin;
    edge.start.x = box->origin.x + box->edgeA.x;
    edge.start.y = box->origin.y + box->edgeA.y;
    if (COLS_TestTriangleLine(triangle, &edge))
        return 1;
    edge.start.x = box->origin.x + box->edgeB.x;
    edge.start.y = box->origin.y + box->edgeB.y;
    if (COLS_TestTriangleLine(triangle, &edge))
        return 1;
    edge.end.x = edge.start.x + box->edgeA.x;
    edge.end.y = edge.start.y + box->edgeA.y;
    if (COLS_TestTriangleLine(triangle, &edge))
        return 1;
    edge.start.x = box->origin.x + box->edgeA.x;
    edge.start.y = box->origin.y + box->edgeA.y;
    if (COLS_TestTriangleLine(triangle, &edge))
        return 1;
    return 0;
}

int32_t COLS_TestParallelogramParallelogram(const void *first, const void *second) {
    const CollisionParallelogram *edges;
    const void *target;
    struct CollisionSegment edge;
    CollisionBounds a;
    CollisionBounds b;
    COLS_GetParallelogramBounds(((const CollisionParallelogram *)(first)), &a);
    COLS_GetParallelogramBounds(((const CollisionParallelogram *)(second)), &b);
    if (a.minimum.x > b.maximum.x || b.minimum.x > a.maximum.x || a.minimum.y > b.maximum.y || b.minimum.y > a.maximum.y)
        return 0;
    if (a.maximum.x - a.minimum.x < b.maximum.x - b.minimum.x) {
        target = second;
        edges = ((const CollisionParallelogram *)(first));
    } else {
        edges = ((const CollisionParallelogram *)(second));
        target = first;
    }
    edge.end = edges->origin;
    edge.start.x = edges->origin.x + edges->edgeA.x;
    edge.start.y = edges->origin.y + edges->edgeA.y;
    if (COLS_TestParallelogramLine(target, &edge))
        return 1;
    edge.start.x = edges->origin.x + edges->edgeB.x;
    edge.start.y = edges->origin.y + edges->edgeB.y;
    if (COLS_TestParallelogramLine(target, &edge))
        return 1;
    edge.end.x = edge.start.x + edges->edgeA.x;
    edge.end.y = edge.start.y + edges->edgeA.y;
    if (COLS_TestParallelogramLine(target, &edge))
        return 1;
    edge.start.x = edges->origin.x + edges->edgeA.x;
    edge.start.y = edges->origin.y + edges->edgeA.y;
    if (COLS_TestParallelogramLine(target, &edge))
        return 1;
    return 0;
}

int32_t COLS_TestShapeIntersection(const void *first, const void *second) {
    uint32_t lower;
    uint32_t triangular;
    uint32_t index;
    int32_t high = *((const int32_t *)(first));
    int32_t low = *((const int32_t *)(second));
    const void *a = ((const SHEN_BYTE *)(first)) + sizeof(high);
    const void *b = ((const SHEN_BYTE *)(second)) + sizeof(low);
    if (low > high) {
        int32_t mode;
        const void *const saved = a;
        a = b;
        b = saved;
        mode = high;
        high = low;
        low = mode;
    }
    lower = ((uint32_t)(low));
    triangular = ((lower - 1U) * lower) >> 1;
    index = lower * 8U + ((uint32_t)(high)) - triangular;
    return kCollisionIntersections[index](a, b);
}

#if SHENMUE_IS_DEMO
void COLS_NoOp_11() {
}
#endif

#if SHENMUE_IS_DEMO
void COLS_NoOp_12() {
}
#endif

#if SHENMUE_IS_DEMO
void COLS_NoOp_13() {
}
#endif

void COLS_ApplyParentQueryTransform(SHEN_CONST CharacterNodePrefix *node) {
    if (!node)
        return;
    if (node->mapQuery) {
        g_activeMapQuerySet = ((MapQuerySet *)(node->mapQuery));
        return;
    }
    COLS_ApplyParentQueryTransform(node->transformLink);
    Matrix4x4_preTranslate(node->localPosition.x, node->localPosition.y, node->localPosition.z);
    if (node->localRotation.z)
        Matrix4x4_RotateAroundZ_Wrapper(node->localRotation.z);
    if (node->localRotation.y)
        Matrix4x4_RotateAroundY_Wrapper(node->localRotation.y);
    if (node->localRotation.x)
        Matrix4x4_RotateAroundX_Wrapper(node->localRotation.x);
    g_collisionTransformEnabled = 1;
}

void COLS_BindQueryGrids(const int32_t *offsets) {
    int32_t index;
    int32_t present[6];
    int32_t count = 0;
    if (g_activeMapQuerySet->collision) {
        present[count] = offsets[count];
        ++count;
    }
    if (g_activeMapQuerySet->height) {
        present[count] = offsets[count];
        ++count;
    }
    if (g_activeMapQuerySet->event) {
        present[count] = offsets[count];
        ++count;
    }
    if (g_activeMapQuerySet->undo) {
        present[count] = offsets[count];
        ++count;
    }
    if (g_activeMapQuerySet->sound) {
        present[count] = offsets[count];
        ++count;
    }
    if (g_activeMapQuerySet->property) {
        present[count] = offsets[count];
        ++count;
    }
    {
const SHEN_BYTE *const base = ((const SHEN_BYTE *)(offsets + count));
    for (index = 0; index < count; ++index) {
        MapQueryGridBinding *binding = &(g_collisionGridBindings[index]);
        if (present[index] == -1) {
            binding->header = nullptr;
            binding->cellOffsets = nullptr;
            binding->entries = nullptr;
        } else {
            binding->header = ((const MapQueryGridHeader *)(base + present[index]));
            binding->cellOffsets = ((const int32_t *)(((const SHEN_BYTE *)(binding->header)) + binding->header->cellIndexOffset));
            binding->entries = binding->cellOffsets + binding->header->cellCount + 1;
        }
    }

}
}

void COLS_SelectCharacterMapQuery(CharacterNodePrefix *node) {
    g_activeMapQuerySet = MAPCTRL_GetMapQuerySet(node->layer);
    if (!g_activeMapQuerySet)
        return;
    g_collisionTransformEnabled = 0;
    PushUnitMatrix();
    COLS_ApplyParentQueryTransform(node->transformLink);
    GetMatrix(&g_collisionTransform);
    Matrix4x4_Pop(1);
    if (g_activeMapQuerySet->sectionOffsetTable)
        COLS_BindQueryGrids(((const int32_t *)(g_activeMapQuerySet->sectionOffsetTable)));
}

void COLS_NormalizeQuery(void *destination, const void *source) {
    CollisionQuery *output = ((CollisionQuery *)(destination));
    const CollisionQuery *input = ((const CollisionQuery *)(source));
    int32_t index;
    Vector3 point;
    switch (input->mode) {
    case CQ_Circle:
        point.x = input->shape.circle.center.x;
        point.y = 0.0f;
        point.z = input->shape.circle.center.y;
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            Matrix4x4_TransformPoint(&point, &point);
            Matrix4x4_Pop(1);
        }
        output->shape.circle.center.x = point.x;
        output->shape.circle.center.y = -point.z;
        output->shape.circle.radius = input->shape.circle.radius;
        output->mode = CQ_Circle;
        break;
    case CQ_Strip:
    case CQ_Capsule:
        output->shape.line.width = input->shape.line.width;
    case CQ_Line:
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            point.x = input->shape.line.end.x;
            point.y = 0.0f;
            point.z = input->shape.line.end.y;
            Matrix4x4_TransformPoint(&point, &point);
            output->shape.line.end.x = point.x;
            output->shape.line.end.y = -point.z;
            point.x = input->shape.line.start.x;
            point.y = 0.0f;
            point.z = input->shape.line.start.y;
            Matrix4x4_TransformPoint(&point, &point);
            output->shape.line.start.x = point.x;
            output->shape.line.start.y = -point.z;
            Matrix4x4_Pop(1);
        } else {
            output->shape.line.end.x = input->shape.line.end.x;
            output->shape.line.end.y = -input->shape.line.end.y;
            output->shape.line.start.x = input->shape.line.start.x;
            output->shape.line.start.y = -input->shape.line.start.y;
        }
        output->mode = input->mode;
        break;
    case CQ_Point:
        point.x = input->shape.point.x;
        point.y = 0.0f;
        point.z = input->shape.point.y;
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            Matrix4x4_TransformPoint(&point, &point);
            Matrix4x4_Pop(1);
        }
        output->shape.point.x = point.x;
        output->shape.point.y = -point.z;
        output->mode = CQ_Point;
        break;
    case CQ_Triangle:
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            for (index = 0; index < 3; ++index) {
                point.x = input->shape.triangle[index].x;
                point.y = 0.0f;
                point.z = input->shape.triangle[index].y;
                Matrix4x4_TransformPoint(&point, &point);
                output->shape.triangle[index].x = point.x;
                output->shape.triangle[index].y = -point.z;
            }
            Matrix4x4_Pop(1);
        } else {
            for (index = 0; index <= 2; ++index) {
                output->shape.triangle[index].x = input->shape.triangle[index].x;
                output->shape.triangle[index].y = -input->shape.triangle[index].y;
            }
        }
        output->mode = CQ_Triangle;
        break;
    case CQ_Parallelogram:
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            point.x = input->shape.parallelogram.origin.x;
            point.y = 0.0f;
            point.z = input->shape.parallelogram.origin.y;
            Matrix4x4_TransformPoint(&point, &point);
            output->shape.parallelogram.origin.x = point.x;
            output->shape.parallelogram.origin.y = -point.z;
            point.x = input->shape.parallelogram.edgeA.x;
            point.y = 0.0f;
            point.z = input->shape.parallelogram.edgeA.y;
            Matrix4x4_Transform(&point, &point);
            output->shape.parallelogram.edgeA.x = point.x;
            output->shape.parallelogram.edgeA.y = -point.z;
            point.x = input->shape.parallelogram.edgeB.x;
            point.y = 0.0f;
            point.z = input->shape.parallelogram.edgeB.y;
            Matrix4x4_Transform(&point, &point);
            output->shape.parallelogram.edgeB.x = point.x;
            output->shape.parallelogram.edgeB.y = -point.z;
            Matrix4x4_Pop(1);
        } else {
            output->shape.parallelogram.origin.x = input->shape.parallelogram.origin.x;
            output->shape.parallelogram.origin.y = -input->shape.parallelogram.origin.y;
            output->shape.parallelogram.edgeA.x = input->shape.parallelogram.edgeA.x;
            output->shape.parallelogram.edgeA.y = -input->shape.parallelogram.edgeA.y;
            output->shape.parallelogram.edgeB.x = input->shape.parallelogram.edgeB.x;
            output->shape.parallelogram.edgeB.y = -input->shape.parallelogram.edgeB.y;
        }
        output->mode = CQ_Parallelogram;
        break;
    case CQ_Unknown9:
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            point.x = input->shape.extended9.position.x;
            point.y = 0.0f;
            point.z = input->shape.extended9.position.y;
            Matrix4x4_TransformPoint(&point, &point);
            output->shape.extended9.position.x = point.x;
            output->shape.extended9.position.y = -point.z;
            point.x = input->shape.extended9.direction.x;
            point.y = 0.0f;
            point.z = input->shape.extended9.direction.y;
            Matrix4x4_Transform(&point, &point);
            output->shape.extended9.direction.x = point.x;
            output->shape.extended9.direction.y = -point.z;
            Matrix4x4_Pop(1);
        } else {
            output->shape.extended9.position.x = input->shape.extended9.position.x;
            output->shape.extended9.position.y = -input->shape.extended9.position.y;
            output->shape.extended9.direction.x = input->shape.extended9.direction.x;
            output->shape.extended9.direction.y = -input->shape.extended9.direction.y;
        }
        output->shape.extended9.CRQ_U type = CQ_Unknown9;
        output->mode = CQ_Unknown9;
        output->shape.extended9.CRQ_U1 result = input->shape.extended9.CRQ_U1 result;
        break;
    case CQ_Unknown10:
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            point.x = input->shape.extended10.position.x;
            point.y = 0.0f;
            point.z = input->shape.extended10.position.y;
            Matrix4x4_TransformPoint(&point, &point);
            output->shape.extended10.position.x = point.x;
            output->shape.extended10.position.y = -point.z;
            point.x = input->shape.extended10.direction.x;
            point.y = 0.0f;
            point.z = input->shape.extended10.direction.y;
            Matrix4x4_Transform(&point, &point);
            output->shape.extended10.direction.x = point.x;
            output->shape.extended10.direction.y = -point.z;
            Matrix4x4_Pop(1);
        } else {
            output->shape.extended10.position.x = input->shape.extended10.position.x;
            output->shape.extended10.position.y = -input->shape.extended10.position.y;
            output->shape.extended10.direction.x = input->shape.extended10.direction.x;
            output->shape.extended10.direction.y = -input->shape.extended10.direction.y;
        }
        output->shape.extended10.width = input->shape.extended10.width;
        output->shape.extended10.CCSQ_U type = CQ_Unknown10;
        output->mode = CQ_Unknown10;
        output->shape.extended10.CCSQ_U1 result = input->shape.extended10.CCSQ_U1 result;
        break;
    case CQ_Quad:
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            for (index = 0; index <= 3; ++index) {
                point.x = input->shape.polygon.vertices[index].x;
                point.y = 0.0f;
                point.z = input->shape.polygon.vertices[index].y;
                Matrix4x4_TransformPoint(&point, &point);
                output->shape.polygon.vertices[index].x = point.x;
                output->shape.polygon.vertices[index].y = -point.z;
            }
            Matrix4x4_Pop(1);
        } else {
            for (index = 0; index < 4; ++index) {
                output->shape.polygon.vertices[index].x = input->shape.polygon.vertices[index].x;
                output->shape.polygon.vertices[index].y = -input->shape.polygon.vertices[index].y;
            }
        }
        output->shape.polygon.count = 4;
        output->mode = CQ_Polygon;
        break;
    }
}

void COLS_MakeStripParallelogram(const CollisionQueryLine *line, CollisionParallelogram *box) {
    const float dx = line->end.x - line->start.x;
    const float dy = line->end.y - line->start.y;
    const float length = SHEN_SQRT(SHEN_FMA(dx, dx, dy * dy));
    if (length > 0.0f) {
        const float scale = line->width / length;
        Vector2 direction = {0};
    direction.x = line->start.x - line->end.x;
    direction.y = line->start.y - line->end.y;
        {
Vector2 side = {0};
    side.x = scale * direction.y;
    side.y = -(scale * direction.x);
        box->origin.x = line->end.x - side.x;
        box->origin.y = line->end.y - side.y;
        box->edgeA.x = side.x * 2.0f;
        box->edgeA.y = side.y * 2.0f;
        box->edgeB.x = direction.x;
        box->edgeB.y = direction.y;
    
}
} else {
        box->origin.x = line->end.x;
        box->origin.y = line->end.y;
        box->edgeA.x = 0.0f;
        box->edgeA.y = 0.0f;
        box->edgeB.x = 0.0f;
        box->edgeB.y = 0.0f;
    }
}

void COLS_GetQueryBounds(const void *source, Vector2 *minimum, Vector2 *maximum) {
    const CollisionQuery *query = ((const CollisionQuery *)(source));
    uint32_t index;
    int32_t corner;
    Vector2 corners[3];
    CollisionParallelogram box;
    CollisionBounds bounds;
    const union CollisionQueryShape *shape = &query->shape;
    switch (query->mode) {
    case CQ_Point:
        *maximum = shape->point;
        *minimum = shape->point;
        COLS_OrderQueryBounds(minimum, maximum);
        break;
    case CQ_Line:
        *minimum = shape->line.end;
        *maximum = shape->line.start;
        COLS_OrderQueryBounds(minimum, maximum);
        break;
    case CQ_Polyline:
    case CQ_Polygon:
        *maximum = shape->polygon.vertices[0];
        *minimum = shape->polygon.vertices[0];
        for (index = 1; index < shape->polygon.count; ++index) {
            if (minimum->x > shape->polygon.vertices[index].x)
                minimum->x = shape->polygon.vertices[index].x;
            else if (shape->polygon.vertices[index].x > maximum->x)
                maximum->x = shape->polygon.vertices[index].x;
            if (minimum->y > shape->polygon.vertices[index].y)
                minimum->y = shape->polygon.vertices[index].y;
            else if (shape->polygon.vertices[index].y > maximum->y)
                maximum->y = shape->polygon.vertices[index].y;
        }
        break;
    case CQ_Circle:
        minimum->x = shape->circle.center.x - shape->circle.radius;
        minimum->y = shape->circle.center.y - shape->circle.radius;
        maximum->x = shape->circle.center.x + shape->circle.radius;
        maximum->y = shape->circle.center.y + shape->circle.radius;
        break;
    case CQ_Triangle:
        *maximum = shape->triangle[0];
        *minimum = shape->triangle[0];
        if (minimum->x > shape->triangle[1].x)
            minimum->x = shape->triangle[1].x;
        else if (shape->triangle[1].x > maximum->x)
            maximum->x = shape->triangle[1].x;
        if (minimum->y > shape->triangle[1].y)
            minimum->y = shape->triangle[1].y;
        else if (shape->triangle[1].y > maximum->y)
            maximum->y = shape->triangle[1].y;
        break;
    case CQ_Parallelogram:
        *maximum = shape->parallelogram.origin;
        *minimum = shape->parallelogram.origin;
        corners[0].x = shape->parallelogram.origin.x + shape->parallelogram.edgeA.x;
        corners[0].y = shape->parallelogram.origin.y + shape->parallelogram.edgeA.y;
        corners[1].x = shape->parallelogram.origin.x + shape->parallelogram.edgeB.x;
        corners[1].y = shape->parallelogram.origin.y + shape->parallelogram.edgeB.y;
        corners[2].x = corners[1].x + shape->parallelogram.edgeA.x;
        corners[2].y = corners[1].y + shape->parallelogram.edgeA.y;
        for (corner = 0; corner < 3; ++corner) {
            if (minimum->x > corners[corner].x)
                minimum->x = corners[corner].x;
            else if (corners[corner].x > maximum->x)
                maximum->x = corners[corner].x;
            if (minimum->y > corners[corner].y)
                minimum->y = corners[corner].y;
            else if (corners[corner].y > maximum->y)
                maximum->y = corners[corner].y;
        }
        break;
    case CQ_Capsule:
        if (shape->line.end.x < shape->line.start.x) {
            minimum->x = shape->line.end.x - shape->line.width;
            maximum->x = shape->line.start.x + shape->line.width;
        } else {
            minimum->x = shape->line.start.x - shape->line.width;
            maximum->x = shape->line.end.x + shape->line.width;
        }
        if (shape->line.end.y < shape->line.start.y) {
            minimum->y = shape->line.end.y - shape->line.width;
            maximum->y = shape->line.start.y + shape->line.width;
        } else {
            minimum->y = shape->line.start.y - shape->line.width;
            maximum->y = shape->line.end.y + shape->line.width;
        }
        break;
    case CQ_Strip:
        COLS_MakeStripParallelogram(&shape->line, &box);
        COLS_GetParallelogramBounds(&box, &bounds);
        *minimum = bounds.minimum;
        *maximum = bounds.maximum;
        break;
    case CQ_Unknown9:
        if (shape->extended9.direction.x < 0.0f) {
            minimum->x = SHEN_FMA(shape->extended9.direction.x, 1.0f, shape->extended9.position.x);
            maximum->x = shape->extended9.position.x;
        } else {
            minimum->x = shape->extended9.position.x;
            maximum->x = SHEN_FMA(shape->extended9.direction.x, 1.0f, shape->extended9.position.x);
        }
        if (shape->extended9.direction.y < 0.0f) {
            minimum->y = SHEN_FMA(shape->extended9.direction.y, 1.0f, shape->extended9.position.y);
            maximum->y = shape->extended9.position.y;
        } else {
            minimum->y = shape->extended9.position.y;
            maximum->y = SHEN_FMA(shape->extended9.direction.y, 1.0f, shape->extended9.position.y);
        }
        break;
    case CQ_Unknown10:
        if (shape->extended10.direction.x < 0.0f) {
            minimum->x = (shape->extended10.position.x - shape->extended10.width) + shape->extended10.direction.x * 1.0f;
            maximum->x = shape->extended10.position.x + shape->extended10.width;
        } else {
            minimum->x = shape->extended10.position.x - shape->extended10.width;
            maximum->x = (shape->extended10.position.x + shape->extended10.width) + shape->extended10.direction.x * 1.0f;
        }
        if (shape->extended10.direction.y < 0.0f) {
            minimum->y = (shape->extended10.position.y - shape->extended10.width) + shape->extended10.direction.y * 1.0f;
            maximum->y = shape->extended10.position.y + shape->extended10.width;
        } else {
            minimum->y = shape->extended10.position.y - shape->extended10.width;
            maximum->y = (shape->extended10.position.y + shape->extended10.width) + shape->extended10.direction.y * 1.0f;
        }
        break;
    }
}

static uint32_t COLS_GetGridCellFlags(Vector2i *cell, float x, float z, int32_t section);
#pragma inline(COLS_GetGridCellFlags)

static uint32_t COLS_GetGridCellFlags(Vector2i *cell, float x, float z, int32_t section) {
    const MapQueryGridHeader *grid = g_collisionGridBindings[section].header;
    const float margin = grid->borderMargin;
    uint32_t outside = 0;
    Vector2 relative;
    relative.x = x - grid->minX;
    if (relative.x < 0.0f) {
        cell->x = 0;
        if (!(relative.x + margin > 0.0f))
            outside = 8;
    } else if (relative.x > grid->spanX) {
        cell->x = grid->width - 1;
        if (!(grid->spanX > relative.x - margin))
            outside = 4;
    } else {
        cell->x = ((int32_t)(relative.x / grid->cellSizeX));
    }
    relative.y = SHEN_FMA(1.0f, grid->zOrigin, z);
    if (relative.y < 0.0f) {
        cell->y = 0;
        if (!(relative.y + margin > 0.0f))
            outside |= 2U;
    } else if (relative.y > grid->spanZ) {
        cell->y = grid->height - 1;
        if (!(grid->spanZ > relative.y - margin))
            outside |= 1U;
    } else {
        cell->y = ((int32_t)(relative.y / grid->cellSizeZ));
    }
    return outside;
}

int32_t COLS_GetQueryGridBounds(Vector2i *minimum, Vector2i *maximum, const void *query, int32_t section) {
    int32_t result = 0;
    uint32_t lowFlags;
    uint32_t highFlags;
    float border;
    Vector2 low;
    Vector2 high;
    COLS_GetQueryBounds(query, &low, &high);
    border = g_collisionGridBindings[section].header->borderMargin * 2.0f;
    if (border > high.x - low.x && border > high.y - low.y) {
        Vector2 centre;
        centre.x = (low.x + high.x) / 2.0f;
        centre.y = (low.y + high.y) / 2.0f;
        if (COLS_GetGridCellFlags(minimum, centre.x, -centre.y, section))
            result = -1;
        *maximum = *minimum;
    } else {
        lowFlags = COLS_GetGridCellFlags(minimum, low.x, -high.y, section);
        highFlags = COLS_GetGridCellFlags(maximum, high.x, -low.y, section);
        if (lowFlags | highFlags) {
            if ((highFlags & 12U) && (highFlags & 12U) == (lowFlags & 12U))
                result = -1;
            if ((highFlags & 3U) && (highFlags & 3U) == (lowFlags & 3U))
                result = -1;
        }
    }
    return result;
}

int32_t ExecuteMathFnWrapper(const CollisionLineQuery *query, const uint8_t *mask) {
    CollisionQuery normalized;
    Vector2i cell;
    Vector2i minimum;
    Vector2i maximum;
    const MapQueryGridBinding *binding;
    const SHEN_BYTE *collision;
    const int32_t *entry;
    const int32_t *shape;
    int32_t category;
    int32_t result;
    if (!g_activeMapQuerySet || !g_activeMapQuerySet->collisionSize)
        return 0;
    COLS_NormalizeQuery(&normalized, query);
    result = 0;
    g_selectedCollisionFunction = nullptr;
    collision = ((const SHEN_BYTE *)(g_activeMapQuerySet->collision));
    if (COLS_GetQueryGridBounds(&minimum, &maximum, &normalized, 0))
        return 0;
    binding = &g_collisionGridBindings[0];
    for (cell.y = minimum.y; cell.y <= maximum.y; ++cell.y) {
        for (cell.x = minimum.x; cell.x <= maximum.x; ++cell.x) {
            for (entry = ((const int32_t *)(((const SHEN_BYTE *)(binding->entries)) + binding->cellOffsets[binding->header->width * cell.y + cell.x])); *entry != -1;
                 ++entry) {
                shape = ((const int32_t *)(collision + *entry));
                category = *shape++;
                if (mask && !(mask[category >> 3] & (1 << (category & 7))))
                    continue;
                if (COLS_TestShapeIntersection(&normalized, shape)) {
                    g_selectedCollisionFunction = shape;
                    result = 1;
                    goto done;
                }
            }
        }
    }
done:
    return result;
}

void COLS_SetQueryVector(const Vector4 *vector) {
    g_collisionQueryVectorEnabled = 1;
    if (vector)
        memcpy(&g_collisionQueryVector, vector, sizeof(g_collisionQueryVector));
    else
        {
    struct Vector4 initialValue26 = {0};
    initialValue26.x = 0.0f;
    initialValue26.y = 0.0f;
    initialValue26.z = 0.0f;
    initialValue26.w = 0.0f;
    g_collisionQueryVector = initialValue26;
}
}

#if SHENMUE_IS_DEMO
void COLS_NoOp_18() {
}
#endif

#if SHENMUE_IS_DEMO
int32_t COLS_ReturnZero_4() {
    return 0;
}
#endif

#if SHENMUE_IS_DEMO
int32_t COLS_ReturnZero_5() {
    return 0;
}
#endif

#if SHENMUE_IS_DEMO
void COLS_NoOp_19() {
}
#endif

#if SHENMUE_IS_DEMO
void COLS_NoOp_20() {
}
#endif

#if SHENMUE_IS_DEMO
void COLS_NoOp_21() {
}
#endif

void COLS_ResetQueryState() {
    g_activeMapQuerySet = nullptr;
    g_selectedCollisionFunction = nullptr;
    g_collisionSelectionFlags = 0;
    COLS_SetQueryVector(nullptr);
}

void InitializeCharacterGroundDropLimit() {
    g_characterGroundDropLimit = kDefaultCharacterGroundDropLimit;
    g_characterCollisionHead = nullptr;
}

#if SHENMUE_IS_DEMO
uint32_t GetCollisionSelectionFlags() {
    return g_collisionSelectionFlags;
}
#endif

MapQuerySet *COLS_CreateMapQuerySet(MapInfoSubchunk *subchunk) {
    MapQuerySet *const query = ((MapQuerySet *)(HLib_AllocHeapMemBlock(sizeof(MapQuerySet), TASK_MRGN)));
    memset(query, 0, sizeof(*query));
    while ((subchunk->token) || subchunk->size) {
        if (subchunk->token == COLLISION_SOND) {
            query->sound = subchunk;
            query->soundSize = subchunk->size;
        } else if (subchunk->token == COLLISION_COLI) {
            query->collision = subchunk;
            query->collisionSize = subchunk->size;
        } else if (subchunk->token == COLLISION_PROP) {
            query->property = subchunk;
            query->propertySize = subchunk->size;
        } else if (subchunk->token == COLLISION_HGHT) {
            query->height = subchunk;
            query->heightSize = subchunk->size;
        } else if (subchunk->token == COLLISION_EVNT) {
            query->event = subchunk;
            query->eventSize = subchunk->size;
        } else if (subchunk->token == COLLISION_UNDU) {
            query->undo = subchunk;
            query->undoSize = subchunk->size;
        }
        subchunk = ((MapInfoSubchunk *)(((SHEN_BYTE *)(subchunk)) + subchunk->size + 8));
    }
    query->sectionOffsetTable = ((uint32_t *)(subchunk + 1));
    return query;
}

void COLS_FreeMapQuerySet(MapQuerySet *querySet) {
    HLib_FreeTaskDataDefault(((TaskData *)(querySet)));
}

void COLS_Process(void *chunk) {
    uint32_t *section;
    uint32_t *cursor;
    int32_t count;
    int32_t index;
    if (!chunk) {
        ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable = nullptr;
        return;
    }
    section = ((uint32_t *)(chunk)) + 2;
    cursor = section;
    count = 0;
    while (cursor[1]) {
        cursor = ((uint32_t *)(((SHEN_BYTE *)(cursor)) + cursor[1]));
        ++count;
    }
    {
MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    control->mapQueryRuntimeTable = HLib_AllocHeapMemBlock((count + 1) * sizeof(MapQueryRuntimeEntry), TASK_iCLT);
    for (index = 0; index < count; ++index) {
        MapQueryRuntimeEntry *entries = ((MapQueryRuntimeEntry *)(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable));
        entries[index].name = section[0];
        entries = ((MapQueryRuntimeEntry *)(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable));
        entries[index].querySet = COLS_CreateMapQuerySet(((MapInfoSubchunk *)(section + 2)));
        section = ((uint32_t *)(((SHEN_BYTE *)(section)) + section[1]));
    }
    ((MapQueryRuntimeEntry *)(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable))[count].name = 0;
    ((MapQueryRuntimeEntry *)(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable))[count].querySet = nullptr;
    { int32_t index = 0;
for (; index < 32; ++index) {
        uint32_t token;
        int32_t entry;
        char name[12];
        sprintf(name, "%04d", index);

        memcpy(&token, name, sizeof(token));
        for (entry = 0; entry < count; ++entry) {
            const MapQueryRuntimeEntry *const entries =
                ((const MapQueryRuntimeEntry *)(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable));
            if (entries[entry].name == token) {
                MapControlData *const owner = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                const MapQueryRuntimeEntry *const current =
                    ((const MapQueryRuntimeEntry *)(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable));
                owner->mapQuerySetsBySection[index] = current[entry].querySet;
                break;
            }
        }
    }
}

}
}

void COLS_ClearMapQuerySets() {
    int32_t index;
    int32_t section;
    MapQueryRuntimeEntry last;
    if (!((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable)
        return;
    last.querySet = nullptr;
    index = 0;
    while (((MapQueryRuntimeEntry *)(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable))[index].querySet ||
           ((MapQueryRuntimeEntry *)(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable))[index].name) {
        if (((MapQueryRuntimeEntry *)(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable))[index].querySet) {
            COLS_FreeMapQuerySet(((MapQueryRuntimeEntry *)(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable))[index].querySet);
            last.name = ((MapQueryRuntimeEntry *)(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable))[index].name;
        }
        ++index;
    }
    HLib_FreeTaskDataDefault(((TaskData *)(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable)));
    ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable = nullptr;
    for (section = 0; section < 32; ++section)
        ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQuerySetsBySection[section] = nullptr;
    COLS_ResetQueryState();
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/collision_dc.h"

#include <string.h>
#include <umachine.h>

#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT) || SHENMUE_IS_DEMO
int32_t COLS_IntersectCircleEntry(float separation, const Vector2 *direction, const Vector2 *offset, CollisionSweepResult *result) {
    float length;
    float dot;
    float discriminant;
    float fraction;
    float x;
    float y;
    if (!(separation > 0.0f)) {
        result->flags.result = 2;
        return 0;
    }
    length = direction->y * direction->y;
    length = __builtin_fmaf(direction->x, direction->x, length);
    if (length == 0.0f)
        return 0;
    dot = offset->y * direction->y;
    dot = __builtin_fmaf(offset->x, direction->x, dot);
    if (dot > 0.0f)
        return 0;
    discriminant = dot * dot - length * separation;
    if (discriminant < 0.0f)
        return 0;
    discriminant = __builtin_sqrtf(discriminant);
    fraction = -(discriminant + dot) / length;
    if (fraction < 0.0f || (result->flags.result != 0 && (result->flags.result != 1 || !(result->fraction > fraction))))
        return 0;
    result->flags.result = 1;
    result->fraction = fraction;
    if (!result->flags.hitRecordRequested)
        return 0;
    x = offset->x;
    y = offset->y;
#if SHENMUE_IS_S1
    x = __builtin_fmaf(fraction, direction->x, x);
#else
    {
    float fmaValue0 = x;
    float fmaValue1 = fraction;
    float fmaValue2 = direction->x;
    fmaValue0 = SHEN_FMA(fmaValue1, fmaValue2, fmaValue0);
    x = fmaValue0;
}
#endif
    y = __builtin_fmaf(fraction, direction->y, y);
    result->hitRecord = COLS_EncodeSweepContact(direction->x, direction->y, x, y);
    return 1;
}

void COLS_TestRayPoint(void *rawQuery, const void *rawPoint) {
    float cross;
    float fraction;
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    const Vector2 *point = ((const Vector2 *)(rawPoint));
    const float x = point->x - query->position.x;
    const float y = point->y - query->position.y;
    if (query->CRQ_U1 result.flags.result == 2)
        return;
    cross = -(query->direction.x * y);
    cross = __builtin_fmaf(query->direction.y, x, cross);
    if (cross != 0.0f)
        return;

    if (query->direction.x != 0.0f) {
        fraction = x / query->direction.x;
    } else {
        if (query->direction.y == 0.0f) {
            query->CRQ_U1 result.flags.result = 2;
            return;
        }
        fraction = y / query->direction.y;
    }
    if (fraction < 0.0f || (query->CRQ_U1 result.flags.result != 0 && (query->CRQ_U1 result.flags.result != 1 || !(query->CRQ_U1 result.fraction > fraction))))
        return;
    query->CRQ_U1 result.flags.result = 1;
    query->CRQ_U1 result.fraction = fraction;
    if (query->CRQ_U1 result.flags.hitRecordRequested)
        query->CRQ_U1 result.hitRecord = 0;
}
#endif

void COLS_TestAlternateRayPoint(void *rawQuery, const void *rawPoint) {
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    const Vector2 *point = ((const Vector2 *)(rawPoint));
    if (query->position.x != point->x || query->position.y != point->y) {
        query->CRQ_U1 result.flags.result = 2;
    } else {
        if (query->direction.x == 0.0f && query->direction.y == 0.0f)
            return;
        if (query->CRQ_U1 result.flags.result != 0 && (query->CRQ_U1 result.flags.result != 1 || !(query->CRQ_U1 result.fraction > 0.0f)))
            return;
        query->CRQ_U1 result.flags.result = 1;
        query->CRQ_U1 result.fraction = 0.0f;
        if (query->CRQ_U1 result.flags.hitRecordRequested)
            query->CRQ_U1 result.hitRecord = 0;
    }
}

#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT) || SHENMUE_IS_DEMO
void COLS_TestRayCircle(void *rawQuery, const void *rawCircle) {
    CollisionRayQuery *query = ((CollisionRayQuery *)(rawQuery));
    const CollisionCircle *circle = ((const CollisionCircle *)(rawCircle));
    Vector2 offset;
    float separation;
    float left[4];
    float right[4];
    offset.x = query->position.x - circle->center.x;
    offset.y = query->position.y - circle->center.y;
    left[0] = circle->radius;
    left[1] = offset.x;
    left[2] = offset.y;
    left[3] = 0.0f;
    right[0] = -circle->radius;
    right[1] = offset.x;
    right[2] = offset.y;
    right[3] = 0.0f;
    separation = fipr(left, right);
    COLS_IntersectCircleEntry(separation, &query->direction, &offset, &query->CRQ_U1 result);
}

void COLS_TestSweptCirclePoint(void *rawQuery, const void *rawPoint) {
    Vector2 offset;
    float separation;
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
    const Vector2 *point = ((const Vector2 *)(rawPoint));
    float left[4];
    float right[4];
    if (query->CCSQ_U1 result.flags.result == 2)
        return;
    offset.x = query->position.x - point->x;
    offset.y = query->position.y - point->y;

    left[0] = 0.0f;
    left[1] = query->width;
    left[2] = offset.x;
    left[3] = offset.y;
    right[0] = 0.0f;
    right[1] = -query->width;
    right[2] = offset.x;
    right[3] = offset.y;
    separation = fipr(left, right);
    COLS_IntersectCircleEntry(separation, &query->direction, &offset, &query->CCSQ_U1 result);
}

void COLS_TestSweptCircleCircle(void *rawQuery, const void *rawCircle) {
    float radius;
    CollisionCircleSweepQuery *query = ((CollisionCircleSweepQuery *)(rawQuery));
    const CollisionCircle *circle = ((const CollisionCircle *)(rawCircle));
    Vector2 offset;
    float squared;
    offset.x = query->position.x - circle->center.x;
    offset.y = query->position.y - circle->center.y;
    squared = offset.y * offset.y;
    squared = __builtin_fmaf(offset.x, offset.x, squared);
    radius = query->width + circle->radius;
    COLS_IntersectCircleEntry(squared - radius * radius, &query->direction, &offset, &query->CCSQ_U1 result);
}

void COLS_SweptQueryNullsub(void *rawQuery, const void *rawShape) {
    (void)rawQuery;
    (void)rawShape;
}

#endif
#endif
