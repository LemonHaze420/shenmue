#if SHENMUE_DC_HOST
#include "platform/dc/host/math/host_math.hpp"
#endif
#include "platform/dc/mt7.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/matrix.hpp"
#include "platform/dc/ninja.hpp"
#include "s2/event_matrix_dc.hpp"
#include "s2/model_render_dc.hpp"
#include "s2/modifier_vertices_dc.hpp"

namespace shenmue { namespace dc { namespace sdk {

MT7LightingParameters g_mt7LightingParameters = {};
__attribute__((aligned(32))) Matrix4x4 g_mt7ScreenTransform = {};
Matrix4x4 g_mt7ScreenComposeMatrix = {};
Vector4 g_mt7SingleLightDirection = {SHEN_FIELD(x) 1.0f, SHEN_FIELD(y) 0.0f, SHEN_FIELD(z) 0.0f, SHEN_FIELD(w) 1.0f};
Vector3 g_mt7ViewDirection = (Vector3){SHEN_FIELD(x) 0.0f, SHEN_FIELD(y) 0.0f, SHEN_FIELD(z) 1.0f};
Vector3 g_mt7ViewAxis = (Vector3){SHEN_FIELD(x) 0.0f, SHEN_FIELD(y) 0.0f, SHEN_FIELD(z) 1.0f};
Vector3 g_mt7ReflectedWorldDirection = {}, g_mt7ReflectedModelDirection = {};
Vector3 *g_mt7ReflectedDirection = 0;
std::int32_t g_mt7AlternateLighting = 0;

// @verified - d
void SubmitSingleLightMT7Mesh(void *mesh) {
    ExecuteSingleLightMT7Mesh(mesh);
}

// @verified - d
void SubmitSingleLightMT7MeshAlpha(void *mesh, float alpha) {
    ExecuteSingleLightMT7MeshAlpha(mesh, alpha);
}

// @verified - d
void PrepareMT7Projection() {
    matrix_stack::Matrix4x4_Push(0);
    MultiplyMT7WorkMatrix(&g_mt7ScreenTransform);
}

// @verified - d
void PrepareMT7PrePassProjection() {
    matrix_stack::Matrix4x4_Push(&g_mt7ScreenTransform);
    Matrix4x4::MultiplyWithPrePassMatrix(matrix_stack::g_matrixStack.entries[1].stack);
    matrix_stack::MultiplyPreviousMatrix();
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
void DrawLitMT7PrePassMesh(void *mesh) {
    if (reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->flags & 0x10U)
        PrepareMT7PrePassSingleLight();
    TransformLightRecords();
    PrepareMT7PrePassProjection();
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

#if SHENMUE_S2_GCC295
void DrawLitMT7PrePassMeshAlpha(void *mesh, float alpha) {
    if (reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->flags & 0x10U)
        PrepareMT7PrePassSingleLight();
    TransformLightRecords();
    PrepareMT7PrePassProjection();
    SubmitLitMT7MeshAlpha(mesh, alpha);
}

void EnableMT7AlternateLighting() {
    g_mt7AlternateLighting = 1;
}

void DisableMT7AlternateLighting() {
    g_mt7AlternateLighting = 0;
}
#endif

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
    volatile std::uint32_t *queueControl = reinterpret_cast<volatile std::uint32_t *>(kStoreQueueAddressControl0);
    queueControl[0] = 0x0c;
    queueControl[1] = 0x0c;
    if (reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->state >= 0) {
        if (!g_mt7AlternateLighting)
            ExecuteLitMT7PacketsAlpha(mesh, &g_mt7LightingParameters, alpha);
        else
            ExecuteAlternateLitMT7PacketsAlpha(mesh, &g_mt7LightingParameters, alpha);
    }
    Matrix4x4::Pop(1);
}

} } } // namespace shenmue::dc::sdk

#endif
