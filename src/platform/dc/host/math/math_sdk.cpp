#include "platform/dc/host/math/host_math.hpp"
#include "platform/dc/sdk.hpp"
#include "platform/dc/mt7.hpp"
#include <cstring>
namespace shenmue {
namespace host_math {
Matrix4x4 current = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
}
namespace dc {
namespace sdk {
extern "C" Matrix4x4 *njGetMatrix(Matrix4x4 *memory) {
    *memory = host_math::current;
    return memory;
}
extern "C" void njGetTranslation(const Matrix4x4 *matrix, Vector3 *position) {
    const Matrix4x4 &m = matrix ? *matrix : host_math::current;
    *position = {m.rows[3].x, m.rows[3].y, m.rows[3].z};
}
extern "C" void njSetMatrix(Matrix4x4 *destination, const Matrix4x4 *source) {
    (destination ? *destination : host_math::current) = *source;
}
extern "C" void njMultiMatrix(Matrix4x4 *destination, const Matrix4x4 *source) {
    Matrix4x4 &m = destination ? *destination : host_math::current;
    m = host_math::Multiply(*source, m);
}
extern "C" void njUnitMatrix(Matrix4x4 *matrix) {
    (matrix ? *matrix : host_math::current) = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
}
extern "C" void njTranslate(Matrix4x4 *matrix, float x, float y, float z) {
    Matrix4x4 &m = matrix ? *matrix : host_math::current;
#if SHENMUE_DC_HOST_SH4_MATH
    const Vector4 translation = {x, y, z, 1.0f};
    dc_host_transform(&m, translation.data(), m.rows[3].data());
#else
    for (int c = 0; c < 4; ++c)
        m.rows[3][c] = ((m.rows[0][c] * x + m.rows[1][c] * y) + m.rows[2][c] * z) + m.rows[3][c];
#endif
}
extern "C" void njScale(Matrix4x4 *matrix, float x, float y, float z) {
    Matrix4x4 &m = matrix ? *matrix : host_math::current;
    for (int c = 0; c < 4; ++c) {
        m.rows[0][c] *= x;
        m.rows[1][c] *= y;
        m.rows[2][c] *= z;
    }
}
extern "C" void njRotateX(Matrix4x4 *matrix, int angle) {
    const float s = host_math::SinFixed(angle), c = host_math::CosFixed(angle);
    const Matrix4x4 r = {{{1, 0, 0, 0}, {0, c, s, 0}, {0, -s, c, 0}, {0, 0, 0, 1}}};
    njMultiMatrix(matrix, &r);
}
extern "C" void njRotateY(Matrix4x4 *matrix, int angle) {
    const float s = host_math::SinFixed(angle), c = host_math::CosFixed(angle);
    const Matrix4x4 r = {{{c, 0, -s, 0}, {0, 1, 0, 0}, {s, 0, c, 0}, {0, 0, 0, 1}}};
    njMultiMatrix(matrix, &r);
}
extern "C" void njRotateZ(Matrix4x4 *matrix, int angle) {
    const float s = host_math::SinFixed(angle), c = host_math::CosFixed(angle);
    const Matrix4x4 r = {{{c, s, 0, 0}, {-s, c, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
    njMultiMatrix(matrix, &r);
}
extern "C" void njCalcPoint(Matrix4x4 *matrix, Vector3 *source, Vector3 *destination) {
    const Matrix4x4 &m = matrix ? *matrix : host_math::current;
#if SHENMUE_DC_HOST_SH4_MATH
    const Vector4 v = {source->x, source->y, source->z, 1.0f};
    Vector4 result;
    dc_host_transform(&m, v.data(), result.data());
    *destination = {result.x, result.y, result.z};
#else
    const Vector3 v = *source;
    for (int i = 0; i < 3; ++i)
        (*destination)[i] = ((v.x * m.rows[0][i] + v.y * m.rows[1][i]) + v.z * m.rows[2][i]) + m.rows[3][i];
#endif
}
extern "C" void njCalcVector(Matrix4x4 *matrix, Vector3 *source, Vector3 *destination) {
    const Matrix4x4 &m = matrix ? *matrix : host_math::current;
#if SHENMUE_DC_HOST_SH4_MATH
    const Vector4 v = {source->x, source->y, source->z, 0.0f};
    Vector4 result;
    dc_host_transform(&m, v.data(), result.data());
    *destination = {result.x, result.y, result.z};
#else
    const Vector3 v = *source;
    for (int i = 0; i < 3; ++i)
        (*destination)[i] = (v.x * m.rows[0][i] + v.y * m.rows[1][i]) + v.z * m.rows[2][i];
#endif
}
extern "C" void njTransposeMatrix(Matrix4x4 *matrix) {
    Matrix4x4 &m = matrix ? *matrix : host_math::current;
    const Matrix4x4 source = m;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            m.rows[i][j] = source.rows[j][i];
}
extern "C" int njInvertMatrix(Matrix4x4 *matrix) {
    Matrix4x4 &m = matrix ? *matrix : host_math::current;
    float a[4][8];
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 8; ++c)
            a[r][c] = c < 4 ? m.rows[r][c] : (c - 4 == r ? 1.0f : 0.0f);
    for (int c = 0; c < 4; ++c) {
        int pivot = c;
        for (int r = c + 1; r < 4; ++r)
            if (::fabsf(a[r][c]) > ::fabsf(a[pivot][c]))
                pivot = r;
        if (a[pivot][c] == 0.0f)
            return -1;
        for (int j = 0; j < 8; ++j) {
            float t = a[c][j];
            a[c][j] = a[pivot][j];
            a[pivot][j] = t;
        }
        const float inv = 1.0f / a[c][c];
        for (int j = 0; j < 8; ++j)
            a[c][j] *= inv;
        for (int r = 0; r < 4; ++r)
            if (r != c) {
                const float factor = a[r][c];
                for (int j = 0; j < 8; ++j)
                    a[r][j] -= factor * a[c][j];
            }
    }
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            m.rows[r][c] = a[r][c + 4];
    return 0;
}
extern "C" float njScalor(const Vector3 *vector) {
    return ::sqrtf(host_math::Dot3(*vector, *vector));
}
extern "C" float njInvertSqrt(float value) {
    return host_math::InverseSqrt(value);
}
extern "C" float njUnitVector(Vector3 *vector) {
    const float length = njScalor(vector);
    const float inv = 1.0f / length;
    vector->x *= inv;
    vector->y *= inv;
    vector->z *= inv;
    return length;
}
extern "C" float njSqrt(float value) {
    return ::sqrtf(value);
}
extern "C" float njInnerProduct(const Vector3 *first, const Vector3 *second) {
    return host_math::Dot3(*first, *second);
}
extern "C" float njOuterProduct(const Vector3 *first, const Vector3 *second, Vector3 *output) {
    const Vector3 a = *first, b = *second;
    *output = {host_math::Fmac(a.y, b.z, -a.z * b.y), host_math::Fmac(a.z, b.x, -a.x * b.z), host_math::Fmac(a.x, b.y, -a.y * b.x)};
    return njScalor(output);
}
extern "C" float njSin(int angle) {
    return host_math::SinFixed(angle);
}
extern "C" float njCos(int angle) {
    return host_math::CosFixed(angle);
}
extern "C" float njTan(int angle) {
    return njSin(angle) / njCos(angle);
}
void InitializeTransformConstants() {
    njUnitMatrix(0);
}
void MultiplyMT7ProjectionRows(const Matrix4x4 *matrix) {
    host_math::MultiplyCurrent(*matrix);
}
} // namespace sdk
} // namespace dc
} // namespace shenmue
