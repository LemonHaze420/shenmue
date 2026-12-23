#include "s2/motion_registry_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

namespace shenmue {
namespace s2 {

std::byte *g_fallbackMotionTable = 0;
std::int32_t *g_fallbackMotionSection3 = 0, *g_fallbackMotionSection1 = 0;
std::int32_t *g_fallbackMotionSection2 = 0, *g_fallbackMotionSection0 = 0;

// @verified - d
void BindFallbackMotionTable(std::byte *data) {
    g_fallbackMotionTable = data;
    const std::int32_t *const offsets = reinterpret_cast<const std::int32_t *>(data);
    g_fallbackMotionSection0 = reinterpret_cast<std::int32_t *>(data + offsets[0]);
    g_fallbackMotionSection1 = reinterpret_cast<std::int32_t *>(data + offsets[1]);
    g_fallbackMotionSection2 = reinterpret_cast<std::int32_t *>(data + offsets[2]);
    g_fallbackMotionSection3 = reinterpret_cast<std::int32_t *>(data + offsets[3]);
}

std::byte *GetFallbackMotionTable() {
    return g_fallbackMotionTable;
}

} // namespace s2
} // namespace shenmue

#endif
