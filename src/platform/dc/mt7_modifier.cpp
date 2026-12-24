#include "platform/dc/mt7.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/matrix.hpp"
#include "platform/dc/ninja.hpp"
#include "s2/event_matrix_dc.hpp"
#include "s2/model_render_dc.hpp"
#include "s2/modifier_vertices_dc.hpp"

namespace shenmue { namespace dc { namespace sdk {

// @verified - d
void InitializeCheapShadow(std::int32_t intensity) {
    kmSetCheapShadowMode(intensity);
    SetModifierVolumeMode(1);
    SetModifierVolumeListControl(1);
}

// @verified - d
void SetCheapShadowIntensity(std::int32_t intensity) {
    kmSetCheapShadowMode(intensity);
}

// @verified - d
void SetModifierVolumeMode(std::uint32_t mode) {
    if (mode != 2)
        mode = 1;
    g_modifierVolumeMode = mode << 29;
}

// @verified - d
std::int32_t GetModifierVolumeMode() {
    return static_cast<std::int32_t>(g_modifierVolumeMode) >> 29;
}

// @verified - d
void SetModifierVolumeListControl(std::int32_t control) {
    if (control != -1)
        control = 1;
    g_modifierVolumeListControl = control;
}

// @verified - d
std::int32_t GetModifierVolumeListControl() {
    return g_modifierVolumeListControl;
}

#if !SHENMUE_DC_HOST
// @verified - d
void DrawMT7ModifierVolume(void *mesh) {
    PrepareMT7Projection();
    SubmitMT7ModifierVolume(mesh, 0);
}

// @verified - d
void DrawMT7ModifierVolumeFlagged(void *mesh) {
    PrepareMT7Projection();
    SubmitMT7ModifierVolume(mesh, -1);
}

// @verified - d
void DrawMT7PrePassModifierVolume(void *mesh) {
    PrepareMT7PrePassProjection();
    SubmitMT7ModifierVolume(mesh, 0);
}

// @verified - d
void DrawMT7PrePassModifierVolumeFlagged(void *mesh) {
    PrepareMT7PrePassProjection();
    SubmitMT7ModifierVolume(mesh, -1);
}

// @verified - d
void SubmitMT7ModifierVolume(void *mesh, std::int32_t volumeFlag) {
    std::uint32_t *queueControl = reinterpret_cast<std::uint32_t *>(kStoreQueueAddressControl0);
    const std::uint32_t command = reinterpret_cast<const std::uint32_t *>(mesh)[6];
    if (reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->state >= 0 && command) {
        const std::uint32_t area = g_sdkVertexBufferPointers[1] >> 24;
        queueControl[0] = area;
        queueControl[1] = area;
        std::uint32_t *const words = reinterpret_cast<std::uint32_t *>(&g_mt7LightingParameters);
        words[0] = ((g_mt7DrawControls.flags | command) & 0x30000U) | 0x818c0000U;
        words[1] = 0;
        words[2] = g_modifierVolumeMode;
        ExecuteMT7ModifierVolumePackets(mesh, &g_mt7LightingParameters, volumeFlag, g_modifierVolumeListControl);
    }
    s2::PopCurrentMatrix(1);
}
#endif

} } } // namespace shenmue::dc::sdk

#endif
