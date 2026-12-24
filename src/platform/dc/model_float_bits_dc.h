#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_MODEL_FLOAT_BITS_DC_HPP)
#define SHENMUE_PLATFORM_DC_MODEL_FLOAT_BITS_DC_HPP
#include "shenmue_dc.h"

static float ModelFloatFromBits(uint32_t bits) {
    float value;
    memcpy(&value, &bits, sizeof(value));
    return value;
}
static uint32_t ModelFloatToBits(float value) {
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

#endif
