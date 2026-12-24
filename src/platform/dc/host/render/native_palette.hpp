#pragma once
#include <cstddef>
#include <cstdint>

namespace native_palette {
inline unsigned Twiddle(unsigned x, unsigned y, unsigned width, unsigned height) {
    unsigned address = 0;
    unsigned outputBit = 0;
    for (unsigned bit = 1; bit < width || bit < height; bit <<= 1) {
        if (bit < height)
            address |= ((y & bit) != 0 ? 1U : 0U) << outputBit++;
        if (bit < width)
            address |= ((x & bit) != 0 ? 1U : 0U) << outputBit++;
    }
    return address;
}

inline unsigned MipOffset(unsigned width, unsigned bits) {
    unsigned texels = 3;
    for (unsigned size = width >> 1; size; size >>= 1)
        texels += size * size;
    return texels * bits / 8;
}

inline bool Decode(unsigned char *indices, const void *memory, unsigned bytes, unsigned width, unsigned height, unsigned family) {
    if (!indices || !memory || !width || !height || family < 5 || family > 8)
        return false;
    const unsigned bits = family <= 6 ? 4 : 8;
    const unsigned offset = (family & 1U) ? 0 : MipOffset(width, bits);
    const std::size_t required = static_cast<std::size_t>(width) * height * bits / 8;
    if (offset > bytes || required > bytes - offset)
        return false;
    const auto *data = static_cast<const unsigned char *>(memory) + offset;
    for (unsigned y = 0; y < height; ++y) {
        for (unsigned x = 0; x < width; ++x) {
            const unsigned texel = Twiddle(x, y, width, height);
            indices[static_cast<std::size_t>(height - 1 - y) * width + x] = bits == 4 ? (data[texel >> 1] >> ((texel & 1U) * 4)) & 15U : data[texel];
        }
    }
    return true;
}
} // namespace native_palette
