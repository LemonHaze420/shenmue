#include "platform/dc/runtime_arithmetic_dc.h"


#include <errno.h>
#include <stdbool.h>

static int32_t CalculateSignedArithmetic(int32_t numerator, int32_t denominator, bool modulo) {
    uint32_t dividend;
    uint32_t divisor;
    uint32_t quotient = 0;
    uint32_t remainder = 0;
    int32_t bit;
    if (!denominator) {
        errno = 0x44e;
        return 0;
    }
    dividend = numerator < 0 ? 0U - (uint32_t)(numerator) : (uint32_t)(numerator);
    divisor = denominator < 0 ? 0U - (uint32_t)(denominator) : (uint32_t)(denominator);
    for (bit = 31; bit >= 0; --bit) {
        const bool carry = remainder >> 31;
        remainder = (remainder << 1) | ((dividend >> bit) & 1U);
        if (carry || remainder >= divisor) {
            remainder -= divisor;
            quotient |= 1U << bit;
        }
    }
    if (modulo)
        return (int32_t)(numerator < 0 ? 0U - remainder : remainder);
    return (int32_t)((numerator < 0) != (denominator < 0) ? 0U - quotient : quotient);
}

int32_t SignedDivide(int32_t numerator, int32_t denominator) {
    return CalculateSignedArithmetic(numerator, denominator, false);
}

int32_t SignedModulo(int32_t numerator, int32_t denominator) {
    return CalculateSignedArithmetic(numerator, denominator, true);
}

