#include "s2/initialization.hpp"
#include "platform/legacy_mods.hpp"

int main() {
#if defined(_WIN32)
    if (!shenmue::platform::CheckLegacyMiscMods())
        return 1;
#endif
    return shenmue::s2::Shenmue2_Main(0, nullptr);
}
