#include "platform/dc/particle_renderer_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
#include "platform/dc/matrix_dc.h"
#include "platform/dc/ninja_dc.h"

#define PARTICLE_MATRIX_ALIGNED
#pragma section ALIGN32V
Vector4 g_particleProjectionScales = {0};
#pragma section ALIGN32

Matrix4x4 g_particleRenderMatrix PARTICLE_MATRIX_ALIGNED = {0};
Matrix4x4 g_particleCallbackMatrix PARTICLE_MATRIX_ALIGNED = {0};
Matrix4x4 g_particleFullMatrix[2] PARTICLE_MATRIX_ALIGNED = {0};
Matrix4x4 g_particleFullSecondMatrix[2] PARTICLE_MATRIX_ALIGNED = {0};
Matrix4x4 g_particleXyMatrix PARTICLE_MATRIX_ALIGNED = {0};
Matrix4x4 g_particleXyzMatrix PARTICLE_MATRIX_ALIGNED = {0};
Matrix4x4 g_particleCompactMatrix[2] PARTICLE_MATRIX_ALIGNED = {0};
Matrix4x4 g_particleCompactSecondMatrix[2] PARTICLE_MATRIX_ALIGNED = {0};
Matrix4x4 g_particleCompactXyMatrix PARTICLE_MATRIX_ALIGNED = {0};
Matrix4x4 g_particleCompactXyzMatrix PARTICLE_MATRIX_ALIGNED = {0};
#pragma section

void PrepareParticleTransform() {
    Matrix4x4_Push(&kParticleScreenMatrix);
    Matrix4x4_Multiply(g_matrixStack.entries[2].stack);
    njGetMatrix(&g_particleRenderMatrix);
    g_particleProjectionScales.x = g_particleRenderMatrix.rows[0].x;
    g_particleProjectionScales.y = g_particleRenderMatrix.rows[0].y;
    g_particleProjectionScales.z = g_particleRenderMatrix.rows[1].x;
    g_particleProjectionScales.w = g_particleRenderMatrix.rows[1].y;
    MultiplyPreviousMatrix();
}

void DiscardParticleMatrix(int32_t count) {
    int32_t index;
    if (count <= 0)
        count = 1;
    index = g_matrixStack.top.info.index;
    if (index < count)
        index = 0;
    else
        index -= count;
    g_matrixStack.top.info.index = (int16_t)(index);
    if (index < g_matrixStack.top.info.capacity)
        g_matrixStack.top.stack = g_matrixStack.top.base + index;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)))
const Matrix4x4 kParticleScreenMatrix = {
    {{320.0f, 0.0f, 0.0f, 0.0f}, {0.0f, -240.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -0.5f, 0.0f}, {320.0f, 240.0f, 0.5f, 1.0f}}};
#endif
