#include "common/math_dc.h"

float Vector3_Magnitude(const Vector3 *value);

#if !defined(SHENMUE_S1_SHC)
void Vector3_LinearCombine(const Vector3 *first, const Vector3 *second, Vector3 *out, float firstScale, float secondScale) {
    out->x = first->x * firstScale + secondScale * second->x;
    out->y = first->y * firstScale + secondScale * second->y;
    out->z = first->z * firstScale + secondScale * second->z;
}

void Vector3_AddInPlace(Vector3 *value, const Vector3 *addend) {
    value->x += addend->x;
    value->y += addend->y;
    value->z += addend->z;
}

float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second) {
    return first->x * second->x + first->y * second->y + first->z * second->z;
}

float Vector3_Distance(const Vector3 *first, const Vector3 *second) {
    const float x = first->x - second->x;
    const float y = first->y - second->y;
    const float z = first->z - second->z;
    return SHEN_SQRT(x * x + y * y + z * z);
}

void Vector3_OuterProduct(const Vector3 *first, const Vector3 *second, Vector3 *out) {
    const float x = first->y * second->z - first->z * second->y;
    const float y = first->z * second->x - first->x * second->z;
    const float z = first->x * second->y - first->y * second->x;
    out->z = z;
    out->y = y;
    out->x = x;
}
#endif

float Vector3_ScaleToLength(Vector3 *out, const Vector3 *value, float length) {
    const float magnitude = Vector3_Magnitude(value);
    length /= magnitude;
    out->x = value->x * length;
    out->y = value->y * length;
    out->z = value->z * length;
    return magnitude;
}

#if !defined(SHENMUE_S1_SHC)
void Vector3_ScaleInto(Vector3 *out, const Vector3 *value, float scale) {
    out->x = value->x * scale;
    out->y = value->y * scale;
    out->z = value->z * scale;
}

float Vector3_Magnitude(const Vector3 *value) {
    return SHEN_SQRT(value->x * value->x + value->y * value->y + value->z * value->z);
}

void Vector3_Difference(Vector3 *out, const Vector3 *first, const Vector3 *second) {
    out->x = first->x - second->x;
    out->y = first->y - second->y;
    out->z = first->z - second->z;
}
#endif
