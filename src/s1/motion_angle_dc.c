#include "s1/motion_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#endif

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
uint16_t Shenmue_ArcTanFixed(float value) {
    uint32_t index;
    float rounded;
    int32_t integer;
    uint16_t angle;
    float magnitude;
    float ratio;
    float squared;
    float fraction;
    union {
        float f;
        uint32_t u;
    } bits;
    bits.f = value;
    bits.u &= 0x7fffffffU;
    magnitude = bits.f;
    ratio = magnitude > 1.0f ? 1.0f / value : value;
    squared = ratio * ratio;
    fraction = (kFixedAtanFractionCoefficients[0] * squared) / kFixedAtanFractionCoefficients[1];
    for (index = 2; index < (sizeof(kFixedAtanFractionCoefficients) / sizeof((kFixedAtanFractionCoefficients)[0])); index += 2) {
        const float numerator = kFixedAtanFractionCoefficients[index] * squared;
        const float denominator = kFixedAtanFractionCoefficients[index + 1] + fraction;
        fraction = numerator / denominator;
    }
    fraction = fraction + 1.0f;
    rounded = ratio / fraction;
    rounded = rounded + kFixedAtanTwoPi;
    rounded = rounded * 65536.0f;
    rounded = rounded / kFixedAtanTwoPi;
    rounded = rounded + 0.5f;

    integer = TruncateToInt32(rounded);
    angle = ((uint16_t)(integer));
    if (value > 1.0f)
        return ((uint16_t)(0x4000U - angle));
    if (-1.0f > value)
        return ((uint16_t)(0xc000U - angle));
    return angle;
}

#if SHENMUE_IS_S1
uint16_t Shenmue_Atan2NegatedFixed(float first, float direction) {
#else
int32_t Shenmue_Atan2Fixed(float first, float direction) {
#endif
    return Shenmue_Atan2DirectFixed(-first, -direction);
}

#if SHENMUE_IS_DEMO
void Shenmue_NoOp_0(void) {
}
#endif

#if SHENMUE_IS_DEMO
void Shenmue_NoOp_1(void) {
}
#endif

uint16_t Shenmue_Atan2DirectFixed(float first, float direction) {
    const uint32_t quadrant = (first > direction ? 2U : 0U) | (-first > direction ? 1U : 0U);
    switch (quadrant) {
    case 0:
        return direction == 0.0f ? 0 : Shenmue_ArcTanFixed(first / direction);
    case 1:
        return first == 0.0f ? 0xc000U : ((uint16_t)(0xc000U - Shenmue_ArcTanFixed(direction / first)));
    case 2:
        return first == 0.0f ? 0x4000U : ((uint16_t)(0x4000U - Shenmue_ArcTanFixed(direction / first)));
    default:
        return direction == 0.0f ? 0x8000U : ((uint16_t)(Shenmue_ArcTanFixed(first / direction) + 0x8000U));
    }
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const SHEN_ARRAY(float, 26, kFixedAtanFractionCoefficients) = {169.0f, 27.0f, 144.0f, 25.0f, 121.0f, 23.0f, 100.0f, 21.0f, 81.0f, 19.0f, 64.0f,
    17.0f, 49.0f, 15.0f, 36.0f, 13.0f, 25.0f, 11.0f, 16.0f, 9.0f, 9.0f, 7.0f, 4.0f, 5.0f, 1.0f, 3.0f};
#endif
#endif
