#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

typedef struct {
    float x, y, z;
} Vec;
typedef struct {
    Vec center;
    float radius;
} Sphere;

extern float njInnerProduct(const Vec *, const Vec *);

#define SUBTRACT(D, A, B)                                                                                                                                      \
    (D).x = (A)->x - (B)->x;                                                                                                                                   \
    (D).y = (A)->y - (B)->y;                                                                                                                                   \
    (D).z = (A)->z - (B)->z
#define CLAMP_UNIT(A)                                                                                                                                          \
    if (A < 0)                                                                                                                                                 \
        A = 0;                                                                                                                                                 \
    if (A > 1)                                                                                                                                                 \
    A = 1
#define PROJECT(V, E1, E2)                                                                                                                                     \
    (V).x -= v * (E1).x + u * (E2).x;                                                                                                                          \
    (V).y -= v * (E1).y + u * (E2).y;                                                                                                                          \
    (V).z -= v * (E1).z + u * (E2).z
#define TO_EDGE(V, E)                                                                                                                                          \
    (V).x += v * (E).x - u * axis.x;                                                                                                                           \
    (V).y += v * (E).y - u * axis.y;                                                                                                                           \
    (V).z += v * (E).z - u * axis.z
#define DISTANCE_SQUARED(V, R) njInnerProduct(&(V), &(V)) - (R) * (R)

#define PROJECT_TO_FACE(V, R, J)                                                                                                                               \
    x = njInnerProduct(&(V), &ac);                                                                                                                             \
    projection = njInnerProduct(&(V), &ab);                                                                                                                    \
    det = cross * cross - ac2 * ab2;                                                                                                                           \
    if (det < 1e-7f && det > -1e-7f) {                                                                                                                         \
        v = -1;                                                                                                                                                \
        u = -1;                                                                                                                                                \
    } else {                                                                                                                                                   \
        u = (projection * cross - x * ab2) / det;                                                                                                              \
        v = (x * cross - projection * ac2) / det;                                                                                                              \
    }                                                                                                                                                          \
    CLAMP_UNIT(u);                                                                                                                                             \
    CLAMP_UNIT(v);                                                                                                                                             \
    if (u + v > 1) {                                                                                                                                           \
        v = 0.5f;                                                                                                                                              \
        u = 0.5f;                                                                                                                                              \
    }                                                                                                                                                          \
    PROJECT(V, ab, ac);                                                                                                                                        \
    projection = R;                                                                                                                                            \
    dist[J] = DISTANCE_SQUARED(V, projection)

#define PROJECT_TO_EDGE(V, E, L, J)                                                                                                                            \
    x = njInnerProduct(&(V), &axis);                                                                                                                           \
    cross = njInnerProduct(&(E), &axis);                                                                                                                       \
    y = njInnerProduct(&(V), &(E));                                                                                                                            \
    det = cross * cross - axis2 * (L);                                                                                                                         \
    if (det < 1e-7f && det > -1e-7f) {                                                                                                                         \
        u = -1;                                                                                                                                                \
        v = -1;                                                                                                                                                \
    } else {                                                                                                                                                   \
        u = (y * cross - x * (L)) / det;                                                                                                                       \
        v = (y * axis2 - x * cross) / det;                                                                                                                     \
    }                                                                                                                                                          \
    CLAMP_UNIT(u);                                                                                                                                             \
    CLAMP_UNIT(v);                                                                                                                                             \
    TO_EDGE(V, E);                                                                                                                                             \
    radius = start->radius + (end->radius - start->radius) * u;                                                                                                \
    dist[J] = DISTANCE_SQUARED(V, radius)

void CollideTriangleCapsules(float minimum[5], const Vec *tri[3], int unused, const Sphere capsules[10]) {
    Vec origin;
    float dist[5];
    Vec ab, ac, axis, offset, first, last, edge;
    const Sphere *start, *end;
    int i, j;
    float ab2, ac2, cross, det, x, y, u, v, radius, axis2, projection;
    for (i = 0; i < 5; ++i) {
        if (minimum[i] < 0)
            continue;

        start = &capsules[i * 2];
        end = &capsules[i * 2] + 1;

        SUBTRACT(ab, tri[1], tri[0]);
        SUBTRACT(ac, tri[2], tri[0]);
        ac2 = njInnerProduct(&ac, &ac);
        ab2 = njInnerProduct(&ab, &ab);
        cross = njInnerProduct(&ab, &ac);

        SUBTRACT(axis, &start->center, tri[0]);
        PROJECT_TO_FACE(axis, start->radius, 0);
        SUBTRACT(offset, &end->center, tri[0]);
        PROJECT_TO_FACE(offset, end->radius, 1);

        SUBTRACT(axis, &end->center, &start->center);
        axis2 = njInnerProduct(&axis, &axis);
        origin = *tri[0];
        SUBTRACT(offset, &origin, &start->center);
        PROJECT_TO_EDGE(offset, ab, ab2, 2);
        SUBTRACT(first, tri[0], &start->center);
        PROJECT_TO_EDGE(first, ac, ac2, 3);

        SUBTRACT(edge, tri[1], tri[2]);
        SUBTRACT(last, tri[2], &start->center);
        ab2 = njInnerProduct(&last, &axis);
        cross = njInnerProduct(&edge, &axis);
        x = njInnerProduct(&last, &edge);
        y = njInnerProduct(&edge, &edge);
        det = cross * cross - axis2 * y;
        if (det < 1e-7f && det > -1e-7f) {
            u = -1;
            v = -1;
        } else {
            u = (x * cross - ab2 * y) / det;
            v = (axis2 * x - ab2 * cross) / det;
        }
        CLAMP_UNIT(u);
        CLAMP_UNIT(v);
        TO_EDGE(last, edge);
        radius = start->radius + (end->radius - start->radius) * u;
        dist[4] = DISTANCE_SQUARED(last, radius);

        for (j = 0; j < 5; ++j)
            if (minimum[i] > dist[j])
                minimum[i] = dist[j];
    }
}

#endif
