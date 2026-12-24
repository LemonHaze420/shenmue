#pragma once
#include "d3t/pvr_decoder.hpp"
#include "native_palette.hpp"
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <vector>

namespace native_texture {
struct View {
    unsigned width = 0, height = 0, type = 0, stride = 0, bytes = 0, mipLevels = 0;
};
inline bool Same(const View &a, const View &b) {
    return a.width == b.width && a.height == b.height && a.type == b.type && a.stride == b.stride;
}
inline unsigned VqMipOffset(unsigned size) {
    if (size == 1)
        return 0;
    unsigned offset = 1;
    for (unsigned n = size >> 2; n; n >>= 1)
        offset += n * n;
    return offset;
}
inline bool Describe(unsigned width, unsigned height, unsigned type, unsigned stride, View &result) {
    const unsigned family = type >> 8, pixel = type & 255U;
    const bool pal4 = family == 5 || family == 6, pal8 = family == 7 || family == 8;
    if (!width || !height || width > 1024 || height > 1024 || (width & (width - 1)) || (height & (height - 1)))
        return false;
    if (family != 1 && family != 2 && family != 3 && family != 4 && !pal4 && !pal8 && family != 9 && family != 11 && family != 13)
        return false;
    if (!pal4 && !pal8 && pixel != 0 && pixel != 1 && pixel != 2 && pixel != 4)
        return false;
    const bool mip = family == 2 || family == 4 || family == 6 || family == 8;
    if (mip && width != height)
        return false;
    if ((family == 3 || family == 4) && width != height)
        return false;
    if (family != 11)
        stride = width;
    if (!stride || stride > 1024)
        return false;
    unsigned bytes;
    if (family == 3 || family == 4)
        bytes = 2048 + (mip ? VqMipOffset(width) : 0) + std::max(width * height / 4, 1U);
    else if (family == 9 || family == 11)
        bytes = ((height - 1) * stride + width) * 2;
    else {
        const unsigned bits = pal4 ? 4 : pal8 ? 8 : 16;
        bytes = (mip ? native_palette::MipOffset(width, bits) : 0) + (width * height * bits + 7) / 8;
    }
    unsigned levels = 1;
    if (mip)
        for (unsigned n = width >> 1; n; n >>= 1)
            ++levels;
    if (pal4)
        type = family * 256 + 5;
    if (pal8)
        type = family * 256 + 6;
    result = {width, height, type, stride, bytes, levels};
    return true;
}
inline bool FromMaterial(unsigned tcw, unsigned tsp, unsigned textControl, View &result) {
    const unsigned width = 8U << ((tsp >> 3) & 7U);
    unsigned height = 8U << (tsp & 7U), family;
    const unsigned pixel = tcw >> 27 & 7U;
    const bool mip = (tcw >> 31) != 0, vq = (tcw & (1U << 30)) != 0;
    if (mip)
        height = width;
    unsigned stride = width;
    if (pixel == 5 || pixel == 6) {
        if (vq)
            return false;
        family = pixel == 5 ? (mip ? 6 : 5) : (mip ? 8 : 7);
    } else if (vq)
        family = mip ? 4 : 3;
    else if (tcw & (1U << 26)) {
        if (mip)
            return false;
        family = (tcw & (1U << 25)) ? 11 : 9;
        if (family == 11 && (textControl & 31U))
            stride = (textControl & 31U) * 32;
    } else
        family = mip ? 2 : (width == height ? 1 : 13);
    return Describe(width, height, family * 256 + pixel, stride, result);
}
struct Level {
    unsigned width, height;
    std::vector<unsigned char> rgba, indices;
};
inline void Decode16(std::vector<unsigned char> &rgba, unsigned width, unsigned height, unsigned pixel, unsigned family, const void *data, unsigned bytes) {
    shenmue::d3t::PvrHeader header{0x54525650U, static_cast<int>(bytes + 8), static_cast<unsigned char>(pixel == 4 ? 2 : pixel),
        static_cast<unsigned char>(family), 0, static_cast<unsigned short>(width), static_cast<unsigned short>(height)};
    std::vector<unsigned char> packed(sizeof(header) + bytes);
    std::memcpy(packed.data(), &header, sizeof(header));
    std::memcpy(packed.data() + sizeof(header), data, bytes);
    rgba.resize(static_cast<std::size_t>(width) * height * 4);
    shenmue::d3t::DecodePvr(rgba.data(), packed.data());
}
inline bool Decode(const View &view, const void *memory, unsigned bytes, std::vector<Level> &result) {
    if (!memory || view.bytes > bytes || !view.mipLevels)
        return false;
    const unsigned family = view.type >> 8, pixel = view.type & 255U;
    const bool pal4 = family == 5 || family == 6, pal8 = family == 7 || family == 8;
    const bool mip = view.mipLevels > 1;
    const auto *source = static_cast<const unsigned char *>(memory);
    std::vector<Level> levels;
    unsigned width = view.width, height = view.height;
    for (unsigned level = 0; level < view.mipLevels; ++level) {
        Level decoded{width, height};
        if (pal4 || pal8) {
            const unsigned bits = pal4 ? 4 : 8;
            const unsigned offset = mip ? native_palette::MipOffset(width, bits) : 0;
            const unsigned required = (width * height * bits + 7) / 8;
            if (offset > bytes || required > bytes - offset)
                return false;
            decoded.indices.resize(static_cast<std::size_t>(width) * height);
            for (unsigned y = 0; y < height; ++y)
                for (unsigned x = 0; x < width; ++x) {
                    const unsigned texel = native_palette::Twiddle(x, y, width, height);
                    decoded.indices[(height - 1 - y) * width + x] =
                        pal4 ? ((source[offset + (texel >> 1)] >> ((texel & 1) * 4)) & 15U) : source[offset + texel];
                }
        } else if (family == 3 || family == 4) {
            const unsigned offset = 2048 + (mip ? VqMipOffset(width) : 0);
            const unsigned required = std::max(width * height / 4, 1U);
            if (offset > bytes || required > bytes - offset)
                return false;
            if (width == 1) {
                const unsigned codebook = static_cast<unsigned>(source[offset]) * 8 + 6;
                if (codebook + 2 > 2048)
                    return false;
                Decode16(decoded.rgba, 1, 1, pixel, 9, source + codebook, 2);
            } else {
                std::vector<unsigned char> packed(2048 + required);
                std::memcpy(packed.data(), source, 2048);
                std::memcpy(packed.data() + 2048, source + offset, required);
                Decode16(decoded.rgba, width, height, pixel, 3, packed.data(), static_cast<unsigned>(packed.size()));
            }
        } else if (family == 9 || family == 11) {
            std::vector<unsigned char> packed(width * height * 2);
            for (unsigned y = 0; y < height; ++y)
                std::memcpy(packed.data() + y * width * 2, source + y * view.stride * 2, width * 2);
            Decode16(decoded.rgba, width, height, pixel, 9, packed.data(), static_cast<unsigned>(packed.size()));
        } else {
            const unsigned offset = mip ? native_palette::MipOffset(width, 16) : 0, required = width * height * 2;
            if (offset > bytes || required > bytes - offset)
                return false;
            Decode16(decoded.rgba, width, height, pixel, 1, source + offset, required);
        }
        levels.push_back(std::move(decoded));
        width = std::max(width >> 1, 1U);
        height = std::max(height >> 1, 1U);
    }
    result = std::move(levels);
    return true;
}
} // namespace native_texture
