#if SHENMUE_DC_HOST
#include "platform/dc/host/math/host_math.hpp"
#endif
#include "platform/dc/mt7.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/matrix.hpp"
#include "s2/event_matrix_dc.hpp"

namespace shenmue {
namespace dc {
namespace sdk {

__attribute__((aligned(32))) Matrix4x4 g_mt7UnmirroredScreenTransform = {};
__attribute__((aligned(32))) Matrix4x4 g_mt7ViewportTransform = {};
__attribute__((aligned(32))) Matrix4x4 g_mt7ProjectionTransform = {};
Vector4 g_mt7ProjectionFrustumPlanes[4];
float g_mt7ProjectionOffsetX = 0.0f, g_mt7ProjectionOffsetY = 0.0f;
float g_mt7HorizontalClipCoefficient = 640.0f, g_mt7VerticalClipCoefficient = 640.0f;
float g_mt7HorizontalClipScale = 0.0f, g_mt7VerticalClipScale = 0.0f, g_mt7ProjectionExtent = 640.0f;
#if (!SHENMUE_S2_GCC295 || SHENMUE_DC_HOST)
std::int16_t g_mt7DisplayWidth = 0, g_mt7DisplayHeight = 0, g_mt7Supersampling = 0;
#endif
std::uint32_t g_mt7ExtendedPAL = 0, g_mt7PALHeightRatio = 0;
std::int32_t g_mt7FramebufferFormat = 0;
float g_mt7ViewportX = 0.0f, g_mt7ViewportY = 0.0f, g_mt7ViewportWidth = 0.0f, g_mt7ViewportHeight = 0.0f;

namespace {
extern "C" std::int32_t kmSetPixelClipping(std::int32_t left, std::int32_t top, std::int32_t right, std::int32_t bottom);
} // namespace

// @verified - d
void SetMT7PALHeightRatio(std::uint32_t ratio) {
    g_mt7PALHeightRatio = ratio;
}

// @verified - d
void SetMT7PixelClipping(float x, float y, float width, float height) {
    std::int32_t left = static_cast<std::int32_t>(x), top = static_cast<std::int32_t>(y);
    std::int32_t right = static_cast<std::int32_t>(x + width), bottom = static_cast<std::int32_t>(y + height);
    if (left < 0)
        left = 0;
    else if (left >= g_mt7DisplayWidth)
        left = g_mt7DisplayWidth;
    if (right < 0)
        right = 0;
    else if (right >= g_mt7DisplayWidth)
        right = g_mt7DisplayWidth;
    if (top < 0)
        top = 0;
    else if (top >= g_mt7DisplayHeight)
        top = g_mt7DisplayHeight;
    if (bottom < 0)
        bottom = 0;
    else if (bottom >= g_mt7DisplayHeight)
        bottom = g_mt7DisplayHeight;
    float scale = 1.0f;
    if (g_mt7ExtendedPAL == 1) {
        switch (g_mt7PALHeightRatio) {
        case 0:
            scale = 1.033f;
            break;
        case 1:
            scale = 1.066f;
            break;
        case 2:
            scale = 1.100f;
            break;
        case 3:
            scale = 1.133f;
            break;
        case 4:
            scale = 1.166f;
            break;
        }
        if (g_mt7FramebufferFormat == 4)
            kmSetPixelClipping(left, static_cast<std::int32_t>(top * scale), right, static_cast<std::int32_t>(bottom * scale));
        else
            kmSetPixelClipping(left, static_cast<std::int32_t>(top * scale), right - 1, static_cast<std::int32_t>((bottom - 1) * scale));
    } else if (g_mt7FramebufferFormat == 4) {
        kmSetPixelClipping(left, top, right, bottom);
    } else {
        kmSetPixelClipping(left, top, right - 1, bottom - 1);
    }
}

// @verified - d
void SetMT7Viewport(float x, float y, float width, float height) {
    float effectiveY = y, effectiveHeight = height;
#if SHENMUE_S2_GCC295
    if (g_display.supersampling && g_display.height * 2 <= 480) {
#else
    if (g_mt7Supersampling && g_mt7DisplayHeight * 2 <= 480) {
#endif
        effectiveY = y + y;
        effectiveHeight = height + height;
    }
    g_mt7ViewportX = x;
    g_mt7ViewportY = y;
    g_mt7ViewportWidth = width;
    g_mt7ViewportHeight = height;
    matrix_stack::g_projectionViewportOriginY = effectiveY;
    matrix_stack::g_projectionViewportHeight = effectiveHeight;
    if (g_mt7Supersampling) {
        matrix_stack::g_projectionViewportOriginX = x + x;
        matrix_stack::g_projectionViewportWidth = width + width;
    } else {
        matrix_stack::g_projectionViewportOriginX = x;
        matrix_stack::g_projectionViewportWidth = width;
    }
    g_mt7HorizontalClipScale = g_mt7HorizontalClipCoefficient * matrix_stack::g_projectionViewportWidth;
    g_mt7VerticalClipScale = g_mt7VerticalClipCoefficient * matrix_stack::g_projectionViewportHeight;
    if (g_mt7HorizontalClipScale > g_mt7VerticalClipScale)
        g_mt7ProjectionExtent = g_mt7HorizontalClipScale;
    else
        g_mt7ProjectionExtent = g_mt7VerticalClipScale;
    BuildMT7ViewportTransform(&g_mt7ViewportTransform);
    SetMT7PixelClipping(x, y, width, height);
}

// @verified - d
void BuildMT7ViewportTransform(Matrix4x4 *matrix) {
    matrix->rows[0].x = matrix_stack::g_projectionViewportWidth * 0.5f;
    matrix->rows[0].y = 0.0f;
    matrix->rows[0].z = 0.0f;
    matrix->rows[0].w = 0.0f;
    matrix->rows[1].x = 0.0f;
    matrix->rows[1].y = -matrix_stack::g_projectionViewportHeight * 0.5f;
    matrix->rows[1].z = 0.0f;
    matrix->rows[1].w = 0.0f;
    matrix->rows[2].x = 0.0f;
    matrix->rows[2].y = 0.0f;
    matrix->rows[2].z = -0.5f;
    matrix->rows[2].w = 0.0f;
    matrix->rows[3].x = matrix_stack::g_projectionViewportWidth * 0.5f + matrix_stack::g_projectionViewportOriginX;
#if SHENMUE_DC_HOST
    matrix->rows[3].y = host_math::Fmac(matrix_stack::g_projectionViewportHeight, 0.5f, matrix_stack::g_projectionViewportOriginY);
#else
    matrix->rows[3].y = matrix_stack::g_projectionViewportHeight * 0.5f + matrix_stack::g_projectionViewportOriginY;
#endif
    matrix->rows[3].z = 0.5f;
    matrix->rows[3].w = 1.0f;
}

// @verified - d
void ProjectMT7ViewportPoint(float x, float y, float z, float *screenX, float *screenY, float *inverseDepth) {
    matrix_stack::Matrix4x4_Push(&g_mt7ViewportTransform);
    Matrix4x4::MultiplyWithPrePassMatrix(&matrix_stack::g_worldToScreenMatrix);
    Vector3 point;
    Vector4 projected;
    point.x = x;
    point.y = y;
    point.z = z;
    matrix_stack::TransformPosition(&point, &projected);
    const float inverse = 1.0f / projected.w;
    *screenX = projected.x * inverse;
    *screenY = projected.y * inverse;
    *inverseDepth = inverse;
    s2::PopCurrentMatrix(1);
}

// @verified - d
void LoadMT7ViewportScreenMatrix() {
    matrix_stack::LoadMatrix(&g_mt7ViewportTransform);
    Matrix4x4::MultiplyWithPrePassMatrix(&matrix_stack::g_worldToScreenMatrix);
}

// @verified - d
void LoadMT7RasterMatrix(const Matrix4x4 *matrix) {
    LoadMT7RasterXmtrx(matrix);
}

// @verified - d
void RefreshMT7ScreenTransform() {
    matrix_stack::GetMatrixPairs(&g_mt7ProjectionTransform);
    LoadMT7RasterMatrix(&g_mt7ViewportTransform);
    MultiplyMT7ProjectionRows(&g_mt7ProjectionTransform);
    matrix_stack::GetMatrixPairs(&g_mt7ScreenTransform);
    matrix_stack::GetMatrixPairs(&g_mt7UnmirroredScreenTransform);
    matrix_stack::LoadMatrixPairs(&g_mt7ProjectionTransform);
}

void SetMT7Frustum(float left, float right, float bottom, float top, float nearClip, float farClip) {
    Matrix4x4 projection;
    float *element = &projection.rows[0].x;
    const float doubleNear = nearClip + nearClip;
    const float width = right - left;
    *element++ = doubleNear / width;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    const float height = top - bottom;
    *element++ = doubleNear / height;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = (right + left) / width;
    *element++ = (top + bottom) / height;
    *element++ = -(farClip + nearClip) / (farClip - nearClip);
    *element++ = -1.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = -2.0f * farClip * nearClip / (farClip - nearClip);
    *element = 0.0f;
    g_graphicsState.nearClip = nearClip;
    g_graphicsState.farClip = farClip;
    g_graphicsState.inverseNearClip = 1.0f / nearClip;
    g_mt7LightingParameters.nearClip = nearClip;
    g_mt7LightingParameters.negativeNearClip = -nearClip;
    g_mt7LightingParameters.farClip = farClip;
    g_mt7LightingParameters.inverseNearClip = g_graphicsState.inverseNearClip;
    Matrix4x4::MultiplyWithPrePassMatrix(&projection);
    RefreshMT7ScreenTransform();
}

void SetMT7ReversedFrustum(float left, float right, float bottom, float top, float nearClip, float farClip) {
    Matrix4x4 projection;
    float *element = &projection.rows[0].x;
    const float doubleNear = nearClip + nearClip;
    const float width = right - left;
    *element++ = doubleNear / width;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    const float height = top - bottom;
    *element++ = doubleNear / height;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = (right + left) / width;
    *element++ = (top + bottom) / height;
    *element++ = -(farClip + nearClip) / (farClip - nearClip);
    *element++ = 1.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = (farClip + farClip) * nearClip / (farClip - nearClip);
    *element = 0.0f;
    g_graphicsState.nearClip = nearClip;
    g_graphicsState.farClip = farClip;
    g_graphicsState.inverseNearClip = 1.0f / nearClip;
    g_mt7LightingParameters.nearClip = nearClip;
    g_mt7LightingParameters.negativeNearClip = -nearClip;
    g_mt7LightingParameters.farClip = farClip;
    g_mt7LightingParameters.inverseNearClip = g_graphicsState.inverseNearClip;
    Matrix4x4::MultiplyWithPrePassMatrix(&projection);
    RefreshMT7ScreenTransform();
}

// @verified - d
void SetMT7ProjectionOffset(float x, float y) {
    g_mt7ProjectionOffsetX = __builtin_fabsf(x);
    g_mt7ProjectionOffsetY = __builtin_fabsf(y);
    Matrix4x4::preTranslate(x, y, 0.0f);
}

void SetMT7Perspective(std::int32_t angle, float aspectScale, float nearClip, float farClip) {
    const float cotangent = 1.0f / TanFixed(angle >> 1);
    float horizontalSecant;
    if (g_mt7ProjectionOffsetX != 0.0f)
        horizontalSecant = 1.0f / CosFixed(ArcTanFixed(TanFixed(ArcTanFixed(aspectScale / cotangent)) * (g_mt7ProjectionOffsetX + 1.0f)));
    else
        horizontalSecant = 1.0f / CosFixed(ArcTanFixed(aspectScale / cotangent));
    float verticalSecant;
    if (g_mt7ProjectionOffsetY != 0.0f)
        verticalSecant = 1.0f / CosFixed(ArcTanFixed(TanFixed(angle >> 1) * (g_mt7ProjectionOffsetY + 1.0f)));
    else
        verticalSecant = 1.0f / CosFixed(angle >> 1);
    g_mt7ProjectionOffsetX = 0.0f;
    g_mt7ProjectionOffsetY = 0.0f;
    g_mt7HorizontalClipCoefficient = cotangent / aspectScale * 0.5f * horizontalSecant;
    g_mt7VerticalClipCoefficient = cotangent * 0.5f * verticalSecant;
    g_mt7HorizontalClipScale = g_mt7HorizontalClipCoefficient * matrix_stack::g_projectionViewportWidth;
    g_mt7VerticalClipScale = g_mt7VerticalClipCoefficient * matrix_stack::g_projectionViewportHeight;
    if (g_mt7HorizontalClipScale > g_mt7VerticalClipScale)
        g_mt7ProjectionExtent = g_mt7HorizontalClipScale;
    else
        g_mt7ProjectionExtent = g_mt7VerticalClipScale;

    const std::int32_t halfAngle = angle >> 1;
    const float horizontalAngle = static_cast<std::int32_t>(ArcTanFixed(TanFixed(halfAngle) * aspectScale));
    g_mt7ProjectionFrustumPlanes[0].y = g_mt7ProjectionFrustumPlanes[1].y = 0.0f;
    g_mt7ProjectionFrustumPlanes[2].x = g_mt7ProjectionFrustumPlanes[3].x = 0.0f;
    g_mt7ProjectionFrustumPlanes[0].x = CosFixed(horizontalAngle);
    g_mt7ProjectionFrustumPlanes[1].x = -g_mt7ProjectionFrustumPlanes[0].x;
    g_mt7ProjectionFrustumPlanes[0].z = g_mt7ProjectionFrustumPlanes[1].z = SinFixed(horizontalAngle);
    g_mt7ProjectionFrustumPlanes[2].y = CosFixed(halfAngle);
    g_mt7ProjectionFrustumPlanes[3].y = -g_mt7ProjectionFrustumPlanes[2].y;
    g_mt7ProjectionFrustumPlanes[2].z = g_mt7ProjectionFrustumPlanes[3].z = SinFixed(halfAngle);
    g_mt7ProjectionFrustumPlanes[0].w = g_mt7ProjectionFrustumPlanes[1].w = 0.0f;
    g_mt7ProjectionFrustumPlanes[2].w = g_mt7ProjectionFrustumPlanes[3].w = 0.0f;

    Matrix4x4 projection;
    float *element = &projection.rows[0].x;
    *element++ = cotangent / aspectScale;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = cotangent;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = (farClip + nearClip) / (nearClip - farClip);
    *element++ = -1.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = (farClip + farClip) * nearClip / (nearClip - farClip);
    *element = 0.0f;
    g_graphicsState.nearClip = nearClip;
    g_graphicsState.farClip = farClip;
    g_graphicsState.inverseNearClip = 1.0f / nearClip;
    g_mt7LightingParameters.nearClip = nearClip;
    g_mt7LightingParameters.negativeNearClip = -nearClip;
    g_mt7LightingParameters.farClip = farClip;
    g_mt7LightingParameters.inverseNearClip = g_graphicsState.inverseNearClip;
    Matrix4x4::MultiplyWithPrePassMatrix(&projection);
    RefreshMT7ScreenTransform();
}

void SetMT7HorizontalPerspective(std::int32_t angle, float aspectScale, float nearClip, float farClip) {
    const float cotangent = 1.0f / TanFixed(angle >> 1);
    float horizontalSecant;
    if (g_mt7ProjectionOffsetX != 0.0f)
        horizontalSecant = 1.0f / CosFixed(ArcTanFixed(TanFixed(angle >> 1) * (g_mt7ProjectionOffsetX + 1.0f)));
    else
        horizontalSecant = 1.0f / CosFixed(angle >> 1);
    float verticalSecant;
    if (g_mt7ProjectionOffsetY != 0.0f)
        verticalSecant = 1.0f / CosFixed(ArcTanFixed(TanFixed(ArcTanFixed(1.0f / (aspectScale * cotangent))) * (g_mt7ProjectionOffsetY + 1.0f)));
    else
        verticalSecant = 1.0f / CosFixed(ArcTanFixed(1.0f / (aspectScale * cotangent)));
    g_mt7ProjectionOffsetX = 0.0f;
    g_mt7ProjectionOffsetY = 0.0f;
    g_mt7HorizontalClipCoefficient = cotangent * 0.5f * horizontalSecant;
    g_mt7VerticalClipCoefficient = aspectScale * cotangent * 0.5f * verticalSecant;
    g_mt7HorizontalClipScale = g_mt7HorizontalClipCoefficient * matrix_stack::g_projectionViewportWidth;
    g_mt7VerticalClipScale = g_mt7VerticalClipCoefficient * matrix_stack::g_projectionViewportHeight;
    if (g_mt7HorizontalClipScale > g_mt7VerticalClipScale)
        g_mt7ProjectionExtent = g_mt7HorizontalClipScale;
    else
        g_mt7ProjectionExtent = g_mt7VerticalClipScale;

    const std::int32_t halfAngle = angle >> 1;
    const float verticalAngle = static_cast<std::int32_t>(ArcTanFixed(TanFixed(halfAngle) / aspectScale));
    g_mt7ProjectionFrustumPlanes[0].y = g_mt7ProjectionFrustumPlanes[1].y = 0.0f;
    g_mt7ProjectionFrustumPlanes[2].x = g_mt7ProjectionFrustumPlanes[3].x = 0.0f;
    g_mt7ProjectionFrustumPlanes[0].x = CosFixed(halfAngle);
    g_mt7ProjectionFrustumPlanes[1].x = -g_mt7ProjectionFrustumPlanes[0].x;
    g_mt7ProjectionFrustumPlanes[0].z = g_mt7ProjectionFrustumPlanes[1].z = SinFixed(halfAngle);
    g_mt7ProjectionFrustumPlanes[2].y = CosFixed(verticalAngle);
    g_mt7ProjectionFrustumPlanes[3].y = -g_mt7ProjectionFrustumPlanes[2].y;
    g_mt7ProjectionFrustumPlanes[2].z = g_mt7ProjectionFrustumPlanes[3].z = SinFixed(verticalAngle);
    g_mt7ProjectionFrustumPlanes[0].w = g_mt7ProjectionFrustumPlanes[1].w = 0.0f;
    g_mt7ProjectionFrustumPlanes[2].w = g_mt7ProjectionFrustumPlanes[3].w = 0.0f;

    Matrix4x4 projection;
    float *element = &projection.rows[0].x;
    *element++ = cotangent;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = aspectScale * cotangent;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = (farClip + nearClip) / (nearClip - farClip);
    *element++ = -1.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = (farClip + farClip) * nearClip / (nearClip - farClip);
    *element = 0.0f;
    g_graphicsState.nearClip = nearClip;
    g_graphicsState.farClip = farClip;
    g_graphicsState.inverseNearClip = 1.0f / nearClip;
    g_mt7LightingParameters.nearClip = nearClip;
    g_mt7LightingParameters.negativeNearClip = -nearClip;
    g_mt7LightingParameters.farClip = farClip;
    g_mt7LightingParameters.inverseNearClip = g_graphicsState.inverseNearClip;
    Matrix4x4::MultiplyWithPrePassMatrix(&projection);
    RefreshMT7ScreenTransform();
}

void SetMT7ReversedPerspective(std::int32_t angle, float aspectScale, float nearClip, float farClip) {
    const float cotangent = 1.0f / TanFixed(angle >> 1);
    float horizontalSecant;
    if (g_mt7ProjectionOffsetX != 0.0f)
        horizontalSecant = 1.0f / CosFixed(ArcTanFixed(TanFixed(ArcTanFixed(aspectScale / cotangent)) * (g_mt7ProjectionOffsetX + 1.0f)));
    else
        horizontalSecant = 1.0f / CosFixed(ArcTanFixed(aspectScale / cotangent));
    float verticalSecant;
    if (g_mt7ProjectionOffsetY != 0.0f)
        verticalSecant = 1.0f / CosFixed(ArcTanFixed(TanFixed(angle >> 1) * (g_mt7ProjectionOffsetY + 1.0f)));
    else
        verticalSecant = 1.0f / CosFixed(angle >> 1);
    g_mt7ProjectionOffsetX = 0.0f;
    g_mt7ProjectionOffsetY = 0.0f;
    g_mt7HorizontalClipCoefficient = cotangent / aspectScale * 0.5f * horizontalSecant;
    g_mt7VerticalClipCoefficient = cotangent * 0.5f * verticalSecant;
    g_mt7HorizontalClipScale = g_mt7HorizontalClipCoefficient * matrix_stack::g_projectionViewportWidth;
    g_mt7VerticalClipScale = g_mt7VerticalClipCoefficient * matrix_stack::g_projectionViewportHeight;
    if (g_mt7HorizontalClipScale > g_mt7VerticalClipScale)
        g_mt7ProjectionExtent = g_mt7HorizontalClipScale;
    else
        g_mt7ProjectionExtent = g_mt7VerticalClipScale;

    Matrix4x4 projection;
    float *element = &projection.rows[0].x;
    *element++ = cotangent / aspectScale;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = cotangent;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = (farClip + nearClip) / (nearClip - farClip);
    *element++ = 1.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = -2.0f * farClip * nearClip / (nearClip - farClip);
    *element = 0.0f;
    g_graphicsState.nearClip = nearClip;
    g_graphicsState.farClip = farClip;
    g_graphicsState.inverseNearClip = 1.0f / nearClip;
    g_mt7LightingParameters.nearClip = nearClip;
    g_mt7LightingParameters.negativeNearClip = -nearClip;
    g_mt7LightingParameters.farClip = farClip;
    g_mt7LightingParameters.inverseNearClip = g_graphicsState.inverseNearClip;
    Matrix4x4::MultiplyWithPrePassMatrix(&projection);
    RefreshMT7ScreenTransform();
}

void SetMT7ReversedHorizontalPerspective(std::int32_t angle, float aspectScale, float nearClip, float farClip) {
    const float cotangent = 1.0f / TanFixed(angle >> 1);
    float horizontalSecant;
    if (g_mt7ProjectionOffsetX != 0.0f)
        horizontalSecant = 1.0f / CosFixed(ArcTanFixed(TanFixed(angle >> 1) * (g_mt7ProjectionOffsetX + 1.0f)));
    else
        horizontalSecant = 1.0f / CosFixed(angle >> 1);
    float verticalSecant;
    if (g_mt7ProjectionOffsetY != 0.0f)
        verticalSecant = 1.0f / CosFixed(ArcTanFixed(TanFixed(ArcTanFixed(1.0f / (cotangent * aspectScale))) * (g_mt7ProjectionOffsetY + 1.0f)));
    else
        verticalSecant = 1.0f / CosFixed(ArcTanFixed(1.0f / (cotangent * aspectScale)));
    g_mt7ProjectionOffsetX = 0.0f;
    g_mt7ProjectionOffsetY = 0.0f;
    g_mt7HorizontalClipCoefficient = cotangent * 0.5f * horizontalSecant;
    g_mt7VerticalClipCoefficient = cotangent * aspectScale * 0.5f * verticalSecant;
    g_mt7HorizontalClipScale = g_mt7HorizontalClipCoefficient * matrix_stack::g_projectionViewportWidth;
    g_mt7VerticalClipScale = g_mt7VerticalClipCoefficient * matrix_stack::g_projectionViewportHeight;
    if (g_mt7HorizontalClipScale > g_mt7VerticalClipScale)
        g_mt7ProjectionExtent = g_mt7HorizontalClipScale;
    else
        g_mt7ProjectionExtent = g_mt7VerticalClipScale;

    Matrix4x4 projection;
    float *element = &projection.rows[0].x;
    *element++ = cotangent;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = cotangent * aspectScale;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = (farClip + nearClip) / (nearClip - farClip);
    *element++ = 1.0f;
    *element++ = 0.0f;
    *element++ = 0.0f;
    *element++ = -2.0f * farClip * nearClip / (nearClip - farClip);
    *element = 0.0f;
    g_graphicsState.nearClip = nearClip;
    g_graphicsState.farClip = farClip;
    g_graphicsState.inverseNearClip = 1.0f / nearClip;
    g_mt7LightingParameters.nearClip = nearClip;
    g_mt7LightingParameters.negativeNearClip = -nearClip;
    g_mt7LightingParameters.farClip = farClip;
    g_mt7LightingParameters.inverseNearClip = g_graphicsState.inverseNearClip;
    Matrix4x4::MultiplyWithPrePassMatrix(&projection);
    RefreshMT7ScreenTransform();
}

} // namespace sdk
} // namespace dc
} // namespace shenmue

#endif
