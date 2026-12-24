#include "s1/task/pack_base_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#include <string.h>

int32_t PACK_CompareNamePrefix(const char *left, const char *right) {
    size_t index;
    size_t count = strlen(left);
    const size_t rightLength = strlen(right);
    if (rightLength < count)
        count = rightLength;
    for (index = 0; index < count; ++index) {
        uint8_t a = ((uint8_t)(left[index]));
        uint8_t b = ((uint8_t)(right[index]));
        if (a >= 'A' && a <= 'Z')
            a = ((uint8_t)(a + 'a' - 'A'));
        if (b >= 'A' && b <= 'Z')
            b = ((uint8_t)(b + 'a' - 'A'));
        if (a != b)
            return 1;
    }
    return 0;
}

#endif
