#ifndef SHENMUE_S1_COLLISION_GEOMETRY_DC_H
#define SHENMUE_S1_COLLISION_GEOMETRY_DC_H

#include "shenmue_dc.h"

typedef struct {
    Vector2 origin;
    Vector2 edge[2];
} CollisionParallelogramEdges;

typedef struct {
    Vector3 origin;
    Vector3 direction;
} CollisionSegment3;

typedef struct {
    Vector3 center;
    float radius;
} CollisionSphere3;

typedef struct {
    Vector3 origin;
    Vector3 direction;
    int32_t state;
    float fraction;
    float radius;
} CollisionSweep3;

typedef struct {
    Vector2 end;
    Vector2 start;
} CollisionRayEdge;

typedef struct {
    Vector2 points[3];
} CollisionRayTriangle;

#endif
