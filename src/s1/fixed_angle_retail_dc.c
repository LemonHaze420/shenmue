#include "shenmue_dc.h"
#include "s1/motion_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && !SHENMUE_IS_DEMO

#include <mathf.h>

    int32_t katanaMathError;

int32_t Shenmue_Atan2Fixed(float first, float direction) {
    float radians;
    float scaled;
    int32_t integer;
    uint32_t shifted;
    uint32_t swapped;
    int32_t adjustment;

    radians = SHEN_ATAN2(first, direction);
    katanaMathError = first == 0.0f && direction == 0.0f ? 0x21 : 0;
    scaled = radians * 20860.756f;

    integer = TruncateToInt32(scaled);
    shifted = ((uint32_t)(integer)) << 1;
    swapped = (shifted << 16) | (shifted >> 16);
    adjustment = ((int8_t)(swapped >> 8));
    return ((uint16_t)(((integer & 1) ^ adjustment) - adjustment + (integer >> 1)));
}

#endif
