#include "s2/startup_assets_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/file_loader_dc.hpp"
#include "s2/hlib.hpp"

namespace shenmue {
namespace s2 {

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
std::int32_t g_discChangeNumber;
#endif

// @verified - d
void ReadDiscNumber() {
    std::int32_t *const disc = static_cast<std::int32_t *>(shenLoadFile("", "DISCNUM.BIN", DISC_NUMBER_STORAGE));
    g_loadedActNumber = *disc;
    HLib::FreeTaskData(disc);
}

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void SetDiscChangeNumber(std::int32_t disc) {
    g_discChangeNumber = disc;
}

std::int32_t GetDiscChangeNumber() {
    return g_discChangeNumber;
}
#endif

} // namespace s2
} // namespace shenmue

#endif
