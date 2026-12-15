#include "platform/dc/mt7.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/matrix.hpp"
#include "s2/event_matrix_dc.hpp"
#include "s2/model_render_dc.hpp"
#include "s2/modifier_vertices_dc.hpp"

namespace shenmue { namespace dc { namespace sdk {

MT7LightingParameters g_mt7LightingParameters = {};
__attribute__((aligned(32))) Matrix4x4 g_mt7ScreenTransform = {};
Vector4 g_mt7SingleLightDirection = {SHEN_FIELD(x) 1.0f, SHEN_FIELD(y) 0.0f, SHEN_FIELD(z) 0.0f, SHEN_FIELD(w) 1.0f};
Vector3 g_mt7ViewDirection = (Vector3){SHEN_FIELD(x) 0.0f, SHEN_FIELD(y) 0.0f, SHEN_FIELD(z) 1.0f};
Vector3 g_mt7ViewAxis = (Vector3){SHEN_FIELD(x) 0.0f, SHEN_FIELD(y) 0.0f, SHEN_FIELD(z) 1.0f};
Vector3 g_mt7ReflectedWorldDirection = {}, g_mt7ReflectedModelDirection = {};
Vector3 *g_mt7ReflectedDirection = 0;
std::int32_t g_mt7AlternateLighting = 0;

// @verified - d
void SetMT7SingleLightDirection(float x, float y, float z) {
    g_mt7SingleLightDirection.x = x;
    g_mt7SingleLightDirection.y = y;
    g_mt7SingleLightDirection.z = z;
    z += 1.0f;
    g_mt7SingleLightDirection.w = z;
    g_mt7ViewDirection = (Vector3){SHEN_FIELD(x) x, SHEN_FIELD(y) y, SHEN_FIELD(z) z};
    g_mt7ViewAxis = (Vector3){SHEN_FIELD(x) 0.0f, SHEN_FIELD(y) 0.0f, SHEN_FIELD(z) 1.0f};
}

// @verified - d
void SetMT7SingleLightDirection(const Vector3 *direction) {
    SetMT7SingleLightDirection(direction->x, direction->y, direction->z);
}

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

// @verified - d
std::uint32_t PrepareMT7Mesh(void *mesh, const void *textures) {
    std::uint32_t *material = 0;
    std::uint32_t result = 0;
    do {
        result |= PrepareMT7MeshMaterial(mesh, textures, material, &material, 1);
    } while (material);
    return result;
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
void PrepareMT7Projection() {
    matrix_stack::Matrix4x4_Push(0);
    MultiplyMT7WorkMatrix(&g_mt7ScreenTransform);
}

// @verified - d
void SubmitSingleLightMT7Mesh(void *mesh) {
    const s2::MT7MeshHeader *const header = reinterpret_cast<const s2::MT7MeshHeader *>(mesh);
    if (header->state == 0 || header->state == 1)
        ExecuteSingleLightMT7Packets(mesh, &g_mt7LightingParameters);
    Matrix4x4::Pop(1);
}

// @verified - d
void SubmitSingleLightMT7MeshAlpha(void *mesh, float alpha) {
    const s2::MT7MeshHeader *const header = reinterpret_cast<const s2::MT7MeshHeader *>(mesh);
    if (header->state == 0 || header->state == 1)
        ExecuteSingleLightMT7PacketsAlpha(mesh, &g_mt7LightingParameters, alpha);
    Matrix4x4::Pop(1);
}

// @verified - d
void SubmitLitMT7Mesh(void *mesh) {
    if (reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->state >= 0) {
        if (!g_mt7AlternateLighting)
            ExecuteLitMT7Packets(mesh, &g_mt7LightingParameters);
        else
            ExecuteAlternateLitMT7Packets(mesh, &g_mt7LightingParameters);
    }
    Matrix4x4::Pop(1);
}

void SubmitLitMT7MeshAlpha(void *mesh, float alpha) {
    *reinterpret_cast<volatile std::uint32_t *>(kStoreQueueAddressControl0) = 0x0c;
    *reinterpret_cast<volatile std::uint32_t *>(kStoreQueueAddressControl1) = 0x0c;
    if (reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->state >= 0) {
        if (!g_mt7AlternateLighting)
            ExecuteLitMT7PacketsAlpha(mesh, &g_mt7LightingParameters, alpha);
        else
            ExecuteAlternateLitMT7PacketsAlpha(mesh, &g_mt7LightingParameters, alpha);
    }
    Matrix4x4::Pop(1);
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
void DrawLitMT7Mesh(void *mesh) {
    if (reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->flags & 0x10U)
        PrepareMT7SingleLight();
    TransformLightRecords();
    PrepareMT7Projection();
    SubmitLitMT7Mesh(mesh);
}

// @verified - d
void DrawLitMT7MeshAlpha(void *mesh, float alpha) {
    if (reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->flags & 0x10U)
        PrepareMT7SingleLight();
    TransformLightRecords();
    PrepareMT7Projection();
    SubmitLitMT7MeshAlpha(mesh, alpha);
}

} } } // namespace shenmue::dc::sdk

#endif
