#include "api/render_dc.h"

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/legacy_renderer_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#if SHENMUE_IS_S1
#include "platform/dc/model_packets_dc.h"
#endif

RendererProjectionStatePrefix g_rendererProjectionState = SHEN_ZERO;
SHEN_ARRAY(Vector4, 4, g_projectionFrustumPlanes) = SHEN_ZERO;
float g_projectionSphereScaleX = 0.0f;
float g_projectionSphereScaleY = 0.0f;
float g_projectionMaximumPixelScale = 0.0f;
float g_projectionPixelScaleX = 0.0f;
float g_projectionPixelScaleY = 0.0f;
#if SHENMUE_IS_S1
#else
float g_tempNearClip = 0.0f;
float g_tempFarClip = 0.0f;
float g_tempExtentNearClip = 0.0f;
#endif

void Matrix4x4_SetupCameraProjectionMatrix(int32_t pitch, float aspectRatio, float nearClip, float farClip) {
    float frustumHorizontalHalfAngle;
    float horizontalCosine;
    float horizontalSine;
    float verticalCosine;
    float verticalSine;
    float depth;
    const int32_t halfPitch = pitch >> 1;
    register const float scaleY = 1.0f / TanFixed(halfPitch);
    const int32_t horizontalHalfAngle = ((int32_t)(ArcTanFixed(aspectRatio / scaleY)));
    const float inverseHorizontalCosine = 1.0f / CosFixed(horizontalHalfAngle);
    const float inverseVerticalCosine = 1.0f / CosFixed(halfPitch);
    const float scaleX = scaleY / aspectRatio;
    g_projectionSphereScaleX = (scaleX * inverseHorizontalCosine) * 0.5f;
    g_projectionSphereScaleY = (scaleY * inverseVerticalCosine) * 0.5f;
    g_projectionPixelScaleX = g_projectionViewportWidth * g_projectionSphereScaleX;
    g_projectionPixelScaleY = g_projectionViewportHeight * g_projectionSphereScaleY;
    g_projectionMaximumPixelScale = g_projectionPixelScaleX > g_projectionPixelScaleY ? g_projectionPixelScaleX : g_projectionPixelScaleY;
    frustumHorizontalHalfAngle = (float)(int32_t)ArcTanFixed(TanFixed(halfPitch) * aspectRatio);
    g_projectionFrustumPlanes[1].y = 0.0f;
    g_projectionFrustumPlanes[0].y = 0.0f;
    g_projectionFrustumPlanes[3].x = 0.0f;
    g_projectionFrustumPlanes[2].x = 0.0f;
    horizontalCosine = CosFixed((int32_t)frustumHorizontalHalfAngle);
    g_projectionFrustumPlanes[0].x = horizontalCosine;
    g_projectionFrustumPlanes[1].x = -horizontalCosine;
    horizontalSine = SinFixed((int32_t)frustumHorizontalHalfAngle);
    g_projectionFrustumPlanes[1].z = horizontalSine;
    g_projectionFrustumPlanes[0].z = horizontalSine;
    verticalCosine = CosFixed(halfPitch);
    g_projectionFrustumPlanes[2].y = verticalCosine;
    g_projectionFrustumPlanes[3].y = -verticalCosine;
    verticalSine = SinFixed(halfPitch);
    g_projectionFrustumPlanes[3].z = verticalSine;
    g_projectionFrustumPlanes[2].z = verticalSine;
    g_projectionFrustumPlanes[1].w = 0.0f;
    g_projectionFrustumPlanes[0].w = 0.0f;
    g_projectionFrustumPlanes[3].w = 0.0f;
    g_projectionFrustumPlanes[2].w = 0.0f;
    depth = nearClip - farClip;
    {
    Matrix4x4 projection;
    projection.rows[0].x = scaleX;
    projection.rows[0].y = 0.0f;
    projection.rows[0].z = 0.0f;
    projection.rows[0].w = 0.0f;
    projection.rows[1].x = 0.0f;
    projection.rows[1].y = scaleY;
    projection.rows[1].z = 0.0f;
    projection.rows[1].w = 0.0f;
    projection.rows[2].x = 0.0f;
    projection.rows[2].y = 0.0f;
    projection.rows[2].z = (nearClip + farClip) / depth;
    projection.rows[2].w = -1.0f;
    projection.rows[3].x = 0.0f;
    projection.rows[3].y = 0.0f;
    projection.rows[3].z = ((nearClip * farClip) * 2.0f) / depth;
    projection.rows[3].w = 0.0f;
    g_tempNearClip = nearClip;
    g_tempFarClip = farClip;
    g_tempExtentNearClip = 1.0f / nearClip;
    g_rendererProjectionState.nearClip = nearClip;
    g_rendererProjectionState.negativeNearClip = -nearClip;
    g_rendererProjectionState.farClip = farClip;
    g_rendererProjectionState.inverseNearClip = g_tempExtentNearClip;
    MATRIX_CALL(Multiply)(&projection);
}
}

#endif
