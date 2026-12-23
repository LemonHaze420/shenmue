#include "s2/modifier_volume_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/matrix.hpp"
#include "platform/dc/mt7.hpp"
#include "platform/dc/ninja.hpp"
#include "platform/dc/sdk.hpp"

namespace shenmue {
namespace s2 {

// @verified - d
void ProjectFireFftPoint(const Vector3 &point, Vector3 &output) {
    Vector4 position;
    matrix_stack::TransformPosition(&point, &position);
    const float inverse = 1.0f / position.w;
    output.x = position.x * inverse;
    output.y = position.y * inverse;
    output.z = inverse;
}

// @verified - d
void PrepareShadowVolumeProjection() {
    ApplyShadowVolumeProjection(matrix_stack::g_matrixStack.entries[2].stack, &dc::sdk::g_mt7ViewportTransform);
}

void PrepareStackedShadowVolumeProjection() {
    matrix_stack::Matrix4x4_Push(&dc::sdk::g_mt7ViewportTransform);
    Matrix4x4::MultiplyWithPrePassMatrix(matrix_stack::g_matrixStack.entries[2].stack);
    Matrix4x4::MultiplyWithPrePassMatrix(matrix_stack::g_matrixStack.entries[1].stack);
    matrix_stack::MultiplyPreviousMatrix();
    matrix_stack::DiscardMatrices(1);
}

} // namespace s2
} // namespace shenmue

#endif
