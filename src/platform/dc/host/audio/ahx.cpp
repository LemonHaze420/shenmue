#include "platform/dc/host/audio/ahx.hpp"
#include <algorithm>
#include <array>
#include <cstring>

#define MINIMP3_IMPLEMENTATION
#define mp3dec_init dc_host_ahx_mp3dec_init
#define mp3dec_decode_frame dc_host_ahx_mp3dec_decode_frame
#include "vendor/minimp3.h"

namespace {
constexpr unsigned mpegFrameBytes = 0x414;
constexpr unsigned samplesPerFrame = 1152;
constexpr std::uint8_t footer[16] = {0x80, 1, 0, 12, 'A', 'H', 'X', 'E', '(', 'c', ')', 'C', 'R', 'I', 0, 0};
constexpr std::uint8_t allocationBits[30] = {4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2};
constexpr std::uint8_t quantizerIndices[5][16] = {{}, {}, {0, 1, 3, 4}, {0, 1, 3, 4, 5, 6, 7, 8}, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14}};
constexpr std::int8_t quantizerBits[17] = {-5, -7, 3, -10, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};

std::uint32_t Big32(const std::uint8_t *data) {
    return static_cast<std::uint32_t>(data[0]) << 24 | static_cast<std::uint32_t>(data[1]) << 16 | static_cast<std::uint32_t>(data[2]) << 8 | data[3];
}

struct Bits {
    const std::uint8_t *data;
    std::size_t limit;
    std::size_t position = 32;
    bool valid = true;

    unsigned Get(unsigned count) {
        if (position > limit || count > limit - position) {
            valid = false;
            return 0;
        }
        unsigned result = 0;
        for (unsigned bit = 0; bit < count; ++bit, ++position)
            result = (result << 1) | ((data[position / 8] >> (7 - position % 8)) & 1U);
        return result;
    }

    void Skip(unsigned count) {
        if (position > limit || count > limit - position)
            valid = false;
        else
            position += count;
    }
};

std::size_t FrameBytes(const std::uint8_t *data, std::size_t available) {
    Bits bits{data, std::min<std::size_t>(available, mpegFrameBytes) * 8};
    unsigned allocation[30], scaleCode[30];
    for (unsigned band = 0; band < 30; ++band)
        allocation[band] = bits.Get(allocationBits[band]);
    for (unsigned band = 0; band < 30; ++band)
        scaleCode[band] = allocation[band] ? bits.Get(2) : 0;
    for (unsigned band = 0; band < 30; ++band) {
        if (!allocation[band])
            continue;
        const unsigned count = scaleCode[band] == 0 ? 18 : scaleCode[band] == 2 ? 6 : 12;
        bits.Skip(count);
    }
    for (unsigned granule = 0; granule < 12; ++granule) {
        for (unsigned band = 0; band < 30; ++band) {
            if (!allocation[band])
                continue;
            const unsigned index = quantizerIndices[allocationBits[band]][allocation[band] - 1];
            const int count = quantizerBits[index];
            bits.Skip(count < 0 ? static_cast<unsigned>(-count) : static_cast<unsigned>(count * 3));
        }
    }
    return bits.valid ? (bits.position + 7) / 8 : 0;
}

bool Footer(const std::uint8_t *data, std::size_t bytes) {
    if (bytes == sizeof(footer) + 1 && data[0] == 0) {
        ++data;
        --bytes;
    }
    return bytes == sizeof(footer) && std::memcmp(data, footer, sizeof(footer)) == 0;
}
} // namespace

bool dc_host_decode_ahx(const std::uint8_t *data, std::size_t bytes, std::vector<std::int16_t> &samples, std::uint32_t &rate, std::uint32_t &channels) {
    if (!data || bytes < 24 || data[0] != 0x80 || data[1] != 0 || data[4] != 0x10 || data[5] != 0 || data[6] != 0 || data[7] != 1 || data[18] != 6 ||
        data[19] != 0)
        return false;
    const std::size_t start = (static_cast<unsigned>(data[2]) << 8 | data[3]) + 4U;
    const std::uint32_t sampleRate = Big32(data + 8), wanted = Big32(data + 12);
    if (start < 24 || start > bytes || bytes - start < 4 || std::memcmp(data + start - 6, "(c)CRI", 6) != 0 || !sampleRate || sampleRate > 192000 || !wanted ||
        wanted > 16U * 1024U * 1024U)
        return false;
    const std::uint32_t header = Big32(data + start);
    if (header != 0xfff5e1c0U && header != 0xfff5e0c0U)
        return false;

    mp3dec_t decoder{};
    mp3dec_init(&decoder);
    std::vector<std::int16_t> decoded;
    decoded.reserve(wanted);
    std::size_t position = start;
    unsigned frames = 0;
    while (position < bytes && !Footer(data + position, bytes - position)) {
        if (bytes - position < 4 || Big32(data + position) != header || frames > (wanted + samplesPerFrame - 1) / samplesPerFrame + 2)
            return false;
        const std::size_t frameBytes = FrameBytes(data + position, bytes - position);
        if (frameBytes < 4 || frameBytes > mpegFrameBytes || frameBytes > bytes - position)
            return false;
        std::array<std::uint8_t, mpegFrameBytes> restored{};
        std::memcpy(restored.data(), data + position, frameBytes);
        std::int16_t pcm[MINIMP3_MAX_SAMPLES_PER_FRAME];
        mp3dec_frame_info_t information{};
        const int count = mp3dec_decode_frame(&decoder, restored.data(), static_cast<int>(restored.size()), pcm, &information);
        if (count != samplesPerFrame || information.channels != 1 || information.layer != 2 || information.frame_offset != 0 ||
            information.frame_bytes != mpegFrameBytes)
            return false;
        const std::size_t copy = std::min<std::size_t>(count, wanted - decoded.size());
        decoded.insert(decoded.end(), pcm, pcm + copy);
        position += frameBytes;
        ++frames;
    }
    if (!Footer(data + position, bytes - position) || decoded.size() != wanted)
        return false;
    samples.swap(decoded);
    rate = sampleRate;
    channels = 1;
    return true;
}
