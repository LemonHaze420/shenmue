#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <string.h>

void CopyAndClearCollisionMaskBit(uint8_t *destination, const uint8_t *source, int32_t bit) {
    memcpy(destination, source, 32);
    {
    const int32_t index = bit / 8;
    const int32_t mask = ~(1 << (bit & 7));
    destination[index] &= mask;
    }
}

#endif
