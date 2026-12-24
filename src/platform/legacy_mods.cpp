#include "platform/legacy_mods.hpp"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <tlhelp32.h>

#include <cstring>
#include <cwchar>
#include <string>

namespace shenmue::platform {
namespace {

bool IsMiscModsName(const wchar_t *name) {
    return _wcsicmp(name, L"MiscMods.asi") == 0 || _wcsicmp(name, L"MiscMods.dll") == 0 || _wcsicmp(name, L"Forklift_TOOLS.asi") == 0 ||
        _wcsicmp(name, L"Forklift_TOOLS.dll") == 0;
}

const char *GetExportName(const MODULEENTRY32W &module) {
    const unsigned char *const base = module.modBaseAddr;
    const std::size_t size = module.modBaseSize;
    if (size < sizeof(IMAGE_NT_HEADERS))
        return nullptr;
    const IMAGE_DOS_HEADER *const dos = reinterpret_cast<const IMAGE_DOS_HEADER *>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew < 0 || static_cast<std::size_t>(dos->e_lfanew) > size - sizeof(IMAGE_NT_HEADERS))
        return nullptr;
    const IMAGE_NT_HEADERS *const nt = reinterpret_cast<const IMAGE_NT_HEADERS *>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE || nt->OptionalHeader.NumberOfRvaAndSizes <= IMAGE_DIRECTORY_ENTRY_EXPORT)
        return nullptr;
    const DWORD directory = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress;
    if (!directory || directory > size - sizeof(IMAGE_EXPORT_DIRECTORY))
        return nullptr;
    const IMAGE_EXPORT_DIRECTORY *const exports = reinterpret_cast<const IMAGE_EXPORT_DIRECTORY *>(base + directory);
    if (!exports->Name || exports->Name >= size)
        return nullptr;
    const char *const name = reinterpret_cast<const char *>(base + exports->Name);
    return std::memchr(name, 0, size - exports->Name) ? name : nullptr;
}

} // namespace

bool FindLegacyMiscMods(std::filesystem::path &path) {
    path.clear();
    const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
    if (snapshot == INVALID_HANDLE_VALUE)
        return false;
    bool asiLoader = false;
    MODULEENTRY32W module{};
    module.dwSize = sizeof(module);
    if (Module32FirstW(snapshot, &module)) {
        do {
            HMODULE loaded{};
            if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<const wchar_t *>(module.modBaseAddr), &loaded))
                continue;
            const char *const exportName = GetExportName(module);
            const bool legacy = IsMiscModsName(module.szModule) ||
                (exportName && (_stricmp(exportName, "Forklift_TOOLS.dll") == 0 || _stricmp(exportName, "MiscMods.dll") == 0));
            if (GetProcAddress(loaded, "IsUltimateASILoader"))
                asiLoader = true;
            FreeLibrary(loaded);
            if (legacy) {
                path = module.szExePath;
                CloseHandle(snapshot);
                return true;
            }
        } while (Module32NextW(snapshot, &module));
    }
    CloseHandle(snapshot);
    if (!asiLoader)
        return false;

    wchar_t executable[32768]{};
    const DWORD length = GetModuleFileNameW(nullptr, executable, static_cast<DWORD>(sizeof(executable) / sizeof(*executable)));
    if (!length || length >= sizeof(executable) / sizeof(*executable))
        return false;
    const std::filesystem::path directory = std::filesystem::path(executable).parent_path();
    for (const wchar_t *subdirectory : {L"", L"scripts", L"plugins"}) {
        for (const wchar_t *name : {L"MiscMods.asi", L"Forklift_TOOLS.asi"}) {
            const std::filesystem::path candidate = directory / subdirectory / name;
            const DWORD attributes = GetFileAttributesW(candidate.c_str());
            if (attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
                path = candidate;
                return true;
            }
        }
    }
    return false;
}

bool CheckLegacyMiscMods() {
    std::filesystem::path path;
    if (!FindLegacyMiscMods(path))
        return true;
    const std::wstring message =
        L"Legacy MiscMods is incompatible with this reconstructed build.\n\n"
        L"It patches fixed offsets in the original Steam executables. Those offsets do not match this build and can corrupt the game.\n\n"
        L"Remove or disable the old MiscMods DLL/ASI, then restart.\n\nDetected: " +
        path.wstring();
    MessageBoxW(nullptr, message.c_str(), L"Shenmue - incompatible MiscMods", MB_OK | MB_ICONERROR | MB_SETFOREGROUND);
    return false;
}

} // namespace shenmue::platform
