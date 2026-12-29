#include "shenmue_dc.h"
#include "s1/spline_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <mathf.h>

NaturalCubicSpline3DCache g_spline3d = SHEN_ZERO;

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
void SolveCubicSegmentCoeffs(SplineAxis4Cache *axis, const float *arcLength) {
    float h0;
    float h1;
    float h2;
    float diagonal0;
    float rhs0;
    float upper;
    float lower;
    float diagonal1;
    float rhs1;
    float normalizedUpper;
    float normalizedRhs;
    float finalDiagonal;
    float finalRhs;
    constexpr float third = 0.3333333f;
    constexpr float sixth = 0.16666666f;
#if !SHENMUE_IS_DEMO
    constexpr float epsilon = 1.1920929e-07f;
#endif
#if SHENMUE_IS_DEMO
    axis->secondDeriv[3] = 0.0f;
    axis->secondDeriv[0] = 0.0f;
#else
    axis->secondDeriv[0] = 0.0f;
    axis->secondDeriv[3] = 0.0f;
#endif
    h0 = arcLength[1] - arcLength[0];
    h1 = arcLength[2] - arcLength[1];
    h2 = arcLength[3] - arcLength[2];
    diagonal0 = (h1 + h0) * third;
    rhs0 = axis->control[0] / h0 - (1.0f / h1 + 1.0f / h0) * axis->control[1];
    rhs0 += axis->control[2] / h1;
    rhs0 -= (h0 * axis->secondDeriv[0]) * sixth;
#if !SHENMUE_IS_DEMO
    if (SHEN_FABS(axis->control[3]) < epsilon)
        axis->control[3] = 0.0f;
    if (SHEN_FABS(axis->control[2]) < epsilon)
        axis->control[2] = 0.0f;
#endif
    upper = h1 * sixth;
    lower = h1 * sixth;
    diagonal1 = (h2 + h1) * third;
    rhs1 = axis->control[1] / h1 - (1.0f / h2 + 1.0f / h1) * axis->control[2];
    rhs1 += axis->control[3] / h2;
    rhs1 -= (h2 * axis->secondDeriv[3]) * sixth;
    normalizedUpper = upper / diagonal0;
    normalizedRhs = rhs0 / diagonal0;
    finalDiagonal = diagonal1 - lower * normalizedUpper;
    finalRhs = rhs1 - normalizedRhs * lower;
    axis->secondDeriv[2] = finalRhs / finalDiagonal;
    axis->secondDeriv[1] = normalizedRhs - axis->secondDeriv[2] * normalizedUpper;
}

void BuildNaturalCubicSpline3DCache(NaturalCubicSpline3DCache *cache, float *length) {
    float total;
    int32_t index;
#if !SHENMUE_IS_DEMO
    constexpr float epsilon = 1.1920929e-07f;
#endif
    total = 0.0f;
    cache->cumulativeArcLen[0] = 0.0f;
#if SHENMUE_IS_DEMO
    *length = 0.0f;
#endif
    for (index = 1; index < 4; ++index) {
        float squared;
        float x = cache->x.control[index] - cache->x.control[index - 1];
        float y = cache->y.control[index] - cache->y.control[index - 1];
        float z = cache->z.control[index] - cache->z.control[index - 1];
#if !SHENMUE_IS_DEMO
        if (SHEN_FABS(x) < epsilon)
            x = 0.0f;
        if (SHEN_FABS(y) < epsilon)
            y = 0.0f;
        if (SHEN_FABS(z) < epsilon)
            z = 0.0f;
#endif
        squared = SHEN_FMA(z, z, SHEN_FMA(x, x, y * y));
#if SHENMUE_IS_DEMO
        total += __builtin_sqrtf(squared);
#else
        total += SHEN_SQRT(squared);
#endif
#if SHENMUE_IS_DEMO
        *length = total;
#endif
        cache->cumulativeArcLen[index] = total;
    }
#if SHENMUE_IS_DEMO
    {
SplineAxis4Cache *axes[3] = {0};
    axes[0] = &cache->x;
    axes[1] = &cache->y;
    axes[2] = &cache->z;
    {
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(axes) / sizeof(axes[0]); ++arrayIndex0) {
        SplineAxis4Cache * axis = axes[arrayIndex0];

        SplineAxis4Cache work;
        { int32_t index = 0;
for (; index < 4; ++index)
            work.control[index] = axis->control[index];
}
        SolveCubicSegmentCoeffs(&work, cache->cumulativeArcLen);
        { int32_t index = 0;
for (; index < 4; ++index)
            axis->secondDeriv[index] = work.secondDeriv[index];
}

    }
}
#else
    SolveCubicSegmentCoeffs(&cache->x, cache->cumulativeArcLen);
    SolveCubicSegmentCoeffs(&cache->y, cache->cumulativeArcLen);
    SolveCubicSegmentCoeffs(&cache->z, cache->cumulativeArcLen);
    *length = total;
#endif

#if SHENMUE_IS_DEMO
}
#endif
}
#endif

