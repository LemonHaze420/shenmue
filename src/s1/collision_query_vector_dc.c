#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/wexe_dc.h"
#include <stdio.h>
#include <string.h>

void COLS_SetQueryVector(const Vector4 *vector) {
    if (vector) {
        g_collisionQueryVectorEnabled = 1;
        memcpy(&g_collisionQueryVector, vector, sizeof(g_collisionQueryVector));
    } else {
        g_collisionQueryVectorEnabled = 1;
        g_collisionQueryVector.x = 0.0f;
        g_collisionQueryVector.y = 0.0f;
        g_collisionQueryVector.z = 0.0f;
        g_collisionQueryVector.w = 0.0f;
    }
}

#if defined(SHENMUE_S1_SHC)
int32_t COLS_SelectParallelogramEdge(Vector2 edge[2], const CollisionCircle *circle, const CollisionParallelogram *shape) {
    Vector2 vertices[4];
    float side[4];
    Vector2 delta;
    Vector2 point;
    float winding;
    int32_t i, j;

    winding = shape->edgeA.x * shape->edgeB.y - shape->edgeA.y * shape->edgeB.x;
    vertices[0] = shape->origin;
    if (winding < 0.0f) {
        vertices[1].x = shape->origin.x + shape->edgeA.x;
        vertices[1].y = shape->origin.y + shape->edgeA.y;
        vertices[2].x = vertices[1].x + shape->edgeB.x;
        vertices[2].y = vertices[1].y + shape->edgeB.y;
        vertices[3].x = shape->origin.x + shape->edgeB.x;
        vertices[3].y = shape->origin.y + shape->edgeB.y;
    } else {
        vertices[1].x = shape->origin.x + shape->edgeB.x;
        vertices[1].y = shape->origin.y + shape->edgeB.y;
        vertices[2].x = vertices[1].x + shape->edgeA.x;
        vertices[2].y = vertices[1].y + shape->edgeA.y;
        vertices[3].x = shape->origin.x + shape->edgeA.x;
        vertices[3].y = shape->origin.y + shape->edgeA.y;
    }
    for (i = 0; i < 4; ++i) {
        delta.x = vertices[(i + 1) & 3].x - vertices[i].x;
        delta.y = vertices[(i + 1) & 3].y - vertices[i].y;
        point.x = circle->center.x - vertices[i].x;
        point.y = circle->center.y - vertices[i].y;
        side[i] = delta.x * point.y - delta.y * point.x;
    }
    for (i = 0; i < 4; ++i)
        if (side[i] > 0.0f)
            break;
    if (i == 4) {
        for (i = 1, j = 0; i < 4; ++i)
            if (side[i] > side[j])
                j = i;
        edge[0] = vertices[j];
        edge[1] = vertices[(j + 1) & 3];
    } else {
        for (j = i + 1; j < 4; ++j)
            if (side[j] > 0.0f)
                break;
        if (j == 4) {
            edge[0] = vertices[i];
            edge[1] = vertices[(i + 1) & 3];
        } else {
            if (side[j] > side[i])
                i = j;
            edge[0] = vertices[i];
            edge[1] = vertices[(i + 1) & 3];
        }
    }
    return 1;
}

#define SelectPolygonEdge(index) \
    do { \
        if (winding < 0.0f) { \
            edge[0] = polygon->vertices[index]; \
            edge[1] = polygon->vertices[(index) + 1 < polygon->count ? (index) + 1 : 0]; \
        } else { \
            edge[0] = polygon->vertices[(index) + 1 < polygon->count ? (index) + 1 : 0]; \
            edge[1] = polygon->vertices[index]; \
        } \
    } while (0)

int32_t COLS_SelectPolygonEdge(Vector2 edge[2], const CollisionCircle *circle, const CollisionPolygon *polygon) {
    float side[256];
    Vector2 axis;
    Vector2 probe;
    Vector2 delta;
    Vector2 point;
    float winding;
    int32_t i, j;

    switch (polygon->count) {
    case 0:
        edge[0].x = 0.0f;
        edge[0].y = 0.0f;
        edge[1].x = 0.0f;
        edge[1].y = 0.0f;
        return 0;
    case 1:
        edge[0] = polygon->vertices[0];
        edge[1] = polygon->vertices[0];
        return 0;
    case 2:
        edge[0] = polygon->vertices[0];
        edge[1] = polygon->vertices[1];
        return 0;
    }

    axis.x = polygon->vertices[1].x - polygon->vertices[0].x;
    axis.y = polygon->vertices[1].y - polygon->vertices[0].y;
    for (i = 2; i < polygon->count; ++i) {
        probe.x = polygon->vertices[i].x - polygon->vertices[0].x;
        probe.y = polygon->vertices[i].y - polygon->vertices[0].y;
        winding = axis.x * probe.y - axis.y * probe.x;
        if ((winding < 0.0f ? -winding : winding) >= 1.0e-6f)
            break;
    }
    if (i == polygon->count) {
        edge[0] = polygon->vertices[0];
        edge[1] = polygon->vertices[1];
        return 0;
    }
    for (i = 0; i < polygon->count; ++i) {
        delta.x = polygon->vertices[i + 1 < polygon->count ? i + 1 : 0].x - polygon->vertices[i].x;
        delta.y = polygon->vertices[i + 1 < polygon->count ? i + 1 : 0].y - polygon->vertices[i].y;
        point.x = circle->center.x - polygon->vertices[i].x;
        point.y = circle->center.y - polygon->vertices[i].y;
        side[i] = (delta.x * point.y - delta.y * point.x) * winding;
    }
    for (i = 0; i < polygon->count; ++i)
        if (side[i] <= 0.0f)
            break;
    if (i == polygon->count) {
        for (j = 1, i = 0; j < polygon->count; ++j)
            if (side[i] > side[j])
                i = j;
        SelectPolygonEdge(i);
    } else {
        for (j = i + 1; j < polygon->count; ++j)
            if (side[j] <= 0.0f)
                break;
        if (j == polygon->count) {
            SelectPolygonEdge(i);
        } else {
            if (side[i] > side[j])
                i = j;
            SelectPolygonEdge(i);
        }
    }
    return 1;
}
#undef SelectPolygonEdge

int32_t COLS_SelectShapeEdge(Vector2 edge[2], const CollisionCircle *circle, const CollisionQuery *shape) {
    switch (shape->mode) {
    case CQ_Parallelogram:
        return COLS_SelectParallelogramEdge(edge, circle, &shape->shape.parallelogram);
    case CQ_Polygon:
        return COLS_SelectPolygonEdge(edge, circle, &shape->shape.polygon);
    }
    return 0;
}
#endif

#endif
