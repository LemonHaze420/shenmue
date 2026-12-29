#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/debug_print_dc.h"
#include "platform/dc/matrix_dc.h"
#include <string.h>
#if SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/task/scen/arguments_dc.h"
#endif

int32_t CheckIsPointIntersectWith(const Vector3 *point, const CollisionPointQueryOutputs *outputs, uint32_t token) {
    const SHEN_BYTE *records;
    const SHEN_BYTE *cellEntries;
    CollisionQuery query;
    int32_t cell;
    MapQueryGridBinding *binding;
    const uint32_t *entry;
    int32_t result;
    result = 0;
    if (!g_activeMapQuerySet || !g_activeMapQuerySet->propertySize)
        return 0;

    query.mode = CQ_Point;
    query.shape.point.x = point->x;
    query.shape.point.y = -point->z;
    cell = COLS_GetPointGridCell(query.shape.point.x, -query.shape.point.y, 5);
    if (cell < 0)
        return 0;
    binding = &(g_collisionGridBindings[5]);
    cellEntries = ((const SHEN_BYTE *)(binding->entries)) + binding->cellOffsets[cell];
    records = ((const SHEN_BYTE *)(g_activeMapQuerySet->property));
#if !SHENMUE_IS_S1
    if (((uintptr_t)(cellEntries)) & 3U)
        return 0;
#endif
    for (entry = ((const uint32_t *)(cellEntries)); *entry != 0xffffffffU; ++entry) {
        const uint32_t *record = ((const uint32_t *)(records +
#if SHENMUE_IS_S1
            *entry
#else
            (*entry & ~3U)
#endif
            ));
        if (*record == token) {
            const int32_t *const shape = ((const int32_t *)(record + 5));
            if (COLS_TestShapeIntersection(&query, shape)) {
                result = 1;
                g_selectedCollisionFunction = shape;
                if (outputs) {
                    record++;
                    *((uint32_t *)(outputs->value4)) = *record++;
                    *((uint32_t *)(outputs->value8)) = *record++;
                    *((uint32_t *)(outputs->valueC)) = *record++;
                    *((uint32_t *)(outputs->value10)) = *record;
                }
                break;
            }
        }
    }
    return result;
}

#if SHENMUE_IS_DEMO

float COLS_GetFlatHeightDelta(const Vector3 *position) {
    const SHEN_BYTE *records;
    float highest;
    CollisionQuery query;
    int32_t cell;
    MapQueryGridBinding *grid;
    uint32_t *entry;
    g_selectedCollisionFunction = nullptr;
    highest = kCollisionHeightMissing;
    if (!g_activeMapQuerySet || !g_activeMapQuerySet->heightSize)
        return -position->y;

    query.mode = CQ_Point;
    query.shape.point.x = position->x;
    query.shape.point.y = -position->z;
    records = ((const SHEN_BYTE *)(g_activeMapQuerySet->height));
    cell = COLS_GetPointGridCell(query.shape.point.x, -query.shape.point.y, 1);
    if (cell < 0)
        return -position->y;
    grid = &(g_collisionGridBindings[1]);
    entry = ((const uint32_t *)(((const SHEN_BYTE *)(grid->entries)) + grid->cellOffsets[cell]));
    if (!(((uintptr_t)(entry)) & 3U))
    {
        for (; *entry != 0xffffffffU; ++entry) {
            float height;
            const float *const record = ((const float *)(records +
                (*entry & ~3U)
                ));
            const void *const shape = record + 1;
            height = *record;
            if (COLS_TestShapeIntersection(&query, shape) && height > highest) {
                highest = height;
                g_selectedCollisionFunction = ((const int32_t *)(shape));
            }
        }
    }
    if (!(highest > kCollisionHeightMissing))
        highest = 0.0f;
    return highest - position->y;
}

#endif

