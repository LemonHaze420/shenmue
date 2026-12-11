#if !defined(__cplusplus) && !defined(SHENMUE_COMMON_MATRIX_STACK_HPP)
#define SHENMUE_COMMON_MATRIX_STACK_HPP
#include "shenmue_dc.h"
#include "common/math_dc.h"

#include <stdbool.h>
typedef uint8_t MatrixStackType;
enum MatrixStackValue {
    Current = 0,
    Primary = 1,
    Temporary1 = 2,
    Temporary2 = 3,
    MatrixStackValue_EnumEnd
};

struct MatrixStackInfo {
    int16_t index;
    int16_t capacity;
};

struct MatrixStackEntry {
    MatrixStackInfo info;
    Matrix4x4 *base;
    Matrix4x4 *stack;
};

struct MatrixStackTable {
    MatrixStackEntry top;
    MatrixStackEntry entries[3];
};

struct TemporaryMatrixStacks {
    Matrix4x4 temporary1[3];
    Matrix4x4 temporary2[3];
};

typedef char MatrixStackTypeSizeCheck[sizeof(MatrixStackType) == 1 ? 1 : -1];
typedef char MatrixStackEntrySizeCheck[sizeof(MatrixStackEntry) == 0x0c ? 1 : -1];
typedef char MatrixStackTableSizeCheck[sizeof(MatrixStackTable) == 0x30 ? 1 : -1];
typedef char TemporaryMatrixStacksSizeCheck[sizeof(TemporaryMatrixStacks) == 0x180 ? 1 : -1];

extern MatrixStackTable g_matrixStack;
extern TemporaryMatrixStacks g_temporaryMatrixStacks;
extern uint8_t g_CurrentMatrixStackIdx;
Matrix4x4 *MatrixStack_InitStackTableEntries(MatrixStackEntry *entry, Matrix4x4 *memory, int32_t capacity);
Matrix4x4 *MatrixStack_InitTransformMatrixStack(Matrix4x4 *memory, int32_t size);
void SetActiveStack(MatrixStackType type);
void SetupStack();
bool Matrix4x4_Push(const Matrix4x4 *transform);
Vector3 *ComputeEulerAnglesFromVector(const Matrix4x4 *matrix, Vector3 *output);
Vector4 *PerformPerspectiveProjectionTransform(const Matrix4x4 *matrix, Vector4 *output, const Vector3 *input);
Matrix4x4 *createTransformedMatrix(const Matrix4x4 *source, Matrix4x4 *output);
Matrix4x4 *RotateMatrixByAngles(Matrix4x4 *output, float x, float y, float z);
Matrix4x4 *ComputeRotationMatrixFromVectorAndAngle(Matrix4x4 *output, const Vector3 *axis, float angle);
Matrix4x4 *ComputeRotationMatrixFromVectors(Matrix4x4 *output, const Vector3 *from, const Vector3 *to);
Matrix4x4 *ComputeLookAtViewMatrix(Matrix4x4 *output, const Vector3 *eye, const Vector3 *target, const Vector3 *up);
Vector4 *RotationMatrixToQuaternion(const Matrix4x4 *matrix, Vector4 *output);
void CalcCameraTransform(const Vector4 *eye, const Vector4 *target, int16_t zAngle);

#endif
