#if !defined(__cplusplus) && !defined(SHENMUE_COMMON_NATIVE_SQRT_HPP)
#define SHENMUE_COMMON_NATIVE_SQRT_HPP
#include "shenmue_dc.h"

#include <mathf.h>

SHEN_INLINE float NativeSqrt(float value) {
#if defined(__sh__)
    __asm__("fsqrt %0" : "=f"(value) : "0"(value));
    return value;
#else
    return SHEN_SQRT(value);
#endif
}

#endif
