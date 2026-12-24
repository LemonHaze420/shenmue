#pragma once
#include <cmath>
namespace native_depth {
inline float Scale(float maximum) {
    if (!std::isfinite(maximum) || maximum <= 0)
        return 0;
    int exponent = 0;
    std::frexp(maximum, &exponent);
    const float scale = std::ldexp(1.0f, -exponent);
    return std::isnormal(scale) ? scale : 0;
}
} // namespace native_depth
