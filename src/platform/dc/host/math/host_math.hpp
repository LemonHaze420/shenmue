#pragma once
#if SHENMUE_DC_HOST && SHENMUE_DC_HOST_SH4_MATH
#include "platform/dc/host/math/sh4_math.h"
#endif
#include "common/matrix_stack.hpp"
#include <cmath>
namespace shenmue {
namespace host_math {
extern Matrix4x4 current;
inline float Dot3(const float *a, const float *b) {
#if SHENMUE_DC_HOST_SH4_MATH
    return dc_host_dot3(a, b);
#else
    return (a[0] * b[0] + a[1] * b[1]) + a[2] * b[2];
#endif
}
inline float Dot3(const Vector3 &a, const Vector3 &b) {
    return Dot3(a.data(), b.data());
}
inline float Dot4(const float *a, const float *b) {
#if SHENMUE_DC_HOST_SH4_MATH
    return sh4_fipr_f(a, b, 0);
#else
    return ((a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]) + a[3] * b[3];
#endif
}
inline Matrix4x4 Multiply(const Matrix4x4 &a, const Matrix4x4 &b) {
    Matrix4x4 out;
#if SHENMUE_DC_HOST_SH4_MATH
    for (int row = 0; row < 4; ++row)
        dc_host_transform(&b, a.rows[row].data(), out.rows[row].data());
#else
    for (int row = 0; row < 4; ++row)
        for (int column = 0; column < 4; ++column)
            out.rows[row][column] = ((a.rows[row][0] * b.rows[0][column] + a.rows[row][1] * b.rows[1][column]) + a.rows[row][2] * b.rows[2][column]) +
                a.rows[row][3] * b.rows[3][column];
#endif
    return out;
}
inline void MultiplyCurrent(const Matrix4x4 &matrix) {
    current = Multiply(matrix, current);
}
inline void Transform(const Vector4 &input, Vector4 &output) {
#if SHENMUE_DC_HOST_SH4_MATH
    dc_host_transform(&current, input.data(), output.data());
#else
    const Vector4 value = input;
    for (int i = 0; i < 4; ++i)
        output[i] = ((value.x * current.rows[0][i] + value.y * current.rows[1][i]) + value.z * current.rows[2][i]) + value.w * current.rows[3][i];
#endif
}
inline float Fmac(float a, float b, float c) {
#if SHENMUE_DC_HOST_SH4_MATH
    return dc_host_fmac(a, b, c);
#else
    return ::fmaf(a, b, c);
#endif
}
inline float InverseSqrt(float value) {
#if SHENMUE_DC_HOST_SH4_MATH
    return sh4_fsrra_f(value, 0);
#else
    return 1.0f / ::sqrtf(value);
#endif
}
inline float SinFixed(int angle) {
#if SHENMUE_DC_HOST_SH4_MATH
    return dc_host_sin(angle);
#else
    return ::sinf(static_cast<unsigned short>(angle) * (6.283185482025146484375f / 65536.0f));
#endif
}
inline float CosFixed(int angle) {
#if SHENMUE_DC_HOST_SH4_MATH
    return dc_host_cos(angle);
#else
    return ::cosf(static_cast<unsigned short>(angle) * (6.283185482025146484375f / 65536.0f));
#endif
}
} // namespace host_math
} // namespace shenmue
