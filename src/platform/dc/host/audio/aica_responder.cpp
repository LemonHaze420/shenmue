#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <pthread.h>
#include <sched.h>
#include <sys/mman.h>
#endif
#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <utility>

namespace {
const std::uintptr_t AicaRegisters = 0xa0700000U;
const std::uintptr_t AicaMemory = 0xa0800000U;
const std::uint32_t AicaMemoryBytes = 0x800000U;
std::uint32_t commandOffset = 0x400;

volatile std::uint32_t &Word(std::uintptr_t address) {
    return *reinterpret_cast<volatile std::uint32_t *>(address);
}

void Service() {
    if (Word(AicaRegisters + 0x2c00) & 1U)
        return;
    if (!Word(AicaMemory + 0x5c))
        Word(AicaMemory + 0x5c) = 1;
    for (unsigned count = 0; count < 64; ++count) {
        const std::uint32_t command = Word(AicaMemory + commandOffset);
        if (!command)
            break;
        if ((command & 0xffffU) == 0x18a0U)
            Word(AicaMemory + 0xb4) = 1;
        if ((command & 0xffffU) == 0x00a0U && (command >> 16) == 0x20U) {
            const std::uint32_t source = Word(AicaMemory + 0x90), destination = Word(AicaMemory + 0x94), bytes = Word(AicaMemory + 0x98);
            if (source < AicaMemoryBytes && destination < AicaMemoryBytes && bytes <= AicaMemoryBytes - (source > destination ? source : destination))
                std::memmove(reinterpret_cast<void *>(AicaMemory + destination), reinterpret_cast<const void *>(AicaMemory + source), bytes);
            Word(AicaMemory + 0x98) = 0;
        }
        std::atomic_thread_fence(std::memory_order_seq_cst);
        Word(AicaMemory + commandOffset) = 0;
        commandOffset = commandOffset == 0x4fc ? 0x400 : commandOffset + 4;
    }
    if (Word(AicaMemory + 0xb0) && Word(AicaMemory + 0xb4))
        Word(AicaMemory + 0xb4) = 0;
}

#if defined(_WIN32)
DWORD WINAPI ResponderThread(void *) {
    for (;;) {
        Service();
        Sleep(0);
    }
}
#else
void *ResponderThread(void *) {
    for (;;) {
        Service();
        sched_yield();
    }
}
#endif
} // namespace

extern "C" void dc_host_start_aica_responder() {
    static bool started;
    if (started)
        return;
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
#if defined(_WIN32)
    started = CreateThread(nullptr, 0, ResponderThread, nullptr, 0, nullptr) != nullptr;
#else
    pthread_t thread;
    started = pthread_create(&thread, nullptr, ResponderThread, nullptr) == 0;
#endif
    if (!started)
        std::abort();
}
