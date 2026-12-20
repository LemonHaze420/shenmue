#include "s2/event_package_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/map_info.hpp"

namespace shenmue {
namespace s2 {

// @verified - d
void *LoadCurrentPakBinary(const char *filename) {
    void *data = 0;
    PakGlobalData *const package = GetPakLoadTaskDataPointer();
    if (package)
        data = FileLoader(package, filename, PACKAGE_BINARY_EXTENSION);
    return data;
}

// @verified - d
std::uint32_t GetCurrentPakBinarySize(const char *filename) {
    std::uint32_t size = 0;
    PakGlobalData *const package = GetPakLoadTaskDataPointer();
    if (package)
        size = GetPakFileSize(package, filename, PACKAGE_BINARY_EXTENSION);
    return size;
}

} // namespace s2
} // namespace shenmue

extern "C" {

}

#endif
