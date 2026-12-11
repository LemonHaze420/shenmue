#include "d3t/pvr_decoder.hpp"
#include <cstdint>
#include <cstring>
#include <vector>

extern "C" int s2_host_decode_bump_rgba(unsigned width, unsigned height, unsigned family, const void *pixels, unsigned bytes, void *rgba, unsigned rgbaBytes) {
    if (!pixels || !rgba || !width || !height || width > 1024 || height > 1024 || (width & (width - 1)) || (height & (height - 1)) ||
        rgbaBytes < width * height * 4)
        return 0;
    unsigned offset = 0, required = width * height * 2;
    if (family == 2) {
        if (width != height)
            return 0;
        unsigned lower = 1;
        for (unsigned size = width >> 1; size; size >>= 1)
            lower += size * size;
        offset = lower * 2;
    } else if (family == 3 || family == 4) {
        if (width < 2 || height < 2)
            return 0;
        offset = 2048;
        required = width * height / 4;
        if (family == 4) {
            if (width != height)
                return 0;
            unsigned lower = 1;
            for (unsigned size = width >> 2; size; size >>= 1)
                lower += size * size;
            offset += lower;
        }
    } else if (family != 1 && family != 9 && family != 13)
        return 0;
    if (bytes < offset + required)
        return 0;
    const shenmue::d3t::PvrHeader header{0x54525650U, static_cast<int>(bytes + 8), 2, static_cast<unsigned char>(family), 0, static_cast<unsigned short>(width),
        static_cast<unsigned short>(height)};
    std::vector<std::uint8_t> source(sizeof(header) + bytes);
    std::memcpy(source.data(), &header, sizeof(header));
    std::memcpy(source.data() + sizeof(header), pixels, bytes);
    shenmue::d3t::DecodePvr(rgba, source.data());
    return 1;
}