float COLS_GetSlopedHeightDelta(const Vector3 *position, float heightOffset) {
    const SHEN_BYTE *records;
    CollisionQuery query;
    float pointX;
    float pointY;
    float upper;
    float highest;
    int32_t cell;
    MapQueryGridBinding *grid;
    const uint32_t *entry;
#if SHENMUE_IS_S1
    g_selectedCollisionFunction = nullptr;
#endif
    if (!g_activeMapQuerySet || !g_activeMapQuerySet->undoSize)
        return -position->y;

    query.mode = CQ_Point;
    query.shape.point.x = position->x;
    query.shape.point.y = -position->z;
    upper = (position->y + heightOffset) + 0.8f;
    pointX = query.shape.point.x;
    pointY = query.shape.point.y;
    highest = kCollisionHeightMissing;
    cell = COLS_GetPointGridCell(pointX, -pointY, 3);
    if (cell < 0)
        return -position->y;
    records = ((const SHEN_BYTE *)(g_activeMapQuerySet->undo));
    grid = &(g_collisionGridBindings[3]);
    entry = ((const uint32_t *)(((const SHEN_BYTE *)(grid->entries)) + grid->cellOffsets[cell]));
#if !SHENMUE_IS_S1
    if (!(((uintptr_t)(entry)) & 3U))
#endif
    {
        for (; *entry != 0xffffffffU; ++entry) {
            int32_t count;
            float h0;
            float h1;
            float h2;
            float h3;
            float ax;
            float ay;
            float bx;
            float by;
            float cx;
            float cy;
            float height;
            const float *record = ((const float *)(records +
#if SHENMUE_IS_S1
                *entry
#else
                (*entry & ~3U)
#endif
                ));
            const CollisionQuery *const shape = ((const CollisionQuery *)(record + 4));
            if (!COLS_TestShapeIntersection(&query, shape))
                continue;

            switch (shape->mode) {
            case CQ_Triangle:
                h0 = *record++;
                h1 = *record++;
                h2 = *record++;
                h3 = *record++;
                record++;
                ax = *record++;
                ay = *record++;
                bx = *record++;
                by = *record++;
                cx = *record++;
                cy = *record;
                count = 3;
                break;
            case CQ_Polygon:
                h0 = *record++;
                h1 = *record++;
                h2 = *record++;
                h3 = *record++;
                record++;
                count = *((const int32_t *)(record++));
                ax = *record++;
                ay = *record++;
                bx = *record++;
                by = *record++;
                cx = *record++;
                cy = *record;
                if (count > 4)
                    continue;
                break;
            case CQ_Parallelogram:
                count = 4;
                h0 = *record++;
                h1 = *record++;
                h2 = *record++;
                h3 = *record++;
                record++;
                ax = *record++;
                ay = *record++;
                bx = *record++ + ax;
                by = *record++ + ay;
                cx = *record++ + ax;
                cy = *record + ay;
                break;
            default:
                continue;
            }

#if SHENMUE_IS_S1
            if (h3 > kCollisionHeightPlaneUpperBoundary) {
#else
            if (h3 == kCollisionHeightLinearPlane) {
#endif
                height = h1 * pointY;
                height = SHEN_DC_FMAF(h0, pointX, height);
                height += h2;
#if SHENMUE_IS_S1
            } else if (h3 < kCollisionHeightPlaneLowerBoundary) {
#else
            } else if (h3 == kCollisionHeightConstantPlane) {
#endif
                height = h0;
            } else {
                float negativePlane;
                const float firstY = h1 - h0;
                const float secondZ = cy - by;
                const float secondX = cx - bx;
                const float firstZ = by - ay;
                const float secondY = h2 - h1;
                const float normalX = firstY * secondZ - firstZ * secondY;
                const float firstX = bx - ax;
                const float normalY = firstZ * secondX - firstX * secondZ;
                const float normalZ = firstX * secondY - secondX * firstY;
                float plane = h0 * normalY;
                plane = SHEN_DC_FMAF(normalX, ax, plane);
                plane = SHEN_DC_FMAF(normalZ, ay, plane);
                negativePlane = -(plane * 1.0f);
                if (0.01f > normalY && normalY > -0.01f) {
                    if (h0 > h1)
                        height = h0;
                    else
                        height = h1;
                    if (h2 > height)
                        height = h2;
                    if (count == 4 && h3 > height)
                        height = h3;
                    if (height > 100.0f) {
                        set_debug_text_position(20, 9);
                        DrawText_Debug("2; OVER 100.0 Py = %f\n", ((double)(height)));
                    }
                } else {
                    float planeAtPoint = pointY * normalZ;
                    planeAtPoint = SHEN_DC_FMAF(normalX, pointX, planeAtPoint);
                    planeAtPoint += negativePlane;
                    height = -(planeAtPoint * 1.0f) / normalY;
                    if (height > 100.0f) {
                        set_debug_text_position(20, 9);
                        DrawText_Debug("1; OVER 100.0 Py = %f\n", ((double)(height)));
                    }
                }
            }
            if (!(height > upper) && height > highest) {
                highest = height;
                g_selectedCollisionFunction = ((const int32_t *)(shape));
            }
        }
    }
#if SHENMUE_IS_S1
    if (!(highest > kCollisionHeightMissing))
#else
    if (highest == kCollisionHeightMissing)
#endif
        highest = 0.0f;
    return highest - position->y;
}

int32_t COLS_FindHighestFlatHeight(const Vector3 *point, float radius, register float *outY) {
    const SHEN_BYTE *records;
    float highest;
    CollisionQuery query;
    int32_t cell;
    MapQueryGridBinding *grid;
    const uint32_t *entry;
    const int32_t *selected;
    int32_t result;
    result = 0;
    selected = nullptr;
#if SHENMUE_IS_S1
    *outY = 0.0f;
#endif
    g_selectedCollisionFunction = nullptr;
    highest = kCollisionHeightMissing;
    if (!g_activeMapQuerySet || !g_activeMapQuerySet->heightSize)
        return 0;

    if (radius > 0.0f) {
        query.mode = CQ_Circle;
        query.shape.circle.center.x = point->x;
        query.shape.circle.center.y = -point->z;
        query.shape.circle.radius = radius;
    } else {
        query.mode = CQ_Point;
        query.shape.point.x = point->x;
        query.shape.point.y = -point->z;
    }
    if (radius > 0.0f)
        cell = COLS_GetPointGridCell(query.shape.circle.center.x, -query.shape.circle.center.y, 1);
    else
        cell = COLS_GetPointGridCell(query.shape.point.x, -query.shape.point.y, 1);
    if (cell < 0)
        return 0;
    grid = &(g_collisionGridBindings[1]);
    entry = ((const uint32_t *)(((const SHEN_BYTE *)(grid->entries)) + grid->cellOffsets[cell]));
    records = ((const SHEN_BYTE *)(g_activeMapQuerySet->height));
#if !SHENMUE_IS_S1
    if (!(((uintptr_t)(entry)) & 3U))
#endif
    {
        for (; *entry != 0xffffffffU; ++entry) {
            float height;
            const float *record = ((const float *)(records +
#if SHENMUE_IS_S1
                *entry
#else
                (*entry & ~3U)
#endif
                ));
            height = *record++;
            if (COLS_TestShapeIntersection(&query, record) && height > highest) {
                result = 1;
                selected = ((const int32_t *)(record));
                highest = height;
            }
        }
    }
    if (!(highest > kCollisionHeightMissing))
        return 0;
    if (result == 1) {
        g_selectedCollisionFunction = selected;
        *outY = highest;
    }
    return result;
}

int32_t COLS_FindHighestSlopedHeight(register const Vector3 *point, float radius, float *outY) {
    const SHEN_BYTE *records;
    CollisionQuery query;
    float pointX;
    float pointY;
    const int32_t *selected;
    float upper;
    float highest;
    int32_t result;
    int32_t cell;
    MapQueryGridBinding *grid;
    const uint32_t *entry;
    result = 0;
    if (!g_activeMapQuerySet || !g_activeMapQuerySet->undoSize)
        return 0;

    if (radius > 0.0f) {
        query.mode = CQ_Circle;
        query.shape.circle.center.x = point->x;
        query.shape.circle.center.y = -point->z;
        query.shape.circle.radius = radius;
        pointX = query.shape.circle.center.x;
        pointY = query.shape.circle.center.y;
    } else {
        query.mode = CQ_Point;
        query.shape.point.x = point->x;
        query.shape.point.y = -point->z;
        pointX = query.shape.point.x;
        pointY = query.shape.point.y;
    }
    g_selectedCollisionFunction = nullptr;
    selected = nullptr;
    highest = kCollisionHeightMissing;
    upper = point->y + 0.8f;
    if (radius > 0.0f)
        cell = COLS_GetPointGridCell(query.shape.circle.center.x, -query.shape.circle.center.y, 3);
    else
        cell = COLS_GetPointGridCell(query.shape.point.x, -query.shape.point.y, 3);
    if (cell < 0)
        return 0;
    records = ((const SHEN_BYTE *)(g_activeMapQuerySet->undo));
    grid = &(g_collisionGridBindings[3]);
    entry = ((const uint32_t *)(((const SHEN_BYTE *)(grid->entries)) + grid->cellOffsets[cell]));
#if !SHENMUE_IS_S1
    if (!(((uintptr_t)(entry)) & 3U))
#endif
    {
        for (; *entry != 0xffffffffU; ++entry) {
            int32_t count;
            float h0;
            float h1;
            float h2;
            float h3;
            float ax;
            float ay;
            float bx;
            float by;
            float cx;
            float cy;
            float height;
            const float *record = ((const float *)(records +
#if SHENMUE_IS_S1
                *entry
#else
                (*entry & ~3U)
#endif
                ));
            const CollisionQuery *const shape = ((const CollisionQuery *)(record + 4));
            if (!COLS_TestShapeIntersection(&query, shape))
                continue;

            switch (shape->mode) {
            case CQ_Triangle:
                h0 = *record++;
                h1 = *record++;
                h2 = *record++;
                h3 = *record++;
                record++;
                ax = *record++;
                ay = *record++;
                bx = *record++;
                by = *record++;
                cx = *record++;
                cy = *record;
                count = 3;
                break;
            case CQ_Polygon:
                h0 = *record++;
                h1 = *record++;
                h2 = *record++;
                h3 = *record++;
                record++;
                count = *((const int32_t *)(record++));
                ax = *record++;
                ay = *record++;
                bx = *record++;
                by = *record++;
                cx = *record++;
                cy = *record;
                if (count > 4)
                    continue;
                break;
            case CQ_Parallelogram:
                count = 4;
                h0 = *record++;
                h1 = *record++;
                h2 = *record++;
                h3 = *record++;
                record++;
                ax = *record++;
                ay = *record++;
                bx = *record++ + ax;
                by = *record++ + ay;
                cx = *record++ + ax;
                cy = *record + ay;
                break;
            default:
                continue;
            }

#if SHENMUE_IS_S1
            if (h3 > kCollisionHeightPlaneUpperBoundary) {
#else
            if (h3 == kCollisionHeightLinearPlane) {
#endif
                height = h1 * pointY;
                height = SHEN_DC_FMAF(h0, pointX, height);
                height += h2;
#if SHENMUE_IS_S1
            } else if (h3 < kCollisionHeightPlaneLowerBoundary) {
#else
            } else if (h3 == kCollisionHeightConstantPlane) {
#endif
                height = h0;
            } else {
                float negativePlane;
                const float firstY = h1 - h0;
                const float secondZ = cy - by;
                const float secondX = cx - bx;
                const float firstZ = by - ay;
                const float secondY = h2 - h1;
                const float normalX = firstY * secondZ - firstZ * secondY;
                const float firstX = bx - ax;
                const float normalY = firstZ * secondX - firstX * secondZ;
                const float normalZ = firstX * secondY - secondX * firstY;
                float plane = h0 * normalY;
                plane = SHEN_DC_FMAF(normalX, ax, plane);
                plane = SHEN_DC_FMAF(normalZ, ay, plane);
                negativePlane = -(plane * 1.0f);
                if (0.01f > normalY && normalY > -0.01f) {
                    if (h0 > h1)
                        height = h0;
                    else
                        height = h1;
                    if (h2 > height)
                        height = h2;
                    if (count == 4 && h3 > height)
                        height = h3;
                    if (height > 100.0f) {
                        set_debug_text_position(20, 9);
                        DrawText_Debug("2; OVER 100.0 Py = %f\n", ((double)(height)));
                    }
                } else {
                    float planeAtPoint = pointY * normalZ;
                    planeAtPoint = SHEN_DC_FMAF(normalX, pointX, planeAtPoint);
                    planeAtPoint += negativePlane;
                    height = -(planeAtPoint * 1.0f) / normalY;
                    if (height > 100.0f) {
                        set_debug_text_position(20, 9);
                        DrawText_Debug("1; OVER 100.0 Py = %f\n", ((double)(height)));
                    }
                }
            }
            if (!(height > upper) && height > highest) {
                highest = height;
                selected = ((const int32_t *)(shape));
                result = 1;
            }
        }
    }
#if SHENMUE_IS_S1
    if (!(highest > kCollisionHeightMissing))
#else
    if (highest == kCollisionHeightMissing)
#endif
        return 0;
    if (result == 1) {
        *outY = highest;
        g_selectedCollisionFunction = selected;
    }
    return result;
}


#if SHENMUE_IS_S1

float mapUpdateIntersectionStateAtLocalPoint(const Vector3 *localPoint) {
    const int32_t *flatShape;
    float flat;
    float sloped;
    Vector3 origin;
    origin.x = localPoint->x;
    origin.y = 0.0f;
    origin.z = localPoint->z;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&origin, &origin);
        Matrix4x4_Pop(1);
    }

    if (COLS_FindHighestFlatHeight(&origin, 0.0f, &flat) == 1)
        flatShape = g_selectedCollisionFunction;
    else
        flatShape = nullptr;
    sloped = COLS_GetSlopedHeightDelta(&origin, localPoint->y);
    if (g_selectedCollisionFunction && (!(sloped < flat) || !flatShape)) {
        g_collisionSelectionFlags = 1;
        return sloped;
    }
    g_selectedCollisionFunction = flatShape;
    return flat;
}
#endif

