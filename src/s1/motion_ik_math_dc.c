#include "shenmue_dc.h"
#include "s1/motion_ik_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <mathf.h>

#if SHENMUE_IS_DEMO || !defined(SHENMUE_S1_SHC)
void MOTN_CalculateJointSinCos(float firstLength, float distance, float secondLength, int32_t flipped, float *sine, float *cosine) {
    const float product = firstLength * distance;
    float value = ((firstLength * firstLength + distance * distance) - secondLength * secondLength) / (product + product);
    if (value > 1.0f)
        value = 1.0f;
    else if (value < -1.0f)
        value = -1.0f;
    *cosine = value;
    value = -SHEN_SQRT(1.0f - value * value);
    if (flipped)
        value = -value;
    *sine = value;
}
#endif

#if !defined(SHENMUE_S1_SHC)
int32_t MOTN_InterpolateMatrices(float amount, Matrix4x4 *output, const Matrix4x4 *first, const Matrix4x4 *second) {
    float y;
    float z;
    float yx;
    float yy;
    float yz;
    Vector3 cross;
    Vector3 normal;
    float length;
    float normalLength;
    float crossLength;
    Vector3 column;
    const float inverse = 1.0f - amount;
    const float x = SHEN_FMA(second->rows[0].x, amount, first->rows[0].x * inverse);
    output->rows[0].x = x;
    y = SHEN_FMA(second->rows[1].x, amount, first->rows[1].x * inverse);
    output->rows[1].x = y;
    z = SHEN_FMA(second->rows[2].x, amount, first->rows[2].x * inverse);
    output->rows[2].x = z;
    yx = SHEN_FMA(second->rows[0].y, amount, first->rows[0].y * inverse);
    yy = SHEN_FMA(second->rows[1].y, amount, first->rows[1].y * inverse);
    yz = SHEN_FMA(second->rows[2].y, amount, first->rows[2].y * inverse);
    cross.x = y * yz - z * yy;
    cross.y = z * yx - x * yz;
    cross.z = x * yy - y * yx;
    normal.x = cross.y * z - cross.z * y;
    normal.y = cross.z * x - cross.x * z;
    normal.z = cross.x * y - cross.y * x;
    column.x = x;
    column.y = y;
    column.z = z;
    length = Vector3_CalcMagnitude(&column);
    if (SHEN_FABS(length) > 1.1920929e-07f) {
        output->rows[0].x /= length;
        output->rows[1].x /= length;
        output->rows[2].x /= length;
    }
    normalLength = Vector3_CalcMagnitude(&normal);
    if (!(SHEN_FABS(normalLength) > 1.1920929e-07f))
        return 0;
    output->rows[0].y = normal.x / normalLength;
    output->rows[1].y = normal.y / normalLength;
    output->rows[2].y = normal.z / normalLength;
    crossLength = Vector3_CalcMagnitude(&cross);
    if (!(SHEN_FABS(crossLength) > 1.1920929e-07f))
        return 0;
    output->rows[0].z = cross.x / crossLength;
    output->rows[1].z = cross.y / crossLength;
    output->rows[2].z = cross.z / crossLength;
    output->rows[0].w = 0.0f;
    output->rows[1].w = 0.0f;
    output->rows[2].w = 0.0f;
    output->rows[3].x = 0.0f;
    output->rows[3].y = 0.0f;
    output->rows[3].z = 0.0f;
    output->rows[3].w = 1.0f;
    return 1;
}
#endif

#endif
