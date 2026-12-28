#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

extern float floorf(float value);

// @verified - d
float ceilf(float value) {
    return -floorf(-value);
}

#endif
