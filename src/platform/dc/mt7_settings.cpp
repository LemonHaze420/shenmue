#include "platform/dc/mt7.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/matrix.hpp"
#include "platform/dc/ninja.hpp"
#include "s2/event_matrix_dc.hpp"
#include "s2/model_render_dc.hpp"
#include "s2/modifier_vertices_dc.hpp"

namespace shenmue { namespace dc { namespace sdk {

// @verified - d
void InitializeMT7Materials() {
    g_mt7LightingParameters.ambient = g_mt7AmbientIntensity;
    g_mt7PaletteData = 0;
    for (std::int32_t row = 0; row < static_cast<std::int32_t>(kMT7SpecularRows); ++row) {
        for (std::int32_t sample = 0; sample < static_cast<std::int32_t>(kMT7SpecularSamples); ++sample) {
            float value = static_cast<float>(sample) * 0.29289299249649048f;
            value /= 127.0f;
            value += 0.70710700750350952f;
            float result = 1.0f;
            g_mt7SpecularLookup[row][sample] = 0.0f;
            value *= value;
            value += value;
            value -= result;
            value *= value;
            if (row < 2) {
                g_mt7SpecularLookup[row][sample] = value;
            } else {
                for (std::int32_t exponent = 0; exponent < row; ++exponent)
                    result *= value;
                g_mt7SpecularLookup[row][sample] = result;
            }
        }
    }
}

// @verified - d
void ComposeMT7ScreenTransform() {
    matrix_stack::GetMatrixPairs(&g_mt7ScreenComposeMatrix);
    MultiplyMT7WorkMatrix(&g_mt7UnmirroredScreenTransform);
    matrix_stack::GetMatrixPairs(&g_mt7ScreenTransform);
    matrix_stack::LoadMatrixPairs(&g_mt7ScreenComposeMatrix);
}

// @verified - d
void SetMT7ReflectedDirection(const Vector3 *direction) {
    if (direction) {
        Vector3 negative;
        negative.x = -direction->x;
        negative.y = -direction->y;
        negative.z = -direction->z;
        Matrix4x4::Transform(negative, g_mt7ReflectedWorldDirection);
        g_mt7ReflectedDirection = &g_mt7ReflectedModelDirection;
    } else {
        g_mt7ReflectedDirection = 0;
    }
}

void DrawSingleLightMT7Mesh(void *mesh) {
    const std::uint32_t flags = reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->flags;
    if (g_mt7ReflectedDirection) {
        matrix_stack::Matrix4x4_Push(0);
        Matrix4x4::InvertRigidTransform();
        Matrix4x4::Transform(g_mt7ReflectedWorldDirection, *g_mt7ReflectedDirection);
        s2::PopCurrentMatrix(1);
        const float scale = g_graphicsState.modelScale;
        g_mt7ReflectedDirection->x /= scale;
        g_mt7ReflectedDirection->y /= scale;
        g_mt7ReflectedDirection->z /= scale;
    }
    if (!(flags & 2U))
        PrepareMT7SingleLight();
    matrix_stack::Matrix4x4_Push(0);
    MultiplyMT7WorkMatrix(&g_mt7ScreenTransform);
    SubmitSingleLightMT7Mesh(mesh);
}

// @verified - d
void DrawSingleLightMT7PrePassMesh(void *mesh) {
    if (!(reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->flags & 2U))
        PrepareMT7PrePassSingleLight();
    PrepareMT7PrePassProjection();
    SubmitSingleLightMT7Mesh(mesh);
}

void DrawSingleLightMT7MeshAlpha(void *mesh, float alpha) {
    if (g_mt7ReflectedDirection) {
        matrix_stack::Matrix4x4_Push(0);
        Matrix4x4::InvertRigidTransform();
        Matrix4x4::Transform(g_mt7ReflectedWorldDirection, *g_mt7ReflectedDirection);
        s2::PopCurrentMatrix(1);
        const float scale = g_graphicsState.modelScale;
        g_mt7ReflectedDirection->x /= scale;
        g_mt7ReflectedDirection->y /= scale;
        g_mt7ReflectedDirection->z /= scale;
    }
    if (!(reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->flags & 2U))
        PrepareMT7SingleLight();
    matrix_stack::Matrix4x4_Push(0);
    MultiplyMT7WorkMatrix(&g_mt7ScreenTransform);
    SubmitSingleLightMT7MeshAlpha(mesh, alpha);
}

// @verified - d
void DrawSingleLightMT7PrePassMeshAlpha(void *mesh, float alpha) {
    if (!(reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->flags & 2U))
        PrepareMT7PrePassSingleLight();
    PrepareMT7PrePassProjection();
    SubmitSingleLightMT7MeshAlpha(mesh, alpha);
}

// @verified - d
void SetMT7AmbientIntensity(float value) {
    g_mt7AmbientIntensity = value;
    g_mt7LightingParameters.ambient = value;
}

// @verified - d
void SetMT7ViewAxis(float x, float y, float z) {
    g_mt7ViewDirection.x = g_mt7SingleLightDirection.x + x;
    g_mt7ViewDirection.y = g_mt7SingleLightDirection.y + y;
    g_mt7ViewDirection.z = g_mt7SingleLightDirection.z + z;
    g_mt7ViewAxis.x = x;
    g_mt7ViewAxis.y = y;
    g_mt7ViewAxis.z = z;
}

// @verified - d
void SetMT7ViewAxis(const Vector3 *axis) {
    SetMT7ViewAxis(axis->x, axis->y, axis->z);
}

// @verified - d
void SetMT7SingleLightDirection(const Vector3 *direction) {
    SetMT7SingleLightDirection(direction->x, direction->y, direction->z);
}

// @verified - d
void SetMT7SingleLightDirection(float x, float y, float z) {
    g_mt7SingleLightDirection.x = x;
    g_mt7SingleLightDirection.y = y;
    g_mt7SingleLightDirection.z = z;
    g_mt7SingleLightDirection.w = z + 1.0f;
    g_mt7ViewDirection.x = x;
    g_mt7ViewDirection.y = y;
    g_mt7ViewDirection.z = g_mt7SingleLightDirection.w;
    g_mt7ViewAxis.x = 0.0f;
    g_mt7ViewAxis.y = 0.0f;
    g_mt7ViewAxis.z = 1.0f;
}

// @verified - d
void SetMT7MaterialChannels(float red, float green, float blue) {
    g_mt7DiffuseChannels.x = red;
    g_mt7DiffuseChannels.y = green;
    g_mt7DiffuseChannels.z = blue;
    reinterpret_cast<Vector3 &>(g_mt7SpecularChannels) = reinterpret_cast<const Vector3 &>(g_mt7DiffuseChannels);
}

// @verified - d
void SetMT7DiffuseChannels(float red, float green, float blue) {
    g_mt7DiffuseChannels.x = red;
    g_mt7DiffuseChannels.y = green;
    g_mt7DiffuseChannels.z = blue;
}

// @verified - d
void SetMT7SpecularChannels(float red, float green, float blue) {
    g_mt7SpecularChannels.x = red;
    g_mt7SpecularChannels.y = green;
    g_mt7SpecularChannels.z = blue;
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

// @verified - d
void PrepareMT7SingleLight() {
    Matrix4x4::AffineProjectionSwap();
    Matrix4x4::Transform(reinterpret_cast<const Vector3 &>(g_mt7SingleLightDirection), g_mt7LightingParameters.lightDirection);
    Matrix4x4::Transform(g_mt7ViewDirection, g_mt7LightingParameters.viewDirection);
    SetVectorLength(&g_mt7LightingParameters.viewDirection, &g_mt7LightingParameters.viewDirection, kMT7ViewDirectionLength);
    Matrix4x4::AffineProjectionSwap();
}

// @verified - d
void PrepareMT7PrePassSingleLight() {
    matrix_stack::SetActiveStack(matrix_stack::Temporary1);
    Matrix4x4::AffineProjectionSwap();
    Matrix4x4::Transform(g_mt7ViewAxis, g_mt7LightingParameters.viewDirection);
    Matrix4x4::AffineProjectionSwap();
    matrix_stack::SetActiveStack(matrix_stack::Primary);
    Matrix4x4::AffineProjectionSwap();
    Matrix4x4::Transform(reinterpret_cast<const Vector3 &>(g_mt7SingleLightDirection), g_mt7LightingParameters.lightDirection);
    g_mt7LightingParameters.viewDirection.x += g_mt7SingleLightDirection.x;
    g_mt7LightingParameters.viewDirection.y += g_mt7SingleLightDirection.y;
    g_mt7LightingParameters.viewDirection.z += g_mt7SingleLightDirection.z;
    Matrix4x4::Transform(g_mt7LightingParameters.viewDirection, g_mt7LightingParameters.viewDirection);
    SetVectorLength(&g_mt7LightingParameters.viewDirection, &g_mt7LightingParameters.viewDirection, kMT7ViewDirectionLength);
    Matrix4x4::AffineProjectionSwap();
}

} } } // namespace shenmue::dc::sdk

#endif
