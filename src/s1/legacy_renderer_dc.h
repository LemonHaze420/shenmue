#if !defined(__cplusplus) && !defined(SHENMUE_S1_LEGACY_RENDERER_HPP)
#define SHENMUE_S1_LEGACY_RENDERER_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include <stddef.h>

struct RendererProjectionStatePrefix {
    SHEN_BYTE retained00[0x0c];
    float negativeNearClip;
    SHEN_BYTE retained10[0x10];
    float inverseNearClip;
    float nearClip;
    float farClip;
};





extern RendererProjectionStatePrefix g_rendererProjectionState;
extern SHEN_ARRAY(Vector4, 4, g_projectionFrustumPlanes);
extern float g_projectionSphereScaleX;
extern float g_projectionSphereScaleY;
extern float g_projectionMaximumPixelScale;
extern float g_projectionPixelScaleX;
extern float g_projectionPixelScaleY;
#if SHENMUE_IS_S1
#define g_tempNearClip g_modelPacketState.nearClip
#define g_tempFarClip g_modelPacketState.farClip
#define g_tempExtentNearClip g_modelPacketState.inverseNearClip
#else
extern float g_tempNearClip;
extern float g_tempFarClip;
extern float g_tempExtentNearClip;
#endif
void Matrix4x4_SetupCameraProjectionMatrix(int32_t pitch, float aspectRatio, float nearClip, float farClip);

#endif

#endif
