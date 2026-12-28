#include "shenmue_dc.h"
#include "platform/dc/sdk_dc.h"
#include "dc_host_cpu.h"
#include <math.h>

static float (*NinjaMatrix(Matrix4x4 *matrix))[4] {
    return matrix ? (float (*)[4])matrix : dc_host_xmtrx;
}

#if !SHENMUE_DC_HOST_SH4_MATH
static float NinjaAngle(int32_t angle) {
    return (float)((uint16_t)(angle)) * (6.283185482025146484375f / 65536.0f);
}
#endif

static inline void NinjaSinCos(int32_t angle, float *s, float *c) {
#if SHENMUE_DC_HOST_SH4_MATH
    sh4_fsca_f(angle, 0, s, c);
#else
    *s = sinf(NinjaAngle(angle));
    *c = cosf(NinjaAngle(angle));
#endif
}

static void NinjaMultiply(float (*m)[4], const float (*r)[4]) {
    float result[4][4];
#if SHENMUE_DC_HOST_SH4_MATH
    for (int row = 0; row < 4; ++row)
        dc_host_transform(m, r[row], result[row]);
#else
    int32_t row, column;
    for (row = 0; row < 4; ++row)
        for (column = 0; column < 4; ++column)
            result[row][column] = r[row][0] * m[0][column] + r[row][1] * m[1][column] + r[row][2] * m[2][column] + r[row][3] * m[3][column];
#endif
    memcpy(m, result, sizeof(result));
}

void njGetMatrix(Matrix4x4 *memory) {
    memcpy(memory, dc_host_xmtrx, sizeof(dc_host_xmtrx));
}

void njGetTranslation(const Matrix4x4 *matrix, Vector3 *position) {
    float (*m)[4] = NinjaMatrix((Matrix4x4 *)matrix);
    position->x = m[3][0];
    position->y = m[3][1];
    position->z = m[3][2];
}

void njSetMatrix(Matrix4x4 *destination, const Matrix4x4 *source) {
    memcpy(NinjaMatrix(destination), source, sizeof(dc_host_xmtrx));
}

void njMultiMatrix(Matrix4x4 *destination, const Matrix4x4 *source) {
    NinjaMultiply(NinjaMatrix(destination), (const float (*)[4])source);
}

void njUnitMatrix(Matrix4x4 *matrix) {
    float (*m)[4] = NinjaMatrix(matrix);
    int32_t row, column;
    for (row = 0; row < 4; ++row)
        for (column = 0; column < 4; ++column)
            m[row][column] = row == column ? 1.0f : 0.0f;
}

void njTranslate(Matrix4x4 *matrix, float x, float y, float z) {
    float (*m)[4] = NinjaMatrix(matrix);
#if SHENMUE_DC_HOST_SH4_MATH
    const float translation[4] = {x, y, z, 1.0f};
    dc_host_transform(m, translation, m[3]);
#else
    int32_t column;
    for (column = 0; column < 4; ++column)
        m[3][column] = m[0][column] * x + m[1][column] * y + m[2][column] * z + m[3][column];
#endif
}

void njScale(Matrix4x4 *matrix, float x, float y, float z) {
    float (*m)[4] = NinjaMatrix(matrix);
    int32_t column;
    for (column = 0; column < 4; ++column) {
        m[0][column] *= x;
        m[1][column] *= y;
        m[2][column] *= z;
    }
}

void njRotateX(Matrix4x4 *matrix, int32_t angle) {
    float s, c;
    NinjaSinCos(angle, &s, &c);
    const float r[4][4] = {{1, 0, 0, 0}, {0, c, s, 0}, {0, -s, c, 0}, {0, 0, 0, 1}};
    NinjaMultiply(NinjaMatrix(matrix), r);
}

void njRotateY(Matrix4x4 *matrix, int32_t angle) {
    float s, c;
    NinjaSinCos(angle, &s, &c);
    const float r[4][4] = {{c, 0, -s, 0}, {0, 1, 0, 0}, {s, 0, c, 0}, {0, 0, 0, 1}};
    NinjaMultiply(NinjaMatrix(matrix), r);
}

