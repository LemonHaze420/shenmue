#include "shenmue_dc.h"
#include "s1/navigation_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/hlib_dc.h"
#include "common/matrix_stack_dc.h"
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "common/math_dc.h"
#endif
#define NAV_MATRIX(name) Matrix4x4_##name
#define NAV_OUT(value) &(value)
#define NAV_IN(value) (value)

const NavQuad *g_currentNavTriangle = nullptr;
NavRegion *g_currentNavRegion = nullptr;

bool IsPointInsideTriXZ_YBand(const Vector3 *point, const NavTriangle *triangle) {
    const Vector2 *last;
    const Vector2 *head;
    float first;
    int32_t index;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    const float centerY = triangle->centerY;
    const float y = point->y;
    float px;
    float pz;
    if (centerY + -2.0f > y || y > centerY + 2.0f)
        return false;
    px = point->x;
    pz = point->z;
    g_currentNavTriangle = &triangle->quad;
    last = &(triangle->quad.vertices[3]);
    head = &(triangle->quad.vertices[0]);
    first = (head->x - last->x) * (px - last->y) - (head->y - last->y) * (pz - last->x);
    if (first > 0.0f) {
        for (index = 2; index >= 0; --index) {
            const Vector2 *start = &(triangle->quad.vertices[index]);
            const Vector2 *end = &(triangle->quad.vertices[index + 1]);
            const float side = (end->x - start->x) * (px - start->y) - (end->y - start->y) * (pz - start->x);
            if (0.0f > side)
                return false;
        }
    } else if (0.0f > first) {
        for (index = 2; index >= 0; --index) {
            const Vector2 *start = &(triangle->quad.vertices[index]);
            const Vector2 *end = &(triangle->quad.vertices[index + 1]);
            const float side = (end->x - start->x) * (px - start->y) - (end->y - start->y) * (pz - start->x);
            if (side > 0.0f)
                return false;
        }
    }
    return true;
#else
    if (triangle->centerY + -2.0f > point->y || point->y > triangle->centerY + 2.0f)
        return false;
    g_currentNavTriangle = &triangle->quad;
    last = &(triangle->quad.vertices[3]);
    head = &(triangle->quad.vertices[0]);
    first = (head->x - last->x) * (point->x - last->y) - (head->y - last->y) * (point->z - last->x);
    if (!(first > 0.0f || 0.0f > first))
        return true;
    for (index = 3; index > 0; --index) {
        const Vector2 *start = &(triangle->quad.vertices[index - 1]);
        const Vector2 *end = &(triangle->quad.vertices[index]);
        const float side = (end->x - start->x) * (point->x - start->y) - (end->y - start->y) * (point->z - start->x);
        if (first > 0.0f ? 0.0f > side : side > 0.0f)
            return false;
    }
    return true;
#endif
}

bool IsPointInsideNavCircle(const Vector3 *point, const NavCircle *circle) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    const float y = point->y;
    const float centerY = circle->center.y;
    if (centerY + -2.0f > y || y > centerY + 2.0f)
        return false;
    if (!(CalculatePlanarDistanceSquaredBetweenPoints(point, &circle->center) > circle->radius * circle->radius))
        return true;
    return false;
#else
    float x;
    float z;
    if (circle->center.y + -2.0f > point->y || point->y > circle->center.y + 2.0f)
        return false;
    x = point->x - circle->center.x;
    z = point->z - circle->center.z;
    return !(x * x + z * z > circle->radius * circle->radius);
#endif
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
bool IsPointInsideTransformedNavCircle(const Vector3 *origin, int32_t yaw, const NavCircle *circle, const Vector3 *point) {
    Vector3 local;
    njUnitMatrix(nullptr);
    NAV_MATRIX(RotateAroundY_Wrapper)(((uint16_t)(-((int16_t)(yaw)))));
    TranslateCurrent(-origin->x, -origin->y, -origin->z);

    NAV_MATRIX(TransformPoint)(NAV_IN(point), NAV_OUT(local));
    return IsPointInsideNavCircle(&local, circle);
}
#endif

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/navigation_region_flow_dc.inc"
#endif

