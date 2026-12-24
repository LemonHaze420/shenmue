#include "platform/dc/mt7_display.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST

#include "s2/texture_cache_dc.hpp"

namespace shenmue {
namespace dc {
namespace sdk {

extern "C" {
std::int32_t kmDiscardVertexBuffer(KMVERTEXBUFFDESC *buffer) asm("FUN_8c20c3e0");
std::int32_t kmSetBackGroundPlane(void **vertices, std::int32_t type, std::int32_t stride);
std::int32_t kmStopDisplayFrameBuffer();
std::int32_t kmSetAutoSortMode(std::uint32_t mode);
}

std::uint32_t GetVertexBufferSize() {
    return g_systemConfiguration[kConfigurationVertexWords] * sizeof(std::uint32_t);
}

std::uint32_t GetRenderTimeoutCount() {
    return g_systemMetrics[18];
}

std::uint32_t GetVertexTimeoutCount() {
    return g_systemMetrics[19];
}

void SetTimeoutCount(std::uint32_t vertex, std::uint32_t render) {
    kmfSetTimeOutCount(vertex, render);
}

void ExitGraphicsSystem() {
    kmDiscardVertexBuffer(&g_vertexBuffer);
}

void SetBackgroundPlane(std::uint32_t first, std::uint32_t second, std::uint32_t third, float depth) {
    KMVERTEX0 vertices[3];
    void *plane[3];
    depth = 1.0f / depth;
    g_backgroundPlaneColours[0] = first;
    g_backgroundPlaneColours[1] = second;
    g_backgroundPlaneColours[2] = third;
    vertices[0].ParamControlWord = KM_VERTEXPARAM_NORMAL;
    vertices[0].fX = 0.0f;
    vertices[0].fY = 0.0f;
    vertices[0].fZ = depth;
    vertices[0].Reserved0 = first;
    vertices[0].uBaseRGB.dwPacked = first;
    vertices[1].ParamControlWord = KM_VERTEXPARAM_NORMAL;
    if (g_display.supersampling)
        vertices[1].fX = g_display.width * 2;
    else
        vertices[1].fX = g_display.width;
    vertices[1].fY = 0.0f;
    vertices[1].fZ = depth;
    vertices[1].Reserved0 = second;
    vertices[1].uBaseRGB.dwPacked = second;
    vertices[2].ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
    vertices[2].fX = 0.0f;
    vertices[2].fY = g_display.height;
    vertices[2].fZ = depth;
    vertices[2].Reserved0 = third;
    vertices[2].uBaseRGB.dwPacked = third;
    plane[0] = &vertices[0];
    plane[1] = &vertices[1];
    plane[2] = &vertices[2];
    kmSetBackGroundPlane(plane, 0, sizeof(KMVERTEX0));
}

void SetAutoSortMode(std::uint32_t mode) {
    kmSetAutoSortMode(mode);
}

std::int32_t ChangeDisplayMode(std::int32_t mode, std::uint32_t framebufferFlags) {
    g_vgaMode = 0;
    if (mode == 0)
        g_vgaMode = 1;
    g_mt7ExtendedPAL = 0;
    if (static_cast<std::uint32_t>(mode) - 24U < 4U)
        g_mt7ExtendedPAL = 1;

    kmStopDisplayFrameBuffer();
    g_display.dither = 0;
    g_display.supersampling = 0;
    if (framebufferFlags & 0x80U)
        g_display.dither = 1;
    if (framebufferFlags & 0x8000U)
        g_display.supersampling = 1;
    const std::int32_t format = kMT7FramebufferFormats[framebufferFlags & 0xfU];
    if (g_mt7ExtendedPAL == 1)
        kmSetPALEXTCallback(ApplyExtendedPAL, 0);
    kmSetDisplayMode(kMT7SystemDisplayModes[mode].hardwareMode, format, g_display.dither, g_display.supersampling);
    const MT7SystemDisplayMode *display;
    g_display.width = (display = &kMT7SystemDisplayModes[mode])->width;
    g_display.height = display->height;

    const std::int32_t result = kmSetSystemConfiguration(g_systemConfiguration);
    s2::InitializeDefaultTextureSurface();
    s2::g_defaultTextureSurfaceInitialized = 1;
    SetBackgroundColours(g_backgroundPlaneColours[0], g_backgroundPlaneColours[1], g_backgroundPlaneColours[2]);
    SetMT7Viewport(0.0f, 0.0f, static_cast<float>(g_display.width), static_cast<float>(g_display.height));
    return result;
}

} // namespace sdk
} // namespace dc
} // namespace shenmue

#endif