float MapProbe_UpdateIntersectionStateAtPoint(const Vector3 *worldPoint) {
    float flat;
    const int32_t *flatShape;
    float sloped;
    Vector3 origin;
    origin.x = worldPoint->x;
    origin.y = 0.0f;
    origin.z = worldPoint->z;
#if !SHENMUE_IS_S1
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&origin, &origin);
        Matrix4x4_Pop(1);
    }
#endif
#if SHENMUE_IS_S1

    if (COLS_FindHighestFlatHeight(&origin, 0.0f, &flat) == 1)
        flatShape = g_selectedCollisionFunction;
    else
        flatShape = nullptr;
#else
    g_selectedCollisionFunction = nullptr;
    flat = COLS_GetFlatHeightDelta(&origin);
    flatShape = g_selectedCollisionFunction;
    g_collisionSelectionFlags = 0;
    g_selectedCollisionFunction = nullptr;
#endif
    sloped = COLS_GetSlopedHeightDelta(&origin, worldPoint->y);
    if (g_selectedCollisionFunction && (!(flat > sloped) || !flatShape)) {
        g_collisionSelectionFlags = 1;
        return sloped;
    }
    g_selectedCollisionFunction = flatShape;
    return flat;
}

#if SHENMUE_IS_S1

int32_t COLS_FindHighestLocalHeight(const Vector3 *localPoint, float heightRadius, float undoRadius, float *outY) {
    float flat;
    float sloped;
    const int32_t *selected;
    int32_t result = 0;
    Vector3 point;
    point.x = localPoint->x;
    point.y = localPoint->y;
    point.z = localPoint->z;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&point, &point);
        Matrix4x4_Pop(1);
    }
    (*outY) = 0.0f;
    flat = 0.0f, sloped = 0.0f;
    selected = nullptr;
    if (COLS_FindHighestFlatHeight(&point, heightRadius, &flat) == 1) {
        result = 1;
        selected = g_selectedCollisionFunction;
        (*outY) = flat;
    }
    if (COLS_FindHighestSlopedHeight(&point, undoRadius, &sloped) == 1) {
        result = 2;
        if (selected && !(sloped > flat)) {
            g_selectedCollisionFunction = selected;
            (*outY) = flat;
            return 1;
        }
        selected = g_selectedCollisionFunction;
        (*outY) = sloped;
    }
    g_selectedCollisionFunction = selected;
    return result;
}

