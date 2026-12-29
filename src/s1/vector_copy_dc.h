#ifndef SHENMUE_S1_VECTOR_COPY_DC_H
#define SHENMUE_S1_VECTOR_COPY_DC_H

#include "shenmue_dc.h"

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#define S1_COPY_VECTOR3(dst, src) \
    do { \
        (dst).x = (src).x; \
        (dst).y = (src).y; \
        (dst).z = (src).z; \
    } while (0)
#else
#define S1_COPY_VECTOR3(dst, src) ((dst) = (src))
#endif

#endif
