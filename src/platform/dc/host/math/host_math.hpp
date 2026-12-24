#pragma once
#include "common/matrix_stack.hpp"
#include <cmath>
namespace shenmue {
namespace host_math {
extern Matrix4x4 current;
inline float Dot3(const float *a, const float *b) {
    return (a[0] * b[0] + a[1] * b[1]) + a[2] * b[2];
}
inline float Dot3(const Vector3 &a, const Vector3 &b) {
    return Dot3(a.data(), b.data());
}
inline float Dot4(const float *a, const float *b) {
    return ((a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]) + a[3] * b[3];
}
inline Matrix4x4 Multiply(const Matrix4x4 &a, const Matrix4x4 &b) {
    Matrix4x4 out;
    for (int row = 0; row < 4; ++row)
        for (int column = 0; column < 4; ++column)
            out.rows[row][column] = ((a.rows[row][0] * b.rows[0][column] + a.rows[row][1] * b.rows[1][column]) + a.rows[row][2] * b.rows[2][column]) +
                a.rows[row][3] * b.rows[3][column];
    return out;
}
inline void MultiplyCurrent(const Matrix4x4 &matrix) {
    current = Multiply(matrix, current);
}
inline void Transform(const Vector4 &input, Vector4 &output) {
    const Vector4 value = input;
    for (int i = 0; i < 4; ++i)
        output[i] = ((value.x * current.rows[0][i] + value.y * current.rows[1][i]) + value.z * current.rows[2][i]) + value.w * current.rows[3][i];
}
inline float SinFixed(int angle) {
    return ::sinf(static_cast<unsigned short>(angle) * (6.283185482025146484375f / 65536.0f));
}
inline float CosFixed(int angle) {
    return ::cosf(static_cast<unsigned short>(angle) * (6.283185482025146484375f / 65536.0f));
}
} // namespace host_math
} // namespace shenmue
