#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <string.h>
MapQuerySet *COLS_CreateMapQuerySet(MapInfoSubchunk *subchunk);
void COLS_FreeMapQuerySet(MapQuerySet *query);
void COLS_ResetQueryState();
#include "s1/task/wexe_dc.h"
#include <stdio.h>

#pragma inline(COLS_GetQueryGridCell)

void COLS_GetQueryBounds(const void *source, Vector2 *minimum, Vector2 *maximum) {
    const CollisionQuery *query = ((const CollisionQuery *)(source));
    Vector2 corners[3];
    CollisionParallelogram strip;
    CollisionBounds bounds;
    const SHEN_BYTE *shape = ((const SHEN_BYTE *)(&query->shape));
    switch (query->mode) {
    case CQ_Point: {
        const Vector2 *point = ((const Vector2 *)(shape));
        *maximum = *point;
        *minimum = *point;
        COLS_OrderQueryBounds(minimum, maximum);
        break;
    }
    case CQ_Line: {
        const CollisionQueryLine *line = ((const CollisionQueryLine *)(shape));
        *minimum = line->end;
        *maximum = line->start;
        COLS_OrderQueryBounds(minimum, maximum);
        break;
    }
    case CQ_Polyline:
    case CQ_Polygon: {
        const CollisionPolygon *polygon = ((const CollisionPolygon *)(shape));
        uint32_t index;
        *maximum = polygon->vertices[0];
        *minimum = polygon->vertices[0];
        for (index = 1; index < polygon->count; ++index) {
            if (minimum->x > polygon->vertices[index].x)
                minimum->x = polygon->vertices[index].x;
            else if (polygon->vertices[index].x > maximum->x)
                maximum->x = polygon->vertices[index].x;
            if (minimum->y > polygon->vertices[index].y)
                minimum->y = polygon->vertices[index].y;
            else if (polygon->vertices[index].y > maximum->y)
                maximum->y = polygon->vertices[index].y;
        }
        break;
    }
    case CQ_Circle: {
        const CollisionCircle *circle = ((const CollisionCircle *)(shape));
        minimum->x = circle->center.x - circle->radius;
        minimum->y = circle->center.y - circle->radius;
        maximum->x = circle->center.x + circle->radius;
        maximum->y = circle->center.y + circle->radius;
        break;
    }
    case CQ_Triangle: {
        const Vector2 *triangle = ((const Vector2 *)(shape));
        *maximum = triangle[0];
        *minimum = triangle[0];
        if (minimum->x > triangle[1].x)
            minimum->x = triangle[1].x;
        else if (triangle[1].x > maximum->x)
            maximum->x = triangle[1].x;
        if (minimum->y > triangle[1].y)
            minimum->y = triangle[1].y;
        else if (triangle[1].y > maximum->y)
            maximum->y = triangle[1].y;
        break;
    }
    case CQ_Parallelogram: {
        const CollisionParallelogram *box = ((const CollisionParallelogram *)(shape));
        int32_t index;
        *maximum = box->origin;
        *minimum = box->origin;
        corners[0].x = box->origin.x + box->edgeA.x;
        corners[0].y = box->origin.y + box->edgeA.y;
        corners[1].x = box->origin.x + box->edgeB.x;
        corners[1].y = box->origin.y + box->edgeB.y;
        corners[2].x = corners[1].x + box->edgeA.x;
        corners[2].y = corners[1].y + box->edgeA.y;
        for (index = 0; index < 3; ++index) {
            if (minimum->x > corners[index].x)
                minimum->x = corners[index].x;
            else if (corners[index].x > maximum->x)
                maximum->x = corners[index].x;
            if (minimum->y > corners[index].y)
                minimum->y = corners[index].y;
            else if (corners[index].y > maximum->y)
                maximum->y = corners[index].y;
        }
        break;
    }
    case CQ_Capsule: {
        const CollisionQueryLine *line = ((const CollisionQueryLine *)(shape));
        if (line->start.x > line->end.x) {
            minimum->x = line->end.x - line->width;
            maximum->x = line->start.x + line->width;
        } else {
            minimum->x = line->start.x - line->width;
            maximum->x = line->end.x + line->width;
        }
        if (line->start.y > line->end.y) {
            minimum->y = line->end.y - line->width;
            maximum->y = line->start.y + line->width;
        } else {
            minimum->y = line->start.y - line->width;
            maximum->y = line->end.y + line->width;
        }
        break;
    }
    case CQ_Strip: {
        const CollisionQueryLine *line = ((const CollisionQueryLine *)(shape));
        COLS_BuildStripParallelogram(line, &strip);
        COLS_GetParallelogramBounds(&strip, &bounds);
        *minimum = bounds.minimum;
        *maximum = bounds.maximum;
        break;
    }
    case CQ_Unknown9: {
        const CollisionRayQuery *ray = ((const CollisionRayQuery *)(shape));
        if (0.0f > ray->direction.x) {
            minimum->x = SHEN_FMA(ray->direction.x, 1.0f, ray->position.x);
            maximum->x = ray->position.x;
        } else {
            minimum->x = ray->position.x;
            maximum->x = SHEN_FMA(ray->direction.x, 1.0f, ray->position.x);
        }
        if (0.0f > ray->direction.y) {
            minimum->y = SHEN_FMA(ray->direction.y, 1.0f, ray->position.y);
            maximum->y = ray->position.y;
        } else {
            minimum->y = ray->position.y;
            maximum->y = SHEN_FMA(ray->direction.y, 1.0f, ray->position.y);
        }
        break;
    }
    case CQ_Unknown10: {
        const CollisionCircleSweepQuery *sweep = ((const CollisionCircleSweepQuery *)(shape));
        if (0.0f > sweep->direction.x) {
            minimum->x = SHEN_FMA(sweep->direction.x, 1.0f, sweep->position.x - sweep->width);
            maximum->x = sweep->position.x + sweep->width;
        } else {
            minimum->x = sweep->position.x - sweep->width;
            maximum->x = SHEN_FMA(sweep->direction.x, 1.0f, sweep->position.x + sweep->width);
        }
        if (0.0f > sweep->direction.y) {
            minimum->y = SHEN_FMA(sweep->direction.y, 1.0f, sweep->position.y - sweep->width);
            maximum->y = sweep->position.y + sweep->width;
        } else {
            minimum->y = sweep->position.y - sweep->width;
            maximum->y = SHEN_FMA(sweep->direction.y, 1.0f, sweep->position.y + sweep->width);
        }
        break;
    }
    default:
        break;
    }
}

#endif
