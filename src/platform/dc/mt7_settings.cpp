#include "platform/dc/mt7.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

namespace shenmue {
namespace dc {
namespace sdk {

// @verified - d
void SetMT7AmbientIntensity(float value) {
    g_mt7AmbientIntensity = value;
    g_mt7LightingParameters.ambient = value;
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

} // namespace sdk
} // namespace dc
} // namespace shenmue

#endif
