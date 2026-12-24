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
#define STORE_DISTANCE(J, V, R)                                                                                                                                \
    {                                                                                                                                                          \
        const Vec *value = &(V);                                                                                                                               \
        radius = R;                                                                                                                                            \
        dist[J] = njInnerProduct(value, value) - radius * radius;                                                                                              \
    }

#define SOLVE_FACE(V, R, J)                                                                                                                                    \
    if (det < 1e-7f && det > -1e-7f) {                                                                                                                         \
        v = -1;                                                                                                                                                \
        u = -1;                                                                                                                                                \
    } else {                                                                                                                                                   \
        u = (projection * dot0 - dot1 * ab2) / det;                                                                                                            \
        v = (dot1 * dot0 - projection * ac2) / det;                                                                                                            \
    }                                                                                                                                                          \
    CLAMP_UNIT(u);                                                                                                                                             \
    CLAMP_UNIT(v);                                                                                                                                             \
    if (u + v > 1) {                                                                                                                                           \
        v = 0.5f;                                                                                                                                              \
        u = 0.5f;                                                                                                                                              \
    }                                                                                                                                                          \
    PROJECT(V, ab, ac);                                                                                                                                        \
    STORE_DISTANCE(J, V, R)

#define PROJECT_TO_EDGE(V, E, L, J)                                                                                                                            \
    dot0 = njInnerProduct(&(V), &axis);                                                                                                                        \
    dot1 = njInnerProduct(&(E), &axis);                                                                                                                        \
    dot2 = njInnerProduct(&(V), &(E));                                                                                                                         \
    det = dot1 * dot1 - (L) * axis2;                                                                                                                           \
    if (det < 1e-7f && det > -1e-7f) {                                                                                                                         \
        v = -1;                                                                                                                                                \
        u = -1;                                                                                                                                                \
    } else {                                                                                                                                                   \
        u = (dot2 * dot1 - dot0 * (L)) / det;                                                                                                                  \
        v = (dot2 * axis2 - dot0 * dot1) / det;                                                                                                                \
    }                                                                                                                                                          \
    CLAMP_UNIT(u);                                                                                                                                             \
    CLAMP_UNIT(v);                                                                                                                                             \
    TO_EDGE(V, E);                                                                                                                                             \
    STORE_DISTANCE(J, V, start->radius + (end->radius - start->radius) * u)

// @verified - d
void CollideTriangleCapsules(float minimum[5], const Vec *tri[3], int unused, const Sphere capsules[10]) {
    Vec origin;
    float dist[5];
    Vec ab, ac, axis, offset, first, last, edge;
    const Sphere *start, *end;
    int i, j;
    float ab2, ac2, dot0, dot1, dot2, projection, det, u, v, radius;
    for (i = 0; i < 5; ++i) {
        if (minimum[i] < 0)
            continue;

        start = &capsules[i * 2];
        end = &capsules[i * 2] + 1;

        SUBTRACT(ab, tri[1], tri[0]);
        SUBTRACT(ac, tri[2], tri[0]);
        ac2 = njInnerProduct(&ac, &ac);
        ab2 = njInnerProduct(&ab, &ab);
        dot0 = njInnerProduct(&ab, &ac);

        SUBTRACT(axis, &start->center, tri[0]);
        dot1 = njInnerProduct(&axis, &ac);
        projection = njInnerProduct(&axis, &ab);
        det = dot0 * dot0 - ac2 * ab2;
        SOLVE_FACE(axis, start->radius, 0);
        SUBTRACT(offset, &end->center, tri[0]);
        dot1 = njInnerProduct(&offset, &ac);
        projection = njInnerProduct(&offset, &ab);
        SOLVE_FACE(offset, end->radius, 1);

        {
            float axis2;
            SUBTRACT(axis, &end->center, &start->center);
            axis2 = njInnerProduct(&axis, &axis);
            SUBTRACT(offset, tri[0], &start->center);
            PROJECT_TO_EDGE(offset, ab, ab2, 2);
            SUBTRACT(first, tri[0], &start->center);
            PROJECT_TO_EDGE(first, ac, ac2, 3);

            SUBTRACT(edge, tri[1], tri[2]);
            SUBTRACT(last, tri[2], &start->center);
            ab2 = njInnerProduct(&last, &axis);
            dot1 = njInnerProduct(&edge, &axis);
            dot0 = njInnerProduct(&last, &edge);
            dot2 = njInnerProduct(&edge, &edge);
            det = dot1 * dot1 - axis2 * dot2;
            if (det < 1e-7f && det > -1e-7f) {
                v = -1;
                u = -1;
            } else {
                u = (dot0 * dot1 - ab2 * dot2) / det;
                v = (axis2 * dot0 - ab2 * dot1) / det;
            }
            CLAMP_UNIT(u);
            CLAMP_UNIT(v);
            TO_EDGE(last, edge);
            STORE_DISTANCE(4, last, start->radius + (end->radius - start->radius) * u);
        }

        for (j = 0; j < 5; ++j)
            if (minimum[i] > dist[j])
                minimum[i] = dist[j];
    }
}

#endif
