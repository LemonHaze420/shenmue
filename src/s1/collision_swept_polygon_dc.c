#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/scene_memory_dc.h"
#include <mathf.h>
#include <string.h>
#include "common/float_bits_dc.h"

#if !SHENMUE_IS_S1
struct CollisionPolygon {
    uint32_t count;
    Vector2 vertices[4];
};
#endif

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

#endif
