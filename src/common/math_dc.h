#if !defined(__cplusplus) && !defined(SHENMUE_COMMON_MATH_HPP)
#define SHENMUE_COMMON_MATH_HPP

#include "shenmue_dc.h"
#include "common/legacy_types_dc.h"
#include <stdbool.h>
#define SHENMUE_MATH_FUNCTION static
#define SHENMUE_MATH_CONSTANT const
#define SHENMUE_MATH_NOEXCEPT
#define SHENMUE_MATH_FLOAT_TYPE
#define SHENMUE_MATH_NULL 0

#define SHEN_PI 3.14159265358979323846
#define DEG_TO_ANG(x) (uint16_t)((x * 8192) / 45)




typedef struct Vector2 {
    float x;
    float y;
} Vector2;
typedef struct Vector2i {
    int32_t x;
    int32_t y;
} Vector2i;
typedef struct Vector2s {
    int16_t x;
    int16_t y;
} Vector2s;
typedef struct Vector3 {
    float x;
    float y;
    float z;
} Vector3;

void CalculateFixedSinCos(uint32_t angle, Vector2 *output);
float CalculateFixedSinCosSum(uint32_t angle, float sine, float cosine);
float CalculateFixedSine(uint32_t angle);
float CalculateFixedCosine(uint32_t angle);
uint16_t atan_fixed16(float value);
float CalculateDistanceBetweenPoints(const Vector3 *first, const Vector3 *second);
float CalculatePlanarDistanceBetweenPoints(const Vector3 *first, const Vector3 *second);
float CalculateDistanceSquaredBetweenPoints(const Vector3 *first, const Vector3 *second);

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
float CalculatePlanarMagnitude(float x, float z);
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void InterpolateVector3InPlace(Vector3 *value, const Vector3 *target, float step);

float CalculateFixedTangent(uint32_t angle);
float CalculatePlanarDistanceSquaredBetweenPoints(const Vector3 *first, const Vector3 *second);
#endif
typedef struct Vector3i {
    int32_t x;
    int32_t y;
    int32_t z;
} Vector3i;
typedef struct Vector3s {
    int16_t x;
    int16_t y;
    int16_t z;
} Vector3s;

struct Vector4 {
    float x;
    float y;
    float z;
    float w;



};

struct Matrix4x4 {
    Vector4 rows[4];

};

SHENMUE_MATH_FUNCTION int32_t fixed16_angle_magnitude(int32_t angle) SHENMUE_MATH_NOEXCEPT {
    const int16_t value = ((int16_t)(angle));
    return value < 0 ? -((int32_t)(value)) : value;
}

SHENMUE_MATH_FUNCTION uint16_t fixed16_cosine_angle(uint16_t angle) SHENMUE_MATH_NOEXCEPT {
    const uint16_t adjusted = angle <= 0x8000u ? angle : ((uint16_t)(-angle));
    return ((uint16_t)(0x4000u - adjusted));
}

SHENMUE_MATH_FUNCTION uint32_t LcgStep(uint32_t seed) SHENMUE_MATH_NOEXCEPT {
    return seed * 1103515245U + 12345U;
}

SHENMUE_MATH_FUNCTION float sin_fixed16(int16_t angle) SHENMUE_MATH_NOEXCEPT {
    uint16_t unsignedAngle;
    float reduced;
    int32_t quadrant;
    float square;
    float fraction;
    int32_t divisor;
    float tangent;
    float result;
    SHENMUE_MATH_CONSTANT float twoPi = 6.2831855f;
    SHENMUE_MATH_CONSTANT float fixed16Scale = 1.5258789e-05f;
    SHENMUE_MATH_CONSTANT float half = 0.5f;
    SHENMUE_MATH_CONSTANT float halfPi = 1.5707964f;

    unsignedAngle = ((uint16_t)(angle));
    reduced = (((float)(unsignedAngle)) * twoPi) * fixed16Scale * half;
    quadrant = ((int32_t)(((long double)(reduced / halfPi)) + 0.5L));
    reduced -= ((float)(quadrant)) * halfPi;

    square = reduced * reduced;
    fraction = 0.0f;
    for (divisor = 11; divisor >= 3; divisor -= 2) {
        fraction = square / (((float)(divisor)) - fraction);
    }
    tangent = reduced / (1.0f - fraction);
    result = (tangent + tangent) / ((tangent * tangent) + 1.0f);
    if ((quadrant & 1) != 0) {
        result = -result;
    }
    return result;
}

float cos_fixed16(uint16_t angle);

void TransformBounds(Vector3 *minimum, Vector3 *maximum, SHEN_CREF(Matrix4x4) transform);
float BoundsDistanceSquared(const Vector3 *minimum, const Vector3 *maximum, const Vector3 *position);

