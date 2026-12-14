#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <objbase.h>
#else
#include <climits>
#include <cstring>
#include <sys/personality.h>
#include <unistd.h>
#endif
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cwchar>

#if defined(SHENMUE_DC_HOST_ASSET_OFFSET)
extern "C" bool dc_host_load_disc_assets();
#endif
extern "C" int shenmue_dc_entry();
extern "C" void dc_host_set_disc_root(const wchar_t *path);
extern "C" void dc_host_set_save_root(const wchar_t *path);
extern "C" void s2_host_initialize_memory();
extern "C" void *s2_host_map_texture_memory(unsigned bytes);
#if SHENMUE_DC_HOST_S1
extern "C" void dc_host_start_aica_responder();
#endif
#if !SHENMUE_DC_HOST_S1
extern "C" void s2_host_events_set_directory(const wchar_t *path);
extern "C" int s2_host_preload_events();
extern "C" unsigned s2_host_event_table_bytes();
extern "C" unsigned shenmue_dc_loader_sentinel = 0;
#endif

#if !SHENMUE_DC_HOST_S1
namespace shenmue {
namespace s2 {
bool IsModeBitActive(std::uint32_t mode);
}
}

static int NativeModeBitActive(std::uint32_t mode) {
    return shenmue::s2::IsModeBitActive(mode) ? 1 : 0;
}

#if !defined(_WIN32)
extern "C" std::uint32_t shenmue_host_event_function_table[] __asm__("_shenmue_s2_event_function_table");
#endif

static bool InstallEventAdapters() {
#if defined(_WIN32)
    auto *table = reinterpret_cast<std::uint32_t *>(GetProcAddress(GetModuleHandleW(nullptr), "FTBL"));
#else
    std::uint32_t *table = shenmue_host_event_function_table;
#endif
    const auto provider = reinterpret_cast<std::uintptr_t>(&shenmue::s2::IsModeBitActive);
    const auto adapter = reinterpret_cast<std::uintptr_t>(&NativeModeBitActive);
    if (!table || s2_host_event_table_bytes() <= 840 * sizeof(*table) || provider > UINT32_MAX || adapter > UINT32_MAX || table[840] != provider)
        return false;
    table[840] = static_cast<std::uint32_t>(adapter);
    return true;
}
#endif

#if defined(_WIN32)
static bool ConfigureDirectories() {
    wchar_t directory[32768] = {};
    const DWORD length = GetModuleFileNameW(nullptr, directory, 32768);
    if (!length || length >= 32768)
        return false;
    wchar_t *separator = std::wcsrchr(directory, L'\\');
    if (!separator)
        return false;
    separator[1] = L'\0';
    wchar_t path[32768];
    if (wcscpy_s(path, directory) || wcscat_s(path, L"saves"))
        return false;
    dc_host_set_save_root(path);
#if !SHENMUE_DC_HOST_S1
    if (wcscpy_s(path, directory) || wcscat_s(path, L"events"))
        return false;
    s2_host_events_set_directory(path);
#endif
    return true;
}
#else
static bool ConfigureDirectories() {
    char executable[PATH_MAX] = {};
    const ssize_t length = readlink("/proc/self/exe", executable, sizeof(executable) - 1);
    if (length <= 0)
        return false;
    char *separator = std::strrchr(executable, '/');
    if (!separator)
        return false;
    *separator = '\0';
    const char *directory = std::getenv("SHENMUE_APPIMAGE_DIR");
    if (!directory || !*directory)
        directory = executable;
    wchar_t path[PATH_MAX + 16];
    if (std::swprintf(path, PATH_MAX + 16, L"%s/saves", directory) < 0)
        return false;
    dc_host_set_save_root(path);
#if !SHENMUE_DC_HOST_S1
    if (std::swprintf(path, PATH_MAX + 16, L"%s/events", executable) < 0)
        return false;
    s2_host_events_set_directory(path);
#endif
    return true;
}
#endif

#if defined(_WIN32)
int wmain(int argc, wchar_t **argv) {
#else
int main(int argc, char **narrow) {
    const int persona = personality(0xffffffff);
    if (persona != -1 && !(persona & ADDR_NO_RANDOMIZE) && personality(persona | ADDR_NO_RANDOMIZE) != -1)
        execv("/proc/self/exe", narrow);
    static wchar_t disc[PATH_MAX];
    wchar_t *argv[2] = {nullptr, disc};
    if (argc == 2 && std::swprintf(disc, PATH_MAX, L"%s", narrow[1]) < 0)
        return 1;
#endif
    if (argc > 2) {
        std::fputs("Usage: native host [disc.gdi or extracted data directory]\n", stderr);
        return 1;
    }
#if SHENMUE_DC_HOST_S1
    if (!ConfigureDirectories())
        return 1;
#else
    if (!InstallEventAdapters() || !ConfigureDirectories())
        return 1;
#endif
    if (argc == 2)
        dc_host_set_disc_root(argv[1]);
#if defined(SHENMUE_DC_HOST_ASSET_OFFSET)
    if (!dc_host_load_disc_assets()) {
        std::fputs("Pass the matching disc.gdi or extracted disc directory as the first argument.\n", stderr);
        return 1;
    }
#endif
    s2_host_initialize_memory();
    if (reinterpret_cast<std::uintptr_t>(s2_host_map_texture_memory(0x800000)) != 0x04000000)
        return 1;
#if SHENMUE_DC_HOST_S1
    dc_host_start_aica_responder();
#else
    if (!s2_host_preload_events())
        return 1;
#endif
#if defined(_WIN32)
    const HRESULT initialized = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(initialized))
        return 1;
    const int result = shenmue_dc_entry();
    CoUninitialize();
    return result;
#else
    return shenmue_dc_entry();
#endif
}
