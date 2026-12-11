#if !defined(__cplusplus) && !defined(SHENMUE_COMMON_FLOAT_BITS_DC_HPP)
#define SHENMUE_COMMON_FLOAT_BITS_DC_HPP
#include "shenmue_dc.h"

static float ShenDcBitsFloat(uint32_t value) {
    union {
        uint32_t u;
        float f;
    } bits;
    bits.u = value;
    return bits.f;
}
#define SHEN_DC_BITS_FLOAT(value) ShenDcBitsFloat(value)

#endif
