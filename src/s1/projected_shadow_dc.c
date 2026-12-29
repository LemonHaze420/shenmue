#include "shenmue_dc.h"
#include "s1/shadow_volume_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/startup_assets_dc.h"
#include <umachine.h>


void *GetShadowMeshData() {
    return g_shadowMeshData;
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
Matrix4x4 g_shadowProjectionScratch = SHEN_ZERO;

void ApplyPlanarShadowProjection(const ShadowPlane *plane, const Vector3 *offset) {
    float inverse;
    float distance;
    float translation;
    float negativeInverse;
    float z;
    float y;
    float x;
    Matrix4x4 projection;
    float denominator;
    float left[4];
    float right[4];
    left[0] = offset->x;
    left[1] = offset->y;
    left[2] = offset->z;
    left[3] = 0.0f;
    right[0] = plane->normal.x;
    right[1] = plane->normal.y;
    right[2] = plane->normal.z;
    right[3] = 0.0f;
    denominator = fipr(left, right);
    inverse = 1.0f / denominator;
    left[0] = plane->point.x;
    left[1] = plane->point.y;
    left[2] = plane->point.z;
    left[3] = 0.0f;
    distance = fipr(left, right);
    translation = distance * inverse;
    g_shadowProjectionScratch.rows[3].x = offset->x * translation;
    g_shadowProjectionScratch.rows[3].y = offset->y * translation;
    g_shadowProjectionScratch.rows[3].z = offset->z * translation;
    g_shadowProjectionScratch.rows[3].w = 1.0f;
    negativeInverse = -inverse;
    z = plane->normal.z * negativeInverse;
    g_shadowProjectionScratch.rows[2].x = offset->x * z;
    g_shadowProjectionScratch.rows[2].y = offset->y * z;
    g_shadowProjectionScratch.rows[2].z = offset->z * z + 1.0f;
    g_shadowProjectionScratch.rows[2].w = 0.0f;
    y = plane->normal.y * negativeInverse;
    g_shadowProjectionScratch.rows[1].x = offset->x * y;
    g_shadowProjectionScratch.rows[1].y = offset->y * y + 1.0f;
    g_shadowProjectionScratch.rows[1].z = offset->z * y;
    g_shadowProjectionScratch.rows[1].w = 0.0f;
    x = plane->normal.x * negativeInverse;
    projection = g_shadowProjectionScratch;
    projection.rows[0].x = offset->x * x + 1.0f;
    projection.rows[0].y = offset->y * x;
    projection.rows[0].z = offset->z * x;
    projection.rows[0].w = 0.0f;
    MATRIX_CALL(Multiply)(&projection);
    Matrix4x4_preTranslate(offset->x, offset->y, offset->z);
}
#endif

#endif