void njRotateZ(Matrix4x4 *matrix, int32_t angle) {
    float s, c;
    NinjaSinCos(angle, &s, &c);
    const float r[4][4] = {{c, s, 0, 0}, {-s, c, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    NinjaMultiply(NinjaMatrix(matrix), r);
}

void njCalcPoint(Matrix4x4 *matrix, Vector3 *source, Vector3 *destination) {
    float (*m)[4] = NinjaMatrix(matrix);
#if SHENMUE_DC_HOST_SH4_MATH
    const float v[4] = {source->x, source->y, source->z, 1.0f};
    float result[4];
    dc_host_transform(m, v, result);
    memcpy(destination, result, sizeof(*destination));
#else
    const float x = source->x, y = source->y, z = source->z;
    destination->x = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    destination->y = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    destination->z = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
#endif
}

void njCalcVector(Matrix4x4 *matrix, Vector3 *source, Vector3 *destination) {
    float (*m)[4] = NinjaMatrix(matrix);
#if SHENMUE_DC_HOST_SH4_MATH
    const float v[4] = {source->x, source->y, source->z, 0.0f};
    float result[4];
    dc_host_transform(m, v, result);
    memcpy(destination, result, sizeof(*destination));
#else
    const float x = source->x, y = source->y, z = source->z;
    destination->x = x * m[0][0] + y * m[1][0] + z * m[2][0];
    destination->y = x * m[0][1] + y * m[1][1] + z * m[2][1];
    destination->z = x * m[0][2] + y * m[1][2] + z * m[2][2];
#endif
}

float njInnerProduct(const Vector3 *first, const Vector3 *second) {
#if SHENMUE_DC_HOST_SH4_MATH
    return dc_host_dot3(&first->x, &second->x);
#else
    return first->x * second->x + first->y * second->y + first->z * second->z;
#endif
}

float njScalor(const Vector3 *vector) {
    return sqrtf(njInnerProduct(vector, vector));
}

float njUnitVector(Vector3 *vector) {
    const float length = njScalor(vector);
    const float inverse = 1.0f / length;
    vector->x *= inverse;
    vector->y *= inverse;
    vector->z *= inverse;
    return length;
}

float njSin(int32_t angle) {
#if SHENMUE_DC_HOST_SH4_MATH
    return dc_host_sin(angle);
#else
    return sinf(NinjaAngle(angle));
#endif
}

float njCos(int32_t angle) {
#if SHENMUE_DC_HOST_SH4_MATH
    return dc_host_cos(angle);
#else
    return cosf(NinjaAngle(angle));
#endif
}

void njTransposeMatrix(Matrix4x4 *matrix) {
    float (*m)[4] = NinjaMatrix(matrix);
    int32_t row, column;
    for (row = 0; row < 4; ++row)
        for (column = row + 1; column < 4; ++column) {
            const float value = m[row][column];
            m[row][column] = m[column][row];
            m[column][row] = value;
        }
}

int32_t njInvertMatrix(Matrix4x4 *matrix) {
    float (*m)[4] = NinjaMatrix(matrix);
    float a[4][8];
    int32_t row, column, pivot, j;
    for (row = 0; row < 4; ++row)
        for (column = 0; column < 8; ++column)
            a[row][column] = column < 4 ? m[row][column] : (column - 4 == row ? 1.0f : 0.0f);
    for (column = 0; column < 4; ++column) {
        float inverse;
        pivot = column;
        for (row = column + 1; row < 4; ++row)
            if (fabsf(a[row][column]) > fabsf(a[pivot][column]))
                pivot = row;
        if (a[pivot][column] == 0.0f)
            return -1;
        for (j = 0; j < 8; ++j) {
            const float value = a[column][j];
            a[column][j] = a[pivot][j];
            a[pivot][j] = value;
        }
        inverse = 1.0f / a[column][column];
        for (j = 0; j < 8; ++j)
            a[column][j] *= inverse;
        for (row = 0; row < 4; ++row)
            if (row != column) {
                const float factor = a[row][column];
                for (j = 0; j < 8; ++j)
                    a[row][j] -= factor * a[column][j];
            }
    }
    for (row = 0; row < 4; ++row)
        for (column = 0; column < 4; ++column)
            m[row][column] = a[row][column + 4];
    return 0;
}

void njMirror(Matrix4x4 *matrix, const void *plane) {
    const float *const p = (const float *)plane;
    const float n[3] = {p[3], p[4], p[5]};
    const float d = p[0] * n[0] + p[1] * n[1] + p[2] * n[2];
    float r[4][4];
    int32_t row, column;
    for (row = 0; row < 3; ++row) {
        for (column = 0; column < 3; ++column)
            r[row][column] = (row == column ? 1.0f : 0.0f) - 2.0f * n[row] * n[column];
        r[row][3] = 0.0f;
        r[3][row] = 2.0f * d * n[row];
    }
    r[3][3] = 1.0f;
    NinjaMultiply(NinjaMatrix(matrix), r);
}

float njInvertSqrt(float value) {
#if SHENMUE_DC_HOST_SH4_MATH
    return sh4_fsrra_f(value, 0);
#else
    return 1.0f / sqrtf(value);
#endif
}

float njSqrt(float value) {
    return sqrtf(value);
}

float njOuterProduct(const Vector3 *first, const Vector3 *second, Vector3 *output) {
#if SHENMUE_DC_HOST_SH4_MATH
    const float x = dc_host_fmac(first->y, second->z, -first->z * second->y);
    const float y = dc_host_fmac(first->z, second->x, -first->x * second->z);
    const float z = dc_host_fmac(first->x, second->y, -first->y * second->x);
#else
    const float x = first->y * second->z - first->z * second->y;
    const float y = first->z * second->x - first->x * second->z;
    const float z = first->x * second->y - first->y * second->x;
#endif
    output->x = x;
    output->y = y;
    output->z = z;
    return njScalor(output);
}

float njTan(int32_t angle) {
    return njSin(angle) / njCos(angle);
}
