#include "platform/dc/mt7_display.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_S2_GCC295

namespace shenmue {
namespace dc {
namespace sdk {

extern std::int32_t g_newPvrRevision, g_renderBufferCount;
extern std::uint32_t g_timerStart;
extern KMSURFACEDESC g_frontBuffer, g_backBuffer;
extern KMSURFACEDESC *g_frameBufferSurfaces[2];
extern float g_timerPrescalerMicroseconds[5];

std::uint32_t g_backgroundPlaneColours[3] = {0xff000000U, 0xff000000U, 0xff000000U};
float g_timerPrescalerMicroseconds[5] = {0.08f, 0.32f, 1.28f, 5.12f, 20.48f};
KMSURFACEDESC g_frontBuffer, g_backBuffer;
std::int32_t g_vgaMode, g_renderBufferCount, g_newPvrRevision;
std::uint32_t g_timerStart;
KMSURFACEDESC *g_frameBufferSurfaces[2];
DisplayState g_display;

} // namespace sdk
} // namespace dc
} // namespace shenmue

#endif
