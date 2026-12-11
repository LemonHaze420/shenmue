#include "event_loader.hpp"
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <wincrypt.h>
#else
#include <openssl/sha.h>
#include <strings.h>
#include <cwchar>
#endif
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" unsigned s2_host_event_table_bytes();

namespace {
typedef void (*EventEntry)(std::uintptr_t);
typedef void (*InitializeData)();
typedef unsigned (*TableBytes)();
typedef const void *(*ResidentTable)();
#if defined(_WIN32)
struct EventModule {
    const char *name;
    const wchar_t *library;
    unsigned bytes;
    unsigned char hash[32];
    HMODULE module;
    EventEntry entry;
    InitializeData initialize;
};
#else
struct EventModule {
    const char *name;
    unsigned bytes;
    unsigned char hash[32];
    bool module;
    EventEntry entry;
    InitializeData initialize;
    TableBytes tableBytes;
    ResidentTable residentTable;
};
#endif
#include "event_modules.inc"
EventModule *slots[4];
#if defined(_WIN32)
wchar_t moduleDirectory[MAX_PATH] = {};

bool Hash(const void *data, unsigned bytes, unsigned char result[32]) {
    HCRYPTPROV provider = 0;
    HCRYPTHASH hash = 0;
    DWORD length = 32;
    if (!CryptAcquireContextW(&provider, nullptr, nullptr, PROV_RSA_AES, CRYPT_VERIFYCONTEXT))
        return false;
    bool good = CryptCreateHash(provider, CALG_SHA_256, 0, 0, &hash) && CryptHashData(hash, static_cast<const BYTE *>(data), bytes, 0) &&
        CryptGetHashParam(hash, HP_HASHVAL, result, &length, 0) && length == 32;
    if (hash)
        CryptDestroyHash(hash);
    CryptReleaseContext(provider, 0);
    return good;
}

bool Load(EventModule &module) {
    if (module.module)
        return true;
    wchar_t path[MAX_PATH];
    if (_snwprintf_s(path, MAX_PATH, _TRUNCATE, L"%s\\%s", moduleDirectory, module.library) < 0)
        return false;
    HMODULE image = LoadLibraryExW(path, nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
    if (!image) {
        std::fprintf(stderr, "EVENT DLL LOAD FAILED %s error%lu\n", module.name, GetLastError());
        return false;
    }
    const std::uintptr_t base = reinterpret_cast<std::uintptr_t>(image);
    const IMAGE_DOS_HEADER *dos = reinterpret_cast<const IMAGE_DOS_HEADER *>(image);
    const IMAGE_NT_HEADERS32 *headers = reinterpret_cast<const IMAGE_NT_HEADERS32 *>(base + dos->e_lfanew);
    const TableBytes tableBytes = reinterpret_cast<TableBytes>(GetProcAddress(image, "s2_event_table_bytes"));
    const ResidentTable residentTable = reinterpret_cast<ResidentTable>(GetProcAddress(image, "s2_event_resident_table"));
    const void *actualTable = reinterpret_cast<const void *>(GetProcAddress(GetModuleHandleW(nullptr), "FTBL"));
    EventEntry entry = reinterpret_cast<EventEntry>(GetProcAddress(image, "s2_event_entry"));
    InitializeData initialize = reinterpret_cast<InitializeData>(GetProcAddress(image, "s2_event_init_data"));
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || headers->Signature != IMAGE_NT_SIGNATURE || headers->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC ||
        headers->OptionalHeader.SizeOfImage > UINT32_MAX - base || !entry || !initialize || !tableBytes || !residentTable ||
        tableBytes() != s2_host_event_table_bytes() || !actualTable || residentTable() != actualTable) {
        std::fprintf(stderr, "EVENT DLL ABI FAILURE %s base%016llx\n", module.name, static_cast<unsigned long long>(base));
        FreeLibrary(image);
        return false;
    }
    module.module = image;
    module.entry = entry;
    module.initialize = initialize;
    return true;
}
#else
extern "C" std::uint32_t shenmue_host_event_function_table[] __asm__("_shenmue_s2_event_function_table");

bool Hash(const void *data, unsigned bytes, unsigned char result[32]) {
    return SHA256(static_cast<const unsigned char *>(data), bytes, result) != nullptr;
}

bool Load(EventModule &module) {
    if (module.module)
        return true;
    const std::uintptr_t entry = reinterpret_cast<std::uintptr_t>(module.entry);
    if (entry > UINT32_MAX || module.tableBytes() != s2_host_event_table_bytes() || module.residentTable() != shenmue_host_event_function_table) {
        std::fprintf(stderr, "EVENT MODULE ABI FAILURE %s\n", module.name);
        return false;
    }
    module.module = true;
    return true;
}
#endif

bool Name(const char *source, unsigned slot, char result[16]) {
    if (!source || slot < 1 || slot > 3)
        return false;
    const char *base = source;
    for (const char *cursor = source; *cursor; ++cursor)
        if (*cursor == '/' || *cursor == '\\')
            base = cursor + 1;
    const char *dot = std::strchr(base, '.');
    const std::size_t count = dot ? static_cast<std::size_t>(dot - base) : std::strlen(base);
    if (!count || count > 8)
        return false;
#if defined(_WIN32)
    return _snprintf_s(result, 16, _TRUNCATE, "%.*s.EV%u", static_cast<int>(count), base, slot) > 0;
#else
    return std::snprintf(result, 16, "%.*s.EV%u", static_cast<int>(count), base, slot) > 0;
#endif
}
} // namespace

