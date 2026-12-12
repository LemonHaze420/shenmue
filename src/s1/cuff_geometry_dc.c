#include "shenmue_dc.h"
#include "s1/cuff_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

void Vector3_AddInPlace(Vector3 *value, const Vector3 *addend);
void Vector3_Difference(Vector3 *out, const Vector3 *first, const Vector3 *second);
void Vector3_OuterProduct(const Vector3 *first, const Vector3 *second, Vector3 *out);
float Vector3_Distance(const Vector3 *first, const Vector3 *second);
float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second);
void Vector3_ScaleInto(Vector3 *out, const Vector3 *value, float scale);

const Vector3 kTejoTrackedLift = {0.0f, 100.0f, 0.0f};

void TEJO_CalculateCurve(float distance, TejoCurve *curve) {
    if (distance < 0.11f) {
        const float root = SHEN_SQRT(24.0f - distance * 218.18181f);
        curve->angle = ((int32_t)(root * 10430.378f)) & 0xffff;
        curve->radius = 0.11f / root;
        curve->height = -(curve->radius * CalculateFixedCosine(curve->angle / 2));
    } else {
        int32_t angle = 12743;
        const float radius = distance / (SinFixed(6371) * 2.0f);
        const float height = -(radius * CosFixed(6371));
        curve->angle = angle;
        curve->radius = radius;
        curve->height = height;
    }
}

void TEJO_BuildSegmentTransform(const Vector3 *first, const Vector3 *second, Matrix4x4 *matrix) {
    Vector3 direction;
    Vector3 orthogonal;
    Vector3 axis;
    Vector3 midpoint;
    Vector3 offset;
    Vector3_LinearCombine(first, second, &midpoint, 0.5f, 0.5f);
    Vector3_Difference(&direction, first, second);
    Vector3_Difference(&orthogonal, &midpoint, &g_tejoTrackedPosition);
    Vector3_OuterProduct(&direction, &orthogonal, &axis);
    Vector3_OuterProduct(&axis, &direction, &orthogonal);
    TEJO_CalculateCurve(Vector3_Distance(first, second), &g_tejoCurve);
    Vector3_NormalizeInPlace(&direction);
    Vector3_NormalizeInPlace(&orthogonal);
    Vector3_NormalizeInPlace(&axis);
    Vector3_Difference(&offset, &midpoint, &g_tejoTrackedPosition);
    Vector3_AddInPlace(&offset, &kTejoTrackedLift);
    g_tejoAccumulatedOffset += Vector3_InnerProduct(&axis, &offset);
    g_tejoAccumulatedOffset *= 1.0f;
    Vector3_ScaleInto(&offset, &axis, g_tejoAccumulatedOffset);
    Vector3_AddInPlace(&g_tejoTrackedPosition, &offset);
    g_tejoMidpoint = midpoint;
    matrix->rows[0].x = direction.x;
    matrix->rows[1].x = orthogonal.x;
    matrix->rows[2].x = axis.x;
    matrix->rows[0].y = direction.y;
    matrix->rows[1].y = orthogonal.y;
    matrix->rows[2].y = axis.y;
    matrix->rows[0].z = direction.z;
    matrix->rows[1].z = orthogonal.z;
    matrix->rows[2].z = axis.z;
    matrix->rows[0].w = 0.0f;
    matrix->rows[1].w = 0.0f;
    matrix->rows[2].w = 0.0f;
    matrix->rows[3].w = 1.0f;
    matrix->rows[3].x = g_tejoMidpoint.x;
    matrix->rows[3].y = g_tejoMidpoint.y;
    matrix->rows[3].z = g_tejoMidpoint.z;
}

#endif