#endif

int32_t FindHighestPointBelow100ForIKMotion(const Vector3 *point, float heightRadius, float undoRadius, float *outY) {
    const int32_t *heightShape;
    float highestHeight;
    int32_t index;
    const int32_t *undoShape;
    float highestUndo;
    Vector3 probes[5];
    probes[0].x = point->x;
    probes[0].y = point->y;
    probes[0].z = point->z;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&probes[0], &probes[0]);
        Matrix4x4_Pop(1);
    }
    probes[1].x = point->x + heightRadius;
    probes[1].y = point->y;
    probes[1].z = point->z + heightRadius;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&probes[1], &probes[1]);
        Matrix4x4_Pop(1);
    }
    probes[2].x = point->x + heightRadius;
    probes[2].y = point->y;
    probes[2].z = point->z - heightRadius;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&probes[2], &probes[2]);
        Matrix4x4_Pop(1);
    }
    probes[3].x = point->x - heightRadius;
    probes[3].y = point->y;
    probes[3].z = point->z + heightRadius;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&probes[3], &probes[3]);
        Matrix4x4_Pop(1);
    }
    probes[4].x = point->x - heightRadius;
    probes[4].y = point->y;
    probes[4].z = point->z - heightRadius;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&probes[4], &probes[4]);
        Matrix4x4_Pop(1);
    }
    heightShape = nullptr;

    g_selectedCollisionFunction = nullptr;
    for (index = 0; index < 5; ++index) {
        float height;
        if (!g_selectedCollisionFunction) {
            if (COLS_FindHighestFlatHeight(&probes[index], 0.0f, &height) == 1) {
                heightShape = g_selectedCollisionFunction;
                highestHeight = height;
            }
        } else if (COLS_FindHighestFlatHeight(&probes[index], 0.0f, &height) == 1) {
            if (height > highestHeight) {
                heightShape = g_selectedCollisionFunction;
                highestHeight = height;
            }
        }
    }
    probes[0].x = point->x;
    probes[0].y = point->y;
    probes[0].z = point->z;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&probes[0], &probes[0]);
        Matrix4x4_Pop(1);
    }
    probes[1].x = point->x + undoRadius;
    probes[1].y = point->y;
    probes[1].z = point->z + undoRadius;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&probes[1], &probes[1]);
        Matrix4x4_Pop(1);
    }
    probes[2].x = point->x + undoRadius;
    probes[2].y = point->y;
    probes[2].z = point->z - undoRadius;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&probes[2], &probes[2]);
        Matrix4x4_Pop(1);
    }
    probes[3].x = point->x - undoRadius;
    probes[3].y = point->y;
    probes[3].z = point->z + undoRadius;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&probes[3], &probes[3]);
        Matrix4x4_Pop(1);
    }
    probes[4].x = point->x - undoRadius;
    probes[4].y = point->y;
    probes[4].z = point->z - undoRadius;
    if (g_collisionTransformEnabled) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(&g_collisionTransform);
        Matrix4x4_TransformPoint(&probes[4], &probes[4]);
        Matrix4x4_Pop(1);
    }
    undoShape = nullptr;
    
    g_selectedCollisionFunction = nullptr;
    for (index = 0; index < 5; ++index) {
        float height;
        if (!g_selectedCollisionFunction) {
            if (COLS_FindHighestSlopedHeight(&probes[index], 0.0f, &height) == 1) {
                undoShape = g_selectedCollisionFunction;
                highestUndo = height;
            }
        } else if (COLS_FindHighestSlopedHeight(&probes[index], 0.0f, &height) == 1) {
            if (height > highestUndo) {
                undoShape = g_selectedCollisionFunction;
                highestUndo = height;
            }
        }
    }
    if (heightShape) {
        g_selectedCollisionFunction = heightShape;
        (*outY) = highestHeight;
        if (!undoShape || highestHeight > highestUndo)
            return 1;
        g_selectedCollisionFunction = undoShape;
        (*outY) = highestUndo;
        return 2;
    }
    if (undoShape) {
        g_selectedCollisionFunction = undoShape;
        (*outY) = highestUndo;
        return 2;
    }
    g_selectedCollisionFunction = nullptr;
    (*outY) = 0.0f;
    return 0;
}

#endif
