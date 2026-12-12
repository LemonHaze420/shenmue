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
extern Matrix4x4 g_worldToScreenMatrix;
extern float g_projectionViewportWidth;
extern float g_projectionViewportHeight;
extern float g_projectionViewportOriginY;
extern float g_projectionViewportOriginX;

void ProjectWorldPointToScreen(const Vector3 *input, Vector2 *output) {
    Matrix4x4_Push(&g_worldToScreenMatrix);
    {
    Vector4 projected;
    TransformPosition(input, &projected);
    {
    const float inverse = 1.0f / projected.w;
    projected.x *= inverse;
    projected.y *= inverse;
    {
    const float x = (projected.x + 1.0f) * g_projectionViewportWidth;
    const float half = 0.5f;
    float value = g_projectionViewportOriginX;
    value = SHENMUE_MATRIX_FMA(half, x, value);
    output->x = value;
    {
    const float y = (-projected.y + 1.0f) * g_projectionViewportHeight;
    value = g_projectionViewportOriginY;
    value = SHENMUE_MATRIX_FMA(half, y, value);
    output->y = value;
    CX1_MATRIX_METHOD(Pop)(1);
}
}
}
}
}

#undef SHENMUE_MATRIX_NULL
#undef SHENMUE_MATRIX_FMA
#undef CX1_MATRIX_METHOD
#undef SHEN_REF
#undef SHEN_ADDRESS
