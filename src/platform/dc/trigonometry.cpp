#if SHENMUE_DC_HOST
#include "platform/dc/host/math/host_math.hpp"
#endif
#include "platform/dc/sdk.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)
#include <bit>
#endif
#include <cmath>

namespace shenmue { namespace dc { namespace sdk {

// @verified - d
float ReduceRadiansTangent(float angle, std::int32_t *quadrant) {
    const float scaled = angle / 1.5707963705062866f;
    const float rounded = (angle >= 0.0f ? 0.5f : -0.5f) + scaled;
    std::int32_t fixed;
#if SHENMUE_DC_HOST
    fixed = static_cast<std::int32_t>(rounded);
#else
    asm("ftrc %1,fpul\n\tsts fpul,%0" : "=r"(fixed) : "f"(rounded) : "fpul");
#endif
    *quadrant = fixed;
    const float turns = static_cast<float>(fixed);
    float reduced = angle - 1.57080078125f * turns;
#if SHENMUE_DC_HOST
    reduced = host_math::Fmac(turns, 4.454454938240815e-06f, reduced);
#else
    asm("fmac fr0,%1,%0" : "+f"(reduced) : "f"(4.454454938240815e-06f), "w"(turns));
#endif
    const float square = reduced * reduced;
    float fraction = 0.0f;
    for (std::int32_t divisor = 11; divisor > 2; divisor -= 2)
        fraction = square / (static_cast<float>(divisor) - fraction);
    return reduced / (1.0f - fraction);
}

// @verified - d
float SinRadians(float angle) {
    std::int32_t quadrant;
    const float tangent = ReduceRadiansTangent(angle * 0.5f, &quadrant);
    const float numerator = tangent + tangent;
    float denominator = 1.0f;
#if SHENMUE_DC_HOST
    denominator = host_math::Fmac(tangent, tangent, denominator);
#else
    asm("fmac fr0,%1,%0" : "+f"(denominator) : "f"(tangent), "w"(tangent));
#endif
    const float result = numerator / denominator;
    return quadrant & 1 ? -result : result;
}

// @verified - d
float CosRadians(float angle) {
    return SinRadians(1.5707963705062866f - std::fabs(angle));
}

// @verified - d
float ReduceTanRadians(float angle, std::int32_t *quadrant) {
    const float scaled = angle / 1.5707963705062866f;
    const float rounded = (angle >= 0.0f ? 0.5f : -0.5f) + scaled;
    std::int32_t fixed;
#if SHENMUE_DC_HOST
    fixed = static_cast<std::int32_t>(rounded);
#else
    asm("ftrc %1,fpul\n\tsts fpul,%0" : "=r"(fixed) : "f"(rounded) : "fpul");
#endif
    *quadrant = fixed;
    const float turns = static_cast<float>(fixed);
    float reduced = angle - 1.57080078125f * turns;
#if SHENMUE_DC_HOST
    reduced = shenmue::host_math::Fmac(turns, 4.454454938240815e-06f, reduced);
#else
    asm("fmac fr0,%1,%0" : "+f"(reduced) : "f"(4.454454938240815e-06f), "w"(turns));
#endif
    const float square = reduced * reduced;
    float fraction = 0.0f;
    for (std::int32_t divisor = 11; divisor > 2; divisor -= 2)
        fraction = square / (static_cast<float>(divisor) - fraction);
    return reduced / (1.0f - fraction);
}

// @verified - d
float TanRadians(float angle) {
    std::int32_t quadrant;
    float tangent = ReduceTanRadians(angle, &quadrant);
    if (quadrant & 1) {
        if (tangent == 0.0f)
            tangent = 3.4028234663852886e+38f;
        else
            tangent = -1.0f / tangent;
    }
    return tangent;
}

} } } // namespace shenmue::dc::sdk

#endif
