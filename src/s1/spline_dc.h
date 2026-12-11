#if !defined(__cplusplus) && !defined(SHENMUE_S1_SPLINE_DC_HPP)
#define SHENMUE_S1_SPLINE_DC_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct SplineAxis4Cache {
    float control[4];
    float secondDeriv[4];
};
struct NaturalCubicSpline3DCache {
    SplineAxis4Cache x;
    SplineAxis4Cache y;
    SplineAxis4Cache z;
    float cumulativeArcLen[4];
};






extern NaturalCubicSpline3DCache g_spline3d;
void UpdateAnimationCurvePoints(const Vector3 *points);
int32_t CalculateCubicPolynomial(Vector3 *position, float distance, float extra) ;
void BuildNaturalCubicSpline3DCache(NaturalCubicSpline3DCache *cache, float *length);
void SolveCubicSegmentCoeffs(SplineAxis4Cache *axis, const float *arcLength);

#if SHENMUE_IS_DEMO

struct SplineAxis5Cache {
    uint32_t retained00;
    float control[5];
    float secondDerivative[5];
};
struct NaturalCubicSpline5Cache {
    SplineAxis5Cache x;
    SplineAxis5Cache y;
    SplineAxis5Cache z;
    float cumulativeArcLength[5];
};
struct CyclicSplineRoute {
    int32_t count;
    const Vector3 *points;
};
struct CyclicSplineReader {
    int32_t mode;
    int32_t pointIndex;
    float carryDistance;
    const CyclicSplineRoute *route;
    Vector3 position;
    Vector3 tangent;
};











extern NaturalCubicSpline5Cache g_naturalCubicSpline5Cache;
extern Vector3 g_cyclicSplineControlPoints[5];
void SetNaturalCubicSpline5Points(const Vector3 *points);
int32_t EvaluateNaturalCubicSpline5(float distance, Vector3 *position, Vector3 *tangent, float *carry);
void InitializeCyclicSplineReader(CyclicSplineReader *reader, const CyclicSplineRoute *route, int32_t mode);
void AdvanceCyclicSplineReader(CyclicSplineReader *reader, float distance);
void GetCyclicSplinePosition(const CyclicSplineReader *reader, Vector3 *position);
void GetCyclicSplineTangent(const CyclicSplineReader *reader, Vector3 *tangent);
#endif

#endif

#endif