void UpdateAnimationCurvePoints(const Vector3 *points) {
    int32_t index;
    float length;
    SplineAxis4Cache *x = &g_spline3d.x;
    SplineAxis4Cache *y = &g_spline3d.y;
    SplineAxis4Cache *z = &g_spline3d.z;
    NaturalCubicSpline3DCache *cache = &g_spline3d;
    for (index = 0; index < 4; ++index) {
        x->control[index] = points[index].x;
        y->control[index] = points[index].y;
        z->control[index] = points[index].z;
    }

    BuildNaturalCubicSpline3DCache(cache, &length);
}

#if SHENMUE_IS_DEMO
static float EvaluateCubicAxis(const volatile SplineAxis4Cache *axis, int32_t index, float span, float before, float after, float divisor) {
#else
static float EvaluateCubicAxis(const SplineAxis4Cache *axis, int32_t index, float span, float before, float after, float divisor) {
#endif
    const float sixth = 0.16666666f;
    const float first = axis->secondDeriv[index];
    const float second = axis->secondDeriv[index + 1];
    const float cubic = SHEN_FMA(before, (second * before) * before, -(((first * after) * after) * after)) / divisor;
    const float upper = axis->control[index + 1] / span - (second * span) * sixth;
    const float lower = axis->control[index] / span - (first * span) * sixth;
    return SHEN_FMA(before, upper, cubic) - lower * after;
}

int32_t CalculateCubicPolynomial(Vector3 *position, float distance, float extra) {
    float along;
    int32_t index;
    float span;
    float before;
    float after;
    float divisor;
    along = (g_spline3d.cumulativeArcLen[1] + distance) + extra;
    index = along > g_spline3d.cumulativeArcLen[2] ? 2 : 1;
    span = g_spline3d.cumulativeArcLen[index + 1] - g_spline3d.cumulativeArcLen[index];
#if SHENMUE_IS_DEMO
    if (span == 0.0f)
        return 1;
#endif
    before = along - g_spline3d.cumulativeArcLen[index];
    after = along - g_spline3d.cumulativeArcLen[index + 1];
    divisor = span * 6.0f;
#if SHENMUE_IS_DEMO
    {
volatile Vector3 *const output = position;
    output->x = EvaluateCubicAxis(&g_spline3d.x, index, span, before, after, divisor);
    output->y = EvaluateCubicAxis(&g_spline3d.y, index, span, before, after, divisor);
    output->z = EvaluateCubicAxis(&g_spline3d.z, index, span, before, after, divisor);
#else
    position->x = EvaluateCubicAxis(&g_spline3d.x, index, span, before, after, divisor);
    position->y = EvaluateCubicAxis(&g_spline3d.y, index, span, before, after, divisor);
    position->z = EvaluateCubicAxis(&g_spline3d.z, index, span, before, after, divisor);
#endif
    return 0;

#if SHENMUE_IS_DEMO
}
#endif
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
static void SolveSplineAxes(NaturalCubicSpline3DCache *cache, const float *arcLength, int32_t count);

void BuildNaturalCubicSpline3DCache(NaturalCubicSpline3DCache *cache, float *length) {
    float *arc = cache->cumulativeArcLen;
    const float *xAxis = cache->x.control;
    const float *yAxis = cache->y.control;
    const float *zAxis = cache->z.control;
    float total;
    int32_t index;
    const float epsilon = 1.1920929e-07f;

    total = arc[0] = 0.0f;
    for (index = 1; index < 4; ++index) {
        float squared;
        float x, y, z;

        x = xAxis[index] - xAxis[index - 1];
        if (SHEN_FABS(x) < epsilon)
            x = 0.0f;
        y = yAxis[index] - yAxis[index - 1];
        if (SHEN_FABS(y) < epsilon)
            y = 0.0f;
        z = zAxis[index] - zAxis[index - 1];
        if (SHEN_FABS(z) < epsilon)
            z = 0.0f;
        squared = SHEN_FMA(z, z, SHEN_FMA(x, x, y * y));
        total += SHEN_SQRT(squared);
        arc[index] = total;
    }

    SolveSplineAxes(cache, arc, 3);
    *length = total;
}

static void SolveSplineAxes(NaturalCubicSpline3DCache *cache, const float *arcLength, int32_t count) {
    SplineAxis4Cache work;
    int32_t i;
    int32_t j;

    for (i = 0; i < count; ++i) {
        SplineAxis4Cache *axis = (SplineAxis4Cache *)((unsigned char *)cache + i * sizeof(SplineAxis4Cache));
        for (j = 0; j <= 3; ++j)
            work.control[j] = axis->control[j];
        SolveCubicSegmentCoeffs(&work, arcLength);
        for (j = 0; j <= 3; ++j)
            axis->secondDeriv[j] = work.secondDeriv[j];
    }
}

void SolveCubicSegmentCoeffs(SplineAxis4Cache *axis, const float *arcLength) {
    enum { count = sizeof(axis->control) / sizeof(axis->control[0]), lastInterior = count - 2 };
    float matrix[count][count];
    float rhs[count];
    float h[count];
    float *derivatives = axis->secondDeriv;
    int32_t row;
    int32_t col;

    derivatives[lastInterior + 1] = 0.0f;
    derivatives[0] = 0.0f;
    h[0] = arcLength[1] - arcLength[0];
    for (row = 1; row <= lastInterior; ++row) {
        h[row] = arcLength[row + 1] - arcLength[row];
        for (col = 1; col <= lastInterior; ++col)
            matrix[row][col] = 0.0f;
    }

    matrix[1][1] = (h[1] + h[0]) * 0.33333333f;
    rhs[1] = axis->control[0] / h[0] - (1.0f / h[1] + 1.0f / h[0]) * axis->control[1]
        + axis->control[2] / h[1] - h[0] * axis->secondDeriv[0] * 0.16666666f;
    if (SHEN_FABS(axis->control[lastInterior + 1]) < 1.1920929e-07f)
        axis->control[lastInterior + 1] = 0.0f;
    if (SHEN_FABS(axis->control[lastInterior]) < 1.1920929e-07f)
        axis->control[lastInterior] = 0.0f;

    matrix[1][2] = h[1] * 0.16666666f;
    matrix[lastInterior][lastInterior - 1] = h[lastInterior - 1] * 0.16666666f;
    matrix[lastInterior][lastInterior] = (h[lastInterior] + h[lastInterior - 1]) * 0.33333333f;
    rhs[lastInterior] = axis->control[lastInterior - 1] / h[lastInterior - 1] - (1.0f / h[lastInterior] + 1.0f / h[lastInterior - 1]) * axis->control[lastInterior]
        + axis->control[lastInterior + 1] / h[lastInterior] - h[lastInterior] * axis->secondDeriv[lastInterior + 1] * 0.16666666f;

    for (row = 2; row <= lastInterior - 1; ++row) {
        matrix[row][row - 1] = h[row - 1] * 0.16666666f;
        matrix[row][row] = (h[row] + h[row - 1]) * 0.33333333f;
        matrix[row][row + 1] = h[row] * 0.16666666f;
        rhs[row] = axis->control[row - 1] / h[row - 1] - (1.0f / h[row] + 1.0f / h[row - 1]) * axis->control[row]
            + axis->control[row + 1] / h[row];
    }

    rhs[1] /= matrix[1][1];
    matrix[1][2] /= matrix[1][1];
    matrix[1][1] = 1.0f;

    for (row = 2; row <= lastInterior - 1; ++row) {
        float pivot = matrix[row][row] - matrix[row][row - 1] * matrix[row - 1][row];
        matrix[row][row + 1] /= pivot;
        rhs[row] = (rhs[row] - rhs[row - 1] * matrix[row][row - 1]) / pivot;
        matrix[row][row] = 1.0f;
        matrix[row][row - 1] = 0.0f;
    }
    rhs[lastInterior] = (rhs[lastInterior] - rhs[lastInterior - 1] * matrix[lastInterior][lastInterior - 1])
        / (matrix[lastInterior][lastInterior] - matrix[lastInterior - 1][lastInterior] * matrix[lastInterior][lastInterior - 1]);
    matrix[lastInterior][lastInterior] = 1.0f;
    matrix[lastInterior][lastInterior - 1] = 0.0f;

    axis->secondDeriv[lastInterior] = rhs[lastInterior];
    for (row = lastInterior - 1; row >= 1; --row)
        axis->secondDeriv[row] = rhs[row] - matrix[row][row + 1] * axis->secondDeriv[row + 1];
}
#endif

#endif