uint16_t atan2_fixed16(float y, float x);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
int32_t acos_fixed16(float value);
#endif
int16_t asin_fixed16(float value);
float cot_fixed16(uint16_t angle);
float ceil_float(float value);
int32_t TruncateToInt32(float value);
float fast_logf_approx(float value);
float fast_ldexpf(float value, int32_t exponent);
float fast_expf_approx(float value);
float fast_powf_approx(float base, float exponent);
uint32_t *RadixSortIndicesBy4ByteKey(const float *keys, uint32_t count, uint32_t **indices, uint32_t **scratch) SHENMUE_MATH_NOEXCEPT;
float Vector3_NormalizeInPlace(Vector3 *value);
void Vector3_LinearCombine(const Vector3 *first, const Vector3 *second, Vector3 *out, float firstScale, float secondScale);
float Vector3_CalcMagnitude(const Vector3 *value);
SHENMUE_MATH_FUNCTION Vector3 Vector3_Add(Vector3 first, Vector3 second) {
    Vector3 result;
    result.x = first.x + second.x;
    result.y = first.y + second.y;
    result.z = first.z + second.z;
    return result;
}
SHENMUE_MATH_FUNCTION Vector3 Vector3_Subtract(Vector3 first, Vector3 second) {
    Vector3 result;
    result.x = first.x - second.x;
    result.y = first.y - second.y;
    result.z = first.z - second.z;
    return result;
}
SHENMUE_MATH_FUNCTION Vector3 Vector3_Scale(Vector3 value, float scale) {
    Vector3 result;
    result.x = value.x * scale;
    result.y = value.y * scale;
    result.z = value.z * scale;
    return result;
}
SHENMUE_MATH_FUNCTION float Vector3_Dot(Vector3 first, Vector3 second) {
    return (first.x * second.x + first.y * second.y) + first.z * second.z;
}
SHENMUE_MATH_FUNCTION Vector3 Vector3_Cross(Vector3 first, Vector3 second) {
    Vector3 result;
    result.x = first.y * second.z - first.z * second.y;
    result.y = first.z * second.x - first.x * second.z;
    result.z = first.x * second.y - first.y * second.x;
    return result;
}
Vector4 *Vector4_ProjectPoint(const Matrix4x4 *transform, Vector4 *output, const Vector4 *input);
void Matrix4x4_preTranslate(float x, float y, float z);
Matrix4x4 Matrix4x4_MultiplyValues(const Matrix4x4 *left, const Matrix4x4 *right);
void Matrix4x4_preTranslateValue(Matrix4x4 *matrix, float x, float y, float z);
void Matrix4x4_RotateAroundX(float sine, float cosine);
void Matrix4x4_RotateAroundY(float sine, float cosine);
void Matrix4x4_RotateAroundZ(float sine, float cosine);
void Matrix4x4_RotateAroundX_Wrapper(int32_t angle);
void Matrix4x4_RotateAroundY_Wrapper(int32_t angle);
void Matrix4x4_RotateAroundZ_Wrapper(int32_t angle);
void Matrix4x4_SetViewMatrixFromEuler(int32_t rotationX, int32_t rotationY, int32_t rotationZ);
void Matrix4x4_RotateZY(const Vector3 *direction);
void Matrix4x4_Scale(float x, float y, float z);
void Matrix4x4_NormalizeAndSetTransformMatrix(void);
Matrix4x4 *Matrix4x4_GetTransformMatrix(Matrix4x4 *output);
void Matrix4x4_SetActiveTransform(const Matrix4x4 *transform);
void Matrix4x4_SetPrePassToTempTransform(void);
void Matrix4x4_Pop(int32_t count);
void Matrix4x4_TransformPoint(const Vector3 *input, Vector3 *output);
void Matrix4x4_Transform(const Vector3 *input, Vector3 *output);
void Matrix4x4_InvertRigidTransform(void);
bool Matrix4x4_SetActiveTransformToPrePass(void);
void Matrix4x4_MultiplyWithPrePassMatrix(const Matrix4x4 *lhs);
void Matrix4x4_Multiply(const Matrix4x4 *lhs);
void Matrix4x4_ComputeColumnNorms(const Matrix4x4 *matrix, Vector4 *output);
Vector4 *Matrix4x4_ExtractEulerAnglesFromMatrix(const Matrix4x4 *matrix, Vector4 *output);
bool Matrix4x4_invertMatrix(const Matrix4x4 *source, Matrix4x4 *output);
Matrix4x4 *Matrix4x4_MakeFromQuat(Matrix4x4 *output, const Vector4 *first, const Vector4 *second);
void Matrix4x4_InvertInPlace(Matrix4x4 *matrix);
void Matrix4x4_AffineProjectionSwap(void);
void Matrix4x4_RotateMatrixCounterClockwise90(void);

typedef char Vector2SizeCheck[sizeof(Vector2) == 0x8 ? 1 : -1];
typedef char Vector3SizeCheck[sizeof(Vector3) == 0xc ? 1 : -1];
typedef char Vector3iSizeCheck[sizeof(Vector3i) == 0xc ? 1 : -1];
typedef char Vector3sSizeCheck[sizeof(Vector3s) == 0x6 ? 1 : -1];
typedef char Vector4SizeCheck[sizeof(Vector4) == 0x10 ? 1 : -1];
typedef char Matrix4x4SizeCheck[sizeof(Matrix4x4) == 0x40 ? 1 : -1];

#undef SHENMUE_MATH_FUNCTION
#undef SHENMUE_MATH_CONSTANT
#undef SHENMUE_MATH_NOEXCEPT
#undef SHENMUE_MATH_FLOAT_TYPE
#undef SHENMUE_MATH_NULL

#define SHEN_NORMALIZE_PTR(p) Vector3_NormalizeInPlace(p)
#endif
