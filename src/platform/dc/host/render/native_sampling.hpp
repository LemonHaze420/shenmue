#pragma once

namespace native_sampling {
enum class Result {
    Accepted,
    UnsupportedTrilinearPass,
    UnsupportedMipAdjustment,
};

struct Plan {
    bool bilinear;
    unsigned maximumLod;
    bool trilinear;
    float lodBias;
};

inline Result Describe(unsigned mipLevels, unsigned tsp, Plan &plan, bool punchThrough = false) {
    const unsigned filter = (tsp >> 13U) & 3U;
    plan = {filter == 1, mipLevels ? mipLevels - 1 : 0, false, 0.0f};
    if (mipLevels <= 1)
        return Result::Accepted;
    if (filter >= 2) {
        plan.bilinear = true;
        plan.trilinear = !punchThrough;
        plan.lodBias = -1.5f;
        return Result::Accepted;
    }
    if (((tsp >> 8U) & 15U) == 0)
        return Result::UnsupportedMipAdjustment;
    return Result::Accepted;
}
} // namespace native_sampling
