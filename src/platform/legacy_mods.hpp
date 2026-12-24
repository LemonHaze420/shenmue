#pragma once

#if defined(_WIN32)
#include <filesystem>

namespace shenmue::platform {

bool FindLegacyMiscMods(std::filesystem::path &path);
bool CheckLegacyMiscMods();

} // namespace shenmue::platform
#endif
