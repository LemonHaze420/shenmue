#include "platform/dc/mt7.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/matrix.hpp"
#include "s2/event_matrix_dc.hpp"
#include "s2/model_dc.hpp"

namespace shenmue {
namespace dc {
namespace sdk {

// @verified - d
void SetMT7AmbientIntensity(float value) {
    g_mt7AmbientIntensity = value;
    g_mt7LightingParameters.ambient = value;
}

// @verified - d
void SetMT7MaterialBlendMode(std::uint32_t source, std::uint32_t destination) {
    g_mt7AlphaBlendMask = ((~source & 7U) << 5U) + ((~destination & 7U) << 2U);
}

// @verified - d
void SetMT7VertexColourType(std::int32_t type) {
    if (!type)
        g_mt7VertexColourCallback = 0;
    else if (type == 1)
        g_mt7VertexColourCallback = ProcessMT7FloatVertexColours;
    else if (type == 2)
        g_mt7VertexColourCallback = ProcessMT7PackedVertexColours;
}

void SnapshotMT7VertexBufferPointers() {
    g_vertexBufferBaselines[0] = g_sdkVertexBufferPointers[0];
    g_vertexBufferBaselines[1] = g_sdkVertexBufferPointers[1];
    g_vertexBufferBaselines[2] = g_sdkVertexBufferPointers[2];
    g_vertexBufferBaselines[3] = g_sdkVertexBufferPointers[3];
}

void GetMT7VertexBufferUsage(std::uint32_t *opaque, std::uint32_t *opaqueModifier, std::uint32_t *translucent, std::uint32_t *translucentModifier) {
    *opaque = g_sdkVertexBufferPointers[0] - g_vertexBufferBaselines[0];
    *opaqueModifier = g_sdkVertexBufferPointers[1] - g_vertexBufferBaselines[1];
    *translucent = g_sdkVertexBufferPointers[2] - g_vertexBufferBaselines[2];
    *translucentModifier = g_sdkVertexBufferPointers[3] - g_vertexBufferBaselines[3];
}

std::int32_t IsMT7MeshOnScreen(const s2::MT7MeshHeader *mesh) {
    const float radius = mesh->radius * g_graphicsState.modelScale;
    Vector3 position;
    matrix_stack::Matrix4x4_Push(0);
    MultiplyMT7WorkMatrix(&g_mt7ScreenTransform);
    Matrix4x4::TransformPoint(mesh->centre, position);
    s2::PopCurrentMatrix(1);
    if (g_mt7LightingParameters.nearClip > position.x + radius)
        return 0;
    position.y -= matrix_stack::g_projectionViewportOriginX * position.x;
    const float horizontalExtent = radius * g_mt7HorizontalClipScale;
    if (!(position.y > -horizontalExtent))
        return 0;
    position.z -= matrix_stack::g_projectionViewportOriginY * position.x;
    const float verticalExtent = radius * g_mt7HorizontalClipScale;
    if (!(position.z > -verticalExtent))
        return 0;
    if (!(matrix_stack::g_projectionViewportWidth * position.x + horizontalExtent > position.y))
        return 0;
    if (!(matrix_stack::g_projectionViewportHeight * position.x + verticalExtent > position.z))
        return 0;
    return 1;
}

std::int32_t IsMT7MeshInFrustum(const s2::MT7MeshHeader *mesh) {
    const float radius = mesh->radius * g_graphicsState.modelScale;
    Vector3 position;
    matrix_stack::Matrix4x4_Push(0);
    MultiplyMT7WorkMatrix(&g_mt7ScreenTransform);
    Matrix4x4::TransformPoint(mesh->centre, position);
    s2::PopCurrentMatrix(1);
    if (g_mt7LightingParameters.nearClip > position.x + radius)
        return 0;
    if (g_mt7LightingParameters.farClip < position.x - radius)
        return 0;
    const float horizontalExtent = radius * g_mt7HorizontalClipScale;
    if (!(-horizontalExtent < position.y))
        return 0;
    const float verticalExtent = radius * g_mt7HorizontalClipScale;
    if (!(-verticalExtent < position.z))
        return 0;
    if (!(matrix_stack::g_projectionViewportWidth * position.x + horizontalExtent > position.y))
        return 0;
    if (!(matrix_stack::g_projectionViewportHeight * position.x + verticalExtent > position.z))
        return 0;
    return 1;
}

std::uint32_t GetMT7MeshTrailer(const s2::MT7MeshHeader *mesh) {
    if (mesh->state < 0 || !reinterpret_cast<const s2::MT7MeshMaterialCommand *>(mesh + 1)->flags)
        return 0;
    const std::byte *command = reinterpret_cast<const std::byte *>(mesh + 1);
    do {
        const s2::MT7MeshMaterialCommand *current = reinterpret_cast<const s2::MT7MeshMaterialCommand *>(command);
        command += sizeof(s2::MT7MeshMaterialCommand);
        command += current->vertexBytes;
    } while (reinterpret_cast<const s2::MT7MeshMaterialCommand *>(command)->flags);
    return reinterpret_cast<const std::uint32_t *>(command)[1];
}

} // namespace sdk
} // namespace dc
} // namespace shenmue

#endif
