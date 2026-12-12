#include "s1/boot.hpp"
#include "platform/legacy_mods.hpp"

#if defined(SHENMUE_TARGET_WHATS_PC)
#pragma region WhatsShenmue
#include "common/gdi_disc.hpp"
#include "s1/launch_options.hpp"

#include <cstdio>
#include <cstdlib>
#include <filesystem>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace {

bool GetExecutableDirectory(std::filesystem::path &directory) {
#if defined(_WIN32)
    wchar_t executable[32768]{};
    const DWORD length = GetModuleFileNameW(nullptr, executable, static_cast<DWORD>(sizeof(executable) / sizeof(*executable)));
    if (!length || length >= sizeof(executable) / sizeof(*executable))
        return false;
    directory = std::filesystem::path(executable).parent_path();
    return !directory.empty();
#else
    if (const char *path = std::getenv("SHENMUE_APPIMAGE_DIR"); path && *path) {
        directory = path;
        return true;
    }
    std::error_code error;
    directory = std::filesystem::read_symlink("/proc/self/exe", error).parent_path();
    return !error && !directory.empty();
#endif
}

} // namespace

#if defined(_WIN32) && defined(_MSC_VER)
int wmain(int argc, wchar_t **argv) {
#else
int main(int argc, char **argv) {
#endif
#if defined(_WIN32)
    if (!shenmue::platform::CheckLegacyMiscMods())
        return 1;
#endif
    std::error_code error;
    std::filesystem::path executableDirectory;
    if (!GetExecutableDirectory(executableDirectory)) {
        std::fputs("Cannot locate the executable directory.\n", stderr);
        return EXIT_FAILURE;
    }

    std::filesystem::path gameDirectory;
    std::filesystem::path discImage;
    if (argc == 1) {
#if !defined(SHENMUE_WS_STANDALONE)
        const char *const wsRoot = std::getenv("SHEN_WS_ROOT");
        if (wsRoot && *wsRoot)
            return shenmue::s1::Shenmue_Main(0, nullptr);
#endif
        bool resolved = shenmue::gdi::ResolveWhatsShenmueSource(executableDirectory, gameDirectory, discImage);
        if (!resolved) {
            const std::filesystem::path currentDirectory = std::filesystem::current_path(error);
            if (!error && currentDirectory != executableDirectory)
                resolved = shenmue::gdi::ResolveWhatsShenmueSource(currentDirectory, gameDirectory, discImage);
            error.clear();
        }
#if defined(SHENMUE_WS_STANDALONE)
#pragma region StandaloneWS
        if (!resolved) {
            const char *const wsRoot = std::getenv("SHEN_WS_ROOT");
            if (wsRoot && *wsRoot)
                resolved = shenmue::gdi::ResolveWhatsShenmueSource(std::filesystem::path(wsRoot), gameDirectory, discImage);
        }
#pragma endregion
#endif
        if (!resolved) {
            std::fputs("Place this executable in the WS .gdi or extracted data directory, or drag it onto this executable.\n", stderr);
            return EXIT_FAILURE;
        }
    } else if (argc == 2) {
        const std::filesystem::path target = std::filesystem::absolute(argv[1], error);
        if (error || !shenmue::gdi::ResolveWhatsShenmueSource(target, gameDirectory, discImage)) {
            std::fputs("The WS data directory or .gdi image must contain sprite/TNTITLE.SPR.\n", stderr);
            return EXIT_FAILURE;
        }
    } else {
        std::fputs("Pass a WS .gdi file or data directory as the only argument, or drag it onto this executable.\n", stderr);
        return EXIT_FAILURE;
    }

#if !defined(SHENMUE_WS_STANDALONE)
    if (!std::filesystem::is_directory(executableDirectory / "archives" / "dx11", error)) {
        std::fputs("Place this executable in the Shenmue I sm1 directory.\n", stderr);
        return EXIT_FAILURE;
    }
#endif
    std::filesystem::current_path(gameDirectory, error);
    if (error) {
        std::fputs("Cannot open the WS data directory.\n", stderr);
        return EXIT_FAILURE;
    }
#if defined(SHENMUE_WS_STANDALONE)
#pragma region StandaloneWS
    shenmue::s1::g_trialLaunchOptions = {.gameDirectory = gameDirectory, .hostDirectory = {}, .discImage = discImage};
#pragma endregion
#else
    shenmue::s1::g_trialLaunchOptions = {.gameDirectory = gameDirectory, .hostDirectory = executableDirectory, .discImage = discImage};
#endif
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    return shenmue::s1::Shenmue_Main(0, nullptr) ? EXIT_SUCCESS : EXIT_FAILURE;
#else
    return shenmue::s1::Shenmue_Main(0, nullptr);
#endif
}
#pragma endregion
#else
int main() {
#if defined(_WIN32)
    if (!shenmue::platform::CheckLegacyMiscMods())
        return 1;
#endif
    return shenmue::s1::Shenmue_Main(0, nullptr);
}
#endif
