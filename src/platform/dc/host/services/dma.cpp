#include "platform/dc/host/audio/backend.hpp"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#if defined(_WIN32)
#include <windows.h>
#endif
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstdlib>

namespace {
alignas(32) std::uint8_t aicaRam[0x200000];
alignas(32) std::uint8_t aicaRegisters[0x10000];
struct Dma {
    bool used{}, active{}, prepared{};
    void *destination{};
    const void *source{};
    std::uint32_t bytes{}, direction{};
    void (*callback)(void *){};
    void *user{};
};
Dma channels[4];
Dma *Find(void *handle) {
    for (Dma &channel : channels)
        if (handle == &channel && channel.used)
            return &channel;
    return nullptr;
}
void *Address(const void *value, std::size_t bytes) {
    const std::uintptr_t pointer = reinterpret_cast<std::uintptr_t>(value);
    if (pointer <= UINT32_MAX && (pointer & 0xc0000000U) == 0x80000000U) {
        const std::uintptr_t physical = pointer & 0x1fffffffU;
        if (physical >= 0x00800000 && physical <= 0x00a00000 && bytes <= 0x00a00000 - physical)
            return aicaRam + physical - 0x00800000;
        if (physical >= 0x00700000 && physical <= 0x00710000 && bytes <= 0x00710000 - physical)
            return aicaRegisters + physical - 0x00700000;
    }
    return const_cast<void *>(value);
}
int Transfer(Dma &channel) {
    if (!channel.prepared || !channel.source || !channel.destination)
        return -1;
    channel.active = true;
    std::memmove(Address(channel.destination, channel.bytes), Address(channel.source, channel.bytes), channel.bytes);
    channel.active = false;
    channel.prepared = false;
    if (channel.callback)
        channel.callback(channel.user);
    return 0;
}
} // namespace
extern "C" std::int32_t syG2Read(
    const void *source, void *destination, std::int32_t unit, std::int32_t count, std::int32_t sourceIncrement, std::int32_t destinationIncrement) {
    if (!source || !destination || unit <= 0 || count < 0 || static_cast<std::uint32_t>(count) > UINT32_MAX / static_cast<std::uint32_t>(unit))
        return -1;
    auto *output = static_cast<std::uint8_t *>(destination);
    const auto *input = static_cast<const std::uint8_t *>(source);
    for (int index = 0; index < count; ++index)
        std::memcpy(Address(output + (destinationIncrement ? index * unit : 0), unit), Address(input + (sourceIncrement ? index * unit : 0), unit), unit);
    return 0;
}
extern "C" std::int32_t syG2Write(
    const void *source, void *destination, std::int32_t unit, std::int32_t count, std::int32_t sourceIncrement, std::int32_t destinationIncrement) {
    return syG2Read(source, destination, unit, count, sourceIncrement, destinationIncrement);
}
extern "C" int syG2DmaOpen(std::uint32_t *handle, int index) {
    if (!handle || index < 0 || index >= 4 || channels[index].used)
        return -1;
    const std::uintptr_t address = reinterpret_cast<std::uintptr_t>(&channels[index]);
    if (address > UINT32_MAX) {
        std::fputs("DMA handle exceeds the native 32-bit domain\n", stderr);
        std::abort();
    }
    channels[index] = {};
    channels[index].used = true;
    *handle = static_cast<std::uint32_t>(address);
    return 0;
}
extern "C" int syG2DmaClose(void *handle) {
    Dma *channel = Find(handle);
    if (!channel || channel->active)
        return -1;
    *channel = {};
    return 0;
}
extern "C" int syG2DmaGetStat(void *handle, std::uint32_t *status) {
    Dma *channel = Find(handle);
    if (!channel || !status)
        return -1;
    *status = channel->active ? 1 : 0;
    return 0;
}
extern "C" int syG2DmaSetPrm(
    void *handle, void *destination, const void *source, std::uint32_t bytes, std::uint32_t direction, int, int, void (*callback)(void *), void *user) {
    Dma *channel = Find(handle);
    if (!channel || channel->active || !destination || !source)
        return -1;
    channel->destination = destination;
    channel->source = source;
    channel->bytes = bytes;
    channel->direction = direction;
    channel->callback = callback;
    channel->user = user;
    channel->prepared = true;
    return 0;
}
extern "C" int syG2DmaTrigger(void *handle, int) {
    Dma *channel = Find(handle);
    return channel ? Transfer(*channel) : -1;
}
extern "C" int syG2DmaStop(void *handle) {
    Dma *channel = Find(handle);
    if (!channel)
        return -1;
    channel->active = false;
    return 0;
}
extern "C" int syG2DmaResume(void *handle) {
    Dma *channel = Find(handle);
    return channel ? (channel->prepared ? Transfer(*channel) : 0) : -1;
}
extern "C" void *dc_host_aica_ram() {
    return aicaRam;
}
extern "C" void syRtcInit() {
}
extern "C" void syRtcFinish() {
}