bool navIsPointInsideRegion(const NavRegion *region, const Vector3 *point) {
    Vector3 local;
    int32_t index;
    int32_t count;
    bool inside;
    if (region->origin.x != 0.0f || region->origin.y != 0.0f || region->origin.z != 0.0f || region->yaw) {
        UnitCurrentMatrix();
        NAV_MATRIX(RotateAroundY_Wrapper)(((int16_t)(-region->yaw)));
        Matrix4x4_preTranslate(-region->origin.x, -region->origin.y, -region->origin.z);
        NAV_MATRIX(TransformPoint)(NAV_IN(point), NAV_OUT(local));
    } else {
        local = *point;
    }
    inside = false;
    count = region->includePolygons.count;
    for (index = 0; index < count; ++index) {
        if (IsPointInsideTriXZ_YBand(&local, ((const NavTriangle *)(region->includePolygons.data)) + index)) {
            inside = true;
            break;
        }
    }
    if (!inside) {
        count = region->includeCircles.count;
        for (index = 0; index < count; ++index) {
            if (IsPointInsideNavCircle(&local, ((const NavCircle *)(region->includeCircles.data)) + index)) {
                inside = true;
                break;
            }
        }
    }
    if (!inside)
        return false;
    inside = false;
    count = region->excludePolygons.count;
    for (index = 0; index < count; ++index) {
        if (IsPointInsideTriXZ_YBand(&local, ((const NavTriangle *)(region->excludePolygons.data)) + index)) {
            inside = true;
            break;
        }
    }
    if (!inside) {
        count = region->excludeCircles.count;
        for (index = 0; index < count; ++index) {
            if (IsPointInsideNavCircle(&local, ((const NavCircle *)(region->excludeCircles.data)) + index)) {
                inside = true;
                break;
            }
        }
    }
    return !inside;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
bool IsPointInsideTransformedNavTriangle(const Vector3 *origin, int32_t yaw, const NavTriangle *triangle, const Vector3 *point) {
    Vector3 local;
    UnitCurrentMatrix();
    NAV_MATRIX(RotateAroundY_Wrapper)((int16_t)(-(uint32_t)yaw));
    NAV_MATRIX(preTranslate)(-origin->x, -origin->y, -origin->z);

    NAV_MATRIX(TransformPoint)(NAV_IN(point), NAV_OUT(local));
    if (IsPointInsideTriXZ_YBand(&local, triangle))
        return true;
    return false;
}

bool IsPointInsideTransformedNavCircle(const Vector3 *origin, int32_t yaw, const NavCircle *circle, const Vector3 *point) {
    Vector3 local;
    UnitCurrentMatrix();
    NAV_MATRIX(RotateAroundY_Wrapper)((int16_t)(-(uint32_t)yaw));
    NAV_MATRIX(preTranslate)(-origin->x, -origin->y, -origin->z);

    NAV_MATRIX(TransformPoint)(NAV_IN(point), NAV_OUT(local));
    if (IsPointInsideNavCircle(&local, circle))
        return true;
    return false;
}

bool navIsWithinHeightBand(float y, float center) {
    if (center + -2.0f > y || y > center + 2.0f)
        return false;
    return true;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/hlib_dc.h"
#include "platform/dc/sdk_dc.h"
#include "common/matrix_stack_dc.h"
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "common/math_dc.h"
#endif

NavSteeringProbe g_navigationSteeringProbes[3] = {0};
NavAnchorPoint g_navigationSteeringAnchors[3] = {0};

NavCubicPath g_navigationCubicPath = SHEN_ZERO;

void navBuildCubicAxisCoefficients(NavCubicAxis *axis, const float *knots) {
    float first;
    float middle;
    float last;
    float third;
    float sixth;
    float firstDiagonal;
    float firstRight;
    float upper;
    float lower;
    float lastDiagonal;
    float lastRight;
    float normalizedUpper;
    float normalizedRight;
    float diagonal;
    float right;
    axis->secondDerivative[0] = 0.0f;
    axis->secondDerivative[3] = 0.0f;
    first = knots[1] - knots[0];
    middle = knots[2] - knots[1];
    last = knots[3] - knots[2];
    third = 0.3333333f;
    sixth = 0.16666666f;
    firstDiagonal = (middle + first) * third;
    firstRight = axis->value[0] / first - (1.0f / middle + 1.0f / first) * axis->value[1];
    firstRight += axis->value[2] / middle;
    firstRight -= (first * axis->secondDerivative[0]) * sixth;
    upper = middle * sixth;
    lower = middle * sixth;
    lastDiagonal = (last + middle) * third;
    lastRight = axis->value[1] / middle - (1.0f / last + 1.0f / middle) * axis->value[2];
    lastRight += axis->value[3] / last;
    lastRight -= (last * axis->secondDerivative[3]) * sixth;
    normalizedUpper = upper / firstDiagonal;
    normalizedRight = firstRight / firstDiagonal;
    diagonal = lastDiagonal - normalizedUpper * lower;
    right = lastRight - normalizedRight * lower;
    axis->secondDerivative[2] = right / diagonal;
    axis->secondDerivative[1] = normalizedRight - normalizedUpper * axis->secondDerivative[2];
}

void navBuildCubicCoefficients(NavCubicAxis *axes, const float *knots, int32_t count) {
    int32_t index;
    for (index = 0; index < count; ++index)
        navBuildCubicAxisCoefficients(&axes[index], knots);
}

void navParameterizeCubicPath(NavCubicPath *path, float *length) {
    int32_t index;
    path->distance[0] = 0.0f;
    *length = 0.0f;
    for (index = 1; index < 4; ++index) {
        const float x = path->axis[0].value[index] - path->axis[0].value[index - 1];
        const float y = path->axis[1].value[index] - path->axis[1].value[index - 1];
        const float z = path->axis[2].value[index] - path->axis[2].value[index - 1];
        float distance = y * y;
        distance = SHEN_FMA(x, x, distance);
        distance = SHEN_FMA(z, z, distance);
        distance = SHEN_SQRT(distance);
        *length += distance;
        path->distance[index] = *length;
    }
    navBuildCubicCoefficients(path->axis, path->distance, 3);
}

void navInitializeCubicPath(const Vector3 *points) {
    int32_t index;
    float length;
    for (index = 0; index < 4; ++index) {
        g_navigationCubicPath.axis[0].value[index] = points[index].x;
        g_navigationCubicPath.axis[1].value[index] = points[index].y;
        g_navigationCubicPath.axis[2].value[index] = points[index].z;
    }

    navParameterizeCubicPath(&g_navigationCubicPath, &length);
}

int32_t navEvaluateCubicPath(Vector3 *output, float distance, float offset) {
    float left;
    float right;
    float denominator;
    float sixth;
    int32_t axisIndex;
    const float time = (g_navigationCubicPath.distance[1] + distance) + offset;
    const int32_t index = time > g_navigationCubicPath.distance[2] ? 2 : 1;
    const float span = g_navigationCubicPath.distance[index + 1] - g_navigationCubicPath.distance[index];
    float * values;

    if (span == 0.0f)
        return 1;
    left = time - g_navigationCubicPath.distance[index + 1];
    right = time - g_navigationCubicPath.distance[index];
    denominator = span * 6.0f;
    sixth = 0.16666666f;
    values = &output->x;
    for (axisIndex = 0; axisIndex < 3; ++axisIndex) {
        float nextLinear;
        float firstLinear;
        const NavCubicAxis *axis = &(g_navigationCubicPath.axis[axisIndex]);
        const float first = axis->secondDerivative[index];
        const float next = axis->secondDerivative[index + 1];
        float result = -(((first * left) * left) * left);
        const float rightSquare = (next * right) * right;
        result = __builtin_fmaf(right, rightSquare, result);
        result /= denominator;
        nextLinear = axis->value[index + 1] / span - (next * span) * sixth;
        result = __builtin_fmaf(right, nextLinear, result);
        firstLinear = axis->value[index] / span - (first * span) * sixth;
        values[axisIndex] = result - firstLinear * left;
    }
    return 0;
}

#if SHENMUE_IS_DEMO
void NAV_NoOp_16() {
}
#endif

void navInitializeSteeringProbes() {
    int32_t index;
    for (index = 0; index < 3; ++index)
        g_navigationSteeringProbes[index].anchor = &g_navigationSteeringAnchors[index];
}

#endif
