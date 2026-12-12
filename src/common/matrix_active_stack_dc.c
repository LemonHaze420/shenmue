#include "common/matrix_stack_dc.h"


#define CX1_MATRIX_METHOD(name) Matrix4x4_##name
void Matrix4x4_Multiply(const Matrix4x4 *matrix);
#define SHEN_REF(type) type *
#define SHEN_ADDRESS(value) value
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <umachine.h>
#include <mathf.h>

#define SHENMUE_MATRIX_NULL 0
#define SHENMUE_MATRIX_FMA(a, b, c) ((a) * (b) + (c))

void SetActiveStack(MatrixStackType type) {
    GetMatrix(SHENMUE_MATRIX_NULL);
    {
    const uintptr_t table = (uintptr_t)(&g_matrixStack);
    const int32_t previous = (int8_t)(g_CurrentMatrixStackIdx * sizeof(MatrixStackEntry));
    *(MatrixStackEntry *)(table + previous) = g_matrixStack.top;
    g_CurrentMatrixStackIdx = (uint8_t)(type);
    {
    const int32_t selected = (int8_t)(g_CurrentMatrixStackIdx * sizeof(MatrixStackEntry));
    g_matrixStack.top = *(const MatrixStackEntry *)(table + selected);
    LoadMatrix(g_matrixStack.top.stack);
}
}
}

void UpdateWorldToScreenMatrix() {
    Matrix4x4_Push(g_matrixStack.entries[2].stack);
    MultiplyPreviousMatrix();
    GetMatrix(&g_worldToScreenMatrix);
    CX1_MATRIX_METHOD(Pop)(1);
}
