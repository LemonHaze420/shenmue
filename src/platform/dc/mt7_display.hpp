#pragma once

#include "platform/dc/mt7.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_S2_GCC295

#include "platform/dc/ninja.hpp"

namespace shenmue {
namespace dc {
namespace sdk {

extern std::int32_t g_vgaMode;
extern std::uint32_t g_backgroundPlaneColours[3];

extern "C" {
int kmSetDisplayMode(std::uint32_t mode, std::int32_t format, std::int32_t dither, std::int32_t supersampling);
int kmSetPALEXTCallback(void (*callback)(KMPALEXTINFO *), void *user);
std::int32_t kmSetSystemConfiguration(std::uint32_t *configuration);
extern KMVERTEXBUFFDESC g_vertexBuffer asm("__nj_vertex_buffer_");
std::int32_t kmfSetTimeOutCount(std::uint32_t vertex, std::uint32_t render);
}

void ApplyExtendedPAL(KMPALEXTINFO *info);
void SetBackgroundPlane(std::uint32_t first, std::uint32_t second, std::uint32_t third, float depth);
void SetBackgroundColours(std::uint32_t first, std::uint32_t second, std::uint32_t third);

} // namespace sdk
} // namespace dc
} // namespace shenmue

#endif