extern "C" void s2_host_events_set_directory(const wchar_t *directory) {
#if defined(_WIN32)
    if (!directory || wcscpy_s(moduleDirectory, directory))
        std::abort();
#else
    if (!directory)
        std::abort();
#endif
}

extern "C" int s2_host_install_event(unsigned slot, const char *sourceName, const void *payload, unsigned bytes) {
    char name[16];
    if (!payload || !Name(sourceName, slot, name))
        return 0;
    const unsigned maximum = slot == 3 ? 0x18000 : 0x10000;
    if (bytes > maximum) {
        std::fprintf(stderr, "EVENT PAYLOAD TOO LARGE %s bytes%u\n", name, bytes);
        return 0;
    }
    for (EventModule &module : modules) {
        if (_stricmp(name, module.name) || (bytes && bytes != module.bytes))
            continue;
        unsigned char hash[32];
        if (!Hash(payload, module.bytes, hash)) {
            std::fprintf(stderr, "EVENT SHA256 FAILED %s\n", name);
            return 0;
        }
        if (std::memcmp(hash, module.hash, sizeof(hash)))
            continue;
        if (!Load(module))
            return 0;
        module.initialize();
        slots[slot] = &module;
        return 1;
    }
    std::fprintf(stderr, "UNSUPPORTED NATIVE HOST EVENT %s slot%u bytes%u (no verified matching compiled variant)\n", name, slot, bytes);
    return 0;
}

extern "C" void s2_host_run_event(unsigned slot, std::uintptr_t argument) {
    if (slot < 1 || slot > 3 || !slots[slot] || !slots[slot]->entry) {
        std::fprintf(stderr, "EVENT EXECUTION WITHOUT BOUND MODULE slot%u\n", slot);
        std::abort();
    }
    slots[slot]->entry(argument);
}

extern "C" void s2_host_reset_event_dispatch() {
    std::memset(slots, 0, sizeof(slots));
}

extern "C" int s2_host_preload_events() {
    for (EventModule &module : modules)
        if (!Load(module))
            return 0;
    return 1;
}

extern "C" int s2_host_event_module_count() {
    return static_cast<int>(sizeof(modules) / sizeof(modules[0]));
}
