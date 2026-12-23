#include "platform/dc/mt7.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

namespace shenmue {
namespace dc {
namespace sdk {

const char g_mt7LibraryVersion[] = "NLOBJPUT Ver 0.99 COPYRIGHT (C) SEGA ENTERPRISES,LTD.";
const char g_mt7LibraryDate[] = "Feb 19 2001 16:33:17";

// @verified - d
void MT7TexturePreparationNullsub(std::uint32_t *) {
}

// @verified - d
const char *GetMT7LibraryDate() {
    return g_mt7LibraryDate;
}

} // namespace sdk
} // namespace dc
} // namespace shenmue

#endif
