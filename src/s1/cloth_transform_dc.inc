#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/came_dc.h"
#include <mathf.h>

static const Matrix4x4 kClothBindTransform = {{{-1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.999365f, 0.035634f, 0.0f}, {0.0f, 0.035634f, -0.999365f, 0.0f},
#if defined(SHENMUE_S1_SHC)
    {6.8f, 1.1124f, 4.6f, 1.0f}}};
#elif SHENMUE_IS_S1
    {6.79999971f, 1.11239994f, 4.59999990f, 1.0f}}};
#else
    {6.80000019f, 1.11240005f, 4.59999990f, 1.0f}}};
#endif

#if defined(SHENMUE_S1_SHC)
#pragma inline(TransformVertices)
static void TransformVertices(ClothVertex *vertices, int32_t count) {
    Vector3 point;
    int32_t index;
    for (index = 0; index < count; ++index, ++vertices) {
        Matrix4x4_TransformPoint(&vertices->position, &point);
        vertices->position.x = point.x;
        vertices->position.y = point.y;
        vertices->position.z = point.z;
        Matrix4x4_TransformPoint(&vertices->normal, &point);
        vertices->normal.x = point.x;
        vertices->normal.y = point.y;
        vertices->normal.z = point.z;
    }
}
#else
static void TransformVertices(ClothVertex *vertices, int32_t count) {
    int32_t index;
    for (index = 0; index < count; ++index) {
        Vector3 position;
        njCalcPoint(nullptr, &vertices[index].position, &position);
        vertices[index].position = position;
        njCalcPoint(nullptr, &vertices[index].normal, &position);
        vertices[index].normal = position;
    }
}
#endif

#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_EU)
void CLMD_TransformBindVertices(register ClothVertex *vertices, register int32_t count) {
    Matrix4x4_Push(nullptr);
    LoadMatrix(&kClothBindTransform);
    TransformVertices(vertices, count);
    MATRIX_CALL(Pop)(1);
}
#endif

void CLMD_TransformWorldVertices(register ClothVertex *vertices, register int32_t count) {
    Matrix4x4 current;
    Matrix4x4 view;
    GetMatrix(&current);
    CAME_CopyViewMatrix(&view);
    Matrix4x4_Push(nullptr);
    LoadMatrix(&view);
    Matrix4x4_Invert(nullptr);
    MATRIX_CALL(Multiply)(&current);
    TransformVertices(vertices, count);
    MATRIX_CALL(Pop)(1);
}

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
void CLMD_TransformBindVertices(register ClothVertex *vertices, register int32_t count) {
    Matrix4x4_Push(nullptr);
    LoadMatrix(&kClothBindTransform);
    TransformVertices(vertices, count);
    MATRIX_CALL(Pop)(1);
}
#endif

void CLMD_TransformLocalVertices(register ClothVertex *vertices, register int32_t count) {
    Matrix4x4 view;
    Matrix4x4_Push(nullptr);

    CAME_CopyViewMatrix(&view);
    Matrix4x4_Invert(nullptr);
    MATRIX_CALL(Multiply)(&view);
    TransformVertices(vertices, count);
    MATRIX_CALL(Pop)(1);
}
