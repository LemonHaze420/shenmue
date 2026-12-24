#if !defined(__cplusplus) && !defined(SHENMUE_COMMON_TYPES_HPP)
#define SHENMUE_COMMON_TYPES_HPP

#include "shenmue_dc.h"
#include "common/legacy_types_dc.h"

SHEN_INLINE float u32AsFloat(uint32_t bits) {
    union {
        uint32_t bits;
        float value;
    } word;
    word.bits = bits;
    return word.value;
}
SHEN_INLINE uint32_t floatAsU32(float value) {
    union {
        uint32_t bits;
        float value;
    } word;
    word.value = value;
    return word.bits;
}

typedef uint32_t shen_name;
#define SHEN_NAME_VALUE(x) (x)

#define SHENMUE_NAME_CONSTEXPR static
#define SHENMUE_NAME_NOEXCEPT

SHENMUE_NAME_CONSTEXPR uint32_t make_shen_name(char a, char b, char c, char d) SHENMUE_NAME_NOEXCEPT {
    return ((uint8_t)(a)) | (((uint32_t)(((uint8_t)(b)))) << 8U) | (((uint32_t)(((uint8_t)(c)))) << 16U) | (((uint32_t)(((uint8_t)(d)))) << 24U);
}



SHENMUE_NAME_CONSTEXPR shen_name make_name(char a, char b, char c, char d) SHENMUE_NAME_NOEXCEPT {
    return ((uint8_t)(a)) | (((uint32_t)(((uint8_t)(b)))) << 8U) | (((uint32_t)(((uint8_t)(c)))) << 16U) | (((uint32_t)(((uint8_t)(d)))) << 24U);
}

#define SHEN_NAME4(a, b, c, d) (((uint32_t)(((uint8_t)(a)))) | (((uint32_t)(((uint8_t)(b)))) << 8U) | (((uint32_t)(((uint8_t)(c)))) << 16U) | (((uint32_t)(((uint8_t)(d)))) << 24U))
SHEN_INLINE shen_name HLibUsedToken() {
    return (shen_name)(SHEN_NAME4('U', 'S', 'E', ' '));
}
SHEN_INLINE shen_name HLibFreeToken() {
    return (shen_name)(SHEN_NAME4('f', 'R', 'E', 'e'));
}
SHEN_INLINE shen_name HLibFontToken() {
    return (shen_name)(SHEN_NAME4('F', 'O', 'N', 'T'));
}
#define HLIB_USED_TOKEN ((shen_name)(SHEN_NAME4('U', 'S', 'E', ' ')))
#define HLIB_FREE_TOKEN ((shen_name)(SHEN_NAME4('f', 'R', 'E', 'e')))
#define HLIB_FONT_TOKEN ((shen_name)(SHEN_NAME4('F', 'O', 'N', 'T')))
typedef char ShenNameSizeCheck[sizeof(shen_name) == 4 ? 1 : -1];

#undef SHENMUE_NAME_CONSTEXPR
#undef SHENMUE_NAME_NOEXCEPT

#define SHEN_NAME(x) SHEN_NAME4(#x[0], #x[1], #x[2], #x[3])

#endif
