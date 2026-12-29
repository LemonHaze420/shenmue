#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <sys/mman.h>
#endif
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <utility>
#include "platform/dc/host/audio/backend.hpp"
#include "s2/audio_data.hpp"

namespace {
const std::uintptr_t AicaRegisters = 0xa0700000U;
const std::uintptr_t AicaMemory = 0xa0800000U;
const std::uint32_t AicaMemoryBytes = 0x800000U;
std::uint32_t ramBytes, loadedBytes;
bool effectsConfigured;

volatile std::uint32_t &Word(std::uintptr_t address) {
    return *reinterpret_cast<volatile std::uint32_t *>(address);
}

void UpdateCapacity() {
    const std::uint32_t reserved = Word(AicaMemory + Word(AicaMemory + 0x80) + 0x10);
    const std::uint32_t available = ramBytes - Word(AicaMemory + 0x84) - reserved;
    const std::uint32_t channels = Word(AicaMemory + 0xa0) + 2 * Word(AicaMemory + 0xa4);
    Word(AicaMemory + 0x88) = available - channels * Word(AicaMemory + 0xa8);
    Word(AicaMemory + 0x8c) = available - loadedBytes;
}
} // namespace

extern "C" int dc_host_aica_start_driver(std::uint32_t bytes) {
    if (ramBytes)
        shenmue::s2::ReleaseS2AicaMiddleware();
    else
        std::atexit(shenmue::s2::ReleaseS2AicaMiddleware);
    ramBytes = bytes;
    loadedBytes = 0;
    effectsConfigured = false;
    Word(AicaMemory + Word(AicaMemory + 0x80) + 0x10) = 0x4000;
    UpdateCapacity();
    dc_host_aica_load_stream_levels(reinterpret_cast<const std::uint32_t *>(AicaMemory));
    if (!shenmue::s2::InitializeS2AicaMiddleware())
        return -1;
    Word(AicaMemory + 0x5c) = 0x54494e49;
    return 0;
}

extern "C" int dc_host_aica_complete_transfer(std::uint32_t bank, const std::uint32_t *data, std::uint32_t bankBytes) {
    if (data && !effectsConfigured) {
        Word(AicaMemory + Word(AicaMemory + 0x80) + 0x10) = 0x4000U << ((data[4] >> 24) & 3);
        effectsConfigured = true;
    }
    loadedBytes = bankBytes;
    UpdateCapacity();
    const int result = data ? dc_host_aica_load_bank(data, data[2], bank, 0) : dc_host_aica_unload_bank(bank);
    Word(AicaMemory + 0xb4) = 0;
    Word(AicaMemory + 0xb0) = 0;
    return result;
}

extern "C" int dc_host_aica_dispatch(std::uint32_t command) {
    if (command == 0x18a0) {
        Word(AicaMemory + 0xb4) = 1;
        return 0;
    }
    if (command == 0x2000a0) {
        const std::uint32_t source = Word(AicaMemory + 0x90), destination = Word(AicaMemory + 0x94), bytes = Word(AicaMemory + 0x98);
        if (source >= ramBytes || destination >= ramBytes || bytes > ramBytes - (source > destination ? source : destination))
            return -1;
        std::memmove(reinterpret_cast<void *>(AicaMemory + destination), reinterpret_cast<const void *>(AicaMemory + source), bytes);
        Word(AicaMemory + 0x98) = 0;
        return 0;
    }
    if (command == 0xa1)
        UpdateCapacity();
    return dc_host_aica_main_command(command);
}

extern "C" void dc_host_start_aica_responder() {
    for (const auto region : {std::pair<std::uintptr_t, std::size_t>{AicaRegisters, 0x10000U}, {AicaMemory, AicaMemoryBytes}})
#if defined(_WIN32)
        if (!VirtualAlloc(reinterpret_cast<void *>(region.first), region.second, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE))
            std::abort();
#else
        if (mmap(reinterpret_cast<void *>(region.first), region.second, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) !=
            reinterpret_cast<void *>(region.first))
            std::abort();
#endif
    Word(AicaRegisters + 0x2c00) = 1;
}
