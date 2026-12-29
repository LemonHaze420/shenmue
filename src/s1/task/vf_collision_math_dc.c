#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vf_collision_math_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

int32_t VFCL_TestShapeParallelogram(const CollisionQuery *shape, const CollisionParallelogram *box) {
    uint32_t lower;
    uint32_t triangular;
    int32_t high = shape->mode;
    int32_t low = CQ_Parallelogram;
    const void *first = &shape->shape;
    const void *second = box;
    if (high < low) {
        low = high;
        high = CQ_Parallelogram;
        first = box;
        second = &shape->shape;
    }
    lower = ((uint32_t)(low));
    triangular = ((lower - 1U) * lower) >> 1;
    return kCollisionIntersections[lower * 8U + ((uint32_t)(high)) - triangular](first, second);
}

void VFCL_ExtractPlanarEuler(const Matrix4x4 *matrix, Vector3i *rotation) {
    float cross;
    float length;
    rotation->z = 0;
    cross = matrix->rows[0].x * matrix->rows[1].z - matrix->rows[0].z * matrix->rows[1].x;
    length = SHEN_SQRT(SHEN_FMA(matrix->rows[1].x, matrix->rows[1].x, matrix->rows[1].z * matrix->rows[1].z));
    if (0.0f > cross)
        length = -length;
    rotation->x = ArcTan2Fixed(length, matrix->rows[1].y);
    rotation->y = -((int32_t)(ArcTan2Fixed(matrix->rows[0].z, matrix->rows[0].x)));
}

void VFCL_TransposeCurrentMatrix() {
    int32_t row;
    Matrix4x4 matrix;
    GetMatrix(&matrix);
    for (row = 0; row < 4; ++row) {
        int32_t column;
        for (column = row + 1; column < 4; ++column) {
            const float value = (&matrix.rows[row].x)[column];
            (&matrix.rows[row].x)[column] = (&matrix.rows[column].x)[row];
            (&matrix.rows[column].x)[row] = value;
        }
    }
    LoadMatrix(&matrix);
}

void VFCL_RotateStageObjectVector(VFStageObject *object, Vector3 *vector) {
    Vector3 local;
    InitializeTransformConstants();
    Matrix4x4_SetViewMatrixFromEuler(object->u.orientation[0], object->u.orientation[1], object->u.orientation[2]);
    Matrix4x4_Push(nullptr);
    VFCL_TransposeCurrentMatrix();

    Matrix4x4_Transform(&(*vector), &(local));
    Matrix4x4_Pop(1);
    local.x = 0.0f;
    Matrix4x4_Transform(&(local), &(*vector));
}

float VFCL_VectorLength(const Vector3 *vector) {
    return njScalor(vector);
}

void VFCL_CrossProduct(const Vector3 *first, const Vector3 *second, Vector3 *output) {
    Vector3 a;
    a = *first;
    {
Vector3 b;
    b = *second;
    output->z = SHEN_FMA(a.x, b.y, -(a.y * b.x));
    output->y = SHEN_FMA(a.z, b.x, -(a.x * b.z));
    output->x = SHEN_FMA(a.y, b.z, -(a.z * b.y));

}
}

void VFCL_NormalizeVectorUnchecked(Vector3 *vector) {
    (void)njUnitVector(vector);
}

int32_t VFCL_CalculatePlaneNormal(const Vector3 *first, const Vector3 *second, const Vector3 *third, Vector3 *normal) {
    float squared;
    float inverse;
    Vector3 a = {0};
    a.x = second->x - first->x;
    a.y = second->y - first->y;
    a.z = second->z - first->z;
    {
Vector3 b = {0};
    b.x = third->x - second->x;
    b.y = third->y - second->y;
    b.z = third->z - second->z;
    VFCL_CrossProduct(&b, &a, normal);
    squared = njInnerProduct(normal, normal);
    if (squared == 0.0f)
        return 0;
    inverse = InverseSqrt(squared);
    normal->x *= inverse;
    normal->y *= inverse;
    normal->z *= inverse;
    return 1;

}
}

float VFCL_SetVectorLength(Vector3 *output, const Vector3 *source, float length) {
    const float magnitude = njScalor(source);
    const float scale = length / magnitude;
    output->x = source->x * scale;
    output->y = source->y * scale;
    output->z = source->z * scale;
    return magnitude;
}

void VFCL_ScaleVector(Vector3 *output, const Vector3 *source, float scale) {
    Vector3 value;
    value = *source;
    output->x = value.x * scale;
    output->y = value.y * scale;
    output->z = value.z * scale;
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || (SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)))
#if SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include <umachine.h>
#include <private.h>

void Vector3_OuterProduct(const Vector3 *first, const Vector3 *second, Vector3 *out);
float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second);

void VFCL_NormalizeVectorUnchecked(Vector3 *vector) {
    float lanes[4];
    float inverse;
    lanes[0] = vector->x;
    lanes[1] = vector->y;
    lanes[2] = vector->z;
    lanes[3] = 0.0f;
    inverse = fsrra(fipr(lanes, lanes));
    vector->z *= inverse;
    vector->y *= inverse;
    vector->x *= inverse;
}
#endif

static void RotateAxisSinCos(const Vector3 *axis, float sine, float cosine) {
    const float xx = axis->x * axis->x;
    const float yy = axis->y * axis->y;
    const float zz = axis->z * axis->z;
    const float factor = 1.0f - cosine;
    const float fx = factor * axis->x;
    const float fy = factor * axis->y;
    const float zx = fx * axis->z;
    const float xy = fx * axis->y;
    const float yz = fy * axis->z;
    const float sx = sine * axis->x;
    const float sy = sine * axis->y;
    const float sz = sine * axis->z;
    Matrix4x4 rotation;
    rotation.rows[0].x = SHEN_FMA(cosine, 1.0f - xx, xx);
    rotation.rows[0].y = sz + xy;
    rotation.rows[0].z = zx - sy;
    rotation.rows[1].x = xy - sz;
    rotation.rows[1].y = SHEN_FMA(cosine, 1.0f - yy, yy);
    rotation.rows[1].z = sx + yz;
    rotation.rows[2].x = sy + zx;
    rotation.rows[2].y = yz - sx;
    rotation.rows[2].z = SHEN_FMA(cosine, 1.0f - zz, zz);
    rotation.rows[0].w = rotation.rows[1].w = rotation.rows[2].w = rotation.rows[3].x = rotation.rows[3].y = rotation.rows[3].z = 0.0f;
    rotation.rows[3].w = 1.0f;
    Matrix4x4_Multiply(&rotation);
}

void VFCL_AlignCurrentMatrix(const Vector3 *from, const Vector3 *to) {
    float length;
    float cosine;
    Vector3 axis;
#if SHENMUE_IS_S1
    Vector3_OuterProduct(from, to, &axis);
    length = Vector3_NormalizeInPlace(&axis);
    cosine = Vector3_InnerProduct(from, to);
#else
    VFCL_CrossProduct(from, to, &axis);
    length = njUnitVector(&axis);
    cosine = njInnerProduct(from, to);
#endif
    if (length != 0.0f) {
        RotateAxisSinCos(&axis, length, cosine);
    } else if (0.0f > cosine) {
        {
    axis.x = from->y;
    axis.y = from->z;
    axis.z = from->x;
}
        RotateAxisSinCos(&axis, 0.0f, -1.0f);
    }
}

#endif
